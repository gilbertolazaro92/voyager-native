// Development-only original Ship geometry oracle and fixed outside hull plate. No JS runtime.
const fs=require('fs'),path=require('path'),vm=require('vm'),zlib=require('zlib'),crypto=require('crypto');
const {createCanvas}=require('@napi-rs/canvas');
const R=path.resolve(__dirname,'..'),B=path.join(R,'reference/original-1.6.7/src/game'),D=path.join(R,'reference/ship-surface-1.6.7');fs.mkdirSync(D,{recursive:true});
(async()=>{
 const context=vm.createContext({console,document:{createElement:()=>createCanvas(1,1)}}),cache=new Map();
 function load(file){file=path.resolve(file);if(cache.has(file))return cache.get(file);let src=fs.readFileSync(file,'utf8');
 // Only animation-independent constant from night_watch; avoid importing unneeded game scene modules.
 if(file.endsWith('/night_watch.js'))src='export const FLOOD_RANGE=80;';
 if(file.endsWith('/alondra_model.js'))src+='\nexport function outsideBody(c,t){const a=leg,b=ramp;leg=()=>{};ramp=()=>{};try{draw(c,126,119,{time:t,hatch:1,ramp:1,gear:1});}finally{leg=a;ramp=b;}}';
 const m=new vm.SourceTextModule(src,{context,identifier:file});cache.set(file,m);return m;}
 const m=load(path.join(B,'ship.js'));await m.link((s,r)=>load(path.resolve(path.dirname(r.identifier),s)));await m.evaluate();
 const {Ship}=m.namespace,model=cache.get(path.join(B,'alondra_model.js')).namespace;
 let bodies=[];for(const time of [0,.4]){const c=createCanvas(258,177);model.outsideBody(c.getContext('2d'),time);bodies.push(Buffer.from(c.getContext('2d').getImageData(0,0,258,177).data));}
 fs.writeFileSync(path.join(D,'body-rgba.gz'),zlib.gzipSync(Buffer.concat(bodies),{level:9}));
 let header='#pragma once\n// Original alondra_model fixed outside hull, no legs/ramp. Development generated.\nnamespace vy::ship::data {\n';
 for(let i=0;i<2;i++){let data=zlib.gzipSync(bodies[i],{level:9}); // C++ zlib uncompress expects zlib framing, not gzip.
 data=zlib.deflateSync(bodies[i],{level:9});header+='inline constexpr unsigned char body'+i+'[]={'+Array.from(data).join(',')+'};\n';}
 header+='}\n';fs.writeFileSync(path.join(R,'src/ship_body_data.hpp'),header);
 let random=190167;const rand=n=>{random=(Math.imul(random,1664525)+1013904223)>>>0;return Math.floor(random/4294967296*n)};
 let geom=[],art=[],rgba=[];
 function world(k){let cols=[32,64,256,512][k%4],heights=Array.from({length:cols},(_,x)=>16*(k%7===0?40:40+(k%7===1?(x%32>15?20:0):k%7===2?Math.floor(x/8)%8:rand(10))));let p={widthTiles:cols,width:cols*16,height:128*16,trees:[],ruins:[]};p.surfaceAt=x=>heights[((Math.floor(x/16)%cols)+cols)%cols];p.heights=heights;for(let i=0;i<cols/8;i++)p.trees.push({x:rand(cols)*16+8,talado:rand(4)===0});return p;}
 for(let k=0;k<2400;k++){
 const p=world(k),near=rand(p.width*3)-p.width+.25*(k%4);
 if(k%5===0)p.habitation={x:rand(p.width)};
 if(k%6===0)p.beacon={x:rand(p.width),lead:rand(2)?6:-7};
 for(let i=0;i<k%4;i++)p.ruins.push({x:rand(p.width),kind:rand(2)?'lab':'other'});
 if(k%37===0)p.habitation={x:near};
 const ship=new Ship(p,near),x=ship.berth(near);ship.x=x;ship.y=ship.floorY;const pose=ship.pose();
 geom.push([p.widthTiles,128,...p.heights,p.trees.length,...p.trees.flatMap(t=>[t.x,+t.talado]),p.habitation?1:0,p.habitation?.x||0,p.beacon?1:0,p.beacon?.x||0,p.beacon?.lead||0,p.ruins.length,...p.ruins.flatMap(t=>[t.x,+(t.kind==='lab')]),near,x,ship.floorY,ship.skid(x,-1),ship.skid(x,1),ship.doorFoot,ship.doorFootY,pose.legL,pose.legR,pose.anchorL,pose.anchorR,...ship.deck().flat()].join(' '));
 if(k<96){let time=k%2?.4:0;const line=[time,pose.legL,pose.legR,pose.anchorL,pose.anchorR,...ship.deck().flat()];art.push(line.join(' '));
  for(const scale of [1,.8]){const c=createCanvas(320,640);model.NaveAlondra.draw(c.getContext('2d'),140,120,{...pose,time,scale});rgba.push(Buffer.from(c.getContext('2d').getImageData(0,0,320,640).data));}
 }
 }
 fs.writeFileSync(path.join(D,'geometry.gz'),zlib.gzipSync(geom.join('\n')+'\n',{level:9}));fs.writeFileSync(path.join(D,'art.txt'),art.join('\n')+'\n');fs.writeFileSync(path.join(D,'rgba.gz'),zlib.gzipSync(Buffer.concat(rgba),{level:9}));
 const report={geometry_cases:2400,art_cases:96,scales:[1,.8],canvas:[320,640],origin:[140,120],sources:{},adapters:['night_watch exports only FLOOD_RANGE80','alondra_model appended outsideBody harness temporarily omits legs/ramp; original draw untouched for whole art corpus'],scope:'ground outside only; cabin, boarding, flight not implemented',hashes:{}};
 for(const f of ['ship.js','alondra_model.js','actor_terrain.js','ice_beacon.js','eva_model.js','util.js'])report.sources[f]=crypto.createHash('sha256').update(fs.readFileSync(path.join(B,f))).digest('hex');
 for(const f of ['geometry.gz','art.txt','rgba.gz','body-rgba.gz'])report.hashes[f]=crypto.createHash('sha256').update(fs.readFileSync(path.join(D,f))).digest('hex');fs.writeFileSync(path.join(D,'report.json'),JSON.stringify(report,null,2)+'\n');console.log(JSON.stringify(report,null,2));
})().catch(e=>{console.error(e);process.exit(1)});

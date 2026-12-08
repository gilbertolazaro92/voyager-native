// Development only. Original static drawing stages + independent complete Ship render corpus.
const fs=require('fs'),path=require('path'),vm=require('vm'),zlib=require('zlib'),crypto=require('crypto');
const {createCanvas}=require('@napi-rs/canvas');const R=path.resolve(__dirname,'..'),B=path.join(R,'reference/original-1.6.7/src/game'),D=path.join(R,'reference/ship-cabin-1.6.7');fs.mkdirSync(D,{recursive:true});
(async()=>{
 const context=vm.createContext({console,document:{createElement:()=>createCanvas(1,1)}}),cache=new Map();
 const original=fs.readFileSync(path.join(B,'alondra_model.js'),'utf8');
 const cut=(a,b)=>{let i=original.indexOf(a);if(i<0)throw Error(a);let j=original.indexOf(b,i);if(j<0)throw Error(b);return original.slice(i,j);};
 const canopyBack=cut('function canopy(c, o) {','  // El mismo casco').replace('function canopy(c, o) {','function canopyBack(c) {')+'c.restore();}\n';
 const canopyFront='function canopyFront(c){c.save();clipPoly(c,glass);\n'+cut('  P(\n    c,\n    [\n      [5, -66],','const opening');
 const hatchBack=cut('function hatch(c, o) {','  if (o.inDoor)').replace('function hatch(c, o) {','function hatchBack(c) {')+'c.restore();}\n';
 const hatchInterior='function hatchInterior(c){c.save();clipPoly(c,opening);'+cut('  // Fondo de la esclusa','  // Hoja vertical')+'c.restore();}\n';
 const leaf='function leaf(c){'+cut('  P(\n    c,\n    [\n      [-59, -80],','  c.restore();\n  c.restore();')+'}\n';
 const hatchFront='function hatchFront(c,o){'+cut('  path(\n    c,\n    [\n      [-59, -64],','function ramp');
 const extra=`\n${canopyBack}${canopyFront}${hatchBack}${hatchInterior}${leaf}${hatchFront}
 export function accessLeafCommands(){const rects=[];leaf({fillRect(x,y,w,h){rects.push([x,y,w,h,this.fillStyle]);}});return rects;}
 export function accessLayer(c,name){ensure();if(name.startsWith('base')){const a=canopy,b=hatch,d=leg,e=ramp,f=bay;canopy=hatch=leg=ramp=bay=()=>{};try{draw(c,126,119,{time:name==='base1'?.4:0,hatch:1,ramp:1,gear:1});}finally{canopy=a;hatch=b;leg=d;ramp=e;bay=f;}return;}
 c.save();c.translate(126,119);if(name==='canopyBack')canopyBack(c);else if(name==='canopyFront')canopyFront(c);else if(name==='hatchBack')hatchBack(c);else if(name==='hatchInterior')hatchInterior(c);else if(name==='leaf')leaf(c);else if(name==='hatchFront0')hatchFront(c,{hatch:.5});else if(name==='hatchFront1')hatchFront(c,{hatch:1});else if(name==='bays'){bay(c,-1,1,0);bay(c,1,1,0);}else if(name==='glassMask'||name==='doorMask'){clipPoly(c,name==='glassMask'?glass:opening);c.fillStyle='#ffffff';c.fillRect(-126,-119,258,177);}else throw Error(name);c.restore();}
 `;
 function load(file){file=path.resolve(file);if(cache.has(file))return cache.get(file);let src=fs.readFileSync(file,'utf8');if(file.endsWith('/alondra_model.js'))src+=extra;if(file.endsWith('/night_watch.js'))src='export const FLOOD_RANGE=80;';const m=new vm.SourceTextModule(src,{context,identifier:file});cache.set(file,m);return m;}
 const sm=load(path.join(B,'ship.js'));await sm.link((s,r)=>load(path.resolve(path.dirname(r.identifier),s)));await sm.evaluate();const pm=load(path.join(B,'player.js'));await pm.link((s,r)=>load(path.resolve(path.dirname(r.identifier),s)));await pm.evaluate();
 const model=cache.get(path.join(B,'alondra_model.js')).namespace,{SpriteEVA}=cache.get(path.join(B,'eva_model.js')).namespace,{Ship}=sm.namespace,{Player}=pm.namespace;
 const names=['base0','base1','canopyBack','canopyFront','hatchBack','hatchInterior','leaf','hatchFront0','hatchFront1','bays','glassMask','doorMask'];let header='#pragma once\n// Original fixed drawing stages only; moving geometry/suits/composition stay native.\nnamespace vy::ship::cabin_data {\n';
 for(const name of names){let cv=createCanvas(258,177),c=cv.getContext('2d');model.accessLayer(c,name);let bytes=Buffer.from(c.getImageData(0,0,258,177).data),packed=zlib.deflateSync(bytes,{level:9});header+=`inline constexpr unsigned char ${name}[]={${Array.from(packed).join(',')}};\n`;}
 header+='struct LeafRect{int x,y,w,h;unsigned rgb;};\ninline constexpr LeafRect leafRects[]={'+model.accessLeafCommands().map(v=>'{'+v.slice(0,4).join(',')+',0x'+v[4].slice(1)+'}').join(',')+'};\n';
 header+='}\n';fs.writeFileSync(path.join(R,'src/ship_cabin_data.hpp'),header);
 let arts=[],pixels=[];
 function image(pose){arts.push([pose.time,pose.hatch,pose.ramp,pose.pilot,+!!pose.inDoor,+!!pose.leaving,+!!pose.lights,pose.legL||0,pose.legR||0,pose.anchorL||0,pose.anchorR||0,...pose.deck.flat()].join(' '));for(const scale of [1,.8]){let cv=createCanvas(320,320),c=cv.getContext('2d');model.NaveAlondra.draw(c,140,140,{...pose,scale});pixels.push(Buffer.from(c.getImageData(0,0,320,320).data));}}
 const deck=Array.from({length:13},(_,i)=>[-38-58*i/12,-24+24*i/12]);
 for(const hatch of [0,.039999,.04,.22,.5,.93,.930001,1])for(const leaving of [false,true])for(const pilot of [0,.015,.016,.43,1])image({time:leaving?.4:0,hatch,ramp:hatch,pilot,inDoor:pilot<.8,leaving,lights:pilot>.2,gear:1,deck});
 const terrainArt=fs.readFileSync(path.join(R,'reference/ship-surface-1.6.7/art.txt'),'utf8').trim().split('\n').slice(0,12);
 for(const line of terrainArt){const v=line.split(/\s+/).map(Number);for(const open of [false,true])image({time:v[0],hatch:open?.43:0,ramp:open?.72:0,pilot:open?.21:1,inDoor:open,leaving:open,lights:true,gear:1,legL:v[1],legR:v[2],anchorL:v[3],anchorR:v[4],deck:Array.from({length:13},(_,i)=>v.slice(5+i*2,7+i*2))});}
 fs.writeFileSync(path.join(D,'art.txt'),arts.join('\n')+'\n');fs.writeFileSync(path.join(D,'rgba.gz'),zlib.gzipSync(Buffer.concat(pixels),{level:9}));
 // Independent original motion+draw replay, including original SpriteEVA in scene order.
 let p={seed:12345,widthTiles:64,heightTiles:80,width:1024,height:1280,trees:[],ruins:[],tileAt:(x,y)=>y>=80?9:y>=45?1:0,surfaceAt:x=>720};
 const ship=new Ship(p,512),eva=new Player(p,512,ship.y);eva.putOnSurface(ship.doorFoot-25);let trace=[],movie=[],last='';
 for(let i=0;i<450;i++){
  if(i===0)ship.board(eva);if(ship.seated&&ship.elapsed>.6)ship.exit();eva.service(1/60);ship.update(1/60,eva,{x:0,y:0});
  if(i%5!==0&&last===ship.phase)continue;last=ship.phase;let pose=ship.pose(),ev=eva.pose(null);ev.lamp=null;
  trace.push([i,ship.phase,pose.time,pose.hatch,pose.ramp,pose.pilot,+pose.inDoor,+pose.leaving,+pose.lights,+ship.visibleEVA,eva.x-ship.x,eva.y-ship.y,...['time','phase','walk','air','fly','thrust','crouch','rise','direction','scale'].map(k=>ev[k])].join(' '));
  const cv=createCanvas(320,270),c=cv.getContext('2d');model.NaveAlondra.draw(c,160,190,pose);if(ship.visibleEVA)SpriteEVA.draw(c,160+eva.x-ship.x,190+eva.y-ship.y,ev);movie.push(Buffer.from(c.getImageData(0,0,320,270).data));
 }
 fs.writeFileSync(path.join(D,'trace.txt'),trace.join('\n')+'\n');fs.writeFileSync(path.join(D,'movie.gz'),zlib.gzipSync(Buffer.concat(movie),{level:9}));
 const report={art_cases:arts.length,art_scales:[1,.8],art_canvas:[320,320],origin:[140,140],movie_frames:trace.length,movie_canvas:[320,270],movie_origin:[160,190],fixed_layers:names,adapters:['night_watch constant80','append static stage extractors to in-memory model; disk original unchanged','full art corpus calls unmodified NaveAlondra.draw; replay calls original Ship/Player/SpriteEVA'],sources:{},hashes:{}};
 for(const f of ['alondra_model.js','eva_model.js','ship.js','player.js'])report.sources[f]=crypto.createHash('sha256').update(fs.readFileSync(path.join(B,f))).digest('hex');for(const f of ['art.txt','rgba.gz','trace.txt','movie.gz'])report.hashes[f]=crypto.createHash('sha256').update(fs.readFileSync(path.join(D,f))).digest('hex');fs.writeFileSync(path.join(D,'report.json'),JSON.stringify(report,null,2)+'\n');console.log(JSON.stringify(report,null,2));
})().catch(e=>{console.error(e);process.exit(1)});

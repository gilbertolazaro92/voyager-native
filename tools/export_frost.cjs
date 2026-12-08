// Build-only oracle. Original modules remain byte-identical; private naturalPools exported only in VM.
const fs=require('fs'),path=require('path'),vm=require('vm'),zlib=require('zlib'),crypto=require('crypto');
const {createCanvas}=require('@napi-rs/canvas');
const R=path.resolve(__dirname,'..'),B=path.join(R,'reference/original-1.6.7/src/game'),D=path.join(R,'reference/frost-1.6.7');fs.mkdirSync(D,{recursive:true});
const context=vm.createContext({console,document:{createElement(){return createCanvas(1,1)}}}),cache=new Map();
function load(p){p=path.resolve(p);if(cache.has(p))return cache.get(p);let s=fs.readFileSync(p,'utf8');if(p.endsWith('/water_field.js'))s+='\nexport {naturalPools};\n';const m=new vm.SourceTextModule(s,{context,identifier:p});cache.set(p,m);return m;}
(async()=>{
 for(const n of ['player','water_field','ice_art','environment']){let m=load(path.join(B,n+'.js'));if(m.status==='unlinked')await m.link((s,r)=>load(path.resolve(path.dirname(r.identifier),s)));if(m.status!=='evaluated')await m.evaluate();}
 const mod=n=>cache.get(path.join(B,n+'.js')).namespace,{Player}=mod('player'),{WaterFlow}=mod('water_flow'),{Planet}=mod('world'),{IceSheet}=mod('ice_sheet'),{readMedium}=mod('liquid_suit');
 const cells=f=>[...f.cells].sort((a,b)=>a[0]-b[0]).flat();
 const state=f=>{let s=f.sheet,snap=s.snapshot()||{c:[],q:[]};return [f.phase,f.cells.size,f.active.size,...cells(f),...f.active,snap.c.length,...snap.c,snap.q.length,...snap.q.flat(),s.flash?1:0,...(s.flash?[s.flash.x,s.flash.y,s.flash.t]:[])].join(' ');};
 function fixture(sc){let width=64,rows=64,tiles=new Uint8Array(width*rows),heightMap=new Int16Array(width).fill(44),biomeMap=Array.from({length:width},(_,x)=>sc===5&&x%3===0?'PRAIRIE':'TUNDRA');for(let y=44;y<64;y++)for(let x=0;x<64;x++)tiles[y*64+x]=y===63?9:1;
 let p={seed:12345,widthTiles:64,heightTiles:64,width:1024,height:1024,tiles,heightMap,biomeMap,spawnX:400,spawnY:704};p.tileAt=(x,y)=>y<0?0:y>=64?9:tiles[y*64+(x%64+64)%64];p.surfaceAt=x=>heightMap[(Math.floor(x/16)%64+64)%64]*16;return p;}
 function initial(p,sc){let f=p.water=new WaterFlow(p);for(let x=0;x<64;x++)for(let y=40;y<44;y++)f.put(y*64+x,y===40?sc===1?1:sc===2?7:16:16);if(sc===4)f.wake(40*64+30);let s=p.sheet=f.sheet=new IceSheet(f);s.start(sc>=3);return f;}
 let lines=[],steps=0;
 for(let sc=0;sc<8;sc++){let p=fixture(sc),f=initial(p,sc);lines.push('F '+sc+' '+state(f));for(let i=0;i<600;i++){let op=0,k=-1,origin=0,x=0,boots=0,width=16,aboard=false,ax=400,ay=620;
 if(i===160){op=1;k=44*64+31;p.tiles[k]=0;p.heightMap[31]=45;f.sheet.terrain(31,44);f.opened(k);}
 if(i===320){op=2;x=8;boots=f.sheet.topY(40*64);origin=boots-80;f.sheet.breakUnder(x,boots,width,origin);}
 if(i===321||i===450){op=2;x=i===321?8:1024;boots=f.sheet.topY(40*64);origin=boots-80.001;f.sheet.breakUnder(x,boots,width,origin);}
 if(sc===6&&i<300){ax=400;ay=704;}if(sc===7){ax=400;ay=704;aboard=true;}
 let active=f.step(),n=f.sheet.step({x:ax,y:ay,w:16,h:49.6,aboard});lines.push([op,k,x,boots,width,origin,ax,ay,+aboard,active,n,state(f)].join(' '));steps++;}}
 fs.writeFileSync(path.join(D,'flow.txt.gz'),zlib.gzipSync(lines.join('\n')+'\n',{level:9}));
 let pool=[],worlds=0,wet=0;
 for(const type of ['garden','frozen'])for(const seed of [0,1,27,12345,2147483648,4294967295])for(const [width,base]of [[64,64],[256,256],[320,256],[704,320]])for(const shores of [false,true]){let p=new Planet({type,seed,widthTiles:width,baseWidth:base}),shipX=p.spawnX+96,doorFoot=shipX+120,s={planet:p,cuerpo:{type,kind:'planeta',seed,widthTiles:width,baseWidth:base},ship:{x:shipX,berth:()=>shipX,doorFoot},ruins:[],veins:[],heatVeins:[],fauna:{groups:[]}};let f=type==='garden'?mod('water_field').naturalPools(s,false,false,null,shores):null;f=mod('water_field').naturalPools(s,false,true,f,shores)||new WaterFlow(p);p.sheet=f.sheet=new IceSheet(f);f.sheet.start(false);pool.push([type,seed,width,base,+shores,shipX,doorFoot,state(f)].join(' '));worlds++;if(f.cells.size)wet++;}
 fs.writeFileSync(path.join(D,'pools.txt'),pool.join('\n')+'\n');
 const keys=['x','y','vx','vy','jetFuel','phase','t','prep','buffer','power','walk','air','fly','crouch','land','impact','facing','jetLatch','onGround','stroke','swimCarry','swimGuard'];
 let motions=[],motionSteps=0;
 for(let sc=0;sc<8;sc++){let p=fixture(sc),f=initial(p,sc<3?sc:0),a=new Player(p,sc===7?1020:400,sc===0?640:sc===1?560:sc===2?559.999:620);a.fx={step(){},dust(){},jet(){}};a.trail={step(){},stamp(){}};a.onGround=sc===0;a.fallStartY=a.y;a.evalFallDamage=()=>0;
 motions.push(['M',sc,...keys.map(k=>+a[k]),state(f)].join(' '));for(let i=0;i<450;i++){let dt=[1/60,1/120,1/30][sc%3],drive=i<120?0:i<300?1:-1,axis=sc===5&&i<90?-1:sc===6&&i<160?1:0,thrust=Math.max(0,-axis),jump=i===150;let m=readMedium(a);a.service(dt);a.stride(dt,drive,jump,thrust,null,axis);f.step();f.sheet.step(a);motions.push([dt,drive,+jump,thrust,axis,m.fill,m.depth,+m.deep,...keys.map(k=>+a[k]),a.iceApex==null?0:1,a.iceApex||0,state(f)].join(' '));motionSteps++;}}
 fs.writeFileSync(path.join(D,'motion.txt.gz'),zlib.gzipSync(motions.join('\n')+'\n',{level:9}));
 let art=[];for(let sc=0;sc<3;sc++){let p=fixture(sc),f=initial(p,sc);if(sc===2)f.sheet.breakUnder(400,647,16,500);for(const cx of [-24,350,1000]){let rect=[];mod('ice_art').drawSheet({set fillStyle(c){this.c=c},fillRect(x,y,w,h){rect.push(x,y,w,h,this.c)}},f.sheet,cx,610,480,270);art.push([sc,cx,rect.length/5,...rect].join(' '));}}
 fs.writeFileSync(path.join(D,'art.txt'),art.join('\n')+'\n');
 let report={steps,worlds,wet,motionSteps,keys,artCases:art.length,source:'Unmodified original1.6.7 modules, build-time VM only',files:{}};for(let n of fs.readdirSync(D).sort())if(n!=='manifest.json')report.files[n]=crypto.createHash('sha256').update(fs.readFileSync(path.join(D,n))).digest('hex');fs.writeFileSync(path.join(D,'manifest.json'),JSON.stringify(report,null,2)+'\n');console.log(report);
})().catch(e=>{console.error(e);process.exit(1)});

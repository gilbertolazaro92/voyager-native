// Build-only execution of original1.6.11 modules. No canvas dependency or runtimeJS.
const fs=require('fs'),path=require('path'),vm=require('vm'),crypto=require('crypto');
const R=path.resolve(__dirname,'..'),B=path.join(R,'reference/original-1.6.11/src/game'),D=path.join(R,'reference/mining-1.6.11');fs.mkdirSync(D,{recursive:true});
const context=vm.createContext({console}),cache=new Map();function load(p){p=path.resolve(p);if(cache.has(p))return cache.get(p);const m=new vm.SourceTextModule(fs.readFileSync(p,'utf8'),{context,identifier:p});cache.set(p,m);return m;}
(async()=>{const root=new vm.SourceTextModule("import * as m from './mining.js';import * as d from './drill_run.js';export {m,d};",{context,identifier:path.join(B,'oracle65.js')});await root.link((s,r)=>load(path.resolve(path.dirname(r.identifier),s)));await root.evaluate();const{m,d}=root.namespace;
 const rows=[],p={widthTiles:32,heightTiles:64,width:512,height:1024,tiles:new Uint8Array(2048)};p.tileAt=(x,y)=>y<0?0:y>=64?9:p.tiles[y*32+((x%32)+32)%32];
 const pack=q=>q?[q.tx,q.ty,q.tile]:[-999,-999,-999],put=(...v)=>rows.push(v.flat(Infinity).join(' '));
 // Subtile/head boundaries, both seams, negative/wrapped EVA positions and unknown orientation.
 for(const px of [-.01,0,.01,7.99,15.99,16,16.01,255.5,511.99,512,528])for(const py of [0,15.99,16,29.99,30,30.01,320,334,334.00001,335.99,336,1008])for(const facing of [-1,0,1])for(let dx=-6;dx<=6;dx++)for(let dy=-8;dy<=5;dy++){
  const tx=((Math.floor(((px%512)+512)%512/16)+dx)%32+32)%32,ty=Math.floor(py/16)+dy;put('R',px,py,facing,tx,ty,+m.tileAlAlcance(p,px,py,tx,ty,facing));
 }
 function fill(mode){for(let y=0;y<64;y++)for(let x=0;x<32;x++)p.tiles[y*32+x]=mode===0?(x*17+y*23)%19:mode===1?(y>=20?1+(x+y)%15:0):mode===2?((x*7+y*11)%9===0?3:0):((x+y)%3===0?0:3);}
 for(let mode=0;mode<4;mode++){fill(mode);for(let i=0;i<2400;i++){
  const px=(i*19.25)%560-24,py=10+(i*13.125)%990,facing=i%2?1:-1,ax=(i*31.125)%560-24,ay=py+((i*13)%161)-96,lx=((Math.floor(px/16)+(i%9)-4)%32+32)%32,ly=Math.floor(py/16)+(i%9)-6,e={x:px,y:py,facing},aim={x:ax,y:ay};
  const available=(tx,ty)=> (tx*3+ty+i)%5!==0;
  put('P',mode,px,py,facing,pack(m.pickTile(p,px,py,facing)));
  put('S',mode,i,px,py,facing,ax,ay,pack(d.snapDrill(p,e,aim,available)));
  put('N',mode,i,px,py,facing,ax,ay,lx,ly,pack(d.nextDrill(p,e,aim,{tx:lx,ty:ly},available)));
 }}
 // Execute the actual original scene methods, not a recoded reach/turn/cursor model.
 const scene=fs.readFileSync(path.join(B,'scene_game.js'),'utf8');
 Object.assign(context,{tileEnPunto:m.tileEnPunto,tileAlAlcance:m.tileAlAlcance,TILE:16,wrap:(x,n)=>(x%n+n)%n,wrapDelta:cache.get(path.join(B,'util.js')).namespace.wrapDelta,clamp:cache.get(path.join(B,'util.js')).namespace.clamp,heatFacet:()=>null,veinFacet:()=>null,treeAtPoint:()=>null,plantAtPoint:()=>null});
 const direct=vm.runInContext('({'+scene.slice(scene.indexOf('  drillPoint(wx'),scene.indexOf('  /**',scene.indexOf('  drillPoint(wx')))+'})',context);
 for(let mode=0;mode<4;mode++){fill(mode);for(let i=0;i<1200;i++){
  const px=(i*17.25)%512,py=160+(i*11.125)%700,facing=i%2?1:-1,held=+(i%3!==0),ax=(i*29.125)%512,ay=py+((i*7)%121)-88;
  const fx=((Math.floor(ax/16)+32)%32),fy=Math.floor(ay/16)+1,facet=i%4===0?{tx:fx,ty:fy,tile:3,item:'stone'}:null;
  const e={x:px,y:py,facing},obj={...direct,planet:p,site:{facetAt:()=>facet}};const goal=obj.drillPoint(ax,ay,e,!!held);
  put('D',mode,px,py,facing,held,ax,ay,facet?fx:-999,facet?fy:-999,pack(goal),goal?+goal.cerca:0,e.facing);
 }}
 const pad=vm.runInContext('({'+scene.slice(scene.indexOf('  padToolPoint(c'),scene.indexOf('  drillYield(',scene.indexOf('  padToolPoint(c')))+'})',context);
 for(const face of[-1,1])for(const x of[-1,-.22,-.01,0,.15,.22,.23,.7,1])for(const y of[-1,-.22,0,.22,.7,1])for(const dt of[0,1/60,1/30,.25,2]){
  const obj={...pad,game:{renderer:{width:480,height:270,worldW:480,worldH:270}},cam:{x:0,y:0},planet:p};obj.padToolPoint({usingPad:true,pad:()=>({axes:[0,0,x,y]})},dt,{x:200,y:320,facing:face});put('C',face,x,y,dt,obj.padCursor.x,obj.padCursor.y);
 }
 fs.writeFileSync(path.join(D,'vectors.txt'),rows.join('\n')+'\n');const hash=p=>crypto.createHash('sha256').update(fs.readFileSync(p)).digest('hex');const manifest={authority:'unmodified original1.6.11 mining.js/drill_run.js via Node VM; inputs generated only, results from originals',rangeRows:11*12*3*13*14,pickRows:9600,snapRows:9600,nextRows:9600,directPointRows:4800,padCursorRows:540,rows:rows.length,files:{'vectors.txt':hash(path.join(D,'vectors.txt'))},source:{}};for(const n of ['mining.js','drill_run.js','scene_game.js','live_motion.js'])manifest.source[n]=hash(path.join(B,n));fs.writeFileSync(path.join(D,'manifest.json'),JSON.stringify(manifest,null,2)+'\n');console.log(JSON.stringify(manifest));})().catch(e=>{console.error(e);process.exit(1)});

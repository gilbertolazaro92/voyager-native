// Development-only original 1.6.7 oracle. Never shipped as a runtime dependency.
const fs=require('fs'),path=require('path'),vm=require('vm'),zlib=require('zlib'),crypto=require('crypto');
const {createCanvas}=require('@napi-rs/canvas');
const R=path.resolve(__dirname,'..'),B=path.join(R,'reference/original-1.6.7/src/game'),D=path.join(R,'reference/drill-1.6.7');fs.mkdirSync(D,{recursive:true});
const context=vm.createContext({console,document:{createElement(){return createCanvas(1,1)}}}),cache=new Map();
function load(p){p=path.resolve(p);if(cache.has(p))return cache.get(p);const m=new vm.SourceTextModule(fs.readFileSync(p,'utf8'),{context,identifier:p});cache.set(p,m);return m;}
(async()=>{
 const root=new vm.SourceTextModule(`import * as t from './tool.js';import * as m from './mining.js';import * as d from './drill_run.js';import {quarryMark} from './land_strata.js';export {t,m,d,quarryMark};`,{context,identifier:path.join(B,'oracle.js')});await root.link((s,r)=>load(path.resolve(path.dirname(r.identifier),s)));await root.evaluate();
 const {t,m,d,quarryMark}=root.namespace;
 let meta=[],rgba=[];
 // Include all six mining angles/four rotor phases, rest, transitions and long clocks.
 for(const g of [0,.049,.05,.051,.1,.100001,.299999,.3,.5,.7,.9,1])for(const time of [0,.071,.143,.215,13.37,100000.125]){
  const a=-.62+Math.round(5*Math.max(0,Math.min(1,g)))*1.22/5,phase=g>.05?Math.floor(time*14)%4:0,f=t.toolFrame('broca',0,a,phase);
  meta.push([g,time,f.deg,f.phase,...f.tip].join(' '));rgba.push(Buffer.from(f.im.getContext('2d').getImageData(0,0,54,52).data));
 }
 fs.writeFileSync(path.join(D,'art.txt'),meta.join('\n')+'\n');fs.writeFileSync(path.join(D,'rgba.gz'),zlib.gzipSync(Buffer.concat(rgba),{level:9}));
 const glmeta=[],glrgba=[];let idx=0;
 for(const row of meta){const [g,time]=row.split(' ').map(Number);for(const direction of [-1,1]){
  const o={walk:.37,air:.11,fly:.19,thrust:.3,crouch:.27,rise:-.4,time,phase:.7,direction,tool:g,scale:.8},
   grip=cache.get(path.join(B,'eva_model.js')).namespace.SpriteEVA.grip(64.25,100.625,o),
   c=createCanvas(128,128),ctx=c.getContext('2d');ctx.fillStyle='#000000';ctx.fillRect(0,0,128,128);
  const near=idx%3!==0,progress=[0,.08,.080001,.142857,.2,.4,.7,.99,1][idx%9],tx=idx%2,ty=2;
  t.drawTool(ctx,grip,direction,g,time);quarryMark(ctx,8,8,near,progress,tx,ty);
  glmeta.push([g,time,direction,+near,progress,tx,ty].join(' '));glrgba.push(Buffer.from(ctx.getImageData(0,0,128,128).data));idx++;
 }}
 fs.writeFileSync(path.join(D,'gl.txt'),glmeta.join('\n')+'\n');fs.writeFileSync(path.join(D,'gl.gz'),zlib.gzipSync(Buffer.concat(glrgba),{level:9}));
 const width=32,rows=64,p={widthTiles:width,heightTiles:rows,width:width*16,height:rows*16,tiles:new Uint8Array(width*rows)};
 p.tileAt=(x,y)=>y<0?0:y>=rows?9:p.tiles[y*width+((x%width)+width)%width];
 function fill(mode){for(let y=0;y<rows;y++)for(let x=0;x<width;x++){let v=mode===0?(x*17+y*23)%19:mode===1?(y>=40?1+(x+y)%15:0):(y===39&&x%8<5?3:y>=44?2:0);p.tiles[y*width+x]=y===rows-1?9:v;}}
 const packed=q=>q?[q.tx,q.ty,q.tile]:[-999,-999,-999];
 let random=123456789;const rand=()=>{random=(Math.imul(random,1664525)+1013904223)>>>0;return random/4294967296};
 let choices=[];
 for(let mode=0;mode<3;mode++){fill(mode);for(let i=0;i<10000;i++){
  const px=(rand()*1.4-.2)*p.width,py=rand()*p.height,ax=(rand()*1.4-.2)*p.width,ay=rand()*p.height,face=rand()<.5?-1:1,lx=Math.floor(rand()*width),ly=Math.floor(rand()*rows),limit=i%7;
  const available=(x,y,t)=>limit!==0 || (x+y)%3!==0;
  const e={x:px,y:py};
  choices.push([mode,px,py,ax,ay,face,lx,ly,limit,+m.tileAlAlcance(p,px,py,lx,ly),...packed(m.pickTile(p,px,py,face)),...packed(m.tileEnPunto(p,ax,ay)),...packed(d.nextDrill(p,e,{x:ax,y:ay},{tx:lx,ty:ly},available)),...packed(d.snapDrill(p,e,{x:ax,y:ay},available))].join(' '));
 }}fs.writeFileSync(path.join(D,'choices.gz'),zlib.gzipSync(choices.join('\n')+'\n',{level:9}));
 // Execute the unmodified updateTool method text. Single-player tile branch only.
 const scene=fs.readFileSync(path.join(B,'scene_game.js'),'utf8'),start=scene.indexOf('  updateTool(c,dt,player) {'),end=scene.indexOf('\n\n  /**',start);
 Object.assign(context,{tileAlAlcance:m.tileAlAlcance,nextDrill:d.nextDrill,snapDrill:d.snapDrill,pickTile:m.pickTile,tiempoPicado:m.tiempoPicado,tiempoRecoleccion:m.tiempoRecoleccion,TILE:16,wrap:(x,n)=>((x%n)+n)%n,wrapDelta:(a,b,n)=>{let q=((b-a)%n+n)%n;return q>n/2?q-n:q;},fixedFoot:()=>false,buriedFoot:()=>false,heatFacet:()=>null,veinFacet:()=>null});
 const update=vm.runInContext('({'+scene.slice(start,end)+'}).updateTool',context);
 let trace=[],extracted=0;
 for(let mode=0;mode<18;mode++){
  fill(mode%3);let player={x:mode%2?505:8,y:mode%3===1?640:696,facing:mode%2?-1:1,inventory:{room:()=>1024}};
  const s={planet:p,game:{renderer:{width:480,height:270,worldW:480,worldH:270},audio:{tone(){}}},cam:{x:0,y:0},swing:0,drillYield:()=>1,padToolPoint:()=>null,clearDrill(){this.drillRun=this.minando=this.rayo=null;},drillPoint(x,y,e){const q=m.tileEnPunto(p,x,y);return q?{...q,clase:'tile',cerca:m.tileAlAlcance(p,e.x,e.y,q.tx,q.ty)}:null;},romperTile(q){if(!this.available)return false;const x=((q.tx%width)+width)%width;p.tiles[q.ty*width+x]=0;this.swing=1;this.mined=q;extracted++;return true;}};
  for(let i=0;i<480;i++){
   const dt=[1/60,1/30,1/120][mode%3],held=i%137<125,pointer=mode%3!==2,ax=player.x+(i%80<40?20:-30),ay=player.y+(i%110<55?10:-26),drive=i%89<75?0:1;
   // Movement while a target is locked, out-of-range cancellation, release and capacity failure.
   if(i===190)player.x=(player.x+96)%p.width;if(i===310)player.x=(player.x+p.width-96)%p.width;
   s.available=!(mode>=12&&i>65&&i<180);player.inventory.room=()=>s.available?1024:0;
   s.mined=null;
   update.call(s,{aimHeld:()=>held,aim:()=>pointer?{x:ax,y:ay}:null,moveX:()=>drive},dt,player);
   s.swing=Math.max(0,s.swing-dt*3.4);
   const run=s.drillRun;
   trace.push([mode,i,dt,player.x,player.y,+held,+pointer,ax,ay,drive,+s.available,player.facing,+!!run?.stopped,s.minando?.progreso||0,s.swing,...packed(run?.target),...packed(run?.last&&{...run.last,tile:0}),...packed(s.rayo?.item?s.rayo:null),+!!s.rayo?.disparando,...packed(s.mined)].join(' '));
  }
 }fs.writeFileSync(path.join(D,'trace.gz'),zlib.gzipSync(trace.join('\n')+'\n',{level:9}));
 let report={source:'Original tool.js, mining.js, drill_run.js and unmodified GameScene.updateTool method; tile-only single-player harness',frames:meta.length,gl_frames:glmeta.length,choices:choices.length,steps:trace.length,extracted,scope:'No firing, inventory, structures, tree/plant/facet targets, full beam equivalence or hardware performance claim.',sha256:{}};
 report.source_sha256={};
 for(const f of ['tool.js','mining.js','drill_run.js','land_strata.js','land_ink.js','equipment_ink.js','eva_model.js','scene_game.js','world.js','util.js'])report.source_sha256[f]=crypto.createHash('sha256').update(fs.readFileSync(path.join(B,f))).digest('hex');
 report.updateTool_sha256=crypto.createHash('sha256').update(scene.slice(start,end)).digest('hex');
 for(const f of ['art.txt','rgba.gz','choices.gz','trace.gz','gl.txt','gl.gz'])report.sha256[f]=crypto.createHash('sha256').update(fs.readFileSync(path.join(D,f))).digest('hex');fs.writeFileSync(path.join(D,'report.json'),JSON.stringify(report,null,2)+'\n');console.log(report);
})().catch(e=>{console.error(e);process.exit(1)});

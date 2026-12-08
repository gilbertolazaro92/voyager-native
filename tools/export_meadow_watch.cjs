// Build-only oracle: execute original1.6.7 assignRisk/watchPlan/watchReading/actors unchanged.
const fs=require('fs'),path=require('path'),vm=require('vm'),zlib=require('zlib'),crypto=require('crypto'),{createCanvas}=require('@napi-rs/canvas');
const R=path.resolve(__dirname,'..'),B=path.join(R,'reference/original-1.6.7/src/game'),D=path.resolve(process.env.WATCH_ORACLE_DIR||path.join(R,'reference/meadow-watch-1.6.7'));
fs.mkdirSync(D,{recursive:true});const context=vm.createContext({console,document:{createElement(){return createCanvas(1,1)}}}),cache=new Map();
function load(p){p=path.resolve(p);if(cache.has(p))return cache.get(p);const m=new vm.SourceTextModule(fs.readFileSync(p,'utf8'),{context,identifier:p});cache.set(p,m);return m;}
async function get(n){const m=load(path.join(B,n+'.js'));if(m.status==='unlinked')await m.link((s,r)=>load(path.resolve(path.dirname(r.identifier),s)));if(m.status!=='evaluated')await m.evaluate();return m.namespace;}
(async()=>{
 const {makeSystem}=await get('starsystem'),{assignRisk}=await get('patrol'),api=await get('meadow_watch'),{Planet}=await get('world'),{Ship}=await get('ship'),{meadowSites}=await get('prairie_sites');
 const risk=[],watch=[],motion=[];let systems=0,plans=0,wheels=0,drones=0,trace=0,synthetic=0,natural=0;
 const edges=[0,1,2,4,41,0x7fffffff,0x80000000,0xfffffffe,0xffffffff];
 function riskRow(bodies,start,seed){for(const b of bodies)b.danger=99;assignRisk(bodies,start,seed);risk.push([seed,start||'-',bodies.length,...bodies.flatMap(b=>[b.id,b.kind,b.type,b.seed,b.danger])].join(' '));}
 for(let i=0;i<1024;i++){
   const seed=i<edges.length?edges[i]:Math.imul(i,2654435761)>>>0,sys=makeSystem(seed);systems++;
   riskRow(sys.bodies.map(b=>({...b})),sys.inicio,seed);
   riskRow(sys.bodies.slice().reverse().map(b=>({...b})),sys.inicio,seed);
 }
 for(const seed of edges)for(let n=0;n<=6;n++)for(const type of ['garden','normal'])for(const start of ['P0','missing']){
   const bodies=Array.from({length:n},(_,i)=>({id:'P'+i,kind:i%3===2?'luna':'planeta',type,seed:(seed+i)>>>0}));riskRow(bodies,start,seed);
 }
 const reading=x=>({none:0,possible:1,yes:2}[x]);
 function fixture(p,f){if(!f)return;
   p.tiles.fill(0);p.heightMap.fill(44);p.surfaceY.fill(704);p.biomeMap.fill('PRAIRIE');p.spawnX=72;p.trees=[];p.sterile=false;
   for(let y=44;y<p.heightTiles;y++)p.tiles.fill(1,y*p.widthTiles,(y+1)*p.widthTiles);
   if(f===11)for(let y=37;y<44;y++)p.tiles[y*p.widthTiles+48]=1;
   if(f===12)for(let y=44;y<50;y++)for(let x=53;x<61;x++)p.tiles[y*p.widthTiles+x]=0;
   if(f===13)for(let x=0;x<p.widthTiles;x++)if(x%4!==0)p.biomeMap[x]='FOREST';
 }
 function emit(p,b,home,sites,f,mode){
   const body={...b},before=api.watchReading(body),q=api.watchPlan(body,p,home,sites),after=api.watchReading(body),again=api.watchPlan(body,p,{x:0,foot:0},[]);
   if(again!==q)throw Error('Original cache changed');
   const savedEmpty=api.watchReading(body,{patrol:{units:[]}}),savedYes=api.watchReading(body,{patrol:{units:[{id:'D/pradera/999',hp:0}]}}),savedNo=api.watchReading(body,{patrol:{units:[{id:'D/surface/0'}]}});
   const id=watch.length;
   watch.push([id,b.seed,b.type,p.widthTiles,256,f,b.kind,b.danger,home.x,home.foot,mode,sites.length,...sites.flatMap(s=>[s.tx,s.x,s.y]),+!!q,...(q?[q.id,+(q.kind==='wheel'),q.base,q.floor,q.phase,q.siteTx]:[]),reading(before),reading(after),reading(savedEmpty),reading(savedYes),reading(savedNo)].join(' '));
   if(q){plans++;q.kind==='wheel'?wheels++:drones++;f?synthetic++:natural++;
     if(mode===0&&b.kind==='planeta'&&b.danger===1){const field={p,robots:[]};api.addMeadowWatch(field,q);const a=field.robots[0];
       for(let t=0;t<=90;t++){const dt=[1/60,.033,.005,.08][t%4];if(t){a.clock+=dt;a.move(dt);}motion.push([id,t,dt,a.x,a.y,a.y0,a.clock,a.rx,a.ry,a.facing,a.spin||0,a.hp].join(' '));trace++;}
     }
   }
 }
 for(const type of ['garden','normal'])for(let seed=0;seed<(type==='garden'?80:8);seed++)for(const width of [256,448,704]){
   const b={kind:'planeta',type,seed,widthTiles:width,baseWidth:256},p=new Planet(b),ship=new Ship(p,p.spawnX+96),x=ship.berth(ship.x),home={x,foot:((x+(ship.doorFoot-ship.x))%p.width+p.width)%p.width},sites=meadowSites(p,b,x);
   for(const [kind,danger]of [['planeta',0],['planeta',1],['planeta',2],['luna',1]])for(let mode=0;mode<3;mode++)emit(p,{...b,kind,danger},home,mode===0?sites:mode===1?[]:sites.slice().reverse(),0,mode);
 }
 for(const seed of [...edges,...Array.from({length:40},(_,i)=>i+10)])for(const f of [10,11,12,13]){
   const b={kind:'planeta',type:'garden',seed,danger:1,widthTiles:128,baseWidth:256},p=new Planet(b);fixture(p,f);
   for(let mode=0;mode<4;mode++)emit(p,b,{x:400,foot:mode===3?776:418},mode===1?[]:(mode===2?[0,127,70,48]:[48,0,127,70]).map(tx=>({tx,x:(tx+.5)*16,y:704})),f,mode);
 }
 const hashes={};for(const [n,rows]of [['risk',risk],['watch',watch],['motion',motion]]){const data=zlib.gzipSync(rows.join('\n')+'\n',{level:9});fs.writeFileSync(path.join(D,n+'.txt.gz'),data);hashes[n]=crypto.createHash('sha256').update(data).digest('hex');}
 const manifest={authority:'unmodified original1.6.7 JS VM; catalogue policy only, not a native system generator',systems,riskCases:risk.length,watchCases:watch.length,plans,wheels,drones,natural,synthetic,motionRows:trace,hashes};fs.writeFileSync(path.join(D,'manifest.json'),JSON.stringify(manifest,null,2)+'\n');console.log('WATCH_ORACLE47',JSON.stringify(manifest));
})().catch(e=>{console.error(e);process.exit(1)});

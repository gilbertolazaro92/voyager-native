// Build-time oracle051: unmodified original vestige_sites + field_layout.homeHosts.
const fs=require('fs'),path=require('path'),vm=require('vm'),zlib=require('zlib'),crypto=require('crypto'),{createCanvas}=require('@napi-rs/canvas');
const R=path.resolve(__dirname,'..'),B=path.join(R,'reference/original-1.6.7/src/game'),D=path.resolve(process.env.VESTIGE_ORACLE_DIR||path.join(R,'reference/vestiges-1.6.7'));fs.mkdirSync(D,{recursive:true});
const context=vm.createContext({console,document:{createElement(){return createCanvas(1,1)}}}),cache=new Map();
function load(p){p=path.resolve(p);if(cache.has(p))return cache.get(p);const m=new vm.SourceTextModule(fs.readFileSync(p,'utf8'),{context,identifier:p});cache.set(p,m);return m;}
async function get(n){const m=load(path.join(B,n+'.js'));if(m.status==='unlinked')await m.link((s,r)=>load(path.resolve(path.dirname(r.identifier),s)));if(m.status!=='evaluated')await m.evaluate();return m.namespace;}
(async()=>{
 const g=await get('galaxy'),{Planet}=await get('world'),{Ship}=await get('ship'),field=await get('field_layout'),v=await get('vestige_sites');
 const systems=[],rows=[],fallbackRows=[],edges=[0,1,2,4,41,0x7fffffff,0x80000000,0xfffffffe,0xffffffff];let bodies=0,sites=0,cuts=0,savedCases=0,emptySaved=0,queries=0,fallbacks=0;
 function scene(sys,b){const planet=new Planet(b),ship=new Ship(planet,planet.spawnX+96);return {sistema:sys,cuerpo:b,planet,ship,...field.fieldLayout(sys,b,planet,ship)};}
 // Fresh mutable tile buffer and Ship receiver, immutable geometry/field descriptors shared.
 // No original functions are rewritten, exported or replaced by expected-value code.
 function fork(s){const p=Object.assign(Object.create(Object.getPrototypeOf(s.planet)),s.planet,{tiles:s.planet.tiles.slice()}),ship=Object.assign(Object.create(Object.getPrototypeOf(s.ship)),s.ship,{planet:p});return {...s,planet:p,ship};}
 for(let i=0;i<16;i++){
  const seed=i<edges.length?edges[i]:Math.imul(i,2654435761)>>>0,atlas=g.makeGalaxy(seed);
  for(const starId of ['G00','G'+String(i*7%31+1).padStart(2,'0')]){
   const kind=['normal','garden','scorched','frozen'][i%4],sys=g.chartedSystem(atlas.byId[starId],kind),preferred=v.sponsors(sys),first=scene(sys,sys.bodies[0]),hosts=field.homeHosts(first);
   for(const k of ['lab','dome'])fallbacks+=hosts[k]!==preferred[k];
   systems.push(JSON.stringify({seed,starId,kind,preferred,hosts}));
   for(const b of sys.bodies){
    bodies++;const s=scene(sys,b),home=starId==='G00'?hosts:{},generated=v.placeVestiges(fork(s),null,null,home);
    const entries=generated.map(q=>({kind:q.kind,tx:q.tx,ty:q.ty,token:q.id,loot:{taken:true}}));
    for(let mode=0;mode<11;mode++){
     let old=null,legacy=null;
     const valid={v:1,seed:sys.seed,body:b.id,sites:entries};
     if(mode===1)old={vestiges:valid};
     if(mode===2)old={vestiges:{...valid,sites:[]}};
     if(mode===3)old={vestiges:{...valid,v:'1'},excavado:`${Math.floor(b.widthTiles/2)}x140, -1x12, +3tailx2`,plantados:' 17:roble,999999999999999999999:abedul'},legacy={ship:{x:s.ship.x+500},player:{x:s.ship.x+900}};
     if(mode===4)old={vestiges:{...valid,seed:(sys.seed+1)>>>0},hab:{x:s.ship.x+1300}};
     if(mode===5)old={vestiges:{...valid,body:'P-foreign'}};
     if(mode===6)old={vestiges:{...valid,sites:[null,{kind:'bad',tx:2,ty:3},{kind:'lab',tx:-1,ty:0},...entries,...entries]}};
     if(mode===7)old={vestiges:{...valid,sites:[...entries,...entries,...entries,...entries]}};
     if(mode===8)old={excavado:Array.from({length:b.widthTiles},(_,k)=>`${k}x1`).join(',')};
     if(mode===9)old={vestiges:{...valid,sites:[{kind:'lab',tx:'1',ty:4},{kind:'dome',tx:0,ty:1e100},...entries]}};
     if(mode===10)old={excavado:['\u00a0-2x17','\ufeff+8x0'],plantados:123},legacy={excavado:'\t3e2x8,wrong,0x2,12garbagex1',plantados:'-5:roble'};
     const q=fork(s),before=q.planet.tiles.slice(),list=v.placeVestiges(q,old,legacy,home);q.ruins=list;q.planet.ruins=list;
     const edits=[];for(let k=0;k<before.length;k++)if(q.planet.tiles[k]!==before[k])edits.push([k,before[k],q.planet.tiles[k]]);
     const probes=[];
     for(const a of list)for(const [dx,dy]of [[0,0],[21.999,17.999],[22,0],[0,18],[-21.999,-17.999],[q.planet.width,0]]){
      q.player={x:a.doorX+dx,y:a.door+dy,onGround:true};q.inside=false;
      probes.push({x:q.player.x,y:q.player.y,ruin:v.ruinNear(q)?.id||null,cable:v.cableNear(q)});
     }
     const reserved=[],fixed=[];
     for(const a of list){for(const dx of [0,39.999,40,60.999,61,91])for(const pad of [0,30])reserved.push({x:a.x+dx,pad,result:v.reservedSurface(q.planet,a.x+dx,pad)});
      for(let dx=-4;dx<=4;dx++)for(const ty of [a.ty-1,a.ty,a.ty+1,a.ty+2])fixed.push({tx:a.tx+dx,ty,result:v.fixedFoot(q,a.tx+dx,ty)});
     }
     const rawCandidates=v.candidateKinds(sys,b,home),can=mode===0?['lab','dome'].map(k=>v.canHost(s,k,home)):null;
     rows.push(JSON.stringify({seed,starId,kind,id:b.id,mode,home,old,legacy,candidates:rawCandidates,can,list,edits,probes,reserved,fixed}));sites+=list.length;cuts+=edits.length;queries+=probes.length+reserved.length+fixed.length;savedCases+=[1,2,6,7,9].includes(mode);emptySaved+=mode===2&&list.length===0;
    }
   }
  }
 }
 // Explicit synthetic obstruction of the preferred LIVE body's vegetation. This exercises
 // fallback without claiming that this edited fixture is a naturally blocked world.
 for(const seed of [0,4,41,0xffffffff])for(const family of ['lab','dome']){
  const sys=g.chartedSystem(g.makeGalaxy(seed).byId.G00,'normal'),preferred=v.sponsors(sys),b=sys.porId[preferred[family]];
  if(b.widthTiles!==b.baseWidth)continue; // expanded live terrain is intentionally ignored
  const live=scene(sys,b);live.planet.trees=Array.from({length:b.widthTiles},(_,tx)=>({x:(tx+.5)*16,y:0,kind:'blocked',talado:0}));
  const hosts=field.homeHosts(live);if(hosts[family]===preferred[family])throw Error('Fallback fixture failed');
  fallbackRows.push(JSON.stringify({seed,family,id:b.id,preferred,hosts}));
 }
 const hashes={};for(const [name,lines]of [['systems',systems],['sites',rows],['fallbacks',fallbackRows]]){const data=zlib.gzipSync(lines.join('\n')+'\n',{level:9});fs.writeFileSync(path.join(D,name+'.jsonl.gz'),data);hashes[name]=crypto.createHash('sha256').update(data).digest('hex');}
 const manifest={authority:'unmodified original1.6.7 vestige_sites.js and field_layout.homeHosts; fresh tile-buffer forks only',systems:systems.length,bodies,cases:rows.length,siteOccurrences:sites,cutOccurrences:cuts,savedCases,emptySaved,queries,hostFallbacks:fallbacks,syntheticFallbackCases:fallbackRows.length,hashes};fs.writeFileSync(path.join(D,'manifest.json'),JSON.stringify(manifest,null,2)+'\n');console.log('VESTIGES_ORACLE51',JSON.stringify(manifest));
})().catch(e=>{console.error(e);process.exit(1)});

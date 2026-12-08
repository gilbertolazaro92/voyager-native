// Development-only oracle: executes UNMODIFIED original galaxy/surface_extent/world modules.
const fs=require('fs'),path=require('path'),vm=require('vm'),zlib=require('zlib'),crypto=require('crypto'),{createCanvas}=require('@napi-rs/canvas');
const R=path.resolve(__dirname,'..'),B=path.join(R,'reference/original-1.6.7/src/game'),D=path.resolve(process.env.GALAXY_ORACLE_DIR||path.join(R,'reference/galaxy-1.6.7'));fs.mkdirSync(D,{recursive:true});
const context=vm.createContext({console,document:{createElement(){return createCanvas(1,1)}}}),cache=new Map();
function load(p){p=path.resolve(p);if(cache.has(p))return cache.get(p);const m=new vm.SourceTextModule(fs.readFileSync(p,'utf8'),{context,identifier:p});cache.set(p,m);return m;}
async function get(n){const m=load(path.join(B,n+'.js'));if(m.status==='unlinked')await m.link((s,r)=>load(path.resolve(path.dirname(r.identifier),s)));if(m.status!=='evaluated')await m.evaluate();return m.namespace;}
(async()=>{
 const g=await get('galaxy'),h=await get('surface_extent'),{Planet}=await get('world'),atlas=[],systems=[],surfaces=[],restores=[],terrain=[];
 const edges=[0,1,2,4,41,0x7fffffff,0x80000000,0xfffffffe,0xffffffff];let stars=0,fares=0,expansions=0,locks=0,tiles=0;
 const copy=x=>JSON.parse(JSON.stringify(x));
 for(let n=0;n<64;n++){
  const seed=n<edges.length?edges[n]:Math.imul(n,2654435761)>>>0;
  for(const count of [4,5,8,12,0,20,4.5,null]){
   const a=g.makeGalaxy(seed,count);stars+=a.stars.length;
   const costs=a.stars.map(s=>a.stars.map(t=>g.fare(s,t)));fares+=a.stars.length**2;
   atlas.push(JSON.stringify({seed,count,atlas:a,costs,bearings:a.stars.map(s=>g.bearing(a,s))}));
  }
  const a=g.makeGalaxy(seed);
  for(let k=0;k<4;k++){
   const star=a.stars[(n*7+k*9)%a.stars.length],kind=['normal','garden','frozen','scorched'][k],raw=g.systemFor(star,kind);
   systems.push(JSON.stringify({star,kind,raw,charted:g.chartedSystem(star,kind)}));
   for(let mode=0;mode<20;mode++){
    const records={},loading=mode<10?null:{cuerpo:mode===19?'missing':raw.bodies[(n+mode)%raw.bodies.length].id,entry:{v:1}};
    raw.bodies.forEach((b,i)=>{
     const max=b.kind==='planeta'?Math.min(1024,b.widthTiles+({mediano:96,grande:192,enorme:320}[b.tamano]||0)):b.widthTiles;
     const good={v:1,seed:b.seed,w:max};
     if(mode===1)records[b.id]=null;
     if(mode===2)records[b.id]={};
     if(mode===3)records[b.id]={surface:good};
     if(mode===4)records[b.id]={surface:{...good,seed:(b.seed+1)>>>0}};
     if(mode===5)records[b.id]={surface:{...good,w:max+1}};
     if(mode===6)records[b.id]={surface:{...good,v:'1'}};
     if(mode===7)records[b.id]={surface:{...good,seed:String(b.seed)}};
     if(mode===8)records[b.id]={surface:{...good,w:String(max)}};
     if(mode===9)records[b.id]=[];
     if(loading&&b.id===loading.cuerpo){loading.entry.surface=good;if(mode===11)loading.entry.v=2;if(mode===12)loading.entry.surface.v='1';if(mode===13)loading.entry.surface.seed=0-b.seed;if(mode===14)records[b.id]=null;if(mode===15)records[b.id]={surface:good};if(mode===16)loading.entry=null;if(mode===17)loading.entry.v='1';if(mode===18)loading.entry.surface.w=b.widthTiles;}
    });
    const resolved=g.chartedSystem(star,kind,records,loading),again=h.resolveSurfaces(copy(resolved),records,loading,loading?resolved.porId[loading.cuerpo]?.id||resolved.inicio:null);
    // Only widths/base widths mutate; serialize compact results and derived budgets.
    const describe=s=>s.bodies.map(b=>({id:b.id,baseWidth:b.baseWidth,width:b.widthTiles,proposed:h.proposedWidth(s,b),stamp:h.surfaceStamp(b),added:h.addedSpan(b),field:h.fieldBudget(b),vestige:h.vestigeBudget(b),quotas:[0,1,2,7,19,31.5,-3].map(v=>h.scaledQuota(v,b))}));
    const result=describe(resolved);expansions+=result.filter(x=>x.added>0).length;locks+=Object.keys(records).length;
    surfaces.push(JSON.stringify({star,kind,mode,records,loading,result,again:describe(again)}));
    if(mode===0&&terrain.length<24){
     const b=resolved.bodies.find(b=>b.widthTiles>b.baseWidth);
     if(b){const p=new Planet(b);tiles+=p.tiles.length;terrain.push(JSON.stringify({star,kind,id:b.id,width:b.widthTiles,base:b.baseWidth,name:p.name,seed:p.seed,type:p.type,spawnX:p.spawnX,spawnY:p.spawnY,sea:p.seaLevelTile,tilesHex:Buffer.from(p.tiles).toString('hex'),surface:Array.from(p.surfaceY),heights:Array.from(p.heightMap),biomes:p.biomeMap}));}
    }
   }
  }
  for(let mode=0;mode<16;mode++){
   let save={galaxy:{v:1,system:mode%2?'G01':'G00',away:{G00:{a:1},G01:{a:2},G02:[],G03:null,G04:7,G05:{nested:{value:n}},G99:{bad:true},constructor:{bad:true}},mark:'G03'}};
   if(mode===1)save=null;if(mode===2)save={};if(mode===3)save.galaxy.v='1';if(mode===4)save.galaxy.v=2;if(mode===5)save.galaxy.system='constructor';if(mode===6)save.galaxy.system='G99';if(mode===7)save.galaxy.system=null;if(mode===8)save.galaxy.away=null;if(mode===9)save.galaxy.away=[];if(mode===10)save.galaxy.away={G02:{},G31:{last:true},G32:{outside:true}};if(mode===11)save.galaxy=null;if(mode===12)save.galaxy.system='__proto__';if(mode===13)save.galaxy.system='G31';if(mode===14)save.galaxy.system=0;
   const result=g.restoreChart(seed,save),mark=[null,false,0,'','G03',{id:'G04'}][mode%6],state=g.chartState({starId:result.here,distant:result.away,navMark:mark});
   restores.push(JSON.stringify({seed,save,result,mark,state}));
  }
 }
 const hashes={};for(const [name,lines]of [['atlas',atlas],['systems',systems],['surfaces',surfaces],['restores',restores],['terrain',terrain]]){const data=zlib.gzipSync(lines.join('\n')+'\n',{level:9});fs.writeFileSync(path.join(D,name+'.jsonl.gz'),data);hashes[name]=crypto.createHash('sha256').update(data).digest('hex');}
 const manifest={authority:'unmodified original1.6.7 galaxy.js/surface_extent.js/world.Planet',atlases:atlas.length,stars,farePairs:fares,systems:systems.length,horizonCases:surfaces.length,expandedOccurrences:expansions,recordLocks:locks,restores:restores.length,terrain:terrain.length,tiles,hashes};fs.writeFileSync(path.join(D,'manifest.json'),JSON.stringify(manifest,null,2)+'\n');console.log('GALAXY_ORACLE49',JSON.stringify(manifest));
})().catch(e=>{console.error(e);process.exit(1)});

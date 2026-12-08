// Build-time authority: unmodified original1.6.7 makeSystem, makeYard, makeFortress and projection.
const fs=require('fs'),path=require('path'),vm=require('vm'),zlib=require('zlib'),crypto=require('crypto'),{createCanvas}=require('@napi-rs/canvas');
const R=path.resolve(__dirname,'..'),B=path.join(R,'reference/original-1.6.7/src/game'),D=path.resolve(process.env.CATALOG_ORACLE_DIR||path.join(R,'reference/catalog-1.6.7'));fs.mkdirSync(D,{recursive:true});
const context=vm.createContext({console,document:{createElement(){return createCanvas(1,1)}}}),cache=new Map();
function load(p){p=path.resolve(p);if(cache.has(p))return cache.get(p);const m=new vm.SourceTextModule(fs.readFileSync(p,'utf8'),{context,identifier:p});cache.set(p,m);return m;}
async function get(n){const m=load(path.join(B,n+'.js'));if(m.status==='unlinked')await m.link((s,r)=>load(path.resolve(path.dirname(r.identifier),s)));if(m.status!=='evaluated')await m.evaluate();return m.namespace;}
(async()=>{const api=await get('starsystem'),yard=await get('yard_plan'),{STELLAR}=await get('galaxy'),{Planet}=await get('world'),watch=await get('meadow_watch');
const edges=[0,1,2,4,41,0x7fffffff,0x80000000,0xfffffffe,0xffffffff],rows=[],maps=[],forts=[],surfaces=[];let bodies=0,fallbacks=0,stations=0,fortCount=0,watchPlans=0;
const profiles=[null,...STELLAR.map(p=>({...p,name:p.type,port:false})),...STELLAR.map(p=>({...p,name:p.type,port:true})),{name:'NARROW',color:'#abc123',inner:.499,outer:.501,port:false}];
for(let i=0;i<512;i++)for(let mode=0;mode<profiles.length;mode++){
 const seed=i<edges.length?edges[i]:Math.imul(i,2654435761)>>>0,profile=profiles[mode],initial=['normal','garden','desert','barren','scorched','frozen','regolith'][i%7],s=api.makeSystem(seed,initial,profile);
 if(s.bodies.some(b=>b.kind==='luna'&&b.ang===.67&&b.speed===1.1))fallbacks++;
 const ids=api.visitables(s).map(b=>b.id),resolve=['',s.inicio,'P0','S0','missing','__proto__','constructor',s.bodies[s.bodies.length-1].id].map(id=>[id,api.cuerpoInicial(s,id).id]);
 rows.push(JSON.stringify({seed,initial,mode,profile,system:s,visitables:ids,resolve}));bodies+=s.bodies.length;if(s.yard)stations++;
 if(mode===0)for(const b of s.bodies){if(!(i<12||(i<128&&b.kind==='planeta'&&b.type==='garden'&&b.danger===1)))continue;
   const p=new Planet(b),q=watch.watchPlan(b,p);if(q)watchPlans++;
   surfaces.push(JSON.stringify({systemSeed:seed,bodyId:b.id,name:p.name,width:p.widthTiles,seed:p.seed,type:p.type,spawnX:p.spawnX,spawnY:p.spawnY,sea:p.seaLevelTile,tilesHex:Buffer.from(p.tiles).toString('hex'),surface:Array.from(p.surfaceY),heights:Array.from(p.heightMap),biomes:p.biomeMap,watch:q}));
 }
 if(i<24||i%32===0)for(const [w,h]of [[240,135],[320,180],[480,270],[481,271],[960,540]])for(const t of [0,.016,123.456,1000000,-12.5]){const lay=api.layout(s,w,h);maps.push(JSON.stringify({seed,mode,w,h,t,layout:lay,positions:api.visitables(s).map(b=>({id:b.id,...api.posEnMapa(s,b,t,lay)}))}));}
 if(mode===0&&i<128)for(const b of s.bodies.filter(b=>b.kind==='planeta')){const f=yard.makeFortress(b,seed);forts.push(JSON.stringify({systemSeed:seed,bodySeed:b.seed,bodyId:b.id,bodyName:b.name,station:f,services:Object.keys(f.nodes).map(id=>[id,yard.yardService(id,f)?.panel||'']),recycler:yard.recyclerRoom(f)}));fortCount++;}
}
// Search the real generator for rare no-moon fallback; do not synthesize a fake catalogue.
for(let seed=0;fallbacks===0&&seed<50000;seed++){
 const s=api.makeSystem(seed);if(!s.bodies.some(b=>b.kind==='luna'&&b.ang===.67&&b.speed===1.1))continue;
 rows.push(JSON.stringify({seed,initial:'normal',mode:0,profile:null,system:s,visitables:api.visitables(s).map(b=>b.id),resolve:[['',api.cuerpoInicial(s,'').id]]}));fallbacks++;bodies+=s.bodies.length;stations++;
}
const hashes={};for(const [name,lines]of [['systems',rows],['maps',maps],['forts',forts],['surfaces',surfaces]]){const data=zlib.gzipSync(lines.join('\n')+'\n',{level:9});fs.writeFileSync(path.join(D,name+'.jsonl.gz'),data);hashes[name]=crypto.createHash('sha256').update(data).digest('hex');}
const manifest={authority:'unmodified original1.6.7 starsystem/orbital_climate/describeSystem/yard_plan/fortress/patrol',systems:rows.length,bodies,stations,fortressPlans:fortCount,projections:maps.length,rareFallbacks:fallbacks,surfaces:surfaces.length,watchPlans,hashes};fs.writeFileSync(path.join(D,'manifest.json'),JSON.stringify(manifest,null,2)+'\n');console.log('CATALOG_ORACLE48',JSON.stringify(manifest));
})().catch(e=>{console.error(e);process.exit(1)});

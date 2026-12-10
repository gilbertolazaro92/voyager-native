//151 Build-time untouched1750 galaxy/system/profile and RAW surface recipe oracle.
const fs=require('fs'),path=require('path'),vm=require('vm'),crypto=require('crypto'),zlib=require('zlib');
const B=path.resolve(process.argv[2]),D=path.resolve(process.argv[3]);if(fs.existsSync(D))throw Error('Refuse overwrite');const cache=new Map(),ctx=vm.createContext({console,Uint8Array,Uint16Array,Uint32Array,Int16Array,Float32Array,Float64Array,TextEncoder,TextDecoder});
function load(p){p=path.resolve(p);if(!p.startsWith(B+path.sep))throw Error('Outside original');if(cache.has(p))return cache.get(p);let m=new vm.SourceTextModule(fs.readFileSync(p,'utf8'),{identifier:p,context:ctx});cache.set(p,m);return m;}
async function get(n){let m=load(path.join(B,n));if(m.status==='unlinked')await m.link((s,r)=>load(path.resolve(path.dirname(r.identifier),s)));if(m.status!=='evaluated')await m.evaluate();return m.namespace;}
const sha=b=>crypto.createHash('sha256').update(b).digest('hex');
function signature(p){let h=14695981039346656037n;const byte=b=>h=BigInt.asUintN(64,(h^BigInt(b))*1099511628211n),u32=n=>{for(let i=0;i<4;++i)byte((n>>>(i*8))&255)},f64=n=>{let b=Buffer.alloc(8);b.writeDoubleLE(n);for(let v of b)byte(v)};for(let c of Buffer.from('VYW1'))byte(c);u32(p.seed);u32(p.widthTiles);u32(p.heightTiles);f64(p.spawnX);f64(p.spawnY);for(let b of p.tiles)byte(b);for(let f of p.surfaceY){let b=Buffer.alloc(4);b.writeFloatLE(f);u32(b.readUInt32LE());}return h.toString();}
(async()=>{const g=await get('src/game/galaxy.js'),h=await get('src/game/surface_extent.js'),ore=await get('src/game/supply_logic.js'),{Planet}=await get('src/game/world.js');const rows=[],keys=new Set();let cases=0;
for(const root of [0,1,41,12345,2147483648,4294967295])for(const star of g.makeGalaxy(root).stars){
 const raw=g.systemFor(star,'normal');let usable=raw.bodies.find(b=>!b.fortress&&b.kind==='planeta'&&h.proposedWidth(raw,b)>b.widthTiles)||raw.bodies[0];
 const seal={v:1,seed:usable.seed,w:Math.min(1024,usable.widthTiles+({mediano:96,grande:192,enorme:320}[usable.tamano]||0))};
 for(const mode of ['fresh','historical','null','stamp','wrongSeed','wrongWidth','loading','oldLoading','foreign']){
  let records={},loading=null,current=usable.id;let stamp={...seal};if(mode==='wrongSeed')stamp.seed=(stamp.seed+1)>>>0;if(mode==='wrongWidth')stamp.w++;
  if(['historical','null','stamp','wrongSeed','wrongWidth'].includes(mode))records[usable.id]=mode==='null'?null:mode==='historical'?{}:{surface:stamp};
  if(mode==='loading')loading={entry:{v:1,surface:seal}};if(mode==='oldLoading')loading={entry:{surface:seal}};
  if(mode==='foreign')records['FOREIGN/P0']={surface:seal};
  const s=h.resolveSurfaces(structuredClone(raw),records,loading,current);
  rows.push({kind:'resolve',root,star:star.i,mode,records,loading,current,bodies:s.bodies.map(b=>({id:b.id,width:b.widthTiles,base:b.baseWidth,field:h.fieldBudget(b),vestige:h.vestigeBudget(b),quota:ore.veinQuota(s,b),scaled:h.scaledQuota(1,b)}))});cases++;
  if(mode!=='fresh'||root!==41)continue;
  for(const b of s.bodies){if(b.fortress)continue;let key=b.kind+'/'+b.type+'/'+b.tamano+'/'+(b.widthTiles>b.baseWidth);if(keys.has(key))continue;keys.add(key);const p=new Planet({seed:b.seed,widthTiles:b.widthTiles,baseWidth:b.baseWidth,type:b.type,name:b.name});rows.push({kind:'surface',root,star:star.i,body:b.id,width:b.widthTiles,base:b.baseWidth,signature:signature(p)});}
 }
}
fs.mkdirSync(D,{recursive:true});fs.writeFileSync(path.join(D,'oracle.jsonl.gz'),zlib.gzipSync(rows.map(x=>JSON.stringify(x)).join('\n').replace(/\\n/g,'\n')+'\n',{level:9}));
fs.writeFileSync(path.join(D,'provenance.json'),JSON.stringify({guide:'1.7.50',scope:'Untouched surface_extent resolveSurfaces/proposedWidth + supply_logic veinQuota + natural Planet tiles/float32/spawn. Six roots/all32 stars. Historical/null/stamp/wrong stamp/committed loading/foreign star records. No browser saves, fieldLayout parity, fortress or extra vestige implementation.',rows:rows.length,cases,surfaces:keys.size,source_sha256:Object.fromEntries([...cache.keys()].sort().map(p=>[path.relative(B,p),sha(fs.readFileSync(p))]))},null,2)+'\n');console.log('HORIZONS155_ORIGINAL1750_PASS rows='+rows.length+' cases='+cases+' surfaces='+keys.size+' modules='+cache.size);})().catch(e=>{console.error(e);process.exitCode=1});

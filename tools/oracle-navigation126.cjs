//126 Build-time oracle from unmodified source1.7.37. No native output used.
const fs=require('fs'),path=require('path'),vm=require('vm'),crypto=require('crypto');
const B=path.resolve(process.argv[2]),D=path.resolve(process.argv[3]);
if(fs.existsSync(D))throw Error('Do not overwrite oracle');
const cache=new Map(),ctx=vm.createContext({console,Uint8Array,Uint16Array,Int16Array,Float32Array,Float64Array,TextEncoder,TextDecoder});
function load(p){p=path.resolve(p);if(!p.startsWith(B+path.sep))throw Error('Import outside reference');if(cache.has(p))return cache.get(p);const m=new vm.SourceTextModule(fs.readFileSync(p,'utf8'),{identifier:p,context:ctx});cache.set(p,m);return m;}
(async()=>{
 const m=load(path.join(B,'src/game/starsystem.js'));await m.link((s,r)=>load(path.resolve(path.dirname(r.identifier),s)));await m.evaluate();let rows=[];
 const seeds=[0,1,2,41,12345,2147483647,2147483648,4294967294,4294967295,...Array.from({length:16},(_,i)=>Math.imul(i+3,2654435761)>>>0)];
 for(const seed of seeds)for(const initial of ['normal','garden','desert','barren','scorched','frozen','regolith']){
  const s=m.namespace.makeSystem(seed,initial);for(const b of s.bodies)rows.push([seed,initial,s.inicio,b.id,b.kind,b.seed,b.type,b.zone,b.temperatureC,b.widthTiles,+!!b.fortress,+b.hasAtmosphere,b.parent||'-',s.yard?.id||'-'].join('\t'));
 }
 fs.mkdirSync(D,{recursive:true});const data=rows.join('\n')+'\n',sha=b=>crypto.createHash('sha256').update(b).digest('hex');fs.writeFileSync(path.join(D,'bodies.tsv'),data);
 fs.writeFileSync(path.join(D,'provenance.json'),JSON.stringify({guide:'1.7.37',scope:'Natural identity/type/zone/temperature/width/parent + fortress classifier + hasAtmosphere and ordinary station id only. NOT star-profile/render/physics/fortress gameplay parity.',systems:seeds.length*7,rows:rows.length,sha256:sha(data),source_sha256:Object.fromEntries([...cache.keys()].sort().map(p=>[path.relative(B,p),sha(fs.readFileSync(p))]))},null,2)+'\n');
 console.log('NAVIGATION126_ORIGINAL137_ORACLE_PASS systems='+seeds.length*7+' bodies='+rows.length);
})().catch(e=>{console.error(e);process.exitCode=1});

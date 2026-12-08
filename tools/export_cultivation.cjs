// Literal original Planet methods, with explicit world geometry fixtures. No original modifications.
const fs=require('fs'),path=require('path'),vm=require('vm'),zlib=require('zlib'),crypto=require('crypto');
const R=path.resolve(__dirname,'..'),B=path.join(R,'reference/original-1.6.7/src/game'),D=path.join(R,'reference/cultivation-1.6.7');fs.mkdirSync(D,{recursive:true});
const ctx=vm.createContext({console}),cache=new Map();
function load(p){p=path.resolve(p);if(cache.has(p))return cache.get(p);let m=new vm.SourceTextModule(fs.readFileSync(p,'utf8'),{context:ctx,identifier:p});cache.set(p,m);return m;}
(async()=>{
 const m=load(path.join(B,'world.js'));await m.link((s,r)=>load(path.resolve(path.dirname(r.identifier),s)));await m.evaluate();
 const {Planet}=m.namespace,plant=Planet.prototype.plantar,grow=Planet.prototype.updateTrees;
 let state=260167;function rand(n){state=(Math.imul(state,1664525)+1013904223)>>>0;return Math.floor(state/4294967296*n)}
 let operations=[],growth=[];
 const kinds=['roble','cactus','abeto','muerto','cristal','seco'],biomes=['TEMPLATE','DESERT','TUNDRA','VOLCANIC','CRYSTAL','BARREN','PRAIRIE','HOT_WASTE','ICE_WASTE','REGOLITH'];
 for(let i=0;i<12000;i++){
  const seed=rand(4294967296),b=rand(10),soil=rand(18),sterile=rand(9)===0,occupied=rand(4)===0,cut=rand(2),tx=rand(160)-64,x=((tx%32)+32)%32,y=10+rand(20),kind=i%3===0?kinds[rand(6)]:null;
  const fake={seed,sterile,widthTiles:32,heightMap:Array(32).fill(y),surfaceY:Array(32).fill(y*16),biomeMap:Array(32).fill(biomes[b]),tileAt(){return soil},trees:occupied?[{x:x*16+8,talado:cut}]:[]};
  const t=plant.call(fake,tx,kind);
  operations.push([seed,b,soil,+sterile,+occupied,cut,tx,y,kind||'-',+!!t,...(t?[t.x,t.y,t.kind,t.bloques,t.alto,t.ancho,t.variante,t.fase,t.t,t.plantado,t.talado]:[])].join(' '));
 }
 for(let i=0;i<18000;i++){
  const phase=rand(3),cut=rand(5)===0?1:0,time=[0,13.99,14,33.99,34][rand(5)],dt=[0,1/60,.01,.1,14,34,100][rand(7)],t={fase:phase,t:time,talado:cut};grow.call({trees:[t]},dt);
  growth.push([phase,cut,time,dt,t.fase,t.t].join(' '));
 }
 for(const[n,rows]of [['planting',operations],['growth',growth]])fs.writeFileSync(path.join(D,n+'.gz'),zlib.gzipSync(rows.join('\n')+'\n',{level:9}));
 const hash=s=>crypto.createHash('sha256').update(s).digest('hex');let report={planting:operations.length,growth:growth.length,reference:'Unmodified original world.js Planet.prototype.plantar/updateTrees; fixture geometry/biomes/occupancy; actual original makeRng. No browser or art adapters.',method_sha256:{plantar:hash(plant.toString()),updateTrees:hash(grow.toString())},source_sha256:{},corpus_sha256:{}};
 for(const f of ['world.js','util.js'])report.source_sha256[f]=hash(fs.readFileSync(path.join(B,f)));
 for(const f of ['planting.gz','growth.gz'])report.corpus_sha256[f]=hash(fs.readFileSync(path.join(D,f)));
 fs.writeFileSync(path.join(D,'report.json'),JSON.stringify(report,null,2)+'\n');console.log(JSON.stringify(report,null,2));
})().catch(e=>{console.error(e);process.exit(1)});

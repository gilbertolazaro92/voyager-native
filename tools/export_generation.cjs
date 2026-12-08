// Build-time oracle: unmodified 1.6.7 Planet and util; no Node dependency at runtime.
const fs=require('fs'),path=require('path'),vm=require('vm');
const R=path.resolve(__dirname,'..'),base=path.join(R,'reference/original-1.6.7/src/game'),ctx=vm.createContext({console}),cache=new Map();
function load(p){p=path.resolve(p);if(cache.has(p))return cache.get(p);const m=new vm.SourceTextModule(fs.readFileSync(p,'utf8'),{context:ctx,identifier:p});cache.set(p,m);return m;}
(async()=>{let m=load(path.join(base,'world.js'));await m.link((s,r)=>load(path.resolve(path.dirname(r.identifier),s)));await m.evaluate();const {Planet}=m.namespace,u=cache.get(path.join(base,'util.js')).namespace;
let cases=[];
for(let type of ['normal','desert','barren','garden','scorched','frozen','regolith'])for(let seed of [0,1,12345,4294967295])cases.push({seed,type,widthTiles:256});
for(let widthTiles of [16,64,128,320,512,704])cases.push({seed:987654321,type:'garden',widthTiles});
for(let type of ['normal','garden','scorched','frozen'])cases.push({seed:2147483648,type,widthTiles:704,baseWidth:320});
for(let opts of [{seed:42,type:'normal',widthTiles:192,airTiles:64,groundTiles:48},{seed:876,type:'desert',widthTiles:384,airTiles:180,groundTiles:120},{seed:4294967294,type:'garden',widthTiles:128,airTiles:200,groundTiles:64},{seed:9282,type:'normal',widthTiles:257},{seed:745,type:'garden',widthTiles:321},{seed:4294967295,type:'regolith',widthTiles:32,airTiles:32,groundTiles:32}])cases.push(opts);
const D=path.join(R,'reference/generation');fs.mkdirSync(D,{recursive:true});let manifest=[],total=0;
for(let [i,opts] of cases.entries()){
 const p=new Planet(opts),id='planet-'+String(i).padStart(2,'0'),header=Buffer.alloc(32);header.write('VYW1');[p.seed,p.widthTiles,p.heightTiles].forEach((v,i)=>header.writeUInt32LE(v,4+4*i));header.writeDoubleLE(p.spawnX,16);header.writeDoubleLE(p.spawnY,24);let heights=Buffer.alloc(p.widthTiles*4);p.surfaceY.forEach((v,i)=>heights.writeFloatLE(v,i*4));fs.writeFileSync(path.join(D,id+'.bin'),Buffer.concat([header,Buffer.from(p.tiles),heights]));
 let lines=[p.name,String(p.seaLevelTile),String(p.spawnTileX),String(p.sterile?1:0)];
 for(let x=0;x<p.widthTiles;x++)lines.push([p.heightMap[x],p.biomeMap[x],p.bandMap[x]].join(' '));
 lines.push(String(p.trees.length));for(let t of p.trees)lines.push([t.x,t.y,t.kind,t.bloques,t.alto,t.ancho,t.variante.toPrecision(17),t.talado,t.fase,t.t,t.plantado].join(' '));
 lines.push(String(p.plants.length));for(let t of p.plants)lines.push([t.x,t.y,t.kind,t.drop??'-',t.variante.toPrecision(17),t.talado].join(' '));
 fs.writeFileSync(path.join(D,id+'.txt'),lines.join('\n')+'\n');
 manifest.push([id,p.seed,p.widthTiles,p.baseWidth,p.airTiles,p.groundTiles,p.type].join(' '));total+=p.tiles.length;
}
fs.writeFileSync(path.join(D,'manifest.txt'),manifest.join('\n')+'\n');
// Baseline identity protects existing saves from silently regenerating different terrain.
const baseline=fs.readFileSync(path.join(D,'planet-02.bin'));let hash=14695981039346656037n;for(let byte of baseline){hash^=BigInt(byte);hash=BigInt.asUintN(64,hash*1099511628211n)}
fs.writeFileSync(path.join(R,'src/generation_reference.hpp'),'#pragma once\n// Generated from unmodified 1.6.7 Planet seed12345, VYW1 canonical byte stream.\n#include <cstdint>\nnamespace vy::generation { inline constexpr uint64_t INITIAL_WORLD_FNV1A64 = 0x'+hash.toString(16)+'ULL; }\n');
let vectors=[];for(let seed of [0,1,12345,2147483648,4294967295])for(let x of [-8192.375,-33.5,-1,-.001,0,.13,.5,1,127.99,256,704.125])for(let y of [-234.125,0,37.6]){
 vectors.push(['noise1',x,y,seed,u.valueNoise1(x,seed).toPrecision(17)].join(' '));vectors.push(['fbm1',x,y,seed,u.fbm1(x,seed,5,2.1,.5).toPrecision(17)].join(' '));vectors.push(['fbm2',x,y,seed,u.fbm2(x,y,seed,5,2.1,.5).toPrecision(17)].join(' '));}
fs.writeFileSync(path.join(D,'noise.txt'),vectors.join('\n')+'\n');console.log(`Exported ${cases.length} original planets: ${total} tiles plus full profiles/biomes/bands/spawn/initial vegetation, ${vectors.length} utility vectors.`);
})().catch(e=>{console.error(e);process.exit(1)});

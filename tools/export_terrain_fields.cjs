// Original per-planet Strata oracle. Exports only numeric fields and selected raster pages.
const fs=require('fs'),path=require('path'),vm=require('vm'),{createCanvas}=require('@napi-rs/canvas');
const R=path.resolve(__dirname,'..'),base=path.join(R,'reference/original-1.6.7/src/game'),ctx=vm.createContext({console,document:{createElement(){return createCanvas(1,1)}}}),cache=new Map();
function load(p){p=path.resolve(p);if(cache.has(p))return cache.get(p);let code=fs.readFileSync(p,'utf8');if(p.endsWith('/land_strata.js'))code+='\nexport {inks};';const m=new vm.SourceTextModule(code,{context:ctx,identifier:p});cache.set(p,m);return m;}
function u32(n){let b=Buffer.alloc(4);b.writeUInt32LE(n>>>0);return b;}
(async()=>{let m=load(path.join(base,'land_strata.js'));await m.link((s,r)=>load(path.resolve(path.dirname(r.identifier),s)));await m.evaluate();const {Strata,inks}=m.namespace,{Planet,BIOMES}=cache.get(path.join(base,'world.js')).namespace;const ids=Object.keys(BIOMES);let D=path.join(R,'reference/terrain-generation');fs.mkdirSync(D,{recursive:true});fs.writeFileSync(path.join(D,'inks.bin'),Buffer.concat(inks().map(a=>Buffer.from(a))));let count=0,pages=0;
for(let row of fs.readFileSync(path.join(R,'reference/generation/manifest.txt'),'utf8').trim().split('\n')){
 let [id,seed,width,baseWidth,air,ground,type]=row.split(' ');let p=new Planet({seed:+seed,widthTiles:+width,baseWidth:+baseWidth,airTiles:+air,groundTiles:+ground,type}),s=new Strata(p);s.caves.patch(0,0);
 let parts=[Buffer.from('VYF1'),u32(p.widthTiles),u32(p.heightTiles)];for(let arr of [s.top,s.bound])for(let v of arr)parts.push(u32(v));parts.push(Buffer.from(p.biomeMap.map(b=>ids.indexOf(b))),Buffer.from(s.caves.folio));for(let x=0;x<p.width;x++)parts.push(Buffer.from(s.caves.palette(x).flat()));fs.writeFileSync(path.join(D,id+'.bin'),Buffer.concat(parts));
 // Full generated pages: surface/cave/seam and partial right/bottom pages, before/after a mined shaft.
 let coords=[[0,Math.floor(p.heightMap[0]/4)],[Math.floor(p.spawnTileX/4),Math.floor(p.heightMap[p.spawnTileX]/4)],[Math.floor((p.widthTiles-1)/4),Math.floor(p.heightMap[p.widthTiles-1]/4)+2],[Math.floor((p.widthTiles-1)/4),Math.floor((p.heightTiles-1)/4)]];let gold=[],n=0;
 for(let changed of [0,1]){if(changed){const surface=p.heightMap[0];for(let y=surface;y<Math.min(p.heightTiles-2,surface+8);y++)p.mine(0,y);}for(let detail of [1,2,3]){s.detail=detail;for(let [cx,cy] of coords){let c=s.bake(cx,cy);if(!c)continue;let data=c.getContext('2d').getImageData(0,0,c.width,c.height).data;gold.push(u32(detail),u32(cx),u32(cy),u32(changed),u32(c.width),u32(c.height),Buffer.from(data));n++;}}}
 fs.writeFileSync(path.join(D,id+'-pages.bin'),Buffer.concat([Buffer.from('VYG2'),u32(n),...gold]));pages+=n;count++;
}
console.log(`Exported ${count} original per-planet terrain fields + universal inks and ${pages} raster pages (pristine/mined, 3 details, seam/partial edges).`);
})().catch(e=>{console.error(e);process.exit(1)});

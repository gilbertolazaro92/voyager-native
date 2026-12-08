//122 NEW independent1.6.14 sampled terrain oracle. Never overwrites historical corpora.
const fs=require('fs'),path=require('path'),vm=require('vm'),crypto=require('crypto'),{createCanvas}=require('@napi-rs/canvas');
const R=path.resolve(__dirname,'..'),D=path.join(R,'reference/terrain122'),base=path.join(R,'reference/original-1.6.14/src/game');
const context=vm.createContext({console,document:{createElement(){return createCanvas(1,1)}}}),cache=new Map();
function load(p){p=path.resolve(p);if(!cache.has(p))cache.set(p,new vm.SourceTextModule(fs.readFileSync(p,'utf8'),{context,identifier:p}));return cache.get(p);}
function u32(n){const b=Buffer.alloc(4);b.writeUInt32LE(n>>>0);return b;}
const sha=b=>crypto.createHash('sha256').update(b).digest('hex');
(async()=>{if(fs.existsSync(D))throw Error('Oracle122 already exists: inspect, never overwrite');fs.mkdirSync(D);const m=load(path.join(base,'land_strata.js'));await m.link((s,r)=>load(path.resolve(path.dirname(r.identifier),s)));await m.evaluate();const {Strata}=m.namespace,{Planet,BIOMES}=cache.get(path.join(base,'world.js')).namespace;
 const names=Object.keys(BIOMES),cases=[];let pages=0;
 for(const [index,type]of ['normal','desert','barren','garden','scorched','frozen','regolith'].entries()){
  const p=new Planet({seed:index===6?0xffffffff:27+index,widthTiles:35,baseWidth:35,airTiles:64,groundTiles:49,type}),top=Array.from(p.heightMap),s=new Strata(p),parts=[Buffer.from('VYT122A\n'),u32(p.seed),u32(p.widthTiles),u32(p.heightTiles)];
  for(const n of top)parts.push(u32(n));parts.push(Buffer.from(p.biomeMap.map(b=>names.indexOf(b))),Buffer.from(p.tiles));
  const coords=[[0,Math.floor(top[0]/4)],[Math.floor(p.spawnTileX/4),Math.floor(top[p.spawnTileX]/4)],[8,Math.floor(top[34]/4)+2],[8,Math.floor((p.heightTiles-1)/4)]];
  const samples=[];
  for(let changed=0;changed<2;++changed){if(changed)for(const x of [0,34])for(let y=top[x];y<Math.min(top[x]+9,p.heightTiles-2);++y)p.mine(x,y);
   parts.push(Buffer.from(p.tiles));const frames=[];
   for(const detail of [1,2,3]){s.detail=detail;for(const [cx,cy]of coords){const c=s.bake(cx,cy)||createCanvas(Math.min(64,p.width-cx*64),Math.min(64,p.height-cy*64));frames.push(u32(detail),u32(cx),u32(cy),u32(c.width),u32(c.height),Buffer.from(c.getContext('2d').getImageData(0,0,c.width,c.height).data));samples.push({changed,detail,cx,cy,w:c.width,h:c.height});}}
   parts.push(u32(samples.length/(changed+1)),...frames);
  }
  const n=type+'.bin',b=Buffer.concat(parts);fs.writeFileSync(path.join(D,n),b);pages+=samples.length;cases.push({file:n,sha256:sha(b),bytes:b.length,samples});
 }
 const sources=Object.fromEntries([...cache.keys()].sort().map(p=>[path.relative(R,p),sha(fs.readFileSync(p))]));
 fs.writeFileSync(path.join(D,'manifest.json'),JSON.stringify({version:'1.6.14',kind:'NEW122 independent originalJS fields+RGBA sampled pages, not regenerated historical terrain-generation corpus',renderer:'@napi-rs/canvas; unpremultiplied RGBA transparent channels may differ; compare alpha exact, RGB opaque exact, translucent bounded like historical native tests',types:7,pages,biomeNames:names,sources,cases},null,2)+'\n');console.log('TERRAIN122_ORIGINAL_114_EXPORTED types=7 pages='+pages);
})().catch(e=>{console.error(e);process.exitCode=1;});

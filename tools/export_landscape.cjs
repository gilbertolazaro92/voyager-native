// Build-time oracle only. Executes unmodified original art, no JS in native runtime.
const fs=require('fs'),path=require('path'),vm=require('vm'),zlib=require('zlib');
const {createCanvas}=require('@napi-rs/canvas');
const R=path.resolve(__dirname,'..'),base=path.join(R,'reference/original-1.6.7/src/game');
const context=vm.createContext({console,document:{createElement(){return createCanvas(1,1)}}}),cache=new Map();
function load(p){p=path.resolve(p);if(cache.has(p))return cache.get(p);const m=new vm.SourceTextModule(fs.readFileSync(p,'utf8'),{context,identifier:p});cache.set(p,m);return m;}
function u(n){const b=Buffer.alloc(4);b.writeUInt32LE(n>>>0);return b;}
function raster(c){const raw=Buffer.from(c.getContext('2d').getImageData(0,0,c.width,c.height).data),zip=zlib.deflateSync(raw,{level:9});return [u(c.width),u(c.height),u(zip.length),zip];}
(async()=>{
 for(const name of ['land_horizon','vegetation']){let m=load(path.join(base,name+'.js'));await m.link((s,r)=>load(path.resolve(path.dirname(r.identifier),s)));await m.evaluate();}
 const {Panorama}=cache.get(path.join(base,'land_horizon.js')).namespace,{drawPlant}=cache.get(path.join(base,'vegetation.js')).namespace,{Planet}=cache.get(path.join(base,'world.js')).namespace;
 const families=['meadow','woods','dunes','mesa','taiga','glacier','regolith','regHot','regIce'];
 const dir=path.join(R,'reference/landscape-generation');fs.mkdirSync(dir,{recursive:true});let bands=0,plants=0;
 for(const row of fs.readFileSync(path.join(R,'reference/generation/manifest.txt'),'utf8').trim().split('\n')){
 const [id,seed,widthTiles,baseWidth,airTiles,groundTiles,type]=row.split(' '),p=new Planet({seed:+seed,widthTiles:+widthTiles,baseWidth:+baseWidth,airTiles:+airTiles,groundTiles:+groundTiles,type}),pano=new Panorama(p,false),parts=[Buffer.from('VYL1'),u(27),u(p.plants.length)];
 for(const f of families)for(let l=0;l<3;l++){let b=pano.band(f,l);parts.push(u(b.cycles),u(parseInt(b.bottom.slice(1),16)),...raster(b.img));bands++;}
 for(const t of p.plants){const c=createCanvas(23,17);drawPlant(c.getContext('2d'),t,11,15);parts.push(...raster(c));plants++;}
 fs.writeFileSync(path.join(dir,id+'.bin'),Buffer.concat(parts));
 }
 const parts=[Buffer.from('VYE1')];let count=0;
 for(const kind of ['hierba','matorral','liquen','hongo','cristalillo','hueso'])for(const x of [0,8,65520])for(const variante of [0,.00001,.499999,.5,.500001,.999999]){const c=createCanvas(23,17);drawPlant(c.getContext('2d'),{kind,x,variante},11,15);parts.push(...raster(c));count++;}
 fs.writeFileSync(path.join(dir,'edges.bin'),Buffer.concat([parts[0],u(count),...parts.slice(1)]));
 console.log(`Original 1.6.7 landscape oracle: ${bands} bands, ${plants} generated plants, ${count} edge cases; compressed RGBA.`);
})().catch(e=>{console.error(e);process.exit(1)});

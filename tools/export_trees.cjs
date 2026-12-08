// Original 1.6.7 tree drawing oracle, build-time only; no algorithm modifications.
const fs=require('fs'),path=require('path'),vm=require('vm'),zlib=require('zlib'),{createCanvas}=require('@napi-rs/canvas');
const R=path.resolve(__dirname,'..'),base=path.join(R,'reference/original-1.6.7/src/game');
const ctx=vm.createContext({console,document:{createElement(){return createCanvas(1,1)}}}),cache=new Map();
function load(p){p=path.resolve(p);if(cache.has(p))return cache.get(p);let code=fs.readFileSync(p,'utf8');if(p.endsWith('/land_flora.js'))code+='\nexport {library, treeCache, roots};';let m=new vm.SourceTextModule(code,{context:ctx,identifier:p});cache.set(p,m);return m;}
function u(n){let b=Buffer.alloc(4);b.writeUInt32LE(n>>>0);return b;}
function compressed(raw){const b=zlib.deflateSync(raw,{level:9});return [u(raw.length),u(b.length),b];}
function raster(c){return [u(c.width),u(c.height),...compressed(Buffer.from(c.getContext('2d').getImageData(0,0,c.width,c.height).data))];}
(async()=>{
 for(const name of ['vegetation']){let m=load(path.join(base,name+'.js'));await m.link((s,r)=>load(path.resolve(path.dirname(r.identifier),s)));await m.evaluate();}
 const flora=cache.get(path.join(base,'land_flora.js')).namespace,{drawTree}=cache.get(path.join(base,'vegetation.js')).namespace,{Planet}=cache.get(path.join(base,'world.js')).namespace;
 const D=path.join(R,'reference/tree-generation');fs.mkdirSync(D,{recursive:true});let count=0,edges=0;
 function art(t,forest){const parts=[];if(['roble','abeto','cactus'].includes(t.kind)){
 const sh=flora.plantShape(t,forest?'TEMPLATE':'PRAIRIE'),m=sh.m;parts.push(u(1),u(sh.W),u(sh.H),u(sh.x0),u(sh.y0),u(m.ax),u(m.ay),...raster(m.img),u(!!m.wind));if(m.wind)parts.push(...raster(m.wind));
 for(const windy of [false,true]){const c=createCanvas(sh.W,sh.H),dc=c.getContext('2d');dc.imageSmoothingEnabled=false;dc.drawImage(windy&&m.wind||m.img,0,0,sh.W,sh.H);parts.push(...raster(c));}
 const hit=Buffer.alloc(sh.W*sh.H);for(let y=0;y<sh.H;y++)for(let x=0;x<sh.W;x++)hit[y*sh.W+x]=+flora.botanicalHit(sh,x-sh.x0+.25,y-sh.y0+.25);parts.push(...compressed(hit));
 }else{const high=Math.max(4,Math.round(t.alto*[.26,.62,1][t.fase])),wide=Math.max(3,Math.round(t.ancho*[.26,.62,1][t.fase])),c=createCanvas(wide+12,high+8),ax=Math.floor((wide+12)/2),ay=high+4;drawTree(c.getContext('2d'),t,ax,ay);parts.push(u(0),u(ax),u(ay),...raster(c));}return parts;}
 for(const row of fs.readFileSync(path.join(R,'reference/generation/manifest.txt'),'utf8').trim().split('\n')){
 const [id,seed,widthTiles,baseWidth,airTiles,groundTiles,type]=row.split(' '),p=new Planet({seed:+seed,widthTiles:+widthTiles,baseWidth:+baseWidth,airTiles:+airTiles,groundTiles:+groundTiles,type});flora.library.clear();flora.treeCache.clear();const parts=[Buffer.from('VYT1'),u(p.trees.length)];for(const t of p.trees){parts.push(...art(t,p.biomeAt(t.x)==='TEMPLATE'));count++;}fs.writeFileSync(path.join(D,id+'.bin'),Buffer.concat(parts));
 const rootParts=[Buffer.from('VYR1'),u(p.trees.filter(t=>['roble','abeto','cactus'].includes(t.kind)).length*6)];
 for(const changed of [false,true]){if(changed)for(const t of p.trees)for(let j=0;j<2;j++)p.mine(Math.floor(t.x/16),Math.floor(t.y/16)+j);
 for(const t of p.trees)if(['roble','abeto','cactus'].includes(t.kind))for(const fase of [0,1,2]){const c=createCanvas(64,36);flora.roots(c.getContext('2d'),p,{...t,fase},32,2);rootParts.push(...raster(c));}}
 fs.writeFileSync(path.join(D,id+'-roots.bin'),Buffer.concat(rootParts));
 }
 // Reset original caches for each independent edge sample, preserving the zero-variant quirk.
 const parts=[Buffer.from('VYB1')];
 for(const kind of ['roble','abeto','cactus','muerto','cristal','seco'])for(const fase of [0,1,2])for(const variante of [0,.00001,.249999,.25,.499999,.5,.749999,.75,.999999])for(const alto of [32,64,96])for(const forest of [false,true]){
 flora.library.clear();flora.treeCache.clear();parts.push(...art({kind,fase,variante,alto,ancho:Math.round(alto*(kind==='cactus'?.42:.62))},forest));edges++;}
 fs.writeFileSync(path.join(D,'edges.bin'),Buffer.concat([parts[0],u(edges),...parts.slice(1)]));
 // Expose the original cache-order quirk, not an invented correction of it.
 const order=[Buffer.from('VYO1')];for(const first of [0,.00001]){flora.library.clear();flora.treeCache.clear();for(const variante of [first,first===0?.00001:0])order.push(...art({kind:'roble',fase:2,variante,alto:64,ancho:40},false));}fs.writeFileSync(path.join(D,'order.bin'),Buffer.concat(order));
 console.log(`Original 1.6.7 trees: ${count} generated trees /44 planets; ${edges} independent edge samples, base/wind/scaled/masks + zero-variant cache order.`);
})().catch(e=>{console.error(e);process.exit(1)});

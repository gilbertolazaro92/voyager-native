//135 Original137 land_flora/vegetation through pinned Canvas1.2.1, build-time QA.
const fs=require('fs'),path=require('path'),vm=require('vm'),zlib=require('zlib'),crypto=require('crypto'),{createCanvas}=require('@napi-rs/canvas');
const B=path.resolve(process.argv[2]),D=path.resolve(process.argv[3]);if(fs.existsSync(D))throw Error('Never overwrite corpus');
const cache=new Map(),ctx=vm.createContext({console,document:{createElement(){return createCanvas(1,1);}},Uint8Array,Uint16Array,Uint32Array,Int16Array,Float32Array,Float64Array});
function load(p){p=path.resolve(p);if(!p.startsWith(B+path.sep))throw Error('External import');if(cache.has(p))return cache.get(p);let code=fs.readFileSync(p,'utf8');if(p.endsWith('/land_flora.js'))code+='\nexport {library};';const m=new vm.SourceTextModule(code,{identifier:p,context:ctx});cache.set(p,m);return m;}
function u(n){const b=Buffer.alloc(4);b.writeUInt32LE(n>>>0);return b;}function f(n){const b=Buffer.alloc(8);b.writeDoubleLE(n);return b;}
function zipped(raw){const out=zlib.deflateSync(raw,{level:9});return [u(raw.length),u(out.length),out];}
(async()=>{
 const root=new vm.SourceTextModule('import * as flora from "./land_flora.js";import {drawVegetation,beginTreeBreak} from "./vegetation.js";export {flora,drawVegetation,beginTreeBreak};',{identifier:path.join(B,'src/game/__canopy135__.js'),context:ctx});await root.link((s,r)=>load(path.resolve(path.dirname(r.identifier),s)));await root.evaluate();const {flora,drawVegetation,beginTreeBreak}=root.namespace;
 const cases=[];let falling=0;const kinds=['roble','abeto','cactus'];
 for(const kind of kinds)for(const fase of [0,1,2])for(const variante of [0,.00001,.249999,.25,.499999,.5,.75,.999999])for(const forest of [false,true])for(const time of [-1e12,-.5,0,.125,.499999,.5,1,1.5,2,1e12])for(const wind of [-38,-7.000001,-7,0,7,7.000001,38]){
  let t={kind,fase,variante,alto:64,ancho:40,x:200,y:300},p={biomeAt:()=>forest?'TEMPLATE':'PRAIRIE'},sh=flora.plantShape(t,p.biomeAt(t.x)),command;
  const c={imageSmoothingEnabled:true,drawImage(img,...args){if(command)throw Error('Duplicate whole image');command={wind:!!sh.m.wind&&img===sh.m.wind,args};}};flora.canopy(c,p,t,200,300,time,wind,false);if(c.imageSmoothingEnabled!==false||!command)throw Error('Nearest original canopy command');cases.push([kind,fase,variante,+forest,time,wind,+command.wind,...command.args].join('\t'));
  // The same time/wind MUST reach both original sections during a real break.
  if(fase===2&&variante===.5&&time>=0&&time<2){let images=[];Object.assign(p,{width:1024,trees:[t]});beginTreeBreak(t,time,1);let spy={save(){},restore(){},translate(){},rotate(){},beginPath(){},rect(){},clip(){},drawImage(img){images.push(img);}};drawVegetation(spy,p,0,0,674,time+.12,wind,false);const expect=(()=>{let img;flora.canopy({drawImage(q){img=q;}},p,t,0,0,time+.12,wind,false);return img;})();if(images.length!==2||images.some(img=>img!==expect))throw Error('Original breaking tree did not share current canopy');falling++;}
 }
 const parts=[Buffer.from('VYC5')];let count=0;
 // Clear only oracle-owned original cache between independent samples, matching
 // historical treeTests zero-variant policy. Append export exposes cache, no logic edits.
 for(const kind of kinds)for(const fase of [0,1,2])for(const variante of [0,.00001,.249999,.25,.5,.999999])for(const alto of [32,64,96])for(const forest of [false,true]){
  flora.library.clear();const t={kind,fase,variante,alto,ancho:40,x:200,y:300},sh=flora.plantShape(t,forest?'TEMPLATE':'PRAIRIE');parts.push(u(kinds.indexOf(kind)),u(fase),f(variante),u(alto),u(+forest),u(sh.W),u(sh.H),u(sh.x0),u(sh.y0),u(!!sh.m.wind));
  for(const windy of [false,true]){const c=createCanvas(sh.W,sh.H),dc=c.getContext('2d');dc.imageSmoothingEnabled=false;dc.drawImage(windy&&sh.m.wind||sh.m.img,0,0,sh.W,sh.H);parts.push(...zipped(Buffer.from(dc.getImageData(0,0,sh.W,sh.H).data)));}
  const mask=Buffer.alloc(sh.W*sh.H);for(let y=0;y<sh.H;y++)for(let x=0;x<sh.W;x++)mask[y*sh.W+x]=+flora.botanicalHit(sh,x-sh.x0+.25,y-sh.y0+.25);parts.push(...zipped(mask));count++;
 }
 fs.mkdirSync(D,{recursive:true});fs.writeFileSync(path.join(D,'cases.tsv'),cases.join('\n')+'\n');fs.writeFileSync(path.join(D,'rasters.bin'),Buffer.concat([parts[0],u(count),...parts.slice(1)]));let hashes={};for(const p of [...cache.keys()].sort())hashes[path.relative(B,p)]=crypto.createHash('sha256').update(fs.readFileSync(p)).digest('hex');const provenance={guide:'1.7.37',canvas:require('@napi-rs/canvas/package.json').version,scope:'Original canopy selected image/geometry/nearest and breaking sections current time/wind; original scaled still/wind rasters and STATIC botanical selection mask. Only appended export of library for independent fixtures. NOT browser global parity.',source_sha256:hashes,rows:{cases:cases.length,breaking:falling,rasters:count}};fs.writeFileSync(path.join(D,'provenance.json'),JSON.stringify(provenance,null,2)+'\n');console.log('CANOPY135_ORIGINAL137_ORACLE_PASS',JSON.stringify(provenance.rows));
})().catch(e=>{console.error(e);process.exit(1);});

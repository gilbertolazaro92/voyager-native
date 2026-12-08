// Build-only independent oracle. Actual original galaxy/bearings, no canvas or runtimeJS.
const fs=require('fs'),path=require('path'),vm=require('vm'),crypto=require('crypto'),zlib=require('zlib');
const R=path.resolve(__dirname,'..'),B=path.join(R,'reference/original-1.6.11/src/game'),D=path.join(R,'reference/stellar-1.6.11');fs.mkdirSync(D,{recursive:true});
const ctx=vm.createContext({console}),cache=new Map();
function load(p){p=path.resolve(p);if(cache.has(p))return cache.get(p);const n=path.basename(p);let m;
 // Irrelevant dependency leaves are explicitly denied, never used to produce results.
 if(n==='surface_extent.js')m=new vm.SyntheticModule(['resolveSurfaces'],function(){this.setExport('resolveSurfaces',()=>{throw Error('not part of this oracle')})},{context:ctx,identifier:p});
 else if(n==='starsystem.js')m=new vm.SyntheticModule(['makeSystem','cuerpoInicial'],function(){for(const k of ['makeSystem','cuerpoInicial'])this.setExport(k,()=>{throw Error('not part of this oracle')})},{context:ctx,identifier:p});
 else m=new vm.SourceTextModule(fs.readFileSync(p,'utf8'),{context:ctx,identifier:p});cache.set(p,m);return m;}
(async()=>{const root=new vm.SourceTextModule("import * as g from './galaxy.js';import * as b from './bearings.js';export {g,b};",{context:ctx,identifier:path.join(B,'oracle66.js')});await root.link((s,r)=>load(path.resolve(path.dirname(r.identifier),s)));await root.evaluate();const{g,b}=root.namespace;
 const ui=fs.readFileSync(path.join(B,'galaxy_ui.js'),'utf8'),layout=ui.slice(ui.indexOf('  const wide ='),ui.indexOf('  fill(c, "#192f3c"',ui.indexOf('  const wide ='))),projection=ui.slice(ui.indexOf('  const scale = Math.min'),ui.indexOf('  for (let j =',ui.indexOf('  const scale = Math.min')));
 const project=vm.runInContext('(function(w,h,home){'+layout+projection+'return {X,Y,pw,ph,scale,ax,ay};})',ctx);
 const rows=[],put=(...v)=>rows.push(v.join(' '));let gRows=0,fRows=0,pRows=0;
 for(let n=0;n<72;n++){const seed=n<8?[0,1,4,11,2147483647,2147483648,4294967294,4294967295][n]:Math.imul(n,2654435761)>>>0,count=n<64?4:12,a=g.makeGalaxy(seed,count);put('G',seed,count,JSON.stringify(a));gRows++;
  const pr=project(480,270,a.stars[0]);for(const s of a.stars){put('P',s.x,s.y,pr.ax(s.x),pr.ay(s.y),pr.scale);pRows++;}
  for(const from of a.stars)for(const to of a.stars){put('F',seed,count,from.i,to.i,b.firstLeg(a,from,to)?.i??-1,b.nextPort(a,from,to)?.i??-1,g.fare(from,to)??-1);fRows++;}
 }
 const data=Buffer.from(rows.join('\n')+'\n');fs.writeFileSync(path.join(D,'vectors.txt.gz'),zlib.gzipSync(data,{level:9}));const sha=p=>crypto.createHash('sha256').update(fs.readFileSync(p)).digest('hex');let source={};for(const n of ['galaxy.js','bearings.js','galaxy_ui.js','starsystem.js','reactor_model.js','util.js'])source[n]=sha(path.join(B,n));const manifest={authority:'Unmodified original1.6.11 galaxy.js + bearings.js executed as modules. Projection expressions extracted verbatim from galaxy_ui.renderGalaxy. Unused system/surface dependencies are denied stubs.',galaxies:gRows,pairs:fRows,projections:pRows,rows:rows.length,uncompressedBytes:data.length,source,files:{'vectors.txt.gz':sha(path.join(D,'vectors.txt.gz'))}};fs.writeFileSync(path.join(D,'manifest.json'),JSON.stringify(manifest,null,2)+'\n');console.log(JSON.stringify(manifest));})().catch(e=>{console.error(e);process.exit(1)});

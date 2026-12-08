// QA only: calls unmodified 1.6.7 render.js methods; records data and fillRect commands.
// No Canvas shim/rasterizer is used: no rounding tolerance for geometry/color commands.
const fs=require('fs'),path=require('path'),vm=require('vm'),zlib=require('zlib');
const R=path.resolve(__dirname,'..'),base=path.join(R,'reference/original-1.6.7/src/game');
const context=vm.createContext({console}),cache=new Map();
function load(p){p=path.resolve(p);if(cache.has(p))return cache.get(p);const m=new vm.SourceTextModule(fs.readFileSync(p,'utf8'),{context,identifier:p});cache.set(p,m);return m;}
function u(v){const b=Buffer.alloc(4);b.writeUInt32LE(v>>>0);return b;}
function d(v){const b=Buffer.alloc(8);b.writeDoubleLE(v);return b;}
function color(s){return parseInt(s.slice(1),16);}
function packed(name,parts){const raw=Buffer.concat(parts);fs.writeFileSync(name,Buffer.concat([u(raw.length),zlib.deflateSync(raw,{level:9})]));}
(async()=>{
 const m=load(path.join(base,'render.js'));await m.link((s,r)=>load(path.resolve(path.dirname(r.identifier),s)));await m.evaluate();
 const P=m.namespace.PlanetRenderer,biomes=Object.keys(cache.get(path.join(base,'world.js')).namespace.BIOMES);
 const effects=load(path.resolve(base,'../core/effects.js'));await effects.link((s,r)=>load(path.resolve(path.dirname(r.identifier),s)));await effects.evaluate();const presets=effects.namespace.GRAPHICS_PRESETS;
 // The constructor's setup parameters; invoke original methods without unrelated terrain/canvas initialization.
 const options=[];for(const row of fs.readFileSync(path.join(R,'reference/generation/manifest.txt'),'utf8').trim().split('\n'))options.push({seed:+row.split(' ')[1],w:480,h:270});
 for(const seed of [0,1,12345,4294967295,2147483648,0x51ed270b,(0x51ed270b-7)>>>0,0x9e3779b9])for(const [w,h] of [[12,17],[267,150],[640,360],[1600,900],[2048,1080]])options.push({seed,w,h});
 const dir=path.join(R,'reference/atmosphere-generation');fs.mkdirSync(dir,{recursive:true});
 const fields=options.map(({seed,w,h})=>{const p=Object.create(P.prototype);p.planet={seed};p.w=w;p.h=h;p.stars=p.buildStars(Math.max(w,1600),Math.max(h,900),150,seed);p.starsFar=p.buildStars(Math.max(w,1600),Math.max(h,900),90,seed+7);p.clouds=p.buildClouds();return p;});
 const meta=[Buffer.from('VYA1'),u(options.length)];
 for(let i=0;i<options.length;i++){
  const {seed,w,h}=options[i],p=fields[i];meta.push(u(seed),u(w),u(h));
  for(const list of [p.stars,p.starsFar]){meta.push(u(list.length));for(const s of list)meta.push(u(s.x),u(s.y),u(color(s.c)),u(s.b));}
  const clouds=p.clouds.flat();meta.push(u(clouds.length));
  for(let layer=0;layer<p.clouds.length;layer++)for(const c of p.clouds[layer]){meta.push(u(layer),u(c.cupulas.length),...[c.x,c.y,c.w,c.par,c.vel].map(d));for(const v of c.cupulas)meta.push(d(v.dx),d(v.dy),d(v.r));}
 }
 packed(path.join(dir,'metadata.bin.z'),meta);
 class Recorder{
  constructor(){this.globalAlpha=1;this.fillStyle='#000000';this.stack=[];this.rects=[];}
  save(){this.stack.push([this.globalAlpha,this.fillStyle]);}
  restore(){[this.globalAlpha,this.fillStyle]=this.stack.pop();}
  fillRect(x,y,w,h){this.rects.push([x,y,w,h,color(this.fillStyle),this.globalAlpha]);}
 }
 const draws=[];let rects=0;
 // Every seed/type manifest entry and every boundary-size case; six presets each.
 for(let i=0;i<options.length;i++)for(let q=0;q<12;q++){
  const p=fields[i],initial=options[i],variant=(i+q)%6;
  // syncSize/resize must NOT rebuild clouds/stars. Exercise both size changes and same-size draw.
  const [w,h]=variant%2 ? [640,360]:[initial.w,initial.h];p.resize(w,h);
  const camX=[0,8,1272,-4096.25,1e7,-.001][variant],camY=[0,1024.75,-900.5,1e7,-.001,234][variant],time=[0,123.5,86400,-15,1e6,.01][variant];
  const a=(i+q)%biomes.length,b=(a+3)%biomes.length,t=[0,.019999,.02,.5,.99999,1][variant],fade=[0,.02,.020001,.5,1,.8][variant],alpha=[0,.01,.010001,.4,1,.9][variant];
  // presets is an object extracted by export_reference; normalize without changing values.
  const preset=Array.isArray(presets)?presets[q%6]:Object.values(presets)[q%6];
  p.setPreset(q<6 ? preset : {...preset,wind:false});const ctx=new Recorder();
  if(alpha>.01){ctx.globalAlpha=alpha;p.drawStars(ctx,p.starsFar,camY*.02,.55);p.drawStars(ctx,p.stars,camY*.05,1);ctx.globalAlpha=1;}
  p.drawClouds(ctx,camX,time,{a:biomes[a],b:biomes[b],t},fade);
  const head=[u(i),u(q),u(w),u(h),u(a),u(b),...[camX,camY,time,t,fade,alpha].map(d),u(ctx.rects.length)];
  for(const [x,y,rw,rh,c,al]of ctx.rects)head.push(d(x),d(y),d(rw),d(rh),u(c),d(al));draws.push(...head);rects+=ctx.rects.length;
 }
 packed(path.join(dir,'draw.bin.z'),[Buffer.from('VYD1'),u(options.length*12),...draws]);
 const report={source:'Unmodified render.js buildStars/buildClouds/drawStars/drawClouds; setPreset/resize; recorded fillRect commands, not Canvas rasterization',metadata_cases:options.length,manifest_planets:44,stars:options.length*240,clouds:options.length*18,draw_cases:options.length*12,rectangles:rects,dimensions:options.map(o=>[o.w,o.h]).filter((v,i,a)=>a.findIndex(x=>String(x)===String(v))===i)};
 fs.writeFileSync(path.join(dir,'report.json'),JSON.stringify(report,null,2)+'\n');console.log(JSON.stringify(report));
})().catch(e=>{console.error(e);process.exit(1)});

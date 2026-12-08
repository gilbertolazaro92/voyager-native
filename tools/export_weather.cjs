// Actual original Weather/environment/environment_ink modules, no source modifications.
const fs=require('fs'),path=require('path'),vm=require('vm'),zlib=require('zlib'),crypto=require('crypto');
const R=path.resolve(__dirname,'..'),B=path.join(R,'reference/original-1.6.7/src/game'),D=path.join(R,'reference/weather-1.6.7');fs.mkdirSync(D,{recursive:true});
const ctx=vm.createContext({console}),cache=new Map();function load(p){p=path.resolve(p);if(cache.has(p))return cache.get(p);const m=new vm.SourceTextModule(fs.readFileSync(p,'utf8'),{context:ctx,identifier:p});cache.set(p,m);return m;}
async function get(f){const m=load(path.join(B,f));if(m.status==='unlinked')await m.link((s,r)=>load(path.resolve(path.dirname(r.identifier),s)));if(m.status!=='evaluated')await m.evaluate();return m.namespace;}
function rgb(s){if(s[0]==='#')return [1,3,5].map(i=>parseInt(s.slice(i,i+2),16));return s.match(/\d+/g).map(Number);}
(async()=>{
 const {Weather}=await get('weather.js'),env=await get('environment.js'),badge=await get('environment_ink.js'),assets=await get('assets.js');assets.installAssets({font:JSON.parse(fs.readFileSync(path.join(R,'reference/startup.json'))).font});
 let r=270167;function rand(n){r=(Math.imul(r,1664525)+1013904223)>>>0;return Math.floor(r/4294967296*n)}
 const names=['TEMPLATE','DESERT','TUNDRA','VOLCANIC','CRYSTAL','BARREN','PRAIRIE','HOT_WASTE','ICE_WASTE','REGOLITH'];
 let out=[],roofs=[],badges=[],snapshots=0,primitives=0;
 for(let ep=0;ep<12;ep++){
  const seed=[0,1,0x5bf03635,4294967295,12345,rand(4294967296)][ep%6],cols=ep%2?256:32,w=[480,320,640][ep%3],h=[270,180,360][ep%3];
  const surface=Array.from({length:cols},(_,i)=>(10+i%7)*16),p={seed,width:cols*16,surfaceAt(x){return surface[Math.floor((((x%this.width)+this.width)%this.width)/16)]}};
  const f=new Weather(p,w,h);let calls=640,actual=f.rng;f.rng=()=>{calls++;return actual()};out.push(['E',seed,cols,w,h].join(' '));
  for(let tick=0;tick<900;tick++){
   const dt=[1/60,1/30,.1,.5,1,5][rand(6)],camX=rand(cols*160)/10-32,camY=rand(3800)/10-40,a=(ep+Math.floor(tick/90))%10,b=(a+1)%10,t=[0,.02,.02000001,.25,.5,1][rand(6)],limit=[0,24,48,80,116,164,220][rand(7)],rw=tick%71===0?[240,480,960][rand(3)]:0,rh=rw?rw*9/16:0;
   if(rw)f.resize(rw,rh);const mix={a:names[a],b:names[b],t};f.update(dt,camX,camY,mix,limit);
   let rects=[],canvas={globalAlpha:1,fillStyle:'#ffffff',stack:[],save(){this.stack.push([this.globalAlpha,this.fillStyle])},restore(){[this.globalAlpha,this.fillStyle]=this.stack.pop()},fillRect(x,y,w,h){rects.push([x,y,w,h,...rgb(this.fillStyle),this.globalAlpha])}};
   const sample=tick%10===0||tick===899;if(sample){f.draw(canvas,mix,camX,camY);snapshots++;primitives+=rects.length;}
   let base=(seed^0x5bf03635)>>>0;base=base||1;
   out.push(['S',dt,camX,camY,a,b,t,limit,rw,rh,f.t,f.proximo,+f.activo,f.intensidad,f.viento,['lluvia','arena','nieve','ceniza','cristal','polvo'].indexOf(f.tipo),(base+Math.imul(calls,0x6d2b79f5))>>>0,sample?160:0,rects.length].join(' '));
   if(sample)for(const p of f.particulas)out.push([p.x,p.y,p.vx,p.vy,+p.vivo,p.tam,p.alto,+p.luz].join(' '));
   for(const q of rects)out.push(q.join(' '));
  }
 }
 for(let i=0;i<12000;i++){
  let x=[0,1,8,15.999999,511.9,512,-.1,rand(51200)/100][rand(8)],w=[1,16,31,48][rand(4)],h=[20,49.6][rand(2)],y=rand(70000)/100,rows=Array.from({length:32},()=>rand(30)),solid=Array.from({length:32},()=>rand(5)!==0),p={widthTiles:32,heightMap:rows,tileAt(c){return solid[c]?3:0}},eva={x,y,w,h},phase=['outside','approach','boarding','closing','ready','opening','disembark','landed'][rand(8)],aboard=['ready','landed'].includes(phase);
  let s={planet:p,player:eva,ship:{phase,aboard},yard:false,inside:null};roofs.push([x,y,w,h,phase,+aboard,+env.hasRoof(p,eva),env.exposureAt(s),...rows,...solid.map(Number)].join(' '));
 }
 for(const key of ['exposed','covered','sealed'])for(const es of [true,false]){
  let rects=[],canvas={fillStyle:'#ffffff',fillRect(x,y,w,h){rects.push([x,y,w,h,...rgb(this.fillStyle)])}},labels=es?{suitOpen:'Expuesto',suitRoof:'A cubierto',suitSeal:'Sellado'}:{suitOpen:'Exposed',suitRoof:'Sheltered',suitSeal:'Sealed'};let box=badge.exposureBadge(canvas,key,{t(k){return labels[k]}},0,0);
  badges.push([key,+es,box.w,rects.length].join(' '));for(const q of rects)badges.push(q.join(' '));
 }
 for(const[n,lines]of [['trace',out],['roofs',roofs],['badges',badges]])fs.writeFileSync(path.join(D,n+'.gz'),zlib.gzipSync(lines.join('\n')+'\n',{level:9}));
 const hash=x=>crypto.createHash('sha256').update(x).digest('hex'),report={episodes:12,steps:10800,particle_snapshots:snapshots,draw_primitives:primitives,roof_cases:12000,badges:6,reference:'Actual unmodified Weather/environment/environment_ink modules. Geometry fixtures and recording Canvas2D adapter; original font and makeRng. Original constructor consumes640 RNG samples.',source_sha256:{},corpus_sha256:{}};
 for(const f of ['weather.js','environment.js','environment_ink.js','assets.js','panel_ink.js','util.js'])report.source_sha256[f]=hash(fs.readFileSync(path.join(B,f)));
 for(const f of ['trace.gz','roofs.gz','badges.gz'])report.corpus_sha256[f]=hash(fs.readFileSync(path.join(D,f)));
 fs.writeFileSync(path.join(D,'report.json'),JSON.stringify(report,null,2)+'\n');console.log(JSON.stringify(report,null,2));
})().catch(e=>{console.error(e);process.exit(1)});

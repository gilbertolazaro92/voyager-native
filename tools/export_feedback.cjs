// Original 1.6.7 execution via VM. Synthetic imports only supply fixture World/constants.
const fs=require('fs'),path=require('path'),vm=require('vm'),zlib=require('zlib'),crypto=require('crypto');
const R=path.resolve(__dirname,'..'),B=path.join(R,'reference/original-1.6.7/src'),D=path.join(R,'reference/feedback-1.6.7');fs.mkdirSync(D,{recursive:true});
const hash=b=>crypto.createHash('sha256').update(b).digest('hex');
let seed=1;const math=Object.create(Math);math.random=()=>{seed=(seed+0x6d2b79f5)>>>0;let t=seed;t=Math.imul(t^(t>>>15),t|1);t^=t+Math.imul(t^(t>>>7),t|61);return ((t^(t>>>14))>>>0)/4294967296};
const ctx=vm.createContext({Math:math,console}),cache=new Map();
function load(p){p=path.resolve(p);if(cache.has(p))return cache.get(p);let m;
if(p.endsWith('/game/grotto_drip.js'))m=new vm.SyntheticModule(['hearDrips'],function(){this.setExport('hearDrips',()=>{})},{context:ctx});
else if(p.endsWith('/game/yard_plan.js'))m=new vm.SyntheticModule(['SHOP'],function(){this.setExport('SHOP',{})},{context:ctx});
else if(p.endsWith('/game/sound_events.js'))m=new vm.SyntheticModule(['bootCue','RiskChime','nearSound'],function(){this.setExport('bootCue',()=>{});this.setExport('RiskChime',class{reset(){}});this.setExport('nearSound',()=>{})},{context:ctx});
else if(p.endsWith('/game/world.js'))m=new vm.SyntheticModule(['TILE','SNOW','ICE','SAND','DIRT','GRASS','ASH'],function(){for(const[k,v]of Object.entries({TILE:16,SNOW:6,ICE:7,SAND:4,DIRT:2,GRASS:1,ASH:8}))this.setExport(k,v)},{context:ctx});
else m=new vm.SourceTextModule(fs.readFileSync(p,'utf8'),{context:ctx,identifier:p});cache.set(p,m);return m;}
async function get(f){let m=load(path.join(B,f));if(m.status==='unlinked')await m.link((s,r)=>load(path.resolve(path.dirname(r.identifier),s)));if(m.status!=='evaluated')await m.evaluate();return m.namespace;}
(async()=>{
const foley=await get('core/foley_bank.js');let names=['bootSoil','bootSand','bootSnow','bootRock','bootMetal','jump','land','jetOn','jetOff','jetDry','jet','windPass'];for(const k of Object.values(foley.PRECIP))names.push(...k.ids);
let header='#pragma once\n#include <vector>\n#include <string>\nnamespace vy::foley {\nstruct Layer {double dt,a,b,v,at,attack,lo,hi,flutter;int shape;};\nstruct Spec {const char *id; int family; std::vector<Layer> layers;};\ninline const std::vector<Spec> specs = {\n';
let pcm=[];for(const id of names){if(id!=='jet'&&id!=='windPass'){let layers=foley.CUES[id];header+=`{"${id}",${id.startsWith('jet')?4:names.indexOf(id)<7?5:2},{`+layers.map(l=>'{'+[l.dt,l.a||0,l.b||0,l.v,l.at,l.attack,l.lo||0,l.hi||0,l.flutter||0,{sin:1,reed:2,bell:3}[l.shape]||0].join(',')+'}').join(',')+'}},\n';}let data=foley.synthFoley(id);let idbuf=Buffer.from(id+'\n'+data.length+'\n');pcm.push(idbuf,Buffer.from(data.buffer));}
header+='};\n} // namespace vy::foley\n';fs.writeFileSync(path.join(R,'src/foley_data.hpp'),header);fs.writeFileSync(path.join(D,'pcm.gz'),zlib.gzipSync(Buffer.concat(pcm),{level:9}));
const {BootTrail}=await get('game/boot_trail.js'),{ActorFX}=await get('game/actor_fx.js');
const p={widthTiles:32,heightTiles:32,width:512,tileAt(x,y){x=(x%32+32)%32;return y>=16?1+x%15:0;}};
const trail=new BootTrail(p),fx=new ActorFX(p);seed=(12345^0x28ac70f1)>>>0;seed=seed||1;
let trace=[];
for(let i=0;i<1200;i++){
let dt=[1/60,.1,1,10][i%4],x=(i*17.3)%512,y=256+([0,.089,.091,-.02][i%4]),dir=i%2?-1:1;
let ok=trail.stamp(x,y,dir,i);if(i%113===0)p.tileAt=((old)=>function(x,y){return ((x%32+32)%32)===(i%32)&&y===16?0:old(x,y)})(p.tileAt);
trail.step(dt);fx.step(dt);if(i%3===0)fx.dust(x,y,2+i%9,19);fx.jet(x-8,y-4,13,i%5/4,dt/30);
let rects=[],c={globalAlpha:1,fillStyle:'',save(){},restore(){},fillRect(x,y,w,h){rects.push([x,y,w,h,this.fillStyle,this.globalAlpha])}};trail.draw(c,490,160,480,270);fx.draw(c,490,160);
trace.push(['S',dt,x,y,dir,+ok,trail.clock,trail.marks.length,fx.residue,fx.items.length,rects.length].join(' '));
for(const m of trail.marks)trace.push([m.x,m.row,m.tile,m.dir,m.side,m.end].join(' '));for(const q of fx.items)trace.push([q.x,q.y,q.vx,q.vy,q.life,q.max,+q.hot].join(' '));for(const q of rects)trace.push(q.join(' '));
}
fs.writeFileSync(path.join(D,'trace.gz'),zlib.gzipSync(trace.join('\n')+'\n',{level:9}));
const {Soundscape}=await get('game/soundscape.js');let sounds=[],events=[],bus={play(...a){events.push(['P',...a])},stopPrecipitation(){events.push(['C'])}},ear=new Soundscape({cuerpo:{seed:12345},game:{audio:bus}}),kinds=['lluvia','arena','nieve','ceniza','cristal','polvo'];
for(let i=0;i<1800;++i){if(i%257===0)ear.reset();events=[];let dt=[1/60,.1,2,8][i%4],sky=[0,.019,.02,.22,1][Math.floor(i/7)%5],amount=[0,.0249,.025,.3,1][Math.floor(i/13)%5],kind=Math.floor(i/19)%6,wind=(i%17)/8,front=(i%11)/10;ear.windStep(dt,sky,wind,front);ear.precipitation(dt,sky,amount,kinds[kind]);sounds.push(['S',+(i%257===0),dt,sky,amount,kind,wind,front,ear.windSeed,ear.nextWind,ear.nextDrop,ear.lastDrop,events.length].join(' '));for(const e of events)sounds.push(e.join(' '));}
fs.writeFileSync(path.join(D,'sound.gz'),zlib.gzipSync(sounds.join('\n')+'\n',{level:9}));
let report={cues:names,steps:1200,source_sha256:{},corpus_sha256:{},notes:'Original BootTrail/ActorFX methods. World fixture and seeded Math.random injected; no browser/canvas dependency. PCM from original synthFoley, float32.'};for(const f of ['game/boot_trail.js','game/actor_fx.js','core/foley_bank.js','game/soundscape.js'])report.source_sha256[f]=hash(fs.readFileSync(path.join(B,f)));for(const f of ['pcm.gz','trace.gz','sound.gz'])report.corpus_sha256[f]=hash(fs.readFileSync(path.join(D,f)));fs.writeFileSync(path.join(D,'report.json'),JSON.stringify(report,null,2)+'\n');console.log(JSON.stringify(report,null,2));
})().catch(e=>{console.error(e);process.exit(1)});

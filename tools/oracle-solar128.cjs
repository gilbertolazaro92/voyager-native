//128 Build-time ONLY, execute unmodified original1.7.37 modules; output must be new.
const fs=require('fs'),path=require('path'),vm=require('vm'),crypto=require('crypto');
const B=path.resolve(process.argv[2]),D=path.resolve(process.argv[3]);if(fs.existsSync(D))throw Error('Never overwrite oracle');
const cache=new Map(),ctx=vm.createContext({console,Uint8Array,Uint16Array,Uint32Array,Int16Array,Float32Array,Float64Array,TextEncoder,TextDecoder});
function load(p){p=path.resolve(p);if(!p.startsWith(B+path.sep))throw Error('Import outside original');if(cache.has(p))return cache.get(p);let m=new vm.SourceTextModule(fs.readFileSync(p,'utf8'),{identifier:p,context:ctx});cache.set(p,m);return m;}
(async()=>{
 const root=new vm.SourceTextModule('import * as render from "./render.js"; import * as night from "./night_watch.js"; import * as head from "./headlamp.js";import * as stars from "./starsystem.js";export {render,night,head,stars};',{identifier:path.join(B,'src/game/__oracle128__.js'),context:ctx});
 await root.link((s,r)=>load(path.resolve(path.dirname(r.identifier),s)));await root.evaluate();const {render:r,night:n,head:h,stars}=root.namespace;
 let catalogue=[],rules=[],areas=[];
 for(let seed of [0,1,2,41,12345,2147483648,4294967295])for(let initial of ['normal','garden','desert','barren','scorched','frozen','regolith']){
  let sys=stars.makeSystem(seed,initial);for(let body of sys.bodies){let solar=body.kind==='luna'?sys.porId[body.parent]:body;catalogue.push([seed,initial,body.id,r.solarDaylight(solar,sys.band)].join('\t'));}
 }
 let phases=['outside','approach','boarding','closing','ready','ignition','lift','braking','descent','flare','touchdown','landed','opening','disembark','flight','seat','bogus'];
 const lights=[NaN,Infinity,-.1,0,.06,.65,.650000001,1,1.65];
 for(let li=0;li<lights.length;li++)for(let phase of phases)for(let altitude of [-1,0,40,80,80.00001,1300])for(let mask of [0,1,2,4,8,16,32,64,128,256,512]){
  let ship={free:true,phase,altitude,inOrbit:!!(mask&1),mooredWreck:!!(mask&2),padDeparture:!!(mask&4)};
  let s={planet:mask&256?null:{},ship:mask&512?null:ship,view:{daylight:lights[li]},hora:mask&128?0:12,inside:mask&8?{}:null,yard:!!(mask&16),air:!!(mask&32),viaje:!!(mask&64),returning:false};
  // workLightTarget legitimately assumes ship; never manufacture a crash fixture.
  if(s.ship)rules.push([li,phase,altitude,mask,+n.lowLuminosity(s),+n.lowLightVisit(s),+n.outsideHull(s),+n.workLightTarget(s)].join('\t'));
 }
 for(let li=0;li<lights.length;li++)for(let hour of [0,5,6.5,12,18.5,23])for(let mask=0;mask<128;mask++){
  let p={widthTiles:64,crustY:Array(64).fill(mask&1?100:320),tileAtPx:()=>!!(mask&2)};
  let s={planet:p,player:{x:160,y:200,h:24},ship:{free:!(mask&4),inOrbit:!!(mask&8)},hora:hour,view:{daylight:lights[li]},yard:!!(mask&16),viaje:!!(mask&32),returning:!!(mask&64)};
  areas.push([li,hour,mask,h.lampArea(s)||'none'].join('\t'));
 }
 let exposures=[];for(let factor of [.06,.3,.65,1,1.2,1.65])for(let hour of [0,5,6.5,12,18.5,23])for(let blend of [0,.5,1]){
  let commands=[],c={save(){},restore(){},fillRect(){commands.push([this.globalCompositeOperation,this.globalAlpha,this.fillStyle]);}};r.applySolarLight(c,674,445,factor,r.cicloDia(hour).luz,null,blend);
  let q=commands[0]||['none',0,'#000000'];exposures.push([factor,hour,blend,...q].join('\t'));
 }
 fs.mkdirSync(D,{recursive:true});for(let [name,rows] of Object.entries({catalogue,rules,areas,exposures}))fs.writeFileSync(path.join(D,name+'.tsv'),rows.join('\n')+'\n');
 let sha=b=>crypto.createHash('sha256').update(b).digest('hex');fs.writeFileSync(path.join(D,'provenance.json'),JSON.stringify({guide:'1.7.37',scope:'solarDaylight parent distance, lowLuminosity/lowLightVisit/outsideHull/workLightTarget, outdoor lampArea and solar screen/multiply commands; no interior renderer or rig servo/audio parity',rows:{catalogue:catalogue.length,rules:rules.length,areas:areas.length,exposures:exposures.length},source_sha256:Object.fromEntries([...cache.keys()].sort().map(p=>[path.relative(B,p),sha(fs.readFileSync(p))]))},null,2)+'\n');
 console.log('SOLAR128_ORIGINAL137_ORACLE_PASS',JSON.stringify({catalogue:catalogue.length,rules:rules.length,areas:areas.length,exposures:exposures.length,sources:cache.size}));
})().catch(e=>{console.error(e);process.exitCode=1});

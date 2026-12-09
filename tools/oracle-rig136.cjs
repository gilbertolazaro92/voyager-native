//136 Execute unmodified original137 night_watch/headlamp through actual imports.
const fs=require('fs'),path=require('path'),vm=require('vm'),crypto=require('crypto');
const B=path.resolve(process.argv[2]),D=path.resolve(process.argv[3]);if(fs.existsSync(D))throw Error('Never overwrite oracle');
const ctx=vm.createContext({console,Uint8Array,Uint16Array,Uint32Array,Int16Array,Float32Array,Float64Array,TextEncoder,TextDecoder}),cache=new Map();
function load(p){p=path.resolve(p);if(!p.startsWith(B+path.sep))throw Error('Outside original');if(cache.has(p))return cache.get(p);let m=new vm.SourceTextModule(fs.readFileSync(p,'utf8'),{identifier:p,context:ctx});cache.set(p,m);return m;}
(async()=>{
 const root=new vm.SourceTextModule('import * as n from "./night_watch.js";import * as h from "./headlamp.js";export {n,h};',{identifier:path.join(B,'src/game/__rig136__.js'),context:ctx});await root.link((s,r)=>load(path.resolve(path.dirname(r.identifier),s)));await root.evaluate();const {n,h}=root.namespace;
 let steps=[],mounts=[],tones=[];
 for(let id=0;id<48;id++){
  const s={planet:{width:1024},ship:null,player:{},view:{},game:{audio:{play(...a){cues.push(a);}},graphics:{options:{}}}};let cues=[],generation=0;
  for(let k=0;k<36;k++){
   const gen=k>=26?2:1;if(gen!==generation){s.ship={};generation=gen;}
   const phase=id%2?'outside':'ready',sx=id%3?512:8,sy=320,ex=[sx,sx-120,sx+200,sx-330,sx+500,1010][id%6],ey=sy+(id%4)*50;
   const flags=(k===18?1:0)|(k===19?2:0)|(k===20?4:0)|(k===21?8:0)|(k===22?16:0)|(k===23?32:0)|(k===24?64:0);
   const light=id%4===0?.06:1,clock=k<2||k>=13&&k<16||k>=28?0:720,altitude=k>=10&&k<13?160:0,dt=[.01,.025,.05,.2][k%4],live=!(k===5||k===6||k===14||k===15||k===25),reduce=id>=36;
   Object.assign(s.ship,{x:sx,y:sy,phase,free:phase==='outside',altitude,inOrbit:!!(flags&1),mooredWreck:!!(flags&2)});Object.assign(s.player,{x:ex,y:ey});s.view.daylight=light;s.hora=(12+clock/60)%24;s.inside=flags&4?{}:null;s.yard=!!(flags&8);s.air=!!(flags&16);s.viaje=!!(flags&32);s.returning=!!(flags&64);s.game.graphics.options.portalMotion=reduce?'reduce':'auto';cues=[];
   n.stepWorkLights(s,dt,live);const q=s.nightRig,c=cues[0]||['-',0,0];steps.push([id,k,clock,light,phase,altitude,flags,ex,ey,sx,sy,dt,+live,+reduce,gen,+!!q,+(q?.want??false),+(q?.quiet??true),q?.travel??0,n.rigPosition(s),cues.length,...c].join('\t'));
  }
 }
 for(const travel of [0,.05,.12,.208,.5,.9,1])for(const dir of [-1,1])for(const tilt of [-.23,0,.19])for(const engine of [0,1]){
  const ship={x:360,y:320,tilt,compression:.6,engine,clock:1.7},m=n.lampMount(ship,dir,travel);mounts.push([travel,dir,tilt,engine,m.pin.x,m.pin.y,m.joint.x,m.joint.y,m.eye.x,m.eye.y].join('\t'));
 }
 for(const on of [false,true]){let spoken=[];const s={ship:{free:true,inOrbit:false},planet:{widthTiles:64,crustY:Array(64).fill(100),tileAtPx:()=>0},player:{x:160,y:200,h:24},game:{worldVisible:true,audio:{tone(...a){spoken.push(a);}},i18n:{t:x=>x}},lampOn:on,hud:{toast(){}}};h.lampStep(s,{lampPressed:()=>true},true);tones.push([+on,+s.lampOn,...spoken[0]].join('\t'));}
 fs.mkdirSync(D,{recursive:true});for(const [name,rows]of Object.entries({steps,mounts,tones}))fs.writeFileSync(path.join(D,name+'.tsv'),rows.join('\n')+'\n');const sha=b=>crypto.createHash('sha256').update(b).digest('hex');fs.writeFileSync(path.join(D,'provenance.json'),JSON.stringify({guide:'1.7.37',scope:'Original stepWorkLights, rigPosition, lampMount and accepted lampStep tone commands; fixed1024px world and clock (12+seconds/60)%24; no browser audio PCM or interior renderer.',rows:{steps:steps.length,mounts:mounts.length,tones:tones.length},source_sha256:Object.fromEntries([...cache.keys()].sort().map(p=>[path.relative(B,p),sha(fs.readFileSync(p))]))},null,2)+'\n');console.log('RIG136_ORIGINAL137_ORACLE_PASS',steps.length,mounts.length,tones.length);
})().catch(e=>{console.error(e);process.exitCode=1});

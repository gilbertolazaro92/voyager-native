// Oracle056: actual unmodified guardian_gate + guardOf + watch step/save. PC fixtures only.
const fs=require('fs'),path=require('path'),vm=require('vm'),zlib=require('zlib'),crypto=require('crypto'),{createCanvas}=require('@napi-rs/canvas');
const R=path.resolve(__dirname,'..'),B=path.join(R,'reference/original-1.6.7/src/game'),D=path.resolve(process.env.GATE_ORACLE_DIR||path.join(R,'reference/gate-1.6.7'));fs.mkdirSync(D,{recursive:true});
const context=vm.createContext({console,document:{createElement(){return createCanvas(1,1)}}}),cache=new Map();
function load(p){p=path.resolve(p);if(cache.has(p))return cache.get(p);const m=new vm.SourceTextModule(fs.readFileSync(p,'utf8'),{context,identifier:p});cache.set(p,m);return m;}
async function get(n){const m=load(path.join(B,n+'.js'));if(m.status==='unlinked')await m.link((s,r)=>load(path.resolve(path.dirname(r.identifier),s)));if(m.status!=='evaluated')await m.evaluate();return m.namespace;}
(async()=>{
 const gate=await get('guardian_gate'),watch=await get('watch_room'),{ScrewUnit}=await get('field_combat'),{Inventory}=await get('inventory'),{Player}=await get('player'),chests=await get('vestige_chest');
 const copy=x=>JSON.parse(JSON.stringify(x)),files={codes:[],resolve:[],enter:[],sequences:[]};
 const ids=['','s0/p0/site/lab','s0/p1/site/lab','s1/p0/site/lab','s0/p0/site/dome','s0/p0/other/lab','Sol/Querétaro/Ω/loom','星/雪/守衛/spool','🌌/🛰️/lab','\ud800','\udc00','\ud800\udc00','\ud800x\udc00','/','a\u0000b','🛰/🛠/β'];
 for(let i=0;i<8192;i++){const seed=[0,1,0xffffffff,0x80000000,0x6a3ed279,Math.imul(i,2654435761)>>>0][i%6],id=i<ids.length*6?ids[Math.floor(i/6)]:ids[i%ids.length]+'/'+i;files.codes.push({seed,id,result:gate.gateCodes(seed,id)});}
 function setup(kind='lab',soft=false){
  const g=watch.newWatch(kind),events=[],player={health:100,shield:100,shieldRechargeDelay:0,returnGrace:0,aboard:false,livery:0,takeHit:Player.prototype.takeHit};
  const s={inside:{site:'site',room:kind,x:100,dir:1,phase:0,walk:0},ruins:[{id:'site',kind,guard:g}],wreck:{id:'wreck',guards:{}},sistema:{seed:41023},starId:'s0',cuerpo:{id:'p0'},sia:new ScrewUnit({mode:'fuego'}),inventario:new Inventory(),player,time:0,escalaMundo:()=>1,hud:{toolRect:null},game:{worldVisible:true,graphics:{options:{portalMotion:soft?'reduce':'full'}},portal:{systemReduced:()=>false},mouse:{down:false},touch:{setActive(){}},controls:{sampler:{requireRelease(){events.push({type:'requireRelease'});}}},i18n:{t:k=>k},renderer:{width:480,height:270,worldSizeAt:()=>({w:480,h:270})},audio:{clear(){events.push({type:'clear'});},play(id,value=1,pan=0,pitch=1,dialogue=false){events.push({type:'play',id,value,pan,pitch,dialogue});},tone(value,duration,wave,gain,channel){events.push({type:'tone',value,duration,wave,gain,channel});}}}};
  if(kind==='loom'||kind==='spool'){delete s.inside.site;s.inside.orbital='wreck';s.wreck.guards[kind]=g;s.ruins=[];}
  else{s.ruins[0].tx=12;s.ruins[0].ty=21;s.ruins[0].chests=[{key:'box0',cr:1,bag:new Inventory(null,8)},{key:'box1',cr:1,bag:new Inventory(null,8)}];}
  s.sia.flash=.05;s.sia.heat=2;s.sia.delay=.12;s.sia.waitRelease=false;
  return {s,g,events};
 }
 const modal=d=>!d?null:{age:d.age,focus:d.focus,armed:d.armed,hold:!!d.hold,soft:d.soft,result:d.result||'',model:d.model,labels:d.labels,right:d.right};
 const runtime=z=>!z?null:{kind:z.kind,mode:z.mode,t:z.t,x:z.x,facing:z.facing,left:z.left,mark:z.mark,glow:z.glow,stung:z.stung,flash:z.flash,hitSuit:z.hitSuit,pulse:z.pulse,shot:z.shot,bolts:z.bolts,burst:z.burst??null,fall:z.fall||0,receipt:z.receipt||0,gathered:z.gathered||''};
 const tool=u=>({fire:u.mode==='fuego',cap:u.cap,heat:u.heat,lock:u.lock,delay:u.delay,angle:u.angle,flash:u.flash,waitRelease:u.waitRelease});
 const normalizedEvents=events=>events.map(e=>({type:e.type,id:e.id||'',wave:e.wave||'',channel:e.channel||'',value:e.value||0,duration:e.duration||0,gain:e.gain||0,pan:e.pan||0,pitch:e.pitch??1,dialogue:!!e.dialogue}));
 const snap=s=>({modal:modal(s.supplyModal),consoleHeld:!!s.consoleHeld,guard:copy(watch.guardOf(s)),tool:tool(s.sia),runtime:copy(runtime(s.inside?.watch)),bag:s.inventario.toJSON(),suit:{health:s.player.health,shield:s.player.shield,delay:s.player.shieldRechargeDelay,grace:s.player.returnGrace,aboard:s.player.aboard}});
 // Resolution aliases identity, never copies or resurrects a guard. Test precedence and first matching site.
 for(let i=0;i<256;i++){
  const {s}=setup();s.inside=i&1?null:{site:i&2?'site':'',room:i&4?'dome':'lab',orbital:i&8?'wreck':'',moor:i&16?'yard':''};
  s.ruins=[{id:'site',kind:'lab',guard:watch.newWatch('lab')},{id:'site',kind:'lab',guard:watch.newWatch('lab',0)},{id:'site',kind:'dome',guard:watch.newWatch('dome')}];
  s.wreck=i&32?null:{id:i&64?'other':'wreck',guards:{lab:watch.newWatch('loom')}};
  if(i&128)s.ruins[0].id='other';
  const found=watch.guardOf(s),token=!found?null:s.ruins.some(q=>q.guard===found)?'local:'+s.ruins.findIndex(q=>q.guard===found):'orbital:lab';
  files.resolve.push({inside:s.inside,ruins:s.ruins,wreck:s.wreck,token});
 }
 for(let i=0;i<4096;i++){
  const kind=Object.keys(watch.WATCH)[i%4],{s,g,events}=setup(kind),softMode=['full','reduce','auto','other'][Math.floor(i/4)%4],systemReduced=!!(i&16);
  const flags={otherModal:!!(i&32),paused:!!(i&64),invOpen:!!(i&128),returning:!!(i&256),travel:!!(i&512),mapOpen:!!(i&1024),worldVisible:!(i&2048),motion:softMode,systemReduced};
  s.game.graphics.options.portalMotion=softMode;s.game.portal.systemReduced=()=>systemReduced;
  s.supplyModal=flags.otherModal?{kind:'other'}:null;s.paused=flags.paused;s.invOpen=flags.invOpen;s.returning=flags.returning;s.viaje=flags.travel;s.mapaAbierto=flags.mapOpen;s.game.worldVisible=flags.worldVisible;
  if(i%13===0)g.answer='denied';if(i%17===0)g.hp=0;if(i%19===0)s.inside.moor='yard';
  const input={kind,flags,guard:copy(g),inside:copy(s.inside)},ok=gate.gateEnter(s);
  files.enter.push({...input,ok,modal:ok?modal(s.supplyModal):null,tool:tool(s.sia),events:normalizedEvents(events)});
 }
 for(const kind of Object.keys(watch.WATCH))for(const soft of [false,true])for(let mode=0;mode<24;mode++){
  const {s,g,events}=setup(kind,soft),room={width:400,items:[['ground',34],['collar',366]]};
  if(mode===9){g.pose={x:77,y:-28};s.inside.x=77;}
  if(mode===10){g.pose={x:336,y:-46};s.inside.x=300;}
  if(mode===20)s.inside.x=watch.WATCH[kind].mount;
  if(mode===21)s.inside.x=watch.WATCH[kind].mount+50;
  const initial=snap(s),entered=gate.gateEnter(s),entry=snap(s),entryEvents=normalizedEvents(events),steps=[];
  for(let i=0;i<115;i++){
   events.length=0;let dt=[0,.04,.1,.2,.01][i%5];if(mode===18)dt=.5;if(mode===19)dt=1;
   const input={lost:false,menu:false,back:false,confirm:false,keyHeld:false,padSouthHeld:false,padWestHeld:false,mouseDown:false,nav:'',arrows:[false,false,false,false],digits:[false,false,false],hit:''};
   if(mode===0||mode===1)input.digits[(s.supplyModal?.right+(mode===1?1:0))%3||0]=true;
   if(mode===2)input.keyHeld=i<40;if(mode===3)input.padSouthHeld=i<40;if(mode===4)input.mouseDown=i<40;if(mode===5)input.padWestHeld=i<40;
   if(mode>=2&&mode<=5&&i>40){input.confirm=true;if(i===42)input.nav='right';}
   if(mode===6){input.nav=['left','right','up','down'][i%4];input.confirm=i%6===0;}
   if(mode===7){input.arrows=[i%4===0,i%4===1,i%4===2,i%4===3];input.confirm=i%6===0;}
   if(mode===8){input.hit=['code','code9','codeX','code ','code2junk','code1'][i%6];}
   if(mode===9||mode===10)input.hit='code'+s.supplyModal?.right;
   if(mode===11){input.lost=i===4;input.confirm=i===18;input.nav=i>18?'right':'';input.hit=i>20?'code0':'';}
   if(mode===12){input.menu=i===5||i===13;input.hit=i>20?'code1':'';}
   if(mode===13){input.back=i===4;input.hit=i===18?'resume':i>30?'code2':'';}
   if(mode===14){input.hit=i===4?'pause':i===16?'resume':i>30?'code0':'';}
   if(mode===15){input.lost=i===40;input.menu=i===45;input.digits=[true,true,true];}
   if(mode===16){input.nav='down';input.digits=[true,true,true];}
   if(mode>=17)input.hit='code'+s.supplyModal?.right;
   if(mode===20||mode===21)input.hit='code'+((s.supplyModal?.right+1)%3);
   if(mode===22){input.hit='';input.arrows=[true,true,true,true];input.confirm=i%5===0;}
   if(mode===23){input.keyHeld=true;input.hit='code0';}
   const visible=mode!==17||i%15<8;s.game.worldVisible=visible;
   const controls={sampler:{lost:input.lost},menuPressed:()=>input.menu,padBack:()=>input.back,confirmPressed:()=>input.confirm,anyHeld:()=>input.keyHeld,pad:()=>({buttons:[{pressed:input.padSouthHeld},null,{pressed:input.padWestHeld}]}),nav:input.nav,input:{wasPressed(k){const n=['1','2','3'].indexOf(k);if(n>=0)return input.digits[n];const a=['arrowleft','arrowright','arrowup','arrowdown'].indexOf(k);return a>=0?input.arrows[a]:false;}}};s.game.mouse.down=input.mouseDown;
   // Missing guard closes without requiring release; dead/answered guard is intentionally not removed.
   if(mode===18&&i===1)s.inside.moor='yard';
   if(mode===19&&i===2)g.answer='denied';
   if(s.supplyModal)gate.gateStep(s,s.supplyModal,dt,controls,input.hit);
   steps.push({action:'gate',dt,input,visible,moor:s.inside.moor||'',injectAnswer:mode===19&&i===2?'denied':null,state:snap(s),events:normalizedEvents(events)});
  }
  // Continue after modal. Correct response pays triple scrap, no added minerals; rejected guard fights.
  s.game.worldVisible=true;s.inside.moor='';
  for(let i=0;i<85;i++){
   events.length=0;const dt=.1;s.time+=dt;s.inside.phase=i*.2;s.inside.walk=i%5?0:1;
   s.inside.x=g.drop?.x??100;
   const held=i%11!==0,controls={usingPad:false,aim:()=>null,sampler:{mode:'keyboard'},modePressed:()=>false,shotHeld:()=>held};
   // Same dispatch boundary as a modal owner: NEVER advance combat while a gate remains open.
   const active=!s.supplyModal;if(active)watch.stepWatch(s,controls,dt,room);
   steps.push({action:'combat',active,dt,x:s.inside.x,time:s.time,phase:s.inside.phase,walk:s.inside.walk,direction:s.inside.dir,held,state:snap(s),events:normalizedEvents(events)});
  }
  const restored=watch.newWatch(g.kind,g.hp,g.drop,g.pose,g.answer);
  const persisted=s.ruins.length?chests.saveVestiges(s):null;
  let restoredVestiges=null;if(persisted){const rr=chests.fillVestiges([{id:'site',kind,tx:12,ty:21,stored:persisted.sites[0]}],s.sistema.seed);restoredVestiges=chests.saveVestiges({...s,ruins:rr});}
  events.length=0;const reenter=gate.gateEnter(s);
  files.sequences.push({kind,soft,mode,room,initial,entered,entry,entryEvents,steps,restored,persisted,restoredVestiges,reenter,reenterEvents:normalizedEvents(events)});
 }
 const hashes={},counts={};
 for(const [name,rows]of Object.entries(files)){const bytes=zlib.gzipSync(rows.map(x=>JSON.stringify(x)).join('\n')+'\n',{level:9});fs.writeFileSync(path.join(D,name+'.jsonl.gz'),bytes);hashes[name]=crypto.createHash('sha256').update(bytes).digest('hex');counts[name]=rows.length;}
 const manifest={authority:'unmodified original1.6.7 guardian_gate gateCodes/softMotion/gateEnter/gateStep, watch_room.guardOf and watch mechanics; PC-only fixtures, no UI raster/SDL/App/touch/multiplayer',counts,gateSteps:files.sequences.length*115,continuationSteps:files.sequences.length*85,hashes};fs.writeFileSync(path.join(D,'manifest.json'),JSON.stringify(manifest,null,2)+'\n');console.log('GATE_ORACLE56',JSON.stringify(manifest));
})().catch(e=>{console.error(e);process.exit(1)});

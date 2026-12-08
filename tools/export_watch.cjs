// Oracle054: actual unmodified stepWatch/breakWatch, with real ScrewUnit/Player.takeHit.
// PC sight/grip/tip are executed by the original and recorded as explicit adapter inputs, NOT ported here.
const fs=require('fs'),path=require('path'),vm=require('vm'),zlib=require('zlib'),crypto=require('crypto'),{createCanvas}=require('@napi-rs/canvas');
const R=path.resolve(__dirname,'..'),B=path.join(R,'reference/original-1.6.7/src/game'),D=path.resolve(process.env.WATCH_ORACLE_DIR||path.join(R,'reference/watch-1.6.7'));fs.mkdirSync(D,{recursive:true});
const context=vm.createContext({console,document:{createElement(){return createCanvas(1,1)}}}),cache=new Map();
function load(p){p=path.resolve(p);if(cache.has(p))return cache.get(p);const m=new vm.SourceTextModule(fs.readFileSync(p,'utf8'),{context,identifier:p});cache.set(p,m);return m;}
async function get(n){const m=load(path.join(B,n+'.js'));if(m.status==='unlinked')await m.link((s,r)=>load(path.resolve(path.dirname(r.identifier),s)));if(m.status!=='evaluated')await m.evaluate();return m.namespace;}
(async()=>{
 const a=await get('watch_room'),{ScrewUnit}=await get('field_combat'),{Inventory}=await get('inventory'),{Player}=await get('player'),{SpriteEVA}=await get('eva_model'),{puntaHerramienta}=await get('tool');
 const copy=x=>JSON.parse(JSON.stringify(x)),sequences=[],probes=[];let stepCount=0,shots=0,damage=0,bursts=0,receives=0,invisible=0,poses=0;
 const tool=u=>({fire:u.mode==='fuego',cap:u.cap,heat:u.heat,lock:u.lock,delay:u.delay,angle:u.angle,flash:u.flash,waitRelease:u.waitRelease});
 const suit=p=>({health:p.health,shield:p.shield,delay:p.shieldRechargeDelay,grace:p.returnGrace,aboard:p.aboard});
 const runtime=z=>!z?null:({kind:z.kind,mode:z.mode,t:z.t,x:z.x,facing:z.facing,left:z.left,mark:z.mark,glow:z.glow,stung:z.stung,flash:z.flash,hitSuit:z.hitSuit,pulse:z.pulse,shot:z.shot,bolts:z.bolts,burst:z.burst??null,fall:z.fall||0,receipt:z.receipt||0,gathered:z.gathered||''});
 function scenario(kind,mode){
  const d=a.WATCH[kind],g=a.newWatch(kind),player={health:100,shield:100,shieldRechargeDelay:0,returnGrace:0,aboard:false,livery:0,takeHit:Player.prototype.takeHit};
  const room={width:kind==='dome'?322:kind==='lab'?340:400,items:[['ground',34],['box0',145],['collar',366]]},s={inside:{site:'site',room:kind,x:d.mount-65,dir:1,phase:0,walk:0},ruins:[{id:'site',kind,guard:g}],player,inventario:new Inventory(),sia:new ScrewUnit({mode:'fuego'},mode===13?64:8),time:0,escalaMundo:()=>1,hud:{toolRect:null},lampOn:false,game:{worldVisible:true,renderer:{width:480,height:270,worldSizeAt:()=>({w:480,h:270})},i18n:{t:k=>k},mouse:{down:false},touch:{}}};
  if(mode===1)s.sia=new ScrewUnit({mode:'broca'});
  if(mode===3)player.shield=8;if(mode===4){player.shield=0;player.health=12;}
  if(mode===5)player.returnGrace=1;if(mode===6)player.aboard=true;
  if(mode===7)g.pose={x:40,y:-46};
  if(mode===8){g.hp=0;g.drop={x:d.mount+22,n:2,iron:1,copper:1};s.inventario=new Inventory({slots:Array(16).fill('stone:64')});}
  if(mode===9){g.hp=0;g.drop={x:d.mount+22,n:2,iron:1,copper:1};s.inventario=new Inventory({slots:['scrap:63',...Array(15).fill('stone:64')],favorites:[0]});}
  if(mode===10){g.hp=0;g.drop={x:d.mount+22,n:2,iron:1,copper:1};s.inventario=new Inventory({slots:['scrap:63',...Array(15).fill('stone:64')]});}
  if(mode===11)g.hp=3;if(mode===12)s.sia.waitRelease=true;
  return {s,g,room};
 }
 function wire(s,events){s.game.audio={tone:(hz,seconds,wave,gain,channel)=>events.push({type:'tone',id:'',wave,channel,value:hz,duration:seconds,gain,pan:0,pitch:1,dialogue:false}),play:(id,level=1,pan=0,pitch=1,dialogue=false)=>events.push({type:'play',id,wave:'',channel:'',value:level,duration:0,gain:0,pan,pitch,dialogue})};}
 for(const kind of Object.keys(a.WATCH))for(let mode=0;mode<18;mode++){
  const {s,g,room}=scenario(kind,mode),initial={guard:copy(g),tool:tool(s.sia),suit:suit(s.player),bag:s.inventario.toJSON()},steps=[];
  for(let i=0;i<220;i++){
   let dt=[1/60,.04,.1,.18,.01][i%5];if(mode===14)dt=i%13===0?0:.025;if(mode===15)dt=.5;
   const d=a.WATCH[kind];let x=d.mount-65,visible=true,changed=false,held=true;
   if(i===0||i%53===0)held=false;
   if(mode===1)held=false;
   if(mode===2)x=i%55<30?d.mount-65:d.mount+70;
   if(mode===3)x=145; // a chest is not cover
   if(mode===4)x=34; // real door threshold
   if(mode===5)x=i<55?34:60; // leave the inclusive shelter boundary
   if(mode===6)x=i%40<20?9:room.width-5;
   if(mode===7)x=i%80<40?70:room.width-50;
   if(mode>=8&&mode<=10){x=g.drop?.x??d.mount+22;held=false;if(i===20)s.inventario.slots[15]=null;}
   if(mode===11)x=d.mount-25;
   if(mode===12)changed=i===2||i===15||i===26;
   if(mode===13)held=i!==0;
   if(mode===14)visible=i%40<25;
   if(mode===15)x=i%20<10?d.mount-60:d.mount+65;
   if(mode===16){visible=i%30!==10;x=i%60<25?59:i%60<30?59.0001:d.mount-45;}
   if(mode===17){x=30;s.game.renderer.width=240;s.game.renderer.height=120;s.game.renderer.worldSizeAt=()=>({w:240,h:120});}
   s.inside.x=x;s.game.worldVisible=visible;s.time+=dt;s.inside.phase=i*.2;s.inside.walk=i%7?0:1;
   const w=s.game.renderer.width,h=s.game.renderer.height,frame=a.roomFrame(s,w,h,room.width),events=[];wire(s,events);
   const controls={usingPad:false,aim:()=>null,sampler:{mode:'keyboard'},modePressed:()=>changed,shotHeld:()=>held};
   const beforeHP=g.hp,beforeHealth=s.player.health,beforeShield=s.player.shield;
   a.stepWatch(s,controls,dt,room);
   let aim=null;if(visible&&s.sia.mode==='fuego'){const hand=SpriteEVA.grip(Math.round(s.inside.x),0,a.deckPose(s)),tip=puntaHerramienta(hand,s.inside.dir,0,s.sia);aim={handX:hand.x,handY:hand.y,tipX:tip.x,tipY:tip.y,angle:s.sia.angle,direction:s.inside.dir};}
   const row={dt,x,h,frame,visible,changed,held,aim,freeSlot:i===20&&mode>=8&&mode<=10?15:null,guard:copy(g),tool:tool(s.sia),suit:suit(s.player),bag:s.inventario.toJSON(),runtime:copy(runtime(s.inside.watch)),events};steps.push(row);stepCount++;shots+=g.hp<beforeHP;damage+=s.player.health<beforeHealth||s.player.shield<beforeShield;bursts+=events.some(e=>e.id==='robotBurst');receives+=events.some(e=>e.id==='receive');invisible+=!visible;poses+=!!g.pose;
  }
  sequences.push(JSON.stringify({kind,mode,room,initial,steps,restored:a.newWatch(g.kind,g.hp,g.drop,g.pose,g.answer)}));
 }
 // Dialogue break, duplicate call in the same instant, floor delay, partial capacity and death gate.
 for(const kind of Object.keys(a.WATCH))for(let mode=0;mode<5;mode++){
  const {s,g,room}=scenario(kind,0),z=a.runtime(s.inside,kind),b=a.watchShape(g,z),events=[];wire(s,events);
  if(mode===1)g.pose={x:77,y:-28};if(mode===2)s.player.health=0;if(mode===3)s.inventario=new Inventory({slots:Array(16).fill('stone:64')});
  const initial={guard:copy(g),tool:tool(s.sia),suit:suit(s.player),bag:s.inventario.toJSON()},shape=a.watchShape(g,z);a.breakWatch(s,g,z,shape,true);a.breakWatch(s,g,z,shape,true);
  const broken={guard:copy(g),runtime:copy(runtime(z)),events:copy(events)},steps=[];
  s.inside.x=g.drop.x;
  for(const dt of [0,.1,.259,.001,.1]){events.length=0;s.game.worldVisible=mode!==4;const controls={usingPad:false,aim:()=>null,sampler:{mode:'keyboard'},modePressed:()=>false,shotHeld:()=>false};a.stepWatch(s,controls,dt,room);let aim=null;if(s.game.worldVisible&&s.sia.mode==='fuego'){const hand=SpriteEVA.grip(Math.round(s.inside.x),0,a.deckPose(s)),tip=puntaHerramienta(hand,s.inside.dir,0,s.sia);aim={handX:hand.x,handY:hand.y,tipX:tip.x,tipY:tip.y,angle:s.sia.angle,direction:s.inside.dir};}steps.push({dt,x:s.inside.x,h:270,frame:a.roomFrame(s,480,270,room.width),visible:s.game.worldVisible,changed:false,held:false,aim,freeSlot:null,guard:copy(g),tool:tool(s.sia),suit:suit(s.player),bag:s.inventario.toJSON(),runtime:copy(runtime(z)),events:copy(events)});}
  probes.push(JSON.stringify({kind,mode,room,initial,shape,broken,steps}));
 }
 const hashes={};for(const [name,lines]of [['sequences',sequences],['breaks',probes]]){const data=zlib.gzipSync(lines.join('\n')+'\n',{level:9});fs.writeFileSync(path.join(D,name+'.jsonl.gz'),data);hashes[name]=crypto.createHash('sha256').update(data).digest('hex');}
 const manifest={authority:'unmodified original1.6.7 stepWatch and breakWatch; original ScrewUnit and Player.takeHit. Explicit aim from original sight/grip/tip is adapter data, NOT native PC-aim parity; no render/App/visits/IO.',sequences:sequences.length,steps:stepCount,hitSteps:shots,suitDamageSteps:damage,bursts,receives,invisible,poseSteps:poses,breakCases:probes.length,hashes};fs.writeFileSync(path.join(D,'manifest.json'),JSON.stringify(manifest,null,2)+'\n');console.log('WATCH_ORACLE54',JSON.stringify(manifest));
})().catch(e=>{console.error(e);process.exit(1)});

// Oracle055: original PC sight and full watch step; only adds an export for private sight in VM memory.
const fs=require('fs'),path=require('path'),vm=require('vm'),zlib=require('zlib'),crypto=require('crypto'),{createCanvas}=require('@napi-rs/canvas');
const R=path.resolve(__dirname,'..'),B=path.join(R,'reference/original-1.6.7/src/game'),D=path.resolve(process.env.WATCH_PC_ORACLE_DIR||path.join(R,'reference/watch-pc-1.6.7'));fs.mkdirSync(D,{recursive:true});
const context=vm.createContext({console,document:{createElement(){return createCanvas(1,1)}}}),cache=new Map();
function load(p){p=path.resolve(p);if(cache.has(p))return cache.get(p);const m=new vm.SourceTextModule(fs.readFileSync(p,'utf8')+(p===path.join(B,'watch_room.js')?'\nexport { sight };':''),{context,identifier:p});cache.set(p,m);return m;}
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
   const pcMode=['keyboard','mouse','pad'][Math.floor(i/17)%3];
   const stick=i%17<8?[Math.sin(i*.31),Math.cos(i*.17)]:[0,0];
   const pointer=i%11===0?null:{x:(i*37)%w,y:(i*19)%h};
   const mouseDown=i%7<3;s.game.mouse.down=mouseDown;
   const controls={usingPad:pcMode==='pad',pad:()=>({axes:[0,0,...stick]}),aim:()=>pointer,sampler:{mode:pcMode},modePressed:()=>changed,shotHeld:()=>held};
   const deck={x:s.inside.x,time:s.time,phase:s.inside.phase,walk:s.inside.walk,direction:s.inside.dir};
   const pcInput={mode:pcMode,stick,pointer:pointer?[pointer.x,pointer.y]:null,mouseDown,modePressed:changed,held,visible};
   const view={rendererW:w,rendererH:h,worldW:w,worldH:h};
   const beforeHP=g.hp,beforeHealth=s.player.health,beforeShield=s.player.shield;
   a.stepWatch(s,controls,dt,room);
   let aim=null;if(visible&&s.sia.mode==='fuego'){const hand=SpriteEVA.grip(Math.round(s.inside.x),0,a.deckPose(s)),tip=puntaHerramienta(hand,s.inside.dir,0,s.sia);aim={handX:hand.x,handY:hand.y,tipX:tip.x,tipY:tip.y,angle:s.sia.angle,direction:s.inside.dir};}
   const row={dt,deck,pcInput,view,direction:s.inside.dir,padAim:copy(s.sia.padAim),x,h,frame,visible,changed,held,aim,freeSlot:i===20&&mode>=8&&mode<=10?15:null,guard:copy(g),tool:tool(s.sia),suit:suit(s.player),bag:s.inventario.toJSON(),runtime:copy(runtime(s.inside.watch)),events};steps.push(row);stepCount++;shots+=g.hp<beforeHP;damage+=s.player.health<beforeHealth||s.player.shield<beforeShield;bursts+=events.some(e=>e.id==='robotBurst');receives+=events.some(e=>e.id==='receive');invisible+=!visible;poses+=!!g.pose;
  }
  sequences.push(JSON.stringify({kind,mode,room,initial,steps,restored:a.newWatch(g.kind,g.hp,g.drop,g.pose,g.answer)}));
 }
 const {footAngle,barrelAngle}=await get('foot_aim');
 const feet=[];
 for(let i=0;i<12000;i++){
  const kind=Object.keys(a.WATCH)[i%4],{s,g,room}=scenario(kind,0);
  const w=[240,480,720][i%3],h=[120,270,360][Math.floor(i/3)%3];
  s.game.renderer={width:w,height:h,worldSizeAt:()=>({w,h})};
  s.inside.x=[-10.5,0,.5,40,100,194,336,399.5][i%8];s.inside.dir=i%2?1:-1;
  s.time=i*.071;s.inside.phase=i*.29;s.inside.walk=[0,.25,1][i%3];
  const mode=['keyboard','mouse','pad'][Math.floor(i/8)%3],n=[0,.219999,.22,.220001,1][Math.floor(i/24)%5];
  const stick=[Math.cos(i*.2)*n,Math.sin(i*.2)*n],pointer=i%7?{x:(i*31)%w,y:(i*17)%h}:null;
  s.game.mouse.down=i%3===0;s.sia.padAim=i%4===0?[.8,-.6]:null;
  if(i%5===0)g.hp=0;
  const controls={usingPad:mode==='pad',pad:()=>({axes:[0,0,...stick]}),aim:()=>pointer,sampler:{mode}};
  const ratio=[.5,1,1.5,2][Math.floor(i/27)%4],ww=w*ratio,hh=h*ratio;
  const frame=a.roomFrame(s,ww,hh,room.width),shape={x:[-100,0,40,194,399,600][Math.floor(i/120)%6],y:[-90,-22,0,50][Math.floor(i/720)%4]};
  const deck={x:s.inside.x,time:s.time,phase:s.inside.phase,walk:s.inside.walk,direction:s.inside.dir};
  const memory=copy(s.sia.padAim),result=a.sight(s,controls,shape,g,frame,ww,hh);
  probes.push(JSON.stringify({deck,view:{rendererW:w,rendererH:h,worldW:ww,worldH:hh},controls:{mode,stick,pointer:pointer?[pointer.x,pointer.y]:null,mouseDown:s.game.mouse.down},guard:copy(g),shape,frame,memory,result:{handX:result.hand.x,handY:result.hand.y,tipX:result.tip.x,tipY:result.tip.y,angle:s.sia.angle,direction:s.inside.dir},padAim:copy(s.sia.padAim)}));
 }
 // Exact viewport edges with a positive pull, plus +/- .01 facing and vertical pointer limits.
 for(let edge=0;edge<8;edge++){
  const {s,g}=scenario('lab',0);s.inside.x=100;s.inside.dir=1;s.sia.padAim=null;
  const deck={x:100,time:0,phase:0,walk:0,direction:1},hand=SpriteEVA.grip(100,0,a.deckPose(s));
  const shape={x:hand.x+100,y:hand.y+10},frame={sc:1.5,view:200,origin:shape.x-100,floor:100};
  if(edge<4)frame.origin=shape.x+[-1e-8,0,-200,-200+1e-8][edge];
  else frame.floor=[-shape.y,-shape.y-1e-8,270/1.5-shape.y,270/1.5-shape.y-1e-8][edge-4];
  const c={usingPad:true,pad:()=>({axes:[0,0,1,0]}),aim:()=>null,sampler:{mode:'pad'}},result=a.sight(s,c,shape,g,frame,480,270);
  probes.push(JSON.stringify({deck,view:{rendererW:480,rendererH:270,worldW:480,worldH:270},controls:{mode:'pad',stick:[1,0],pointer:null,mouseDown:false},guard:copy(g),shape,frame,memory:null,result:{handX:result.hand.x,handY:result.hand.y,tipX:result.tip.x,tipY:result.tip.y,angle:s.sia.angle,direction:s.inside.dir},padAim:copy(s.sia.padAim)}));
 }
 for(const x of [99.989999,99.99,99.990001,100,100.009999,100.01,100.010001])for(const dir of [-1,1]){
  const {s,g}=scenario('lab',0);s.inside.x=100;s.inside.dir=dir;
  const deck={x:100,time:0,phase:0,walk:0,direction:dir},shape={x:194,y:-22},frame={sc:1,view:480,origin:0,floor:140},c={usingPad:false,aim:()=>({x,y:140}),sampler:{mode:'mouse'}},result=a.sight(s,c,shape,g,frame,480,270);
  probes.push(JSON.stringify({deck,view:{rendererW:480,rendererH:270,worldW:480,worldH:270},controls:{mode:'mouse',stick:[0,0],pointer:[x,140],mouseDown:false},guard:copy(g),shape,frame,memory:null,result:{handX:result.hand.x,handY:result.hand.y,tipX:result.tip.x,tipY:result.tip.y,angle:s.sia.angle,direction:s.inside.dir},padAim:copy(s.sia.padAim)}));
 }
 // Cone/range/visibility boundaries on a single target: no cylindrical wrap.
 for(const face of [-1,1])for(const dist of [0,1,207.999999,208,208.000001])for(const gap of [-12.000001,-12,-11.999999,-8,-1,0,1,8,11.999999,12,12.000001])for(const hp of [0,1])for(const visible of [false,true]){
  const raw=.13,target={x:face*dist*Math.cos(raw+gap*Math.PI/180),y:dist*Math.sin(raw+gap*Math.PI/180),hp};
  const angle=footAngle(raw,face,0,0,[target],(x,xx)=>xx-x,()=>visible);
  feet.push(JSON.stringify({raw,face,target,visible,angle,barrel:barrelAngle(angle)}));
 }
 const hashes={};for(const [name,lines]of [['sequences',sequences],['sights',probes],['feet',feet]]){const data=zlib.gzipSync(lines.join('\n')+'\n',{level:9});fs.writeFileSync(path.join(D,name+'.jsonl.gz'),data);hashes[name]=crypto.createHash('sha256').update(data).digest('hex');}
 const manifest={authority:'original1.6.7 sight/footAngle/barrelAngle/grip/tip and stepWatch; private sight export appended in VM only, originals untouched; PC only, no App.',sequences:sequences.length,steps:stepCount,hitSteps:shots,suitDamageSteps:damage,bursts,receives,invisible,poseSteps:poses,sightCases:probes.length,footCases:feet.length,hashes};fs.writeFileSync(path.join(D,'manifest.json'),JSON.stringify(manifest,null,2)+'\n');console.log('WATCH_PC_ORACLE55',JSON.stringify(manifest));
})().catch(e=>{console.error(e);process.exit(1)});

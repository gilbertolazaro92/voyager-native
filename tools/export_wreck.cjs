// Oracle057: unmodified orbital_wreck.js and orbital branch of vestige_chest.js.
const fs=require('fs'),path=require('path'),vm=require('vm'),zlib=require('zlib'),crypto=require('crypto'),{createCanvas}=require('@napi-rs/canvas');
const R=path.resolve(__dirname,'..'),B=path.join(R,'reference/original-1.6.7/src/game'),D=path.resolve(process.env.WRECK_ORACLE_DIR||path.join(R,'reference/wreck-1.6.7'));fs.mkdirSync(D,{recursive:true});
const context=vm.createContext({console,document:{createElement(){return createCanvas(1,1)}}}),cache=new Map();
function load(p){p=path.resolve(p);if(cache.has(p))return cache.get(p);const m=new vm.SourceTextModule(fs.readFileSync(p,'utf8'),{context,identifier:p});cache.set(p,m);return m;}
async function get(n){const m=load(path.join(B,n+'.js'));if(m.status==='unlinked')await m.link((s,r)=>load(path.resolve(path.dirname(r.identifier),s)));if(m.status!=='evaluated')await m.evaluate();return m.namespace;}
(async()=>{
 const a=await get('orbital_wreck'),ch=await get('vestige_chest'),{makeSystem}=await get('starsystem'),{Inventory}=await get('inventory'),{ScrewUnit}=await get('field_combat'),{newWatch}=await get('watch_room');
 const copy=x=>JSON.parse(JSON.stringify(x)),files={hosts:[],make:[],signals:[],restore:[],radio:[],sequences:[]};
 const system=s=>({seed:s.seed,bodies:s.bodies.map(b=>({id:b.id,kind:b.kind,seed:b.seed,widthTiles:b.widthTiles}))});
 const systems=Array.from({length:384},(_,i)=>system(makeSystem(i<6?[0,1,4,0x7fffffff,0x80000000,0xffffffff][i]:Math.imul(i,2654435761)>>>0)));
 const wjson=w=>!w?null:{id:w.id,serial:w.serial,tape:w.tape,heard:w.heard,logged:w.logged,bag:w.box.bag.toJSON(),guards:copy(w.guards)};
 for(const sys of systems)for(const star of ['G00','G01','G12'])files.hosts.push({sys,star,host:a.wreckHost(sys,star)});
 for(let i=0;i<96;i++){const sys={seed:i,bodies:i%4===0?[]:[{id:'only',kind:i%4===1?'estacion':i%4===2?'planeta':'luna',seed:42,widthTiles:256}]};for(const star of ['G00','G01','G12'])files.hosts.push({sys,star,host:a.wreckHost(sys,star)});}
 for(const sys of systems){const star='G00',body=sys.bodies.find(b=>b.id===a.wreckHost(sys,star)),fresh=a.makeWreck(sys,body,star);for(let mode=0;mode<18;mode++){
  let raw=null;
  if(mode>0){fresh.heard=true;raw=a.wreckRecord(fresh);}
  if(mode===2)raw.v='1';if(mode===3)raw.id+='wrong';if(mode===4)raw.bag={slots:[]};
  if(mode===5)raw.bag={scrap:9999,iron:9999,copper:9999,crystal:9999,iolite:9999,stone:64};
  if(mode===6)raw.bag={scrap:1,iron:1,copper:1,crystal:1,iolite:1};
  if(mode===7){raw.hp={loom:0,spool:0};delete raw.drops;}
  if(mode===8){raw.hp={loom:0,spool:0};raw.drops={loom:{x:233,n:9,iron:1,copper:1},spool:{x:225,n:9,iron:1,copper:1}};raw.answers={loom:'cleared',spool:'denied'};}
  if(mode===9){raw.hp={loom:0,spool:1};raw.poses={loom:{x:360,y:-46},spool:{x:0,y:0}};raw.drops={loom:{x:382,n:9,iron:1},spool:{x:225,n:3,copper:1}};}
  if(mode===10){raw.hp={loom:-5,spool:999};raw.poses={loom:{x:120,y:-29}};raw.answers={loom:'other',spool:'cleared'};}
  if(mode===11){raw.heard=false;raw.logged=true;}
  if(mode===12){raw.heard='yes';raw.logged=[];raw.bag={slots:['scrap:2','copper:1'],favorites:[0]};}
  if(mode===13){raw.hp={loom:.49,spool:null};raw.drops={loom:{x:233,n:9}};}
  if(mode===14){raw.hp={loom:0,spool:0};raw.drops={loom:{x:233,n:10},spool:{x:225,n:0,iron:1,copper:0}};}
  const inputBody=mode===15?null:mode===16?{...body,id:'wrong'}:mode===17?{...body,widthTiles:body.widthTiles+192}:body;
  const w=a.makeWreck(sys,inputBody,star,raw);files.make.push({sys,star,body:inputBody,raw,result:wjson(w),record:a.wreckRecord(w)});
 }}
 function setup(sys=systems[0],mode=0){const star='G00',body=sys.bodies.find(b=>b.id===a.wreckHost(sys,star)),events=[];
  const s={sistema:sys,starId:star,cuerpo:body,wreck:a.makeWreck(sys,body,star),inside:null,supplyModal:null,ship:{canNavigate:true,mooredWreck:false,vx:12,vy:-4,y:83,targetY:22},player:{health:25,maxHealth:120,shield:7,maxShield:80,jetFuel:9,maxJet:66,shieldRechargeDelay:3},sia:new ScrewUnit({mode:'fuego'}),inventario:new Inventory(mode%2?{slots:Array(16).fill('stone:64')}:null),hud:{toolRect:{q:1}},drillRun:{on:true},minando:true,rayo:{n:1},consoleHeld:false,field:{clear(){events.push({type:'fieldClear'});}},game:{touch:{setActive(){}},audio:{play(id,value=1,pan=0,pitch=1,dialogue=false){events.push({type:'play',id,value,pan,pitch,dialogue});}}}};
  s.sia.waitRelease=false;s.sia.flash=.05;s.sia.heat=2;s.sia.padAim=[.8,-.6];return {s,sys,star,body,events};
 }
 const modal=d=>!d?null:{kind:d.kind,...(d.focus!==undefined?{focus:d.focus}:{}),...(d.from!==undefined?{from:d.from}:{}),...(d.key!==undefined?{key:d.key,side:d.side,index:d.index}:{})};
 const cabin=a=>!a?null:{orbital:a.orbital||'',room:a.room,x:a.x,dir:a.dir,phase:a.phase||0,walk:a.walk||0,flash:a.flash??.27,moor:a.moor?copy(a.moor):null};
 const snap=s=>({wreck:wjson(s.wreck),inside:cabin(s.inside),modal:modal(s.supplyModal),ship:copy(s.ship),player:copy(s.player),tool:{fire:s.sia.mode==='fuego',cap:s.sia.cap,heat:s.sia.heat,lock:s.sia.lock,delay:s.sia.delay,angle:s.sia.angle,flash:s.sia.flash,waitRelease:s.sia.waitRelease},padAim:copy(s.sia.padAim),bag:s.inventario.toJSON(),toolRect:s.hud.toolRect,drillRun:s.drillRun,mining:s.minando,ray:s.rayo,consoleHeld:!!s.consoleHeld});
 const ev=e=>e.map(q=>({type:q.type,id:q.id||'',wave:'',channel:'',value:q.value||0,duration:0,gain:0,pan:q.pan||0,pitch:q.pitch??1,dialogue:!!q.dialogue}));
 for(let i=0;i<2048;i++){const sys=systems[i%systems.length],star=i%7===0?'G12':'G00',host=a.wreckHost(sys,star),b=sys.bodies.find(b=>b.id===host)||sys.bodies[0],w=a.makeWreck(sys,b,star),live=!!(i&1);if(w){w.heard=!!(i&2);w.logged=!!(i&4);}
  let rec=w?{v:0,id:w.id,heard:!!(i&8),logged:!!(i&16)}:{id:'bad',heard:true};if(i&32)rec.id+='wrong';
  const s={sistema:sys,starId:star,cuerpo:{id:live?b.id:'other'},wreck:w,progreso:{[b.id]:{wreck:rec}}},query=i%17===0?null:i%19===0?{...b,kind:'estacion'}:b;
  files.signals.push({sys,star,current:s.cuerpo.id,live:wjson(w),progress:{[b.id]:rec},body:query,result:a.knownSignal(s,query)});
 }
 for(let i=0;i<3072;i++){const {s,sys,star,body,events}=setup(systems[i%systems.length]);s.wreck.heard=!(i&1);s.ship.canNavigate=!(i&2);
  const rooms=['collar','loom','spool','missing','constructor','__proto__'],xs=[-10,14,100,276,1000,null,'40',true],dirs=[-1,1,0,'-1'];
  const raw={id:s.wreck.id+(i&4?'bad':''),room:rooms[Math.floor(i/8)%6],x:xs[Math.floor(i/48)%8],dir:dirs[Math.floor(i/384)%4],moor:{dir:i%3===0?-1:i%3===1?1:'1',t:[-2,0,1.599999,1.6,4,null,'0.4'][Math.floor(i/12)%7]}};
  const initial=snap(s),ok=a.restoreBoard(s,raw);files.restore.push({sys,star,body,initial,raw,ok,state:snap(s),board:a.boardRecord(s),events:ev(events)});
 }
 for(let i=0;i<512;i++){const {s,sys,star,body,events}=setup();if(i&1)s.wreck=null;s.yard=!!(i&2);if(i&4)s.inside={orbital:'other',room:'collar',x:30,dir:1};s.ship.canNavigate=!(i&8);s.paused=!!(i&16);s.invOpen=!!(i&32);s.viaje=!!(i&64);s.mapaAbierto=!!(i&128);if(i&256)s.supplyModal={kind:'other'};
  const initial=snap(s),flags={yard:!!s.yard,paused:!!s.paused,invOpen:!!s.invOpen,travel:!!s.viaje,mapOpen:!!s.mapaAbierto},range=a.radioRange(s),ok=a.tuneWreck(s);files.radio.push({sys,star,body,initial,flags,range,ok,state:snap(s),events:ev(events)});
 }
 function patch(s,p){if(p.x!==undefined&&s.inside)s.inside.x=p.x;if(p.modal===null)s.supplyModal=null;for(const k of ['paused','invOpen','yard'])if(p[k]!==undefined)s[k]=p[k];if(p.index!==undefined&&s.supplyModal)s.supplyModal.index=p.index;if(p.side!==undefined&&s.supplyModal)s.supplyModal.side=p.side;if(p.freeSlot!==undefined)s.inventario.slots[p.freeSlot]=null;}
 for(let mode=0;mode<64;mode++){const {s,sys,star,body,events}=setup(systems[mode],mode),initial=snap(s),steps=[];
  function run(op,args=null,p={}){events.length=0;patch(s,p);let result=null;
   if(op==='hear')result=a.hearWreck(s);else if(op==='tune')result=a.tuneWreck(s);else if(op==='dock')result=a.dockWreck(s);else if(op==='moor')result=a.moorStep(s,args);else if(op==='door')result=a.useWreckDoor(s,args);else if(op==='box')result=!!a.wreckBox(s,args);else if(op==='open')result=ch.openBox(s,args);else if(op==='move')result=ch.moveBox(s,args);else if(op==='rescue')result=a.rescueBoard(s);else if(op==='restore')result=a.restoreBoard(s,args);else if(op==='roundtrip'){const rec=a.wreckRecord(s.wreck);s.wreck=a.makeWreck(sys,body,star,rec);result=true;}
   steps.push({op,args,patch:p,result,state:snap(s),board:a.boardRecord(s),record:a.wreckRecord(s.wreck),events:ev(events)});
  }
  run('hear');run('hear');run('tune');run('tune');run('dock');run('tune');run('door','loom',{x:254});for(const dt of [0,.4,.6,.599998,.000001,.001])run('moor',dt);run('door','loom',{x:228.999999});run('door','loom',{x:229});run('door','spool',{x:305.999999});run('door','spool',{x:306});run('door','record',{x:130});run('box','box0',{x:253.999999});run('box','box0',{x:254});run('open','box0');run('move',64,{paused:true});run('move',64,{paused:false,invOpen:true});run('move',64,{invOpen:false,yard:true});run('move',64,{yard:false,side:'bag'});run('move',64,{side:'box',index:-1});run('move',64,{index:.5});run('move',0,{index:0});run('move',.5);run('move',9007199254740992);run('move',2);run('move',64,{freeSlot:15});run('open','box0');run('move',64);run('open','box0');run('move',64);run('open','box0');run('move',64);run('roundtrip');run('rescue');run('door','loom',{x:254});run('door','collar',{x:34});run('door','undock',{x:34});run('door','loom',{x:254});for(const dt of [.4,.4,.4,.399998,.000002])run('moor',dt);run('rescue');run('restore',{id:s.wreck.id,room:'spool',x:999,dir:-1});run('box','box0',{x:304});run('box','box0',{x:304.000001});run('rescue');run('restore',{id:'bad',room:'collar',x:40});run('restore',{id:s.wreck.id,room:'collar',x:40,dir:1,moor:{dir:-1,t:1.6}});run('moor',0);run('roundtrip');
  files.sequences.push({sys,star,body,mode,initial,steps});
 }
 const hashes={},counts={};for(const [name,rows]of Object.entries(files)){const bytes=zlib.gzipSync(rows.map(x=>JSON.stringify(x)).join('\n')+'\n',{level:9});fs.writeFileSync(path.join(D,name+'.jsonl.gz'),bytes);hashes[name]=crypto.createHash('sha256').update(bytes).digest('hex');counts[name]=rows.length;}
 const manifest={authority:'unmodified original1.6.7 orbital_wreck and orbital vestige_chest; catalog systems from original makeSystem, synthetic empty/single-kind host cases identified; no flight/render/App/touch',counts,actionSteps:files.sequences.reduce((n,s)=>n+s.steps.length,0),hashes};fs.writeFileSync(path.join(D,'manifest.json'),JSON.stringify(manifest,null,2)+'\n');console.log('WRECK_ORACLE57',JSON.stringify(manifest));
})().catch(e=>{console.error(e);process.exit(1)});

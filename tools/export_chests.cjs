// Oracle053: unmodified newWatch/watchShape/roomFrame + fill/save/local vestige_chest operations.
const fs=require('fs'),path=require('path'),vm=require('vm'),zlib=require('zlib'),crypto=require('crypto'),{createCanvas}=require('@napi-rs/canvas');
const R=path.resolve(__dirname,'..'),B=path.join(R,'reference/original-1.6.7/src/game'),D=path.resolve(process.env.CHEST_ORACLE_DIR||path.join(R,'reference/chests-1.6.7'));fs.mkdirSync(D,{recursive:true});
const context=vm.createContext({console,document:{createElement(){return createCanvas(1,1)}}}),cache=new Map();
function load(p){p=path.resolve(p);if(cache.has(p))return cache.get(p);const m=new vm.SourceTextModule(fs.readFileSync(p,'utf8'),{context,identifier:p});cache.set(p,m);return m;}
async function get(n){const m=load(path.join(B,n+'.js'));if(m.status==='unlinked')await m.link((s,r)=>load(path.resolve(path.dirname(r.identifier),s)));if(m.status!=='evaluated')await m.evaluate();return m.namespace;}
(async()=>{
 const w=await get('watch_room'),c=await get('vestige_chest'),{Inventory}=await get('inventory'),v=await get('vestige_sites'),g=await get('galaxy'),{Planet}=await get('world'),{Ship}=await get('ship'),field=await get('field_layout');
 const guardRows=[],bags=[],fills=[],access=[],transactions=[];const copy=x=>JSON.parse(JSON.stringify(x));
 const values=[null,false,true,0,-.01,-.5,.49,.5,1,23.5,24,30,99,1e300,'0',{},[],9007199254740991];
 const poses=[null,{x:200,y:-30},{x:-1,y:-100},{x:999,y:4},{x:null,y:-20},{x:true,y:-20},{x:'200',y:-20},{x:200},{x:[],y:-20},{x:1e308,y:1e308},{x:33.5,y:-14}];
 const drops=[null,{},...['lab','dome','loom','spool'].map(k=>({x:w.WATCH[k].mount+22,n:2})),{x:55,n:0,iron:1,copper:1},{x:55,n:2},{x:224,n:0},{x:224,n:1,iron:null},{x:224,n:1,iron:true},{x:224,n:-1},{x:224,n:7},{x:224.5,n:1},{x:224,n:'2'},{x:224,n:2,iron:1,copper:1,extra:9}];
 for(const kind of Object.keys(w.WATCH))for(let i=0;i<values.length;i++)for(let j=0;j<drops.length;j++)for(const p of [0,10]){
  const a={kind,hp:values[i],drop:drops[j],pose:poses[(j+p)%poses.length],answer:['denied','cleared','bad',null][(i+j)%4]};
  const guard=w.newWatch(a.kind,a.hp,a.drop,a.pose,a.answer),shapes=[null,{t:0,x:77},{t:1.2345,x:333},{t:80,x:42}].map(z=>({runtime:z,result:w.watchShape(guard,z)}));
  guardRows.push(JSON.stringify({...a,result:guard,shapes}));
 }
 // Missing/null are distinct only where original explicitly tests undefined (e.g. metal flags).
 for(const kind of Object.keys(w.WATCH))for(const tag of ['missing','nan','infinity','minusInfinity']){const hp={missing:undefined,nan:NaN,infinity:Infinity,minusInfinity:-Infinity}[tag];const a={kind,hpTag:tag,drop:{x:224,n:1},pose:{x:33,y:-30}};guardRows.push(JSON.stringify({...a,result:w.newWatch(kind,hp,a.drop,a.pose),shapes:[]}));}
 const bagCases=[null,{},false,{scrap:9,iron:2,copper:2},{scrap:'  0x41 ',iron:'3.9',copper:true},{scrap:[3],iron:[[2]],copper:'1e3'},{scrap:'9'.repeat(400),iron:'1e-9999',copper:9007199254740992},{slots:['scrap:5','iron:2junk','copper:+7e8','scrap:0x20','scrap','scrap:-1','stone:999999999999999999999',null],favorites:[0,1,2,-1,8,1.5,'2',true]},{slots:['scrap:9'.repeat(2),'copper:\u20034z','iron:0','iron:  \ufeff3','iron:Infinity','scrap:'+ '9'.repeat(400),'iron:3:2','crystal:2.7']},{slots:[],scrap:20},{slots:'bad',scrap:4},...['','.1','-0','0b11','0o10','+0x10','1x','1e2','1e-999','Infinity','NaN','  12  ','\u200312','1.'].map(s=>({scrap:s,iron:[s]}))];
 for(const size of [8,16,32])for(const data of bagCases)bags.push(JSON.stringify({size,data,result:new Inventory(copy(data),size).toJSON()}));
 const seeds=[0,1,2,4,41,0x7fffffff,0x80000000,0xfffffffe,0xffffffff,...Array.from({length:55},(_,i)=>Math.imul(i+9,2654435761)>>>0)];
 const show=list=>list.map(q=>({id:q.id,kind:q.kind,tx:q.tx,ty:q.ty,guard:q.guard,chests:q.chests.map(b=>({key:b.key,cr:b.cr,bag:b.bag.toJSON()})),storedDeleted:!Object.hasOwn(q,'stored')}));
 function filled(seed,site){return c.fillVestiges(copy(site),seed);}
 for(const seed of seeds)for(const kind of ['lab','dome'])for(const tx of [0,1,511,2047])for(let mode=0;mode<18;mode++){
  const input=[{kind,tx,ty:kind==='lab'?60:86,id:`${kind}:${tx}:60`}],fresh=filled(seed,input),saved=c.saveVestiges({sistema:{seed},cuerpo:{id:'P0'},ruins:fresh}).sites[0];
  if(mode===1)input[0].stored=copy(saved);if(mode===2)input[0].stored={};if(mode===3)input[0].stored={boxes:[]};
  if(mode>=4){input[0].stored=copy(saved);const a=input[0].stored;a.guardHP=0;a.guardDrop={x:w.WATCH[kind].mount+22,n:2,iron:1,copper:1};a.answer='cleared';
   if(mode===4)a.boxes=kind==='lab'?[{cr:999},{cr:999}]:[{bag:{scrap:999,iron:999,copper:999,crystal:999}},{bag:{scrap:999,iron:999,copper:999,crystal:999}}];
   if(mode===5)a.boxes=kind==='lab'?[{cr:1},{cr:0}]:[{bag:{scrap:1}},{bag:{copper:1,iron:1,crystal:1}}];
   if(mode===6)a.boxes=kind==='lab'?[{cr:'3'},{cr:1.5}]:[{bag:{gold:64}},{bag:{scrap:0,iron:0}}];
   if(mode===7)a.guardHP=-.01;if(mode===8)a.guardDrop.n=99;if(mode===9)a.guardPose={x:33,y:-28};
   if(mode===10)a.boxes=null;if(mode===11)input[0].stored=false;if(mode===12)input[0].stored=[];
   if(mode===13)a.boxes=kind==='lab'?[{cr:-2},{cr:1e300}]:[{bag:{slots:['scrap:1','scrap:1','scrap:1','iron:64','copper:64'],favorites:[0,1,2]}},{bag:{slots:['scrap:1','iron:1','copper:1','crystal:1'],favorites:[0,1,2,3]}}];
   if(mode===14)a.boxes={'0':a.boxes[0],'1':a.boxes[1]};
   if(mode===15)a.boxes=kind==='lab'?[{cr:0},{cr:0}]:[{bag:{slots:[]}},{bag:{slots:[]}}];
   if(mode===16)input.push({kind,tx:(tx+5)%2048,ty:61,id:'second'});
   if(mode===17){a.guardHP=24;a.answer='denied';a.guardPose={x:400,y:0};}
  }
  const list=filled(seed,input),savedOut=c.saveVestiges({sistema:{seed},cuerpo:{id:'P0'},ruins:list});fills.push(JSON.stringify({seed,mode,input,result:show(list),save:savedOut}));
 }
 // Real placed sites from fresh source assembly, explicitly without forced Sol sponsors.
 let realSites=0;
 for(const seed of seeds.slice(0,8)){const sys=g.chartedSystem(g.makeGalaxy(seed).byId.G00,'normal');for(const body of sys.bodies){if(body.kind==='estacion')continue;const planet=new Planet(body),ship=new Ship(planet,planet.spawnX+96),s={sistema:sys,cuerpo:body,planet,ship,...field.fieldLayout(sys,body,planet,ship)},sites=v.placeVestiges(s,null,null,{});if(!sites.length)continue;const list=c.fillVestiges(sites,planet.seed),input=sites.map(q=>({kind:q.kind,tx:q.tx,ty:q.ty,id:q.id}));realSites+=sites.length;fills.push(JSON.stringify({seed:planet.seed,mode:100,input,result:show(list),save:c.saveVestiges({sistema:{seed:planet.seed},cuerpo:{id:'P0'},ruins:list})}));}}
 function scene(kind='dome'){
  const ruins=filled(4,[{kind,tx:7,ty:60,id:'site'}]);return {ruins,inside:{site:'site',room:kind,x:kind==='lab'?145:137},ship:{free:true},inventario:new Inventory(),locker:new Inventory(null,8),workshop:{credits:0},hab:{},game:{crew:{active:false}},supplyModal:null};
 }
 const descriptor=s=>({inside:s.inside,paused:!!s.paused,invOpen:!!s.invOpen,yard:!!s.yard,free:s.ship.free,hab:!!s.hab,owner:!s.game.crew.active||s.game.crew.fleet.ownerAccess(),modal:s.supplyModal});
 const modal=d=>!d?null:{kind:d.kind,key:d.key,side:d.side,index:d.index,rects:d.rects,receipt:d.receipt,...(d.enemy?{enemy:true}:{})};
 const box=b=>b?{key:b.key,personal:!!b.personal,cr:b.cr??null,bag:b.bag.toJSON()}:null;
 const view=s=>{const a=c.chestView(s);return a?{cash:!!a.cash,put:!!a.put,personal:!!a.personal,slots:copy(a.slots),inv:a.inv.toJSON(),other:a.other?.toJSON()??null}:null;};
 for(const kind of ['lab','dome','locker'])for(const dx of [-25.001,-25,0,25,25.001])for(let gate=0;gate<12;gate++)for(const key of ['box0','box1','locker','bad']){
  const s=scene(kind==='locker'?'dome':kind);if(kind==='locker')s.inside={room:'bunk',x:186};if(kind!=='locker'&&key==='box1')s.inside.x=kind==='lab'?280:258;s.inside.x+=dx;
  if(gate===1)s.paused=true;if(gate===2)s.invOpen=true;if(gate===3)s.yard=true;if(gate===4)s.ship.free=false;if(gate===5)s.hab=null;if(gate===6)s.game.crew={active:true,fleet:{ownerAccess:()=>false}};if(gate===7)s.inside.site='other';if(gate===8)s.inside.room='wrong';if(gate===9)s.supplyModal={kind:'chest',key:'box0',side:'bag',index:0};if(gate===10)s.supplyModal={kind:'chest',key:'box0',side:'box',index:0,enemy:true};if(gate===11)s.inside=null;
  const before=descriptor(s),at=box(c.boxAt(s,key)),opened=c.openBox(s,key);access.push(JSON.stringify({kind,dx,gate,key,before,box:at,opened,modal:modal(s.supplyModal),view:view(s)}));
 }
 // Transactions retain live access checks after opening. Events are explicit, never auto-loot.
 for(const kind of ['lab','dome','locker'])for(let mode=0;mode<14;mode++){
  const s=scene(kind==='locker'?'dome':kind);if(kind==='locker')s.inside={room:'bunk',x:186};s.locker.add('iron',12);s.locker.add('scrap',5);s.inventario.add('scrap',62);if(mode===1)s.inventario=new Inventory({slots:Array(16).fill('stone:64')});if(mode===2)s.inventario=new Inventory({slots:['scrap:63',...Array(15).fill('stone:64')]});if(mode===3)s.inventario.slots[0].fav=true;if(mode===4)s.workshop.credits=Number.MAX_SAFE_INTEGER;if(mode===5)s.workshop.credits=Number.MAX_SAFE_INTEGER-1;
  if(mode===12){if(kind==='locker')s.locker.slots[0].fav=true;else if(kind==='dome')s.ruins[0].chests[0].bag.slots[0].fav=true;}
  if(mode===13)s.workshop.credits=.5;
  const initial={inventory:s.inventario.toJSON(),locker:s.locker.toJSON(),credits:s.workshop.credits};c.openBox(s,kind==='locker'?'locker':'box0');
  const commands=[{qty:1,index:0},{qty:64,index:0},{qty:9007199254740991,index:1},{qty:1.5,index:0},{qty:0,index:0},{qty:-1,index:0},{qty:1,index:1.5},{qty:1,index:-1},{qty:1,index:999},{qty:64,index:1},{qty:64,index:0,side:'bag'},{qty:64,index:0,side:'box'}],steps=[];
  for(let i=0;i<commands.length;i++){const cmd=commands[i];if(s.supplyModal){s.supplyModal.index=cmd.index;if(cmd.side)s.supplyModal.side=cmd.side;}if(mode===6&&i===1)s.paused=true;if(mode===7&&i===1)s.inside.x+=26;if(mode===8&&i===1)s.ship.free=false;if(mode===9&&i===1)s.hab=null;if(mode===10&&i===1)s.game.crew={active:true,fleet:{ownerAccess:()=>false}};if(mode===11&&i===1)s.invOpen=true;
   const n=c.moveBox(s,cmd.qty);steps.push({cmd,n,view:view(s),inventory:s.inventario.toJSON(),locker:s.locker.toJSON(),credits:s.workshop.credits,save:c.saveVestiges({sistema:{seed:4},cuerpo:{id:'P0'},ruins:s.ruins})});
  }transactions.push(JSON.stringify({kind,mode,initial,steps}));
 }
 const frames=[];for(const height of [120,185,270,600])for(const width of [240,480,960])for(const W of [322,340,400])for(const x of [0,34,186,339])frames.push({height,width,W,x,result:w.roomFrame({game:{renderer:{height}},inside:{x}},width,height,W)});
 guardRows.push(JSON.stringify({frames}));
 const hashes={};for(const [name,lines]of [['guards',guardRows],['bags',bags],['fills',fills],['access',access],['transactions',transactions]]){const data=zlib.gzipSync(lines.join('\n')+'\n',{level:9});fs.writeFileSync(path.join(D,name+'.jsonl.gz'),data);hashes[name]=crypto.createHash('sha256').update(data).digest('hex');}
 const manifest={authority:'unmodified original1.6.7 watch_room initialization/shape/frame; vestige_chest local ruins/locker; Inventory.load. Synthetic economic fixtures distinguished from placed terrain sites. No guard AI, orbital/fort economy or App.',guards:guardRows.length-1,frames:frames.length,bags:bags.length,fills:fills.length,realPlacedSites:realSites,access:access.length,transactionSequences:transactions.length,transactionSteps:transactions.reduce((a,s)=>a+JSON.parse(s).steps.length,0),hashes};fs.writeFileSync(path.join(D,'manifest.json'),JSON.stringify(manifest,null,2)+'\n');console.log('CHESTS_ORACLE53',JSON.stringify(manifest));
})().catch(e=>{console.error(e);process.exit(1)});

// Build-only original1.6.11 reactor/gear_storage/jumpQuote oracle. No canvas/npm.
const fs=require('fs'),path=require('path'),vm=require('vm'),crypto=require('crypto'),zlib=require('zlib');
const R=path.resolve(__dirname,'..'),B=path.join(R,'reference/original-1.6.11/src/game'),D=path.join(R,'reference/reactor-1.6.11');fs.mkdirSync(D,{recursive:true});
const ctx=vm.createContext({console}),cache=new Map(),denied={
 'cabinet.js':['bookRecord'],'course_log.js':['jumpCourse'],'return_ledger.js':['returnFields'],
 'surface_extent.js':['surfaceStamp','resolveSurfaces'],'starsystem.js':['makeSystem','cuerpoInicial'],
 'alcaudon_model.js':['alcaudonRecord'],'supply_logic.js':['newWorkshop']};
function load(p){p=path.resolve(p);if(cache.has(p))return cache.get(p);const n=path.basename(p);let m;
 if(denied[n])m=new vm.SyntheticModule(denied[n],function(){for(const k of denied[n])this.setExport(k,()=>{throw Error('out-of-scope dependency '+n+'.'+k)})},{context:ctx,identifier:p});
 else m=new vm.SourceTextModule(fs.readFileSync(p,'utf8'),{context:ctx,identifier:p});cache.set(p,m);return m;}
(async()=>{const root=new vm.SourceTextModule("import * as r from './reactor_model.js';import * as p from './gear_storage.js';import * as g from './galaxy.js';import * as d from './jump_drive.js';import {Inventory} from './inventory.js';export {r,p,g,d,Inventory};",{context:ctx,identifier:path.join(B,'oracle67.js')});await root.link((s,r)=>load(path.resolve(path.dirname(r.identifier),s)));await root.evaluate();const{r,p,g,d,Inventory}=root.namespace;
 const rows=[],counts={},put=(op,input,result)=>{rows.push(JSON.stringify({op,input,result}));counts[op]=(counts[op]||0)+1;},clone=v=>JSON.parse(JSON.stringify(v));
 const inv=(slots=[],favorites=[],size=16)=>({v:3,slots:[...slots,...Array(size).fill(null)].slice(0,size),favorites});
 function scene(a){return{reactor:r.reactorRecord(a.core),inventario:new Inventory(a.inv),bodega:new Inventory(a.cargo,32),workshop:{credits:a.credits},hab:a.storage.hab?{}:null,locker:new Inventory(a.storage.locker,8),starId:a.storage.star,cuerpo:{id:a.storage.body},progreso:clone(a.storage.progress),distant:clone(a.storage.distant),ship:{aboard:a.cabin.aboard,phase:a.cabin.phase},inside:a.cabin.inside?{}:null,viaje:a.cabin.travel?{}:null,supplyModal:{kind:a.service.kind,page:a.service.page},yard:{walk:a.service.walk,node:a.service.node,near:()=>a.service.near?{to:a.service.near}:null}};}
 function capture(s){return{core:s.reactor,inv:s.inventario.toJSON(),cargo:s.bodega.toJSON(),credits:s.workshop.credits,locker:s.locker.toJSON(),progress:s.progreso,distant:s.distant};}
 const values=[null,false,true,0,1,2,'2',{},[],100,-1,1.5,9007199254740991,9007199254740992];
 for(const fitted of values)for(const v of values)for(const charge of values){const raw={installed:fitted,v,charge};put('record',raw,r.reactorRecord(raw));}
 for(const raw of values)put('record',raw,r.reactorRecord(raw));
 for(const installed of[false,true])for(let charge=-5;charge<=105;charge++)put('reserve',{installed,charge},r.reserveReading({installed,charge}));
 const phases=['outside','approach','boarding','closing','ready','landed','opening','disembark','flight','orbit','moored',''];
 for(const aboard of[false,true])for(const inside of[false,true])for(const travel of[false,true])for(const phase of phases){let c={aboard,inside,travel,phase};put('cabin',c,r.inCabin({ship:{aboard,phase},inside:inside?{}:null,viaje:travel?{}:null}));}
 const prefixes=['1','0','-1','+2','  03x','0x10','1.5','2e4','Infinity','NaN','000','-0','0001:later','\u00a02','\ufeff+1','9'.repeat(350),'999x','+','--1','١',' 0.1'];
 for(let i=0;i<4096;i++){const s={star:'G00',body:'P0',hab:!!(i&1),locker:inv([],[],8),progress:{},distant:{}},id=i%2?'reactorCore':'shrikeModule',text=id+':'+prefixes[i%prefixes.length];
  const row={hab:i%7?{x:1}:null,locker:{slots:[null,null,text]}};const mode=i%13;
  if(mode===0)s.locker=inv([id+':1'],[0],8);
  else if(mode===1)s.progress.P0={hab:true,locker:{slots:[id+':1']}};
  else if(mode===2)s.progress.P1=row;
  else if(mode===3)s.progress.P1={hab:true,locker:{slots:[...Array(8).fill(null),id+':1']}};
  else if(mode===4)s.distant.G01={P0:row};
  else if(mode===5){s.progress={P1:row,P0:{hab:true,locker:{slots:[id+':1']}}};s.distant.G01={P0:row};}
  else if(mode===6){s.distant={G10:{P0:row},G01:{P2:{hab:true,locker:{slots:[id+':1']}}}};}
  else if(mode===7)s.progress={9:row,2:{hab:true,locker:{slots:[id+':1']}}};
  else if(mode===8)s.progress={P1:{hab:'yes',locker:{slots:[text,4,null,{}]}}};
  else if(mode===9)s.progress={P1:{hab:true,locker:{slots:id+':1'}}};
  else if(mode===10)s.distant={G00:{P0:{hab:true,locker:{slots:[id+':1']}}},G01:{P0:row}};
  else if(mode===11)s.progress=[{hab:true,locker:{slots:[text]}}];
  else s.progress={P1:{hab:true,locker:{slots:['x'+id+':1',id+'X:2',id+':0',text]}}};
  const a={core:{v:2,installed:false,charge:0},inv:inv(),cargo:inv([],[],32),credits:0,storage:s,cabin:{aboard:false,phase:'outside'},service:{}};put('storage',{storage:s,id},p.storedPart(scene(a),id));
 }
 const stats={buy:{},install:{},recharge:{}};
 for(let i=0;i<8192;i++){const mode=i%16,cycle=Math.floor(i/16),a={core:{v:2,installed:false,charge:0},inv:inv(),cargo:inv([],[],32),credits:20,storage:{star:'G00',body:'P0',hab:false,locker:inv([],[],8),progress:{},distant:{}},cabin:{aboard:true,inside:false,travel:false,phase:'ready'},service:{kind:'shipyard',page:'reactor',walk:true,node:'M-01',near:'coreCradle'}};
  a.inv=inv(['iolite:30']);let slot=0;
  if(mode===0)a.inv=inv(['iolite:30',...Array(15).fill('stone:64')]);
  if(mode===1)a.inv=inv(['iolite:31',...Array(15).fill('stone:64')]);
  if(mode===2)a.inv=inv(['iolite:29']);if(mode===3)a.credits=19;
  if(mode===4)a.inv=inv(['reactorCore:2'],cycle%3===0?[0]:[]);
  if(mode===5)a.cargo=inv(['reactorCore:1'],[],32);
  if(mode===6){a.storage.hab=true;a.storage.locker=inv(['reactorCore:1'],[0],8);}
  if(mode===7)a.storage.distant={G01:{P0:{hab:true,locker:{slots:['reactorCore:1']}}}};
  if(mode===8)a.core={v:2,installed:true,charge:cycle%101};
  if(mode>=9){a.core={v:2,installed:mode!==12,charge:cycle%101};a.inv=inv(['termoxita:'+((cycle*7)%64+1),'termoxita:'+((cycle*11)%64+1),'termoxita:17','iolite:30'],[1]);a.service.kind='systems';if(mode===10)a.inv=inv(['termoxita:64'],[0]);if(mode===11){a.inv=inv();a.cargo=inv(['termoxita:64'],[],32);}if(mode===13)a.cabin.aboard=false;if(mode===14)a.service.page='shrike';if(mode===15){a.core.installed=false;a.inv=inv(['reactorCore:1']);a.service.kind='shipyard';}}
  if(cycle%7===0)a.cabin.phase=phases[cycle%phases.length];
  if(cycle%9===0)a.cabin.inside=true;if(cycle%11===0)a.cabin.travel=true;
  if(cycle%5===1)a.service.walk=false;if(cycle%5===2)a.service.near='other';if(cycle%5===3)a.service.node='M-02';if(cycle%5===4&&mode<9)a.service.page='shrike';
  if(cycle%17===0)slot=16;if(cycle%19===0)slot=-1;if(cycle%23===0)slot=.5;
  const s=scene(a),result={stored:p.storedPart(s,'reactorCore'),coreQuote:r.coreQuote(s),installReason:r.installReason(s,slot),chargeQuote:r.chargeQuote(s),freeIO:r.spendable(s.inventario,'iolite'),freeOre:r.spendable(s.inventario,'termoxita')};
  let v=scene(a),why=r.buyCore(v);result.buy={why,state:capture(v)};stats.buy[why]=(stats.buy[why]||0)+1;
  v=scene(a);why=r.installCore(v,slot);result.install={why,state:capture(v)};stats.install[why]=(stats.install[why]||0)+1;
  v=scene(a);let offer=r.rechargeCore(v);result.recharge={result:offer,state:capture(v)};stats.recharge[offer.why]=(stats.recharge[offer.why]||0)+1;
  v=scene(a);const n=cycle%140;result.remove={n:r.removeFree(v.inventario,mode%2?'termoxita':'iolite',n),stock:v.inventario.toJSON()};put('transaction',{state:a,slot,removeId:mode%2?'termoxita':'iolite',removeN:n},result);
 }
 let jumpReasons={};for(let i=0;i<16384;i++){let a=g.makeGalaxy(Math.imul(i%64,2654435761)>>>0,12),from=a.stars[(i>>6)%32],to=i%13===0?null:a.stars[i%96],core={v:2,installed:!!(i&1),charge:(i*7)%101},cabin={aboard:!!(i&2),inside:!!(i&4),travel:!!(i&8),phase:phases[(i>>5)%phases.length]},canNavigate=!!(i&16);const s={atlas:a,starId:from.id,reactor:core,ship:{aboard:cabin.aboard,phase:cabin.phase,canNavigate},inside:cabin.inside?{}:null,viaje:cabin.travel?{}:null};let q=d.jumpQuote(s,to);jumpReasons[q.why]=(jumpReasons[q.why]||0)+1;put('jump',{from,to,core,cabin,canNavigate},q);}
 const data=Buffer.from(rows.join('\n')+'\n');fs.writeFileSync(path.join(D,'vectors.jsonl.gz'),zlib.gzipSync(data,{level:9}));const sha=p=>crypto.createHash('sha256').update(fs.readFileSync(p)).digest('hex'),source={};for(const n of ['reactor_model.js','gear_storage.js','inventory.js','yard_plan.js','util.js','galaxy.js','jump_drive.js'])source[n]=sha(path.join(B,n));const manifest={authority:'Unmodified original1.6.11 reactor_model,gear_storage(single-player),inventory,galaxy and jump_drive.jumpQuote modules. Uncalled arrival/world/equipment dependencies are denied stubs.',counts,rows:rows.length,uncompressedBytes:data.length,transactionReasons:stats,jumpReasons,source,files:{'vectors.jsonl.gz':sha(path.join(D,'vectors.jsonl.gz'))}};fs.writeFileSync(path.join(D,'manifest.json'),JSON.stringify(manifest,null,2)+'\n');console.log(JSON.stringify(manifest));})().catch(e=>{console.error(e);process.exit(1)});

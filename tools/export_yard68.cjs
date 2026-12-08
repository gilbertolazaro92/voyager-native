// Build-only oracle: unmodified ordinary YardVisit1.6.11 and real geometry/levels/yard plan.
const fs=require('fs'),path=require('path'),vm=require('vm'),crypto=require('crypto'),zlib=require('zlib');
const R=path.resolve(__dirname,'..'),B=path.join(R,'reference/original-1.6.11/src/game'),D=path.join(R,'reference/yard-visit-1.6.11');fs.mkdirSync(D,{recursive:true});
const ctx=vm.createContext({console}),cache=new Map();let guardCalls=0;
const deny=n=>()=>{throw Error('out of scope '+n)};
function load(p){p=path.resolve(p);if(cache.has(p))return cache.get(p);const n=path.basename(p);let m;
 if(n==='pilot_livery.js')m=new vm.SyntheticModule(['paintBand'],function(){this.setExport('paintBand',deny('render'))},{context:ctx,identifier:p});
 else if(n==='fort_inside.js')m=new vm.SyntheticModule(['fortGuards','cleanedRooms'],function(){for(const k of['fortGuards','cleanedRooms'])this.setExport(k,deny(k))},{context:ctx,identifier:p});
 else if(n==='fort_watch.js')m=new vm.SyntheticModule(['fortNear','openFortBox'],function(){this.setExport('fortNear',y=>{if(y.def.fortress)throw Error('Fortress outside contract');++guardCalls;return null;});this.setExport('openFortBox',deny('fortress chest'));},{context:ctx,identifier:p});
 else m=new vm.SourceTextModule(fs.readFileSync(p,'utf8'),{context:ctx,identifier:p});cache.set(p,m);return m;}
(async()=>{const root=new vm.SourceTextModule("import {YardVisit} from './yard_visit.js';import {makeYard} from './yard_plan.js';export {YardVisit,makeYard};",{context:ctx,identifier:path.join(B,'oracle68.js')});await root.link((s,r)=>load(path.resolve(path.dirname(r.identifier),s)));await root.evaluate();const {YardVisit,makeYard}=root.namespace;
 const rows=[],counts={},stages={},panels={},nearKinds={};const put=(op,input,result)=>{rows.push(JSON.stringify({op,input,result}));counts[op]=(counts[op]||0)+1;};
 function make(i){return new YardVisit(makeYard(i.seed),i.crew||{},null,null,i.visited,i.levels||{});}
 function cap(y){const {inventory,...eva}=y.eva,n=y.near();stages[y.stage]=(stages[y.stage]||0)+1;if(n)nearKinds[n.to]=(nearKinds[n.to]||0)+1;return{snapshot:y.snapshot(),eva,doorFlash:y.doorFlash,saleTime:y.saleTime||0,millTime:y.millTime||0,roomCount:y.roomCount,near:n,actions:y.actions(),ship:{phase:y.ship.phase,aboard:y.ship.aboard,canNavigate:y.ship.canNavigate,free:y.ship.free,x:y.ship.x,doorFoot:y.ship.doorFoot,doorFootY:0,fuel:y.ship.fuel,pose:y.ship.pose()}};}
 for(let k=0;k<128;k++){const seed=k<4?[0,1,0x80000000,0xffffffff][k]:Math.imul(k,0x9e3779b1)>>>0;put('plan',{seed},makeYard(seed));}
 const raw=[null,false,true,0,-1,1,2,3,4,100,1000,'2',{},[],.5,-200];
 for(let k=0;k<512;k++){let crew={},levels={};for(const[j,key]of['fuel','health','shield','jetFuel','shieldRechargeDelay'].entries())crew[key]=raw[(k+j*3)%raw.length];for(const[j,key]of['health','shield','tank','walk','flight'].entries())levels[key]=raw[(k*3+j)%raw.length];const i={seed:Math.imul(k,0x9e3779b1)>>>0,crew,levels,visited:k%2?['D0','bad','M-01','D0',null,'A-03']:null};put('construct',i,cap(make(i)));}
 const stagesIn=['hold','capture','berth','exit','walk','board','release','bad',null,1];
 for(let k=0;k<4096;k++){
  let seed=(Math.imul(k%64,0x85ebca6b))>>>0,def=makeYard(seed),room=Object.keys(def.nodes)[k%Object.keys(def.nodes).length],rec={schema:1,seed:def.seed,stage:stagesIn[k%stagesIn.length],node:room,x:raw[(k*7)%raw.length],y:raw[(k*11+1)%raw.length],facing:raw[(k+4)%raw.length],timer:raw[(k+7)%raw.length],clock:raw[(k+2)%raw.length],saleTime:raw[(k+6)%raw.length],seen:['M-01','D0','bad',room,'M-01']};
  if(k%17===0)rec.seed=String(def.seed);if(k%19===0)rec.schema=2;if(k%23===0)rec.node='bad';
  let i={seed,visited:['H0','M-02'],crew:{fuel:k%101},levels:{walk:k%4},record:rec};let y=make(i);y.restore(rec);put('restore',i,cap(y));
 }
 // Every door/fixture/ramp boundary with both button choices, cooldown, and movement.
 const eps=[-30.000001,-30,-25.000001,-25,-.001,0,.001,25,25.000001,30,30.000001];
 for(let seed=0;seed<8;seed++){let def=makeYard(seed);for(const room of Object.values(def.nodes))for(const target of[...room.doors,...room.anchors.filter(a=>a.kind==='fixture-01'),...(room.id==='D0'?[{x:def.shipX-96*.7}]:[])])for(const off of eps)for(const mode of[0,1,2]){
  const record={schema:1,seed:def.seed,stage:'walk',node:room.id,x:target.x+off,y:0,timer:0,clock:0,seen:[]},i={seed,record,steps:[[mode===2?.001:.3,0,mode===0,mode!==0],[.26,0,false,true],[.016,mode===0?-1:1,false,false]]};let y=make(i);y.restore(record);const result=[];for(const args of i.steps){const event=y.step(...args)||null;if(event)panels[event]=(panels[event]||0)+1;result.push({event,state:cap(y)});}put('trace',i,result);
 }}
 // Original shop cooldown must suppress prompts and activation until it reaches zero.
 for(let seed=0;seed<64;seed++){
  const def=makeYard(seed),fixture=def.nodes['A-01'].anchors.find(a=>a.kind==='fixture-01');
  const i={seed,record:{schema:1,seed:def.seed,stage:'walk',node:'A-01',x:fixture.x,y:0,timer:0,clock:0,saleTime:2.1,seen:[]},steps:[[.001,0,false,true],[1,0,false,true],[1.098,0,false,true],[.001,0,false,true],[.016,0,false,true]]};
  const y=make(i);y.restore(i.record);const result=[];for(const args of i.steps){const event=y.step(...args)||null;if(event)panels[event]=(panels[event]||0)+1;result.push({event,state:cap(y)});}put('trace',i,result);
 }
 // Continuous original traversal with time boundaries, simultaneous A/B and overshoot.
 for(let k=0;k<256;k++){
  let seed=(k*9973)>>>0,def=makeYard(seed),i={seed,levels:{walk:k%4},steps:[]},y=make(i),result=[];
  const step=(dt,m=0,a=false,b=false)=>{const args=[dt,m,a,b];i.steps.push(args);const event=y.step(...args)||null;if(event)panels[event]=(panels[event]||0)+1;result.push({event,state:cap(y)});};
  step(.016,0,true,true);for(let n=0;n<17;n++)step(.2);step(.016,0,true,true);for(let n=0;n<31;n++)step(.05); // B precedence berth -> exit
  // Walk to lab via real movement, through door, wait cooldown, walk to actual fixture.
  const goX=x=>{for(let n=0;n<800&&Math.abs(y.eva.x-x)>.001;n++){let d=x-y.eva.x;step(Math.min(.05,Math.abs(d)/(100*y.eva.walkFactor)),Math.sign(d));}};
  if(!y.walk)throw Error('bad capture trace');let lab=def.nodes.D0.doors.find(d=>d.to==='M-01');goX(lab.x);step(.016,0,false,true);step(.3);goX(224);step(.016,0,false,true);goX(42);step(.016,0,false,true);step(.3);goX(y.ship.doorFoot);step(.016,0,false,true);for(let n=0;n<31;n++)step(.05);step(.016,0,true);step(2.8+1e-10);step(.016,0,false,true);put('trace',i,result);
 }
 const text=rows.join('\n')+'\n',gzip=zlib.gzipSync(text,{level:9});fs.writeFileSync(path.join(D,'vectors.jsonl.gz'),gzip);const sha=b=>crypto.createHash('sha256').update(b).digest('hex'),source={};for(const[p,m]of cache)if(m instanceof vm.SourceTextModule)source[path.basename(p)]=sha(fs.readFileSync(p));
 const manifest={authority:'Unmodified original1.6.11 YardVisit, makeYard, suitStats and original Alondra geometry. Ordinary stations only; fortNear ordinary early guard returns null; denied fortress and rendering paths. No App integration.',counts,rows:rows.length,uncompressedBytes:Buffer.byteLength(text),stages,panels,nearKinds,ordinaryFortGuardCalls:guardCalls,source,files:{'vectors.jsonl.gz':sha(gzip)}};fs.writeFileSync(path.join(D,'manifest.json'),JSON.stringify(manifest,null,2)+'\n');console.log(JSON.stringify(manifest));
})().catch(e=>{console.error(e);process.exit(1)});

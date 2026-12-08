// Build-only independent original1.6.11 economics oracle. No World/Canvas/UI evaluation.
const fs=require('fs'),path=require('path'),vm=require('vm'),crypto=require('crypto'),zlib=require('zlib');
const R=path.resolve(__dirname,'..'),B=path.join(R,'reference/original-1.6.11/src/game'),D=path.join(R,'reference/supply-1.6.11');fs.mkdirSync(D,{recursive:true});
const ctx=vm.createContext({console}),cache=new Map(),denied={'world.js':['TILE','IOLITE'],'surface_extent.js':['scaledQuota'],'environment.js':['ambientProfile','exposureAt']};
function load(p){p=path.resolve(p);if(cache.has(p))return cache.get(p);let m,n=path.basename(p);if(denied[n])m=new vm.SyntheticModule(denied[n],function(){for(const k of denied[n])this.setExport(k,()=>{throw Error('unused dependency '+n+'.'+k)})},{context:ctx,identifier:p});else m=new vm.SourceTextModule(fs.readFileSync(p,'utf8'),{context:ctx,identifier:p});cache.set(p,m);return m;}
(async()=>{const root=new vm.SourceTextModule("import * as s from './supply_logic.js';import * as w from './eva_upgrades.js';import * as e from './env_gear.js';import * as m from './mill.js';import * as r from './reactor_model.js';import {Inventory} from './inventory.js';export {s,w,e,m,r,Inventory};",{context:ctx,identifier:path.join(B,'oracle69.js')});await root.link((s,r)=>load(path.resolve(path.dirname(r.identifier),s)));await root.evaluate();const{s,w,e,m,r,Inventory}=root.namespace;
 const rows=[],counts={},reasons={},put=(op,input,result)=>{rows.push(JSON.stringify({op,input,result}));counts[op]=(counts[op]||0)+1;},clone=o=>JSON.parse(JSON.stringify(o));
 const raw=[null,false,true,0,-1,1,2,3,4,100,.5,'3',{},[],9007199254740991,9007199254740992];
 for(let k=0;k<4096;k++){const input={v:raw[k%raw.length],credits:raw[(k>>4)%raw.length],env:{cold:raw[(k>>2)%raw.length],heat:raw[(k>>3)%raw.length],rad:raw[(k>>5)%raw.length]},levels:{}};for(let j=0;j<6;j++)input.levels[w.BRANCHES[j]]=raw[(k+j*3)%raw.length];put('record',input,w.workshopRecord(input));}
 for(const profile of['envCold','envHot','envRad','envMild','bad'])for(const cover of['exposed','roof','sealed','bad'])for(const active of[true,false,'true',1])for(const tipo of['nieve','arena','ceniza','bad'])for(let bits=0;bits<8;bits++){let input={profile,cover,weather:{activo:active,tipo},env:{cold:!!(bits&1),heat:!!(bits&2),rad:!!(bits&4)}};put('exposure',input,e.exposureSample(profile,cover,input.weather,input.env));}
 const inv=(slots=[],favorites=[])=>({v:3,slots:[...slots,...Array(32).fill(null)].slice(0,16),favorites});
 function scene(i){let work=w.workshopRecord(i.work),c=i.ctx,fitRequests=[];return {inventario:new Inventory(i.inv),bodega:new Inventory(inv(),32),workshop:work,player:{...w.suitStats(work.levels),health:17,shield:23,jetFuel:31,shieldRechargeDelay:4},sia:i.tool?{fit:n=>fitRequests.push(n)}:null,fitRequests,millCount:i.serial,reactor:{v:2,installed:false,charge:0},progreso:{},distant:{},cuerpo:{id:'P0'},starId:'G00',paused:c.paused,invOpen:c.invOpen,inside:c.inside?{}:null,viaje:c.travel?{}:null,mapaAbierto:c.map,supplyModal:{kind:c.kind,page:c.page},yard:{walk:c.walk,node:c.node,near:()=>c.near?{to:c.near}:null,def:{seed:i.seed},saleTime:c.saleTime,millTime:c.millTime}};}
 function cap(a){return{inv:a.inventario.toJSON(),cargo:a.bodega.toJSON(),work:a.workshop,player:a.player,fitRequests:a.fitRequests,millCount:a.millCount,saleTime:a.yard.saleTime,millTime:a.yard.millTime,core:a.reactor};}
 function stock(mode){let a=Array(16).fill(null),f=[];if(mode>=4&&mode<=9)a.fill('wood:64');
  if(mode===1)a[0]='iolite:19';if(mode===2){a[0]='iolite:20';a[1]='iolite:64';f=[1];}
  if(mode===3)a=['iolite:30','dirt:40','stone:40','scrap:64','copper:17','iron:9','termoxita:13',...Array(9).fill(null)];
  if(mode===4)a[0]='iolite:20';if(mode===5)a[0]='iolite:40';if(mode===6)a[0]='dirt:8';if(mode===7){a[0]='dirt:4';a[1]='stone:4';}if(mode===8){a[0]='dirt:40';a[1]='stone:40';}if(mode===9){a[0]='dirt:3';a[1]='stone:4';}
  if(mode===10){a=['dirt:3','dirt:20','stone:3','stone:20','termoxita:64','iolite:64','scrap:20','scrap:1','copper:3','copper:1','iron:5',...Array(5).fill(null)];f=[0,2,4,5,6];}
  if(mode===11){a=['iolite:1','iolite:10','iolite:9','dirt:1','dirt:2','dirt:5','stone:3','scrap:1','scrap:3','scrap:2',...Array(6).fill(null)];}
  return inv(a,f);
 }
 const balance=[0,2,3,5,6,8,9,11,12,18,20,40,9007199254740891,9007199254740991],ids=['scrap','iron','copper','iolite','termoxita','dirt','__proto__','constructor'],branches=[...w.BRANCHES,'bad'],liners=['cold','heat','rad','bad'];
 for(let k=0;k<12288;k++){
  const mode=k%6,c={walk:true,node:mode<2?'A-01':mode<4?'B-01':mode===4?'A-02':'M-01',near:mode<2?'drum':mode<4?'bench':mode===4?'millHopper':'coreCradle',kind:['shop','recycle','workbench','workbench','mineralMill','shipyard'][mode],page:mode===3?'env':'reactor',saleTime:0,millTime:.4,paused:false,invOpen:false,inside:false,travel:false,map:false};
  if(k>=4096){let flags=(k>>4)%12;if(flags===0)c.walk=false;if(flags===1)c.near='wrong';if(flags===2)c.node='wrong';if(flags===3)c.kind='wrong';if(flags===4)c.saleTime=.001;if(flags===5)c.paused=true;if(flags===6)c.invOpen=true;if(flags===7)c.inside=true;if(flags===8)c.travel=true;if(flags===9)c.map=true;if(flags===10)c.page='env';}
  const work={v:3,credits:balance[(k>>3)%balance.length],env:{cold:!!(k&128),heat:!!(k&256),rad:!!(k&512)},levels:{}};for(let j=0;j<6;j++)work.levels[w.BRANCHES[j]]=(k>>[6,7,8,9,10,11][j])%4;
  const i={inv:stock((k>>2)%12),work,ctx:c,seed:Math.imul(k,0x9e3779b1)>>>0,serial:[0,1,2,0xfffffffd,0xfffffffe,0xffffffff,-1,.5][(k>>6)%8],tool:!!(k&1),id:ids[(k>>3)%ids.length],branch:branches[(k>>3)%branches.length],liner:liners[(k>>3)%liners.length],batch:['one','all','bad'][(k>>5)%3],want:raw[(k>>3)%raw.length]};
  run(i);
 }
 function run(i){
  let a=scene(i),quotes={kit:s.shopQuote(a.inventario),exchange:s.exchangeQuote(a.inventario,i.id),upgrade:w.upgradeQuote(a.workshop,i.branch),liner:e.linerQuote(a.workshop,i.liner),mix:m.millQuote(a.inventario,i.want),serial:m.millSerial(i.serial),roll:m.millRoll(i.seed,m.millSerial(i.serial)),stats:w.suitStats(a.workshop.levels),shot:w.shotLimit(a.workshop.levels)},result={quotes};
  for(const [key,fn]of Object.entries({kit:a=>s.vendKit(a),recycle:a=>s.recycle(a,i.id,i.batch),upgrade:a=>s.fitUpgrade(a,i.branch),liner:a=>s.fitLiner(a,i.liner),mill:a=>m.millTrade(a,i.want),core:a=>r.buyCore(a)})){a=scene(i);let out=fn(a);result[key]={out,state:cap(a)};let reason=typeof out==='string'?(out||'SUCCESS'):typeof out==='number'?(out?'SUCCESS':'DENIED'):(out.error||'SUCCESS');(reasons[key]??={})[reason]=((reasons[key]??={})[reason]||0)+1;}
  put('transaction',i,result);
 }
 // Explicit uncorrelated positive/full scenarios for every service and stock shape.
 for(let mode=0;mode<6;mode++)for(let stockMode=0;stockMode<12;stockMode++){
  const c={walk:true,node:mode<2?'A-01':mode<4?'B-01':mode===4?'A-02':'M-01',near:mode<2?'drum':mode<4?'bench':mode===4?'millHopper':'coreCradle',kind:['shop','recycle','workbench','workbench','mineralMill','shipyard'][mode],page:mode===3?'env':'reactor',saleTime:0,millTime:0,paused:false,invOpen:false,inside:false,travel:false,map:false};
  run({inv:stock(stockMode),work:{v:3,credits:40,levels:{}},ctx:c,seed:0x12345678,serial:0,tool:true,id:'scrap',branch:'charger',liner:'cold',batch:'all',want:4});
 }

 const text=rows.join('\n')+'\n',data=zlib.gzipSync(text,{level:9}),sha=b=>crypto.createHash('sha256').update(b).digest('hex'),source={};for(const[p,v]of cache)if(v instanceof vm.SourceTextModule)source[path.basename(p)]=sha(fs.readFileSync(p));fs.writeFileSync(path.join(D,'vectors.jsonl.gz'),data);let manifest={authority:'Unmodified original1.6.11 supply_logic transaction subset/eva_upgrades/env_gear.exposureSample/mill/reactor/Inventory/yard plan/util. World generation and live exposure dependencies denied; tool fit only recorded as boundary request.',counts,rows:rows.length,uncompressedBytes:Buffer.byteLength(text),reasons,source,files:{'vectors.jsonl.gz':sha(data)}};fs.writeFileSync(path.join(D,'manifest.json'),JSON.stringify(manifest,null,2)+'\n');console.log(JSON.stringify(manifest));
})().catch(e=>{console.error(e);process.exit(1)});

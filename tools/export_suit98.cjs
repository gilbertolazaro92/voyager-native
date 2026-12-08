// Build-time independent ORIGINAL1.6.11 execution, no canvas/node package needed.
// Refuses to overwrite a fixed corpus. Never imports native outputs.
const fs=require('fs'),path=require('path'),vm=require('vm'),crypto=require('crypto'),zlib=require('zlib');
const R=path.resolve(__dirname,'..'),B=path.join(R,'reference/original-1.6.11/src/game'),D=path.join(R,'reference/suit-098');
if(fs.existsSync(D))throw Error('Fixed suit098 corpus already exists; do not regenerate');
const context=vm.createContext({console}),cache=new Map(),sources={};
const hash=b=>crypto.createHash('sha256').update(b).digest('hex');
function stub(p,code){return new vm.SourceTextModule(code,{context,identifier:p});}
function load(p){p=path.resolve(p);if(cache.has(p))return cache.get(p);const name=path.basename(p);let m;
 if(name==='world.js')m=stub(p,'export const TILE=16;');
 else if(name==='inventory.js')m=stub(p,'export class Inventory {}');
 else if(name==='actor_fx.js')m=stub(p,'export class ActorFX {step(){} dust(){} jet(){}}');
 else if(name==='boot_trail.js')m=stub(p,'export class BootTrail {step(){} stamp(){}}');
 else if(name==='eva_model.js')m=stub(p,'export const SpriteEVA={};');
 else if(name==='liquid_suit_art.js')m=stub(p,'export function drawWetSuit(){}');
 else if(name==='scorch.js')m=stub(p,'export function stepScorch(){} export function readScorch(){}');
 else {let s=fs.readFileSync(p,'utf8');sources[name]=hash(s);m=new vm.SourceTextModule(s,{context,identifier:p});}
 cache.set(p,m);return m;
}
(async()=>{
 const m=load(path.join(B,'player.js'));await m.link((s,r)=>load(path.resolve(path.dirname(r.identifier),s)));await m.evaluate();
 const mod=n=>cache.get(path.join(B,n+'.js')).namespace,{Player}=mod('player'),up=mod('eva_upgrades');
 const flow=load(path.join(B,'water_flow.js'));await flow.link(()=>{throw Error('unexpected WaterFlow dependency')});await flow.evaluate();const{WaterFlow}=flow.namespace;
 // Literal ScrewUnit and recovery methods, with mechanics unchanged. Surrounding
 // scene/render/import side effects are excluded and enumerated in the manifest.
 const combat=fs.readFileSync(path.join(B,'field_combat.js'),'utf8');sources['field_combat.js']=hash(combat);
 const util=mod('util');Object.assign(context,{clamp:util.clamp,wrap:util.wrap,TILE:16,MAX_HEAT:8,LOCK_TIME:2,RATE:.18,COOL:3.2,EPS:1e-8});
 const unitCode=combat.slice(combat.indexOf('export function shotLimit'),combat.indexOf('// Una sola operación')).replace('export ','')+combat.slice(combat.indexOf('export class ScrewUnit'),combat.indexOf('/** Tiempo del primer contacto')).replace('export ','');
 const Screw=vm.runInContext('(()=>{'+unitCode+';return ScrewUnit})()',context);
 const ret=fs.readFileSync(path.join(B,'return_field.js'),'utf8');sources['return_field.js']=hash(ret);
 Object.assign(context,{LOST_TIME:1.3,SYNC_TIME:.8,rescueBoard:()=>true,resetInput:()=>{}});
 const disconnect=vm.runInContext('(()=>{'+ret.slice(ret.indexOf('function reconnect(s)'),ret.indexOf('export function maintainReturns')).replace('export function stepDisconnect','function stepDisconnect')+';return stepDisconnect})()',context);
 function world(cols,kind){const p={seed:12345,widthTiles:cols,heightTiles:64,width:cols*16,height:1024,spawnX:400,spawnY:704,tiles:new Uint8Array(cols*64)};
  for(let y=44;y<64;y++)for(let x=0;x<cols;x++)p.tiles[y*cols+x]=y===63?9:1;
  p.tileAt=(x,y)=>y<0?0:y>=64?9:p.tiles[y*cols+((x%cols)+cols)%cols];p.surfaceAt=()=>704;
  if(kind===2){p.water=new WaterFlow(p);for(let y=40;y<44;y++)for(let x=0;x<cols/2;x++)p.water.put(y*cols+x,16);}
  return p;
 }
 const lines=[],put=(...v)=>lines.push(v.flat(Infinity).map(x=>typeof x==='boolean'?+x:x).join(' '));
 for(let n=0;n<4096;n++){let k=n,levels={};for(const id of up.BRANCHES){levels[id]=k%4;k=Math.floor(k/4);}const s=up.suitStats(levels);put('S',n,s.maxHealth,s.maxShield,s.maxJet,s.walkFactor,s.flightFactor,up.shotLimit(levels));}
 const keys=['x','y','vx','vy','jetFuel','phase','t','prep','buffer','power','walk','air','fly','crouch','land','impact','facing','jetLatch','onGround','stroke','swimCarry','swimGuard'];let ticks=0,cases=0;
 for(let walk=0;walk<4;walk++)for(let flight=0;flight<4;flight++)for(let tank=0;tank<4;tank++)for(const width of[128,704])for(let scenario=0;scenario<4;scenario++){
  const p=world(width,scenario),a=new Player(p,scenario===2?width*8-15:width*16-8,704,{walk,flight,tank});a.onGround=true;a.fallStartY=a.y;
  if(scenario===1){a.y=640;a.onGround=false;}a.jetFuel=a.maxJet-(scenario===0?17:0);
  put('C',walk,flight,tank,width,scenario,100,...keys.map(k=>a[k]));cases++;
  for(let i=0;i<100;i++){const dt=[1/60,.125,1/30,.04][scenario],drive=i<70?1:-1,jump=scenario===0&&i%43===0,axis=scenario===2?(i<55?-1:i<75?1:0):0,thrust=scenario===1&&i<85?1:axis<0?-axis:0,speed=scenario===3?23:null;
   const medium=mod('liquid_suit').readMedium(a);a.service(dt);a.stride(dt,drive,jump,thrust,speed,scenario===2?axis:-thrust);
   put('M',dt,drive,jump,thrust,speed??-1,scenario===2?axis:-thrust,medium.fill,medium.depth,medium.water,medium.lava,medium.hot,medium.deep,...keys.map(k=>a[k]));ticks++;
  }
 }
 let weapons=0,services=0,rescues=0;
 for(let rank=0;rank<4;rank++){
  const cap=up.shotLimit({charger:rank}),u=new Screw({mode:'fuego'},cap);u.waitRelease=false;put('W',rank);
  for(let i=0;i<250;i++){let dt=[.01,.09,.18,.2][i%4],held=i%53<43;if(i===110){u.interrupt();}if(i===115)u.waitRelease=false;let fired=u.step(dt,held);put('U',dt,held,i===110?1:i===115?2:0,fired,u.heat,u.lock,u.delay,u.flash,u.appearance,u.bars);weapons++;}
  const p=world(128,0),a=new Player(p,400,704,{health:rank,shield:rank,tank:rank});a.health=a.maxHealth-7;a.shield=a.maxShield-20;a.jetFuel=2;
  for(let i=0;i<80;i++){const dt=.1,hit=i%11===0?37:0;a.service(dt);if(hit)a.takeHit(hit);put('V',rank,i,dt,hit,a.health,a.shield,a.shieldRechargeDelay);services++;}
  a.health=0;a.jetFuel=0;a.shield=0;a.vx=9;a.jetLatch=true;const scene={player:a,ship:{},game:{worldVisible:true,touch:{setActive(){}},audio:{play(){}},i18n:{t:()=>''}},hud:{toast(){}},returning:{t:0,phase:'lost',key:1}};
  for(let i=0;i<23;i++){disconnect(scene,.1);put('R',rank,i,scene.returning?.phase==='lost'?1:scene.returning?.phase==='sync'?2:0,scene.returning?.t||0,a.health,a.shield,a.jetFuel,a.returnGrace,a.vx,a.jetLatch);rescues++;}
 }
 fs.mkdirSync(D);fs.writeFileSync(path.join(D,'vectors.txt.gz'),zlib.gzipSync(lines.join('\n')+'\n',{level:9}));
 const manifest={authority:'Unmodified original1.6.11 Player/actor_terrain/liquid_suit/eva_upgrades modules, literal original ScrewUnit and reconnect/stepDisconnect. No native outputs.',scope:'4096 rank combinations; original stride512cases51200ticks including gravity widths/wrap/jet exhaustion/explicit assisted speed/water; current-shield service/hits; charger/tool; resource reset maxima and recovery timing. No render/particles/anchor relocation oracle.',stubs:'World exports TILE only; Inventory/FX/Trail/render/visual scorch side effects inert. Actor collision/motion/gravity/liquid sample/formulas and Player methods original. Recovery rescueBoard=true intentionally excludes shore/anchor geometry.',cases,ticks,weapons,services,rescues,keys,sources,files:{'vectors.txt.gz':hash(fs.readFileSync(path.join(D,'vectors.txt.gz')))}};
 fs.writeFileSync(path.join(D,'manifest.json'),JSON.stringify(manifest,null,2)+'\n');console.log('SUIT98_ORIGINAL_EXPORTED '+JSON.stringify({cases,ticks,weapons,services,rescues}));
})().catch(e=>{console.error(e);process.exit(1)});

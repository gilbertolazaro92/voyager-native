// Development-only ORIGINAL1.6.11 literal-method oracle. Never used by the game.
const fs=require('fs'),path=require('path'),vm=require('vm'),zlib=require('zlib'),crypto=require('crypto');
const R=path.resolve(__dirname,'..'),B=path.join(R,'reference/original-1.6.11/src/game'),D=path.join(R,'reference/return-service-106');
if(fs.existsSync(D))throw Error('Fixed106corpus exists; NEVER regenerate');
const combat=fs.readFileSync(path.join(B,'field_combat.js'),'utf8'),player=fs.readFileSync(path.join(B,'player.js'),'utf8');
const context=vm.createContext({TILE:16,clamp:(x,a,b)=>Math.max(a,Math.min(b,x)),MAX_HEAT:8,LOCK_TIME:2,RATE:.18,COOL:3.2,EPS:1e-8});
const literal=combat.slice(combat.indexOf('export function shotLimit'),combat.indexOf('// Una sola operación')).replace('export ','')+combat.slice(combat.indexOf('export class ScrewUnit'),combat.indexOf('/** Tiempo del primer contacto')).replace('export ','');
const Screw=vm.runInContext('(()=>{'+literal+';return ScrewUnit})()',context);
const start=player.indexOf('  service(dt) {'),end=player.indexOf('\n  /**',start),method=player.slice(start,end);
const service=vm.runInContext('(function '+method.trim()+')',context);
let lines=[],cases=0,ticks=0;
for(let level=0;level<2;level++)for(const delay of[0,.05,4.25,99])for(let variant=0;variant<3;variant++){
 const cap=8+2*level,max=100+20*level,heat=variant===0?0:variant===1?7.5:cap,lock=variant===0?0:1.25;
 lines.push(['CASE',level,delay,heat,lock,300,.025].join(' '));cases++;
 const p={t:0,fx:{step(){}},trail:{step(){}},shield:max-37,maxShield:max,shieldRechargeDelay:delay};const u=new Screw(null,cap);
 // Accepted Session1 compatibility states may contain locked heat below cap.
 // Direct test assignment preserves those exact input values, no constructor normalization.
 u.heat=heat;u.lock=lock;u.delay=.18;u.mode='fuego';u.waitRelease=false;u.flash=.06;
 for(let n=0;n<300;n++){service.call(p,.025);u.interrupt();u.step(.025,false);lines.push(['T',p.shield,p.shieldRechargeDelay,u.heat,u.lock,u.delay,+u.waitRelease,u.flash].join(' '));ticks++;}
}
const bytes=zlib.gzipSync(lines.join('\n')+'\n'),sha=b=>crypto.createHash('sha256').update(b).digest('hex');fs.mkdirSync(D);fs.writeFileSync(path.join(D,'vectors.txt.gz'),bytes);
fs.writeFileSync(path.join(D,'manifest.json'),JSON.stringify({reference:'original1.6.11',cases,ticks,sha256:sha(bytes),sources:{'player.js':sha(player),'field_combat.js':sha(combat)},scope:'Unmodified Player.service and ScrewUnit literal; fx/trail are no-op stubs. Captive idle only; not damage, movement, ecology or complete original expedition. Accepted Session1 locked-heat values assigned directly.',regeneration:'NEVER overwrite existing corpus'},null,2)+'\n');console.log('RETURN_SERVICE106_ORIGINAL_ORACLE',cases,ticks,sha(bytes));

//140 QA only. Execute verbatim original137 service functions, no native-derived expected values.
const fs=require('fs'),path=require('path'),vm=require('vm'),crypto=require('crypto'),zlib=require('zlib');
const B=path.resolve(process.argv[2]),D=path.resolve(process.argv[3]);if(fs.existsSync(D))throw Error('Never overwrite corpus');
const hashes={};function read(n){const b=fs.readFileSync(path.join(B,n));hashes[n]=crypto.createHash('sha256').update(b).digest('hex');return b.toString();}
function cut(s,a,b){const i=s.indexOf(a),j=s.indexOf(b,i);if(i<0||j<0)throw Error('Missing verbatim boundaries '+a);return s.slice(i,j);}
const land=read('src/game/land_ink.js');if(!land.includes('P = SpriteEVA.poly')||!land.includes('L = SpriteEVA.line'))throw Error('land_ink aliases changed');
const panel=read('src/game/panel_ink.js'),hull=read('src/game/yard_hull.js'),eva=read('src/game/eva_model.js'),supply=read('src/game/supply_art.js'),upgrade=read('src/game/upgrade_art.js'),reactor=read('src/game/reactor_art.js'),flight=read('src/game/flight_supply.js'),mill=read('src/game/mill_art.js');
let commands=[];function canvas(){let s={dx:0,dy:0,sx:1,sy:1,clip:[-1e12,-1e12,1e12,1e12],color:'#000000'},stack=[],pending;return {
 get fillStyle(){return s.color},set fillStyle(v){s.color=v},save(){stack.push({...s,clip:[...s.clip]})},restore(){if(!stack.length)throw Error('restore');s=stack.pop()},translate(x,y){s.dx+=x*s.sx;s.dy+=y*s.sy},scale(x,y){s.sx*=x;s.sy*=y},beginPath(){pending=null},rect(x,y,w,h){pending=[s.dx+x*s.sx,s.dy+y*s.sy,s.dx+(x+w)*s.sx,s.dy+(y+h)*s.sy]},clip(){if(!pending)throw Error('Missing rect');s.clip=[Math.max(s.clip[0],pending[0]),Math.max(s.clip[1],pending[1]),Math.min(s.clip[2],pending[2]),Math.min(s.clip[3],pending[3])]},fillRect(x,y,w,h){const l=Math.max(s.clip[0],s.dx+x*s.sx),t=Math.max(s.clip[1],s.dy+y*s.sy),r=Math.min(s.clip[2],s.dx+(x+w)*s.sx),b=Math.min(s.clip[3],s.dy+(y+h)*s.sy);if(r<=l||b<=t)return;const c=parseInt(s.color.slice(1),16);commands.push([l,t,r-l,b-t,c>>>16,(c>>>8)&255,c&255,1]);},balanced(){return stack.length===0&&s.dx===0&&s.dy===0&&s.sx===1&&s.sy===1;}};}
const strip=s=>s.replaceAll('export ','');
const common='const clamp=(x,a,b)=>Math.max(a,Math.min(b,x));\n'+strip(cut(panel,'export function block(','export function screw('));
const U={night:'#122128',well:'#15272e',case:'#293c43',seam:'#5c706e'};
const metal=cut(hull,'export const METAL','function moduleBox');
const helpers=strip(metal).replace('const K = METAL,','const KH = METAL,').replaceAll('K.','KH.').replace('R = block','RH = block').replaceAll('R(', 'RH(');
const supplyCode=cut(supply,'const R = block,','export function oreArt(');
const coilCode=cut(upgrade,'export function reactorCoil(','// Módulo de acople');
const evaCode=cut(eva,'function poly(','function oval(');
const reactorCode=cut(reactor,'const ink =','export function reactorPanel(');
const flightCode=cut(flight,'const ink =','const fmt =');
const millCode=cut(mill,'export function millInk(','export function millPanel(');
let extracted=common+helpers+supplyCode+coilCode+evaCode+reactorCode+flightCode+millCode;
function context(code,extra={}){const ctx=vm.createContext({U,drawText(){},...extra});vm.runInContext(common+code,ctx);return ctx.api;}
const sh=context(helpers+strip(supplyCode)+'\nthis.api={benchArt,drumArt};');
const fl=context(strip(flightCode)+'\nthis.api=magazineArt;');
const mi=context('const R=block;\n'+strip(millCode)+'\nthis.api=millInk;');
// Original land_ink aliases are bound to original EVA scan conversion and Bresenham.
const coilCtx=vm.createContext({U,drawText(){}});vm.runInContext(common+evaCode+'\nconst P=poly,L=line;\n'+strip(coilCode)+'\nthis.api=reactorCoil;',coilCtx);
const actualRe=context(strip(reactorCode)+'\nthis.api=engineeringBench;',{core:coilCtx.api});
const funcs=[(c,x,y,t,s)=>sh.drumArt(c,x,y,t,s,'es'),(c,x,y,t)=>sh.benchArt(c,x,y,t),actualRe,fl,(c,x,y,t,s,m)=>mi(c,x,y,m)];
function u(n){const b=Buffer.alloc(4);b.writeUInt32LE(n>>>0);return b}function f(n){const b=Buffer.alloc(8);b.writeDoubleLE(n);return b}
const rows=[],times=[0,.016,.25,.7,1.05,2.1,7.25,10000000000],sales=[0,.001,.2,.75,1.4,2.1],mills=[0,.01,.3,1.2];let count=0,total=0;
for(let kind=0;kind<5;kind++)for(const t of times)for(const sale of(kind===0?sales:[0]))for(const m of(kind===4?mills:[0]))for(const [x,y]of[[0,0],[37.49,-4.5],[-2.5,11.51],[173,0]]){
 commands=[];const c=canvas();funcs[kind](c,x,y,t,sale,m);if(!c.balanced())throw Error('Unbalanced original transform');rows.push(u(kind),f(x),f(y),f(t),f(sale),f(m),u(commands.length),...commands.flatMap(q=>q.map(f)));count++;total+=commands.length;
}
const raw=Buffer.concat([u(count),...rows]);fs.mkdirSync(D,{recursive:true});fs.writeFileSync(path.join(D,'commands.bin'),Buffer.concat([u(raw.length),zlib.deflateSync(raw,{level:9})]));fs.writeFileSync(path.join(D,'provenance.json'),JSON.stringify({guide:'1.7.37',scope:'Verbatim drumArt/caseArt/benchArt, engineeringBench/reactorCoil+original EVA poly/line, magazineArt, millInk and original block/cut/plate/METAL/beam/metalPoly/hazard. Canvas orthogonal transforms and local clip recorded after clipping; drawText stub: no original font or global Canvas raster parity. No economic changes, fortress, NPC or multiplayer.',source_sha256:hashes,extracted_sha256:crypto.createHash('sha256').update(extracted).digest('hex'),rows:{cases:count,commands:total,fields:total*8}},null,2)+'\n');console.log('SERVICES140_ORIGINAL137_ORACLE_PASS',count,total);

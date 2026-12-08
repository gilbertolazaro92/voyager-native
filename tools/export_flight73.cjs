// Development-only Ship1.6.11 physics oracle; no DOM/canvas dependencies or native output.
const fs=require('fs'),path=require('path'),vm=require('vm'),zlib=require('zlib'),crypto=require('crypto');
const R=path.resolve(__dirname,'..'),B=path.join(R,'reference/original-1.6.11/src/game'),D=path.join(R,'reference/ship-flight-1.6.11');fs.mkdirSync(D,{recursive:true});
const ctx=vm.createContext({console}),cache=new Map();
function load(file){if(cache.has(file))return cache.get(file);let n=path.basename(file),src;
 if(['ship.js','actor_terrain.js','util.js'].includes(n))src=fs.readFileSync(file,'utf8');
 else if(n==='alondra_model.js')src='export const NaveAlondra={geom:{hatchX:-38,sill:24,footX:-96,tail:-111,nose:110,roof:108}};';
 else if(n==='actor_fx.js')src='export class ActorFX{step(){}dust(){}jet(){}}';
 else if(n==='night_watch.js')src='export const FLOOD_RANGE=80;';
 else if(n==='world.js')src='export const TILE=16;';
 else if(n==='ice_beacon.js'){let s=fs.readFileSync(file,'utf8'),a=s.indexOf('export function beaconReserve('),b=s.indexOf('export function beaconFoot(',a);if(a<0||b<a)throw Error('No beaconReserve source');src='import {wrapDelta} from "./util.js";const T=16,gap=(p,a,b)=>Math.abs(wrapDelta(a,b,p.width));\n'+s.slice(a,b);}
 else throw Error('Unapproved oracle dependency '+n);
 let m=new vm.SourceTextModule(src,{context:ctx,identifier:file});cache.set(file,m);return m;
}
(async()=>{let mod=load(path.join(B,'ship.js'));await mod.link((s,r)=>load(path.resolve(path.dirname(r.identifier),s)));await mod.evaluate();let {Ship}=mod.namespace;const {surfaceSpan}=cache.get(path.join(B,"actor_terrain.js")).namespace;
 const fields=['x','y','vx','vy','elapsed','clock','fuel','gear','ramp','hatch','pilot','leftPower','rightPower','compression','rcs','tilt','targetY','fromH','descT','flareH','brakeGear','lastDelta','stuck','trips','altitude','spaceBlend','inOrbit','emergency','padDeparture','canNavigate'],pf=['x','y','vx','vy','power','onGround','evaScale','fallStartY'];let rows=[],ticks=0,phases=new Set(),orbits=0,emergencies=0;
 const num=x=>typeof x==='boolean'?+x:x;
 for(let c=0;c<36;c++){
  let kind=c%5,cols=[64,128,256][c%3],dt=[.025,.05,.1][Math.floor(c/3)%3],heights=Array.from({length:cols},(_,x)=>45+(kind===1?(x%32>=16?-1:0):kind===2?(x%32>=16?-8:0):kind===3?(x%32>=16?8:0):kind===4?Math.floor(x/4)%6:0));
  let p={width:cols*16,widthTiles:cols,heightTiles:80,trees:[],ruins:[],surfaceAt:x=>heights[((Math.floor(x/16)%cols)+cols)%cols]*16};let x=[8,p.width-9,p.width/2+3.25][Math.floor(c/4)%3],reserve=c%4;
  if(reserve===1)p.habitation={x};if(reserve===2)p.beacon={x:x+300,lead:-20};if(reserve===3)p.ruins=[{x:x+100,kind:'dome'},{x:x+250,kind:'lab'}];
  let s=new Ship(p,x),a={x:s.doorFoot,y:s.doorFootY,vx:0,vy:0,power:0,onGround:true,evaScale:1,fallStartY:s.doorFootY,buffer:0,prep:0,phase:0,walk:0,air:0,fly:0,crouch:0,putOnSurface(at){this.x=((at%p.width)+p.width)%p.width;this.y=surfaceSpan(p,this.x-8,this.x+8);this.vx=this.vy=0;this.onGround=true;this.fallStartY=this.y;this.evaScale=1;},groundAt(at){return surfaceSpan(p,at-8,at+8);},stride(){throw Error('Oracle excludes outside stride; board begins at door foot');}};
  s.fuel=[8,15,35,100][Math.floor(c/3)%4];let fuel=s.fuel;
  rows.push(['CASE',kind,cols,x,dt,fuel,reserve].join(' '));
  for(let i=0;i<2200;i++){
   let command=i===0?1:s.phase==='ready'&&s.elapsed>.2?2:s.phase==='flight'&&s.elapsed>23?2:s.phase==='landed'&&s.elapsed>.15?1:0;
   let ret=command===1?s.context(a):command===2?s.primary():false;
   let ax=s.phase==='flight'&&s.elapsed>12?(Math.floor(s.elapsed/3)%2?.7:-.7):0,ay=s.phase==='flight'&&(!s.inOrbit||s.elapsed<15)?-1:0;
   s.update(dt,a,{x:ax,y:ay});phases.add(s.phase);orbits+=+s.canNavigate;emergencies+=+s.emergency;
   rows.push([command,ax,ay,+!!ret,...fields.map(k=>num(s[k])),...pf.map(k=>num(a[k])),s.phase].join(' '));++ticks;
  }
 }
 let bytes=zlib.gzipSync(rows.join('\n')+'\n',{level:9}),sha=x=>crypto.createHash('sha256').update(x).digest('hex');fs.writeFileSync(path.join(D,'motion.txt.gz'),bytes);
 let manifest={authority:'Whole unmodified original1.6.11 ship.js + actor_terrain/util; beaconReserve source extraction. Synthetic dry terrain; passenger begins at real doorFoot so no stride; visual ActorFX noops and original geometry/TILE/FLOOD_RANGE numeric adapters. No rendering, FX randomness, environment/EVA stride, arrive or tolerant restore claims.',cases:36,ticks,phases:[...phases],orbitTicks:orbits,emergencyTicks:emergencies,fields,passenger_fields:pf,source:{},files:{'motion.txt.gz':sha(bytes)}};
 for(let n of ['ship.js','actor_terrain.js','util.js','alondra_model.js','actor_fx.js','night_watch.js','ice_beacon.js','world.js'])manifest.source[n]=sha(fs.readFileSync(path.join(B,n)));
 fs.writeFileSync(path.join(D,'manifest.json'),JSON.stringify(manifest,null,2)+'\n');console.log(JSON.stringify(manifest));
})().catch(e=>{console.error(e);process.exit(1)});

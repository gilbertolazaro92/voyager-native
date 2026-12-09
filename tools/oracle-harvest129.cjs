//129 Execute unmodified1.7.37 harvest_fx/land_strata/vegetation build-time only.
const fs=require('fs'),path=require('path'),vm=require('vm'),crypto=require('crypto');
const B=path.resolve(process.argv[2]),D=path.resolve(process.argv[3]);if(fs.existsSync(D))throw Error('Never overwrite corpus');
const cache=new Map(),ctx=vm.createContext({console,Uint8Array,Uint16Array,Uint32Array,Int16Array,Float32Array,Float64Array,TextEncoder,TextDecoder});
function load(p){p=path.resolve(p);if(!p.startsWith(B+path.sep))throw Error('External import');if(cache.has(p))return cache.get(p);let m=new vm.SourceTextModule(fs.readFileSync(p,'utf8'),{identifier:p,context:ctx});cache.set(p,m);return m;}
(async()=>{
 const root=new vm.SourceTextModule('import * as fx from "./harvest_fx.js";import {tileBreakColors} from "./land_strata.js";import * as flora from "./vegetation.js";export {fx,tileBreakColors,flora};',{identifier:path.join(B,'src/game/__oracle129__.js'),context:ctx});await root.link((s,r)=>load(path.resolve(path.dirname(r.identifier),s)));await root.evaluate();let {fx,tileBreakColors,flora}=root.namespace;
 let palettes=[],parts=[],draws=[],life=[],trees=[];
 for(let tile=-1;tile<=18;tile++)for(let accent of [null,'#abcdef','#44505a'])palettes.push([tile,accent||'-',...tileBreakColors(tile,accent)].join('\t'));
 let coords=[[0,0],[1,4],[-17,-31],[-1,65],[2147483647,-2147483648],[2047,4095]],colors=[[],['#a9a090'],['#55483d','#795d45','#977b59'],['#44505a','#606b6e','#7c8582','#abcdef']];
 for(let ci=0;ci<coords.length;ci++)for(let pi=0;pi<colors.length;pi++){
  let [tx,ty]=coords[ci],b=fx.makeBlockBurst(8,24,colors[pi],tx,ty);b.parts.forEach((p,i)=>parts.push([ci,pi,i,p.vx,p.vy,p.size,p.color].join('\t')));
  for(let age of [0,.05,.18,.359999])for(let cx of [-64,0,31,512]){
   b.age=age;let c={globalAlpha:1,fillStyle:'',fillRect(x,y,w,h){draws.push([ci,pi,age,cx,x,y,w,h,this.globalAlpha,this.fillStyle].join('\t'));}};fx.drawBlockBursts(c,[b],cx,7,256);if(c.globalAlpha!==1)throw Error('Original alpha not restored');
  }
 }
 for(let age of [0,.1,.359,.36])for(let dt of [0,.001,.05,.36,1]){let a=[{age},{age:.1}];fx.stepBlockBursts(a,dt);life.push([age,dt,a.length,...a.map(q=>q.age)].join('\t'));}
 for(let height of [4,33,96])for(let width of [3,19,60])for(let phase of [0,1,2])for(let dir of [-1,1])for(let age of [0,.12,.24,.479999,.48]){
  let t={x:0,y:0,alto:height,ancho:width,fase:phase,variante:.5,kind:'seco'},sections=[],current;
  if(!flora.beginTreeBreak(t,100,dir)||flora.beginTreeBreak(t,100,dir))throw Error('Original cut latch');
  let c={save(){current={translations:[]};},restore(){sections.push(current);},beginPath(){},rect(...a){current.rect=a;},clip(){},translate(...a){current.translations.push(a);},rotate(a){current.angle=a;},fillRect(){},set globalAlpha(a){current.alpha=a;},set fillStyle(v){}};
  flora.drawVegetation(c,{trees:[t],width:1024},0,0,674,100+age,0,false);
  if(age<.48){if(sections.length!==2)throw Error('Original sections');for(let i=0;i<2;i++){let s=sections[i],tr=s.translations[1];trees.push([height,width,phase,dir,age,i,...s.rect,s.alpha,...tr,s.angle].join('\t'));}}
  else if(sections.length)throw Error('Expired original tree still draws');
 }
 fs.mkdirSync(D,{recursive:true});for(let [n,rows] of Object.entries({palettes,parts,draws,life,trees}))fs.writeFileSync(path.join(D,n+'.tsv'),rows.join('\n')+'\n');
 let sha=b=>crypto.createHash('sha256').update(b).digest('hex');fs.writeFileSync(path.join(D,'provenance.json'),JSON.stringify({guide:'1.7.37',scope:'block palettes/PRNG/particles/draw/lifetime and original two-section tree clips/alpha/transforms; NOT complete canopy pixel parity, loot mechanics or fortress gameplay',rows:Object.fromEntries(Object.entries({palettes,parts,draws,life,trees}).map(([n,r])=>[n,r.length])),source_sha256:Object.fromEntries([...cache.keys()].sort().map(p=>[path.relative(B,p),sha(fs.readFileSync(p))]))},null,2)+'\n');console.log('HARVEST129_ORIGINAL137_ORACLE_PASS',JSON.stringify({palettes:palettes.length,parts:parts.length,draws:draws.length,life:life.length,trees:trees.length,sources:cache.size}));
})().catch(e=>{console.error(e);process.exitCode=1});

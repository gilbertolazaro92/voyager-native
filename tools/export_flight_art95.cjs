// Development-only original1.6.11 art oracle. Never reads native outputs; no runtimeJS.
const fs=require('fs'),path=require('path'),vm=require('vm'),zlib=require('zlib'),crypto=require('crypto');
const {createCanvas}=require('@napi-rs/canvas');
const R=path.resolve(__dirname,'..'),B=path.join(R,'reference/original-1.6.11/src/game'),D=path.join(R,'reference/flight-art-095');
const sha=x=>crypto.createHash('sha256').update(x).digest('hex');
(async()=>{
 fs.mkdirSync(D,{recursive:true});
 for(const n of ['cases.jsonl','rgba.gz','manifest.json'])if(fs.existsSync(path.join(D,n)))throw Error('Refuse replacing fixed oracle '+n);
 const original=fs.readFileSync(path.join(B,'alondra_model.js'),'utf8');
 const a=original.indexOf('  const lateral = o.rcs || 0;'),b=original.indexOf('  k.drawImage(plate',a);if(a<0||b<a)throw Error('RCS literal not found');
 const extra='\nexport function probe(c,kind,args){if(kind===\"bay\")bay(c,...args);else if(kind===\"leg\")leg(c,...args);else if(kind===\"nozzle\")nozzle(c,...args);else if(kind===\"exhaust\")exhaust(c,...args);else if(kind===\"lateral\"){const k=c,o={rcs:args[0],time:args[1]};'+original.slice(a,b)+'}else throw Error(kind);}\n';
 const context=vm.createContext({console,document:{createElement:()=>createCanvas(1,1)}}),cache=new Map();
 function load(file){file=path.resolve(file);if(cache.has(file))return cache.get(file);const n=path.basename(file);
  let src;if(n==='pilot_livery.js')src='export function paintBand(){throw Error("Oracle never permits livery");}';
  else if(['alondra_model.js','eva_model.js'].includes(n))src=fs.readFileSync(file,'utf8')+(n==='alondra_model.js'?extra:'');
  else throw Error('Unapproved dependency '+n);
  const m=new vm.SourceTextModule(src,{context,identifier:file});cache.set(file,m);return m;
 }
 const m=load(path.join(B,'alondra_model.js'));await m.link((s,r)=>load(path.resolve(path.dirname(r.identifier),s)));await m.evaluate();
 const rows=[],pixels=[];
 function record(kind,args,pose){const cv=createCanvas(320,320),c=cv.getContext('2d');if(kind==='full')m.namespace.NaveAlondra.draw(c,140,128,{...pose,scale:1});else{c.translate(140,128);m.namespace.probe(c,kind,args);}rows.push(JSON.stringify({kind,args:args||[],pose:pose||null}));pixels.push(Buffer.from(c.getImageData(0,0,320,320).data));}
 for(const gear of [0,.084999,.085,.085001,.25,.5,.95,.950001,1])for(const side of [-1,1]){record('bay',[side,gear,2]);for(const far of [false,true])record('leg',[side,gear,2,far,false,7.5]);}
 for(const p of [0,.02,.020001,.035,.15,.150001,.22,.220001,.31,.310001,.35,.350001,.72,.720001,1])for(const near of [false,true])record('nozzle',[near?35:-76,near?-20:-22,p,.117,near]);
 for(const p of [.034999,.035,.035001,.22,.220001,.31,.310001,.74,1])for(const limit of [0,8,200])for(const vx of [-172,0,172])record('exhaust',[-76,-17,p,.117,limit,vx,2.4]);
 for(const rcs of [-1,-.060001,-.06,0,.06,.060001,1])for(const t of [0,.117,.95])record('lateral',[rcs,t]);
 const deck=Array.from({length:13},(_,i)=>[-38-58*i/12,-24+24*i/12]);
 for(let i=0;i<84;++i){const gear=[0,.084999,.085,.35,.75,.95,1][i%7],engine=[0,.02,.31,.740001,.94,1][Math.floor(i/7)%6],time=[0,.117,.4,1.319][Math.floor(i/21)],tilt=i<42?0:[-.109,.109,-.04,.04][i%4];
 const pose={time,gear,engine,leftPower:engine,rightPower:engine*.977,compression:i%4*.24,altitude:[0,8,80,1500][i%4],vx:[-172,0,172][i%3],rcs:[-1,0,1][i%3],tilt,hatch:i%3===0?.5:0,ramp:i%3===0?.72:0,pilot:i%3===0?.43:1,lights:gear>.05,inDoor:i%3===0,leaving:i%2===0,legL:i%5,legR:i%7,anchorL:i%11===0?18:0,anchorR:0,deck};record('full',[],pose);}
 // Fixed-ground continuity and fully retracted symmetric reference, including exact zero power.
 for(const hatch of [0,.04,.5,.93,1])record('full',[],{time:.4,gear:1,engine:0,leftPower:0,rightPower:0,compression:0,altitude:0,vx:0,rcs:0,tilt:0,hatch,ramp:hatch,pilot:1-hatch,lights:true,inDoor:hatch>.04&&hatch<.93,leaving:false,legL:0,legR:0,anchorL:0,anchorR:0,deck});
 fs.writeFileSync(path.join(D,'cases.jsonl'),rows.join('\n')+'\n');fs.writeFileSync(path.join(D,'rgba.gz'),zlib.gzipSync(Buffer.concat(pixels),{level:9}));
 const files={};for(const n of ['cases.jsonl','rgba.gz'])files[n]=sha(fs.readFileSync(path.join(D,n)));
 const source={};for(const n of ['alondra_model.js','eva_model.js','ship.js','pilot_livery.js'])source[n]=sha(fs.readFileSync(path.join(B,n)));
 // Existing default-livery cabin stages can be reused only while their generating functions match.
 const old=fs.readFileSync(path.join(R,'reference/original-1.6.7/src/game/alondra_model.js'),'utf8');
 const cut=(s,a,b)=>s.slice(s.indexOf(a),s.indexOf(b,s.indexOf(a)));
 const cabinEquivalence={};for(const [a,b] of [['function hull(c) {','function patina('],['function patina(','function ensure('],['function canopy(c, o) {','const opening'],['function hatch(c, o) {','function ramp(']]){
  const normalize=s=>s.replace(/,?\s*livery:o\.livery\s*,?/g,',').replace(/\s+/g,'');
  const x=normalize(cut(old,a,b)),y=normalize(cut(original,a,b));cabinEquivalence[a]=x===y;if(x!==y)throw Error('Existing cabin dependency differs: '+a);
 }
 const manifest={authority:'Unmodified active1.6.11 NaveAlondra.draw for full frames; original bay/leg/nozzle/exhaust and literal draw RCS block exported only in-memory for isolated stages. Native files never read.',cases:rows.length,stageCases:rows.length-89,fullCases:89,canvas:[320,320],origin:[140,128],source,files,cabinEquivalence,adapters:['pilot_livery.paintBand throws: default/no livery only, multiplayer out of scope','DOM canvas supplied by build-time @napi-rs/canvas','append probe exports in memory; disk originals untouched'],limits:'No stochastic ActorFX dust/particles, livery, shadows, audiovisual/hardware parity claim. Rotated native uses nearest inverse raster sampling; differences assessed separately, not called exact.'};
 fs.writeFileSync(path.join(D,'manifest.json'),JSON.stringify(manifest,null,2)+'\n');console.log(JSON.stringify(manifest,null,2));
})().catch(e=>{console.error(e);process.exit(1)});

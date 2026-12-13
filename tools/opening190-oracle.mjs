// Fresh original1.7.50 only; no old exporter and no writes into repo/assets/reference.
import fs from 'node:fs';import path from 'node:path';import vm from 'node:vm';import {createCanvas,loadImage} from '@napi-rs/canvas';
const [root,out,font]=process.argv.slice(2);fs.mkdirSync(out,{recursive:true});
const context=vm.createContext({console,document:{createElement(n){if(n!=='canvas')throw Error(n);return createCanvas(1,1);}}}),cache=new Map();
function mod(p){if(cache.has(p))return cache.get(p);let m=new vm.SourceTextModule(fs.readFileSync(p,'utf8'),{context,identifier:p});cache.set(p,m);return m;}
const cabin=mod(root+'/src/game/intro_cabin.js');await cabin.link((s,r)=>mod(path.resolve(path.dirname(r.identifier),s)));await cabin.evaluate();
const assets=cache.get(root+'/src/game/assets.js').namespace;assets.installAssets({font:JSON.parse(fs.readFileSync(font))});
const api=cabin.namespace,lines=[];let cabins=0,keys=0;
const logo=await loadImage(root+'/assets/logo.png'),lc=createCanvas(272,67);lc.getContext('2d').drawImage(logo,0,0);fs.writeFileSync(out+'/logo.rgba',lc.getContext('2d').getImageData(0,0,272,67).data); 
const box=b=>[b.x,b.y,b.w,b.h].join(' ');
for(const [w,h] of [[480,270],[640,480],[960,540],[320,180]])for(const ready of [false,true]){const f=api.cabinLayout(w,h,ready);lines.push(['cabin',w,h,+ready,box(f.panel),...f.keys.map(box),box(f.sound)].join(' '));}
for(const es of [false,true])for(const pad of [false,true])for(const index of [0,1])for(const muted of [false,true])for(const hold of [0,.17,.5,.99,1]){
 const scene={es,index,hold,game:{controls:{usingPad:pad},touchDetected:false,audio:{muted}},soundWaiting:false},f=api.filmKeys(480,270,scene);
 lines.push(['keys',+es,+pad,index,+muted,hold,box(f.sound),box(f.skip),f.label].join(' '));
 // An opaque patterned background exercises alpha per primitive.
 const c=createCanvas(480,270),dc=c.getContext('2d');for(let y=0;y<270;y++){dc.fillStyle=y%2?'#354a63':'#8c6659';dc.fillRect(0,y,480,1);}api.drawFilmKeys(dc,f,scene);
 fs.writeFileSync(out+`/keys-${keys++}.rgba`,dc.getImageData(0,0,480,270).data);
}
for(const es of [false,true])for(const ready of [false,true])for(let index=0;index<(ready?2:3);index++)for(const muted of [false,true]){
 const c=createCanvas(480,270),scene={es,index,game:{audio:{muted}}};api.showCabin(c.getContext('2d'),480,270,scene,ready);
 fs.writeFileSync(out+`/cabin-${es?'es':'en'}-${ready?'ready':'choose'}-${index}-${+muted}.rgba`,c.getContext('2d').getImageData(0,0,480,270).data);cabins++;
}
const raw=n=>fs.readFileSync(root+'/src/game/'+n+'.js','utf8').replace(/^import[\s\S]*?;/gm,'').replace(/export /g,'');
const gates=vm.createContext({});vm.runInContext(raw('intro_state')+';globalThis.Opening=FirstOpening',gates);
for(const mark of ['', 'done','pending:es','pending:en','bad'])for(const lang of ['', 'es','en','bad'])for(const save of [false,true])for(const cross of [false,true]){
 const o=new gates.Opening({getItem(k){return k==='voyager.presentation.v1'?mark:lang;}});lines.push(['gate',mark||'_',lang||'_',+save,+cross,o.gate({hasAny(){return save},cross})].join(' '));
}
fs.writeFileSync(out+'/opening190.txt',lines.join('\n')+'\n');
console.log(`OPENING190_ORIGINAL_ORACLE_PASS cabins=${cabins} keys=${keys} rows=${lines.length}`);

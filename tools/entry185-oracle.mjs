// Executes unmodified original1750 consoleLayout/actionKey/words/shorten.
import fs from 'node:fs';import vm from 'node:vm';
const [root,out]=process.argv.slice(2);fs.mkdirSync(out,{recursive:true});const read=n=>fs.readFileSync(root+'/src/game/'+n+'.js','utf8');
const ctx={Math,console};vm.createContext(ctx);
vm.runInContext(read('equipment_ink').replace(/export /g,''),ctx);
let source=read('panel_ink').split('// Mandos táctiles:')[0].replace(/^import[^;]*;/gm,'').replace(/export /g,'');
vm.runInContext(`const textWidth=s=>s.length?s.length*6-1:0;
const makeCanvas=(w,h)=>{const im={ops:[]};im.getContext=()=>({fillStyle:'',fillRect(x,y,w,h){im.ops.push([x,y,w,h,this.fillStyle]);}});return im;};
const drawText=(c,s,x,y,col)=>c.texts.push([s,x,y,parseInt(col.slice(1)+'ff',16)]);`+source,ctx);
const flight=read('flight_console');vm.runInContext(flight.slice(flight.indexOf('export function consoleLayout'),flight.indexOf('export function flightMenu')).replace('export ',''),ctx);
const result=[];const add=r=>result.push(JSON.stringify(r));
for(const w of [320,360,480,640,960])for(const h of [170,180,195,196,270,360])for(const n of [2,6,7,8,9]){ctx.w=w;ctx.h=h;ctx.n=n;add({kind:'layout',w,h,n,result:vm.runInContext('consoleLayout(w,h,n)',ctx)});}
const labels=['JUGAR','EXPEDICIONES / EXP.','CONTINUAR / ULTIMA GUARDADA','ÁREA / CÁMARA / MÚSICA','IMPORT LEGACY SURFACES','X'.repeat(100),''];
for(const label of labels)for(const width of [1,11,17,41,102,144,204,368,436]){ctx.label=label;ctx.width=width;add({kind:'text',label,width,short:vm.runInContext('shorten(label,width)',ctx),words:vm.runInContext('words(label,width)',ctx)});}
for(const id of ['play','new','continue','load','seed','lang','settings','controls','credits','back','save'])for(const label of labels)for(const w of [144,204,368])for(const h of [18,21,25])for(const focus of [false,true]){
 ctx.r={x:56,y:37,w,h};ctx.opt={id,label};ctx.focus=focus;ctx.c={rects:[],texts:[],fillStyle:'',fillRect(x,y,w,h){this.rects.push([x,y,w,h,parseInt(this.fillStyle.slice(1)+'ff',16)]);},drawImage(im,x,y){for(const [xx,yy,w,h,col]of im.ops)this.rects.push([x+xx,y+yy,w,h,parseInt(col.slice(1)+'ff',16)]);}};
 vm.runInContext('actionKey(c,r,opt,focus)',ctx);add({kind:'action',id,label,r:ctx.r,focus,rects:ctx.c.rects,texts:ctx.c.texts});
}
fs.writeFileSync(out+'/entry185.jsonl',result.join('\n')+'\n');console.log('ENTRY185_ORIGINAL_ORACLE_PASS rows='+result.length);
// Historical native settings assertions can read these independent fresh1750
// vectors in scratch; no absent 1.6.7 golden is silently claimed or overwritten.
const moduleContext=vm.createContext({console}),cache=new Map();
async function load(file){if(cache.has(file))return cache.get(file);const m=new vm.SourceTextModule(fs.readFileSync(file,'utf8'),{context:moduleContext,identifier:file});cache.set(file,m);await m.link((s,r)=>load(new URL(s,'file://'+r.identifier).pathname));await m.evaluate();return m;}
const M={};for(const n of ['foley_bank','mixer','effects'])M[n]=(await load(root+'/src/core/'+n+'.js')).namespace;
const rows=['defaults '+Object.values(M.mixer.MIX_DEFAULTS).join(' ')];for(const v of [-100,-1,0,.1,.49,.5,1.5,24.4,24.5,25,99.5,100,101,10000])rows.push('percent '+v+' '+M.mixer.percent(v));
const cases=['{}','null','broken','{"wind":-99,"master":50.5,"music":230}','{"wind":"50","ship":10.5,"field":null,"alien":0}'];
for(let i=0;i<cases.length;i++)rows.push('load '+i+' '+Object.values(M.mixer.loadLevels({getItem(){return cases[i]}})).join(' '));
for(const v of [-5,.74,.75,1,1.125,1.8,2.9]){const storage={getItem(){return '{}'},setItem(){}},stage={classList:{toggle(){}}};const gfx=new M.effects.GraphicsSettings(stage,{},storage);gfx.rememberZoom(v);rows.push('zoom '+v+' '+gfx.options.zoom);}
fs.writeFileSync(out+'/settings-golden.txt',rows.join('\n')+'\n');const pcm=M.foley_bank.synthFoley('windPass'),buffer=Buffer.alloc(pcm.length*4);pcm.forEach((v,i)=>buffer.writeFloatLE(v,i*4));fs.writeFileSync(out+'/wind-golden.f32',buffer);console.log('ENTRY185_SETTINGS_ORIGINAL1750_PASS samples='+pcm.length);

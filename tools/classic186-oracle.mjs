// Fresh independent1750 readouts and full-height pause geometry. No native inputs/results.
import fs from 'node:fs';import vm from 'node:vm';
const [root,out]=process.argv.slice(2);fs.mkdirSync(out,{recursive:true});const read=n=>fs.readFileSync(root+'/src/game/'+n+'.js','utf8');
const ctx={Math,console};vm.createContext(ctx);vm.runInContext(read('equipment_ink').replace(/export /g,''),ctx);
vm.runInContext(`const textWidth=s=>s.length?s.length*6-1:0;
const makeCanvas=()=>{const im={ops:[]};im.getContext=()=>({fillStyle:'',fillRect(x,y,w,h){im.ops.push([x,y,w,h,this.fillStyle]);}});return im;};
const drawText=(c,s,x,y,col,scale=1,align='left')=>c.texts.push([s,align==='right'?x-textWidth(s):x,y,parseInt(col.slice(1)+'ff',16)]);`+read('panel_ink').split('// Mandos táctiles:')[0].replace(/^import[^;]*;/gm,'').replace(/export /g,''),ctx);
const hud=read('hud');vm.runInContext('const L=132;'+hud.slice(hud.indexOf('function readout('),hud.indexOf('function station(')),ctx);
// Execute the original method without instantiating unrelated HUD/world fields.
const a=hud.indexOf('  renderPause(c, i, index, options) {');
// Last class brace is excluded by b; method itself is a class-method expression.
vm.runInContext('globalThis.pause={'+hud.slice(a,hud.indexOf('\n  }',a)+4).trim()+'}; const rect=(x,y,w,h)=>({x,y,w,h});',ctx);
function canvas(){return {rects:[],texts:[],fillStyle:'',fillRect(x,y,w,h){if(this.fillStyle.startsWith('#'))this.rects.push([x,y,w,h,parseInt(this.fillStyle.slice(1)+'ff',16)]);},drawImage(im,x,y){for(const [xx,yy,w,h,c]of im.ops)this.rects.push([x+xx,y+yy,w,h,parseInt(c.slice(1)+'ff',16)]);}};}
const rows=[];for(const value of [0,1,29,30,59,60,99,100])for(const icon of ['heart','shield'])for(const es of [true,false]){
 ctx.c=canvas();ctx.value=value;ctx.icon=icon;ctx.label=icon==='heart'?(es?'VIDA':'LIFE'):(es?'ESCUDO':'SHIELD');ctx.tint=icon==='heart'?(value<30?'#f2a18c':value<60?'#ffd582':'#d6d6bc'):'#a5e6cf';vm.runInContext('readout(c,9,32,icon,label,value,tint)',ctx);rows.push({kind:'readout',value,icon,label:ctx.label,tint:parseInt(ctx.tint.slice(1)+'ff',16),rects:ctx.c.rects,texts:ctx.c.texts});}
for(const es of [true,false])for(let index=0;index<6;index++){
 ctx.c=canvas();ctx.index=index;ctx.options=(es?['CONTINUAR','GUARDAR','CARGAR','AJUSTES','AYUDA / MANDO','TITULO / AUTO']:['RESUME','SAVE','LOAD','SETTINGS','HELP / GAMEPAD','TITLE / AUTO']).map((label,i)=>({id:['continue','save','load','settings','controls','back'][i],label}));ctx.i={t:()=>es?'PAUSA':'PAUSED'};ctx.pause.w=480;ctx.pause.h=270;const boxes=vm.runInContext('pause.renderPause(c,i,index,options)',ctx);rows.push({kind:'pause',es,index,boxes,rects:ctx.c.rects,texts:ctx.c.texts});}
fs.writeFileSync(out+'/classic186.jsonl',rows.map(JSON.stringify).join('\n')+'\n');console.log('CLASSIC186_ORIGINAL_ORACLE_PASS rows='+rows.length);

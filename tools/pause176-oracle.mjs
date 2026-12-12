// Execute original renderPause and renderSlotConfirm, not native formulae.
import fs from 'node:fs';import vm from 'node:vm';
const root=process.argv[2],out=process.argv[3];fs.mkdirSync(out,{recursive:true});
const hud=fs.readFileSync(root+'/src/game/hud.js','utf8');const method=hud.slice(hud.indexOf('  renderPause(c,'),hud.indexOf('\n}\n',hud.indexOf('  renderPause(c,')));
const rect=(x,y,w,h)=>({x,y,w,h});let ctx={drawTextShadow(){},block(){},plate(){},sign(){},drawText(){},actionKey(){},rect,U:{}};vm.createContext(ctx);vm.runInContext('globalThis.f=({'+method+'}).renderPause;',ctx);
const i18n={t:s=>s};let lines=[];
for(let total=1;total<=60;++total)for(let selected=0;selected<total;++selected)for(const disabled of [false,true]){let first=Math.floor(selected/10)*10,opts=Array.from({length:Math.min(10,total-first)},(_,i)=>({label:'ACTION '+i,off:disabled}));let rs=ctx.f.call({w:480,h:236},{},i18n,selected-first,opts);for(let k=0;k<rs.length;++k){let b=rs[k];lines.push([total,selected,+disabled,first+k,b.x,b.y,b.w,b.h].join(' '));}}
fs.writeFileSync(out+'/pause.tsv',lines.join('\n')+'\n');
let slot=fs.readFileSync(root+'/src/game/slots_ui.js','utf8').replace(/^import[^;]*;/gm,'').replace(/export /g,'');vm.runInContext(slot+';globalThis.slot=renderSlotConfirm;',ctx);
let c={fillStyle:'',fillRect(){}};let hit=ctx.slot(c,480,270,{get:()=>null},0,0,i18n,false,false);fs.writeFileSync(out+'/confirm.tsv',[['1',hit.no],['0',hit.yes]].map(([i,r])=>[i,r.x,r.y,r.w,r.h].join(' ')).join('\n')+'\n');
let ink=fs.readFileSync(root+'/src/game/panel_ink.js','utf8').replace(/^import[^;]*;/gm,'').replace(/export /g,'');let enamel=fs.readFileSync(root+'/src/game/equipment_ink.js','utf8');let end=enamel.indexOf('\n};')+3;vm.runInContext(enamel.slice(enamel.indexOf('export const ENAMEL'),end).replace('export ', '')+';'+ink+';globalThis.colors=U;',ctx);
fs.writeFileSync(out+'/theme.tsv',Object.entries(ctx.colors).filter(([n])=>['night','well','case','face','seam','paper','type','dim','black','sun','warm','orange','shade'].includes(n)).map(([n,c])=>n+' '+c.slice(1)+'ff').join('\n')+'\n');
console.log('PAUSE176_ORIGINAL_ORACLE_PASS rows='+lines.length+' confirm=2');

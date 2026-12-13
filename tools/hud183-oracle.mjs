// Execute original Hud.samples and inventory.carried; native input/output not consulted.
import fs from 'node:fs';import vm from 'node:vm';
const [root,out]=process.argv.slice(2);fs.mkdirSync(out,{recursive:true});
const source=fs.readFileSync(root+'/src/game/hud.js','utf8');const a=source.indexOf('  samples(c,'),b=source.indexOf('\n  render(c,',a);
const inventory=fs.readFileSync(root+'/src/game/inventory.js','utf8').replace(/^import[^;]*;/gm,'').replace(/export /g,'');
let text=[],icons=[];const ctx={Map,console,rect:(x,y,w,h)=>({x,y,w,h}),M:4,L:132,textWidth:s=>s.length?s.length*6-1:0,U:{},plate(){},sign(){},lens(){},block(){},drawText(c,s,x,y){text.push({s,x,y});},itemIcon:id=>({id})};vm.createContext(ctx);vm.runInContext(inventory+';globalThis.Inv=Inventory;globalThis.ids=ITEM_IDS;',ctx);vm.runInContext('globalThis.samples=({'+source.slice(a,b)+'}).samples;',ctx);
const native=['shrikeModule','reactorCore','termoxita','scrap','iolite','habkit','dirt','stone','wood','fiber','crystal','seeds','copper','iron','gold','alloy','fuel','bio','vesperita'];
let lines=[];
for(let n=0;n<=16;n++)for(const qty of [1,9,10,64])for(let offset=0;offset<19;offset++){
 const inv=new ctx.Inv(16);for(let i=0;i<n;i++)inv.slots[i]={id:native[(i+offset)%19],n:qty};const rows=inv.carried();text=[];icons=[];const hud={w:480};ctx.samples.call(hud,{drawImage(im,x,y){icons.push({id:native.indexOf(im.id),x,y});}},{pointerBag:true,bag:rows},false);
 const r=hud.bagRect;let tail=text.find(t=>t.s.startsWith('+'));let chips=icons.map((v,i)=>[v.id,rows.find(t=>t.id===native[v.id]).count,v.x-(r?.x||0),text.filter(t=>!t.s.startsWith('[')&&!t.s.startsWith('+'))[i]?.x-v.x]);
 lines.push([n,qty,offset,r?.x||0,r?.w||0,tail?Number(tail.s.slice(1)):0,chips.length,...chips.flat()].join(' '));
}
fs.writeFileSync(out+'/samples.tsv',lines.join('\n')+'\n');
const w=fs.readFileSync(root+'/src/game/world.js','utf8');const bio=w.slice(w.indexOf('export const BIOMES ='),w.indexOf('\n};',w.indexOf('export const BIOMES ='))+3).replace('export ','');vm.runInContext(bio+';globalThis.biomes=BIOMES;',ctx);fs.writeFileSync(out+'/biomes.txt',['TEMPLATE','DESERT','TUNDRA','VOLCANIC','CRYSTAL','BARREN','PRAIRIE','HOT_WASTE','ICE_WASTE','REGOLITH'].map(k=>ctx.biomes[k].es).join('\n')+'\n');
console.log('HUD183_ORIGINAL_ORACLE_PASS cases='+lines.length);

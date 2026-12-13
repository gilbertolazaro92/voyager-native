import fs from 'node:fs';import vm from 'node:vm';
const root=process.argv[2],dest=process.argv[3];fs.mkdirSync(dest,{recursive:true});
const source=fs.readFileSync(root+'/src/game/supply_ui.js','utf8');
const context={screw(){},drawText(){},textWidth:s=>[...s].length*6-1,block(){},plate(c,r){if(!c.header)c.header=r;}};
vm.createContext(context);vm.runInContext(source.replace(/^import[\s\S]*?;/gm,'').replace(/export /g,'')+';globalThis.draw=supplyPanel;',context);
let lines=[];
for(const message of ['Apoyos y acceso libres','Despeja la rampa de Alondra','Reserva el acceso a la estructura','Suelo hueco bajo un apoyo','X'.repeat(100)]){
 const s={supplyModal:{kind:'plan',plan:{why:''}},game:{i18n:{t:k=>k==='habLevel'?message:k}}};const c={fillRect(){}};
 context.draw(c,480,270,s);const h=c.header;lines.push('header '+[...message].length+' '+[h.x,h.y,h.w,h.h].join(' '));
 const actions=s.supplyModal.rects;for(const b of actions)lines.push(b.key+' '+[b.x,b.y,b.w,b.h].join(' '));
 if(actions.length!==4)throw Error('original four plan actions');
}
fs.writeFileSync(dest+'/geometry.tsv',lines.join('\n')+'\n');
let colors=[];for(const n of ['INK','STEEL','PALE','ORANGE','MINT']){const m=source.match(new RegExp('\\b'+n+' = "(#[a-f0-9]{6})"'));if(!m)throw Error(n);colors.push(n+' '+m[1].slice(1)+'ff');}
fs.writeFileSync(dest+'/theme.tsv',colors.join('\n')+'\n');
console.log('SURVEY181_ORIGINAL_ORACLE_PASS headers=5 actions=20 palette=5');

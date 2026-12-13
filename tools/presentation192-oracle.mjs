// Fresh original1750 titleSignal + signalCard reduced path, not a native rewrite.
import fs from 'node:fs';import vm from 'node:vm';
const [root,out]=process.argv.slice(2);
const source=fs.readFileSync(root+'/src/game/title_signal.js','utf8');
const sandbox={Math,makeCanvas:()=>({getContext:()=>({clearRect(){}})}),afiladaPose:()=>({wing:1}),drawAfilada(){}};
vm.createContext(sandbox);
vm.runInContext(source.replace(/^import[^;]*;/gm,'').replace(/export /g,''),sandbox);
const rows=vm.runInContext(`(()=>{const original={};const rows=[];const phases={idle:0,deploy:1,show:2,glitch:3};for(let n=-128;n<=12800;n++){const t=n/128;const s=titleSignal(t);rows.push([t,phases[s.phase],s.u,+s.ac,signalCard(original,s,true)===original?'shipIdle':'shipOpen']);}return rows})()`,sandbox);
fs.writeFileSync(out,rows.map(r=>r.join(' ')).join('\n')+'\n');
console.log('PRESENTATION192_ORACLE_PASS rows='+rows.length);

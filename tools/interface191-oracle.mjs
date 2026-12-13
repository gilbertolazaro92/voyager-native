// Independent footer wording from original1750; native B/ESC back suffix explicit.
import fs from 'node:fs';import vm from 'node:vm';
const[root,out]=process.argv.slice(2);fs.mkdirSync(out,{recursive:true});const c=vm.createContext({});vm.runInContext(fs.readFileSync(root+'/src/game/texts.js','utf8').replace('export const MESSAGES','globalThis.MESSAGES'),c);let lines=[];
for(const es of [false,true])for(const pad of [false,true])lines.push([+es,+pad,c.MESSAGES[es?'es':'en'][pad?'menuPad':'menuKeys']+(pad?' / B':' / ESC')].join('\t'));
fs.writeFileSync(out+'/footer191.tsv',lines.join('\n')+'\n');console.log('INTERFACE191_ORIGINAL_ORACLE_PASS footer_labels='+lines.length);

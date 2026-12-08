// Extract original updateViaje verbatim. Only the no-ticket/no-contact local leg is claimed.
const fs=require('fs'),crypto=require('crypto');
const file='reference/original-1.6.11/src/game/scene_game.js',source=fs.readFileSync(file,'utf8');
const start=source.indexOf('  updateViaje(dt) {'),end=source.indexOf('\n  /**',start);
const method=source.slice(start,end).trim();
const update=Function('localLeg','CYAN','GOLD','return ({'+method+'}).updateViaje')(()=>false,0,0);
const folder='reference/transit-1.6.11';fs.mkdirSync(folder,{recursive:true});let rows=[],cases=0;
let ticks=0;
for(const step of [.01,.025,.1,1]){++cases;rows.push('CASE');let arrivals=0;let v={destino:{id:'S0',name:'yard'},t:0,dur:1.7};const obj={air:false,viaje:v,cuerpo:{id:'P0'},yard:true,game:{i18n:{language:'es',t:()=>''}},hud:{toast:()=>{}},cargarCuerpo:()=>{arrivals++;}};for(let i=0;i<400&&obj.viaje;++i){obj.air=i%7===1;update.call(obj,step);rows.push([step,+obj.air,v.t,arrivals].join(' '));++ticks;}}
fs.writeFileSync(folder+'/timing.txt',rows.join('\n')+'\n');const sha=b=>crypto.createHash('sha256').update(b).digest('hex');fs.writeFileSync(folder+'/manifest.json',JSON.stringify({source:{[file]:sha(source)},files:{'timing.txt':sha(fs.readFileSync(folder+'/timing.txt'))},cases,ticks,scope:'verbatim updateViaje, local leg with no ticket/contact; services/routes/combat/crew checkpoints excluded'},null,2)+'\n');console.log('TRANSIT74_ORIGINAL_EXPORTED cases='+cases+' ticks='+ticks);

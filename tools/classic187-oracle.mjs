// Fresh1750 original code execution, no native outputs/geometry as oracle inputs.
import fs from 'node:fs';import vm from 'node:vm';
const [root,out]=process.argv.slice(2);fs.mkdirSync(out,{recursive:true});
const load=n=>fs.readFileSync(root+'/src/game/'+n+'.js','utf8').replace(/^import[\s\S]*?;/gm,'').replace(/export /g,'');
const inv={};vm.createContext(inv);vm.runInContext(load('inventory')+';globalThis.ids=ITEM_IDS;globalThis.items=ITEMS;',inv);
// Native serialized IDs retain legacy order (vesperita18). Geometry is compared
// by visible ordinal, uses by stable item ID; no Web catalogue-order parity claim.
const nativeIds=[...inv.ids.filter(x=>x!=="vesperita"),"vesperita"];
const rows=[];const button=(c,list,key,x,y,w,h)=>list.push({key,x,y,w,h});
const ctx={ITEM_IDS:inv.ids,ITEMS:inv.items,inCabin:()=>true,itemIcon:()=>null,readPage:()=>false,words:s=>[s],shorten:s=>s,plate(){},R(){},text(){}};vm.createContext(ctx);vm.runInContext(load('cabinet_ui')+';globalThis.draw=wikiPanel;globalThis.use=wikiUse;',ctx);
for(const es of [true,false])for(let id=0;id<inv.ids.length;id++){
 const s={game:{i18n:{language:es?'es':'en'}},book:{known:[],unread:[]}};
 for(const detail of [false,true]){const d={i:id,sheet:detail?inv.ids[id]:null,rects:[]};ctx.draw({},480,270,s,d,button);rows.push({kind:'book',es,id,detail,boxes:d.rects.map(b=>({...b,key:b.key.startsWith('item:')?inv.ids.indexOf(b.key.slice(5)):({prev:-1,next:-2,back:-3}[b.key])})),use:ctx.use(nativeIds[id],es?'es':'en')});}
}
let q={id:1,star:'G0',body:'P0',world:'LOCAL',load:[{id:'gold',n:7}],fall:{x:20,y:30,depth:0,kind:'surface'},anchor:{x:20,y:30}};
let rctx={drawText(){},textWidth:s=>[...s].length*6-1,R(){},plate(){},cut(){},keyIcon(){},returnCase(){},signalRows:s=>s.rows,signalTag:()=> 'LR-01',roomLabel:()=>'',returnDepth:()=>0,TILE:16,ITEMS:inv.items};vm.createContext(rctx);vm.runInContext(load('return_panel')+';globalThis.draw=drawReturnPanel;',rctx);
for(const box of [true,false])for(const many of [true,false]){const d={kind:box?'returnBox':'returnKey',id:1,rects:[]};rctx.draw({save(){},translate(){},scale(){},restore(){}},480,270,{rows:many?[q,{...q,id:2}]:[q],game:{i18n:{language:'es',t:k=>k}},returns:{selected:1},atlas:{byId:{}},starId:'G0',cuerpo:{id:'P0'}},d,button);rows.push({kind:'return',box,many,boxes:d.rects.map(b=>({...b,key:({prev:-1,next:-2,collect:0,guide:0,off:1,back:box?1:2}[b.key])}))});}
// Execute original inv_ui for its supported subset of native action/slot IDs.
const pc={drawText(){},textWidth:s=>s.length?s.length*6-1:0,ITEMS:inv.items,STACK:64,packInventory:s=>s.inventory,packActions:()=>['move','plant','fav','sort','send','match'],packAmount:()=>1,canPackAction:()=>true,reserveReading:()=>({}),cargoLink:()=>({kind:'near',deposit:true,withdraw:true,distance:1}),RELAY_TILES:10,itemIcon:()=>null};vm.createContext(pc);vm.runInContext(load('inv_ui')+';globalThis.draw=renderInventory;',pc);
for(let mode=0;mode<3;mode++){const hold=mode>0,page=mode===2?1:0;pc.packActions=()=>hold?['move','withdraw','fav','sort','systems']:['move','plant','fav','sort','send','match'];let s={pack:{bank:hold?'ship':'eva',page,area:'grid',action:0},inventory:{slots:Array(hold?32:16).fill(null),usados:()=>0},game:{i18n:{language:'es',t:()=> 'EQUIPO'},controls:{usingPad:false,sampler:{mode:'keys'}}},packPointer:{hold:null},invIndex:page*16,time:0};let ui=pc.draw({fillRect(){}},480,270,s);const map={close:0,'tab:eva':-1,'tab:ship':-2,page:-3,dec:203,inc:204,'q:all':200,'q:half':201,'q:one':202,move:300,plant:301,withdraw:301,fav:302,sort:303,send:304,systems:304,match:305};rows.push({kind:'pack',mode,boxes:ui.targets.filter(b=>b.key.startsWith('slot:')||b.key in map).map(b=>({...b,key:b.key.startsWith('slot:')?100+(+b.key.slice(5))%16:map[b.key]}))});}
// Original keyIcon ordered commands, cross-check the reused178 art rather than regenerate it.
let ink={ENAMEL:{},drawText(){},textWidth:()=>0};vm.createContext(ink);vm.runInContext(load('panel_ink')+';globalThis.cut0=cut;',ink);let commands=[];const record=(x,y,w,h,color)=>commands.push([x,y,w,h,parseInt(color.slice(1)+'ff',16)>>>0]);let art={R:(c,x,y,w,h,col)=>record(x,y,w,h,col),cut:ink.cut0};vm.createContext(art);vm.runInContext(load('return_art')+';globalThis.icon=keyIcon;',art);art.icon({fillStyle:'',fillRect(x,y,w,h){record(x,y,w,h,this.fillStyle);}},0,0);rows.push({kind:'key',commands});
fs.writeFileSync(out+'/panels187.jsonl',rows.map(JSON.stringify).join('\n')+'\n');console.log('CLASSIC187_ORIGINAL_ORACLE_PASS rows='+rows.length);

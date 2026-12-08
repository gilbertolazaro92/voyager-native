// Dev-only: unmodified pack_ops/inventory/cargo/util; unused systems adapters throw.
const fs=require('fs'),path=require('path'),vm=require('vm'),zlib=require('zlib'),crypto=require('crypto');
const R=path.resolve(__dirname,'..'),B=path.join(R,'reference/original-1.6.7/src/game'),D=path.join(R,'reference/pack-cargo-1.6.7');fs.mkdirSync(D,{recursive:true});
(async()=>{
 const context=vm.createContext({console}),mods={};
 for(const f of ['inventory','util','cargo','pack_ops'])mods[f]=new vm.SourceTextModule(fs.readFileSync(path.join(B,f+'.js'),'utf8'),{context,identifier:f});
 const synthetic=(name,values)=>mods[name]=new vm.SyntheticModule(Object.keys(values),function(){for(const [k,v]of Object.entries(values))this.setExport(k,v)},{context});
 const unused=()=>{throw Error('unimplemented system reached by oracle')};
 synthetic('world',{TILE:16});synthetic('return_field',{openKeyring:unused});synthetic('alcaudon_model',{AC_ITEM:'unused',fitAlcaudon:unused,fitAlcaudonReason:unused});synthetic('reactor_model',{inCabin:unused,installCore:unused,installReason:unused});synthetic('habitat',{beginPlan:unused});
 await mods.pack_ops.link(spec=>mods[path.basename(spec,'.js')]);await mods.pack_ops.evaluate();
 const {Inventory,ITEM_IDS:ids}=mods.inventory.namespace,{freshPack,updatePack,packDo}=mods.pack_ops.namespace;
 const modes=['all','half','one','exact'],lines=[];
 let random=240167,steps=0;const rand=n=>{random=(Math.imul(random,1664525)+1013904223)>>>0;return Math.floor(random/4294967296*n)};
 const slots=v=>v.slots.flatMap(a=>a?[ids.indexOf(a.id),a.n,+!!a.fav]:[-1,0,0]);
 for(let episode=0;episode<32;episode++){
  const cabin=episode%2===0,es=episode%4<2,pack=freshPack(),eva=new Inventory(),hold=new Inventory(null,32);
  for(const v of [eva,hold])for(let i=0;i<v.slots.length;i++)if(rand(4)!==0)v.slots[i]={id:ids[rand(18)],n:1+rand(64),fav:rand(5)===0};
  const s={pack,inventario:eva,bodega:hold,invIndex:0,invOpen:true,invUi:{stamp:1},packPointer:{events:[],reset(){}},time:0,ship:{phase:cabin?'ready':'outside',aboard:cabin,free:!cabin,doorFoot:0,doorFootY:0},planet:{width:4096},player:{x:0,y:0},game:{i18n:{language:es?'es':'en'},touch:{setActive(){}}}};
  lines.push(['INIT',+cabin,+es,...slots(eva),...slots(hold)].join(' '));
  for(let step=0;step<240;step++){
   let command=[-1,-2,-3,100+rand(16),200+rand(3),203,204,300,302,303,301,304,305][rand(13)];
   // Plant/systems are deliberately outside this native port, not simulated by adapters.
   if(s.pack.bank==='ship'&&command>=304||s.pack.bank!=='ship'&&command===301)command=100+rand(16);
   const key=command===-1?'tab:eva':command===-2?'tab:ship':command===-3?'page':command>=100&&command<116?'slot:'+(s.pack.page*16+command-100):command>=200&&command<203?'q:'+modes[command-200]:command===203?'dec':command===204?'inc':({300:'move',301:'withdraw',302:'fav',303:'sort',304:'send',305:'match'})[command];
   // Native page key outside cargo is a no-op; the original pointer page exists only on ship.
   if(!(command===-3&&s.pack.bank==='eva')){
    const hadPending=!!pack.pending;
    s.packPointer.events.push({stamp:1,key});
    updatePack(s,{input:{wasPressed:()=>false},padEdge:()=>false,confirmPressed:()=>false});
    if(command>=100&&command<116&&!hadPending)packDo(s,'move'); // Native click-to-place = original select + Move.
   }
   lines.push(['STEP',command,+(pack.bank==='ship'),pack.page,s.invIndex,pack.pending?.i??-1,pack.pending?ids.indexOf(pack.pending.id):-1,modes.indexOf(pack.mode),pack.exact,+(pack.area==='actions'),pack.action,...slots(eva),...slots(hold)].join(' '));steps++;
  }
 }
 const bytes=zlib.gzipSync(lines.join('\n')+'\n',{level:9});fs.writeFileSync(path.join(D,'trace.gz'),bytes);
 const report={episodes:32,steps,reference:'Unmodified original 1.6.7 pack_ops.js, cargo.js, inventory.js, util.js. Pointer event adapter; native click-to-place maps to original select + Move; unused systems adapters throw. Native unsupported actions excluded. Stable seated/surface contexts. Notes excluded.',sha256:crypto.createHash('sha256').update(bytes).digest('hex'),source_sha256:{}};
 for(const f of ['pack_ops','cargo','inventory','util'])report.source_sha256[f]=crypto.createHash('sha256').update(fs.readFileSync(path.join(B,f+'.js'))).digest('hex');fs.writeFileSync(path.join(D,'report.json'),JSON.stringify(report,null,2)+'\n');console.log(JSON.stringify(report,null,2));
})().catch(e=>{console.error(e);process.exit(1)});

// Development only. Runs unmodified cargo/inventory/util originals, with world.TILE constant adapter.
const fs=require('fs'),path=require('path'),vm=require('vm'),zlib=require('zlib'),crypto=require('crypto');
const R=path.resolve(__dirname,'..'),B=path.join(R,'reference/original-1.6.11/src/game'),D=path.join(R,'reference/cargo-087-1.6.11');if(fs.existsSync(D))throw new Error('Never overwrite a corpus');fs.mkdirSync(D,{recursive:true});
(async()=>{
 const context=vm.createContext({console}),mods={};
 for(const f of ['inventory','util','cargo'])mods[f]=new vm.SourceTextModule(fs.readFileSync(path.join(B,f+'.js'),'utf8'),{context,identifier:f});
 mods.world=new vm.SyntheticModule(['TILE'],function(){this.setExport('TILE',16)},{context});
 await mods.cargo.link(spec=>mods[path.basename(spec,'.js')]);await mods.cargo.evaluate();
 const {Inventory,ITEM_IDS:ids}=mods.inventory.namespace,{cargoLink,cargoReason,executeCargo}=mods.cargo.namespace;
 let random=1807617;const rand=n=>{random=(Math.imul(random,1664525)+1013904223)>>>0;return Math.floor(random/4294967296*n)};
 const phases=['outside','opening','closing','boarding','disembark','ready','landed','flight','approach'];
 const ops=['send','withdraw','match','unknown'];const lines=[];let cases=0;
 function slots(v){return v.slots.flatMap(a=>a?[ids.indexOf(a.id),a.n,+!!a.fav]:[-1,0,0])}
 function fill(v,mode){for(let i=0;i<v.slots.length;i++){let a=rand(18);if(mode===0||mode===1&&rand(3)===0)continue;v.slots[i]={id:ids[a],n:mode===3?64:rand(64)+1,fav:rand(4)===0};}}
 // Independent state per trial: long sequential inventory mutations already covered by inventory oracle.
 for(let k=0;k<24000;k++){
  const eva=new Inventory(),hold=new Inventory(null,32);fill(eva,rand(5));fill(hold,rand(5));
  const foot=rand(16000)-2000,fy=rand(4000),width=16384;
  let dx=[0,160,160+1e-8,160+1e-11,-160,1000,16384-10,-16384+10,96,rand(1000)-500][rand(10)];
  const phase=phases[rand(phases.length)],aboard=+!!rand(2),free=+!!rand(2),inside=+(rand(16)===0),yard=+(rand(5)===0),d0=+!!rand(2),x=foot+dx,y=fy+[0,0,0,0,128,-96,1,rand(300)-150][rand(8)];
  const s={inventario:eva,bodega:hold,inside:!!inside,yard:yard?{node:d0?'D0':'D1'}:null,ship:{aboard:!!aboard,free:!!free,phase,doorFoot:foot,doorFootY:fy},planet:{width},player:{x,y}};
  const index=[rand(34)-1,.5,NaN,Infinity][rand(4)],qty=[0,-1,1,2,32,64,65,1000,.5,NaN,Infinity,9007199254740991][rand(12)],op=ops[rand(4)],link=cargoLink(s),reason=cargoReason(s,op,index);
  const inputs=[inside,aboard,free,yard,d0,phase,width,foot,fy,x,y,op,index,qty,...slots(eva),...slots(hold)];
  const r=executeCargo(s,op,index,qty);
  lines.push([...inputs,link.kind,link.distance===null?'null':link.distance,+link.deposit,+link.withdraw,reason||'-',r.n,r.why||'-',r.asked===undefined?-1:r.asked,...slots(eva),...slots(hold)].join(' '));cases++;
 }
 const dest=path.join(D,'operations.gz');fs.writeFileSync(dest,zlib.gzipSync(lines.join('\n')+'\n',{level:9}));
 const report={reference:'unmodified 1.6.11 cargo.js, inventory.js and util.js; world adapter only exports TILE=16',cases,source_sha256:{},sha256:crypto.createHash('sha256').update(fs.readFileSync(dest)).digest('hex')};
 for(const f of ['cargo.js','inventory.js','util.js','actor_terrain.js','ship.js'])report.source_sha256[f]=crypto.createHash('sha256').update(fs.readFileSync(path.join(B,f))).digest('hex');
 fs.writeFileSync(path.join(D,'report.json'),JSON.stringify(report,null,2)+'\n');console.log(JSON.stringify(report,null,2));
})().catch(e=>{console.error(e);process.exit(1)});

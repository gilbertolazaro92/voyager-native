// Development-only 1.6.7 inventory data and differential operation oracle.
const {createCanvas}=require('@napi-rs/canvas');
const fs=require('fs'),path=require('path'),vm=require('vm'),crypto=require('crypto'),zlib=require('zlib');
const R=path.resolve(__dirname,'..'),B=path.join(R,'reference/original-1.6.7/src/game'),D=path.join(R,'reference/inventory-1.6.7');fs.mkdirSync(D,{recursive:true});
(async()=>{
 const context=vm.createContext({console,makeCanvas:(w,h)=>{const c=createCanvas(w,h);c.getContext("2d").imageSmoothingEnabled=false;return c;}}),m=new vm.SourceTextModule(fs.readFileSync(path.join(B,'inventory.js'),'utf8'),{context});await m.link(()=>{});await m.evaluate();
 const {Inventory,ITEMS,ITEM_IDS}=m.namespace;
 const iconSource=fs.readFileSync(path.join(B,'pack_icons.js'),'utf8').replace(/^import .*;$/m,'');const im=new vm.SourceTextModule(iconSource+'\nexport {patterns,palettes};',{context});await im.link(()=>{});await im.evaluate();
 const {patterns,palettes}=im.namespace,quote=JSON.stringify;let header='#pragma once\n// Original 1.6.7 inventory catalogue and 12x12 integer icon patterns. Development generated.\nnamespace vy::items {\nstruct Definition {const char*id;const char*es;const char*en;int category;const char*color;const char*desc_es;const char*desc_en;};\ninline constexpr Definition catalog[]={\n';
 for(const id of ITEM_IDS){const a=ITEMS[id];header+='{'+[quote(id),quote(a.es),quote(a.en),{bio:0,mineral:1,tech:2}[a.cat],quote(a.color),quote(a.desc.es),quote(a.desc.en)].join(',')+'},\n';}
 header+='};\ninline constexpr const char* patterns[18][12]={\n';for(const id of ITEM_IDS)header+='{'+Array.from({length:12},(_,i)=>quote(patterns[id][i]||'')).join(',')+'},\n';header+='};\ninline constexpr const char* palettes[18][4]={\n';for(const id of ITEM_IDS)header+='{'+palettes[id].map(quote).join(',')+'},\n';header+='};\n}\n';fs.writeFileSync(path.join(R,'src/inventory_data.hpp'),header);
 let icons=[];for(const id of ITEM_IDS){const c=im.namespace.itemIcon(id);icons.push(Buffer.from(c.getContext('2d').getImageData(0,0,12,12).data));const scaled=createCanvas(18,18),ctx=scaled.getContext('2d');ctx.imageSmoothingEnabled=false;ctx.drawImage(c,0,0,18,18);icons.push(Buffer.from(ctx.getImageData(0,0,18,18).data));}
 fs.writeFileSync(path.join(D,'icons.gz'),zlib.gzipSync(Buffer.concat(icons),{level:9}));
 let random=7493124;const rand=n=>{random=(Math.imul(random,1664525)+1013904223)>>>0;return Math.floor(random/4294967296*n)};
 const ids=ITEM_IDS;let lines=[],ops=0;
 function state(v){return v.slots.flatMap(s=>s?[ids.indexOf(s.id),s.n,+!!s.fav]:[-1,0,0]);}
 for(const size of [8,16,32]){
  const bags=[new Inventory(null,size),new Inventory(null,size)];lines.push('CASE '+size);
  for(let i=0;i<18000;i++){
   const which=rand(2),b=bags[which],other=bags[1-which];let op=rand(8),id=rand(20),from=rand(size+4)-2,to=rand(size+4)-2,qty=[0,1,2,31,63,64,65,100,1024,9007199254740991,-1,1.5,Infinity,NaN][rand(14)],protect=rand(2),en=rand(2),ret;
   const qtext=Number.isNaN(qty)?'nan':qty===Infinity?'inf':String(qty);
   const key=ids[id]||'unknown';
   if(op===0)ret=b.add(key,qty,!!protect);
   if(op===1)ret=+b.remove(key,qty);
   if(op===2)ret=b.move(from,to,qty);
   if(op===3)ret=+b.removeAt(from,key,qty);
   if(op===4)ret=b.transferAt(from,other,qty);
   if(op===5)ret=+b.favorite(from);
   if(op===6){b.organize(en?'en':'es');ret=0;}
   if(op===7)ret=b.room(key,!!protect);
   lines.push([which,op,id,from,to,qtext,protect,en,ret,...state(bags[0]),...state(bags[1]),bags[0].total(),bags[1].total(),bags[0].usados(),bags[1].usados(),+bags[0].estaLleno(),+bags[1].estaLleno()].join(' '));ops++;
  }
 }
 fs.writeFileSync(path.join(D,'operations.gz'),zlib.gzipSync(lines.join('\n')+'\n',{level:9}));
 const report={reference:'1.6.7 unmodified Inventory operations and original catalogue/icon patterns',operations:ops,sizes:[8,16,32],source_sha256:{},sha256:{}};
 for(const f of ['inventory.js','pack_icons.js','pack_ops.js','inv_ui.js','scene_game.js','supply_logic.js','thermoxite.js'])report.source_sha256[f]=crypto.createHash('sha256').update(fs.readFileSync(path.join(B,f))).digest('hex');
 report.sha256['icons.gz']=crypto.createHash('sha256').update(fs.readFileSync(path.join(D,'icons.gz'))).digest('hex');
 report.sha256['operations.gz']=crypto.createHash('sha256').update(fs.readFileSync(path.join(D,'operations.gz'))).digest('hex');fs.writeFileSync(path.join(D,'report.json'),JSON.stringify(report,null,2)+'\n');console.log(report);
})().catch(e=>{console.error(e);process.exit(1)});

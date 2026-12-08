// Independent 1.6.14 inventory/exchange oracle. Never overwrites any corpus.
const fs=require('fs'),path=require('path'),vm=require('vm'),z=require('zlib'),crypto=require('crypto');
const R=path.resolve(__dirname,'..'),B=path.join(R,'reference/original-1.6.14/src/game'),D=path.join(R,'reference/stock-107');
if(fs.existsSync(D))throw Error('Frozen corpus already exists');
const source=n=>fs.readFileSync(path.join(B,n),'utf8'),strip=s=>s.replace(/^import .*;\s*$/mg,'').replace(/\bexport /g,'');
function makeCanvas(w,h){let data=Array(w*h*4).fill(0),ctx={fillStyle:'#000000',fillRect(x,y,ww,hh){const rgb=this.fillStyle.slice(1).match(/../g).map(v=>parseInt(v,16));for(let yy=y;yy<y+hh;yy++)for(let xx=x;xx<x+ww;xx++)data.splice((yy*w+xx)*4,4,...rgb,255);}};return {data,getContext(){return ctx}};}
const c=vm.createContext({makeCanvas});let supply=source('supply_logic.js');supply=supply.slice(supply.indexOf('function atFixture('),supply.indexOf('export function fitLiner('));
vm.runInContext(strip(source('inventory.js'))+'\n'+strip(source('pack_icons.js'))+'\nconst SHOP={room:"A-01",target:"drum"};\n'+strip(supply)+'\nglobalThis.api={Inventory,ITEMS,ITEM_IDS,patterns,palettes,itemIcon,exchangeQuote,recycle};',c);
const {Inventory,ITEMS,ITEM_IDS,patterns,palettes,itemIcon,exchangeQuote,recycle}=c.api;
let r=0x6c107,rand=n=>{r=(Math.imul(r,1664525)+1013904223)>>>0;return Math.floor(r/4294967296*n)},rows=[];
const raw=(a)=>a.slots.map(q=>q?[q.id,q.n,!!q.fav]:null),init=(size,k)=>{const a=new Inventory(null,size);for(let i=0;i<size;i++)if((i+k)%3)a.slots[i]={id:ITEM_IDS[rand(19)],n:1+rand(64),fav:rand(5)===0};a.slots[0]={id:'vesperita',n:1+k%64,fav:!!(k&1)};return a;};
for(let k=0;k<3072;k++){
 let a=init([8,16,32][k%3],k),b=init([8,16,32][(k+1)%3],k+1),input={a:raw(a),b:raw(b),op:k%8,id:[...ITEM_IDS,'bad'][rand(20)],qty:[0,1,2,31,64,65,100,-1,1.5][rand(9)],from:rand(a.size+2)-1,to:rand(a.size+2)-1,protect:!!(k&1),english:!!(k&2)},v;
 const i=input;if(i.op===0)v=a.add(i.id,i.qty,i.protect);if(i.op===1)v=+a.remove(i.id,i.qty);if(i.op===2)v=a.move(i.from,i.to,i.qty);if(i.op===3)v=+a.removeAt(i.from,i.id,i.qty);if(i.op===4)v=a.transferAt(i.from,b,i.qty);if(i.op===5)v=+a.favorite(i.from);if(i.op===6){a.organize(i.english?'en':'es');v=0;}if(i.op===7)v=a.room(i.id,i.protect);
 rows.push(JSON.stringify({op:'inventory',input,result:{ret:v,a:raw(a),b:raw(b)}}));
}
for(let k=0;k<2048;k++){
 let a=init(16,k);a.slots[1]={id:'vesperita',n:7,fav:false};let id=[...Object.keys(c.api.ITEMS),'bad','__proto__','constructor'][k%22],batch=['one','all','bad'][k%3],credits=[0,5,9007199254740991,9007199254740990][(k>>3)%4],flags=(k>>5)%12;
 let input={a:raw(a),id,batch,credits,flags},s={inventario:a,workshop:{credits},supplyModal:{kind:flags===1?'shop':'recycle'},yard:{walk:flags!==2,node:flags===3?'D0':'A-01',near:()=>({to:flags===4?'bad':'drum'}),saleTime:flags===5?.01:0},paused:flags===6,invOpen:flags===7,inside:flags===8,viaje:flags===9,mapaAbierto:flags===10};
 let quote=exchangeQuote(a,id),ret=recycle(s,id,batch);rows.push(JSON.stringify({op:'exchange',input,result:{quote,ret,credits:s.workshop.credits,a:raw(a)}}));
}
const metadata={ids:ITEM_IDS,items:ITEM_IDS.map(id=>({id,...ITEMS[id],pattern:Array.from({length:12},(_,i)=>patterns[id][i]||''),palette:palettes[id],rgba:itemIcon(id).data}))};
fs.mkdirSync(D);const buf=z.gzipSync(rows.join('\n')+'\n',{level:9});fs.writeFileSync(path.join(D,'vectors.jsonl.gz'),buf);fs.writeFileSync(path.join(D,'catalogue.json'),JSON.stringify(metadata,null,2)+'\n');
const sha=b=>crypto.createHash('sha256').update(b).digest('hex'),manifest={reference:'1.6.14',inventory_cases:3072,exchange_cases:2048,source_sha256:Object.fromEntries(['inventory.js','pack_icons.js','supply_logic.js','yard_plan.js'].map(n=>[n,sha(source(n))])),files:{'vectors.jsonl.gz':sha(buf),'catalogue.json':sha(fs.readFileSync(path.join(D,'catalogue.json')))},scope:'Literal Inventory methods, exchangeQuote/recycle, icon function with integer fillRect canvas. No geology, rendering scene or complete original campaign.'};fs.writeFileSync(path.join(D,'manifest.json'),JSON.stringify(manifest,null,2)+'\n');console.log(JSON.stringify(manifest));

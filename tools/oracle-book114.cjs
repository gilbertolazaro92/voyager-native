// Test-only original1.6.14 execution. Never shipped as a game runtime.
const fs=require('fs'),path=require('path'),crypto=require('crypto');
const R=path.resolve(__dirname,'..'),O=path.join(R,'reference/original-1.6.14/src/game');
const read=n=>fs.readFileSync(path.join(O,n),'utf8');
const inv=Function(read('inventory.js').replace(/export /g,'')+';return {Inventory,ITEM_IDS,ITEMS}')();
const model=Function('ITEM_IDS','ITEMS',read('cabinet.js').replace(/^import .*;\n/m,'').replace(/export /g,'')+';return {bindBook,bookStep,readPage,bookRecord}')(inv.ITEM_IDS,inv.ITEMS);
const text=read('cabinet_ui.js').replace(/^import .*;\n/gm,'').replace(/export /g,'');
const use=Function('ITEM_IDS','ITEMS',text+';return wikiUse;')(inv.ITEM_IDS,inv.ITEMS);
// Native catalogue is append-only; original JS inserted vesperita at index3.
const ids=['shrikeModule','reactorCore','termoxita','scrap','iolite','habkit','dirt','stone','wood','fiber','crystal','seeds','copper','iron','gold','alloy','fuel','bio','vesperita'];
if(new Set(ids).size!==19||ids.some(k=>!inv.ITEMS[k]))throw Error('catalogue mismatch');
const s={inventario:new inv.Inventory(),bodega:new inv.Inventory(null,32),game:{worldVisible:false}};model.bindBook(s);const rows=[];
for(let i=0;i<600;i++){
 if(i%71===0)model.bindBook(s,model.bookRecord(s));
 const id=ids[(i*7)%19],bank=i%2?s.inventario:s.bodega;const op=i%5;
 if(op===0||op===1)bank.add(id,1+i%11);
 if(op===2)bank.remove(id,1+i%3);
 if(op===3&&bank.slots.some(q=>q))bank.transferAt(bank.slots.findIndex(q=>q),bank===s.inventario?s.bodega:s.inventario,1);
 const rid=ids[(i*11)%19],accepted=model.readPage(s,rid);model.bookStep(s,0);
 const record=model.bookRecord(s);rows.push({i,read:accepted,known:[...record.known].sort(),unread:[...record.unread].sort()});
}
const q=path.join(R,'reference/journey-book-114');fs.mkdirSync(q,{recursive:true});
const data={guide:'1.6.14',ids,rows,uses:ids.map(id=>({id,es:use(id,'es'),en:use(id,'en')}))};
const out=path.join(q,'oracle.json');if(fs.existsSync(out))throw Error('Refuse overwrite of oracle; inspect existing first');fs.writeFileSync(out,JSON.stringify(data)+'\n');
const sha=x=>crypto.createHash('sha256').update(x).digest('hex');fs.writeFileSync(path.join(q,'provenance.json'),JSON.stringify({originals:Object.fromEntries(['inventory.js','cabinet.js','cabinet_ui.js'].map(n=>[n,sha(read(n))])),oracle_sha256:sha(fs.readFileSync(out)),scope:'600 original model steps + all19 original bilingual wikiUse strings by names; import/export wrapping only, original sources unchanged. No original historical corpus regeneration or browser runtime.'},null,2)+'\n');console.log('ORIGINAL_BOOK114_ORACLE_PASS steps=600 bilingual19=1');

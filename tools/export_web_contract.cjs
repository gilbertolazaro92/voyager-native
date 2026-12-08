// Differential fixtures: execute unmodified 1.6.7 validators, never evaluate input JSON.
const fs=require('fs'),path=require('path'),vm=require('vm');
const R=path.resolve(__dirname,'..'),base=path.join(R,'reference/original-1.6.7/src/game');
const ctx=vm.createContext({console,TextEncoder,atob}),cache=new Map();
function load(p){p=path.resolve(p);if(cache.has(p))return cache.get(p);const m=new vm.SourceTextModule(fs.readFileSync(p,'utf8'),{context:ctx,identifier:p});cache.set(p,m);return m;}
(async()=>{const m=load(path.join(base,'save_file.js'));await m.link((s,r)=>load(path.resolve(path.dirname(r.identifier),s)));await m.evaluate();const api=m.namespace,edition=load(path.join(base,'edition.js')).namespace;
const inv=load(path.join(base,'inventory.js')).namespace;fs.writeFileSync(path.join(R,'src/web_items.hpp'),'#pragma once\n// Generated from 1.6.7 inventory.js; validation catalogue, not gameplay implementation.\nnamespace vy::web { inline constexpr const char* ITEM_IDS[] = {'+Object.keys(inv.ITEMS).map(x=>JSON.stringify(x)).join(',')+'}; }\n');
let lines=[],serial=0;const hex=s=>Buffer.from(s).toString('hex'),clone=o=>JSON.parse(JSON.stringify(o));
function test(name,s,now='1.6.7'){let result='ok';try{api.readSaveFile(s,now)}catch(e){result=e.message}lines.push([name,result,hex(now),hex(s)].join('\t'));serial++;}
const rec={seed:12345,version:'1.6.7',player:{x:0,y:0},ship:{x:0,y:0},planetName:'Fixture'};
function pack(r=[rec],withV='1.6.7'){return api.writeSaveFile(r,withV)}
// Repair CRC for intentionally invalid records so validation, not checksum, is under test.
function crc(s){let v=0xffffffff;for(let b of Buffer.from(s)){v^=b;for(let i=0;i<8;i++)v=(v>>>1)^((v&1)?0xedb88320:0)}return ((v^0xffffffff)>>>0).toString(16).padStart(8,'0')}
function raw(r=[rec],v='1.6.7',format=1){let body={game:'Voyager/save-bank',format,exportedWith:v,saves:r};return JSON.stringify({...body,crc32:crc(JSON.stringify(body))})}
function mutate(name,f){let r=clone(rec);f(r);test(name,raw([r]))}
test('valid',pack());test('bom','\ufeff'+pack());test('pretty',JSON.stringify(JSON.parse(pack()),null,2));test('whitespace',' \r\n\t'+pack()+'\n');test('three',pack([rec,rec,rec]));test('two',pack([rec,rec]));
for(let [name,s] of Object.entries({empty:'',array:'[]',null:'null',string:'"x"',truncated:pack().slice(0,-1),trailing:pack()+'x',comma:'{"a":1,}',nan:'{"x":NaN}',leading:'{"x":01}',brokenEscape:'{"x":"\\q"}',badSurrogate:'{"x":"\\uqqqq"}'}))test(name,s);
for(let version of ['0.0.0','0.999999.4','pre-1.0','pre-1.0.1','pre-1.0.999999','1.0.0-alpha.1','1.0.0-alpha.999999','1.0.0','1.6.6','1.6.7','1.6.8','2.0.0','01.0.0','1.6','1.6.7 ',' pre-1.0','pre-1.0.0','1.0.0-alpha.0','1.0.0-alpha.01','1.0.0-alpha.1000000','1000000.0.0','1.6.7\n','1.6.7\u0000']){test('export-edition-'+serial,raw([rec],version));mutate('writer-'+serial,r=>r.version=version);mutate('origin-'+serial,r=>r.createdWith=version);}
for(let v of [null,0,true,{},[],undefined]){mutate('writer-type-'+serial,r=>r.version=v);mutate('origin-type-'+serial,r=>r.createdWith=v);}
for(let r of [[],[rec,rec,rec,rec],null,{},'bad'])test('count-'+serial,raw(r));for(let n of [0,-1,2,1.5,null,'1'])test('format-'+serial,raw([rec],'1.6.7',n));
for(let n of [0,-0,-4294967295,4294967295,4294967296,-4294967296,1.5,null,true,'123',9007199254740992])mutate('seed-'+serial,r=>r.seed=n);
for(let body of ['player','ship'])for(let coord of ['x','y','vx','vy'])for(let n of [null,1e7,-1e7,1e7+1,-1e7-1,'0',true,{},[]])mutate('coord-'+serial,r=>r[body][coord]=n);
for(let k of ['cuerpo','planetName','planetType','date','time'])for(let v of [null,'','a'.repeat(160),'a'.repeat(161),'😀'.repeat(80),'😀'.repeat(81),42,{}])mutate('text-'+serial,r=>r[k]=v);
for(let k of ['galaxy','progreso','yard','leg','equipo'])for(let v of [null,{},[],true,42,'x'])mutate('obj-'+serial,r=>r[k]=v);
for(let key of ['__proto__','prototype','constructor','x'.repeat(160),'x'.repeat(161),'😀'.repeat(81)])mutate('key-'+serial,r=>{r.extra=JSON.parse('{'+JSON.stringify(key)+':0}')});
for(let n of [47,48,49,65])mutate('depth-'+serial,r=>{let a=0;for(let i=0;i<n;i++)a=[a];r.extra=a});
mutate('safe-number',r=>r.extra=9007199254740991);mutate('unsafe-number',r=>r.extra=9007199254740992);
let numeric=raw().replace('"x":0','"x":1e999');test('overflow',numeric);test('underflow',raw().replace('"x":0','"x":1e-999'));test('negative-zero',raw().replace('"x":0','"x":-0'));
let duplicate=pack().replace('"seed":12345','"seed":42,"seed":12345');test('duplicate-last-value',duplicate);
mutate('numeric-key-order',r=>r.extra=JSON.parse('{"10":10,"2":2,"00":0,"0":0,"4294967294":1,"4294967295":2,"a":3}'));
for(let v of ['é漢字😀','\ud800','\udfff','\u2028\u2029','\b\f\n\r\t\\"/'])mutate('unicode-'+serial,r=>r.extra=v);
// PNG header checks intentionally follow source's prefix-only acceptance (not full PNG validity).
let hdr=Buffer.alloc(33);hdr.write('PNG',1);hdr.write('IHDR',12);hdr.writeUInt32BE(53,16);hdr.writeUInt32BE(30,20);const thumb='data:image/png;base64,'+hdr.toString('base64');
for(let v of [null,thumb,'','data:image/png;base64,QQ==',thumb+'!',thumb+'====',42,'data:image/jpeg;base64,'+hdr.toString('base64')])mutate('thumb-'+serial,r=>r.thumb=v);
for(let dim of [0,1,512,513]){let b=Buffer.from(hdr);b.writeUInt32BE(dim,16);mutate('thumb-dim-'+dim,r=>r.thumb='data:image/png;base64,'+b.toString('base64'))}
let q={id:1,star:'SOL',body:'EARTH',world:'TERRA',room:'',site:'',fall:{x:1,y:2,depth:3,kind:'surface'},anchor:null,load:Array(16).fill(null)};q.load[0]={id:Object.keys(inv.ITEMS)[0],n:64,fav:true};
const returns={v:1,serial:1,selected:1,rows:[q]};mutate('valid-returns',r=>r.returns=returns);mutate('returns-selected-null',r=>r.returns={...returns,selected:null});
for(let v of [null,{},[],false])mutate('returns-type-'+serial,r=>r.returns=v);
for(let change of [r=>r.serial=0,r=>r.serial=9007199254740991,r=>r.selected=2,r=>delete r.selected,r=>r.rows=[],r=>r.rows.push(clone(q)),r=>r.rows[0].load.fill(null),r=>r.rows[0].load.pop(),r=>r.rows[0].load[0].id='unknown',r=>r.rows[0].load[0].n=65,r=>r.rows[0].load[0].n=1.5,r=>r.rows[0].load[0].fav=false,r=>r.rows[0].room='lab',r=>r.rows[0].fall.x=1e7,r=>r.rows[0].fall.depth=null,r=>r.rows[0].anchor={},r=>delete r.rows[0].anchor,r=>r.rows[0].star=''.repeat(1)])mutate('returns-invalid-'+serial,r=>{r.returns=clone(returns);change(r.returns)});
for(let room of ['lab','dome','collar','loom','spool','lock','bunk'])mutate('returns-room-'+room,r=>{r.returns=clone(returns);r.returns.rows[0].room=room;r.returns.rows[0].site='SITE'});
for(let kind of ['deck','cave','surface','air','lava','water','bad'])mutate('returns-kind-'+kind,r=>{r.returns=clone(returns);r.returns.rows[0].fall.kind=kind});
for(let key of Object.keys(inv.ITEMS))mutate('item-'+key,r=>{r.returns=clone(returns);r.returns.rows[0].load[0].id=key});
let wrong=JSON.parse(pack());wrong.saves[0].seed=8;test('checksum',JSON.stringify(wrong));wrong=JSON.parse(pack());wrong.crc32=wrong.crc32.toUpperCase();test('checksum-case',JSON.stringify(wrong));
// Deterministic floating point/property serialization checksum vectors.
let seed=9123;function rand(){seed=(Math.imul(seed,1664525)+1013904223)>>>0;return seed/4294967296}
for(let i=0;i<400;i++)mutate('float-'+i,r=>r.extra=(rand()-.5)*10**(Math.floor(rand()*40)-28));
// Compact recipes for large inputs, evaluated by the original without storing megabytes of duplicates.
let limits=[];for(let count of [599980,599990,600000,600001]){let str='{"game":"Voyager/save-bank","format":1,"exportedWith":"1.6.7","saves":[{"seed":12345,"player":{},"ship":{},"extra":['+'null,'.repeat(count-1)+'null]}],"crc32":""}';let result='ok';try{api.readSaveFile(str,'1.6.7')}catch(e){result=e.message}limits.push(count+'\t'+result)}fs.writeFileSync(path.join(R,'reference/web-limits-golden.tsv'),limits.join('\n')+'\n');
fs.writeFileSync(path.join(R,'reference/web-contract-golden.tsv'),lines.join('\n')+'\n');
let editions=['0.0.0','0.999999.999999','pre-1.0','pre-1.0.1','pre-1.0.10','1.0.0-alpha.1','1.0.0-alpha.10','1.0.0','1.6.7','10.0.0','01.0.0','1.6.7\n','1.0.0-alpha.0','pre-1.0.0','pre-1.0.1000000'];let ed=[];for(let a of editions)for(let b of editions)ed.push([hex(a),hex(b),String(edition.orderEditions(a,b))].join('\t'));fs.writeFileSync(path.join(R,'reference/web-editions-golden.tsv'),ed.join('\n')+'\n');
fs.writeFileSync(path.join(R,'reference/web-save-bad-crc.json'),JSON.stringify({...JSON.parse(pack()),crc32:'00000000'}));fs.writeFileSync(path.join(R,'reference/web-save-future.json'),raw([rec],'1.6.8'));
console.log('Exported '+serial+' original readSaveFile cases, '+ed.length+' edition comparisons, '+Object.keys(inv.ITEMS).length+' return-load item IDs.');
})().catch(e=>{console.error(e);process.exit(1)});

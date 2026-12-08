const fs=require('fs'),path=require('path'),vm=require('vm');
const B=path.resolve(__dirname,'..'),root=path.join(B,'reference/original-1.6.7/src/game'),ctx=vm.createContext({console,TextEncoder}),cache=new Map();
function load(file){file=path.resolve(file);if(cache.has(file))return cache.get(file);const m=new vm.SourceTextModule(fs.readFileSync(file,'utf8'),{context:ctx,identifier:file});cache.set(file,m);return m;}
(async()=>{const m=load(path.join(root,'saves.js'));await m.link((s,r)=>load(path.resolve(path.dirname(r.identifier),s)));await m.evaluate();const P=m.namespace.SaveSystem.prototype,rows=[];
const cases=[[-1,-1,-1,-1,1,0,2,0,3,0],[20,10,2,30,900,0,999,0,-1,0],[20,10,2,30,900,31,999,0,-1,0],[20,10,2,30,900,30,999,0,-1,0],[-1,-1,-1,-1,-1,0,5,0,2,0],[0,0,-1,0,9,0,8,1,7,1],[10,10,10,10,11,10,12,10,13,10],[10,11,12,13,5,15,6,16,7,17],[-1,-1,-1,20,1000,0,1001,0,1002,0],[-1,-1,-1,-1,-1,0,-1,0,-1,0]];
for(const v of cases){const rec=(ts,id)=>ts<0?null:{seed:12345,ts,id};const slots=v.slice(0,3).map((ts,i)=>rec(ts,i)),auto=rec(v[3],3),imports=[0,1,2].map(i=>v[4+i*2]<0?null:{record:rec(v[4+i*2],4+i),played:v[5+i*2]});const o={slots,imports,cross:null,latest:P.latest,get(i){return i<3?slots[i]:i<6?imports[i-3]?.record:null},autoRecord(){return auto}};const r=P.resumeRecord.call(o);rows.push([...v,r?r.id:-1].join(' '));}
fs.writeFileSync(path.join(B,'reference/import-policy-golden.txt'),rows.join('\n')+'\n');
const file=load(path.join(root,'save_file.js'));if(file.status==='unlinked')await file.link((s,r)=>load(path.resolve(path.dirname(r.identifier),s)));if(file.status==='linked')await file.evaluate();
fs.writeFileSync(path.join(B,'reference/web-save-valid.json'),file.namespace.writeSaveFile([{seed:12345,version:'1.6.7',player:{x:100,y:200},ship:{x:300,y:400},planetName:'TEST FIXTURE'}],'1.6.7'));
console.log('Exported 10 original resumeRecord/import policy vectors and synthetic valid web exchange (must NOT be silently converted).');
})().catch(e=>{console.error(e);process.exit(1)});

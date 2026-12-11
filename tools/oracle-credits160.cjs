// Build-time oracle: unmodified original1750, no game/runtime dependency.
const fs=require('fs'),path=require('path'),vm=require('vm'),crypto=require('crypto'),zlib=require('zlib'),{createCanvas}=require('@napi-rs/canvas');
const B=path.resolve(process.argv[2]),D=path.resolve(process.argv[3]);if(fs.existsSync(D))throw Error('Refuse overwrite');const cache=new Map(),ctx=vm.createContext({console,document:{createElement(){return createCanvas(1,1)}}});
function load(p){p=path.resolve(p);if(!p.startsWith(B+path.sep))throw Error('Outside original');if(cache.has(p))return cache.get(p);const m=new vm.SourceTextModule(fs.readFileSync(p,'utf8'),{identifier:p,context:ctx});cache.set(p,m);return m;}
async function get(n){let m=load(path.join(B,'src/game/'+n+'.js'));if(m.status==='unlinked')await m.link((s,r)=>load(path.resolve(path.dirname(r.identifier),s)));if(m.status!=='evaluated')await m.evaluate();return m.namespace;}
(async()=>{const a=await get('vestige_chest'),{Inventory}=await get('inventory'),rows=[];
for(const seed of [0,1,41,12345,2147483648,4294967295])for(const tx of [0,1,73,319,1023])for(const mode of [0,1,2,3,4,5,6,7]){
 const ruins=a.fillVestiges([{id:'lab-site',kind:'lab',tx,ty:12}],seed),initial=ruins[0].chests.map(b=>b.cr),balance=[0,19,9007199254740990,9007199254740991,0,0,0,0][mode];
 const s={inside:{site:'lab-site',room:'lab',x:[145,170,170,145,170.000001,280,255,305][mode]},ruins,ship:{free:true},inventario:new Inventory({slots:Array(16).fill('stone:64'),favorites:[0]}),workshop:{credits:balance}};
 const key=mode>=5?'box1':'box0',opened=a.openBox(s,key),steps=[];
 for(const [index,qty]of [[0,1],[0,64],[0,1],[0,0],[0,-1],[1,1],[-1,1],[0,1.5]]){if(s.supplyModal)s.supplyModal.index=index;const n=a.moveBox(s,qty);steps.push({index,qty,n,credits:s.workshop.credits,boxes:ruins[0].chests.map(b=>b.cr)});}
 rows.push({seed,tx,mode,balance,initial,opened,key,steps});
}
fs.mkdirSync(D,{recursive:true});fs.writeFileSync(path.join(D,'oracle.jsonl.gz'),zlib.gzipSync(rows.map(x=>JSON.stringify(x)).join('\n')+'\n',{level:9}));fs.writeFileSync(path.join(D,'provenance.json'),JSON.stringify({base:'1.7.50',rows:rows.length,method:'Untouched original fillVestiges/openBox/moveBox L07:30seed/tx x8 modes, both chests, inclusive25, full/favorite bag, maxsafe balance and invalid qty/index. No personal locker/fortress/dialogue claim.',source_sha256:Object.fromEntries([...cache.keys()].sort().map(p=>[path.relative(B,p),crypto.createHash('sha256').update(fs.readFileSync(p)).digest('hex')]))},null,2)+'\n');console.log('CREDITS160_ORIGINAL1750_PASS rows='+rows.length+' modules='+cache.size);})().catch(e=>{console.error(e);process.exitCode=1});

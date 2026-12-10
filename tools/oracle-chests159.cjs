// Build-time only: untouched1750 ES watch_room + exact habitat function bodies.
const fs=require('fs'),path=require('path'),vm=require('vm'),crypto=require('crypto'),zlib=require('zlib'),{createCanvas}=require('@napi-rs/canvas');
const B=path.resolve(process.argv[2]),D=path.resolve(process.argv[3]);if(fs.existsSync(D))throw Error('Refuse overwrite');const cache=new Map(),ctx=vm.createContext({console,document:{createElement(){return createCanvas(1,1)}}});
function load(p){p=path.resolve(p);if(!p.startsWith(B+path.sep))throw Error('Outside original');if(cache.has(p))return cache.get(p);const m=new vm.SourceTextModule(fs.readFileSync(p,'utf8'),{identifier:p,context:ctx});cache.set(p,m);return m;}
async function get(n){let m=load(path.join(B,'src/game/'+n+'.js'));if(m.status==='unlinked')await m.link((s,r)=>load(path.resolve(path.dirname(r.identifier),s)));if(m.status!=='evaluated')await m.evaluate();return m.namespace;}
(async()=>{const a=await get('vestige_chest'),{Inventory}=await get('inventory');const rows=[],copy=x=>JSON.parse(JSON.stringify(x));
for(const seed of [0,1,41,12345,2147483648,4294967295])for(const tx of [0,1,73,319,1023]){
 const make=()=>a.fillVestiges([{id:'dome-site',kind:'dome',tx,ty:12}],seed);const ruins=make();rows.push({type:'fill',seed,tx,boxes:ruins[0].chests.map(b=>b.bag.toJSON())});
 for(const mode of [0,1,2,3,4]){const ruins=make(),s={inside:{site:'dome-site',room:'dome',x:137},ruins,ship:{free:true},inventario:new Inventory(),workshop:{credits:19}};
 if(mode===1)s.inventario=new Inventory({slots:Array(16).fill('stone:64')});
 if(mode===2)s.inventario=new Inventory({slots:['scrap:63',...Array(15).fill('stone:64')],favorites:[0]});
 if(mode===3)s.inside.x=162;if(mode===4)s.inside.x=162.00001;
 const opened=a.openBox(s,'box0'),steps=[];
 for(const [index,qty]of [[0,1],[0,64],[0,0],[0,1.5],[-1,1],[1,64],[1,64]]){if(s.supplyModal)s.supplyModal.index=index;let n=a.moveBox(s,qty);steps.push({index,qty,n,bag:s.inventario.toJSON(),box:ruins[0].chests[0].bag.toJSON()});}
 rows.push({type:'move',seed,tx,mode,opened,steps});
 }
}
fs.mkdirSync(D,{recursive:true});fs.writeFileSync(path.join(D,'oracle.jsonl.gz'),zlib.gzipSync(rows.map(x=>JSON.stringify(x)).join('\n')+'\n',{level:9}));fs.writeFileSync(path.join(D,'provenance.json'),JSON.stringify({base:'1.7.50',rows:rows.length,method:'Untouched original fillVestiges/openBox/moveBox D12 and Inventory; 30 seed/tx combinations, full/favorite/25-boundary/invalid qty. No CR, personal locker or fortress claims.',source_sha256:Object.fromEntries([...cache.keys()].sort().map(p=>[path.relative(B,p),crypto.createHash('sha256').update(fs.readFileSync(p)).digest('hex')]))},null,2)+'\n');console.log('CHESTS159_ORIGINAL1750_PASS rows='+rows.length+' modules='+cache.size);})().catch(e=>{console.error(e);process.exitCode=1});

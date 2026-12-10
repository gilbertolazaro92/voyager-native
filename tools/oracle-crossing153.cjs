//152 Execute untouched1750 bearings + jumpQuote body; dependencies ES originals.
const fs=require('fs'),path=require('path'),vm=require('vm'),crypto=require('crypto'),zlib=require('zlib');
const B=path.resolve(process.argv[2]),D=path.resolve(process.argv[3]);if(fs.existsSync(D))throw Error('Refuse overwrite');const cache=new Map(),ctx=vm.createContext({console,Uint8Array,Uint16Array,Uint32Array,Int16Array,Float32Array,Float64Array,TextEncoder,TextDecoder});const sha=b=>crypto.createHash('sha256').update(b).digest('hex');
function load(p){p=path.resolve(p);if(!p.startsWith(B+path.sep))throw Error('Outside original');if(cache.has(p))return cache.get(p);let m=new vm.SourceTextModule(fs.readFileSync(p,'utf8'),{identifier:p,context:ctx});cache.set(p,m);return m;}
async function get(n){let m=load(path.join(B,n));if(m.status==='unlinked')await m.link((s,r)=>load(path.resolve(path.dirname(r.identifier),s)));if(m.status!=='evaluated')await m.evaluate();return m.namespace;}
(async()=>{const g=await get('src/game/galaxy.js'),inv=await get('src/game/inventory.js');await get('src/game/jump_drive.js');
 const jp=path.join(B,'src/game/jump_drive.js'),original=fs.readFileSync(jp,'utf8');
 let source=original.replace(/import\s+[\s\S]*?\s+from\s+"[^"]+";\n/g,'');if(source.includes('import '))throw Error('unparsed import');source=source.replaceAll('export ','');
 for(const [n,namespace]of [['galaxy.js',g],['reactor_model.js',await get('src/game/reactor_model.js')],['supply_logic.js',await get('src/game/supply_logic.js')],['alcaudon_model.js',await get('src/game/alcaudon_model.js')],['return_ledger.js',await get('src/game/return_ledger.js')],['cabinet.js',await get('src/game/cabinet.js')],['course_log.js',await get('src/game/course_log.js')],['surface_extent.js',await get('src/game/surface_extent.js')]])for(const [k,v]of Object.entries(namespace))ctx[k]=v;
 ctx.systemFor=(s)=>({start:'P2'});ctx.label=(s,b)=>s.id+'/'+b;ctx.canNavigate=()=>true;ctx.saveStar=s=>{s.savedStar=(s.savedStar||0)+1;};ctx.shiftDeck=()=>{};
 ctx.buildFromRecord=()=>{};ctx.bindSkiff=()=>{};ctx.clearProbe=()=>{};ctx.topLayer=()=>{};
 vm.runInContext(source+'\nglobalThis.drive153=engageDrive;globalThis.quote153=jumpQuote;',ctx);
 let rows=[];
 for(const seed of [0,1,41,12345]){const a=g.makeGalaxy(seed);for(const from of [0,16,28,31]){for(const to of a.stars){let fare=g.fare(a.stars[from],to);if(!fare||to.i===from)continue;
 for(const charge of [fare-1,fare,100]){
 const inventory=new inv.Inventory({v:3,slots:['iron:9','termoxita:7'],favorites:[0]}),cargo=new inv.Inventory({v:3,slots:['gold:11','termoxita:64'],favorites:[1]},24);
 let moved=null,applied=null,persist=0,saves=0,view=0;
 const fixture={game:{version:'1.7.50',state:{seed,planetType:'meadow'},saves:{crossing:record=>{moved={record};saves++;return true;}},startGame:record=>{applied=record;view++;},touch:{setActive:()=>{}},audio:{tone:()=>{}}},atlas:a,starId:a.stars[from].id,mapaAbierto:true,galView:{detail:{id:to.id,age:1}},distant:{},todoElProgreso:()=>({P2:{excavado:'kept'}}),player:{health:87,shield:65,shieldRechargeDelay:.8,jetFuel:72},sia:{save:()=>({})},sistema:{star:{tint:'#abc'}},cuerpo:{id:'P2'},ship:{aboard:true,phase:'flight',fuel:83,canNavigate:true},reactor:{v:2,installed:true,charge},inventario:inventory,bodega:cargo,workshop:{credits:13},alcaudon:null,kit:true,book:{v:1,known:['iron','gold','termoxita'],unread:['gold']},course:null,returns:null,time:13};
 let q=ctx.quote153(fixture,to),ok=ctx.drive153(fixture,to.id);
 if(ok!==(charge>=fare)||fixture.reactor.charge!==charge)throw Error('Original drive must not mutate source debit '+JSON.stringify({seed,from,to:to.i,charge,fare,ok,q,now:fixture.reactor.charge}));
 if(ok&&(!moved||moved.record.reactor.charge!==charge-fare||moved.record.galaxy.system!==to.id||!moved.record.galaxy.away[fixture.starId]||saves!==1||view!==1||applied!==moved.record))throw Error('Original arrival contract changed');
 rows.push({seed,from,to:to.i,cost:fare,charge,quote:q,ok,after:moved?.record.reactor.charge??fixture.reactor.charge,record:moved?.record??null,enter:moved?{seed:moved.record.seed,star:moved.record.galaxy.system,body:moved.record.cuerpo}:null});
 }}}}
 fs.mkdirSync(D,{recursive:true});fs.writeFileSync(path.join(D,'oracle.jsonl.gz'),zlib.gzipSync(rows.map(r=>JSON.stringify(r)).join('\n')+'\n',{level:9,mtime:0}));fs.writeFileSync(path.join(D,'provenance.json'),JSON.stringify({base:'1.7.50',rows:rows.length,method:'Exact unmodified jump_drive functions in vm. Dependencies ES original. Browser singleplay host/IO/build stubbed and asserted. No multiplayer, pose, rendering or full game parity claim.',modules:[...cache.keys()].sort().map(p=>({path:path.relative(B,p),sha256:sha(fs.readFileSync(p))})),driveSha256:sha(fs.readFileSync(jp))},null,2)+'\n');console.log('ORIGINAL1750_CROSSING153_PASS rows='+rows.length+' modules='+cache.size);
})().catch(e=>{console.error(e);process.exit(1)});

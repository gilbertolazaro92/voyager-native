// Development-only originals. Scene method bodies are extracted byte-for-byte, not rewritten.
const fs=require('fs'),path=require('path'),vm=require('vm'),zlib=require('zlib'),crypto=require('crypto'),{createCanvas}=require('@napi-rs/canvas');
const R=path.resolve(__dirname,'..'),B=path.join(R,'reference/original-1.6.7/src/game'),D=path.join(R,'reference/ecology-1.6.7');fs.mkdirSync(D,{recursive:true});
const context=vm.createContext({console,document:{createElement(){return createCanvas(1,1)}},GOLD:'gold',CYAN:'cyan',ITEMS:{},itemColor:()=>'',treeInReach:()=>null,plantInReach:()=>null,TILE:16}),cache=new Map();
function load(p){p=path.resolve(p);if(cache.has(p))return cache.get(p);let m=new vm.SourceTextModule(fs.readFileSync(p,'utf8'),{context,identifier:p});cache.set(p,m);return m;}
(async()=>{
 const m=load(path.join(B,'vegetation.js'));await m.link((s,r)=>load(path.resolve(path.dirname(r.identifier),s)));await m.evaluate();
 const inv=cache.get(path.join(B,'inventory.js'))||load(path.join(B,'inventory.js'));if(inv.status==='unlinked')await inv.link((s,r)=>load(path.resolve(path.dirname(r.identifier),s)));if(inv.status!=='evaluated')await inv.evaluate();
 const {Inventory,ITEM_IDS:ids}=inv.namespace,{makeRng}=cache.get(path.join(B,'util.js')).namespace;
 const scene=fs.readFileSync(path.join(B,'scene_game.js'),'utf8');
 function method(name,next){const a=scene.indexOf('  '+name+'('),b=scene.indexOf(next,a);return scene.slice(a,scene.lastIndexOf('\n  }',b)+4);}
 const names=[['chopTree','  mineWithTool('],['recogerPlanta','  plantarSemilla('],['derribarSinSuelo','  soltarFlyer(']],hashes={};
 for(const[name,next]of names){let text=method(name,next);hashes[name]=crypto.createHash('sha256').update(text).digest('hex');context[name]=vm.runInContext('({'+text+'}).'+name,context);}
 context.wrap=(v,n)=>((v%n)+n)%n;
 let random=250167;const rand=n=>{random=(Math.imul(random,1664525)+1013904223)>>>0;return Math.floor(random/4294967296*n)};
 const slots=v=>v.slots.flatMap(a=>a?[ids.indexOf(a.id),a.n,+!!a.fav]:[-1,0,0]);
 let ops=[];const kinds=['roble','abeto','cactus','seco','muerto','cristal'];
 for(let i=0;i<6000;i++){
  const mode=i%3,kind=kinds[rand(6)],blocks=3+rand(4),ground=!!rand(2),drop=['fiber','crystal'][rand(2)],seed=rand(4294967295)||1,tx=rand(32),ty=10+rand(20),bag=new Inventory();
  for(let j=0;j<16;j++)if(rand(4)!==0)bag.slots[j]={id:ids[rand(18)],n:rand(64)+1,fav:!!rand(2)};
  if(i%7===0)for(let j=0;j<16;j++)bag.slots[j]={id:'stone',n:64,fav:!!rand(2)};
  if(i%11===0)bag.slots[0]={id:'wood',n:63,fav:true};
  const trees=[{x:(tx+.5)*16,y:ty*16},{x:(tx+.5)*16,y:(ty+1)*16},{x:((tx+1)%32+.5)*16,y:ty*16}].map(t=>({...t,kind,bloques:blocks,talado:0}));
  const plants=trees.map(t=>({x:t.x,y:t.y,drop,talado:0})),p={inventory:bag,onGround:ground},planet={trees,plants,width:512,widthTiles:32,treesInColumn(x){return trees.filter(t=>!t.talado&&Math.floor(t.x/16)===((x%32)+32)%32)}};
  context.roll=makeRng(seed);context.draws=0;vm.runInContext('Math.random=()=>{draws++;return roll();}',context);
  const s={player:p,planet,hud:{toast(){}},game:{i18n:{t(){return''},language:'es'},audio:{tone(){}}},soltarFlyer(){}};
  const before=slots(bag),result=mode===0?context.chopTree.call(s,p,trees[0]):mode===1?context.recogerPlanta.call(s,p,plants[0]):context.derribarSinSuelo.call(s,tx,ty);
  const state=(seed+context.draws*0x6d2b79f5)>>>0;
  ops.push([mode,kind,blocks,+ground,drop,seed,tx,ty,...before,result===undefined?-1:+result,state,...trees.map(t=>t.talado),...plants.map(t=>t.talado),...slots(bag)].join(' '));
 }
 let hits=[];const{treeAtPoint,plantAtPoint}=m.namespace;
 for(let i=0;i<12000;i++){
  const tree=i%2===0,kind=tree?kinds[rand(6)]:['hierba','matorral','liquen','hongo','cristalillo','hueso'][rand(6)],x=[0,8,511][rand(3)],y=320,variant=[.1,.4,.7,.9][rand(4)],phase=rand(3),height=40+rand(60),width=20+rand(35),cut=rand(8)===0?1:0,forest=!!rand(2),wx=x+(rand(320)-160)/2,wy=y+(rand(290)-260)/2;
  const t={kind,x,y,variante:variant,fase:phase,alto:height,ancho:width,talado:cut,drop:kind==='hueso'?'':kind==='cristalillo'?'crystal':'fiber'},planet={trees:[t],plants:[t],width:512,biomeAt(){return forest?'TEMPLATE':'PRAIRIE'}};
  const yes=!!(tree?treeAtPoint(planet,wx,wy):plantAtPoint(planet,wx,wy));
  hits.push([+tree,kind,x,y,variant,phase,height,width,cut,+forest,wx,wy,+yes].join(' '));
 }
 for(const[name,lines]of [['operations',ops],['hits',hits]])fs.writeFileSync(path.join(D,name+'.gz'),zlib.gzipSync(lines.join('\n')+'\n',{level:9}));
 const report={operations:ops.length,hits:hits.length,reference:'Exact original scene method bodies + vegetation.js/inventory.js/util.js; explicit targets and UI/audio stubs. Original makeRng supplies Math.random samples. No source modification.',method_sha256:hashes,source_sha256:{},corpus_sha256:{}};
 for(const f of ['scene_game.js','vegetation.js','land_flora.js','inventory.js','util.js'])report.source_sha256[f]=crypto.createHash('sha256').update(fs.readFileSync(path.join(B,f))).digest('hex');
 for(const f of ['operations.gz','hits.gz'])report.corpus_sha256[f]=crypto.createHash('sha256').update(fs.readFileSync(path.join(D,f))).digest('hex');
 fs.writeFileSync(path.join(D,'report.json'),JSON.stringify(report,null,2)+'\n');console.log(JSON.stringify(report,null,2));
})().catch(e=>{console.error(e);process.exit(1)});

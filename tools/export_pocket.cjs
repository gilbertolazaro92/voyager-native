// Build-only authority: original1.6.7 pocketMeadow, no reimplementation of its rules.
const fs=require('fs'),path=require('path'),vm=require('vm'),zlib=require('zlib'),crypto=require('crypto'),{createCanvas}=require('@napi-rs/canvas');
const R=path.resolve(__dirname,'..'),B=path.join(R,'reference/original-1.6.7/src/game'),D=path.join(R,'reference/pocket-1.6.7');fs.mkdirSync(D,{recursive:true});const context=vm.createContext({console,document:{createElement(){return createCanvas(1,1)}}}),cache=new Map();
function load(p){p=path.resolve(p);if(cache.has(p))return cache.get(p);let s=fs.readFileSync(p,'utf8');const m=new vm.SourceTextModule(s,{context,identifier:p});cache.set(p,m);return m;}
async function get(n){let m=load(path.join(B,n+'.js'));if(m.status==='unlinked')await m.link((s,r)=>load(path.resolve(path.dirname(r.identifier),s)));if(m.status!=='evaluated')await m.evaluate();return m.namespace;}
(async()=>{const {Planet}=await get('world'),{Ship}=await get('ship'),api=await get('prairie_sites');let out=[],found=[],cases=0;
for(const type of ['garden','normal','frozen'])for(let seed=0;seed<100;seed++)for(const extra of [0,96,192,320]){
 let b={kind:'planeta',type,seed,widthTiles:256+extra,baseWidth:256},p=new Planet(b),ship=new Ship(p,p.spawnX+96),landing=ship.berth(ship.x),door=landing+((ship.doorFoot-ship.x+p.width*1.5)%p.width-p.width/2),historical=api.meadowSites(p,b,landing);let s={planet:p,cuerpo:b,ship:{...ship,x:landing,berth:()=>landing,doorFoot:door},veins:[],heatVeins:[],ruins:[]};
 // Deterministic occupancy/wet cases exercise all original constraints without synthesizing terrain.
 for(let mode=0;mode<4;mode++){
  let wet=[];p.water={cells:new Map()};s.hab=null;s.post=null;s.field={robots:[]};
  if(mode===1){for(let k=0;k<p.widthTiles;k++)if(k%7<3){wet.push(k);p.water.cells.set(151*p.widthTiles+k,{});}}
  if(mode===2){s.hab={x:p.width*.7};s.post={base:p.width*.5};s.ruins=[{x:p.width*.3}];s.veins=[{x:p.width*.9}];s.field.robots=[{zone:'surface',base:p.width*.2}];}else{s.ruins=[];s.veins=[];}
  const reserved=[...(s.hab?[[s.hab.x,160]]:[]),...(s.post?[[s.post.base,160]]:[]),...s.ruins.map(q=>[q.x,160]),...s.veins.map(q=>[q.x,96]),...s.field.robots.map(q=>[q.base,160])];
  for(const saved of [null,0,p.widthTiles-1,Math.floor(p.widthTiles*.6),-1,p.widthTiles]){
   const q=api.pocketMeadow(s,saved);out.push([seed,type,256+extra,256,landing,door,mode,saved===null?-2:saved,wet.length,...wet,reserved.length,...reserved.flat(),+!!q,...(q?[q.tx,q.x,q.y,q.rank,q.seed,...q.ground]:[])].join(' '));cases++;
   if(q&&mode===0&&saved===null&&!historical.length&&extra)found.push({seed,extra,tx:q.tx,x:q.x});
  }
 }
}
const data=zlib.gzipSync(out.join('\n')+'\n',{level:9});fs.writeFileSync(path.join(D,'sites.txt.gz'),data);fs.writeFileSync(path.join(D,'manifest.json'),JSON.stringify({cases,authority:'original1.6.7 pocketMeadow VM unmodified',sha256:crypto.createHash('sha256').update(data).digest('hex'),examples:found.slice(0,24)},null,2)+'\n');console.log('POCKET_ORACLE46',cases,'natural examples',found.slice(0,6));})().catch(e=>{console.error(e);process.exit(1)});

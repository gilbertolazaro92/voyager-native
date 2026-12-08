// Original1.6.7 primary meadow territories, herd state transitions and tripod art. Build-time only.
const fs=require('fs'),path=require('path'),vm=require('vm'),zlib=require('zlib'),crypto=require('crypto'),{createCanvas}=require('@napi-rs/canvas');
const R=path.resolve(__dirname,'..'),B=path.join(R,'reference/original-1.6.7/src'),D=path.join(R,'reference/sails-1.6.7');fs.mkdirSync(D,{recursive:true});
const ctx=vm.createContext({console,document:{createElement(){return createCanvas(1,1)}}}),cache=new Map();
function stub(o){return new vm.SyntheticModule(Object.keys(o),function(){for(const[k,v]of Object.entries(o))this.setExport(k,v)},{context:ctx});}
function load(p){p=path.resolve(p);if(cache.has(p))return cache.get(p);let m;
 if(p.endsWith('/night_watch.js'))m=stub({FLOOD_RANGE:80,nightSurface:()=>false});
 else if(p.endsWith('/field_combat.js')){const s=fs.readFileSync(p,'utf8');m=new vm.SourceTextModule('const TILE=16;\n'+s.slice(s.indexOf('export function firstWall('),s.indexOf('export function bodyHit(')),{context:ctx,identifier:p});}
 else if(p.endsWith('/pilot_livery.js'))m=stub({paintBand(){}});
 else{let s=fs.readFileSync(p,'utf8');if(p.endsWith('/prairie_life.js'))s+='\nexport {groupAt};';if(p.endsWith('/prairie_art.js'))s+='\nexport {tripod};';m=new vm.SourceTextModule(s,{context:ctx,identifier:p});}cache.set(p,m);return m;
}
async function get(f){const m=load(path.join(B,f));if(m.status==='unlinked')await m.link((s,r)=>load(path.resolve(path.dirname(r.identifier),s)));if(m.status!=='evaluated')await m.evaluate();return m.namespace;}
const hash=b=>crypto.createHash('sha256').update(b).digest('hex'),gz=(f,t)=>fs.writeFileSync(path.join(D,f),zlib.gzipSync(t,{level:9}));
const biomeNames=['TEMPLATE','DESERT','TUNDRA','VOLCANIC','CRYSTAL','BARREN','PRAIRIE','HOT_WASTE','ICE_WASTE','REGOLITH'];
function fixture(kind,cols=128){const rows=64,tiles=new Uint8Array(cols*rows),original=[];
 for(let x=0;x<cols;x++){let h=kind===1?40-(x%32>=16?1:0):kind===2?40+(x%32>=16?3:0):kind===3?40-(x%32>=16?4:0):40;original.push(h);for(let y=h;y<rows;y++)tiles[y*cols+x]=y===rows-1?9:1;}
 const p={seed:(0x854371ab+kind)>>>0,widthTiles:cols,heightTiles:rows,width:cols*16,height:rows*16,tiles,rotos:new Set(),biomeMap:Array(cols).fill('PRAIRIE'),heightMap:original,surfaceY:original.map(h=>h*16),trees:[],plants:[{x:cols*8+5,y:640,kind:'hierba',talado:0},{x:cols*8-31,y:640,kind:'hierba',talado:0}]};
 p.tileAt=(x,y)=>y<0?0:y>=rows?9:p.tiles[y*cols+((x%cols)+cols)%cols];p.surfaceAt=x=>p.surfaceY[((Math.floor(x/16)%cols)+cols)%cols];p.tileAtPx=(x,y)=>p.tileAt(Math.floor(x/16),Math.floor(y/16));p.biomeAt=()=> 'PRAIRIE';
 p.mine=(k)=>{p.tiles[k]=0;let x=k%cols,y=0;while(y<rows&&!p.tileAt(x,y))y++;p.surfaceY[x]=y*16;};return p;
}
(async()=>{
 const life=await get('game/prairie_life.js'),sites=await get('game/prairie_sites.js'),route=await get('game/sail_route.js'),art=await get('game/prairie_art.js');
 const treeLine=t=>[t.x,t.y,t.kind,t.alto,t.ancho,t.variante,t.talado,t.fase].join(' ');
 let crowns=[],crownCount=0;
 for(const kind of ['roble','abeto','cactus','muerto','cristal','seco'])for(const variant of [0,.251,.501,.999])for(const bio of ['PRAIRIE','TEMPLATE'])for(const height of [23,53,80,120]){
  const p=fixture(0),t={x:1032,y:640,kind,alto:height,ancho:Math.round(height*.62),variante:variant,talado:0,fase:2};p.biomeAt=()=>bio;p.trees=[t];const qs=sites.crown(t,p);crowns.push([treeLine(t),biomeNames.indexOf(bio),qs.length,...qs.flatMap(q=>[q.x,q.y])].join(' '));crownCount++;
 }
 fs.writeFileSync(path.join(D,'crowns.txt'),crowns.join('\n')+'\n');
 const number=x=>Number.isFinite(x)?x:-999;
 function perch(p,q){return q?[1,q.x,q.y,q.u||0,q.tree?p.trees.indexOf(q.tree):-1,+!!q.world].join(' '):'0';}
 const bird=(p,b)=>[b.side,b.dir,b.course||0,b.u,b.x,b.y,b.phase,b.fold,b.rest,b.clock,b.retry,b.timer||0,b.up||0,b.airScan||0,b.stay||0,number(b.high),b.mode,b.reason||'-',b.id||'-',perch(p,b.perch),perch(p,b.avoid)].join(' ');
 let traces=[],steps=0,modes=new Set(),reasons=new Set(),treeContacts=0,groundContacts=0;
 for(let scenario=0;scenario<12;scenario++){
  const kind=scenario%4,p=fixture(kind),biomes=Array.from({length:128},(_,x)=>scenario<4?'PRAIRIE':biomeNames[[6,0,1,2,3,4,5,6][Math.floor(x/16)]]);p.biomeMap=biomes;p.biomeAt=x=>biomes[((Math.floor(x/16)%128)+128)%128];
  p.trees=[{x:600,kind:'roble',alto:72,ancho:45,variante:.27},{x:728,kind:'roble',alto:55,ancho:34,variante:.77},{x:1624,kind:'abeto',alto:80,ancho:50,variante:.12},{x:72,kind:scenario%2?'cristal':'cactus',alto:60,ancho:37,variante:.6}].map(t=>({...t,y:p.surfaceAt(t.x),talado:0,fase:2}));
  const groups=[40,100].map((tx,i)=>{const x=(tx+.5)*16,site={tx,x,y:p.surfaceAt(x),seed:(0x328942ab+scenario*731+i*239)>>>0,ground:Array.from({length:13},(_,j)=>p.surfaceAt(x+(j-6)*16))};return life.groupAt(p,site)}),all=groups.flatMap(g=>g.birds);
  traces.push(['C',kind,scenario,p.trees.length,groups.length].join(' '));traces.push(biomes.map(b=>biomeNames.indexOf(b)).join(' '));for(const t of p.trees)traces.push(treeLine(t));for(const g of groups){traces.push([g.site.tx,g.site.seed].join(' '));for(const b of g.birds)traces.push(bird(p,b));}
  for(let i=0;i<2400;i++){
   const stage=(i/160|0)%15,dt=[1/60,1/30,.05,.1][(i+scenario)%4],rain=[2,3,5,6,8,9,10,11,12,14].includes(stage),soon=stage===1||stage===7,wet=[0,.119999,.12,.120001,.229999,.23,.230001,.8][(i/27|0)%8];
   const e=stage===4||stage===6||stage===12?{x:all[0].x,y:all[0].y-5}:null,shipX=stage===10?all[0].x:stage===11?all[1].x:380,landed=stage!==13,hab=stage===14?{x:all[0].x}:null,s={ship:{x:shipX,state:landed?'landed':'flight'},hab};let events=[];
   if(i===550||i===900){const indices=i===900?p.trees.map((_,j)=>j):[all.find(b=>b.perch?.tree)?.perch.tree].filter(Boolean).map(t=>p.trees.indexOf(t));if(!indices.length)indices.push(0);for(const j of indices){p.trees[j].talado=1;events.push('cut '+j);}}
   if(i===1250){const x=(Math.floor(all[0].x/16)+.5)*16,t={x,y:p.surfaceAt(x),kind:'roble',alto:64,ancho:40,variante:.51,talado:0,fase:0};p.trees.push(t);events.push('add '+treeLine(t));}
   if(i===1300||i===1350){p.trees.at(-1).fase=i===1300?1:2;events.push('phase '+(p.trees.length-1)+' '+p.trees.at(-1).fase);}
   if(i===1750||i===2000){let x=i===1750?(all.find(b=>b.perch&&!b.perch.tree)?.perch.x??all[0].x):p.trees.at(-1).x;const col=((Math.floor(x/16)%128)+128)%128,h=Math.floor(p.surfaceAt(x)/16);for(let j=0;j<3;j++){const k=(h+j)*128+col;if(k<p.tiles.length&&p.tiles[k]!==9){p.mine(k);events.push('mine '+k);}}}
   traces.push(['S',dt,+soon,+rain,wet,+!!e,e?.x||0,e?.y||0,shipX,+landed,+!!hab,hab?.x||0,events.length].join(' '));traces.push(...events);
   for(const g of groups)for(const b of g.birds)route.sailStep(p,g,b,all,{soon,rain,wet},e,s,dt);
   for(const b of all){traces.push(bird(p,b));modes.add(b.mode);if(b.reason)reasons.add(b.reason);if(b.perch){if(b.perch.tree)treeContacts++;else groundContacts++;}}
   steps++;
  }traces.push('E');
 }
 gz('routes.gz',traces.join('\n')+'\n');
 let poses=[],rgba=[];for(const dir of [-1,1])for(const mode of ['planeo','descenso','posada','traslado'])for(const fold of [0,.1,.399999,.4,.400001,.8,1])for(let i=0;i<16;i++){
  const b={dir,mode,fold,clock:i*.37,phase:i*.23},c=createCanvas(96,64);art.velaria(c.getContext('2d'),b,48,48);rgba.push(Buffer.from(c.getContext('2d').getImageData(0,0,96,64).data));poses.push([dir,mode,fold,b.clock,b.phase].join(' '));
 }
 fs.writeFileSync(path.join(D,'art.txt'),poses.join('\n')+'\n');gz('rgba.gz',Buffer.concat(rgba));
 const report={crown_cases:crownCount,scenarios:12,steps,bird_snapshots:steps*4,poses:poses.length,pixels:poses.length*96*64,modes:[...modes].sort(),reasons:[...reasons].sort(),tree_contacts:treeContacts,ground_contacts:groundContacts,source_sha256:{},corpus_sha256:{},notes:'Original sail_route/crown/velaria. Full physical offscreen routes;2groups/4birds. Cut/plant/growth/mine/EVA/rain/base branches. No playable habitat or flight implied by optional fixture inputs. Original untouched; field_combat/night/livery stubs only as documented031.'};
 for(const f of ['game/sail_route.js','game/prairie_sites.js','game/prairie_art.js','game/prairie_life.js','game/land_flora.js'])report.source_sha256[f]=hash(fs.readFileSync(path.join(B,f)));
 for(const f of ['crowns.txt','routes.gz','art.txt','rgba.gz'])report.corpus_sha256[f]=hash(fs.readFileSync(path.join(D,f)));
 fs.writeFileSync(path.join(D,'report.json'),JSON.stringify(report,null,2)+'\n');console.log(JSON.stringify(report,null,2));
})().catch(e=>{console.error(e);process.exit(1)});

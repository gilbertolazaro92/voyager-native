// Original1.6.7 primary meadow territories, herd state transitions and tripod art. Build-time only.
const fs=require('fs'),path=require('path'),vm=require('vm'),zlib=require('zlib'),crypto=require('crypto'),{createCanvas}=require('@napi-rs/canvas');
const R=path.resolve(__dirname,'..'),B=path.join(R,'reference/original-1.6.7/src'),D=path.join(R,'reference/prairie-1.6.7');fs.mkdirSync(D,{recursive:true});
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
 const {Planet}=await get('game/world.js'),{Ship}=await get('game/ship.js'),siteApi=await get('game/prairie_sites.js'),life=await get('game/prairie_life.js'),herd=await get('game/meadow_herd.js'),art=await get('game/prairie_art.js');
 let siteLines=[],siteCases=0,siteCount=0,example=[];
 function siteTest(type,seed,widthTiles,baseWidth=widthTiles){
  const p=new Planet({seed,type,widthTiles,baseWidth}),ship=new Ship(p,p.spawnX+96),landing=ship.berth(ship.x),sites=siteApi.meadowSites(p,{kind:'planeta',type,widthTiles:p.widthTiles,baseWidth:p.baseWidth},landing);
  siteLines.push(['P',seed,type,p.widthTiles,p.heightTiles,p.baseWidth,p.spawnX,p.spawnY,landing,p.sterile?1:0,sites.length].join(' '));siteLines.push([...p.tiles].join(' '));siteLines.push([...p.surfaceY].join(' '));siteLines.push(p.heightMap.join(' '));siteLines.push(p.biomeMap.map(b=>biomeNames.indexOf(b)).join(' '));siteLines.push(p.trees.length);for(const t of p.trees)siteLines.push([t.x,t.y,t.kind,t.alto,t.ancho,t.variante].join(' '));
  for(const s of sites)siteLines.push([s.tx,s.x,s.y,s.rank,s.seed,...s.ground].join(' '));siteCases++;siteCount+=sites.length;if(type==='garden'&&widthTiles===256&&sites.length)example.push({seed,sites:sites.map(s=>s.tx)});

 }
 for(const type of ['normal','garden','desert','barren','scorched','frozen','regolith'])for(const seed of [0,1,12345,4294967295])for(const widthTiles of [256,512])siteTest(type,seed,widthTiles);
 for(let seed=2;seed<60;seed++)siteTest('garden',seed,256);
 for(const seed of [0,1,15,12345,4294967295])siteTest('garden',seed,704,320);
 gz('sites.gz',siteLines.join('\n')+'\n');
 const number=x=>Number.isFinite(x)?x:x===Infinity?1e100:x===-Infinity?-1e100:-999;
 const animal=a=>[a.side,+a.young,a.u,a.x,a.y,a.dir,a.phase,a.gait,a.lift,a.walk,+a.hidden,a.mode,a.task||'-',a.feed||0,a.bite||0,number(a.jawTime)].join(' ');
 let trace=[],scenarios=0,steps=0,modes=new Set(),tasks=new Set(),reasons=new Set();
 for(let scenario=0;scenario<12;scenario++){
  const kind=scenario%4,p=fixture(kind),tx=scenario<8?64:scenario%2?0:127,x=(tx+.5)*16,site={tx,x,y:p.surfaceAt(x),seed:(0xa3283157+scenario)>>>0,ground:Array.from({length:13},(_,j)=>p.surfaceAt(x+(j-6)*16))},g=life.groupAt(p,site);let calls=0;
  trace.push(['C',kind,tx,site.seed,g.clock].join(' '));for(const a of g.herd)trace.push(animal(a));
  for(let i=0;i<1600;i++){
   const dt=[1/60,1/30,.1,.05][(i+scenario)%4],stage=Math.floor(i/100)%16;
   const eye=stage<3||stage===9||stage===11||stage===12?null:{x:(site.x+[125,85,68,52,40,25,-30,-50,-90,150][(i/80|0)%10]+i%7*.23)%p.width,y:p.surfaceAt(site.x)-24},power=stage===6||stage===7?[.0399,.04,.040001,1][(i/10|0)%4]:0,gun=stage===8&&i%9<3;
   const w={rain:stage>=10&&stage<=12,wet:[0,.019999,.02,.14,.139999,.8][(i/55|0)%6]};
   const robots=stage===13||stage===14?[{x:(site.x+[-165,-95,95,165][(i/25|0)%4]+p.width)%p.width,y:site.y-22,hp:stage===13?10:0,state:i%17?'patrulla':'aviso',beam:i%23?0:1,id:'fixture/R'}]:[];
   let edits=[];if(i===600||i===1100)for(let off=-2;off<=2;off++){const col=((tx+off)%128+128)%128,h=Math.floor(p.surfaceAt((col+.5)*16)/16);for(let j=0;j<(scenario%3===0?4:1);j++){const k=(h+j)*128+col;if(k<p.tiles.length&&p.tiles[k]!==9){edits.push(k);p.mine(k);}}}
   const cut=stage===15;for(const pl of p.plants)pl.talado=+cut;
   trace.push(['S',dt,+!!eye,eye?.x||0,eye?.y||0,power,+gun,+w.rain,w.wet,+cut,robots.length,edits.length,...edits].join(' '));for(const r of robots)trace.push([r.x,r.y,r.hp,r.state,r.beam].join(' '));
   g.clock+=dt;herd.herdStep(p,g,w,eye,{player:{power},sia:{flash:gun?1:0},field:{robots}},dt);
   const h=g.pasture;if(i===0){const orig=h.rng;h.rng=()=>{calls++;return orig()};}
   const base=(site.seed^0x3219b8)>>>0,random=((base||1)+Math.imul(calls,0x6d2b79f5))>>>0;
   trace.push([g.clock,+g.close,+g.closed,random,h.wait,h.goal,+h.walking,h.deadline,h.scan,h.interest,h.fear,h.turn,h.recover,+h.here,number(h.separation),number(h.oldE),h.look||0,h.away||1,h.reason||'-',+!!h.sentinel,h.sentinel?.x||0,h.sentinel?.d||0,+!!h.sentinel?.alarmed].join(' '));for(const a of g.herd){trace.push(animal(a));modes.add(a.mode);tasks.add(a.task);}if(h.reason)reasons.add(h.reason);steps++;
  }trace.push('E');scenarios++;
 }
 gz('herd.gz',trace.join('\n')+'\n');
 let poses=[],rgba=[],frames=0;
 for(const kind of [0,1,2,3])for(const young of [false,true])for(const dir of [-1,1])for(let i=0;i<32;i++){
  const p=fixture(kind),a={side:young?0:dir,young,u:0,x:1032,y:p.surfaceAt(1032),dir,phase:i*.23,gait:i/32*Math.PI*4,walk:[0,.13999,.5,1][i%4],lift:[0,.018,.5,.98][i%4],feed:[0,.35,.350001,1][i%4],bite:[0,.5,.56,.560001,1][i%5],task:i%3===0?'mirar':'comer',mode:i%3===1?'corro':'pasto',hidden:i===31};
  const c=createCanvas(128,96);art.tripod(c.getContext('2d'),p,a,56,78);rgba.push(Buffer.from(c.getContext('2d').getImageData(0,0,128,96).data));poses.push([kind,animal(a)].join(' '));frames++;
 }
 fs.writeFileSync(path.join(D,'art.txt'),poses.join('\n')+'\n');gz('rgba.gz',Buffer.concat(rgba));
 let rays=[];for(let i=0;i<3000;i++){const p=fixture(i%4),x=(i%129)*16+(i%3?3.33:0),y=580+(i%13)*8,dx=i%5===0?0:(i%61-30)*4,dy=i%7===0?0:i%37-18,r=cache.get(path.join(B,'game/field_combat.js')).namespace.firstWall(p,x,y,dx,dy);rays.push([i%4,x,y,dx,dy,number(r)].join(' '));}gz('rays.gz',rays.join('\n')+'\n');
 const report={site_cases:siteCases,primary_territories:siteCount,scenarios,steps,pose_frames:frames,pose_pixels:frames*128*96,ray_cases:3000,modes:[...modes].sort(),tasks:[...tasks].sort(),reasons:[...reasons].sort(),garden_examples:example,source_sha256:{},corpus_sha256:{},notes:'Primary meadowSites and ground-herd branch only. Original firstWall extracted verbatim to avoid unrelated combat dependencies; night/livery stubbed. Original groupAt consumes all original phase draws, including unported birds. No pocket fallback or birds claimed.'};
 for(const f of ['game/prairie_sites.js','game/prairie_life.js','game/prairie_art.js','game/meadow_herd.js','game/field_combat.js','game/surface_extent.js','game/world.js','game/util.js','game/field_layout.js'])report.source_sha256[f]=hash(fs.readFileSync(path.join(B,f)));
 for(const f of ['sites.gz','herd.gz','art.txt','rgba.gz','rays.gz'])report.corpus_sha256[f]=hash(fs.readFileSync(path.join(D,f)));
 fs.writeFileSync(path.join(D,'report.json'),JSON.stringify(report,null,2)+'\n');console.log(JSON.stringify(report,null,2));
})().catch(e=>{console.error(e);process.exit(1)});

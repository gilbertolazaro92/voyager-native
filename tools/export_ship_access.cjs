// Development-only dry Ship access + Player stride oracle; original modules unmodified except explicit exports/constant adapter.
const fs=require('fs'),path=require('path'),vm=require('vm'),zlib=require('zlib'),crypto=require('crypto');const {createCanvas}=require('@napi-rs/canvas');
const R=path.resolve(__dirname,'..'),B=path.join(R,'reference/original-1.6.7/src/game'),D=path.join(R,'reference/ship-access-1.6.7');fs.mkdirSync(D,{recursive:true});
(async()=>{
 const context=vm.createContext({console,document:{createElement:()=>createCanvas(1,1)}}),cache=new Map();
 function load(file){file=path.resolve(file);if(cache.has(file))return cache.get(file);let src=fs.readFileSync(file,'utf8');if(file.endsWith('/night_watch.js'))src='export const FLOOD_RANGE=80;';if(file.endsWith('/alondra_model.js'))src+='\nexport {ramp};';const m=new vm.SourceTextModule(src,{context,identifier:file});cache.set(file,m);return m;}
 const shipMod=load(path.join(B,'ship.js'));await shipMod.link((s,r)=>load(path.resolve(path.dirname(r.identifier),s)));await shipMod.evaluate();const pm=load(path.join(B,'player.js'));await pm.link((s,r)=>load(path.resolve(path.dirname(r.identifier),s)));await pm.evaluate();
 const {Ship}=shipMod.namespace,{Player}=pm.namespace,{ramp}=cache.get(path.join(B,'alondra_model.js')).namespace;
 const sk=['x','y','clock','elapsed','fuel','ramp','hatch','pilot','stuck','lastDelta'],pk=['x','y','vx','vy','jetFuel','phase','t','prep','buffer','power','walk','air','fly','crouch','land','impact','facing','jetLatch','onGround','evaScale','fallStartY'];
 function world(kind,cols){const rows=80,h=Array.from({length:cols},(_,x)=>kind===1?45-(x%32>=16?1:0):kind===2?45-(x%32>=16?8:0):kind===3?45+(x%32>=16?8:0):kind===4?45+Math.floor(x/4)%6:45);let tiles=new Uint8Array(cols*rows);for(let y=0;y<rows;y++)for(let x=0;x<cols;x++)if(y>=h[x])tiles[y*cols+x]=y===rows-1?9:1;const p={seed:12345,widthTiles:cols,heightTiles:rows,width:cols*16,height:rows*16,trees:[],ruins:[],tiles};p.tileAt=(x,y)=>y<0?0:y>=rows?9:tiles[y*cols+((x%cols)+cols)%cols];p.surfaceAt=x=>h[((Math.floor(x/16)%cols)+cols)%cols]*16;return p;}
 let lines=[],steps=0,phases=new Set(),successes={},cases=96;
 for(let c=0;c<cases;c++){
  const kind=c%5,cols=[32,64,256][c%3],p=world(kind,cols),x=[8,p.width-9,p.width/2+3.25][Math.floor(c/3)%3],s=new Ship(p,x),a=new Player(p,x,s.y);a.putOnSurface(s.doorFoot+[0,-25,25,-70,40,100][Math.floor(c/7)%6]);a.jetFuel=c%3===0?23:100;s.fuel=17;
  const dt=[1/60,1/30,.01,.05,.1][Math.floor(c/5)%5];
  lines.push(['CASE',cols,80,kind,x,dt,a.x,a.y,a.jetFuel].join(' '));let exited=false;
  for(let i=0;i<960;i++){
   let cmd=i===0?1:s.seated&&s.elapsed>.35?1:0;
   if(c%4===0&&i===6)cmd=1;if(c%4===0&&i===24)cmd=2;
   if(c%7===0&&i%113===70)cmd=3;if(c%9===0&&i%89===40)cmd=4;
   if(s.free&&i>200&&!exited){cmd=2;exited=true;}
   let ret=cmd===1?s.context(a):cmd===2?s.board(a):cmd===3?s.cancel():cmd===4?s.exit():false;
   if(ret)successes[cmd]=(successes[cmd]||0)+1;
   // Matches scene's non-free service order; outside suit physics is intentionally not exercised here.
   a.service(dt);s.update(dt,a,{x:0,y:0});phases.add(s.phase);
   lines.push([cmd,+!!ret,...sk.map(k=>s[k]),s.phase,+s.free,+s.seated,+s.visibleEVA,+s.aboard,...pk.map(k=>typeof a[k]==='boolean'?+a[k]:a[k])].join(' '));steps++;
  }
 }
 fs.writeFileSync(path.join(D,'motion.gz'),zlib.gzipSync(lines.join('\n')+'\n',{level:9}));
 let arts=[],rgba=[];for(let c=0;c<8;c++){
  const p=world(c%5,64),s=new Ship(p,512+c*2.25),deck=s.deck();
  for(const r of [0,.014999,.015,.1,.18,.36,.519999,.52,.520001,.579999,.58,.580001,.7,.82,.97,1])for(const has of [0,1]){
   arts.push([r,has,...deck.flat()].join(' '));for(const scale of [1,.8]){const cv=createCanvas(256,256),k=cv.getContext('2d');k.translate(140,120);k.scale(scale,scale);ramp(k,r,has?deck:null);rgba.push(Buffer.from(k.getImageData(0,0,256,256).data));}
  }
 }
 fs.writeFileSync(path.join(D,'ramp.txt'),arts.join('\n')+'\n');fs.writeFileSync(path.join(D,'ramp-rgba.gz'),zlib.gzipSync(Buffer.concat(rgba),{level:9}));
 const report={cases,steps,phases:[...phases],successful_commands:successes,ship_fields:sk,passenger_fields:pk,art_cases:arts.length,art_scales:[1,.8],art_canvas:[256,256],art_origin:[140,120],sources:{},hashes:{},adapters:['night_watch constant FLOOD_RANGE80','alondra_model appended ramp export','synthetic dry terrain and explicit Player.service before Ship.update; no survival/FX comparisons'],normal_game_access_connected:false};
 for(const f of ['ship.js','player.js','actor_terrain.js','alondra_model.js','util.js'])report.sources[f]=crypto.createHash('sha256').update(fs.readFileSync(path.join(B,f))).digest('hex');for(const f of ['motion.gz','ramp.txt','ramp-rgba.gz'])report.hashes[f]=crypto.createHash('sha256').update(fs.readFileSync(path.join(D,f))).digest('hex');fs.writeFileSync(path.join(D,'report.json'),JSON.stringify(report,null,2)+'\n');console.log(JSON.stringify(report,null,2));
})().catch(e=>{console.error(e);process.exit(1)});

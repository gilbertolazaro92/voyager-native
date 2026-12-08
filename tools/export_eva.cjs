// Development-only 1.6.7 oracle: execute unmodified Player and SpriteEVA, no JS at runtime.
const fs=require('fs'),path=require('path'),vm=require('vm'),zlib=require('zlib'),crypto=require('crypto');
const {createCanvas}=require('@napi-rs/canvas');
const R=path.resolve(__dirname,'..'),B=path.join(R,'reference/original-1.6.7/src/game'),D=path.join(R,'reference/eva-1.6.7');fs.mkdirSync(D,{recursive:true});
const context=vm.createContext({console,document:{createElement(){return createCanvas(1,1)}}}),cache=new Map();
function load(p){p=path.resolve(p);if(cache.has(p))return cache.get(p);const m=new vm.SourceTextModule(fs.readFileSync(p,'utf8'),{context,identifier:p});cache.set(p,m);return m;}
(async()=>{
 const m=load(path.join(B,'player.js'));await m.link((s,r)=>load(path.resolve(path.dirname(r.identifier),s)));await m.evaluate();
 const {Player}=m.namespace,{SpriteEVA}=cache.get(path.join(B,'eva_model.js')).namespace,{Planet}=cache.get(path.join(B,'world.js')).namespace;
 const keys=['x','y','vx','vy','jetFuel','phase','t','prep','buffer','power','walk','air','fly','crouch','land','impact','facing','jetLatch','onGround'];
 let art=[],pixels=[],n=0;
 function image(o){
  const c=createCanvas(88,100),ctx=c.getContext('2d');SpriteEVA.draw(ctx,42,73,{...o,scale:1});pixels.push(Buffer.from(ctx.getImageData(0,0,88,100).data));
  const mini=createCanvas(70,80),mc=mini.getContext('2d');SpriteEVA.draw(mc,Math.round(42*.8),Math.round(73*.8),{...o,scale:.8});pixels.push(Buffer.from(mc.getImageData(0,0,70,80).data));
  const g=SpriteEVA.grip(-12.25,127.625,{...o,scale:.8}),l=SpriteEVA.lens(-12.25,127.625,{...o,scale:.8});
  art.push([o.time,o.phase,o.walk,o.air,o.fly,o.thrust,o.crouch,o.rise,o.direction,o.lamp==null?-1:+o.lamp,o.tool==null?-1:o.tool,g.x,g.y,l.x,l.y].join(' '));n++;
 }
 for(let direction of [-1,1])for(let state=0;state<8;state++)for(let frame=0;frame<16;frame++){
  let time=frame/7.3+state*.157,phase=frame/16*Math.PI*2;
  const poses=[{},{walk:1},{air:1,rise:1},{air:1,rise:-1},{fly:1,air:1,thrust:1},{crouch:1},{walk:.37,air:.42,fly:.19,thrust:.3,crouch:.53,rise:-.4},{walk:.9,air:.11,fly:.67,thrust:.51,crouch:.27,rise:.61}];
  image({time,phase,walk:0,air:0,fly:0,thrust:0,crouch:0,rise:0,...poses[state],direction,lamp:frame%3==0?null:frame%3===1,tool:frame%4==0?null:frame%4/3});
 }
 // Visor-glint wrap boundaries, long clocks and large/negative phase; no new art formulas.
 for(let direction of [-1,1])for(let time of [4.07,4.08,4.31,4.549999,4.55,5.2,13.37,120.125])for(let k=0;k<4;k++)
  image({time,phase:[-.3,100000.125,Math.PI/2,0][k],walk:k*.29,air:.11,fly:.31,thrust:k/3,crouch:.37,rise:.24,direction,lamp:k%3==0?null:k%3===1,tool:k===0?null:k/3});
 fs.writeFileSync(path.join(D,'art.txt'),art.join('\n')+'\n');fs.writeFileSync(path.join(D,'rgba.gz'),zlib.gzipSync(Buffer.concat(pixels),{level:9}));
 // Real planets and synthetic solid geometry; no water/lava/ice sheets, actorFX or survival oracle.
 function fixture(kind,width){let rows=64,tiles=new Uint8Array(width*rows);for(let y=0;y<rows;y++)for(let x=0;x<width;x++){
  let ground=kind==='steps'?44-(x%20>=10?1:0):kind==='wall'?44-(x%30>=15?5:0):kind==='pit'?44+(x%32>=16?12:0):44;
  if(y>=ground||y===rows-1||kind==='ceiling'&&y===39&&x%32>=12)tiles[y*width+x]=y===rows-1?9:1;
 }
 const p={seed:12345,widthTiles:width,heightTiles:rows,width:width*16,height:rows*16,tiles,spawnX:width*8,spawnY:704};
 p.tileAt=(x,y)=>y<0?0:y>=rows?9:tiles[y*width+((x%width)+width)%width];p.surfaceAt=x=>{let col=((Math.floor(x/16)%width)+width)%width;for(let y=0;y<rows;y++)if(tiles[y*width+col])return y*16;return rows*16};return p;
 }
 let motions=[],scenarios=0,total=0,landings=0,latches=0;
 const worlds=[['flat16',fixture('flat',16)],['flat320',fixture('flat',320)],['flat704',fixture('flat',704)],['steps',fixture('steps',128)],['wall',fixture('wall',128)],['pit',fixture('pit',128)],['ceiling',fixture('ceiling',128)],['planet0',new Planet({seed:0})],['planet12345',new Planet({seed:12345})],['planetmax',new Planet({seed:4294967295})]];
 function worldFile(name,p){let h=Buffer.alloc(32);h.write('VYW1');[p.seed,p.widthTiles,p.heightTiles].forEach((v,i)=>h.writeUInt32LE(v,4+4*i));h.writeDoubleLE(p.spawnX,16);h.writeDoubleLE(p.spawnY,24);let surface=Buffer.alloc(p.widthTiles*4);for(let x=0;x<p.widthTiles;x++)surface.writeFloatLE(p.surfaceAt((x+.5)*16),x*4);fs.writeFileSync(path.join(D,name+'.bin'),Buffer.concat([h,Buffer.from(p.tiles),surface]));}
 for(let [name,p] of worlds){worldFile(name,p);for(let mode=0;mode<3;mode++){
  const a=new Player(p,0,0);a.putOnSurface(mode==0?8:mode==1?p.width-10:p.spawnX-150);
  // Keep original physical methods unchanged. Exclude random dust/trails from this numeric corpus.
  a.fx={step(){},dust(){},jet(){}};a.trail={step(){},stamp(){}};
  if(mode==2){a.y=Math.max(a.h+1,a.y-160);a.onGround=false;a.fallStartY=a.y;a.jetFuel=.1;}
  const initial=keys.map(k=>+a[k]);let steps=mode==1?1000:600;
  motions.push([name,mode,steps,...initial].join(' '));
  for(let i=0;i<steps;i++){
   const dt=[1/60,1/120,1/30][mode],drive=mode==0?(i<180?1:i<330?-1:i<430?.25:0):mode==1?1:(i%180<90?-.6:.6),jump=mode==0?[70,130,135,350,470].includes(i):i%199===0;
   const thrust=mode==0?(i>=190&&i<260?1:0):mode==1?(i<800?1:i<820?0:i<900?.35:0):(i<80?1:i<200?0:i<240?.27:0);
   let old=a.onGround;a.service(dt);a.stride(dt,drive,jump,thrust);if(!old&&a.onGround)landings++;if(a.jetLatch)latches++;
   motions.push([dt,drive,+jump,thrust,...keys.map(k=>+a[k])].join(' '));total++;
  }scenarios++;
 }}
 fs.writeFileSync(path.join(D,'motion.txt.gz'),zlib.gzipSync(motions.join('\n')+'\n',{level:9}));
 let report={source:'Unmodified original1.6.7 Player.service/stride, actor_terrain and SpriteEVA.draw/grip/lens',art_poses:n,RGBA_pixels:n*(88*100+70*80),motion_scenarios:scenarios,motion_steps:total,landing_contacts:landings,latched_steps:latches,motion_keys:keys,scope:'Dry base suit; no wet/ice/upgrades/damage/actorFX proof. Original survival may update but is not compared or claimed. Default livery only; tool grip pose is tested, no playable SUA implied.',files:{}};
 for(let f of fs.readdirSync(D).sort())if(f!=='report.json')report.files[f]=crypto.createHash('sha256').update(fs.readFileSync(path.join(D,f))).digest('hex');fs.writeFileSync(path.join(D,'report.json'),JSON.stringify(report,null,2)+'\n');console.log(JSON.stringify(report,null,2));
})().catch(e=>{console.error(e);process.exit(1)});

// Build-time only. Executes original modules, never shipped as a runtime.
const fs=require('fs'),path=require('path'),vm=require('vm');
const {createCanvas,Image}=require('@napi-rs/canvas');
const root=path.resolve(process.argv[2]||path.join(__dirname,'../reference/original-1.6.7'));
const out=path.resolve(__dirname,'../reference');fs.mkdirSync(out,{recursive:true});
const context=vm.createContext({console,Image,document:{createElement(type){if(type!=='canvas')throw Error(type);return createCanvas(1,1);}}});
const cache=new Map();
async function load(file){file=path.resolve(file);if(cache.has(file))return cache.get(file);const mod=new vm.SourceTextModule(fs.readFileSync(file,'utf8'),{context,identifier:file});cache.set(file,mod);await mod.link((spec,ref)=>load(path.resolve(path.dirname(ref.identifier),spec)));return mod;}
(async()=>{
 const modules={};for(const name of ['game/world','game/util','game/eva_model','game/alondra_model','core/effects','game/actor_terrain','game/player']){const m=await load(path.join(root,'src',name+'.js'));await m.evaluate();modules[name]=m.namespace;}
 const {Planet}=modules['game/world'];const p=new Planet({seed:12345,widthTiles:256});
 const header=Buffer.alloc(32);header.write('VYW1');[p.seed,p.widthTiles,p.heightTiles].forEach((v,i)=>header.writeUInt32LE(v,4+4*i));header.writeDoubleLE(p.spawnX,16);header.writeDoubleLE(p.spawnY,24);
 const heights=Buffer.alloc(p.widthTiles*4);p.surfaceY.forEach((v,i)=>heights.writeFloatLE(v,i*4));
 fs.writeFileSync(path.join(out,'world.bin'),Buffer.concat([header,Buffer.from(p.tiles),heights]));
 fs.writeFileSync(path.join(out,'world.json'),JSON.stringify({seed:p.seed,name:p.name,width:p.widthTiles,height:p.heightTiles,spawnX:p.spawnX,spawnY:p.spawnY,biomes:p.biomeMap,trees:p.trees,plants:p.plants},null,2));
 const assetsDir=path.resolve(__dirname,'../assets');fs.mkdirSync(assetsDir,{recursive:true});
 const frames=[];const {SpriteEVA}=modules['game/eva_model'];
 for(const [state,count] of [['idle',8],['walk',16],['jet',4],['air',4]])for(let i=0;i<count;i++){
  const c=createCanvas(88,100),ctx=c.getContext('2d');ctx.imageSmoothingEnabled=false;
  SpriteEVA.draw(ctx,42,73,{time:i/count*2,phase:i/count*Math.PI*2,walk:state==='walk'?1:0,fly:state==='jet'?1:0,air:state==='air'?1:0,thrust:state==='jet'?1:0,scale:1,direction:1});
  const name=`eva_${state}_${i}`;fs.writeFileSync(path.join(out,name+'.png'),c.toBuffer('image/png'));frames.push(name);
 }
 const ship=createCanvas(300,210);modules['game/alondra_model'].NaveAlondra.draw(ship.getContext('2d'),140,145,{time:0,gear:1,scale:1});fs.writeFileSync(path.join(out,'alondra.png'),ship.toBuffer('image/png'));frames.push('alondra');
 fs.writeFileSync(path.join(out,'frames.json'),JSON.stringify(frames));
 const presets=modules['core/effects'].GRAPHICS_PRESETS;
 fs.writeFileSync(path.join(out,'presets.json'),JSON.stringify(presets,null,2));
 // Golden vectors for native deterministic utilities and collision sweep.
 const u=modules['game/util'], rows=[];
 for(const seed of [0,1,12345,4294967295]){const rng=u.makeRng(seed);for(let i=0;i<12;i++)rows.push(`rng ${seed} ${i} ${rng().toPrecision(17)}`);}
 for(const [x,y,s] of [[0,0,1],[1,-2,12345],[255,231,4294967295],[-33,421,876]]){
  rows.push(`hash ${x} ${y} ${s} ${u.hash2(x,y,s).toPrecision(17)}`);
  rows.push(`noise ${x/7} ${y/7} ${s} ${u.valueNoise2(x/7,y/7,s).toPrecision(17)}`);
 }
 fs.writeFileSync(path.join(out,'golden.txt'),rows.join('\n')+'\n');
 const actor={planet:p,x:p.spawnX,y:p.spawnY,w:16,h:49.6,vx:45,vy:0,onGround:true};
 const motion=[];for(let i=0;i<120;i++){actor.vy=Math.min(160,actor.vy+106.16832/60);modules['game/actor_terrain'].moveSuit(actor,1/60);motion.push([actor.x,actor.y,actor.vx,actor.vy,actor.onGround?1:0].join(' '));}
 fs.writeFileSync(path.join(out,'collision.txt'),motion.join('\n')+'\n');
 const originalPlayer=new modules['game/player'].Player(p,p.spawnX-150,p.spawnY);originalPlayer.putOnSurface(p.spawnX-150);
 const playerTrace=[];
 for(let i=0;i<360;i++){
  const drive=i<120?1:i<180?-1:0,thrust=i>=180&&i<210?1:0,jump=i===280;
  originalPlayer.stride(1/60,drive,jump,thrust);
  playerTrace.push([originalPlayer.x,originalPlayer.y,originalPlayer.vx,originalPlayer.vy,originalPlayer.jetFuel,originalPlayer.onGround?1:0].join(' '));
 }
 fs.writeFileSync(path.join(out,'player.txt'),playerTrace.join('\n')+'\n');
 const original=path.join(out,'original-1.6.7');
 for(const file of cache.keys()){const dst=path.join(original,path.relative(root,file));fs.mkdirSync(path.dirname(dst),{recursive:true});if(file!==dst)fs.copyFileSync(file,dst);}
 for(const file of ['art.py','font.py','font_extra.py','assets/logo.png','assets/icon.png']){const dst=path.join(original,file);fs.mkdirSync(path.dirname(dst),{recursive:true});fs.copyFileSync(path.join(root,file),dst);}
 console.log(`Exported original planet ${p.name}, ${frames.length} actor images, presets and reference vectors.`);
})().catch(e=>{console.error(e);process.exit(1)});

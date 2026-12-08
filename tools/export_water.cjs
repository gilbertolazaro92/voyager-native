// Build-time only, original modules unchanged on disk. Appended export exposes warm naturalPools.
const fs=require('fs'),path=require('path'),vm=require('vm'),crypto=require('crypto'),zlib=require('zlib');
const {createCanvas}=require('@napi-rs/canvas');
const R=path.resolve(__dirname,'..'),B=path.join(R,'reference/original-1.6.7/src/game'),D=path.join(R,'reference/water-1.6.7');fs.mkdirSync(D,{recursive:true});
const context=vm.createContext({console,document:{createElement(){return createCanvas(1,1)}}}),cache=new Map();
function load(p){p=path.resolve(p);if(cache.has(p))return cache.get(p);let s=fs.readFileSync(p,'utf8');if(p.endsWith('/water_field.js'))s+='\nexport {naturalPools};\n';const m=new vm.SourceTextModule(s,{context,identifier:p});cache.set(p,m);return m;}
(async()=>{
for(const name of ['player.js','water_field.js','water_art.js']){const m=load(path.join(B,name));if(m.status==='unlinked')await m.link((s,r)=>load(path.resolve(path.dirname(r.identifier),s)));if(m.status!=='evaluated')await m.evaluate();}
const mod=n=>cache.get(path.join(B,n+'.js')).namespace,{Player}=mod('player'),{WaterFlow}=mod('water_flow'),{Planet}=mod('world'),{SpriteEVA}=mod('eva_model'),{readMedium}=mod('liquid_suit');
function cells(f){return [...f.cells].sort((a,b)=>a[0]-b[0]).flat();}
function state(f){return [f.phase,f.cells.size,f.active.size,...cells(f),...f.active].join(' ');}
function fixture(kind){let width=64,rows=64,tiles=new Uint8Array(width*rows);for(let y=0;y<rows;y++)for(let x=0;x<width;x++){
 let ground=44;if(kind==='bank'&&x>=32)ground=40;if(y>=ground||y===63)tiles[y*width+x]=y===63?9:1;
 if(kind==='roof'&&y===36&&x>=32)tiles[y*width+x]=1;
 }const p={seed:12345,widthTiles:width,heightTiles:rows,width:width*16,height:rows*16,tiles,spawnX:400,spawnY:704};
 p.tileAt=(x,y)=>y<0?0:y>=rows?9:tiles[y*width+((x%width)+width)%width];p.surfaceAt=x=>{let col=((Math.floor(x/16)%width)+width)%width;for(let y=0;y<rows;y++)if(tiles[y*width+col])return y*16;return rows*16};return p;
}
function worldFile(name,p){let h=Buffer.alloc(32);h.write('VYW1');[p.seed,p.widthTiles,p.heightTiles].forEach((v,i)=>h.writeUInt32LE(v,4+4*i));h.writeDoubleLE(p.spawnX,16);h.writeDoubleLE(p.spawnY,24);let surface=Buffer.alloc(p.widthTiles*4);for(let x=0;x<p.widthTiles;x++)surface.writeFloatLE(p.surfaceAt((x+.5)*16),x*4);fs.writeFileSync(path.join(D,name+'.bin'),Buffer.concat([h,Buffer.from(p.tiles),surface]));}
let flow=[],flowSteps=0;
for(let scenario=0;scenario<12;++scenario){let p=fixture('flat'),f=new WaterFlow(p);worldFile('flow'+scenario,p);
 for(let j=0;j<20;++j){let k=(10+(j*7+scenario)%25)*64+(j*13+scenario)%64;f.put(k,1+(j*3+scenario)%16);f.wake(k);}
 flow.push(['F',scenario,500,...state(f).split(' ')].join(' '));
 for(let i=0;i<500;++i){let open=-1;if(i===110||i===250){open=44*64+(scenario*7+i)%64;p.tiles[open]=0;f.opened(open);}const cap=[48,24,0,1][scenario%4],n=f.step(cap);flow.push([open,n,state(f)].join(' '));flowSteps++;}
}
fs.writeFileSync(path.join(D,'flow.txt.gz'),zlib.gzipSync(flow.join('\n')+'\n',{level:9}));
let pools=[],poolWorlds=0,poolCells=0;
for(let seed of [0,1,27,12345,2147483648,4294967295])for(let [width,base]of [[64,64],[256,256],[320,256],[704,320]])for(let shores of [false,true])for(let exclusion of [false,true]){
 const p=new Planet({seed,type:'garden',widthTiles:width,baseWidth:base}),shipX=p.spawnX+96,doorFoot=shipX+120;
 const s={planet:p,cuerpo:{type:'garden',kind:'planeta',seed,widthTiles:width,baseWidth:base},ship:{x:shipX,berth:()=>shipX,doorFoot},ruins:[],veins:[],heatVeins:[],fauna:{groups:exclusion?[{site:{x:8}}]:[]}};
 const f=mod('water_field').naturalPools(s,false,false,null,shores)||new WaterFlow(p);pools.push(['P',seed,width,base,+shores,+exclusion,shipX,doorFoot,state(f)].join(' '));poolWorlds++;poolCells+=f.cells.size;
}
fs.writeFileSync(path.join(D,'pools.txt'),pools.join('\n')+'\n');
const keys=['x','y','vx','vy','jetFuel','phase','t','prep','buffer','power','walk','air','fly','crouch','land','impact','facing','jetLatch','onGround','stroke','swimCarry','swimGuard'];
let motions=[],motionSteps=0;
for(let scenario=0;scenario<8;++scenario){const p=fixture(scenario===3?'bank':scenario===4?'roof':'flat');worldFile('motion'+scenario,p);let f=p.water=new WaterFlow(p);
 for(let y=40;y<44;y++)for(let x=0;x<(scenario===3||scenario===4?32:64);x++)f.put(y*64+x,scenario===1&&y===40?1:16);
 if(scenario===7){f.cells.clear();f.rows.fill(0);}
 const a=new Player(p,400,704);a.fx={step(){},dust(){},jet(){}};a.trail={step(){},stamp(){}};a.onGround=true;a.fallStartY=a.y;
 if(scenario===2){a.y=640+12;a.swimCarry=true;a.onGround=false;}
 if(scenario===3||scenario===4){a.x=495;a.y=652;a.onGround=false;a.swimCarry=true;}
 if(scenario===5)a.x=1020;if(scenario===6){a.y=630;a.onGround=false;}
 motions.push(['M',scenario,900,...keys.map(k=>+a[k]),state(f)].join(' '));
 for(let i=0;i<900;++i){let dt=[1/60,1/120,1/30][scenario%3],drive=i<400?1:i<700?-1:0,axis=i<330?-1:i<550?1:i<650?-.6:0,thrust=axis<0?-axis:0,jump=i%153===0;
 const m=readMedium(a);a.service(dt);a.stride(dt,drive,jump,thrust,null,axis);
 motions.push([dt,drive,+jump,thrust,axis,m.fill,m.depth,+m.deep,...keys.map(k=>+a[k])].join(' '));motionSteps++;}
}
fs.writeFileSync(path.join(D,'motion.txt.gz'),zlib.gzipSync(motions.join('\n')+'\n',{level:9}));
let art=[];for(let direction of [-1,1])for(let stroke=0;stroke<6.28;stroke+=.23){let o={time:stroke*1.5,swim:true,stroke,direction,scale:.8},g=SpriteEVA.grip(0,0,o),l=SpriteEVA.lens(0,0,o);art.push([direction,stroke,g.x,g.y,l.x,l.y].join(' '));}
fs.writeFileSync(path.join(D,'joints.txt'),art.join('\n')+'\n');
let report={flowSteps,poolWorlds,poolCells,motionSteps,artPoses:art.length,keys,scope:'Warm naturalPools only. Original modules unchanged on disk; in-memory export of private naturalPools. No cold/lava/damage oracle claim. Canvas rotation raster native adaptation, shared joints/grip/lens numerically checked.',files:{}};
for(const f of fs.readdirSync(D).sort())if(f!=='manifest.json')report.files[f]=crypto.createHash('sha256').update(fs.readFileSync(path.join(D,f))).digest('hex');fs.writeFileSync(path.join(D,'manifest.json'),JSON.stringify(report,null,2)+'\n');console.log(report);
})().catch(e=>{console.error(e);process.exit(1)});

// Development-only oracle: original1.6.7 placement, survival, visibility and raster art.
// Only unrelated night clock/livery/audio are stubbed; original World and hash are used.
const fs=require('fs'),path=require('path'),vm=require('vm'),zlib=require('zlib'),crypto=require('crypto'),{createCanvas}=require('@napi-rs/canvas');
const R=path.resolve(__dirname,'..'),B=path.join(R,'reference/original-1.6.7/src'),D=path.join(R,'reference/relief-1.6.7');fs.mkdirSync(D,{recursive:true});
const ctx=vm.createContext({console,document:{createElement(){return createCanvas(1,1)}}}),cache=new Map();
function stub(o){return new vm.SyntheticModule(Object.keys(o),function(){for(const[k,v]of Object.entries(o))this.setExport(k,v)},{context:ctx});}
function load(p){p=path.resolve(p);if(cache.has(p))return cache.get(p);let m;
 if(p.endsWith('/night_watch.js'))m=stub({nightSurface:()=>false});
 else if(p.endsWith('/pilot_livery.js'))m=stub({paintBand(){}});
 else if(p.endsWith('/sound_events.js'))m=stub({nearSound(){}});
 else {let s=fs.readFileSync(p,'utf8');if(p.endsWith('/cave_relief_art.js'))s+='\nexport {tileSheet};';m=new vm.SourceTextModule(s,{context:ctx,identifier:p});}
 cache.set(p,m);return m;
}
async function get(file){const m=load(path.join(B,file));if(m.status==='unlinked')await m.link((s,r)=>load(path.resolve(path.dirname(r.identifier),s)));if(m.status!=='evaluated')await m.evaluate();return m.namespace;}
const hash=b=>crypto.createHash('sha256').update(b).digest('hex');
(async()=>{
 const rel=await get('game/cave_relief.js'),art=await get('game/cave_relief_art.js'),{Planet}=await get('game/world.js');
 const skins=['blades','teeth','rime','basalt','sandfold','schist'],biomes=['TEMPLATE','DESERT','TUNDRA','VOLCANIC','CRYSTAL','BARREN','PRAIRIE','HOT_WASTE','ICE_WASTE','REGOLITH'];
 const atlas=Buffer.alloc(512*512*4);let pixels=0;
 for(let k=0;k<6;k++)for(let f=0;f<5;f++)for(let v=0;v<8;v++)for(let pair of [false,true]){
  const q={k:skins[k],f,v,pair},im=art.tileSheet(q);im.__key=(k*5+f)*8+v;im.__pair=pair;
  const data=im.getContext('2d').getImageData(0,0,im.width,im.height).data;
  for(let part=0;part<=(pair?1:0);part++){
   const slot=im.__key*3+(pair?part+1:0),sx=f===2||f===3?0:part*16,sy=f===2||f===3?part*16:0;
   for(let y=0;y<16;y++)for(let x=0;x<16;x++){
    const i=((sy+y)*im.width+sx+x)*4,j=((Math.floor(slot/32)*16+y)*512+slot%32*16+x)*4;
    atlas.set(data.subarray(i,i+4),j);pixels++;
   }
  }
 }
 const packed=zlib.gzipSync(atlas,{level:9});fs.writeFileSync(path.join(R,'assets/relief.rgba.gz'),packed);
 fs.writeFileSync(path.join(D,'atlas.gz'),packed);
 let trace=[],worlds=0,anchors=0,queries=0,parts=0,policy=[];
 function test(p){
  const raw=rel.reliefSource(p,null,false),field=rel.layRelief(p,raw,null);p.relief=field;
  trace.push(['W',p.seed,p.widthTiles,p.heightTiles,field.count].join(' '));trace.push([...p.tiles].join(' '));trace.push([...p.crustY].join(' '));trace.push(p.biomeMap.map(b=>biomes.indexOf(b)).join(' '));
  const qs=field.cols.flat();anchors+=qs.length;
  for(const q of qs)trace.push([q.x,q.y,q.f,skins.indexOf(q.k),q.v,q.mat,+q.pair].join(' '));
  // Current-map edits only: no regeneration and no reorientation to the drill.
  const edit=[];for(let i=0;i<p.tiles.length;i++)if(p.tiles[i]&&p.tiles[i]!==9&&(i*17+worlds)%23===0){p.tiles[i]=0;edit.push(i);}
  trace.push(['M',edit.length,...edit].join(' '));
  for(const q of qs)trace.push([+rel.reliefAlive(p,q),+rel.reliefAlive(p,q,1)].join(' '));
  for(let i=0;i<Math.min(24,Math.max(1,qs.length));i++)for(const lamp of [false,true]){
   const q=qs[i*13%Math.max(1,qs.length)]||{x:0,y:10},eye={x:(q.x+.5)*16,y:(q.y+.5)*16,lamp,dir:i%2?1:-1},w=[320,480,640][i%3],h=w*9/16,cx=eye.x-w/2+(i%4-.5)*21.1,cy=eye.y-h/2+13.3,rects=[];
   const c={globalAlpha:1,stack:[],save(){this.stack.push(this.globalAlpha)},restore(){this.globalAlpha=this.stack.pop()},drawImage(im,sx,sy,sw,sh,x,y,dw,dh){rects.push([im.__key*3+(im.__pair?1+(im.height>16?sy:sx)/16:0),x,y,this.globalAlpha]);}};
   const n=art.drawRelief(c,p,cx,cy,w,h,eye);if(n!==rects.length)throw Error('recording mismatch');
   trace.push(['Q',+lamp,eye.x,eye.y,eye.dir,cx,cy,w,h,n].join(' '));for(const r of rects)trace.push(r.join(' '));queries++;parts+=n;
  }
  trace.push('E');worlds++;
 }
 for(const type of ['normal','desert','barren','garden','scorched','frozen','regolith'])for(const seed of [0,1,12345,4294967295])test(new Planet({seed,type,widthTiles:128}));
 for(const width of [1,2,7,16,32,65]){
  const height=32,raw=new Uint8Array(width*height);for(let y=0;y<height;y++)for(let x=0;x<width;x++)raw[y*width+x]=y<5?0:y===31?9:y>7&&y<25&&(x*7+y*11)%17>3?0:(x+y)%16+1;
  const p={seed:2147483648+width,widthTiles:width,heightTiles:height,width:width*16,tiles:raw,crustY:Array(width).fill(5*16),biomeMap:Array.from({length:width},(_,x)=>biomes[x%10]),rotos:new Set(),tileAt(x,y){return y<0?0:y>=height?9:this.tiles[y*width+((x%width)+width)%width]}};test(p);
 }
 // Historical source admission and exact own-stamp requirements, including mined maps.
 const p=new Planet({seed:12345,widthTiles:32});
 for(const mined of [false,true])for(const historical of [false,true])for(const own of [null,{}, {relief:{v:1,seed:p.seed,w:p.widthTiles,h:p.heightTiles}},{relief:{v:1,seed:p.seed+1,w:p.widthTiles,h:p.heightTiles}}]){
  p.rotos.clear();if(mined)p.rotos.add(1);policy.push([+mined,+historical,own===null?0:own.relief?own.relief.seed===p.seed?2:3:1,+!!rel.reliefSource(p,own,historical)].join(' '));
 }
 fs.writeFileSync(path.join(D,'trace.gz'),zlib.gzipSync(trace.join('\n')+'\n',{level:9}));fs.writeFileSync(path.join(D,'policy.txt'),policy.join('\n')+'\n');
 const report={worlds,anchors,queries,visible_parts:parts,atlas_sheets:480,atlas_parts:720,atlas_pixels:pixels,atlas_storage_bytes:atlas.length,source_sha256:{},corpus_sha256:{},notes:'Original map/relief/hash/visibility/drawing code. Only export of private tileSheet added for capture. No grotto lip or dome structure in native map yet. Oracle worlds generated separately from native.'};
 for(const file of ['game/cave_relief.js','game/cave_relief_art.js','game/grotto_drip.js','game/headlamp.js','game/land_ink.js','game/eva_model.js','game/util.js','game/world.js'])report.source_sha256[file]=hash(fs.readFileSync(path.join(B,file)));
 for(const file of ['trace.gz','atlas.gz','policy.txt'])report.corpus_sha256[file]=hash(fs.readFileSync(path.join(D,file)));
 fs.writeFileSync(path.join(D,'report.json'),JSON.stringify(report,null,2)+'\n');console.log(JSON.stringify(report,null,2));
})().catch(e=>{console.error(e);process.exit(1)});

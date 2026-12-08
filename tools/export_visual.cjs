// Build-time extraction of authentic 1.6.7 art and numeric references, not a runtime.
const fs=require('fs'),path=require('path'),vm=require('vm'),zlib=require('zlib');
const {createCanvas,Image}=require('@napi-rs/canvas');
const root=path.resolve(process.argv[2]||path.join(__dirname,'../reference/original-1.6.7'));
const base=path.resolve(__dirname,'..'),ref=path.join(base,'reference'),out=path.join(base,'assets');
const ctx=vm.createContext({console,Image,document:{createElement(t){if(t!=='canvas')throw Error(t);return createCanvas(1,1);}}});
const cache=new Map();
async function load(file){file=path.resolve(file);if(cache.has(file))return cache.get(file);let code=fs.readFileSync(file,'utf8');if(file.endsWith('/land_strata.js'))code+='\nexport {inks,pal,bed,turf,snow,dust,grains};';if(file.endsWith('/render.js'))code+='\nexport {SKY_STOPS,CLOUD_COLORS,SUN_COLORS};';const m=new vm.SourceTextModule(code,{context:ctx,identifier:file});cache.set(file,m);await m.link((s,r)=>load(path.resolve(path.dirname(r.identifier),s)));return m;}
function u32(n){const b=Buffer.alloc(4);b.writeUInt32LE(n>>>0);return b;}
const images=[];
function image(name,canvas,ax=0,ay=0,crop=false){let w=canvas.width,h=canvas.height,rgba=canvas.getContext('2d').getImageData(0,0,w,h).data;
 if(crop){let l=w,t=h,r=-1,b=-1;for(let y=0;y<h;y++)for(let x=0;x<w;x++)if(rgba[(y*w+x)*4+3]){l=Math.min(l,x);t=Math.min(t,y);r=Math.max(r,x);b=Math.max(b,y);}if(r<0){l=t=0;r=b=0;}const c=createCanvas(r-l+1,b-t+1);c.getContext('2d').drawImage(canvas,-l,-t);canvas=c;ax-=l;ay-=t;w=c.width;h=c.height;rgba=c.getContext('2d').getImageData(0,0,w,h).data;}
 const id=images.length;images.push({name,w,h,ax,ay,data:Buffer.from(rgba)});return id;}
(async()=>{
 const mods={};for(const name of ['world','land_strata','land_horizon','vegetation','land_flora','render']){const m=await load(path.join(root,'src/game',name+'.js'));await m.evaluate();mods[name]=m.namespace;}
 const p=new mods.world.Planet({seed:12345,widthTiles:256}),s=new mods.land_strata.Strata(p),view=new mods.render.PlanetRenderer(p,480,270);
 const biomes=Object.keys(mods.world.BIOMES),families=[...new Set(biomes.map(b=>mods.land_horizon.vistaFamily(b,false,p.type)))];
 const pano=[];for(const f of families)for(let l=0;l<3;l++){const b=view.panorama.band(f,l);pano.push({family:f,layer:l,image:image(`pano_${f}_${l}`,b.img),cycles:b.cycles,bottom:b.bottom});}
 const foliage=[];for(let i=0;i<p.trees.length;i++){const t=p.trees[i],variants=[];for(const roots of [false,true])for(const windy of [false,true]){
  const c=createCanvas(280,210),dc=c.getContext('2d');let time=0;if(windy)while(Math.floor(time*2+t.variante*9)%4!==1)time+=.05;
  if(['roble','abeto','cactus'].includes(t.kind))mods.land_flora.canopy(dc,p,t,140,160,time,windy?12:0,roots);else mods.vegetation.drawTree(dc,t,140,160);
  variants.push(image(`tree_${i}_${roots?1:0}_${windy?1:0}`,c,140,160,true));}
  foliage.push({x:t.x,y:t.y,variant:t.variante,images:variants,tree:true,canopy:['roble','abeto','cactus'].includes(t.kind),stage:t.fase??2});}
 for(let i=0;i<p.plants.length;i++){const t=p.plants[i],c=createCanvas(80,80);mods.vegetation.drawPlant(c.getContext('2d'),t,40,60);const id=image('herb_'+i,c,40,60,true);foliage.push({x:t.x,y:t.y,variant:t.variante,images:[id,id,id,id],tree:false,canopy:false,stage:2});}
 s.caves.patch(0,0);
 const blocks=[Buffer.from('VYS2'),u32(p.widthTiles),u32(p.heightTiles)];
 for(const ar of [s.top,s.bound])for(const v of ar)blocks.push(u32(v));
 blocks.push(Buffer.from(p.biomeMap.map(b=>biomes.indexOf(b))));
 for(const field of mods.land_strata.inks())blocks.push(Buffer.from(field));blocks.push(Buffer.from(s.caves.folio));
 for(let x=0;x<p.width;x++)blocks.push(Buffer.from(s.caves.palette(x).flat()));
 fs.writeFileSync(path.join(out,'terrain-fields.bin'),Buffer.concat(blocks));
 const meta={biomes,families,pano,foliage,sky:mods.render.SKY_STOPS,cloudColors:mods.render.CLOUD_COLORS,sunColors:mods.render.SUN_COLORS,aliases:biomes.map(b=>mods.world.BIOMES[b].palette||b),clouds:view.clouds,stars:view.stars,starsFar:view.starsFar,pal:mods.land_strata.pal,bed:mods.land_strata.bed,turf:mods.land_strata.turf,snow:mods.land_strata.snow,dust:mods.land_strata.dust,grains:mods.land_strata.grains,images:images.map(({data,...rest})=>rest)};
 fs.writeFileSync(path.join(ref,'visual.json'),JSON.stringify(meta));
 const packed=[Buffer.from('VYP2'),u32(images.length)];for(const im of images){const compressed=zlib.deflateSync(im.data,{level:9});packed.push(u32(im.w),u32(im.h),u32(compressed.length),compressed);}fs.writeFileSync(path.join(out,'scenery.vyp'),Buffer.concat(packed));
 // Authentic reference images at controlled camera, quality, hour. No gameplay simulation.
 fs.mkdirSync(path.join(base,'qa'),{recursive:true});
 for(const [scene,px] of [['start',p.spawnX-150],['edge',79*16+8],['seam',8]]) {
  const py=Math.min(p.surfaceAt(px-8),p.surfaceAt(px+7.99)),camX=px-240,camY=py-182;
  let horizon=0;for(let x=0;x<=480;x+=32)horizon+=p.surfaceAt(camX+x);horizon=horizon/16-camY;
  for(const detail of [1,3]){const c=createCanvas(480,270),dc=c.getContext('2d');view.setPreset(detail===1?{cloudLayers:1,ridgeLayers:2,tileVariants:1,starCount:50,sunHalo:false,wind:true,blend:false}:{cloudLayers:3,ridgeLayers:3,tileVariants:3,starCount:100,sunHalo:true,wind:true,blend:true});const mix=p.biomeBlendAt(px);
   view.drawSky(dc,camY,0,mix,0,1);view.drawSun(dc,camX,0,mix,12);view.drawClouds(dc,camX,0,mix,1);view.drawRidges(dc,camX,camY,0,mix,horizon);view.drawTerrain(dc,camX,camY);mods.vegetation.drawVegetation(dc,p,camX,camY,480,0,0,detail>1);mods.vegetation.drawPlants(dc,p,camX,camY,480);
   const name=scene==='start'?`original-environment-detail${detail}`:`original-${scene}-detail${detail}`;
   fs.writeFileSync(path.join(base,`qa/${name}.png`),c.toBuffer('image/png'));
  }
 }
 // RGB golden pages, original rasterizer. Compare opaque pixels exactly; Canvas alpha quantization separately.
 p.onArtEdit=(x,y)=>s.invalidate(x,y);
 const golden=[];let count=0;const coords=[];for(const tx of [0,72,144,184,200,248]){const cy=Math.floor(p.heightMap[tx]/4);coords.push([Math.floor(tx/4),cy],[Math.floor(tx/4),cy+2]);}
 for(const changed of [false,true]){if(changed){for(let k=0;k<5;k++)p.mine(183,147+k);}
  for(const d of [1,2,3]){s.detail=d;for(const [cx,cy] of coords){const c=s.bake(cx,cy);if(!c)continue;const pixels=c.getContext('2d').getImageData(0,0,c.width,c.height).data;golden.push(u32(d),u32(cx),u32(cy),u32(changed?1:0),u32(c.width),u32(c.height),Buffer.from(pixels));count++;}}}
 fs.writeFileSync(path.join(ref,'terrain-golden.bin'),Buffer.concat([Buffer.from('VYG2'),u32(count),...golden]));
 for(const file of cache.keys()){const dest=path.join(ref,'original-1.6.7',path.relative(root,file));fs.mkdirSync(path.dirname(dest),{recursive:true});if(file!==dest)fs.copyFileSync(file,dest);}
 console.log(`Original scenery: ${images.length} images, ${families.length} panorama families, ${foliage.length} vegetation instances, ${count} terrain reference pages.`);
})().catch(e=>{console.error(e);process.exit(1)});

// Build-time only oracle. All game modules read unchanged; only unrelated livery stubbed.
const fs=require('fs'),path=require('path'),vm=require('vm'),crypto=require('crypto');
const R=path.resolve(__dirname,'..'),B=path.join(R,'reference/original-1.6.7/src/game'),D=path.join(R,'reference/thermoxite-1.6.7');fs.mkdirSync(D,{recursive:true});
const context=vm.createContext({console}),cache=new Map();
function load(p){p=path.resolve(p);if(cache.has(p))return cache.get(p);let m;
 if(p.endsWith('/pilot_livery.js'))m=new vm.SyntheticModule(['paintBand'],function(){this.setExport('paintBand',()=>{})},{context});
 else m=new vm.SourceTextModule(fs.readFileSync(p,'utf8'),{context,identifier:p});cache.set(p,m);return m;}
(async()=>{const m=load(path.join(B,'thermoxite.js'));await m.link((s,r)=>load(path.resolve(path.dirname(r.identifier),s)));await m.evaluate();const h=m.namespace,{Planet}=cache.get(path.join(B,'world.js')).namespace;
let out=[],worlds=0,facets=0,veins=0;
for(const type of ['scorched','normal'])for(const seed of [0,1,27,12345,2147483648,4294967295])for(const [width,base]of [[64,64],[256,256],[320,256],[704,320]])for(const reserved of [false,true]){
 const p=new Planet({seed,type,widthTiles:width,baseWidth:base}),b={seed,type,kind:'planeta',zone:type==='scorched'?'hot':'mild',widthTiles:width,baseWidth:base},berth=p.spawnX+96,old=reserved?[{tx:1},{tx:50},{tx:150}]:[];
 const v=h.heatSurvey(p,b,berth,old);out.push(['W',seed,type,width,base,berth,+reserved,v.length].join(' '));
 for(const q of v)out.push(['V',q.tx,q.ty,q.top,q.prior,q.variant].join(' '));veins+=v.length;
 const s={planet:p,heatVeins:v};for(const q of v)for(const dx of [-9.01,-9,0,9,9.01])for(const dy of [-17.01,-17,-6,4,4.01]){
  const x=q.x+dx,y=q.ty*16+dy,a=h.heatFacet(s,x,y);out.push(['F',x,y,a?a.tx:-1].join(' '));++facets;}
 // After removal, no facet; no consumed-deposit resurrection.
 for(const q of v)p.setTile(q.tx,q.ty,0);
 for(const q of v){const a=h.heatFacet(s,q.x,q.ty*16-6);out.push(['F',q.x,q.ty*16-6,a?a.tx:-1].join(' '));++facets;}
 ++worlds;
}
fs.writeFileSync(path.join(D,'survey.txt'),out.join('\n')+'\n');
// Actual original SpriteEVA raster primitives via heatArt. Rect stream includes transforms.
let art=[];for(let variant=0;variant<3;++variant){let transform={x:0,y:0,d:1};const c={save(){},restore(){},translate(x,y){transform.x=x;transform.y=y;},scale(x){transform.d=x;},fillStyle:'',fillRect(x,y,w,h){art.push([variant,transform.x+transform.d*x,transform.y+y,transform.d*w,h,this.fillStyle].join(' '));}};
 const p={width:256,tileAt:()=>15,surfaceAt:()=>64};h.heatArt(c,{planet:p,heatVeins:[{tx:0,ty:4,x:8,variant}]},0,0,256,256);}
fs.writeFileSync(path.join(D,'art.txt'),art.join('\n')+'\n');
fs.writeFileSync(path.join(D,'manifest.json'),JSON.stringify({worlds,veins,facets,rects:art.length,sha256:crypto.createHash('sha256').update(out.join('\n')+'\n').digest('hex')},null,2)+'\n');console.log({worlds,veins,facets,rects:art.length});
})().catch(e=>{console.error(e);process.exit(1)});

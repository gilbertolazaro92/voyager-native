// Build-time unmodified1750 vestige_sites on explicit flat/cavern snapshots.
const fs=require('fs'),path=require('path'),vm=require('vm'),zlib=require('zlib'),crypto=require('crypto');
const B=path.resolve(process.argv[2]),D=path.resolve(process.argv[3]);if(fs.existsSync(D))throw Error('Refuse overwrite');const cache=new Map(),context=vm.createContext({console});
function load(p){p=path.resolve(p);if(!p.startsWith(B+path.sep))throw Error('Outside original');if(cache.has(p))return cache.get(p);const m=new vm.SourceTextModule(fs.readFileSync(p,'utf8'),{identifier:p,context});cache.set(p,m);return m;}
async function get(n){let m=load(path.join(B,n));if(m.status==='unlinked')await m.link((s,r)=>load(path.resolve(path.dirname(r.identifier),s)));if(m.status!=='evaluated')await m.evaluate();return m.namespace;}
(async()=>{const v=await get('src/game/vestige_sites.js');const rows=[];let total=0,cuts=0;const wrap=(x,n)=>((x%n)+n)%n;
for(const seed of [0,1,41,12345,2147483648,4294967295])for(const kind of ['planeta','luna'])for(const wide of [false,true])for(const mode of [0,1,2,3]){
 const n=wide?448:256,h=128;const b={id:'P0',seed,kind,type:'barren',widthTiles:n,baseWidth:256};
 const p={seed,widthTiles:n,heightTiles:h,width:n*16,height:h*16,spawnX:128,trees:[],plants:[],heightMap:Array(n).fill(40),surfaceY:Array(n).fill(640),tiles:new Uint8Array(n*h)};
 p.tileAt=(x,y)=>y<0?0:y>=h?9:p.tiles[y*n+wrap(x,n)];p.tileAtPx=(x,y)=>p.tileAt(Math.floor(x/16),Math.floor(y/16));p.surfaceAt=x=>p.surfaceY[wrap(Math.floor(x/16),n)];p.setTile=(x,y,a)=>p.tiles[y*n+wrap(x,n)]=a;
 for(let y=40;y<h;y++)for(let x=0;x<n;x++)p.tiles[y*n+x]=y>=h-3?9:3;
 // Natural lateral caves, optional small rock intrusions: max-six cut policy.
 for(let y=49;y<53;y++)for(let x=0;x<n;x++)if(x%24<13)p.tiles[y*n+x]=(mode===3&&x%3===0&&y===50)?3:0;
 const s={planet:p,cuerpo:b,sistema:{seed:157,bodies:[b]},ship:{x:224,doorFoot:147.2,berth:x=>x,free:true},player:{x:0,y:0,onGround:true},field:{robots:[]},veins:[],heatVeins:[]};
 const old=mode===1?{excavado:Array.from({length:n},(_,i)=>i+'x1').join(',')}:mode===2?{vestiges:{v:1,seed:157,body:'P0',sites:[]}}:null;
 const list=v.placeVestiges(s,old,null,{});s.ruins=list;p.ruins=list;
 const fixed=[];for(const q of list)for(let dx=-5;dx<=5;dx++)for(let dy=-1;dy<=2;dy++)fixed.push({x:q.tx+dx,y:q.ty+dy,value:v.fixedFoot(s,q.tx+dx,q.ty+dy)});
 const probes=[];for(const q of list)for(const [dx,dy]of [[0,0],[21.999,17.999],[22,0],[0,18],[n*16,0]]){s.player={x:q.doorX+dx,y:q.door+dy,onGround:true};probes.push({...s.player,id:v.ruinNear(s)?.id||null});}
 rows.push({seed,kind,wide,mode,list:list.map(({stored,...q})=>q),fixed,probes});total+=list.length;cuts+=list.reduce((a,q)=>a+q.cut.length,0);
}
fs.mkdirSync(D,{recursive:true});fs.writeFileSync(path.join(D,'oracle.jsonl.gz'),zlib.gzipSync(rows.map(x=>JSON.stringify(x)).join('\n')+'\n',{level:9}));fs.writeFileSync(path.join(D,'provenance.json'),JSON.stringify({base:'1.7.50',method:'Untouched vestige_sites placeVestiges/fixedFoot/ruinNear on explicit flat/cavern reservations (not full fieldLayout, Sol, interior or campaign parity). Native integration separately validates immutable current recipe reservations.',rows:rows.length,sites:total,cuts,source_sha256:Object.fromEntries([...cache.keys()].sort().map(p=>[path.relative(B,p),crypto.createHash('sha256').update(fs.readFileSync(p)).digest('hex')]))},null,2)+'\n');console.log('VESTIGES157_ORIGINAL1750_PASS rows='+rows.length+' sites='+total+' cuts='+cuts+' modules='+cache.size);})().catch(e=>{console.error(e);process.exitCode=1});

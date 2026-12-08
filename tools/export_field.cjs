// Oracle050: unmodified original1.6.7 fieldLayout and helpers. Development only.
const fs=require('fs'),path=require('path'),vm=require('vm'),zlib=require('zlib'),crypto=require('crypto'),{createCanvas}=require('@napi-rs/canvas');
const R=path.resolve(__dirname,'..'),B=path.join(R,'reference/original-1.6.7/src/game'),D=path.resolve(process.env.FIELD_ORACLE_DIR||path.join(R,'reference/field-1.6.7'));fs.mkdirSync(D,{recursive:true});
const context=vm.createContext({console,document:{createElement(){return createCanvas(1,1)}}}),cache=new Map();
function load(p){p=path.resolve(p);if(cache.has(p))return cache.get(p);const m=new vm.SourceTextModule(fs.readFileSync(p,'utf8'),{context,identifier:p});cache.set(p,m);return m;}
async function get(n){const m=load(path.join(B,n+'.js'));if(m.status==='unlinked')await m.link((s,r)=>load(path.resolve(path.dirname(r.identifier),s)));if(m.status!=='evaluated')await m.evaluate();return m.namespace;}
(async()=>{
 const g=await get('galaxy'),{Planet}=await get('world'),{Ship}=await get('ship'),api=await get('field_layout'),io=await get('supply_logic'),heat=await get('thermoxite');
 const rows=[],edge=[0,1,2,4,41,0x7fffffff,0x80000000,0xfffffffe,0xffffffff];
 let systems=0,bodies=0,tiles=0,selene=0,posts=0,sleeping=0,fortresses=0,robots=0,watches=0,veins=0,heatVeins=0,groups=0,expanded=0,facetQueries=0;
 const site=s=>({compact:!!s.compact,tx:s.tx,x:s.x,y:s.y,rank:s.rank,seed:s.seed,ground:s.ground});
 const animal=a=>({side:a.side,young:a.young,u:a.u,x:a.x,y:a.y,dir:a.dir,phase:a.phase,gait:a.gait});
 const robot=a=>({id:a.id,kind:a.kind,base:a.base,floor:a.floor,phase:a.phase,zone:a.zone,rx:a.rx,ry:a.ry,x:a.x,y:a.y,y0:a.y0,hp:a.hp,state:a.state,facing:a.facing});
 for(let i=0;i<24;i++){
  const seed=i<edge.length?edge[i]:Math.imul(i,2654435761)>>>0,atlas=g.makeGalaxy(seed);
  for(const sid of ['G00','G'+String((i*11)%31+1).padStart(2,'0')]){
   const star=atlas.byId[sid],kind=['normal','garden','frozen','scorched'][i%4],sys=g.chartedSystem(star,kind);systems++;
   for(const b of sys.bodies){
    const p=new Planet(b),before=Buffer.from(p.tiles),ship=new Ship(p,p.spawnX+96),f=api.fieldLayout(sys,b,p,ship);
    const birth=ship.berth(ship.x),ramp=((birth+(((ship.doorFoot-ship.x+p.width/2)%p.width+p.width)%p.width-p.width/2))%p.width+p.width)%p.width;
    const result={shipX:ship.x,doorFoot:ship.doorFoot,birth,ramp,site:f.site?{x:f.site.x,habX:f.site.habX,terminalX:f.site.terminalX,tx:f.site.ore.tx,ty:f.site.ore.ty,seen:f.site.seen,online:f.site.online}:null,
      post:f.post?{base:f.post.base,phase:f.post.phase,x:f.post.x,y:f.post.y,hp:f.post.hp,sleeping:f.post.sleeping}:null,
      robots:f.field.robots.map(robot),veins:f.veins,heatVeins:f.heatVeins,fauna:f.fauna?f.fauna.groups.map(q=>({site:site(q.site),clock:q.clock,herd:q.herd.map(animal)})):null};
    const edits=[];for(let k=0;k<p.tiles.length;k++)if(p.tiles[k]!==before[k])edits.push([k,before[k],p.tiles[k]]);
    const facets=[];const state={planet:p,veins:f.veins,heatVeins:f.heatVeins};
    for(const [type,list,fun]of [['iolite',f.veins,io.veinFacet],['heat',f.heatVeins,heat.heatFacet]])for(const q of list.slice(0,2)){
     const x=q.x,y=type==='iolite'?p.surfaceAt(x):q.ty*16;
     for(const [dx,dy]of [[0,0],[9,-14],[-9,-17],[9.001,0],[0,4],[0,4.001],[0,-17.001],[p.width,0],[-p.width,0]])facets.push({type,wx:x+dx,wy:y+dy,result:fun(state,x+dx,y+dy)});
     const old=p.tileAt(q.tx,q.ty);p.setTile(q.tx,q.ty,0);facets.push({type,wx:x,wy:y,mined:[q.tx,q.ty],result:fun(state,x,y)});p.setTile(q.tx,q.ty,old);
    }
    facetQueries+=facets.length;
    rows.push(JSON.stringify({seed,starId:sid,kind,id:b.id,grade:io.oreGrade(b),amount:io.amountOfVein(b),quota:io.veinQuota(sys,b),result,edits,tilesHex:Buffer.from(p.tiles).toString('hex'),facets}));
    bodies++;tiles+=p.tiles.length;selene+=!!f.site;posts+=!!f.post;sleeping+=!!f.post?.sleeping;fortresses+=!!b.fortress;robots+=f.field.robots.length;watches+=f.field.robots.filter(a=>a.id.includes('/pradera/')).length;veins+=f.veins.length;heatVeins+=f.heatVeins.length;groups+=f.fauna?.groups.length||0;expanded+=b.widthTiles>b.baseWidth;
   }
  }
 }
 const data=zlib.gzipSync(rows.join('\n')+'\n',{level:9});fs.writeFileSync(path.join(D,'fields.jsonl.gz'),data);
 const manifest={authority:'unmodified original field_layout.fieldLayout/selene/supply_logic/thermoxite/patrol/fort_ground/prairie_life/meadow_watch, no native values used',systems,bodies,tiles,selene,posts,sleeping,fortresses,robots,watches,veins,heatVeins,groups,expanded,facetQueries,hashes:{fields:crypto.createHash('sha256').update(data).digest('hex')}};
 fs.writeFileSync(path.join(D,'manifest.json'),JSON.stringify(manifest,null,2)+'\n');console.log('FIELD_ORACLE50',JSON.stringify(manifest));
})().catch(e=>{console.error(e);process.exit(1)});

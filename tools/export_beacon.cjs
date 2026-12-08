// Original1.6.7 ice_beacon core oracle052. Explicit post-surface snapshots, not full visits.
const fs=require('fs'),path=require('path'),vm=require('vm'),zlib=require('zlib'),crypto=require('crypto'),{createCanvas}=require('@napi-rs/canvas');
const R=path.resolve(__dirname,'..'),B=path.join(R,'reference/original-1.6.7/src/game'),D=path.resolve(process.env.BEACON_ORACLE_DIR||path.join(R,'reference/beacon-1.6.7'));fs.mkdirSync(D,{recursive:true});
const context=vm.createContext({console,document:{createElement(){return createCanvas(1,1)}}}),cache=new Map();
function load(p){p=path.resolve(p);if(cache.has(p))return cache.get(p);const m=new vm.SourceTextModule(fs.readFileSync(p,'utf8'),{context,identifier:p});cache.set(p,m);return m;}
async function get(n){const m=load(path.join(B,n+'.js'));if(m.status==='unlinked')await m.link((s,r)=>load(path.resolve(path.dirname(r.identifier),s)));if(m.status!=='evaluated')await m.evaluate();return m.namespace;}
(async()=>{
 const g=await get('galaxy'),{Planet}=await get('world'),{Ship}=await get('ship'),field=await get('field_layout'),vest=await get('vestige_sites'),a=await get('ice_beacon');
 const placements=[],geometry=[],actions=[],weather=[],edges=[0,1,2,4,41,0x7fffffff,0x80000000,0xfffffffe,0xffffffff];let bodies=0,naturalFound=0,loaded=0,placementsCount=0,geomQueries=0;
 const copy=x=>JSON.parse(JSON.stringify(x)),skey=s=>({seed:s.root,starId:s.starId,id:s.cuerpo.id});
 const sky=w=>({wet:w.activo,at:w.t,next:w.proximo,light:w.intensidad,type:w.tipo});
 function scene(root,starId,id){const sys=g.chartedSystem(g.makeGalaxy(root).byId[starId],'normal'),b=sys.porId[id],p=new Planet(b),ship=new Ship(p,p.spawnX+96),s={root,starId,sistema:sys,cuerpo:b,planet:p,ship,...field.fieldLayout(sys,b,p,ship)};
  s.ruins=p.ruins=vest.placeVestiges(s,null,null,{});ship.x=ship.berth(ship.x);return s;}
 function fork(s){const p=Object.assign(Object.create(Object.getPrototypeOf(s.planet)),s.planet,{tiles:s.planet.tiles.slice()}),ship=Object.assign(Object.create(Object.getPrototypeOf(s.ship)),s.ship,{planet:p});return {...s,planet:p,ship,field:{...s.field,robots:s.field.robots.slice()}};}
 for(let n=0;n<128;n++){
  const root=n<edges.length?edges[n]:Math.imul(n,2654435761)>>>0;
  for(const starId of ['G00','G'+String(n*7%31+1).padStart(2,'0')]){
   const sys=g.chartedSystem(g.makeGalaxy(root).byId[starId],'normal');
   for(const b of sys.bodies){if(!a.beaconWorld(b))continue;bodies++;
    const base=scene(root,starId,b.id),q0=a.placeBeacon(base,null,null,false);naturalFound+=!!q0;
    base.planet.beacon=q0;base.clima={activo:false,t:7,proximo:50,intensidad:.4,tipo:'nieve'};
    const rec=a.beaconRecord(base);let hasGeometry=false;
    for(let mode=0;mode<32;mode++){
     const s=fork(base);let own=null,loading=null,known=false;
     if(mode===1)loading={};if(mode===2)loading={entry:{v:1,firstSurface:true,iceSurvey:1}};if(mode===3)loading={entry:{v:1,firstSurface:true,iceSurvey:'1'}};
     if(mode>=4&&mode<=15||mode===20||mode===22||mode===23){own={iceBeacon:copy(rec)};known=true;}
     if(mode===4)own=null;
     if(rec&&own?.iceBeacon){const v=own.iceBeacon;
      if(mode===6)v.star='G99';if(mode===7)v.seed=String(v.seed);if(mode===8)v.w++;if(mode===9)v.tx=v.w;if(mode===10)v.lead=4;if(mode===11)v.stage='broken';if(mode===12)v.y++;if(mode===13)v.row++;if(mode===14)v.stage='online';if(mode===15)v.stage='carried';if(mode===20)delete v.seed;
     }
     if(mode===21)own={};
     if(mode>=24&&mode<=29){own={iceBeacon:copy(rec)};known=true;if(rec){let v=own.iceBeacon;if(mode===24)v.v='1';if(mode===25)v.body='other';if(mode===26)v.lead=5.5;if(mode===27)v.tx=-1;if(mode===28)v.y=String(v.y);if(mode===29)v.row=String(v.row);}}
     const wet=[];
     if(mode===16||mode===22)for(let k=0;k<b.widthTiles;k++)wet.push(k);
     if(mode===19)for(let k=0;k<b.widthTiles;k+=5)wet.push(k);
     s.planet.water={opened(){},cells:new Map(wet.filter((_,i)=>i%2===0).map(k=>[k+100*b.widthTiles,1]))};s.planet.lava={opened(){},cells:new Map(wet.filter((_,i)=>i%2!==0).map(k=>[k+101*b.widthTiles,1]))};
     if(mode===17)s.hab={x:q0?.x||s.ship.x};
     if(mode===18||mode===30||mode===31)s.field.robots=Array.from({length:b.widthTiles},(_,i)=>({base:(i+.5)*16,zone:'surface'})); // explicit synthetic crowd, not native fortress population
     if(mode===30)s.field.robots=s.field.robots.filter((_,i)=>i%2===0); // sparser synthetic crowd; no claim which clearance pass succeeds
     if(mode===31)for(let k=0;k<b.widthTiles;k++)if(!wet.includes(k))wet.push(k);
     if(mode===31){s.planet.water.cells=new Map(wet.map(k=>[k,1]));}
     if(mode===23&&rec){const end=(rec.tx+rec.lead+b.widthTiles)%b.widthTiles;s.planet.setTile(end,rec.row-1,0);s.planet.setTile(end,rec.row,0);}
     const before=Buffer.from(s.planet.tiles),q=a.placeBeacon(s,own,loading,known);
     if(!before.equals(Buffer.from(s.planet.tiles)))throw Error('Oracle placeBeacon edited terrain');
     s.planet.beacon=q;s.clima={activo:false,t:7,proximo:50,intensidad:.4,tipo:'nieve'};
     placements.push(JSON.stringify({...skey(s),mode,own,loading,known,result:q,record:a.beaconRecord(s)}));placementsCount+=!!q;loaded+=known&&!!q;
     if(q0&&!hasGeometry){hasGeometry=true;
      const s0=fork(base);s0.planet.beacon=copy(q0);
      const reserves=[],feet=[],near=[];
      for(const stage of ['field','carried','online']){s0.planet.beacon.stage=stage;
       for(const dx of [-160,-16,0,16,160,s0.planet.width])for(const padding of [0,15])reserves.push({stage,x:q0.x+dx,padding,result:a.beaconReserve(s0.planet,q0.x+dx,padding)});
       for(const tx of [q0.tx-1,q0.tx,q0.tx+1,q0.end,q0.tx+b.widthTiles])for(const ty of [s0.planet.crustY[q0.tx]/16-1,s0.planet.crustY[q0.tx]/16,s0.planet.crustY[q0.tx]/16+1,q0.row+1,q0.row+2])feet.push({stage,tx,ty,result:a.beaconFoot(s0.planet,tx,ty)});
       for(const [x,y]of [[q0.x,q0.y],[q0.x+27,q0.y],[q0.x,q0.y+31],[q0.ex,(q0.row-1)*16-19],[q0.ex,(q0.row+1)*16+12],[q0.ex,(q0.row+1)*16+12.001],[q0.x+s0.planet.width,q0.y]])for(const gate of [0,1,2,3]){
        s0.player={x,y};s0.inside=gate===2;s0.yard=gate===3;s0.ship.phase=gate===1?'ready':'outside';near.push({stage,x,y,gate,result:a.beaconNear(s0)});
       }
      }
      geometry.push(JSON.stringify({...skey(s0),q:q0,reserves,feet,near}));geomQueries+=reserves.length+feet.length+near.length;
      if(actions.length<24){const t=fork(base);t.planet.beacon=copy(q0);const steps=[];let effects=[];
       t.hud={toast:(key,color,seconds)=>effects.push({toast:key,color,seconds})};t.game={i18n:{t:k=>k},audio:{tone:(hz,seconds,wave,gain,channel)=>effects.push({hz,seconds,wave,gain,channel})}};
       const commands=[['mast','bLift',0],['sensor','bDig',0],['sensor','bLift',1],['sensor','bLift',2],['mast','bFit',0],['mast','bRead',0]];
       for(const [where,at,dig]of commands){if(dig>=1)t.planet.setTile(q0.end,q0.row-1,0);if(dig>=2)t.planet.setTile(q0.end,q0.row,0);t.player=where==='mast'?{x:q0.x,y:q0.y}:{x:q0.ex,y:q0.row*16};effects=[];const near=a.beaconNear(t),ok=a.useBeacon(t,at);steps.push({where,at,dig,near,ok,stage:t.planet.beacon.stage,effects:copy(effects),uncovered:a.uncovered(t.planet)});}
       const bearings=t.ruins.map(r=>{t.inside={site:r.id,room:r.kind};return {site:r.id,room:r.kind,result:a.logBearing(t)}});
       actions.push(JSON.stringify({...skey(t),q:q0,steps,bearings}));
      }
     }
    }
   }
  }
 }
 // Weather restoration and latch transitions are independent of surface placement.
 for(let i=0;i<16;i++){
  const q={stage:i===1?'field':'online',said:true},w={activo:false,t:1,proximo:25,intensidad:.1,tipo:'lluvia'},good={wet:false,at:20,next:40,light:.5,said:true};let rec={sky:{...good}};
  if(i===0)rec=null;if(i===2)rec.sky.wet=1;if(i===3)rec.sky.said='true';if(i===4)rec.sky.next=24.999;if(i===5)rec.sky.next=95.001;if(i===6)rec.sky.at=-1;if(i===7)rec.sky.at=40;if(i===8)rec.sky.light=-.001;if(i===9)rec.sky.light=1.001;if(i===10)rec.sky.wet=true;if(i===11)rec.sky.next='40';if(i===12)rec.sky.at='20';if(i===13)rec.sky.light='0.5';if(i===14)rec.sky={...good,at:0,next:25,light:0};if(i===15)rec.sky={...good,at:94.999,next:95,light:1};
  const s={planet:{beacon:q},clima:w,ship:{spaceBlend:0},game:{worldVisible:true}};a.resumeBeaconSky(s,rec);const resumed={weather:sky(w),said:q.said};
  const sequence=[];
  for(const step of [{wet:false,type:'nieve',at:20,next:40,visible:true,blend:0},{wet:false,type:'nieve',at:20,next:40,visible:true,blend:0},{wet:true,type:'nieve',at:21,next:40,visible:true,blend:0},{wet:false,type:'nieve',at:0,next:40,visible:true,blend:0},{wet:false,type:'nieve',at:20,next:40,visible:false,blend:0},{wet:false,type:'nieve',at:20,next:40,visible:true,blend:.5},{wet:false,type:'lluvia',at:20,next:40,visible:true,blend:0},{wet:false,type:'nieve',at:20,next:40,visible:true,blend:.4999}]){Object.assign(w,{activo:step.wet,tipo:step.type,t:step.at,proximo:step.next});s.game.worldVisible=step.visible;s.ship.spaceBlend=step.blend;sequence.push({...step,result:a.snowNotice(s),said:q.said});}
  weather.push(JSON.stringify({i,stage:i===1?'field':'online',rec,resumed,sequence}));
 }
 const hashes={};for(const [name,lines]of [['placements',placements],['geometry',geometry],['actions',actions],['weather',weather]]){const data=zlib.gzipSync(lines.join('\n')+'\n',{level:9});fs.writeFileSync(path.join(D,name+'.jsonl.gz'),data);hashes[name]=crypto.createHash('sha256').update(data).digest('hex');}
 const manifest={authority:'unmodified original1.6.7 ice_beacon.js; explicit fresh surface snapshots, no full water/lava visit construction; synthetic crowd modes18/30/31 identified; no forced Sol host policy',bodies,placementCases:placements.length,naturalFound,positivePlacements:placementsCount,loaded,geometryBodies:geometry.length,geometryQueries:geomQueries,actionSequences:actions.length,weatherCases:weather.length,hashes};fs.writeFileSync(path.join(D,'manifest.json'),JSON.stringify(manifest,null,2)+'\n');console.log('BEACON_ORACLE52',JSON.stringify(manifest));
})().catch(e=>{console.error(e);process.exit(1)});

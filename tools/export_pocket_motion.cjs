// Build-only original compact-herd transitions, independent of the native port.
const fs=require('fs'),path=require('path'),vm=require('vm'),zlib=require('zlib'),{createCanvas}=require('@napi-rs/canvas');
const R=path.resolve(__dirname,'..'),B=path.join(R,'reference/original-1.6.7/src/game'),D=path.join(R,'reference/pocket-1.6.7'),context=vm.createContext({console,document:{createElement(){return createCanvas(1,1)}}}),cache=new Map();
function load(p){p=path.resolve(p);if(cache.has(p))return cache.get(p);let s=fs.readFileSync(p,'utf8');if(p.endsWith('/prairie_life.js'))s+='\nexport{groupAt};';let m=new vm.SourceTextModule(s,{context,identifier:p});cache.set(p,m);return m;}
async function get(n){let m=load(path.join(B,n+'.js'));if(m.status==='unlinked')await m.link((s,r)=>load(path.resolve(path.dirname(r.identifier),s)));if(m.status!=='evaluated')await m.evaluate();return m.namespace;}
(async()=>{let {Planet}=await get('world'),{Ship}=await get('ship'),api=await get('prairie_sites'),{groupAt}=await get('prairie_life'),{herdStep}=await get('meadow_herd'),out=[],examples=[[4,96],[4,192],[5,96],[10,192],[10,320],[11,192]];
for(let [seed,extra]of examples){let b={kind:'planeta',type:'garden',seed,widthTiles:256+extra,baseWidth:256},p=new Planet(b),ship=new Ship(p,p.spawnX+96),landing=ship.berth(ship.x);ship.x=landing;ship.berth=()=>landing;
let s={planet:p,cuerpo:b,ship,veins:[],heatVeins:[],field:{robots:[]},player:{power:0},sia:{flash:0}},site=api.pocketMeadow(s),g=groupAt(p,site);out.push(['C',seed,extra,site.tx,site.seed,site.x,site.y,site.rank,...site.ground].join(' '));
for(let i=0;i<900;++i){let dt=[1/60,1/30,.05][i%3],stage=i/90|0,w={rain:stage===3||stage===4,wet:stage===3?.8:stage===4?.019:0},eye={x:(site.x+(stage===1?45:stage===2?-90:stage===5?100:145)+p.width)%p.width,y:site.y-24};s.sia.flash=stage===2?.065:0;s.player.power=stage===5?.1:0;
g.clock+=dt;herdStep(p,g,w,eye,s,dt);out.push(['S',dt,+w.rain,w.wet,eye.x,eye.y,s.sia.flash,s.player.power,g.clock,+g.close,+g.closed,g.pasture.goal,g.pasture.fear,g.pasture.reason||'-',...g.herd.map(a=>[a.u,a.x,a.y,a.dir,a.phase,a.gait,a.lift,a.walk,+a.hidden,a.mode,a.task||'-',a.feed||0,a.bite||0]).flat()].join(' '));}
}
fs.writeFileSync(path.join(D,'motion.txt.gz'),zlib.gzipSync(out.join('\n')+'\n',{level:9}));console.log('POCKET_MOTION_ORACLE46 steps=5400');})().catch(e=>{console.error(e);process.exit(1)});

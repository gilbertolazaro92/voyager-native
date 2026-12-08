#define main prior_surface97_cpu101
#include "surface97_tests.cpp"
#undef main
#include "../src/state.hpp"
#include <functional>
static surface::FireAim priorAim101(surface::Body b,const surface::AimInput&i,surface::AimMemory&memory){
 auto&world=b.world;auto&player=b.player;auto&access=b.access;auto&encounter=b.combat;
 auto medium=water::sampleLiquids(world,b.water,b.lava,player,access.aboard());auto pose=scorch::pose(player,medium,0);
 double x=i.view.w/2+wrapDelta(i.view.x+i.view.w/2,player.x,world.width()),y=player.y-i.view.y;
 auto grip=eva::grip(pose,x,y);double dx=player.facing,dy=0;
 if(i.pad){double px=i.x,py=i.y,n=std::hypot(px,py);if(n>.22)memory=std::array<double,2>{px/n,py/n};if(memory){dx=(*memory)[0];dy=(*memory)[1];}}
 else{memory.reset();double mx=i.x,my=i.y;dx=mx-x;if(std::abs(dx)>.8)player.facing=combat::sign(dx);pose.direction=player.facing;grip=eva::grip(pose,x,y);dx=(mx-grip[0])*player.facing<0?0:mx-grip[0];dy=my-grip[1];}
 if(std::abs(dx)>.001)player.facing=combat::sign(dx);
 pose.direction=player.facing;grip=eva::grip(pose,x,y);
 double raw=std::atan2(dy,std::abs(dx));eva::Point hand{wrap(i.view.x+grip[0],world.width()),i.view.y+grip[1]};
 if(i.pad)raw=combat::aimTargets(raw,player.facing,hand[0],hand[1],encounter,world,i.view,ship::foot(world,access.x));
 encounter.unit.angle=combat::barrel(raw);
 // Equivalent scalar formula from Unit::appearance, including current paid profile.
 double visual=encounter.unit.lock>0?8:std::min(7.99,encounter.unit.heat*8/b.capabilities.shots());
 auto tip=tool::tip(tool::weapon(encounter.unit.angle,visual),grip,player.facing);
 return {hand,{wrap(i.view.x+tip[0],world.width()),i.view.y+tip[1]}};
}
static std::string full101(Fixture97&f){
 std::ostringstream o;o<<std::setprecision(17)<<f.state();combat::write(o,f.combat);combat::writePatrol(o,f.combat);auto&c=f.combat;
 o<<c.shots<<','<<c.warnings<<','<<c.pulses<<','<<c.walls<<','<<c.hits<<','<<c.kills<<','<<c.pickups<<','<<c.patrolWarnings<<','<<c.dronePulses<<','<<c.wheelPulses<<','<<c.suitHit<<','<<c.unit.angle<<','<<c.unit.flash<<','<<c.unit.waitRelease;
 for(auto&q:c.bolts)o<<'b'<<q.x<<','<<q.y<<','<<q.vx<<','<<q.vy<<','<<q.life<<','<<q.pulse<<','<<q.owner;
 for(auto&q:c.sparks)o<<'s'<<q.x<<','<<q.y<<','<<q.life<<','<<q.pulse;
 for(auto&q:c.bursts)o<<'u'<<q.x<<','<<q.y<<','<<q.t;
 for(auto&q:c.loot)o<<'l'<<q.kind<<','<<q.n<<','<<q.x<<','<<q.y<<','<<q.vy<<','<<q.owner;
 return o.str();
}
static void combat101(){
 long shots=0,ai=0;
 for(int rank=0;rank<=3;++rank){Fixture97 f,old;auto caps=suit::Capabilities::fromLevels({rank,rank,rank,rank,rank,rank});
  f.combat.post=combat::Post{};f.combat.post->base=450;f.combat.post->x=450;f.combat.post->y=670;f.combat.post->delay=.1;f.combat.unit.fire=true;f.combat.shield.value=caps.maxShield();f.vital.health=caps.maxHealth();old=f;
  surface::AimMemory a,b;
  for(int n=0;n<1600;++n){
   auto body=f.body(),ref=old.body();body.capabilities=ref.capabilities=caps;
   if(n==800){f.access.enter("landed");old.access.enter("landed");}if(n==900){f.access.enter("outside");old.access.enter("outside");}
   surface::AimInput i{{n%2?300.:-30.,480.,480.,270.},n%4<2,0,0};
   if(i.pad){i.x=n%11<2?0:std::sin(n*.17);i.y=n%11<2?0:std::cos(n*.13);}else{i.x=n%480;i.y=100+(n%210);}
   bool held=n%31>2;
   surface::service(body,.02);surface::service(ref,.02);
   auto event=surface::encounters(body,.02,i.view);int pw=old.combat.patrolWarnings,dp=old.combat.dronePulses,wp=old.combat.wheelPulses,warn=old.combat.warnings,pulse=old.combat.pulses,kill=old.combat.kills,hit=old.combat.hits,wall=old.combat.walls,pick=old.combat.pickups;double sh=old.combat.shield.value;
   old.combat.step(old.w,old.player,old.vital,old.bag,.02,old.access.free(),i.view,ship::foot(old.w,old.access.x));
   ck(event.warnings==old.combat.warnings-warn&&event.pulses==old.combat.pulses-pulse&&event.patrolWarnings==old.combat.patrolWarnings-pw&&event.dronePulses==old.combat.dronePulses-dp&&event.wheelPulses==old.combat.wheelPulses-wp&&event.kills==old.combat.kills-kill&&event.hits==old.combat.hits-hit&&event.walls==old.combat.walls-wall&&event.pickups==old.combat.pickups-pick&&event.oldShield==sh&&event.suitHit==bool(old.combat.suitHit),"101 host feedback readback exactly old encounter deltas");
   auto result=surface::fire(body,.02,held,i,a);auto&u=old.combat.unit;bool armed=old.access.free()&&u.fire&&old.vital.health>0;
   if(!old.access.free())u.interrupt();if(old.access.free()&&!held)u.waitRelease=false;
   auto aim=armed?priorAim101(ref,i,b):surface::FireAim{};bool locked=u.lock>0;bool fired=u.step(.02,armed&&held&&!u.waitRelease,caps)&&armed;
   if(fired)old.combat.shoot(old.w,aim.hand[0],aim.hand[1],aim.tip[0],aim.tip[1],old.player.facing,u.angle);
   ck(result.fired==fired&&result.unlocked==(locked&&!u.lock)&&(!fired||result.locked==(u.lock>0)),"101 shoot/reload lock event exact pre-extraction order");
   ck(result.ray.hand==aim.hand&&result.ray.tip==aim.tip&&a==b,"101 mouse/pad aim memory, seam hand/muzzle and profile appearance exact");
   ck(full101(f)==full101(old),"101 all encounter state incl transient bolts, loot, health, stock unchanged by extraction");shots+=result.fired;ai+=event.pulses;
  }
 }
 ck(shots>0&&ai>0,"101 trajectory actually fires and enemy AI pulses, not dormant comparison");std::cout<<"ENCOUNTER101_TRAJECTORY shots="<<shots<<" pulses="<<ai<<'\n';
 Fixture97 f;surface::AimMemory memory=std::array<double,2>{1,0};surface::AimInput good{{0,0,480,270},true,0,0};
 auto rejected=[&](auto fn){auto before=full101(f);auto oldMemory=memory;bool fail=false;try{fn();}catch(const std::exception&){fail=true;}ck(fail&&before==full101(f)&&memory==oldMemory,"101 malformed encounter/fire rejects BEFORE any mutation including aim memory");};
 for(double v:{-1.,1.01,double(INFINITY),double(NAN)}){rejected([&]{surface::encounters(f.body(),v,good.view);});rejected([&]{surface::fire(f.body(),v,true,good,memory);});}
 for(double v:{-1.1,1.1,double(INFINITY),double(NAN)}){auto bad=good;bad.x=v;rejected([&]{surface::fire(f.body(),.02,true,bad,memory);});}
 for(double v:{0.,15.,8193.,double(NAN)}){auto bad=good;bad.view.w=v;rejected([&]{surface::encounters(f.body(),.02,bad.view);});rejected([&]{surface::fire(f.body(),.02,true,bad,memory);});}
 memory=std::array<double,2>{2,0};rejected([&]{surface::fire(f.body(),.02,true,good,memory);});
}
struct Eco101 {
 generation::Planet p;World w;std::vector<generation::Tree>trees;prairie::Life prairie;sail::Flock sails;sail::Habitat habitat;botany::Library library;ship::Access access;ship::Passenger player;combat::Field combat;
 Eco101(generation::Options options):p(options),w(p.world),trees(p.trees){access.x=ship::berth(w,trees,w.spawnX+6*TILE);access.y=ship::floor(w,access.x);player.putOnSurface(w,wrap(access.x+w.width()/2,w.width()));prairie.reset(p,access.x);sails.reset(p,prairie);if(!trees.empty()){trees[0].phase=0;trees[0].time=13.8;}}
 surface::Ecosystem view(){return {w,p.biomes,p.plants,trees,prairie,sails,habitat,library,access,player,combat};}
 std::string state(){std::ostringstream o;o<<std::setprecision(17);prairie::write(o,prairie);sail::write(o,sails);for(auto&t:trees)o<<'t'<<t.phase<<','<<t.time<<','<<t.cut;return o.str();}
};
static void ecology101(){long groups=0,birds=0;for(auto type:{"normal","garden","frozen"})for(uint32_t seed:{27u,77u,12345u}){
 generation::Options options;options.seed=seed;options.type=type;Eco101 a(options),b(options);groups+=a.prairie.groups.size();birds+=a.sails.pairs.size()*2;
 for(int n=0;n<240;++n){surface::EcologyInput i{.02,480,270,n%4<2,n%3==0,(n%11)/10.,(n%12)-2.};a.player.power=b.player.power=(n%5)/4.;a.combat.unit.flash=b.combat.unit.flash=n%7?0:.05;
  if(n==100){a.access.enter("landed");b.access.enter("landed");}if(n==120){a.access.enter("outside");b.access.enter("outside");}
  ck(surface::grow(a.trees,.02)==cultivation::grow(b.trees,.02),"101 cultivated growth invalidation indices exact");surface::wildlife(a.view(),i);
  const auto&w=b.w;const auto&p=b.player;const auto&access=b.access;
  b.prairie.step(w,b.p.biomes,b.p.plants,i.dt,access.aboard()?access.x:p.x,access.aboard()?access.y:p.y,i.width,i.height,access.x,true,access.free()?std::optional<prairie::Eye>(prairie::Eye{p.x,p.y-p.h*.45}):std::nullopt,prairie::Weather{i.rain&&i.active,i.rain?i.intensity:0},p.power,b.combat.unit.flash>0);
  b.sails.step(w,b.p.biomes,b.trees,b.habitat,b.library,sail::Weather{i.rain&&!i.active&&i.until>=0&&i.until<=4,i.rain&&i.active,i.rain?i.intensity:0},access.free()?std::optional<prairie::Eye>(prairie::Eye{p.x,p.y-p.h*.45}):std::nullopt,sail::Base{access.x,true,std::nullopt},i.dt);
  ck(a.state()==b.state(),"101 fauna/aves/RNG/clocks and tree growth exactly previous App mechanical calls");
 }
 auto before=a.state();for(double v:{-1.,1.01,double(INFINITY),double(NAN)}){auto i=surface::EcologyInput{.02};i.dt=v;bool fail=false;try{surface::wildlife(a.view(),i);}catch(const std::exception&){fail=true;}ck(fail&&a.state()==before,"101 invalid ecosystem timestep rejected without mutation");}
 for(double v:{-.1,1.1,double(NAN)}){auto i=surface::EcologyInput{.02};i.intensity=v;bool fail=false;try{surface::wildlife(a.view(),i);}catch(const std::exception&){fail=true;}ck(fail&&a.state()==before,"101 invalid weather rejected without wildlife mutation");}
 }ck(groups>0&&birds>0,"101 ecological trajectories contain real natural herds and birds");std::cout<<"ENCOUNTER101_ECOLOGY herds="<<groups<<" birds="<<birds<<" ticks=2160\n";}
int main(){try{ck(prior_surface97_cpu101()==0,"101 complete immediate surface97CPU regression");combat101();ecology101();std::cout<<"ENCOUNTER101_CPU_PASS checks="<<checks<<" pointerBits="<<sizeof(void*)*8<<" SHARED_APP_COMBAT_ECOLOGY=1 NO_FREE_JOURNEY_EVA=1\n";return 0;}catch(const std::exception&e){std::cerr<<"ENCOUNTER101_FAIL "<<e.what()<<'\n';return 1;}}

#include "../src/surface_runtime.hpp"
#include <iostream>
#include <sstream>
using namespace vy;
static int checks=0;
static void ck(bool yes,const char*why){++checks;if(!yes)throw std::runtime_error(why);}
struct Fixture97 {
 World w;ship::Access access;ship::Passenger player;water::Flow water,lava;lava::Contact contact;scorch::Marks marks;
 recovery::State rescue;recovery::Vital vital;combat::Field combat;Inventory bag;
 std::vector<float>crust;std::vector<generation::Tree>trees;std::vector<generation::Plant>plants;std::vector<bool>forest;botany::Library library;Rng random{5};drill::Run drill;ecology::Tool flora;heat::Record heat;std::optional<io::Record>iolite;
 Fixture97(){w.seed=12345;w.cols=w.rows=64;w.spawnX=400;w.spawnY=704;w.tiles.assign(4096,0);w.surface.assign(64,704);for(int y=44;y<64;++y)for(int x=0;x<64;++x)w.tiles[y*64+x]=y==63?9:1;w.original=w.tiles;crust=w.surface;water=water::Flow(w);lava=water::Flow(w);lava.lava=true;player.putOnSurface(w,400);access.x=560;access.y=704;rescue.enabled=vital.enabled=true;combat.enabled=true;vital.fall=player.y;}
 surface::Body body(){return {w,access,player,water,lava,contact,marks,rescue,vital,combat,bag,crust};}
 surface::ToolView tool(){return {w,player,bag,trees,plants,forest,library,random,drill,flora,water,lava,heat,iolite};}
 auto yield(){return [](int tile){return tileYield(tile,"normal");};}
 std::string state()const{
  std::ostringstream s;s.precision(17);for(auto n:w.tiles)s<<int(n)<<',';for(auto n:w.surface)s<<n<<',';
  s<<player.x<<','<<player.y<<','<<player.vx<<','<<player.vy<<','<<player.fuel<<','<<player.t<<','<<player.phase<<','<<player.events.jump<<','<<player.events.land<<','<<player.facing<<','<<access.phase<<','<<access.clock<<','<<access.elapsed<<','<<access.fuel<<','<<vital.health<<','<<vital.grace<<','<<vital.fall<<','<<combat.shield.value<<','<<combat.shield.delay<<','<<rescue.phase<<','<<rescue.time<<','<<rescue.serial<<','<<bag.stockEpoch<<','<<random.a<<','<<contact.in<<','<<drill.progress<<','<<drill.swing<<','<<drill.firing<<','<<flora.progress<<','<<flora.stopped;
  for(auto&a:bag.slots)s<<'b'<<a.id<<':'<<a.n<<':'<<a.favorite;for(auto*a:{&water,&lava}){s<<'f'<<a->phase<<a->active.size();for(auto q:a->cells)s<<q.first<<':'<<q.second<<',';}for(auto p:marks.p)s<<p<<',';for(auto&t:trees)s<<t.cut;for(auto&p:plants)s<<p.cut;return s.str();
 }
};
template<class Fn>static void denied97(Fixture97&f,Fn fn){auto b=f.state();bool threw=false;try{fn();}catch(const std::exception&){threw=true;}ck(threw,"97 invalid framing rejected");ck(f.state()==b,"97 rejection precedes mutation");}
int main(){try{
 Fixture97 f;
 for(double dt:{0.,-1.,1.01,std::numeric_limits<double>::infinity(),std::numeric_limits<double>::quiet_NaN()}){
  denied97(f,[&]{surface::move(f.body(),dt,0,false,0,0);});denied97(f,[&]{surface::service(f.body(),dt);});denied97(f,[&]{surface::thermal(f.body(),dt,0);});denied97(f,[&]{surface::finishVitals(f.body(),dt);});denied97(f,[&]{surface::rescue(f.body(),dt);});
  if(dt!=0)denied97(f,[&]{surface::tool(f.tool(),{dt,true,true,400,690,0},f.yield());});
 }
 for(double v:{-1.1,1.1,std::numeric_limits<double>::quiet_NaN()}){
  denied97(f,[&]{surface::move(f.body(),.02,v,false,0,0);});denied97(f,[&]{surface::move(f.body(),.02,0,false,v,0);});denied97(f,[&]{surface::move(f.body(),.02,0,false,0,v);});denied97(f,[&]{surface::thermal(f.body(),.02,v);});denied97(f,[&]{surface::tool(f.tool(),{.02,true,true,400,690,v},f.yield());});
 }
 for(double v:{1e10,std::numeric_limits<double>::infinity(),std::numeric_limits<double>::quiet_NaN()})denied97(f,[&]{surface::tool(f.tool(),{.02,true,true,v,690,0},f.yield());});
 denied97(f,[&]{surface::rescue(f.body(),.1);});
 f.vital.grace=.3;f.combat.shield.value=20;f.combat.shield.delay=.1;surface::service(f.body(),.2);ck(f.vital.grace>.099&&f.vital.grace<.101&&f.combat.shield.value==20&&f.combat.shield.delay==0,"97 shield/grace same delayed service");surface::service(f.body(),.2);ck(f.combat.shield.value==25&&f.vital.grace==0,"97 shield25/s and grace expiry");
 double x=f.player.x;surface::move(f.body(),.1,1,false,0,0);ck(f.player.x>x&&f.access.clock==.1&&f.access.elapsed==.1,"97 free movement advances one ground clock");
 f.access.phase="ready";f.access.hatch=f.access.ramp=0;f.access.pilot=1;f.player.x=f.access.x;f.player.y=f.access.y-24*MODEL_SCALE;x=f.player.x;surface::move(f.body(),.1,1,true,1,-1);ck(f.player.x==x&&f.access.phase=="ready","97 aboard cannot leak free stride");f.access.phase="outside";f.player.putOnSurface(f.w,400);
 // Real drill state machine and atomic tile/bag primitive, not a caller-injected completion.
 int tx=25,ty=43;f.w.tiles[ty*64+tx]=3;int rock=f.bag.count(7);
 std::optional<drill::Target>edited;
 for(int n=0;n<100&&!edited;++n){auto r=surface::tool(f.tool(),{STEP,true,true,408,696,0},f.yield());edited=r.excavated;}
 ck(bool(edited)&&f.w.at(tx,ty)==0&&f.bag.count(7)==rock+1,"97 tool mines exact tile into current bag");
 auto before=f.bag.slots;for(int n=0;n<5;++n)surface::tool(f.tool(),{STEP,true,true,408,696,0},f.yield());ck(f.bag.slots==before,"97 held completion cannot duplicate mined tile");
 // Full inventory denies terrain edits; tile-full is refused silently by the drill predicate, flora-full at the combined reservation.
 f.drill.reset();f.flora.reset();for(auto&s:f.bag.slots)s={6,64,false};f.w.tiles[ty*64+tx]=3;auto r=surface::tool(f.tool(),{1,true,true,408,696,0},f.yield());ck(f.w.at(tx,ty)==3&&!r.excavated,"97 full bag keeps terrain intact");
 surface::tool(f.tool(),{0,false,true,0,0,0},f.yield());ck(!f.drill.stopped,"97 zero-time release is legitimate tool rearm");
 // Actual vegetation selection/collection under 1.8.2 refuses the whole operation when it cannot fit.
 f.w.tiles[ty*64+tx]=0;f.plants.push_back({408,704,"hongo","fiber",0,0});f.drill.reset();f.flora.reset();r={};for(int n=0;n<30&&!r.harvest;++n)r=surface::tool(f.tool(),{STEP,true,true,408,700,0},f.yield());ck(r.harvest&&r.floraOwned&&r.loot.blocked&&!r.loot.changed&&!f.plants[0].cut,"97 1.8.2 full bag refuses plant harvest, plant keeps standing");
 auto rng=f.random.a;f.trees.push_back({408,704,6,38,18,"cactus",0,0,0,2,0});f.forest.push_back(false);f.drill.reset();f.flora.reset();r={};for(int n=0;n<35&&!r.harvest;++n)r=surface::tool(f.tool(),{STEP,true,true,408,682,0},f.yield());ck(r.harvest&&r.harvest->tree&&r.loot.blocked&&!r.loot.changed&&!f.trees[0].cut&&f.random.a==rng,"97 1.8.2 full tree bag refuses the cut, no seed RNG roll");
 f.drill.firing=f.flora.firing=true;r=surface::tool(f.tool(),{.1,true,true,408,690,0,false,false},f.yield());ck(!r.firing&&!f.drill.firing&&!f.flora.firing,"97 closed access cancels tools before edits");
 // Borrowed ice callback remains valid after its factory returns (ASan covers lifetime).
 auto breaker=surface::iceBreaker(f.w,f.water);ck(!breaker(400,704,16,650),"97 no invented ice break");
 // Coupled flow/frost/scorch and lava entry use the SAME world/player as movement.
 {Fixture97 wet;wet.player.y=700;wet.player.onGround=false;wet.lava.put(43*64+25,8);wet.vital.health=100;ck(surface::thermal(wet.body(),.1,0)&&wet.contact.in&&wet.vital.health<99,"97 actual lava entry damages and records contact");double hp=wet.vital.health;ck(!surface::thermal(wet.body(),.1,0)&&wet.vital.health<hp,"97 sustained contact no repeated entry report");wet.access.phase="ready";hp=wet.vital.health;ck(!surface::thermal(wet.body(),.1,0)&&!wet.contact.in&&wet.vital.health==hp,"97 cabin protects thermal contact");water::validateLiquids(wet.w,wet.water,wet.lava);}
 {Fixture97 loss;loss.bag.add(7,4);loss.player.events.land=true;loss.vital.fall=loss.player.y-13*TILE;loss.vital.health=2;auto v=surface::finishVitals(loss.body(),STEP);ck(v.fallDamage==15&&v.sealed&&loss.rescue.phase==1&&loss.rescue.rows.size()==1&&loss.bag.used()==0,"97 fatal fall seals exactly one current load");auto id=loss.rescue.rows[0].id;loss.player.events={};v=surface::finishVitals(loss.body(),STEP);ck(!v.sealed&&loss.rescue.rows.size()==1&&loss.rescue.rows[0].id==id,"97 sealed load cannot duplicate");
  surface::RescueResult progress;for(int n=0;n<3;++n){auto q=surface::rescue(loss.body(),.5);progress.restored=progress.restored||q.restored;}
  ck(progress.restored&&loss.rescue.phase==2&&loss.vital.health==100&&loss.player.fuel==100&&loss.access.free(),"97 actual base recovery restores body not sealed stock");auto q=surface::rescue(loss.body(),.7);ck(q.ready&&loss.rescue.phase==0&&loss.vital.grace==3&&loss.bag.used()==0&&loss.rescue.rows.size()==1,"97 recovery ready leaves load sealed, grace3");recovery::requirePair(loss.rescue,loss.vital,&loss.bag);
 }
 std::cout<<"SURFACE97_CPU_PASS checks="<<checks<<" pointerBits="<<sizeof(void*)*8<<" NO_SDL=1\n";return 0;
}catch(const std::exception&e){std::cerr<<"SURFACE97_CPU_FAIL "<<e.what()<<'\n';return 1;}}

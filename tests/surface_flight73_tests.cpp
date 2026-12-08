#include "../src/surface_flight_owner.hpp"
#include <fstream>
#include <iostream>
#include <sstream>
using namespace vy;using Owner=expedition::SurfaceFlight;
static long checks=0,rejections=0;static void ck(bool b,const char*s){++checks;if(!b)throw std::runtime_error(s);}
template<class Fn>static void bad(Fn fn){bool fail=false;try{fn();}catch(const std::exception&){fail=true;}ck(fail,"missing rejection");++rejections;}
static std::string read(const std::string&n){std::ifstream in(n,std::ios::binary);return {std::istreambuf_iterator<char>(in),{}};}
static std::string stamp(const Owner&o){auto&s=o.ship();auto&p=o.passenger();std::ostringstream out;out<<std::setprecision(17)<<s.phase<<' '<<s.x<<' '<<s.y<<' '<<s.vx<<' '<<s.vy<<' '<<s.fuel<<' '<<s.altitude<<' '<<s.targetY<<' '<<s.elapsed<<' '<<s.clock<<' '<<s.inOrbit<<' '<<s.emergency<<' '<<p.x<<' '<<p.y<<' '<<p.t<<' '<<p.fuel;return out.str();}
// Establish explicit test placement through the EXISTING native serializer/loader.
// Not a new gameplay teleport or change to App/slot recipes.
static std::string atDoor(const std::string&raw){auto r=parsePrototype(raw);auto planet=planetForRecord(r);Player p;p.spawn(planet.world);int bag[5]{};SaveMeta m;applyPrototype(r,planet.world,p,bag,&m);auto eva=m.access->passenger(p);eva.putOnSurface(planet.world,ship::foot(planet.world,m.access->access.x));m.access=ship::AccessState::capture(m.access->access,eva);return serializePrototype(planet.world,eva,bag,&m);}
int main(){try{long tours=0,replays=0,orbitChecks=0;for(int version=24;version<=29;++version){
 auto raw=read("reference/handoff-native-072/native"+std::to_string(version)+".vyn");auto original=Owner::open(raw);auto parsed=parsePrototype(raw);ck(original->passenger().x==parsed.x&&original->passenger().y==parsed.y&&original->passenger().fuel==parsed.fuel,"aware loader preserves actual player position/fuel");ck(!original->orbit()&&!original->ship().canNavigate(),"historical cabin/surface never implies orbit");
 auto near=atDoor(raw);auto o=Owner::open(near);auto foreign=Owner::open(near);auto foreignPoint=foreign->checkpoint();ck(!o->restore(foreignPoint),"foreign checkpoint denied");auto epoch=o->checkpoint();auto tiles=o->world().tiles;auto surface=o->world().surface;auto rawSaved=o->retainedSurface();auto inv=*o->retainedMeta().inventory;auto hold=*o->retainedMeta().cargoHold;const auto*worldAddress=&o->world();
 ck(!o->primary(),"outside cannot ignite");ck(o->context(),"board real door");
 for(int t=0;t<1000&&!o->ship().seated();++t)o->step(.025);
 ck(o->ship().phase=="ready"&&!o->orbit(),"physical boarding/closing required, still noorbit");ck(o->primary(),"ignite from actual ready cabin");
 auto verify=[&](){ck(o->retainedSurface()==rawSaved&&o->world().tiles==tiles&&o->world().surface==surface&&&o->world()==worldAddress,"no rebuild or edits to terrain during flight; same allocation");for(size_t k=0;k<inv.slots.size();++k){auto&a=inv.slots[k];auto&b=o->retainedMeta().inventory->slots[k];ck(a.id==b.id&&a.n==b.n&&a.favorite==b.favorite,"no backpack duplication/consumption by flight");}for(size_t k=0;k<hold.slots.size();++k){auto&a=hold.slots[k];auto&b=o->retainedMeta().cargoHold->slots[k];ck(a.id==b.id&&a.n==b.n&&a.favorite==b.favorite,"no cargo mutation");}};
 for(int t=0;t<2500&&!o->ship().inOrbit;++t){auto before=stamp(*o);if(t%127==0){for(double dt:{0.,-1.,1.00001,std::numeric_limits<double>::quiet_NaN(),std::numeric_limits<double>::infinity()})bad([&]{o->step(dt,0,-1);});bad([&]{o->step(.01,1.0001,0);});bad([&]{o->step(.01,0,std::numeric_limits<double>::quiet_NaN());});ck(stamp(*o)==before,"invalid inputs never partially publish");}
  if(t%83==0){auto point=o->checkpoint();for(int k=0;k<5;++k)o->step(.025,0,-1);auto future=stamp(*o);ck(o->restore(point),"own flight checkpoint");for(int k=0;k<5;++k)o->step(.025,0,-1);ck(stamp(*o)==future,"mixed phase continuation exact without reconstructing world");++replays;}else o->step(.025,0,-1);
  if(!o->ship().inOrbit)ck(!o->orbit(),"no orbital presence below physical threshold");
 }
 ck(o->ship().canNavigate()&&o->ship().altitude>=ship::SPACE_ALT,"physical ascent reaches real orbit");auto actual=o->orbit();if(version==24)ck(!actual,"unlinked native24 never gets fabricated system/G00");else{ck(actual&&actual->body==parsed.meta.origin->body&&actual->systemSeed==parsed.meta.origin->systemSeed&&actual->altitude==o->ship().altitude,"authentic origin body/system from same owner flight");++orbitChecks;}
 verify();double fuel=o->ship().fuel;for(int k=0;k<100;++k)o->step(.025);ck(o->ship().fuel>fuel,"original high idle fuel recovery vs powered ascent");verify();
 ck(o->primary(),"real braking from orbit");ck(!o->orbit(),"braking immediately revokes current navigation view");
 for(int t=0;t<4000&&!o->ship().seated();++t)o->step(.025);
 ck(o->ship().phase=="landed"&&o->ship().altitude==0&&!o->ship().inOrbit&&!o->orbit(),"full assisted descent/flare/touchdown returns surface");ck(o->context(),"exit only on settled gear engines");for(int k=0;k<500&&!o->ship().free();++k)o->step(.025);ck(o->ship().free()&&o->passenger().onGround,"disembark returns EVA to real support");verify();
 auto before=stamp(*o);for(auto&broken:std::vector<std::string>{"",near.substr(0,near.size()/2),near+"garbage",std::string(4*1024*1024+1,'x')}){bad([&]{Owner::replace(o,broken);});ck(stamp(*o)==before&&&o->world()==worldAddress,"malformed replacement leaves entire owner intact");}
 o->reset();ck(!o->restore(epoch)&&!o->orbit()&&o->ship().phase=="outside","reset revokes checkpoint epoch and any current orbital presence");verify();++tours;
 }
 std::cout<<"SURFACE_FLIGHT73_PASS nativeVersions=24to29 tours="<<tours<<" physicalLinkedOrbits="<<orbitChecks<<" checkpointReplays="<<replays<<" rejectedInputs="<<rejections<<" checks="<<checks<<" SAME_EDITED_WORLD_ALLOCATION=1 NO_NEW_DISK_FORMAT_OR_APP_SCENE=1\n";
}catch(const std::exception&e){std::cerr<<"SURFACE_FLIGHT73_FAIL "<<e.what()<<'\n';return 1;}}

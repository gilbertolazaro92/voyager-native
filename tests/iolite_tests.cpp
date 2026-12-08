#include "../src/iolite_surface.hpp"
#include "../src/harvest.hpp"
#include <iostream>
using namespace vy;
int main(){try{
 size_t checks=0,bodies=0,veins=0,moons=0;std::set<int>yields,variants;std::set<std::string>types;
 auto ck=[&](bool b,const char*m){++checks;if(!b)throw std::runtime_error(m);};auto bad=[&](auto f){bool caught=false;try{f();}catch(const std::exception&){caught=true;}ck(caught,"invalid iolite accepted");};
 for(uint32_t i=0;i<128;++i){uint32_t seed=i<64?i:i*0x9e3779b9u;for(auto&id:catalog::originChoices(seed)){
  if(id.empty()){continue;}auto o=catalog::selectedOrigin(seed,id);auto p=catalog::originPlanet(o);auto b=catalog::originBody(o);++bodies;moons+=b.kind=="luna";types.insert(b.type);auto terrain=p.world.tiles;double berth=ship::berth(p.world,p.trees,p.world.spawnX+6*TILE);heat::Record hot;auto w=p.world;if(b.type=="scorched"){hot.enabled=true;hot.veins=heat::survey(w,p.heights,berth,p.options.baseWidth);}auto r=io::generate(p,o,berth,hot);io::validate(r,p,o,berth,hot);ck(p.world.tiles==terrain,"generation pure");
  auto q=p;heat::install(q.world,hot);auto expected=field::seedVeins(q,catalog::makeSystem(seed),horizons::Surface{b,b.width},berth,std::nullopt);ck(r.veins.size()==expected.size(),"reuse field quota");io::install(w,r);ck(w.tiles==q.world.tiles&&w.original==p.world.original,"overlay exact, identity untouched");
  std::ostringstream out;io::write(out,r);std::istringstream in(out.str());auto decoded=io::read(in,w);io::validate(decoded,p,o,berth,hot);std::ostringstream replay;io::write(replay,decoded);ck(replay.str()==out.str(),"codec exact");int units=field::amountOfVein(b);yields.insert(units);
  for(auto&v:r.veins){++veins;variants.insert(v.variant);ck(std::abs(wrapDelta(berth,v.x,w.width()))>=325&&std::abs(wrapDelta(w.spawnX,v.x,w.width()))>=260,"landing spawn reservations");for(auto&h:hot.veins)ck(h.tx!=v.tx||h.ty!=v.ty,"thermal deposit preserved");ck(w.at(v.tx,v.ty)==14,"tile installed");double top=w.surfaceAt(v.x);ck(bool(io::facet(w,r,v.x,top-5)),"facet exposed");ck(!io::facet(w,r,v.x,top-16),"facet vertical bound");Inventory bag;ck(mineToInventory(w,bag,{v.tx,v.ty,14},units)==14&&bag.count(4)==units,"atomic yield");ck(!io::facet(w,r,v.x,top-5),"mined facet gone");}
  if(!r.veins.empty()){auto wrong=r;wrong.veins[0].variant=(wrong.veins[0].variant+1)%3;bad([&]{io::validate(wrong,p,o,berth,hot);});wrong=r;wrong.veins.push_back(wrong.veins[0]);bad([&]{io::shape(wrong,w);});wrong=r;wrong.veins[0].x+=1;bad([&]{io::shape(wrong,w);});}
 }}
 for(auto text:{"IOLITE27 1 257","IOLITE27 2 0","IOLITE27 1 -1","IOLITE27 1 1 0 0","IOLITE27 1 1 -1 2 2 0"})bad([&]{std::istringstream in(text);io::read(in,World{});});
 auto o=catalog::selectedOrigin(11,"");auto p=catalog::originPlanet(o);bad([&]{io::generate(p,o,ship::berth(p.world,p.trees,p.world.spawnX+6*TILE),{});});
 ck(veins>0&&moons>0&&types.size()==4&&variants.size()==3&&yields==std::set<int>{2,4},"coverage");
 std::cout<<"IOLITE62_CPU_PASS seeds=128 bodies="<<bodies<<" veins="<<veins<<" checks="<<checks<<" moons="<<moons<<" types="<<types.size()<<" yields=2,4 variants=3\n";
}catch(const std::exception&e){std::cerr<<"IOLITE62_CPU_FAIL "<<e.what()<<'\n';return 1;}}

#include "../src/state.hpp"
#include "../src/catalog_console.hpp"
#include <iostream>
using namespace vy;
int main(){try{
 size_t checks=0,bodies=0,found=0,empty=0,wheels=0,drones=0,forts=0;int maxRoster=0;
 auto ck=[&](bool b,const char*m){++checks;if(!b)throw std::runtime_error(m);};auto bad=[&](auto f){bool caught=false;try{f();}catch(const std::exception&){caught=true;}ck(caught,"invalid meadow accepted");};
 for(uint32_t seed=0;seed<1024;++seed)for(auto&id:catalog::originChoices(seed)){
  if(id.empty()){continue;}
  auto o=catalog::selectedOrigin(seed,id);if(!meadow::available(o))continue;
  ++bodies;auto b=catalog::originBody(o);auto p=catalog::originPlanet(o);auto pristine=p.world.tiles;double landing=ship::berth(p.world,p.trees,p.world.spawnX+6*TILE);heat::Record hot;auto ore=io::generate(p,o,landing,hot);auto r=meadow::generate(p,o,landing,hot,ore);meadow::validate(r,p,o,landing,hot,ore);ck(p.world.tiles==pristine,"generation pure");auto roster=catalog::surfaceRoster(p,landing,o);size_t n=roster.size();meadow::append(roster,r);meadow::checkRoster(roster,p,o,landing,r);/*283 capacidad 41: roster fortaleza danger-1 lleno (40) + vigía*/ck(roster.size()==n+int(bool(r.plan))&&roster.size()<=41,"exact once capacity");maxRoster=std::max(maxRoster,int(roster.size()));forts+=b.fortress.value_or(false);
  auto surface=p;io::install(surface.world,ore);prairie::Life fauna;fauna.reset(p,landing);std::vector<prairie::Site>sites;for(auto&g:fauna.groups)sites.push_back(g.site);auto original=watch::plan(b,surface,{landing,ship::foot(surface.world,landing)},sites);ck(bool(original)==bool(r.plan)&&(!original||meadow::same(*original,*r.plan)),"original plan with actual geology/sites");
  std::ostringstream out;out<<std::setprecision(17);meadow::write(out,r);std::istringstream in(out.str());auto copy=meadow::read(in);meadow::validate(copy,p,o,landing,hot,ore);std::ostringstream again;again<<std::setprecision(17);meadow::write(again,copy);ck(out.str()==again.str(),"codec exact including absence");combat::Field f;f.enabled=f.patrolEnabled=true;f.robots=roster;f.validate(surface.world,true,41);
  survey::Console c;c.show(seed,o,std::vector<std::string>{});ck(c.meadowReading()==watch::Reading::None,"saved empty is absence not possibility");std::vector<std::string>ids;for(auto&a:roster)ids.push_back(a.id);c.show(seed,o,ids);ck(c.meadowReading()==(r.plan?watch::Reading::Yes:watch::Reading::None),"catalogue uses actual saved roster");
  if(r.plan){++found;wheels+=r.plan->wheel;drones+=!r.plan->wheel;ck(meadow::same(*r.plan,*original),"exact original geometry");auto before=roster;bad([&]{meadow::append(roster,r);});ck(roster.size()==before.size(),"duplicate append atomic");auto corrupt=r;corrupt.plan->siteTx++;bad([&]{meadow::validate(corrupt,p,o,landing,hot,ore);});corrupt=r;corrupt.plan.reset();bad([&]{meadow::validate(corrupt,p,o,landing,hot,ore);});auto changed=roster;changed.back().id="D/pradera/FAKE";bad([&]{meadow::checkRoster(changed,p,o,landing,r);});for(auto&a:f.robots){a.hp=0;a.state=2;f.drop(surface.world,a,a.id);}f.validate(surface.world,true,41);c.show(seed,o,ids);ck(c.meadowReading()==watch::Reading::Yes,"dead watch remains confirmed history");
  }else{++empty;ck(roster.size()==n,"absence adds nothing");}
 }
 for(auto raw:{"MEADOW28 2 0","MEADOW28 1 2","MEADOW28 1 -1","MEADOW28 1 1 D/pradera/0 2 0 0 0 0","MEADOW28 1 1 D/pradera/0 0 0 0 0 -1"})bad([&]{std::istringstream in(raw);meadow::read(in);});
 auto o=catalog::selectedOrigin(11,"");ck(!meadow::available(o),"recommended excluded");auto p=catalog::originPlanet(o);bad([&]{meadow::generate(p,o,0,{},{});});
 ck(found&&empty&&wheels&&drones&&forts,"natural coverage presence/absence/both families/fortress");std::cout<<"MEADOW63_CPU_PASS seeds=1024 bodies="<<bodies<<" watches="<<found<<" absent="<<empty<<" wheels="<<wheels<<" drones="<<drones<<" forts="<<forts<<" maxRoster="<<maxRoster<<" checks="<<checks<<'\n';
}catch(const std::exception&e){std::cerr<<"MEADOW63_CPU_FAIL "<<e.what()<<'\n';return 1;}}

#pragma once
#include "vestige_sites.hpp"
#include "vesperite.hpp"
#include "probe_surface.hpp"
#include "meadow_surface.hpp"
namespace vy::home197 {
// Immutable NATIVE reservation snapshot. No Web fieldLayout/Selene, no actor
// tick, cuts, inventory or persisted world. Shared by placement and host probes.
inline field::Prepared snapshot(const generation::Planet&base,const catalog::Origin&o,double berth,const heat::Record&hot,const io::Record&ore,const vesper::Record&geo){
 field::Prepared p{base,{}};auto&f=p.layout;f.shipX=berth;f.doorFoot=ship::foot(base.world,berth);f.birth=berth;f.ramp=f.doorFoot;
 f.veins=ore.veins;f.heatVeins=hot.veins;f.robots=catalog::surfaceRoster(base,berth,o);
 if(probes::available(o)){f.post=probes::place(base,o,berth);f.robots=probes::roster(base,o,berth);}
 if(base.options.type=="garden"){f.fauna.emplace();f.fauna->reset(base,berth);if(meadow::available(o)){auto m=meadow::generate(base,o,berth,hot,ore);meadow::append(f.robots,m);}}
 heat::install(p.planet.world,hot);io::install(p.planet.world,ore);vesper::install(p.planet.world,geo);return p;
}
inline bool eligible(const catalog::Celestial&b){return (b.kind=="planeta"||b.kind=="luna")&&!b.fortress.value_or(false);}
inline horizons::System system(const catalog::Origin&o){
 auto raw=catalog::originSystem(o);horizons::System s{raw,{}};s.catalogue.bodies.clear();
 for(const auto&b:raw.bodies)if(eligible(b)){s.catalogue.bodies.push_back(b);s.bases.push_back(b.width);}return s;
}
inline field::Prepared baseSnapshot(catalog::Origin o,const catalog::Celestial&b){
 if(!eligible(b))throw std::runtime_error("Deferred body cannot host an ordinary vestige");
 o.body=b.id;o.surfaceWidth=b.width;auto base=catalog::originPlanet(o);double berth=ship::berth(base.world,base.trees,base.world.spawnX+6*TILE);heat::Record hot;
 if(base.options.type=="scorched"){hot.enabled=true;auto w=base.world;hot.veins=heat::survey(w,base.heights,berth,base.options.baseWidth);}
 auto ore=io::generate(base,o,berth,hot);auto geo=vesper::generate(base,o,berth,hot,ore);return snapshot(base,o,berth,hot,ore,geo);
}
// Original1750 preference/fallback order, with the explicitly deferred bodies
// removed. Callback returns base-width native snapshots, independent of visits.
template<class Terrain>vestiges::Hosts select(const horizons::System&sys,Terrain terrain){
 auto preferred=vestiges::sponsors(sys);vestiges::Hosts chosen;
 for(const auto&k:vestiges::KINDS){std::vector<size_t> order;auto it=preferred.find(k.name);
  if(it!=preferred.end())for(size_t i=0;i<sys.catalogue.bodies.size();++i)if(sys.catalogue.bodies[i].id==it->second)order.push_back(i);
  for(size_t i=0;i<sys.catalogue.bodies.size();++i)if(order.empty()||i!=order.front())order.push_back(i);
  for(size_t i:order){auto&p=terrain(i);vestiges::Context c{sys,sys.catalogue.bodies[i].id,p};if(vestiges::canHost(c,k.name,chosen)){chosen[k.name]=c.id;break;}}
 }return chosen;
}
inline vestiges::Hosts hosts(const catalog::Origin&o,field::Prepared&live){
 if(!o.stellar||o.stellar->star!=0||o.recipe!=2||!o.surfaceWidth)throw std::runtime_error("Home vestiges require an explicit G00 first visit");
 auto sys=system(o);std::map<std::string,field::Prepared> staged;
 return select(sys,[&](size_t i)->field::Prepared&{const auto&b=sys.catalogue.bodies.at(i);
  if(b.id==o.body&&live.planet.world.cols==b.width)return live;
  auto it=staged.find(b.id);if(it!=staged.end())return it->second;
  return staged.emplace(b.id,baseSnapshot(o,b)).first->second;
 });
}
} // namespace vy::home197

#pragma once
#include "iolite_surface.hpp"
#include "catalog_surface_game.hpp"
namespace vy::meadow {
// Native28: explicit opt-in, even a computed absence is owned and persisted.
// Shares native27 geology; never regenerates actors during a historical load.
struct Record {std::optional<watch::Plan> plan;};
inline bool available(const catalog::Origin&o){auto b=catalog::originBody(o);return o.recipe==2&&b.kind=="planeta"&&b.type=="garden"&&b.danger==1;}
inline Record generate(const generation::Planet&base,const catalog::Origin&o,double berth,const heat::Record&hot,const io::Record&ore){
 if(!available(o))throw std::runtime_error("Meadow watch needs selected garden risk1");
 io::validate(ore,base,o,berth,hot);auto p=base;heat::install(p.world,hot);io::install(p.world,ore);
 prairie::Life fauna;fauna.reset(base,berth);std::vector<prairie::Site>sites;for(auto&g:fauna.groups)sites.push_back(g.site);
 return {watch::plan(catalog::originBody(o),p,{berth,ship::foot(p.world,berth)},sites)};
}
inline bool same(const watch::Plan&a,const watch::Plan&b){return a.id==b.id&&a.wheel==b.wheel&&a.base==b.base&&a.floor==b.floor&&a.phase==b.phase&&a.siteTx==b.siteTx;}
inline void validate(const Record&r,const generation::Planet&base,const catalog::Origin&o,double berth,const heat::Record&hot,const io::Record&ore){
 auto expected=generate(base,o,berth,hot,ore);if(bool(r.plan)!=bool(expected.plan)||(r.plan&&!same(*r.plan,*expected.plan)))throw std::runtime_error("Meadow watch site/absence mismatch");
}
//283 Capacidad de catálogo 41: con los cupos JS de la 280, una fortaleza danger-1
//llena su roster (40) y la vigía de pradera es la unidad 41 (addMeadowWatch no topa).
inline void append(std::vector<combat::Robot>&roster,const Record&r){
 if(!r.plan)return;
 for(auto&a:roster)if(a.id==r.plan->id)throw std::runtime_error("Duplicate meadow watch owner");
 auto next=roster;next.push_back(watch::instantiate(*r.plan));if(next.size()>41)throw std::runtime_error("Meadow watch exceeds catalogue capacity");roster.swap(next);
}
inline void checkRoster(const std::vector<combat::Robot>&actual,const generation::Planet&base,const catalog::Origin&o,double berth,const Record&r){
 auto roster=catalog::surfaceRoster(base,berth,o);append(roster,r);if(roster.size()!=actual.size())throw std::runtime_error("Meadow roster count mismatch");
 for(size_t i=0;i<roster.size();++i){const auto&a=roster[i],&b=actual[i];if(a.id!=b.id||a.wheel!=b.wheel||a.cave!=b.cave||a.base!=b.base||a.floor!=b.floor||a.phase!=b.phase||a.y0!=b.y0)throw std::runtime_error("Meadow roster ownership mismatch");}
}
inline void checkHabitat(const prairie::Life&life,const generation::Planet&base,double berth,const Record&r){
 prairie::Life expected;expected.reset(base,berth);if(!life.enabled||life.pocketTx||life.groups.size()!=expected.groups.size())throw std::runtime_error("Meadow habitat mismatch");
 bool site=!r.plan;for(size_t i=0;i<life.groups.size();++i){if(life.groups[i].site.tx!=expected.groups[i].site.tx)throw std::runtime_error("Meadow territory mismatch");if(r.plan&&life.groups[i].site.tx==r.plan->siteTx)site=true;}if(!site)throw std::runtime_error("Meadow watch missing owned territory");
}
inline void write(std::ostream&out,const Record&r){
 out<<"MEADOW28 1 "<<bool(r.plan)<<'\n';if(r.plan){auto&p=*r.plan;out<<p.id<<' '<<p.wheel<<' '<<p.base<<' '<<p.floor<<' '<<p.phase<<' '<<p.siteTx<<'\n';}
}
inline Record read(std::istream&in){
 std::string tag;int rev,has;Record r;if(!(in>>tag>>rev>>has)||tag!="MEADOW28"||rev!=1||(has!=0&&has!=1))throw std::runtime_error("Invalid meadow header");
 if(has){watch::Plan p;int wheel;if(!(in>>p.id>>wheel>>p.base>>p.floor>>p.phase>>p.siteTx)||p.id.size()>32||(wheel!=0&&wheel!=1)||!std::isfinite(p.base)||!std::isfinite(p.floor)||!std::isfinite(p.phase)||p.base<0||p.floor<0||p.phase<0||p.phase>=combat::PI*2||p.siteTx<0||p.siteTx>=4096)throw std::runtime_error("Invalid meadow row");p.wheel=wheel;r.plan=p;}return r;
}
} // namespace vy::meadow

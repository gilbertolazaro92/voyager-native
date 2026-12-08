#pragma once
#include "iolite_surface.hpp"
#include "catalog_surface_game.hpp"
namespace vy::probes {
// Native29 explicit dry-planet encounter policy. Absence is a record, not a load-time invitation.
struct Site {double base=0,phase=0;bool sleeping=false;};
struct Record {std::optional<Site> site;};
inline bool available(const catalog::Origin&o){auto b=catalog::originBody(o);return o.recipe==2&&b.kind=="planeta"&&(b.type=="scorched"||b.type=="frozen");}
inline std::optional<combat::Post> place(const generation::Planet&base,const catalog::Origin&o,double berth){
 catalog::validateOrigin(o,identify(base));if(!available(o))throw std::runtime_error("Probe policy requires selected dry planet");
 auto p=combat::place(base,ship::foot(base.world,berth));if(p)p->sleeping=catalog::originBody(o).danger!=2;return p;
}
inline Record generate(const generation::Planet&base,const catalog::Origin&o,double berth,const heat::Record&hot,const io::Record&ore){
 io::validate(ore,base,o,berth,hot);auto p=place(base,o,berth);return {p?std::optional<Site>{{p->base,p->phase,p->sleeping}}:std::nullopt};
}
inline std::vector<combat::Robot> roster(const generation::Planet&base,const catalog::Origin&o,double berth){
 auto p=place(base,o,berth);return field::createRoster(base.world,catalog::originBody(o),ship::foot(base.world,berth),p);
}
inline void validate(const Record&r,const generation::Planet&base,const catalog::Origin&o,double berth,const heat::Record&hot,const io::Record&ore){
 auto expected=generate(base,o,berth,hot,ore);if(bool(r.site)!=bool(expected.site)||(r.site&&(r.site->base!=expected.site->base||r.site->phase!=expected.site->phase||r.site->sleeping!=expected.site->sleeping)))throw std::runtime_error("Probe policy site/absence mismatch");
}
inline void checkField(const Record&r,const generation::Planet&base,const catalog::Origin&o,double berth,const combat::Field&f){
 auto expected=place(base,o,berth);if(!f.enabled||!f.patrolEnabled||bool(r.site)!=bool(f.post)||bool(expected)!=bool(r.site))throw std::runtime_error("Probe field presence mismatch");
 if(f.post){auto&a=*f.post;auto&b=*expected;if(a.base!=b.base||a.phase!=b.phase||a.sleeping!=b.sleeping)throw std::runtime_error("Probe field identity mismatch");if(a.sleeping&&a.y!=b.y)throw std::runtime_error("Sleeping probe height mismatch");}
 auto robots=roster(base,o,berth);if(robots.size()!=f.robots.size())throw std::runtime_error("Probe reserved roster count mismatch");
 for(size_t i=0;i<robots.size();++i){auto&a=robots[i];auto&b=f.robots[i];if(a.id!=b.id||a.wheel!=b.wheel||a.cave!=b.cave||a.base!=b.base||a.floor!=b.floor||a.phase!=b.phase||a.y0!=b.y0)throw std::runtime_error("Probe reserved roster ownership mismatch");}
 if(f.post&&f.post->sleeping)for(auto&q:f.loot)if(q.owner=="puesto")throw std::runtime_error("Sleeping probe cannot pay loot");
}
inline void write(std::ostream&out,const Record&r){out<<"PROBES29 1 "<<bool(r.site)<<'\n';if(r.site)out<<r.site->base<<' '<<r.site->phase<<' '<<r.site->sleeping<<'\n';}
inline Record read(std::istream&in){
 std::string tag;int rev,has;Record r;if(!(in>>tag>>rev>>has)||tag!="PROBES29"||rev!=1||(has!=0&&has!=1))throw std::runtime_error("Invalid probes29 header");
 if(has){Site s;int sleep;if(!(in>>s.base>>s.phase>>sleep)||!std::isfinite(s.base)||!std::isfinite(s.phase)||s.base<0||s.phase<0||s.phase>=combat::PI*2||(sleep!=0&&sleep!=1))throw std::runtime_error("Invalid probe site row");s.sleeping=sleep;r.site=s;}return r;
}
} // namespace vy::probes

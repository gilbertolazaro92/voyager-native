#pragma once
#include <iomanip>
#include "vestige_sites.hpp"
#include "vesperite.hpp"
#include "probe_surface.hpp"
#include "meadow_surface.hpp"
namespace vy::ruins {
// Native31 owns immutable exterior geometry only. No chest, guard, credits,
// remote receipt, interior permission or stock is hidden in a site record.
struct Record {std::vector<vestiges::Site> sites;};
inline void write(std::ostream&out,const Record&r){
 out<<"VESTIGES31 1 "<<r.sites.size()<<'\n';
 for(const auto&q:r.sites){out<<q.kind<<' '<<q.tx<<' '<<q.ty<<' '<<q.x<<' '<<q.y<<' '<<q.doorX<<' '<<q.door<<' '<<bool(q.clueX)<<' '<<q.clueX.value_or(0)<<' '<<q.clueY.value_or(0)<<' '<<q.shaftY.value_or(0)<<' '<<q.feet.size();for(auto v:q.feet)out<<' '<<v;out<<' '<<q.cut.size();for(auto p:q.cut)out<<' '<<p[0]<<' '<<p[1];out<<'\n';}
}
inline std::string text(const Record&r){std::ostringstream out;out<<std::setprecision(17);write(out,r);return out.str();}
inline void shape(const Record&r,const World&w){
 if(r.sites.size()>8)throw std::runtime_error("Too many exterior vestiges");std::set<int>cols;
 for(const auto&q:r.sites){
  bool lab=q.kind=="lab";if((!lab&&q.kind!="dome")||q.tx<0||q.tx>=w.cols||q.ty<0||q.ty>=w.rows||q.x!=(q.tx+.5)*TILE||!cols.insert(q.tx).second||q.feet.size()!=(lab?4u:0u)||q.cut.size()>6||bool(q.clueX)==lab||bool(q.clueY)==lab||bool(q.shaftY)==lab)throw std::runtime_error("Invalid exterior shape");
  for(double v:{q.x,q.y,q.doorX,q.door,q.clueX.value_or(0),q.clueY.value_or(0),q.shaftY.value_or(0)})if(!std::isfinite(v)||v<0||v>std::max(w.width(),w.height()))throw std::runtime_error("Unbounded exterior geometry");
  for(double v:q.feet)if(!std::isfinite(v)||v<0||v>w.height())throw std::runtime_error("Invalid exterior foot");
  std::set<int>cut;for(auto p:q.cut)if(p[0]<0||p[0]>=w.cols||p[1]<0||p[1]>=w.rows||!cut.insert(p[1]*w.cols+p[0]).second)throw std::runtime_error("Invalid exterior cut");
 }
}
inline Record read(std::istream&in,const World&w){
 std::string tag;int rev;size_t n;Record r;if(!(in>>tag>>rev>>n)||tag!="VESTIGES31"||rev!=1||n>8)throw std::runtime_error("Invalid native31 exterior header");
 for(size_t i=0;i<n;++i){vestiges::Site q;int clue;double x,y,z;size_t feet,cuts;
  if(!(in>>q.kind>>q.tx>>q.ty>>q.x>>q.y>>q.doorX>>q.door>>clue>>x>>y>>z>>feet)||(clue!=0&&clue!=1)||feet>4)throw std::runtime_error("Invalid exterior row");
  if(clue){q.clueX=x;q.clueY=y;q.shaftY=z;}else if(x||y||z)throw std::runtime_error("Noncanonical exterior clue");
  for(size_t j=0;j<feet;++j){double v;if(!(in>>v))throw std::runtime_error("Missing exterior foot");q.feet.push_back(v);}if(!(in>>cuts)||cuts>6)throw std::runtime_error("Invalid exterior cuts");
  for(size_t j=0;j<cuts;++j){std::array<int,2>p;if(!(in>>p[0]>>p[1]))throw std::runtime_error("Missing exterior cut");q.cut.push_back(p);}q.id=q.kind+":"+std::to_string(q.tx)+":"+std::to_string(q.ty);r.sites.push_back(std::move(q));
 }shape(r,w);return r;
}
// Original placement over the NATIVE immutable reservation snapshot. Do not
// import Web fieldLayout, absent Selene/outposts, or mutable live flora/robots.
inline Record generate(const generation::Planet&base,const catalog::Origin&o,double berth,const heat::Record&hot,const io::Record&ore,const vesper::Record&geo){
 if(!o.stellar||!o.surfaceWidth||o.recipe!=2)throw std::runtime_error("Exteriors require explicit profiled first visit");
 auto raw=catalog::originSystem(o);horizons::System sys{raw,{}};for(auto&b:raw.bodies)sys.bases.push_back(b.width);for(auto&b:sys.catalogue.bodies)if(b.id==o.body)b.width=base.world.cols;
 field::Prepared p{base,{}};auto&f=p.layout;f.shipX=berth;f.doorFoot=ship::foot(base.world,berth);f.birth=berth;f.ramp=f.doorFoot;
 f.veins=ore.veins;f.heatVeins=hot.veins;
 f.robots=catalog::surfaceRoster(base,berth,o);
 if(probes::available(o)){f.post=probes::place(base,o,berth);f.robots=probes::roster(base,o,berth);}
 if(base.options.type=="garden"){f.fauna.emplace();f.fauna->reset(base,berth);if(meadow::available(o)){auto m=meadow::generate(base,o,berth,hot,ore);meadow::append(f.robots,m);}}
 heat::install(p.planet.world,hot);io::install(p.planet.world,ore);vesper::install(p.planet.world,geo);
 return {vestiges::placeVestiges({sys,o.body,p})};
}
inline void validate(const Record&r,const generation::Planet&base,const catalog::Origin&o,double berth,const heat::Record&hot,const io::Record&ore,const vesper::Record&geo){shape(r,base.world);if(text(r)!=text(generate(base,o,berth,hot,ore,geo)))throw std::runtime_error("Exterior identity/placement mismatch");}
inline void install(World&w,const Record&r){shape(r,w);for(const auto&q:r.sites)for(auto p:q.cut){w.tiles.at(size_t(p[1])*w.cols+p[0])=0;}}
inline bool fixed(const World&w,const Record&r,int x,int y){return vestiges::fixedFoot(w,r.sites,x,y);}
inline const vestiges::Site* near(const World&w,const Record&r,const Player&p,bool free){return vestiges::ruinNear(w,r.sites,p.x,p.y,free,false,p.onGround);}
}

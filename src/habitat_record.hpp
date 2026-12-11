#pragma once
#include "core.hpp"
#include "catalog_origin.hpp"
#include <array>
namespace vy::habitat164 {
// Per-world environment, deliberately NOT part::Sources.habitation or a locker.
// Name remains empty until the naming/interior authority is implemented.
struct Record {uint32_t seed=0;std::string body;double x=0,y=0;std::array<double,4>feet{};double door=0,t=0;};
inline void validate(const Record&h,const std::optional<catalog::Origin>&o,double width,double height){
 if(!o||h.seed!=o->systemSeed||h.body!=o->body||!std::isfinite(h.x)||!std::isfinite(h.y)||h.x<0||h.x>=width||h.y<0||h.y>=height||!std::isfinite(h.door)||std::abs(h.door-h.y)>52||!std::isfinite(h.t)||h.t<0||h.t>1||std::any_of(h.feet.begin(),h.feet.end(),[&](double f){return !std::isfinite(f)||std::abs(f-h.y)>52;}))throw std::runtime_error("Invalid per-world habitat");
}
inline bool buriedFoot(const World&w,const Record*h,int tx,int ty){return h&&std::abs(wrapDelta(h->x,(tx+.5)*TILE,w.width()))<=73&&ty*TILE>=h->y-3&&ty*TILE<=std::max(h->door,*std::max_element(h->feet.begin(),h->feet.end()))+TILE;}
inline double progress(double t,double dt)noexcept{return std::min(1.,t+dt/3.1);}
}

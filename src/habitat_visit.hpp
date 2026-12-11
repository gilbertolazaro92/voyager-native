#pragma once
#include "habitat_record.hpp"
namespace vy::habitat165 {
// Current physical visit, never an environmental/portable inventory authority.
struct Visit {bool bunk=false;double x=42;int direction=1;double phase=0,walk=0,flash=.18;};
inline double width(const Visit&a){return a.bunk?340:266;}
inline void validate(const Visit&a){if(!std::isfinite(a.x)||a.x<14||a.x>width(a)-14||(a.direction!=1&&a.direction!=-1)||!std::isfinite(a.phase)||a.phase<0||a.phase>1e12||!std::isfinite(a.walk)||a.walk<0||a.walk>1||!std::isfinite(a.flash)||a.flash<0||a.flash>.24)throw std::runtime_error("Invalid habitat visit");}
inline bool at(const World&w,const habitat164::Record*h,const Player&p,bool free){return h&&h->t>=1&&free&&p.onGround&&std::abs(wrapDelta(h->x-56,p.x,w.width()))<25&&std::abs(p.y-h->door)<25;}
inline void walk(Visit&a,double factor,double dt,double drive){double was=a.x;a.flash=std::max(0.,a.flash-dt);a.x=clamp(a.x+drive*100*factor*dt,14.,width(a)-14);double d=a.x-was;a.phase+=std::abs(d)*.27;if(std::abs(d)>.01)a.direction=d>0?1:-1;a.walk+=(std::min(1.,std::abs(d)/(dt*85))-a.walk)*std::min(1.,dt*14);}
// 1 exits to ground; 2 changes room; 0 no door. Locker/plate are not enabled.
inline int context(Visit&a){if(a.flash>0)return 0;if(std::abs(a.x-36)<=25){if(!a.bunk)return 1;a.bunk=false;a.x=229;}else if(!a.bunk&&std::abs(a.x-229)<=25){a.bunk=true;a.x=36;}else return 0;a.walk=0;a.flash=.24;return 2;}
}

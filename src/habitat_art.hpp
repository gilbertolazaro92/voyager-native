#pragma once
#include "habitat_record.hpp"
#include "habitat_survey.hpp"
namespace vy::habitat164 {
// Native exterior. Not a promise of pixel parity, collision, or an enabled door.
template<class R>void draw(const World&w,const Record&h,double cx,double cy,R rect){
 double x=std::floor(wrapDelta(cx,h.x,w.width())+.5),y=std::floor(h.y-cy+.5),rise=std::floor(46*h.t);
 auto r=[&](double a,double b,double width,double height,uint32_t c){rect(x+a,y+b,width,height,c);};
 for(size_t k=0;k<4;++k){double f=h.feet[k]-h.y;r(habitat163::FEET[k]-2,0,4,std::max(1.,f),0x7d919cff);r(habitat163::FEET[k]-5,f,11,3,0xb4c5caff);}
 r(-64,-rise,119,std::max(1.,rise),0x344a59ff);r(-64,-rise,119,3,0xc0cbd0ff);r(-64,-3,119,3,0xa3b6baff);
 if(rise>22){r(-51,-rise+7,17,rise-9,0x647f8bff);r(-14,-rise+10,45,14,0x91d7dcff);r(35,-rise+9,8,3,h.t>=1?0x9cddb0ff:0xf5b66fff);}
 double f=h.door-h.y;r(-62,f-2,12,3,0xbed0ccff);
}
}

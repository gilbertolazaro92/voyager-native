#pragma once
#include "beacon_record.hpp"
namespace vy::beacon198 {
// Native exterior adaptation. Hidden sensor is emitted only after actual rock
// removal; rendering never edits tiles, stages, sky or any inventory.
template<class Emit>void draw(const World&w,const Record&r,double cx,double cy,double width,double height,Emit emit){const auto&q=r.site;double x=jr(wrapDelta(cx,q.x,w.width())),y=jr(q.y-cy);if(x>=-160&&x<width+160&&y>=-10&&y<height+90){prairie::Pen<Emit>p{emit,x,y,1,1};p.dot(-12,-3,25,4,"#243b44");p.dot(-3,-52,6,50,"#728e91");p.dot(-9,-56,19,7,"#263e48");p.line(0,-55,14,-65,"#a8c5c0",2);p.line(14,-65,20,-65,"#a8c5c0",2);p.dot(-8,-38,17,12,"#263e48");p.dot(-5,-35,11,5,online(r)?"#98e0ad":"#d5a264");if(online(r)){p.dot(-10,-21,20,11,"#436b78");p.dot(-7,-19,14,5,"#98e0ad");}}
 if(q.stage=="field"&&beacon::uncovered(w,q)){double a=jr(wrapDelta(cx,q.ex,w.width())),b=jr((q.row+1)*TILE-cy);if(a>=-20&&a<width+20&&b>=0&&b<height+30){prairie::Pen<Emit>p{emit,a,b,1,1};p.dot(-7,-15,14,14,"#243b44");p.dot(-5,-13,10,9,"#91bbc3");p.dot(-3,-11,6,3,"#d5a264");}}
}
}

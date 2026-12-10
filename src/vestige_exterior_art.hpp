#pragma once
#include "vestige_surface.hpp"
namespace vy::ruins {
// Bounded rect/line/polygon rendering, original celadon/amber silhouettes.
// Simplified exterior only: not the original interior art or a live loot panel.
template<class Emit>void exterior(const vestiges::Site&q,double x,double y,Emit emit){
 prairie::Pen<Emit>p{emit,x,y,1,1};
 if(q.kind=="lab"){
  int n=0;for(int d:{-32,-16,16,32}){double foot=q.feet[n++]-q.y;p.line(d+(d<0?7:-7),-6,d,foot-3,"#20363c",4);p.line(d+(d<0?8:-6),-6,d+1,foot-4,"#718780",2);p.dot(d-5,foot-3,10,3,"#465957");}
  p.dot(-44,-42,92,43,"#14272c");p.dot(-42,-40,88,39,"#b2b39a");p.dot(-40,-28,85,10,"#527e78");p.dot(-40,-19,84,2,"#375e5d");p.dot(-40,-30,21,28,"#465957");p.dot(-36,-26,12,22,"#20363c");p.dot(-35,-24,10,7,"#274a54");p.dot(-34,-24,8,2,"#a8d6bd");p.dot(-32,-13,2,5,"#c6804a");
  for(int off:{-11,7}){p.dot(off,-31,16,14,"#20363c");p.dot(off+2,-29,12,10,"#274a54");p.dot(off+3,-28,10,2,"#72938d");}
  p.dot(-23,-46,24,6,"#465957");for(int j=-20;j<1;j+=4)p.dot(j,-48,2,6,"#718780");p.line(20,-42,12,-56,"#9ca99a",2);p.poly({{5,-62},{10,-55},{15,-54},{24,-57},{29,-63},{24,-60},{16,-59}},"#527e78");p.line(16,-57,23,-68,"#465957",2);p.line(22,-68,26,-67,"#c6804a");p.dot(-15,-11,46,2,"#88958a");
 }else{
  p.poly({{-38,0},{-38,-22},{-27,-47},{-13,-60},{0,-64},{15,-59},{28,-46},{39,-22},{39,0}},"#14272c");p.poly({{-34,-2},{-34,-22},{-25,-43},{-12,-56},{0,-60},{13,-55},{25,-43},{35,-21},{35,-2}},"#925638");p.poly({{-30,-4},{-30,-21},{-21,-40},{-10,-51},{0,-55},{11,-50},{22,-39},{31,-20},{31,-4}},"#c6804a");
  p.line(-21,-43,-30,-20,"#f4bc73",3);p.line(-30,-20,-30,-3,"#f4bc73",3);p.line(19,-43,29,-20,"#dfd3ad",3);p.dot(-23,-29,18,29,"#20363c");p.dot(-20,-26,12,23,"#14272c");p.dot(-38,-2,77,4,"#718780");
 }
}
template<class Emit>int draw(const World&w,const Record&r,double cx,double cy,double width,double height,Emit emit){
 int count=0;for(const auto&q:r.sites){double x=jr(wrapDelta(cx,q.x,w.width())),y=jr(q.y-cy);if(x< -64||x>width+64||y< -10||y>height+100)continue;exterior(q,x,y,emit);++count;
  if(q.clueX&&q.clueY){double a=jr(wrapDelta(cx,*q.clueX,w.width())),b=jr(*q.clueY-cy);emit(a-2,b-20,4,20,"#465957");emit(a-3,b-22,6,3,"#f4bc73");}
 }return count;
}
}

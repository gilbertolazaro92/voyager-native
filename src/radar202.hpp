#pragma once
#include "ship_surface.hpp"
#include <optional>
namespace vy::expedition {
// LandingRadar1750 scan/update; passive projection only, not a landing authority.
struct Radar202 {
 struct Point {double x=0,y=0;bool warn=false;};
 struct Reading {double x=0;Point left,right,ramp;int state=0;}; // safe,ramp,belly,leg,slope
 bool enabled=true;double next=0;std::optional<Reading>reading;
 void reset(){reading.reset();next=0;}
 void toggle(){enabled=!enabled;reset();}
 static Reading scan(const World&w,const ship::Flight&s){
  double remain=s.phase=="braking"?std::max(0.,.89-s.elapsed):s.phase=="flight"?.89:0;
  double dx=s.vx*(1-std::exp(-5.8*remain))/5.8,x=s.x;
  int n=int(std::ceil(std::abs(dx)/4));for(int i=1;i<=n;++i){double q=wrap(s.x+dx*i/n,w.width());if(s.y>ship::floor(w,q)-1)break;x=q;}
  double datum=ship::floor(w,x),toe=wrap(x-96*MODEL_SCALE,w.width());Reading r;r.x=x;
  r.left={wrap(x-48*MODEL_SCALE,w.width()),ship::skid(w,x,-1)};r.right={wrap(x+84*MODEL_SCALE,w.width()),ship::skid(w,x,1)};r.ramp={toe,w.span(toe-8,toe+8)};
  r.left.warn=r.left.y-datum>16*MODEL_SCALE+.1;r.right.warn=r.right.y-datum>16*MODEL_SCALE+.1;
  double c=w.surfaceAt(toe),lo=std::min({c,w.surfaceAt(toe-9),w.surfaceAt(toe+9)}),hi=std::max({c,w.surfaceAt(toe-9),w.surfaceAt(toe+9)});bool gap=r.ramp.y-datum>26||c-lo>16||hi-lo>26,slope=std::abs(r.ramp.y-datum)>14;
  r.ramp.warn=gap||slope;r.state=gap?1:std::min(r.left.y,r.right.y)-datum>1?2:r.left.warn||r.right.warn?3:slope?4:0;return r;
 }
 void update(const World&w,const ship::Flight&s,double dt){if(!enabled||(s.phase!="flight"&&s.phase!="braking"&&s.phase!="descent"&&s.phase!="flare")||s.altitude>235){reset();return;}next-=dt;if(next<=0||!reading){reading=scan(w,s);next=.1;}}
 static const char*key(int state){return state==1?"rdRamp":state==2?"rdBelly":state==3?"rdLeg":state==4?"rdSlope":"rdSafe";}
};
}

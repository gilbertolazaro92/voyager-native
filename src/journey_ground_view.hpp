#pragma once
#include "return_flight.hpp"
namespace vy::expedition {
//111 One bounded presentation/input projection, never persisted game authority.
struct GroundView {
 double x,y,width;
 std::pair<double,double> point(double wx,double wy)const{return {337+wrapDelta(x,wx,width),wy-y};}
 static GroundView from(const ReturnFlight::SurfaceView&v){
  const auto&a=v.access();const auto&p=v.passenger();bool free=a.free();
  return {wrap((free?p.x:a.x)+std::clamp((free?p.vx:0.)*.25,-48.,48.),v.world().width()),(free?p.y:a.y)-300+std::clamp((free?p.vy:0.)*.2,-35.,35.),v.world().width()};
 }
};
} // namespace vy::expedition

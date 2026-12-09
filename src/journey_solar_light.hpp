#pragma once
#include "journey_environment.hpp"
#include "star_system.hpp"
namespace vy::expedition {
//128 Read-only visual1.7.37 projection. Never derives system identity from terrain
// seed; moons receive their PARENT'S distance, just as scene_game.js does.
struct JourneySolarLight {
 enum class Area {None,Cave,SurfaceNight,LowLightSurface};
 struct Visit {bool planet=true,ship=true,inside=false,orbitalInside=false,mooredInside=false,site=false,yard=false,air=false,transit=false,returning=false;};
 static double daylight(const catalog::Celestial*body,const catalog::Band*band){
  if(!body||!band||!std::isfinite(body->dist)||body->dist<=0)return 1;
  auto smooth=[](double t){return t*t*(3-2*t);};double d=body->dist;
  if(d<band->inner)return 1+.65*smooth(clamp((band->inner-d)/std::max(1.,band->inner-band->near),0.,1.));
  if(d>band->outer)return 1-.94*smooth(clamp((d-band->outer)/std::max(1.,band->far-band->outer),0.,1.));
  return 1;
 }
 static bool low(double light){return std::isfinite(light)&&light<=.65;}
 static bool lowVisit(double light,const ship::Flight&s,const Visit&v){return v.planet&&v.ship&&low(light)&&!s.mooredWreck&&!v.inside&&!v.yard&&!v.air&&!v.transit&&!v.returning;}
 static bool surfaceShip(const ship::Flight&s,const Visit&v){return v.planet&&v.ship&&!s.inOrbit&&!s.mooredWreck&&!v.orbitalInside&&!v.yard&&!v.air&&!v.transit;}
 static bool outsideHull(const ship::Flight&s,const Visit&v){return !v.inside&&surfaceShip(s,v);}
 static bool workTarget(double light,const ship::Flight&s,double hour,const Visit&v){
  if(lowVisit(light,s,v))return s.altitude>=0;
  const auto&p=s.phase;bool maneuver=p=="outside"||p=="approach"||p=="boarding"||p=="closing"||p=="ready"||p=="ignition"||p=="lift"||p=="braking"||p=="descent"||p=="flare"||p=="touchdown"||p=="landed"||p=="opening"||p=="disembark";
  return surfaceShip(s,v)&&lighting::nightSurface(hour)&&s.altitude>=0&&s.altitude<=lighting::FLOOD&&(maneuver||(p=="flight"&&s.padDeparture));
 }
 static Area area(const World&w,const std::vector<float>&crust,const ship::Passenger&e,const ship::Flight&s,double hour,double light,const Visit&v){
  if(v.yard||v.transit||v.air||v.returning||v.inside||!v.planet||!v.ship)return Area::None; // No new interior-room renderer in128.
  auto old=lighting::area(w,crust,e,s.free(),hour);
  if(old==lighting::Area::Cave)return Area::Cave;
  if(!s.free()||s.inOrbit||w.cols<=0||crust.size()!=size_t(w.cols))return Area::None;
  // Existing geometry query distinguishes solid chest from unlit open surface.
  double chest=e.y-e.h*.55;if(w.at(int(std::floor(e.x/TILE)),int(std::floor(chest/TILE))))return Area::None;
  if(old==lighting::Area::SurfaceNight)return Area::SurfaceNight;
  return low(light)?Area::LowLightSurface:Area::None;
 }
 struct Exposure {enum class Mode {None,Screen,Multiply};Mode mode=Mode::None;double alpha=0;RGB color{};};
 static Exposure exposure(double factor,double hour,double space){
  double e=1+(factor-1)*clamp(cycle(hour).light,0.,1.),a=0;Exposure out;
  if(e>1.01){a=clamp((e-1)*.55,0.,.34)*(1-space);out.mode=Exposure::Mode::Screen;out.color={255,219,143};}
  else if(e<.99){a=clamp((1-e)*.76,0.,.72)*(1-space);out.mode=Exposure::Mode::Multiply;out.color=colorMix({7,16,31},{255,219,143},.12);}
  if(a<=.005)return {};out.alpha=a;return out;
 }
 // One lightweight cached value, no pointers to live World/State/catalogue.
 bool ready=false;uint32_t seed=0;std::string body;std::optional<catalog::StellarOrigin>stellar;double value=1;uint64_t builds=0;
 double resolve(uint32_t systemSeed,const std::string&id,const std::optional<catalog::StellarOrigin>&profile={}){
  if(ready&&seed==systemSeed&&body==id&&stellar==profile)return value;
  auto system=catalog::originSystem(systemSeed,profile);const auto*b=system.find(id);
  if(b&&b->kind=="luna"&&b->parent)b=system.find(*b->parent);
  value=daylight(b,&system.band);seed=systemSeed;body=id;stellar=profile;ready=true;++builds;return value;
 }
 void reset(){ready=false;body.clear();value=1;}
};
} // namespace vy::expedition

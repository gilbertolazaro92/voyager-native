#pragma once
#include "journey_background.hpp"
#include "lighting.hpp"
#include "weather.hpp"
namespace vy::expedition {
//123 Stateless projections only. Weather belongs to the surface owner, not the renderer.
struct JourneyEnvironment {
 static double hour(double clock){
  if(!std::isfinite(clock)||clock<0||clock>1e12)throw std::runtime_error("Invalid environment clock");
  return wrap(12+clock/60,24.);
 }
 static uint32_t rgba(RGB c,double a){return uint32_t(c.r)<<24|uint32_t(c.g)<<16|uint32_t(c.b)<<8|uint32_t(jr(clamp(a,0.,1.)*255));}
 template<class Rect>static void tint(double clock,double space,Rect rect){
  if(!std::isfinite(space)||space<0||space>1)throw std::runtime_error("Invalid environment space blend");
  const auto day=cycle(hour(clock));if(day.alpha>.01&&space<1)rect(0,0,674,445,rgba(day.tint,day.alpha*(1-space)));
 }
 template<class Rect>static void climate(const World&w,const std::vector<generation::Biome>&biomes,const weather::Field&field,double focus,double cx,double cy,int quality,Rect rect,const Quality*profile=nullptr){
  if(quality<0||quality>5||!std::isfinite(cx)||!std::isfinite(cy)||std::abs(cx)>1e12||std::abs(cy)>1e12)throw std::runtime_error("Invalid environment viewport");
  const auto&q=renderQuality(quality,profile);
  const auto mix=weather::fromVisual(JourneyBackground::mix(w,biomes,focus));
  auto view=field; // bounded160particles; does NOT step, reseed or retain another live weather owner
  view.resize(674,445);view.count=std::min(field.count?field.count:80,q.maxParticles);
  view.draw(w,mix,cx,cy,[&](double x,double y,double width,double height,RGB c,double a){rect(x,y,width,height,rgba(c,a));},q.maxParticles);
 }
};
// Private presentation preference; never a saved resource/input authority. A held press
// across focus/modal/device/resize must be RELEASED before it can change the lamp.
struct JourneyLamp {
 bool on=true,ready=false;int64_t device=-2;
 void fence(){ready=false;}
 bool sample(bool down,bool eligible,int64_t current){
  if(device!=current){device=current;ready=false;}
  if(!eligible){ready=false;return false;}
  if(!down){ready=true;return false;}
  if(!ready)return false;
  ready=false;on=!on;return true;
 }
};
} // namespace vy::expedition

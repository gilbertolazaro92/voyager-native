#pragma once
#include "journey_environment.hpp"
#include "lava_art.hpp"
namespace vy::expedition {
//124 Read-only consumers of existing fluids/frost/footprints. Never step/generate/copy a World.
struct JourneySurfaceFX {
 static void viewport(double cx,double cy,double clock){
  for(double v:{cx,cy})if(!std::isfinite(v)||std::abs(v)>1e9)throw std::runtime_error("Invalid surfaceFX view");
  if(!std::isfinite(clock)||clock<0||clock>1e12)throw std::runtime_error("Invalid surfaceFX clock");
 }
 // Native phases convert to int. Reduce only beyond the safe int range;
 // water ripples repeat every5.5s and lava frames every2.5s, without stepping time.
 static double phaseClock(double clock,double period){return clock<=1e9?clock:std::fmod(clock,period);}
 static bool flow(const vy::water::Flow&f){
  if(!f.w&&!f.h&&f.rows.empty()&&f.cells.empty()&&f.frost.cols.empty()&&f.frost.locked.empty()&&!f.frost.flash)return false; // absent legacy volume, not a new empty world
  if(f.w<16||f.w>2048||f.h<1||f.h>4096||f.rows.size()!=size_t(f.h))throw std::runtime_error("Invalid surfaceFX flow dimensions");
  return true;
 }
 template<class Rect>static void water(const vy::water::Flow&f,double cx,double cy,double clock,Rect rect){
  viewport(cx,cy,clock);if(!flow(f))return;
  vy::water::draw(f,cx,cy,674,445,phaseClock(clock,5.5),[&](double x,double y,double w,double h,const char*c,double a){rect(x,y,w,h,JourneyEnvironment::rgba(startup::rgb(c),a));});
 }
 template<class Rect>static void frost(const vy::water::Flow&f,double cx,double cy,Rect rect){
  viewport(cx,cy,0);if(!flow(f))return;
  // Frost lids wrap natively, but flash uses shortest delta. Slice both so a
  // flash right of half-world and repeated flashes are not silently dropped.
  double step=std::min(674.,f.w*16./2-32);
  for(double left=0;left<674;left+=step){double span=std::min(step,674-left);
   vy::water::drawFrost(f,cx+left,cy,span,445,[&](double x,double y,double w,double h,const char*c){
    double l=std::max(0.,x),r=std::min(span,x+w);
    if(l<r)rect(left+l,y,r-l,h,JourneyEnvironment::rgba(startup::rgb(c),1));
   });
  }
 }
 template<class Rect>static void trail(const World&w,const feedback::Trail&t,double cx,double cy,Rect rect){
  viewport(cx,cy,0);
  if(w.cols<16||w.cols>2048||w.rows<1||w.rows>4096)throw std::runtime_error("Invalid surfaceFX trail dimensions");
  // Native Trail uses shortest delta from the left edge. Subviews smaller than
  // half a circumference allow every visible repeated copy on narrow worlds.
  double step=std::min(674.,w.width()/2-16);
  for(double left=0;left<674;left+=step){double span=std::min(step,674-left);
   t.draw(w,cx+left,cy,span,445,[&](double x,double y,double width,double height,const char*c,double a){
    double l=std::max(0.,x),r=std::min(span,x+width);
    if(l<r)rect(left+l,y,r-l,height,JourneyEnvironment::rgba(startup::rgb(c),a));
   });
  }
 }
 template<class Emit>static void lava(const vy::water::Flow&f,double cx,double cy,double clock,Emit emit){
  viewport(cx,cy,clock);if(!flow(f))return;vy::lava::draw(f,cx,cy,674,445,phaseClock(clock,2.5),emit);
 }
 template<class Emit>static void glow(const vy::water::Flow&f,double cx,double cy,double clock,double space,Emit emit){
  viewport(cx,cy,clock);if(!flow(f))return;
  if(!std::isfinite(space)||space<0||space>1)throw std::runtime_error("Invalid surfaceFX space blend");
  vy::lava::drawGlow(f,cx,cy,674,445,cycle(JourneyEnvironment::hour(clock)).light,1-space,emit);
 }
};
} // namespace vy::expedition

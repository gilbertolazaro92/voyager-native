#pragma once
#include "fps_counter.hpp"
#include "journey_ink.hpp"
namespace vy::expedition {
// Dedicated fixed footprint in the original logical480x270 HUD. It sits in
// the empty top-center gap, never over location/clock, health, ship or jet.
struct FpsHUD {
 struct Rect {double x,y,w,h;};
 static constexpr Rect bounds(){return {204,4,72,12};}
 template<class F,class T>static void draw(const std::string&label,F rect,T text){
  auto b=bounds();JourneyInk::plate(rect,b.x,b.y,b.w,b.h,0x16262ceb);
  text(label,b.x+8,b.y+3,JourneyInk::dim);
 }
};
} // namespace vy::expedition

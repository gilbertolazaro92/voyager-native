#pragma once
#include "journey_hud_layout.hpp"
#include <array>
namespace vy::expedition {
// Optional display queue only. Latest durable/error diagnostics remain in Host::notice().
// No owner pointer, command, saved clock, GL handle or IO; default Hud.toast1750 times.
struct JourneyHUDMessages {
 struct Toast {std::string text;uint32_t color=JourneyInk::amber;double life=0;};
 std::array<Toast,3>items{};size_t count=0;
 void clear(){for(auto&t:items)t={};count=0;}
 void push(std::string text,uint32_t color=JourneyInk::amber,double seconds=2.6){
  if(!std::isfinite(seconds)||seconds<=0||seconds>10)throw std::runtime_error("Invalid HUD duration");
  if(text.empty())return;auto v=JourneyVisual::codepoints(text);if(v.size()>512){v.resize(509);v.insert(v.end(),{'.','.','.'});text=JourneyHUDLayout::encode(v);}
  if(count==items.size()){items[0]=std::move(items[1]);items[1]=std::move(items[2]);--count;}
  items[count++]={std::move(text),color,seconds};
 }
 void update(double dt,bool visible){
  if(!std::isfinite(dt)||dt<0||dt>1)throw std::runtime_error("Invalid HUD clock");if(!visible)return;
  size_t out=0;for(size_t i=0;i<count;++i){items[i].life-=dt;if(items[i].life>0){if(i!=out)items[out]=std::move(items[i]);++out;}}for(size_t i=out;i<count;++i)items[i]={};count=out;
 }
 static double alpha(const Toast&t){return clamp(t.life/.55,0.,1.);}
};
}

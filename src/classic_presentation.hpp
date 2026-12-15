#pragma once
#include "journey_render_policy.hpp"
namespace vy::startup {
//215 Presentation only: no model/clock/save owner. Shared212 policy stays literal.
struct ClassicPresentation {
 expedition::JourneyRenderSettings settings;
 expedition::JourneyAdaptive adaptive;
 expedition::JourneyRenderInfo info;
 bool retry=false;double drawMs=-1;
 void changed(){adaptive.reset(settings.percent);retry=true;drawMs=-1;}
 int percent()const{return settings.adaptive?adaptive.percent():settings.percent;}
 void presented(double swapMs,int fps,bool eligible){
  if(settings.adaptive&&drawMs>=0&&swapMs>=0)
   adaptive.observe(std::min(10000.,drawMs+swapMs),fps,eligible,settings.percent);
  drawMs=-1;
 }
 static const char*status(expedition::JourneyRenderInfo::Mode mode,bool es){
  using I=expedition::JourneyRenderInfo;
  switch(mode){case I::Direct:return es?"NATIVA":"NATIVE";case I::Scaled:return es?"ESCALADA":"SCALED";case I::Limited:return es?"LIMITADA GPU":"GPU LIMITED";case I::Unsupported:return es?"SIN FBO EXT":"NO FBO EXT";case I::Resources:return es?"FALLO RECURSOS":"RESOURCE FAILURE";case I::Unavailable:return es?"LIMITE GPU":"GPU LIMIT";}return "?";
 }
};
}

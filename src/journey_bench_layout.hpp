#pragma once
#include "journey_pack_layout.hpp"
#include <string>
#include <cmath>
namespace vy::expedition {
//174 Five service views, with fitted/unfitted RI01 variants. Original480x270.
struct JourneyBenchLayout {
 using Rect=JourneyPackLayout::Rect;
 enum class View {None,Modules,Environment,Core,SystemsEmpty,SystemsPower,Mill,Shrike};
 static Rect panel(View v){switch(v){case View::Modules:return {62,45,356,180};case View::Environment:return {48,41,384,187};case View::Core:case View::SystemsEmpty:case View::Shrike:return {61,56,358,158};case View::SystemsPower:return {54,48,372,174};case View::Mill:return {54,61,372,147};default:return {};}}
 static Rect row(View v,size_t i){if(v==View::Modules&&i<7)return {69,73+17.*i,146,15};if(v==View::Environment&&i<3)return {55,67+43.*i,145,41};return {};}
 static Rect target(View v,const std::string&key){auto r=panel(v);double x=r.x,y=r.y,W=r.w,H=r.h;
  if(key=="panel")return r;
  if(v==View::Modules||v==View::Environment){double a=v==View::Modules?133.:134.;if(key=="section")return {x+7,y+H-26,a,20};if(key=="back")return {x+10+a,y+H-26,52,20};if(key=="fit")return {x+65+a,y+H-26,W-72-a,20};}
  if(v==View::Core||v==View::Shrike){if(key=="back")return {x+8,y+H-29,169.,21};if(key=="buyCore"&&v==View::Core)return {x+181,y+H-29,169,21};if(key=="buyShrike"&&v==View::Shrike)return {x+181,y+H-29,169,21};}
  if(v==View::SystemsEmpty){if(key=="back")return {x+8,y+H-29,342.,21};}
  if(v==View::SystemsPower){if(key=="back")return {x+8,y+H-26,176,20};if(key=="charge")return {x+188,y+H-26,176,20};}
  if(v==View::Core||v==View::SystemsEmpty||v==View::SystemsPower||v==View::Shrike){if(key=="page:reactor")return {x+W-151,y+3,62,17};if(key=="page:shrike")return {x+W-86,y+3,80,17};}
  if(v==View::Mill){if(key=="less")return {x+8,y+H-27,30,21};if(key=="more")return {x+42,y+H-27,30,21};if(key=="press")return {x+76,y+H-27,97,21};if(key=="back")return {x+177,y+H-27,94,21};}
  return {};
 }
 static Rect system(int i){return {66+88.*i,242,84,16};}
};
}

#pragma once
#include "journey_pack_layout.hpp"
#include <string>
namespace vy::expedition {
//173 Original1750 at the canonical480x270 canvas. Shared paint/pointer targets.
struct JourneyTradeLayout {
 using Rect=JourneyPackLayout::Rect;
 static bool accepts(const std::string&m){return m=="shop"||m=="recycle"||m=="orbeOre"||m=="orbeMetals";}
 static Rect panel(const std::string&m){if(m=="shop")return {66,48,348,173};if(m=="recycle")return {63,45,354,180};if(m=="orbeOre")return {67,57,345,155};if(m=="orbeMetals")return {66,52,348,166};return {};}
 static Rect row(const std::string&m,size_t i){if(m=="recycle"&&i<7)return {70,76+14*double(i),340,14};if(m=="orbeMetals"&&i<2)return {73,87+39*double(i),334,37};return {};}
 static Rect target(const std::string&m,const std::string&key){
  if(key=="panel")return panel(m);
  if(m=="shop"){
   if(key=="back")return {73,169,80,21};if(key=="buy")return {157,169,80,21};if(key=="recycle")return {241,169,80,21};if(key=="oreLots")return {325,169,80,21};if(key=="metals")return {73,193,334,21};
  }else if(m=="orbeOre"){
   if(key=="back")return {75,183,162,21};if(key=="lotBuy")return {241,183,162,21};
  }else if(m=="orbeMetals"){
   if(key=="back")return {73,191,108,21};if(key=="metalBuy")return {185,191,222,21};
  }else if(m=="recycle"){
   if(key=="back")return {70,196,111,22};if(key=="lot")return {184,196,111,22};if(key=="trade")return {298,196,111,22};
  }
  return {};
 }
 static Rect system(int i){return {66+88.*i,242,84,16};}
};
}

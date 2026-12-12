#pragma once
#include "journey_room_art.hpp"
namespace vy::expedition {
struct JourneyHabitatArt {
 template<class Rect,class Text>static void draw(const GroundSurfaceView&v,bool lamp,Rect rect,Text text){
  const auto&a=*v.habitatVisit();double W=habitat165::width(a);auto fr=watchroom::roomFrame(445,674,445,W,a.x);
  rect(0,0,674,445,0x14242fff);
  auto R=[&](double x,double y,double w,double h,uint32_t c){rect((x-fr.origin)*fr.sc,(y+fr.floor)*fr.sc,w*fr.sc,h*fr.sc,c);};
  R(-5,-127,W+10,145,0x0b1923ff);R(0,-123,W,119,0x3c5461ff);R(4,-119,W-8,110,0x253944ff);
  for(double x=9;x<W;x+=35){R(x,-114,2,106,0x637985ff);R(x+4,-110,25,1,0x48606bff);}
  R(-5,-3,W+10,5,0xb4c7c6ff);R(-5,2,W+10,14,0x2d414aff);
  auto door=[&](double x){R(x-14,-65,28,62,0x789a9eff);R(x-11,-61,22,58,0x102630ff);R(x+6,-32,3,4,0xd9d6a7ff);};door(36);
  if(!a.bunk){door(229);R(100,-100,54,20,0x90c1ccff);R(106,-96,42,12,0x264d5eff);}
  else{R(275,-35,50,30,0x536d7aff);R(275,-35,50,7,0xa4b9a6ff);R(281,-41,16,6,0xd5cbb2ff);R(174,-45,24,40,0x607783ff);R(176,-42,20,35,0x263a45ff);R(181,-30,4,7,0xbab79cff);R(237,-68,20,11,0xa4bab4ff);}
  auto label=[&](const std::string&s,double x,double y,uint32_t c){text(s,(x-fr.origin)*fr.sc,(fr.floor+y)*fr.sc,c);};
  if(v.habitatName())text(*v.habitatName(),18,122,0xb7ded6ff);
  label(a.bunk?"N01 / CAMAROTE":"N01 / ESCLUSA",W/2-48,-106,0xb7ded6ff);
  label(a.bunk?"E / ESCLUSA":"E / SALIR",18,21,0xc6d4bdff);if(!a.bunk)label("E / CAMAROTE",191,21,0xc6d4bdff);
  if(a.bunk){label("E / ARMARIO",151,47,0xb1d9c6ff);label("E / PLACA",225,62,0xb1d9c6ff);}
  watchroom::pc::Deck deck{a.x,v.clock(),a.phase,a.walk,a.direction,true,false,lamp};auto pose=watchroom::pc::deckPose(deck,false);auto image=eva::scaled(pose,.74);
  auto rgba=[&](double x,double y,double w,double h,RGB c,double alpha){R(x,y,w,h,uint32_t(c.r)<<24|uint32_t(c.g)<<16|uint32_t(c.b)<<8|uint32_t(alpha*255));};combat::rgba(image.data.data(),image.w,image.h,watchroom::roundJS(a.x)-watchroom::roundJS(42*.74),-watchroom::roundJS(73*.74),1,rgba);
  text("HP "+std::to_string(int(v.vital().health))+" / N01 SIN CURACION AUTOMATICA",18,104,0xe4dfc6ff);
 }
};
}

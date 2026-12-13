#pragma once
#include "startup_console.hpp"
namespace vy::startup {
// return_panel1750 at480x270. The laboratory has only LOCAL Native records.
// No invented atlas/world label, travel command or remote collection authority.
struct ClassicReturnLayout {
 static constexpr Box frame{52,39,376,192},portrait{61,63,46,50};
 static Box action(bool physical,int i){int n=physical?2:3,bw=(376-20-(n-1)*4)/n;return {62+i*(bw+4),207,bw,19};}
 static Box previous(){return {62,184,26,18};}static Box next(){return {392,184,26,18};}
 static const char*fall(const std::string&kind,bool es){
  if(kind=="air")return es?"AIRE":"AIR";if(kind=="cave")return es?"CUEVA":"CAVE";if(kind=="water")return es?"AGUA":"WATER";if(kind=="lava")return "LAVA";return es?"SUPERFICIE":"SURFACE";
 }
 static void text(Canvas&c,const std::string&s,int x,int y,int w,const char*color,int align=0){uiText(c,StartupConsole::shorten(s,w),x,y,color,align);}
 static void button(Canvas&c,Box b,const std::string&s,bool hot){
  auto f=StartupConsole::rects(c);expedition::JourneyInk::plate(f,b.x,b.y,b.w,b.h,hot?0x314d4dff:0x12232cff,hot?0xa4e1c9ff:0x576a6bff);text(c,s,b.x+b.w/2,b.y+6,b.w-12,"#f2e7ce",1);
 }
};
}

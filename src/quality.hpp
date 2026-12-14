// Generated from core/effects.js 1.6.7.
#pragma once
namespace vy {
struct Quality { const char* id; int originalScale,stars,maxParticles,clouds,ridges,variants; double particles; bool glow,blend,sunHalo,wind; };
inline constexpr Quality qualities[] = {
  {"ultrabajo",1,30,24,0,1,1,0.25,false,false,false,false},
  {"bajo",1,50,48,1,2,1,0.5,false,false,false,true},
  {"medio",2,70,80,2,3,2,0.75,false,true,true,true},
  {"alto",2,100,116,3,3,3,1,true,true,true,true},
  {"ultra",3,126,164,3,3,3,1.35,true,true,true,true},
  {"supremo",4,150,220,3,3,3,1.7,true,true,true,true},
};
//205 Display only: stable quality IDs and every preset parameter stay unchanged.
inline const char* qualityLabel(int i){return i==5?"original":qualities[i].id;}
}

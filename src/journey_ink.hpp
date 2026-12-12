#pragma once
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <string_view>
namespace vy::expedition {
// panel_ink.js 1.7.50: orthogonal enamel pieces; presentation only.
struct JourneyInk {
 static constexpr uint32_t night=0x122128ff,well=0x15272eff,caseInk=0x293c43ff,face=0x33484eff,seam=0x5c706eff,rim=0x95a39aff,paper=0xe4dfc9ff,type=0xf7ecd1ff,dim=0xbfd0c4ff,black=0x192b2eff,red=0xf2a18cff,mint=0xa5e6cfff,orange=0xce7546ff,warm=0xf0aa68ff,sun=0xf8eac4ff,amber=0xffd582ff;
 template<class F>static void sign(F f,std::string_view id,double x,double y,uint32_t c=type){
  const char*bits=nullptr;
  if(id=="location")bits="0011100011011011000110111110001110000010000001000";
  if(id=="heart")bits="0110110111111111111110111110001110000010000000000";
  if(id=="shield")bits="1111111100000110000011100011011011000111000001000";
  if(id=="jet")bits="0110110011011011111111100011111111101000100100010";
  if(id=="ship")bits="0000000011000000111101111111011111100100100110011";
  if(id=="gas")bits="0011100011111001000100111110011111001111100111110";
  if(id=="bag")bits="0011100001010001111101100011111111111000110111110";
  if(id=="menu")bits="1111111111111100000000111110000000011111111111111";
  if(id=="sound")bits="0001000001100111110101111001111101000110010001000";
  if(bits)for(int r=0;r<7;++r)for(int k=0;k<7;++k)if(bits[r*7+k]=='1')f(x+k,y+r,1,1,c);
 }
 template<class F>static void cut(F f,double x,double y,double w,double h,uint32_t c,int n=2){
  if(w<=0||h<=0)return;n=std::max(0,std::min({n,int(std::floor((h-1)/2)),int(std::floor((w-1)/2))}));
  if(!n){f(x,y,w,h,c);return;}f(x+n,y,w-2*n,h,c);f(x,y+n,n,h-2*n,c);f(x+w-n,y+n,n,h-2*n,c);
  if(n>1){f(x+1,y+1,n-1,h-2,c);f(x+w-n,y+1,n-1,h-2,c);}
 }
 template<class F>static void plate(F f,double x,double y,double w,double h,uint32_t fill=caseInk,uint32_t edge=seam){
  cut(f,x,y,w,h,night);cut(f,x+1,y+1,w-2,h-2,fill);f(x+3,y+1,w-6,1,edge);f(x+3,y+h-2,w-6,1,well);
 }
 template<class F>static void gauge(F f,double x,double y,double w,double fraction,uint32_t tint,int notches=4){
  fraction=std::isfinite(fraction)?std::clamp(fraction,0.,1.):0.;f(x,y,w,5,night);f(x+1,y+1,w-2,3,seam);if(auto fill=std::floor((w-2)*fraction+.5);fill>0)f(x+1,y+1,fill,3,tint);
  for(int i=1;i<notches;++i)f(x+1+std::floor((w-2)*i/notches+.5),y+1,1,3,well);
 }
 template<class F>static void action(F f,double x,double y,double w,double h,bool focus){
  cut(f,x,y,w,h,night);cut(f,x+1,y+1,w-2,h-3,focus?paper:face);f(x+3,y+1,w-6,1,focus?sun:seam);f(x+3,y+h-3,w-6,1,focus?0xa7b2aaff:caseInk);
  if(focus){f(x+1,y+3,3,h-7,orange);f(x+4,y+3,1,h-7,warm);}
 }
};
}

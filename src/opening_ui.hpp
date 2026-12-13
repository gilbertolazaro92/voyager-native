#pragma once
#include "startup_canvas.hpp"
namespace vy::startup {
// intro_cabin.js 1.7.50. Logical PC canvas stays 480x270.
struct OpeningUI {
  struct Cabin { Box panel, keys[2], sound; int count; };
  struct Keys { Box sound, skip; std::string label; };
  static Cabin cabin(int w,int h,bool ready) {
    int pw=std::min(326,w-24),ph=std::min(130,jr(h*.59)),x=jr((w-pw)/2.),y=std::min(h-ph-6,jr(h*.47));
    int kh=std::min(53,std::max(29,jr(ph*.39))),ky=jr(y+ph*.34),kw=(pw-24-7)/2,sh=std::min(21,ph-kh-9);
    return {{x,y,pw,ph},{{x+12,ky,ready?pw-24:kw,kh},{x+12+kw+7,ky,kw,kh}},
            {x+pw-12-78,y+ph-sh-4,78,sh},ready?1:2};
  }
  static Keys keys(int w,int h,bool es,bool pad=false) {
    std::string label=std::string(pad?"B / ":"ESC / ")+(es?"Saltar":"Skip")+" / 1 s";
    int sw=int(unicode(label).size())*6-1+15,m=std::max(5,jr(std::min(w,h)*.035)),kh=std::max(19,std::min(25,jr(h*.088)));
    return {{m,h-m-kh,77,kh},{w-m-sw,h-m-kh,sw,kh},label};
  }
  static void cut(Canvas&c,Box r,const char*ink,int n=2) {
    n=std::max(0,std::min({n,(r.h-1)/2,(r.w-1)/2}));
    if(!n){c.R(r.x,r.y,r.w,r.h,ink);return;}
    c.R(r.x+n,r.y,r.w-2*n,r.h,ink);c.R(r.x,r.y+n,n,r.h-2*n,ink);c.R(r.x+r.w-n,r.y+n,n,r.h-2*n,ink);
    if(n>1){c.R(r.x+1,r.y+1,n-1,r.h-2,ink);c.R(r.x+r.w-n,r.y+1,n-1,r.h-2,ink);}
  }
  // Source-over is applied per original primitive, not a faded precomposited card.
  static void sound(Canvas&c,Box r,bool selected,bool muted) {
    cut(c,r,"#101d24");cut(c,{r.x+1,r.y+1,r.w-2,r.h-2},selected?"#4c5550":"#24363b");
    c.R(r.x+4,r.y+1,r.w-8,1,selected?"#f5ad74":"#5b6e6c");
    int x=r.x+5,y=jr(r.y+r.h/2.)-5;const char*ink=muted?"#dda58c":"#abdfc7";
    c.P({{double(x),double(y+3)},{double(x+3),double(y+3)},{double(x+6),double(y)},
            {double(x+6),double(y+10)},{double(x+3),double(y+7)},{double(x),double(y+7)}},ink);
    if(muted){c.L(x+8,y+3,x+12,y+7,ink);c.L(x+12,y+3,x+8,y+7,ink);}
    else {c.L(x+9,y+3,x+10,y+5,ink);c.L(x+10,y+5,x+9,y+7,ink);c.R(x+12,y+3,1,5,ink);}
    text(c,muted?"AUDIO OFF":"AUDIO ON",r.x+22,jr(r.y+r.h/2.)-3,1,"#f2e5c5",false,true);
  }
  static void drawKeys(Canvas&c,const Keys&f,int index,bool muted,double hold) {
    double old=c.alpha;c.alpha=hold?.94:.81;
    sound(c,f.sound,index==1,muted);auto r=f.skip;
    cut(c,r,"#101d24");cut(c,{r.x+1,r.y+1,r.w-2,r.h-2},"#26383c");
    int tw=int(unicode(f.label).size())*6-1;
    text(c,f.label,jr(r.x+r.w/2.-tw/2.),r.y+jr((r.h-7)/2.),1,"#f2e5c5",false,true);
    c.R(r.x+3,r.y+r.h-3,r.w-6,1,"#5b6e6c");
    c.R(r.x+3,r.y+r.h-3,jr((r.w-6)*hold),2,"#f5ad74");c.alpha=old;
  }
};
} // namespace vy::startup

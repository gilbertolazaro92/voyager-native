#pragma once
#include "journey_visual.hpp"
namespace vy::expedition::station138 {
//138 Derived S0-only presentation. No simulation pointers/RNG, owner mutations or IO.
struct Palette {const char *ink="#15232b",*cut="#20313a",*deep="#293b42",*blue="#3a4d51",*iron="#536260",*steel="#72807a",*edge="#a6a491",*cream="#d8c6a3",*hot="#ffe2a8",*rust="#704938",*burn="#985b3e",*cu="#c2804e",*light="#e8a968",*lamp="#ffdc91",*mint="#aad1c1";};
inline const Palette K{};
using Canvas=startup::Canvas;
inline void R(Canvas&c,double x,double y,double w,double h,const char*col){if(w>0&&h>0)c.rect(jr(x),jr(y),jr(w),jr(h),startup::rgb(col));}
inline void beam(Canvas&c,double x0,double y0,double x1,double y1,const char*col,int n=1){x0=jr(x0);y0=jr(y0);x1=jr(x1);y1=jr(y1);int m=int(std::max({std::abs(x1-x0),std::abs(y1-y0),1.}));for(int i=0;i<=m;++i)c.rect(jr(x0+(x1-x0)*i/m),jr(y0+(y1-y0)*i/m),n,n,startup::rgb(col));}
inline void metalPoly(Canvas&c,std::initializer_list<std::array<double,2>>points,const char*col){std::vector<std::array<double,2>>p(points);double lo=p[0][1],hi=lo;for(auto&q:p){lo=std::min(lo,q[1]);hi=std::max(hi,q[1]);}for(int y=int(std::floor(lo));y<int(std::ceil(hi));++y){double s=y+.5;std::vector<double>xx;for(size_t i=0;i<p.size();++i){auto a=p[i],b=p[(i+1)%p.size()];if((a[1]<=s&&b[1]>s)||(b[1]<=s&&a[1]>s))xx.push_back(a[0]+(b[0]-a[0])*(s-a[1])/(b[1]-a[1]));}std::sort(xx.begin(),xx.end());for(size_t i=0;i+1<xx.size();i+=2)c.rect(jr(xx[i]),y,std::max(0,jr(xx[i+1])-jr(xx[i])),1,startup::rgb(col));}}
inline void truss(Canvas&c,double x,double y,double w,double h,double step,bool dark=false){auto a=dark?K.cut:K.iron,b=dark?K.blue:K.edge;R(c,x,y,w,h>14?3:2,a);R(c,x,y+h,w,3,K.cut);R(c,x,y,w,1,b);R(c,x,y+h,w,1,a);for(double j=0;j<w-1;j+=step){double n=std::min(w-1-j,step);beam(c,x+j,y+2,x+j+n*.5,y+h-1,a,2);beam(c,x+j+n*.5,y+h-1,x+j+n,y+2,a,2);R(c,x+j,y,2,2,b);}}
inline void hazard(Canvas&c,double x,double y,double w,double h){R(c,x,y,w,h,K.rust);for(int j=0;j<h;++j)for(int i=-int(h);i<w;i+=9){double a=clamp(i+h-j,0.,w),b=clamp(i+h-j+4,0.,w);R(c,x+a,y+j,b-a,1,K.light);}}
inline void tank(Canvas&c,double x,double y,double w,double h,bool dark=false){auto a=dark?K.deep:K.blue;metalPoly(c,{{x+4,y},{x+w-4,y},{x+w,y+4},{x+w,y+h-4},{x+w-4,y+h},{x+4,y+h},{x,y+h-4},{x,y+4}},K.ink);R(c,x+2,y+4,w-4,h-8,a);R(c,x+4,y+2,w-8,h-4,a);R(c,x+5,y+2,3,h-4,dark?K.blue:K.steel);R(c,x+4,y+1,w-8,2,K.edge);R(c,x+w-5,y+4,3,h-8,K.cut);for(double yy:{5.,h-8}){R(c,x,y+yy,w,3,K.ink);R(c,x+1,y+yy,w-2,1,K.steel);}R(c,x+w/2-2,y-3,4,3,K.iron);}
inline void moduleBox(Canvas&c,double x,double y,double w,double h,int shade=0){double d=6;metalPoly(c,{{x,y+3},{x+d,y-2},{x+w+d,y-2},{x+w,y+3}},shade?K.steel:K.cream);metalPoly(c,{{x+w,y+3},{x+w+d,y-2},{x+w+d,y+h-d},{x+w,y+h}},K.cut);R(c,x,y+3,w,h-3,shade?K.iron:K.edge);R(c,x,y+3,w,2,shade?K.edge:K.hot);R(c,x,y+h-4,w,4,K.blue);for(int k=6;k<w;k+=14){R(c,x+k,y+3,2,h-6,K.blue);R(c,x+k+2,y+5,1,h-11,shade?K.edge:K.cream);R(c,x+k-3,y+6,1,1,K.cream);}}
inline uint32_t hash(const Raster&r){uint32_t h=2166136261u;for(auto b:r.data)h=(h^b)*16777619u;return h;}
struct Hull{Raster image;uint32_t geometryHash;};
inline Hull hull(const catalog::Station&def){
 Canvas c(280,150);Rng rng(def.seed^1479u);struct{int mast,crane,tanks,solar,bridge,sun;}v{def.hull[0],def.hull[1],def.hull[2],def.hull[3],def.hull[4],def.hull[5]};
  
  for (int j = 0; j < 2; j++) {
    double x = 128 + j * 27,
      y = 53 - v.mast + j * 11;
    beam(c, x, 54, x, y, K.steel, 2);
    beam(c, x - 3, y + 8, x + 4, y + 8, K.cu);
    R(c, x, y - 2, 1, 2, K.lamp);
  }
  for (int i = 0; i < v.solar; i++) {
    double x = 144 + i * 13,
      y = 22 + (i % 2) * 3;
    beam(c, x + 3, 55, x + 7, y + 11, K.iron, 2);
    metalPoly(
      c,
      {
        {x, y + 5},
        {x + 5, y},
        {x + 16, y},
        {x + 11, y + 14},
        {x - 5, y + 14},
      },
      "#314452");
    beam(c, x + 4, y, x + 15, y, K.edge);
    for (int j = 3; j < 13; j += 4) beam(c, x + 4 - j * 0.38, y + j, x + 14 - j * 0.38, y + j, "#596c71");
  }
  truss(c, 37, 65, 210, 18, 23, true);
  for (int j = 0; j < 3; j++) tank(c, 194 + 12 * j, 53 + (j % 2) * 4, 11, 31, true);
  moduleBox(c, 116, 51, 47, 21, 1);
  moduleBox(c, 139, 45 - v.bridge * 2, 23, 11);
  R(c, 143, 48 - v.bridge * 2, 15, 3, K.ink);
  R(c, 144, 48 - v.bridge * 2, 8, 1, K.mint);
  
  double beamY = 69 - v.crane;
  truss(c, 29, beamY, 86, 8, 12);
  hazard(c, 94, beamY, 20, 3);
  beam(c, 48, 77, 65, beamY + 9, K.ink, 6);
  beam(c, 48, 74, 65, beamY + 8, K.cu, 3);
  beam(c, 68, beamY + 9, 79, 75, K.iron, 4);
  beam(c, 65, beamY + 8, 68, beamY + 9, K.hot, 2);
  moduleBox(c, 28, beamY - 2, 16, 12, 1);
  R(c, 87, beamY + 8, 11, 3, K.edge);
  beam(c, 91, beamY + 10, 91, 54, K.steel);
  beam(c, 94, beamY + 10, 94, 54, K.iron);
  R(c, 90, 54, 6, 3, K.cu);
  R(c, 92, 57, 2, 4, K.steel);
  R(c, 93, 60, 4, 1, K.edge);
  
  truss(c, 61, 89, 176, 14, 21);
  truss(c, 116, 108, 99, 14, 18, true);
  for (int j = 0; j < v.tanks; j++) tank(c, 134 + j * 16, 93 + (j % 2) * 5, 15, 29 + std::floor(rng.next() * 14), false);
  tank(c, 228, 75, 20, 40, true);
  tank(c, 247, 68, 15, 37, true);
  moduleBox(c, 115, 66, 109, 26);
  moduleBox(c, 224, 66, 31, 16, 1);
  R(c, 119, 75, 100, 6, K.ink);
  for (int i = 0; i < 17; i++) {
    double x = 121 + i * 5.7;
    R(c, x, 76, 3, 3, i % 5 == 2 ? K.blue : i % 3 == 2 ? K.mint : K.lamp);
  }
  for (double x : {118, 154, 193, 215}) {
    R(c, x, 67, 4, 26, K.deep);
    R(c, x, 67, 2, 24, K.steel);
    R(c, x, 66, 4, 2, K.hot);
  }

  R(c, 202, 83, 10, 2, K.burn);
  R(c, 202, 87, 6, 1, K.blue);
  
  metalPoly(
    c,
    {
      {8, 87},
      {34, 74},
      {127, 74},
      {105, 87},
    },
    K.steel);
  metalPoly(
    c,
    {
      {8, 87},
      {105, 87},
      {105, 94},
      {8, 94},
    },
    K.deep);
  metalPoly(
    c,
    {
      {105, 87},
      {127, 74},
      {127, 81},
      {105, 94},
    },
    K.ink);
  for (int j = 0; j < 6; j++) beam(c, 20 + j * 15, 85, 41 + j * 15, 75, K.blue);
  beam(c, 9, 86, 105, 86, K.cream);
  hazard(c, 15, 88, 83, 4);
  truss(c, 16, 95, 87, 9, 16);
  beam(c, 37, 104, 65, 114, K.blue, 3);
  beam(c, 65, 114, 92, 104, K.iron, 2);
  for (double x : {32, 55, 79, 102}) {
    R(c, x, 73, 2, 3, K.ink);
    R(c, x, 72, 2, 1, K.lamp);
  }
  R(c, 250, 62, 2, 6, K.steel);
  R(c, 250, 61, 2, 1, K.cu);
  
  for (int i = 0; i < 23; i++) {
    double x = 121 + rng.next() * 97,
      y = 70 + rng.next() * 3;
    R(c, x, y, 1 + rng.next() * 3, 1, i % 4 ? K.steel : K.cu);
  }
  for (double x : {122, 161, 202}) {
    R(c, x, 91, 12, 5, K.ink);
    R(c, x, 91, 12, 2, K.steel);
    beam(c, x + 1, 96, x + 5, 100, K.iron, 2);
    R(c, x + 5, 100, 9, 2, K.iron);
  }
  for (int j = 0; j < 5; j++) {
    R(c, 228, 69 + j * 2, 11, 1, j % 2 ? K.cream : K.blue);
    R(c, 33 + j * 2, 69 - v.crane, 1, 3, K.deep);
  }
  for (int j = 0; j < 10; j++) {
    double x = 140 + j * 8;
    R(c, x, 104 + (j % 2) * 4, 2, 6, K.rust);
    R(c, x, 105 + (j % 2) * 4, 1, 4, K.cu);
  }
  
  double dx = 105,
    dy = 55;
  beam(c, dx + 4, dy + 8, dx + 3, dy - 3, K.iron, 2);
  metalPoly(
    c,
    {
      {dx - 8, dy - 12},
      {dx + 9, dy - 3},
      {dx + 6, dy},
      {dx, dy - 1},
      {dx - 5, dy - 5},
    },
    K.steel);
  beam(c, dx - 9, dy - 13, dx + 9, dy - 4, K.cream);
  beam(c, dx, dy - 8, dx + 1, dy - 14, K.steel);
  R(c, dx + 1, dy - 15, 2, 2, K.hot);

 auto geometry=hash(c.r);startup::text(c,"S0",169,84,1,K.ink,false,true);return {std::move(c.r),geometry};
}
inline Raster sky(const catalog::Station&def,int w=674,int h=445){
 if(w<1||h<1||w>1024||h>512)throw std::runtime_error("Station sky bounds");Canvas c(w,h);Rng rng(def.seed^0x40d871u);double sunX=-.032*w,sunY=h*(.32+.1*def.hull[5]),radius=std::max(13.,h*.16),b0=rng.next()*.32+.16;int dither[]={0,2,1,3};
 auto byte=[](double x){return uint8_t(std::clamp(int(std::nearbyint(x)),0,255));}; // Uint8ClampedArray ties-to-even
 for(int y=0;y<h;++y)for(int x=0;x<w;++x){double dx=x-sunX,dy=y-sunY,dd=(std::sqrt(dx*dx+dy*dy)-radius)/h,q=std::max(0.,dd),corona=1/(1+q*q*64),lip=std::max(0.,1-std::abs(dd)*55),u=double(x)/w,ny=double(y)/h,neb=.35+.65*std::max(0.,1-3.1*std::abs(ny-b0-.4*u-.06*std::sin(u*7))),n=dither[(y%2)*2+x%2]*.62;size_t i=(size_t(y)*w+x)*4;c.r.data[i]=dd<=0?252:byte(9+neb*6+corona*76+lip*115+n);c.r.data[i+1]=byte(dd<=0?218+lip*10:18+neb*9+corona*41+lip*73+n);c.r.data[i+2]=byte(dd<=0?146+lip*32:29+neb*10+corona*12+lip*28+n);c.r.data[i+3]=255;}
 for(int i=0;i<double(w)*h/197;++i){double x=rng.next()*w,y=rng.next()*h,br=rng.next();if(std::hypot(x-sunX,y-sunY)<radius+2)continue;R(c,x,y,br>.982?2:1,1,br>.975?"#f0dcc0":br>.82?"#96a6a4":br>.45?"#5a6b73":"#384b58");if(br>.996){R(c,x-1,y,4,1,"#a7b3ad");R(c,x,y-1,1,3,"#c3c8b9");}}
 return std::move(c.r);
}
inline double smooth(double x){x=clamp(x,0.,1.);return x*x*(3-2*x);}
inline double mix(double a,double b,double t){return a+(b-a)*t;}
struct Pose{double k,x,top,px,py,endX,endY;};
inline Pose poseAt(double w,double h,double p){double k=clamp(std::min(w*.67/280,h*.68/150),.43,2.7),x=w*.63-140*k,top=h*.49-75*k,ex=x+72*k,ey=top+83*k,sx=w*.18,sy=h*.59,mx=std::max(sx+6,ex-44*k),my=top+56*k,q=smooth(p/.69),down=smooth((p-.66)/.34);return {k,x,top,mix(mix(sx,mx,q),ex,down),mix(mix(sy,my,q),ey,down),ex,ey};}
inline bool air(const yard::Visit&v){return v.stage=="hold"||v.stage=="capture"||v.stage=="release";}
inline double progress(const yard::Visit&v){return v.stage=="capture"?v.progress():v.stage=="release"?1-v.progress():0;}
inline double overlay(const yard::Visit&v){return air(v)?smooth((progress(v)-.84)/.16):1;}
inline ship::flight_art::Pose attitude(const yard::Visit&v,double u){auto q=v.pose();auto n=[&](const char*k){return q.get(web::u16(k)).number;};ship::flight_art::Pose p;p.time=v.clock;p.gear=smooth((u-.52)/.35);p.tilt=v.stage=="hold"?-.06:-.04*(1-smooth(u));p.compression=u>.995?.45:0;p.rcs=v.stage=="hold"?.09:.45;p.engine=.33*(1-u);p.left=p.right=p.engine;p.altitude=n("altitude");p.cabin={v.clock,n("hatch"),n("pilot"),false,false,true};return p;}
struct DeckPose{double x,y,scale;};
inline DeckPose deckApproach(double sx,double u){double far=1-smooth(u);return {sx-108*far,-4-59*far,.7-.47*far};}
} // namespace vy::expedition::station138

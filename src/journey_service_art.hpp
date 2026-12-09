#pragma once
#include "journey_deck_art.hpp"
namespace vy::expedition::services140 {
// Stateless orthogonal Canvas subset. Rectangles are emitted after local clipping;
// the Host remains responsible for camera, world clipping and transition opacity.
using Command=std::array<double,8>;
using Trace=std::function<void(const Command&)>;
struct Canvas {
 struct State{double x=0,y=0,sx=1,sy=1,left=-1e12,top=-1e12,right=1e12,bottom=1e12;};
 State s;std::vector<State>stack;std::array<double,4>path{};Trace emit;bool fonts=false;
 explicit Canvas(Trace t,bool labels=false):emit(std::move(t)),fonts(labels){}
 void save(){stack.push_back(s);}void restore(){if(stack.empty())throw std::runtime_error("Service transform underflow");s=stack.back();stack.pop_back();}
 void translate(double x,double y){s.x+=x*s.sx;s.y+=y*s.sy;}void scale(double x,double y){s.sx*=x;s.sy*=y;}
 void beginPath(){path={s.left,s.top,s.right,s.bottom};}
 void rect(double x,double y,double w,double h){path={s.x+x*s.sx,s.y+y*s.sy,s.x+(x+w)*s.sx,s.y+(y+h)*s.sy};}
 void clip(){s.left=std::max(s.left,path[0]);s.top=std::max(s.top,path[1]);s.right=std::min(s.right,path[2]);s.bottom=std::min(s.bottom,path[3]);}
 void fill(double x,double y,double w,double h,const char*col){double l=std::max(s.left,s.x+x*s.sx),t=std::max(s.top,s.y+y*s.sy),r=std::min(s.right,s.x+(x+w)*s.sx),b=std::min(s.bottom,s.y+(y+h)*s.sy);if(r<=l||b<=t)return;auto c=startup::rgb(col);emit({l,t,r-l,b-t,double(c.r),double(c.g),double(c.b),1});}
};
inline void block(Canvas&c,double x,double y,double w,double h,const char*col){if(w>0&&h>0)c.fill(jr(x),jr(y),jr(w),jr(h),col);}
inline void cut(Canvas&c,double x,double y,double w,double h,const char*col,double n=2){n=std::max(0.,std::min({n,std::floor((h-1)/2),std::floor((w-1)/2)}));if(!n){block(c,x,y,w,h,col);return;}block(c,x+n,y,w-2*n,h,col);block(c,x,y+n,n,h-2*n,col);block(c,x+w-n,y+n,n,h-2*n,col);if(n>1){block(c,x+1,y+1,n-1,h-2,col);block(c,x+w-n,y+1,n-1,h-2,col);}}
inline void plate(Canvas&c,double x,double y,double w,double h,const char*fill,const char*rim){cut(c,x,y,w,h,"#122128");cut(c,x+1,y+1,w-2,h-2,fill);block(c,x+3,y+1,w-6,1,rim);block(c,x+3,y+h-2,w-6,1,"#15272e");}
inline void drawText(Canvas&c,const std::string&text,double x,double y,const char*col,int k=1,const std::string&align="left"){
 if(!c.fonts)return;if(align=="center")x-=jr((text.size()*6-1)*k/2.);
 for(auto ch:startup::unicode(text)){auto*g=startup::glyph(ch,true);if(g)for(int j=0;j<g->count;++j){auto sp=startup::uiSpans[g->offset+j];block(c,x+k*sp.x,y+k*sp.y,k*sp.w,k,col);}x+=6*k;}
}
inline void beam(Canvas&c,double x0,double y0,double x1,double y1,const char*col,int n=1){x0=jr(x0);y0=jr(y0);x1=jr(x1);y1=jr(y1);int m=int(std::max({std::abs(x1-x0),std::abs(y1-y0),1.}));for(int i=0;i<=m;++i)c.fill(jr(x0+(x1-x0)*i/m),jr(y0+(y1-y0)*i/m),n,n,col);}
inline void metalPoly(Canvas&c,std::initializer_list<std::array<double,2>>points,const char*col){std::vector<std::array<double,2>>p(points);double lo=p[0][1],hi=lo;for(auto&q:p){lo=std::min(lo,q[1]);hi=std::max(hi,q[1]);}for(int y=int(std::floor(lo));y<int(std::ceil(hi));++y){double s=y+.5;std::vector<double>xx;for(size_t i=0;i<p.size();++i){auto a=p[i],b=p[(i+1)%p.size()];if((a[1]<=s&&b[1]>s)||(b[1]<=s&&a[1]>s))xx.push_back(a[0]+(b[0]-a[0])*(s-a[1])/(b[1]-a[1]));}std::sort(xx.begin(),xx.end());for(size_t i=0;i+1<xx.size();i+=2)c.fill(jr(xx[i]),y,std::max(0,jr(xx[i+1])-jr(xx[i])),1,col);}}
inline void hazard(Canvas&c,double x,double y,double w,double h){block(c,x,y,w,h,deck139::K.rust);for(int j=0;j<h;++j)for(int i=-int(h);i<w;i+=9){double a=clamp(i+h-j,0.,w),b=clamp(i+h-j+4,0.,w);block(c,x+a,y+j,b-a,1,deck139::K.light);}}
// land_ink P/L are EVA's scan converter and Bresenham, NOT the hull's helpers.
inline void evaPoly(Canvas&c,std::initializer_list<std::array<double,2>>points,const char*col){std::vector<std::array<double,2>>p(points);double lo=1e5,hi=-1e5;for(auto&q:p){lo=std::min(lo,q[1]);hi=std::max(hi,q[1]);}for(int y=int(std::ceil(lo-.5));y<hi-.5;++y){std::vector<double>xx;double sy=y+.5;for(size_t i=0,j=p.size()-1;i<p.size();j=i++){auto a=p[j],b=p[i];if((a[1]>sy)!=(b[1]>sy))xx.push_back(a[0]+(sy-a[1])*(b[0]-a[0])/(b[1]-a[1]));}std::sort(xx.begin(),xx.end());for(size_t i=0;i+1<xx.size();i+=2){double l=std::ceil(xx[i]-.5),r=std::ceil(xx[i+1]-.5);if(r>l)c.fill(l,y,r-l,1,col);}}}
inline void evaLine(Canvas&c,double ax,double ay,double bx,double by,const char*col,int n=1){int x=jr(ax),y=jr(ay),xx=jr(bx),yy=jr(by),dx=std::abs(xx-x),sx=x<xx?1:-1,dy=-std::abs(yy-y),sy=y<yy?1:-1,err=dx+dy;for(;;){c.fill(x,y,n,n,col);if(x==xx&&y==yy)break;int e=2*err;if(e>=dy){err+=dy;x+=sx;}if(e<=dx){err+=dx;y+=sy;}}}
// Original137 ordinary furniture follows, with independent verbatim JS command corpus.
namespace supply {
inline constexpr const auto&K=deck139::K;
inline constexpr const char*iv="#e0d6b6",*shine="#fff0cb",*dust="#a69e88",*burn="#9e532f",*orange="#ed984d",*night="#202b30",*shadow="#495654",*glass="#233e4c",*sea="#7eb5b0";
inline void band(Canvas&c,double x,double y,double w,double h,const char*a=iv,const char*b=dust) {
  cut(c, x, y, w, h, night, 2);
  cut(c, x + 1, y + 1, w - 2, h - 2, b, 1);
  block(c, x + 2, y + 1, w - 4, 2, a);
  block(c, x + 2, y + h - 3, w - 4, 1, shadow);
}
inline void ring(Canvas&c,double x,double y,double r,const char*col) {
  for (int i = -r; i <= r; i++) {
    const auto dx = jr(std::sqrt(r * r - i * i));
    block(c, x - dx, y + i, 2 * dx + 1, 1, col);
  }
}
inline void bolt(Canvas&c,double x,double y) {
  block(c, x, y, 2, 2, shadow);
  block(c, x, y, 1, 1, shine);
}
inline void caseArt(Canvas&c,double cx,double base,double w=22,double h=11) {
  const auto x = jr(cx - w / 2),
    y = jr(base - h),
    rib = std::max(2, jr(w * 0.1));
  block(c, cx - w * 0.18, y - 2, w * 0.36, 2, night);
  block(c, cx - w * 0.13, y - 3, w * 0.26, 1, shine);
  band(c, x, y, w, h);
  block(c, x + 2, y + h * 0.49, w - 4, 1, shadow);
  for (double u : {0.18, 0.73}) {
    const auto a = x + w * u;
    block(c, a, y + 1, rib, h - 2, burn);
    block(c, a, y + 1, rib - 1, h * 0.59, orange);
    block(c, a - 1, y + h * 0.45, rib + 1, 2, night);
    block(c, a, y + h * 0.45, rib - 1, 1, shine);
  }
  if (w > 40) {
    const auto tag = x + w * 0.45;
    block(c, x + 4, y + 3, w * 0.12, 1, shine);
    block(c, x + w * 0.26, y + 5, w * 0.42, 2, iv);
    for (double u : {0.31, 0.38, 0.63, 0.7}) {
      block(c, x + w * u, y + h * 0.2, 1, h * 0.62, dust);
      block(c, x + w * u + 1, y + h * 0.2, 1, h * 0.62, "#cfc3a5");
    }
    band(c, tag - 3, y + 6, 19, 7, iv, glass);
    block(c, tag, y + 9, 6, 1, sea);
    for (int i = 0; i < 4; i++) block(c, tag + 7 + i * 2, y + 8, 1, 3, dust);
    for (double u : {0.06, 0.86}) {
      bolt(c, x + w * u, y + h - 5);
      block(c, x + w * u, y + 4, w * 0.07, 2, dust);
    }
    block(c, x + 4, y + h - 6, w * 0.17, 1, iv);
  }
  block(c, cx - 2, y + h * 0.58, 4, 2, night);
  block(c, cx - 1, y + h * 0.58, 2, 1, sea);
}

inline void benchArt(Canvas&c,double x,double y,double clock) {
  c.save();
  c.translate(jr(x), jr(y));
  auto r = [&](double x,double y,double w,double h,const char*col){block(c,x,y,w,h,col);};
  
  cut(c, -25, -42, 50, 21, night, 2);
  r(-23, -40, 46, 17, K.deep); r(-22, -40, 44, 1, K.edge);
  r(-21, -37, 19, 12, K.ink); r(-19, -35, 15, 7, "#233e46");
  r(-18, -31, 4, 1, sea); r(-14, -33, 1, 2, sea); r(-13, -34, 4, 1, K.mint);
  r(-9, -33, 1, 2, sea); r(-8, -31, 3, 1, sea);
  for (int i=0; i<3; i++) r(-20 + 4*i, -25, 2, 1, i==0 && std::sin(clock*3)>0 ? K.lamp : K.cu);
  for (int i=0; i<4; i++) r(2+5*i, -37, 2, 2, K.ink);
  r(3,-36,2,7,K.steel); r(2,-30,4,2,K.light); r(2,-28,1,2,K.light); r(5,-28,1,2,K.light);
  beam(c,12,-34,15,-31,K.cream,2); beam(c,15,-31,18,-28,K.cu,2); r(10,-36,2,3,K.cream); r(13,-36,2,2,K.cream);
  
  r(-26,-17,51,4,night); r(-24,-14,22,12,K.cut); r(-23,-13,20,4,K.steel);
  r(-23,-8,20,4,K.blue); r(-17,-12,8,1,K.cream); r(-17,-7,8,1,K.edge);
  beam(c,3,-4,22,-14,K.iron,2); r(21,-15,4,14,K.steel); r(22,-14,2,12,K.iron);
  r(-24,-4,5,4,night); r(20,-3,6,3,night); r(-26,-1,8,1,K.edge); r(18,-1,9,1,K.edge);
  r(-29,-19,58,4,night); r(-28,-19,56,1,K.cream); r(-27,-18,54,1,K.light);
  
  c.save(); c.translate(9,0);
  r(-15,-21,16,2,K.iron); r(-11,-24,8,3,K.cut);
  cut(c,-17,-33,17,12,night,3); cut(c,-16,-32,15,10,iv,2);
  r(-13,-32,9,1,shine); r(-14,-29,11,5,glass); r(-13,-28,9,1,sea); r(-13,-27,3,1,K.mint);
  r(-2,-28,3,4,K.cu); r(-15,-24,3,1,dust); r(-8,-23,6,1,dust);
  c.restore();
  
  r(10,-21,12,2,K.edge); r(13,-25,5,4,K.blue); r(9,-26,13,2,K.cu);
  r(9,-28,3,3,K.cream); r(19,-28,3,3,K.cream); r(21,-24,5,1,K.edge); r(25,-25,1,4,K.light);
  c.restore();
}

inline void drumArt(Canvas&c,double x,double y,double t,double sale,const std::string&lang) {
  c.save();
  c.translate(jr(x), jr(y));
  
  block(c, -32, -3, 64, 4, K.ink);
  band(c, -29, -12, 58, 13, K.edge, K.steel);
  hazard(c, -27, -6, 12, 3);
  hazard(c, 16, -6, 11, 3);
  cut(c, -30, -56, 60, 48, night, 5);
  cut(c, -28, -54, 56, 43, K.steel, 4);
  cut(c, -26, -52, 52, 37, glass, 4);
  metalPoly(
    c,
    {
      {-24, -46},
      {-17, -50},
      {15, -50},
      {24, -46},
      {24, -24},
      {18, -19},
      {-18, -19},
      {-24, -24},
    },
    "#314e58");
  metalPoly(
    c,
    {
      {-24, -43},
      {-16, -47},
      {16, -47},
      {24, -43},
      {24, -23},
      {15, -20},
      {-16, -20},
      {-24, -23},
    },
    "#162e3a");
  const auto progress = sale > 0 ? clamp(1 - sale / 2.1, 0., 1.) : 0;
  const auto spin = clamp(progress / 0.27, 0., 1.),
    drop = clamp((progress - 0.36) / 0.45, 0., 1.),
    push = clamp((progress - 0.82) / 0.16, 0., 1.);
  c.save();
  c.beginPath();
  c.rect(-24, -51, 48, 34);
  c.clip();
  
  for (double by : {-33, -20}) {
    metalPoly(
      c,
      {
        {-24, by - 1},
        {-17, by - 4},
        {15, by - 4},
        {24, by - 1},
        {17, by + 3},
        {-17, by + 3},
      },
      K.steel);
    metalPoly(
      c,
      {
        {-22, by - 1},
        {-16, by - 3},
        {15, by - 3},
        {22, by - 1},
        {16, by + 1},
        {-16, by + 1},
      },
      K.deep);
    block(c, -17, by + 2, 34, 1, K.edge);
  }
  block(c, -3, -48, 5, 28, K.blue);
  block(c, -2, -48, 2, 28, K.steel);
  for (int k = -2; k <= 2; k++) caseArt(c, -16 + k * 28 + jr(spin * 28), -33, 14, 8);
  block(c, -26, -31, 52, 2, K.steel);
  block(c, -26, -29, 52, 1, K.ink);
  block(c, -22, -47, 43, 2, K.iron);
  caseArt(c, -14, -19, 14, 7);
  caseArt(c, 17, -19, 14, 7);
  for (double z : {-22, 19}) {
    beam(c, z, -50, z - 7, -36, "#456674", 1);
    beam(c, z + 2, -50, z - 3, -39, "#34535f");
  }
  c.restore();
  
  const auto gx = jr(9 * std::min(1., spin)),
    gy = jr(-37 + drop * 26);
  block(c, -2, -50, 4, 7, orange);
  beam(c, 0, -44, gx + 4, gy - 7, K.steel, 3);
  beam(c, gx + 4, gy - 7, gx, gy - 3, K.cream, 2);
  block(c, gx - 6, gy - 3, 13, 2, orange);
  block(c, gx - 6, gy - 2, 2, 4, K.edge);
  block(c, gx + 5, gy - 2, 2, 4, K.edge);
  cut(c, -9, -14, 32, 12, night, 2);
  block(c, -7, -13, 28, 2, K.iron);
  if (sale > 0) caseArt(c, gx, gy + 7 + push * 2, 17, 8);
  else {
    block(c, -5, -11, 24, 5, K.blue);
    block(c, -6, -5, 26, 1, K.edge);
    caseArt(c, gx, gy + 7, 17, 8);
  }
  for (double d : {-1, 1}) {
    beam(c, d * 21, -52, d * 27, -47, K.edge, 2);
    beam(c, d * 27, -22, d * 21, -17, K.iron, 2);
    block(c, d > 0 ? 23 : -25, -44, 3, 7, "#496776");
  }
  beam(c, -23, -41, -20, -45, "#6f8b91");
  block(c, 21, -44, 1, 11, "#607b80");
  block(c, -29, -48, 3, 30, K.edge);
  block(c, 26, -48, 2, 30, K.deep);
  block(c, -24, -53, 48, 2, iv);
  band(c, -24, -68, 48, 13, K.edge, night);
  drawText(c, "ORBE 01", 0, -65, shine, 1, "center");
  block(c, -26, -11, 8, 4, progress > 0 ? orange : sea);
  block(c, -16, -10, 2, 2, K.hot);
  bolt(c, 24, -14);
  c.restore();
}

}
inline void reactorCoil(Canvas&c,double x,double y,double scale,bool lit) {
  const auto ink = "#14242e",
    edge = "#52696a",
    cu = "#b3754e",
    amber = "#f4b67c",
    card = "#e5dbc4",
    mint = "#a3e3cc",
    muted = "#a3b5b3";
  c.save();
  c.translate(jr(x), jr(y));
  c.scale(scale, scale);
  evaPoly(
    c,
    {
      {-25, -4},
      {-20, -9},
      {16, -9},
      {23, -5},
      {23, 4},
      {17, 9},
      {-19, 9},
      {-25, 4},
    },
    ink);
  block(c, -23, -3, 46, 7, edge);
  block(c, -18, -7, 34, 14, "#804d3f");
  block(c, -16, -6, 32, 3, "#f5c88a");
  for (double i = -16; i < 14; i += 6) {
    evaPoly(
      c,
      {
        {i, -8},
        {i + 3, -8},
        {i + 6, -4},
        {i + 6, 5},
        {i + 2, 8},
        {i - 1, 8},
        {i + 2, 4},
        {i + 2, -4},
      },
      cu);
    evaLine(c, i, -7, i + 3, -4, amber);
    block(c, i + 3, -3, 1, 7, "#df9a62");
  }
  for (double q : {-23, 16}) {
    block(c, q, -6, 6, 12, "#3c5661");
    block(c, q + 1, -6, 3, 2, card);
    block(c, q + 1, 3, 4, 2, muted);
    block(c, q + 1, -1, 3, 3, lit ? mint : "#7d8d84");
  }
  block(c, -27, -2, 4, 5, muted);
  block(c, 22, -2, 5, 4, cu);
  c.restore();
}

namespace reactor {
const auto ink = "#14242e",
  deep = "#1c303b",
  edge = "#52696a",
  cu = "#b3754e",
  amber = "#f4b67c",
  card = "#e5dbc4",
  mint = "#a3e3cc",
  muted = "#a3b5b3",
  crimson = "#ee7d71";
inline void engineeringBench(Canvas&c,double x,double y,double clock) {
  c.save();
  c.translate(x, y);
  block(c, -35, -7, 70, 7, ink);
  block(c, -29, -25, 58, 19, edge);
  block(c, -26, -23, 52, 15, deep);
  block(c, -25, -9, 51, 2, cu);
  for (double k : {-24, 19}) {
    block(c, k, -10, 5, 8, "#858c82");
    block(c, k, -29, 4, 6, amber);
  }
  reactorCoil(c, 0, -31, 1, false);
  block(c, -13, -17, 25, 7, ink);
  for (int j = 0; j < 4; j++)
    block(
      c,
      -10 + j * 6,
      -15,
      4,
      2,
      std::sin(clock * 2 - j) > 0.3 ? mint : edge);
  c.restore();
}

}
namespace magazine {
const auto ink = "#11232b",
  slate = "#273e47",
  edge = "#658682",
  am = "#f2b37f",
  mint = "#a1dbc7",
  ivory = "#eee6d3",
  muted = "#b2c0b5";
inline void magazineArt(Canvas&c,double x,double y) {
  plate(c,x-32,y-39,64,38,slate,edge);
  block(c, x - 28, y - 34, 56, 15, ink);
  for (int i = 0; i < 5; i++) {
    block(c, x - 24 + i * 7, y - 30, 4, 8, "#64cad2");
    block(c, x - 24 + i * 7, y - 31, 4, 2, ivory);
  }
  block(c, x + 15, y - 28, 7, 5, am);
  drawText(c, "AC / 02", x, y - 14, ivory, 1, "center");
}

}
inline void millInk(Canvas&c,double x,double y,double t){block(c,x-30,y-3,62,4,"#18262c");for(int i=-1;i<2;i+=2){block(c,x+i*22-3,y-9,7,7,"#79765e");}block(c,x-28,y-29,56,22,"#425462");block(c,x-26,y-28,52,3,"#b69e76");block(c,x-24,y-36,19,8,"#8a725b");block(c,x-26,y-38,23,3,"#d5bd91");block(c,x-19,y-37,12,2,"#1a2a34");block(c,x+4,y-41,17,13,"#3d4f54");block(c,x+6,y-39,13,8,"#17272e");block(c,x+8,y-37,4,3,"#f4786b");block(c,x+14,y-37,3,3,"#c798df");block(c,x-19,y-22,36,9,"#182d32");for(int j=0;j<7;j++)block(c,x-16+j*5,y-20+jr(t?std::sin(26*t+j):0),2,5,"#96b7a9");block(c,x+18,y-16,5,8,"#d69f69");}

inline void draw(Canvas&c,int kind,double x,double y,double clock,double sale=0,double mill=0){
 if(kind==0)supply::drumArt(c,x,y,clock,sale,"es");else if(kind==1)supply::benchArt(c,x,y,clock);else if(kind==2)reactor::engineeringBench(c,x,y,clock);else if(kind==3)magazine::magazineArt(c,x,y);else if(kind==4)millInk(c,x,y,mill);else throw std::runtime_error("Unknown ordinary service art");
}
inline int kind(const std::string&panel){return panel=="shop"?0:panel=="workbench"?1:panel=="shipyard"?2:panel=="armory"?3:panel=="mineralMill"?4:-1;}
template<class Rect>inline int visit(const yard::Visit&v,const deck139::Camera&cam,Rect rect){
 if(v.def().fortress||v.def().id!="S0")return -1;int k=kind(yard::service(v.def(),v.node).panel);if(k<0)return k;
 auto a=std::find_if(v.cell().anchors.begin(),v.cell().anchors.end(),[](const auto&q){return q.kind=="fixture-01";});if(a==v.cell().anchors.end())return -1;
 Canvas c([&](const Command&q){rect(cam.x(q[0]),cam.y(q[1]),q[2]*cam.scale,q[3]*cam.scale,uint32_t(q[4])<<24|uint32_t(q[5])<<16|uint32_t(q[6])<<8|255);},true);
 draw(c,k,a->x,0,v.clock,v.saleTime,v.millTime);return k;
}
} // namespace vy::expedition::services140

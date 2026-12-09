#pragma once
#include "journey_station_art.hpp"
#include <cstdio>
namespace vy::expedition::deck139 {
constexpr double Y=161,M=16;
struct Palette:station138::Palette{const char*space="#0b131c";};inline const Palette K{};
// Original drawing commands retained for independent QA. No trace is stored at runtime.
struct Paint {double r=0,g=0,b=0,a=1;bool gradient=false;double x0=0,y0=0,x1=0,y1=0;RGB middle{},last{};
 Paint()=default;Paint(const char*s){if(s[0]=='#'){auto c=startup::rgb(s);r=c.r;g=c.g;b=c.b;}else if(std::sscanf(s,"rgba(%lf,%lf,%lf,%lf)",&r,&g,&b,&a)!=4)throw std::runtime_error("Deck paint invalid");}
};
using Command=std::array<double,19>;using Trace=std::function<void(const Command&)>;
struct Canvas {startup::Canvas base;double offset=M;Trace trace;bool raster=true;Canvas(int w,int h,Trace t={},bool render=true,double dx=M):base(w,h),offset(dx),trace(std::move(t)),raster(render){}
 void fill(double x,double y,double w,double h,Paint p){
  x+=offset;if(trace)trace({x,y,w,h,double(p.gradient),p.r,p.g,p.b,p.a,p.gradient?p.x0+offset:0,p.y0,p.gradient?p.x1+offset:0,p.y1,double(p.middle.r),double(p.middle.g),double(p.middle.b),double(p.last.r),double(p.last.g),double(p.last.b)});
  if(!raster||w<=0||h<=0)return;
  if(!p.gradient){base.alpha=p.a;base.rect(x,y,w,h,{uint8_t(p.r),uint8_t(p.g),uint8_t(p.b)});base.alpha=1;return;}
  double dx=p.x1-p.x0,dy=p.y1-p.y0,den=dx*dx+dy*dy;
  for(int yy=std::max(0,int(y));yy<std::min(base.r.h,int(y+h));++yy)for(int xx=std::max(0,int(x));xx<std::min(base.r.w,int(x+w));++xx){double t=clamp(((xx+.5-offset-p.x0)*dx+(yy+.5-p.y0)*dy)/den,0.,1.);RGB a{uint8_t(p.r),uint8_t(p.g),uint8_t(p.b)},b=p.middle;double u=t/.52;if(t>.52){a=p.middle;b=p.last;u=(t-.52)/.48;}base.pixel(xx,yy,{uint8_t(jr(a.r+(b.r-a.r)*u)),uint8_t(jr(a.g+(b.g-a.g)*u)),uint8_t(jr(a.b+(b.b-a.b)*u))},1);}
 }
};
inline void R(Canvas&c,double x,double y,double w,double h,Paint p){if(w>0&&h>0)c.fill(jr(x),jr(y),jr(w),jr(h),p);}
inline void drawText(Canvas&c,const std::string&s,double x,double y,const char*col,int scale=1,const std::string&align="left"){if(!c.raster)return;if(align=="center")x=jr(x-(s.size()*6-1)*scale/2.);startup::text(c.base,s,jr(x+c.offset),jr(y),scale,col,false,true);}
struct Window{double x,y,w,h,count;};
inline void beam(Canvas&c,double x0,double y0,double x1,double y1,Paint col,int n=1){x0=jr(x0);y0=jr(y0);x1=jr(x1);y1=jr(y1);int m=int(std::max({std::abs(x1-x0),std::abs(y1-y0),1.}));for(int i=0;i<=m;++i)c.fill(jr(x0+(x1-x0)*i/m),jr(y0+(y1-y0)*i/m),n,n,col);}
inline void metalPoly(Canvas&c,std::initializer_list<std::array<double,2>>points,Paint col){std::vector<std::array<double,2>>p(points);double lo=p[0][1],hi=lo;for(auto&q:p){lo=std::min(lo,q[1]);hi=std::max(hi,q[1]);}for(int y=int(std::floor(lo));y<int(std::ceil(hi));++y){double s=y+.5;std::vector<double>xx;for(size_t i=0;i<p.size();++i){auto a=p[i],b=p[(i+1)%p.size()];if((a[1]<=s&&b[1]>s)||(b[1]<=s&&a[1]>s))xx.push_back(a[0]+(b[0]-a[0])*(s-a[1])/(b[1]-a[1]));}std::sort(xx.begin(),xx.end());for(size_t i=0;i+1<xx.size();i+=2)c.fill(jr(xx[i]),y,std::max(0,jr(xx[i+1])-jr(xx[i])),1,col);}}
inline void truss(Canvas&c,double x,double y,double w,double h,double step,bool dark=false){auto a=dark?K.cut:K.iron,b=dark?K.blue:K.edge;R(c,x,y,w,h>14?3:2,a);R(c,x,y+h,w,3,K.cut);R(c,x,y,w,1,b);R(c,x,y+h,w,1,a);for(double j=0;j<w-1;j+=step){double n=std::min(w-1-j,step);beam(c,x+j,y+2,x+j+n*.5,y+h-1,a,2);beam(c,x+j+n*.5,y+h-1,x+j+n,y+2,a,2);R(c,x+j,y,2,2,b);}}
inline void hazard(Canvas&c,double x,double y,double w,double h){R(c,x,y,w,h,K.rust);for(int j=0;j<h;++j)for(int i=-int(h);i<w;i+=9){double a=clamp(i+h-j,0.,w),b=clamp(i+h-j+4,0.,w);R(c,x+a,y+j,b-a,1,K.light);}}
inline void tank(Canvas&c,double x,double y,double w,double h,bool dark=false){auto a=dark?K.deep:K.blue;metalPoly(c,{{x+4,y},{x+w-4,y},{x+w,y+4},{x+w,y+h-4},{x+w-4,y+h},{x+4,y+h},{x,y+h-4},{x,y+4}},K.ink);R(c,x+2,y+4,w-4,h-8,a);R(c,x+4,y+2,w-8,h-4,a);R(c,x+5,y+2,3,h-4,dark?K.blue:K.steel);R(c,x+4,y+1,w-8,2,K.edge);R(c,x+w-5,y+4,3,h-8,K.cut);for(double yy:{5.,h-8}){R(c,x,y+yy,w,3,K.ink);R(c,x+1,y+yy,w-2,1,K.steel);}R(c,x+w/2-2,y-3,4,3,K.iron);}
inline void inset(Canvas&c,double x,double y,double w,double h,Paint fill) {
  R(c, x, y, w, h, K.space);
  R(c, x + 1, y + 1, w - 2, h - 2, fill);
  R(c, x + 2, y + 1, w - 4, 1, K.iron);
  R(c, x + 2, y + h - 1, w - 4, 1, K.steel);
}
inline void dots(Canvas&c,double x,double y,double w,Rng&rng) {
  for (int i = 0; i < w; i += 14) {
    R(c, x + i, y, 2, 2, K.ink);
    if (rng.next() > 0.18) R(c, x + i, y, 1, 1, K.edge);
  }
}

inline Window glazing(Canvas&c,double x,double y,double w,double h,Rng&rng,bool depth) {
  const int count = std::max<double>(1, jr(w / (depth ? 42 : 29)));
  inset(c, x - 4, y - 4, w + 8, h + 8, K.iron);
  R(c, x - 2, y - 2, w + 4, h + 4, K.ink);
  for (int i = 0; i < count; i++) {
    const double a = x + std::floor((i * w) / count),
      b = x + std::floor(((i + 1) * w) / count) - 3;
    const double pw = b - a;
    
    Paint g("#11232e");g.gradient=true;g.x0=a;g.y0=y;g.x1=a+pw*.4;g.y1=y+h;

    g.middle=startup::rgb(i==0?"#3d4542":"#263940");
    g.last=startup::rgb(i==0?"#836e4d":"#535951");
    R(c, a, y, pw, h, g);
    for (int k = 0; k < (pw * h) / 85; k++) {
      const double xx = a + std::floor(rng.next() * pw),
        yy = y + std::floor(rng.next() * (h - 3));
      R(c, xx, yy, 1, 1, rng.next() > 0.69 ? "#d8c9a6" : "#748181");
    }
    
    if (depth && pw > 18) {
      const double q = y + h - 7;
      R(c, a, q, pw, 2, "#283943");
      for (int j = 2; j < pw - 8; j += 14) beam(c, a + j, q + 1, a + j + 6, q + 6, "#394951");
    }
    R(c, a, y + h - 1, pw, 1, K.light);
    R(c, b, y, 1, h, K.blue);
    R(c, b + 1, y, 1, h, K.cream);
    if (i == 0) {
      R(c, a, y, 2, h, K.cu);
      beam(c, a + 3, y + 2, a + std::min<double>(pw - 3, 10), y + 2, "#68746f");
    }
  }
  for (double k : {0, 1}) {
    const double z = k ? x + w - 1 : x;
    for (int j = 0; j < 6; j++) {
      R(c, k ? z - 5 + j : z, y + j, 6 - j, 1, K.iron);
      R(c, k ? z - 5 + j : z, y + h - j - 1, 6 - j, 1, K.blue);
    }
  }
  R(c, x - 3, y + h + 2, w + 6, 2, K.cream);
  R(c, x - 2, y + h + 4, w + 5, 2, K.rust);
  return { x, y, w, h, double(count) };
}
inline void rays(Canvas&c,const Window&win,double edge) {
  const double x=win.x,y=win.y,w=win.w,h=win.h,count=win.count,
    top = y + h + 6,
    drop = Y - 6 - top,
    lean = 0.99;
  for (int j = 0; j < count; j++) {
    const double a = x + std::floor((j * w) / count),
      b = x + std::floor(((j + 1) * w) / count) - 4;
    if (b <= a) continue;
    const double da = std::min<double>(edge, a + drop * lean),
      db = std::min<double>(edge, b + drop * lean),
      end = Y + 10,
      endA = std::min<double>(edge, da + 23),
      endB = std::min<double>(edge, db + 23);
    metalPoly(
      c,
      {
        {a, top},
        {b, top},
        {db, Y - 6},
        {da, Y - 6},
      },
      "rgba(249,179,93,.23)");
    metalPoly(
      c,
      {
        {da, Y - 6},
        {db, Y - 6},
        {endB, end},
        {endA, end},
      },
      "rgba(255,193,104,.44)");
    if (j == 0) beam(c, da, Y - 5, endA, end - 1, "rgba(241,171,90,.33)");
  }
}

inline void servicePlaque(Canvas&c,double x,double top,const std::string&name) {
  
  
  std::string chars=name;for(auto&ch:chars)ch=char(std::toupper(static_cast<unsigned char>(ch)));bool two=chars.find(' ')!=std::string::npos;
  auto size=[&](char ch){return two&&(ch=='E'||ch=='L'||ch==' ')?4:5;};int ink=-1;for(char ch:chars)ink+=size(ch)+1;double width=std::max<double>(33,ink+(two?4:6)),left=x-(int(width)>>1),y=top-4;
  inset(c, left, y, width, 11, K.ink);
  R(c, left + 1, y + 5, 1, 1, K.cu);
  R(c, left + width - 2, y + 5, 1, 1, K.cu);
  double pen = x - (ink >> 1);
  for (char ch : chars) {
    if (two && (ch == 'E' || ch == 'L')) {
      R(c, pen, y + 2, 1, 7, K.hot); R(c, pen, y + 8, 4, 1, K.hot);
      if (ch == 'E') { R(c, pen, y + 2, 4, 1, K.hot); R(c, pen, y + 5, 3, 1, K.hot); }
    } else if (ch != ' ') drawText(c, std::string(1,ch), pen, y + 2, K.hot);
    pen += size(ch) + 1;
  }
}
inline void hatch(Canvas&c,double x,const std::string&dst,Paint accent,bool wide,const std::string&serviceName="") {
  const double half = wide ? 23 : 17,
    top = Y - (wide ? 71 : 64),
    h = Y - top;
  metalPoly(
    c,
    {
      {x - half - 5, Y},
      {x - half - 5, top + 9},
      {x - half + 4, top},
      {x + half - 4, top},
      {x + half + 5, top + 9},
      {x + half + 5, Y},
    },
    K.ink);
  metalPoly(
    c,
    {
      {x - half - 2, Y},
      {x - half - 2, top + 9},
      {x - half + 4, top + 3},
      {x + half - 4, top + 3},
      {x + half + 2, top + 9},
      {x + half + 2, Y},
    },
    K.iron);
  R(c, x - half, top + 9, half * 2, h - 9, K.deep);
  R(c, x - half + 2, top + 11, half - 3, h - 15, K.blue);
  R(c, x + 1, top + 11, half - 3, h - 15, K.blue);
  R(c, x - half + 4, top + 15, half - 8, 12, K.cut);
  R(c, x + 4, top + 15, half - 8, 12, K.cut);
  R(c, x - half + 4, top + 15, half - 8, 1, K.edge);
  R(c, x + 4, top + 15, half - 8, 1, K.steel);
  for (double sign : {-1, 1}) {
    beam(c, x + sign * (half - 4), top + 36, x + sign * 4, top + 42, K.iron, 2);
    R(c, x + sign * (half + 4), top + 20, 2, 18, K.steel);
  }
  R(c, x - half - 5, Y - 3, half * 2 + 11, 3, K.steel);
  R(c, x - half - 1, Y - 2, half * 2 + 2, 1, accent);
  if (!serviceName.empty()) servicePlaque(c, x, top, serviceName);
  else {
    const double lab = std::max<double>(35, 6 * double(dst.size()) + 6);
    inset(c, x - std::floor(lab / 2), top - 12, lab, 11, K.deep);
    drawText(c, dst, x, top - 10, K.hot, 1, "center");
  }
  R(c, x + half + 5, Y - 30, 5, 10, K.ink);
  R(c, x + half + 6, Y - 29, 3, 3, accent);
  R(c, x + half + 6, Y - 23, 2, 1, K.steel);
}


inline void openSeal(Canvas&c,const catalog::Node&n,const catalog::Door&d,double amount) {
  const bool wide = n.type == "hub" || n.type == "dock";
  const double hw = wide ? 23 : 17,
    yt = -(wide ? 71 : 64) + 10,
    ht = -yt - 3,
    gap = jr((hw - 4) * amount);
  if (gap < 1) return;
  const double x = d.x;
  R(c, x - hw, yt, hw * 2, ht, K.cut);
  R(c, x - gap, yt + 1, gap * 2, ht - 1, K.space);
  R(c, x - gap, yt + 8, 1, ht - 9, K.rust);
  R(c, x - gap + 2, yt + 9, 1, ht - 14, K.blue);
  R(c, x + gap - 2, yt + 9, 1, ht - 14, K.blue);
  if (gap > 4) {
    R(c, x - gap + 3, -11, gap * 2 - 6, 6, K.deep);
    beam(c, x - gap + 3, -9, x - gap, -5, K.steel);
    beam(c, x + gap - 4, -9, x + gap - 1, -5, K.steel);
    R(c, x - 2, -11, 4, 1, K.light);
  }
  for (auto ab : {std::array<double,2>{x-hw,x-gap},std::array<double,2>{x+gap,x+hw}}) { double a=ab[0],b=ab[1];
    const double w = b - a;
    R(c, a, yt + 1, w, ht - 2, K.blue);
    R(c, a + 1, yt + 6, w - 2, 9, K.cut);
    R(c, a + 1, yt + 6, w - 2, 1, K.steel);
    R(c, a + 1, yt + 25, w - 2, 2, K.iron);
  }
  R(c, x - gap - 1, yt + 2, 1, ht - 3, K.edge);
  R(c, x + gap, yt + 2, 1, ht - 3, K.steel);
  R(c, x + hw + 6, -29, 3, 3, K.hot);
}
inline void plateFloor(Canvas&c,double w,Rng&rng) {
  R(c, 0, Y - 6, w, 17, K.iron);
  R(c, 0, Y - 6, w, 2, K.steel);
  R(c, 0, Y + 7, w, 4, K.blue);
  for (double x = -14; x < w; x += 33) {
    beam(c, x, Y - 4, x + 13, Y + 6, K.deep);
    beam(c, x + 1, Y - 4, x + 14, Y + 6, K.steel);
  }
  R(c, 0, Y + 11, w, 15, K.deep);
  R(c, 0, Y + 11, w, 2, K.edge);
  R(c, 0, Y + 23, w, 3, K.ink);
  for (double x = 5; x < w - 19; x += 33) {
    R(c, x, Y + 16, 22, 5, K.cut);
    for (int j = 0; j < 4; j++) R(c, x + 2 + j * 5, Y + 17, 2, 2, K.iron);
  }
  truss(c, 0, Y + 26, w, 14, 36, true);
  dots(c, 5, Y + 12, w - 8, rng);
  for (int i = 0; i < w / 10; i++) {
    const double x = 7 + rng.next() * (w - 14),
      y = Y - 3 + rng.next() * 9;
    double scratchWidth=1+rng.next()*4;auto scratchColor=rng.next()>.45?K.edge:K.blue;R(c,x,y,scratchWidth,1,scratchColor);
  }
}
inline std::vector<Window> cladding(Canvas&c,const catalog::Node&n,Rng&rng) {
  const double w = n.width,
    h = n.height,
    roof = Y - h;
  
  for (double x = 7; x < w - 8; x += 47) {
    R(c, x, roof - 24, 34, 15, K.cut);
    R(c, x + 1, roof - 24, 31, 2, K.iron);
    for (int j = 0; j < 5; j++) R(c, x + 3 + j * 6, roof - 20, 3, 8, K.deep);
  }
  R(c, 0, roof, w, h, K.cut);
  R(c, 5, roof + 9, w - 10, h - 9, K.blue);
  R(c, 6, roof + 18, w - 12, 6, K.deep);
  R(c, 6, Y - 16, w - 12, 13, K.deep);
  for (double x = 8; x < w - 12; x += n.rib) {
    const double pw = std::min<double>(n.rib - 4, w - 10 - x);
    R(c, x, roof + 25, pw, h - 45, n.skin % 2 ? "#425356" : "#475757");
    R(c, x + 1, roof + 26, pw - 2, 1, K.iron);
    R(c, x + 3, Y - 26, pw - 6, 1, K.steel);
    R(c, x - 2, roof + 5, 3, h - 17, K.cut);
    R(c, x, roof + 6, 2, h - 18, K.iron);
    dots(c, x + 4, Y - 23, pw - 8, rng);
    if (pw > 19) {
      const double y = roof + 33;
      beam(c, x + 3, y, x + 3, y + 13, K.steel);
      beam(c, x + 3, y + 13, x + 8, y + 18, K.iron);
      R(c, x + 8, y + 18, pw - 13, 1, K.iron);
      for (int j = 0; j < 3; j++) R(c, x + 5 + j * 3, Y - 30, 2, 2, j == 0 ? K.edge : K.blue);
    }
    if (rng.next() > 0.44) {
      R(c, x + 4, roof + 11, std::min<double>(25, pw - 7), 3, K.cu);
      R(c, x + 4, roof + 11, std::min<double>(25, pw - 7), 1, K.light);
    }
  }
  for (int j = 0; j < 2; j++) {
    const double yy = roof + 12 + j * 4;
    R(c, 5, yy, w - 10, 3, K.ink);
    R(c, 6, yy, w - 12, 1, j ? K.steel : K.cu);
  }
  truss(c, 2, roof - 10, w - 4, 15, 29);
  R(c, 0, roof + 6, w, 2, K.rust);
  R(c, 0, roof + 6, w, 1, K.light);
  std::vector<double>sorted;for(auto&d:n.doors)sorted.push_back(d.x);std::sort(sorted.begin(),sorted.end());for(auto&x:sorted)x-=31;sorted.push_back(w-13);std::vector<Window>windows;double left=13;
  for(double right:sorted){if(right-left>=17){double extra=n.type=="room"?6:1,ww=std::min<double>(right-left-4,n.type=="room"?210.:n.type=="hub"?89.:76.),x=left+std::floor((right-left-ww)/2),ht=n.type=="room"?24+n.skin*6:n.type=="hub"?30:23;windows.push_back(glazing(c,x,roof+25+extra,ww,ht,rng,n.type!="wing"));}left=right+62;}
  for (int j = 0; j < 3; j++) {
    const double y = Y - 16 + j * 3;
    R(c, 6, y, w - 12, 2, j ? K.cut : K.iron);
  }
  for (double x = 7; x < w - 12; x += n.rib * 2) {
    R(c, x, roof + 5, 14, 4, K.ink);
    R(c, x + 1, roof + 5, 12, 2, K.cu);
    R(c, x + 2, roof + 5, 7, 1, K.hot);
  }
  return windows;
}
inline void dockMachinery(Canvas&c,const catalog::Station&def,const catalog::Node&n,Rng&rng) {
  const double w = n.width,
    m = w - 136;
  
  const double top = Y - 113 - def.hull[4] * 4;
  truss(c, 23, top, m - 27, 12, 23);
  hazard(c, 27, top + 1, 38, 4);
  truss(c, m - 72, top - 9, 113, 8, 15, true);
  for (double x : {29., m - 48}) {
    beam(c, x, Y - 6, x + 17, top + 11, K.ink, 6);
    beam(c, x + 2, Y - 8, x + 17, top + 11, K.iron, 3);
    beam(c, x + 2, Y - 13, x + 28, Y - 46, K.cut, 3);
    R(c, x - 1, Y - 12, 11, 6, K.steel);
  }
  R(c, m - 93, top + 11, 18, 5, K.rust);
  R(c, m - 91, top + 11, 15, 2, K.cream);
  for (double dx : {0, 3}) beam(c, m - 86 + dx, top + 17, m - 86 + dx, top + 42, K.iron);
  R(c, m - 89, top + 42, 9, 4, K.cu);
  beam(c, m - 86, top + 47, m - 83, top + 50, K.steel, 2);
  R(c, m - 82, top + 46, 2, 5, K.cream);
  for (int j = 0; j < 3; j++) tank(c, m - 21 + j * 16, Y - 47 - (j % 2) * 7, 14, 40 + (j % 2) * 7, true);
  for (double x = 6; x < m - 25; x += 27) {
    R(c, x, Y - 23, 2, 17, K.iron);
    R(c, x + 1, Y - 23, 1, 4, K.cream);
  }
  R(c, 7, Y - 22, m - 38, 2, K.steel);
  R(c, 7, Y - 16, m - 38, 1, K.blue);
  metalPoly(
    c,
    {
      {m, Y - 6},
      {m, Y - 75},
      {m + 18, Y - 99},
      {w, Y - 99},
      {w, Y - 6},
    },
    K.cut);
  metalPoly(
    c,
    {
      {m + 5, Y - 6},
      {m + 5, Y - 73},
      {m + 21, Y - 93},
      {w - 4, Y - 93},
      {w - 4, Y - 6},
    },
    K.iron);
  beam(c, m + 1, Y - 75, m + 17, Y - 98, K.cream, 3);
  R(c, m + 18, Y - 98, w - m - 18, 3, K.edge);
  R(c, m + 10, Y - 71, 7, 58, K.burn);
  R(c, m + 11, Y - 71, 2, 58, K.light);
  R(c, m + 22, Y - 88, 28, 6, K.deep);
  for (int j = 0; j < 5; j++) R(c, m + 24 + j * 5, Y - 86, 3, 2, j == 3 ? K.mint : K.blue);
  hazard(c, w - 20, Y - 76, 14, 5);
  dots(c, m + 19, Y - 10, 109, rng);
  drawText(c, "D0", m + 16, Y - 42, K.cream);
}

inline std::string label(const catalog::Station&d,const std::string&id){auto s=catalog::service(d,id);if(s=="shop")return "TIENDA";if(s=="workbench")return "TALLER EVA";if(s=="shipyard")return "TALLER NAVE";if(s=="armory")return "ARMERIA";if(s=="mineralMill")return "MOLINO";return id=="D0"?"MUELLE":id=="H0"?"VESTIBULO":id=="A"||id=="B"?"ALA "+id:id;}
struct Sheet{Raster image;std::vector<Window>windows;};
inline Sheet sheet(const catalog::Station&def,const catalog::Node&n,Trace trace={}){
 if(def.fortress||def.id!="S0"||n.width<80||n.width>960||n.rib<1||n.height<1||n.height>161||n.doors.empty())throw std::runtime_error("Ordinary deck bounds");
 Canvas c(n.width+32,222,std::move(trace));Rng rng(n.windowSeed);double w=n.width;std::vector<Window>windows;
 if(n.type=="dock")dockMachinery(c,def,n,rng);else windows=cladding(c,n,rng);plateFloor(c,w,rng);for(auto&pane:windows)rays(c,pane,w-5);
 if(n.type=="dock"){hazard(c,9,Y+13,91,4);hazard(c,w-72,Y+13,64,4);drawText(c,"01",def.shipX+71,Y+14,K.cream);}else{
  for(double x:{0.,w-7}){R(c,x,Y-n.height,7,n.height+9,K.ink);R(c,x+1,Y-n.height+3,3,n.height+1,K.steel);hazard(c,x,Y-21,7,5);}if(n.type=="room"){double x=n.doors[0].x<w/2?w-39:11;R(c,x-1,Y-21,28,9,K.deep);drawText(c,n.code,x,Y-20,K.edge);}
 }
 for(auto&d:n.doors)hatch(c,d.x,d.to=="H0"?"H0":label(def,d.to),def.node(d.to).type=="room"?K.mint:K.light,n.type=="hub"||n.type=="dock",catalog::service(def,d.to).empty()?"":label(def,d.to));
 return {std::move(c.base.r),std::move(windows)};
}
struct Camera{double scale,cam,floor;double x(double value)const{return (value-jr(cam))*scale;}double y(double value)const{return (floor+value)*scale;}};
inline Camera camera(const yard::Visit&v,double w=674,double h=445,double scale=1.36){auto&n=v.cell();double focus=v.walk()?v.eva.x:v.stage=="exit"||v.stage=="board"?(v.eva.x+v.def().shipX)/2:v.def().shipX+19,cw=w/scale,ch=h/scale,cam=n.width<cw-22?(n.width-cw)/2:clamp(focus-cw*.47,-11.,n.width-cw+11),floor=jr(std::min(ch-23,std::max(ch*.71,std::min(ch-26,n.height+26.))));return {scale,cam,double(floor)};}
} // namespace vy::expedition::deck139

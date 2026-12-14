#include "../src/fps_counter.hpp"
#include "../src/fps_hud.hpp"
#include "../src/journey_text.hpp"
#include <iostream>
#include <limits>
#include <stdexcept>
#include <vector>
using Counter196=vy::pc::FpsCounter;
static uint64_t checks196=0;
static void check196(bool b,const char*s){++checks196;if(!b)throw std::runtime_error(s);}
int main(){try{
 Counter196 counter;check196(!counter.ready()&&counter.label()=="FPS --","initial placeholder instead of invented FPS");
 for(double rate:{1.,2.,8.5,10.,30.,60.,120.,9999.,20000.}){
  counter.reset();counter.presented(100.);check196(!counter.ready(),"first present is baseline, not interval");
  for(int n=1;n<=int(rate*2)+2;++n)counter.presented(100.+n/rate);
  check196(counter.ready()&&std::abs(counter.value()-rate)<1e-6,"actual interval average, no first-frame bias or simulation cap");
  check196(counter.label()==Counter196::text(counter.value()),"stable cached measured label");
 }
 counter.reset();counter.presented(0);for(int n=1;n<30;++n){counter.presented(n/60.);check196(counter.label()=="FPS --","does not refresh per-frame before half second");}counter.presented(.5);check196(counter.ready()&&std::abs(counter.value()-60)<1e-9,"updates at half second");auto cached=counter.label();counter.presented(.51);check196(counter.label()==cached,"cached label between samples");
 counter.reset();counter.presented(0);counter.presented(.1);counter.presented(.3);counter.presented(.6);check196(std::abs(counter.value()-5)<1e-12,"variable intervals count elapsed wall time, not average reciprocal");
 counter.presented(10.6);check196(std::abs(counter.value()-.1)<1e-12,"long blocked present is not clamped to physics dt");counter.reset();counter.presented(900.);check196(!counter.ready(),"focus reset discards hidden time and old label");counter.presented(900.5);check196(counter.value()==2.,"first postfocus interval has no stale denominator");
 for(double invalid:{-1.,std::numeric_limits<double>::quiet_NaN(),std::numeric_limits<double>::infinity()}){counter.presented(invalid);check196(!counter.ready()&&counter.label()=="FPS --","invalid monotonic time resets safely");}
 counter.presented(12);counter.presented(13);counter.presented(12);check196(!counter.ready(),"backwards timestamp starts new baseline");counter.presented(12);check196(!counter.ready(),"duplicate timestamp never divides by zero");
 check196(Counter196::text(8.5)=="FPS 8.5"&&Counter196::text(60)=="FPS 60"&&Counter196::text(10000)=="FPS 9999+"&&Counter196::text(-1)=="FPS --","bounded readable low and high rate formats");
 for(double v:{0.,.01,.1,1.,9.99,10.,60.,9999.,1e300,std::numeric_limits<double>::quiet_NaN()}){
  auto label=Counter196::text(v);auto box=vy::expedition::FpsHUD::bounds();int textCalls=0;
  vy::expedition::FpsHUD::draw(label,[&](double x,double y,double w,double h,uint32_t){check196(w>0&&h>0&&x>=box.x&&y>=box.y&&x+w<=box.x+box.w&&y+h<=box.y+box.h,"all badge enamel primitives in reserved box");},[&](const std::string&s,double x,double y,uint32_t){++textCalls;for(auto wh:std::vector<std::pair<int,int>>{{320,180},{640,480},{641,481},{960,540},{1366,768},{1920,1080}})for(int dpi:{1,2}){
   double scale=std::min(wh.first/480.,wh.second/270.);vy::expedition::JourneyText font(scale,0,0,wh.first,wh.second,wh.first*dpi,wh.second*dpi);
   std::vector<uint32_t>codepoints(s.begin(),s.end());size_t spans=0;font.draw(codepoints,x,y,{box.x,box.y,box.w,box.h},[&](double xx,double yy,double w,double h){++spans;check196(xx>=box.x-1e-8&&yy>=box.y-1e-8&&xx+w<=box.x+box.w+1e-8&&yy+h<=box.y+box.h+1e-8,"glyphs remain in reserved badge even compact and HiDPI");});check196(spans>0,"actual glyphs are visible at minimum and odd window sizes");
  }});check196(textCalls==1&&label.size()<=9,"one short text call, no unbounded FPS text");
 }
 std::cout<<"FPS196_CPU_PASS checks="<<checks196<<" bits="<<sizeof(void*)*8<<'\n';return 0;
}catch(const std::exception&e){std::cerr<<"FPS196_CPU_FAIL "<<e.what()<<'\n';return 1;}}

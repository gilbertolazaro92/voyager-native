#define CLIP195_CPU_ONLY
#include "clip195_rejected.hpp"
#include "../src/journey_rect_alpha.hpp"
#include <chrono>
#include <iostream>
#include <limits>
#include <stdexcept>
using C195=vy::expedition::ScreenClip;
static size_t tests195=0;static void ck195(bool b,const char*m){++tests195;if(!b)throw std::runtime_error(m);}
static bool inside195(C195::Rect r,int64_t x,int64_t y){return x>=r.x&&y>=r.y&&x<int64_t(r.x)+std::max(0,r.w)&&y<int64_t(r.y)+std::max(0,r.h);}
static volatile uint64_t sink195=0;
__attribute__((noinline)) static uint64_t oldAlpha195(const std::array<uint32_t,4096>&colors,double opacity){uint64_t sum=0;for(auto c:colors)sum+=(c&0xffffff00u)|uint32_t(std::floor((c&255)*opacity+.5));return sum;}
__attribute__((noinline)) static uint64_t newAlpha195(const std::array<uint32_t,4096>&colors,double opacity){vy::expedition::JourneyRectAlpha alpha;alpha.set(opacity);uint64_t sum=0;for(auto c:colors)sum+=alpha.apply(c);return sum;}
static void benchAlpha195(){
 std::array<uint32_t,4096> colors;uint32_t r=195;for(auto &c:colors){r=r*1664525u+1013904223u;c=r;}
 for(double opacity:{1.,.37}){std::array<double,5>a{},b{};auto measure=[&](auto apply){auto start=std::chrono::steady_clock::now();for(int n=0;n<1200;++n){colors[n%4096]^=uint32_t(n);sink195=apply(colors,opacity);}return std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-start).count();};for(int k=0;k<5;++k)if(k%2){b[k]=measure(newAlpha195);a[k]=measure(oldAlpha195);}else{a[k]=measure(oldAlpha195);b[k]=measure(newAlpha195);}std::sort(a.begin(),a.end());std::sort(b.begin(),b.end());std::cout<<"ALPHA195_CPU_BENCH opacity="<<opacity<<" rects=4915200 old_ms="<<a[2]<<" new_ms="<<b[2]<<" ratio="<<a[2]/b[2]<<" LUT_BUILD_INCLUDED=1\n";}
}
int main(int argc,char**){try{
 vy::expedition::JourneyRectAlpha alpha;for(uint32_t a=0;a<256;++a)ck195(alpha.apply(0xa6b7c800u|a)==(0xa6b7c800u|a),"default identity unchanged");
 uint32_t random=195;auto next=[&](){random^=random<<13;random^=random>>17;random^=random<<5;return random;};
 for(int n=0;n<10000;++n){double opacity=n==0?0.:n==1?1.:double(next())/4294967295.;alpha.set(opacity);for(unsigned a=0;a<256;++a){uint32_t color=(next()&0xffffff00u)|a;uint32_t expected=(color&0xffffff00u)|uint32_t(std::floor(a*opacity+.5));ck195(alpha.apply(color)==expected,"alpha LUT/identity exact old rounding and RGB all channels");}alpha.set(1.);ck195(alpha.apply(0x87abcdef)==0x87abcdef,"identity after faded pass resets without stale table");}
 for(unsigned a=1;a<256;++a)for(unsigned k=0;k<a;++k)for(double opacity:{(k+.5)/a,std::nextafter((k+.5)/a,0.),std::nextafter((k+.5)/a,1.)}){alpha.set(opacity);uint32_t color=0x12345600u|a;ck195(alpha.apply(color)==((color&0xffffff00u)|uint32_t(std::floor(a*opacity+.5))),"alpha half ties and adjacent doubles unchanged");}
 for(int n=0;n<100000;++n){C195::Rect a{int(next()%2000000)-1000000,int(next()%2000000)-1000000,int(next()%1000000),int(next()%1000000)},b{int(next()%2000000)-1000000,int(next()%2000000)-1000000,int(next()%1000000),int(next()%1000000)};auto c=C195::intersect(a,b),d=C195::intersect(b,a);ck195(c.x==d.x&&c.y==d.y&&c.w==d.w&&c.h==d.h,"intersection commutative, including empty");ck195(c.w>=0&&c.h>=0&&c.w<=a.w&&c.w<=b.w&&c.h<=a.h&&c.h<=b.h,"intersection bounded");for(auto p:{std::pair<int64_t,int64_t>{a.x,a.y},{b.x,b.y},{c.x,c.y},{int64_t(c.x)+c.w-1,int64_t(c.y)+c.h-1}})ck195(inside195(c,p.first,p.second)==(inside195(a,p.first,p.second)&&inside195(b,p.first,p.second)),"intersection membership independent reference");}
 const int hi=std::numeric_limits<int>::max(),lo=std::numeric_limits<int>::min();for(C195::Rect a:std::initializer_list<C195::Rect>{{lo,lo,hi,hi},{hi,hi,hi,hi},{-1,-1,hi,hi},{lo,hi,-1,-1}})for(C195::Rect b:std::initializer_list<C195::Rect>{{hi,hi,hi,hi},{lo,lo,hi,hi},{0,0,10,10}}){auto c=C195::intersect(a,b);ck195(c.w>=0&&c.h>=0,"int extremes never overflow or produce negative sizes");}
 auto full=C195::integral(0,0,960,540,960,540,1920,1080);ck195(full&&full->x==0&&full->y==0&&full->w==1920&&full->h==1080,"high DPI uses physical pixel bounds");auto letter=C195::integral(0,60,640,420,640,480,1280,960);ck195(letter&&letter->x==0&&letter->y==120&&letter->w==1280&&letter->h==720,"letterbox bottom-left conversion exact");
 ck195(!C195::integral(.5,0,959.5,540,960,540,960,540),"fractional edges retain planes");ck195(bool(C195::integral(.5,0,959.5,540,960,540,1920,1080)),"logical fractional edge may be integral at high DPI");
 for(double v:{std::numeric_limits<double>::quiet_NaN(),std::numeric_limits<double>::infinity(),-1.})ck195(!C195::integral(v,0,960,540,960,540,960,540),"invalid coordinates never enter fast path");
 ck195(!C195::integral(0,0,960,540,0,540,960,540)&&!C195::integral(0,0,960,540,960,540,-1,540),"invalid viewport retains fallback");
 ck195(C195::intersect({0,0,100,100},{1,1,-20,-30}).w==0,"empty negative input sizes safely normalized");
 if(argc>1)benchAlpha195();
 std::cout<<"CLIP195_CPU_PASS checks="<<tests195<<" bits="<<sizeof(void*)*8<<'\n';return 0;
 }catch(const std::exception&e){std::cerr<<e.what()<<'\n';return 1;}}

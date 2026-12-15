#include "journey_render_policy.hpp"
#include <iostream>
#include <cstdlib>
#include <new>
namespace heap212 {bool deny=false;unsigned attempts=0;}
void*operator new(size_t n){if(heap212::deny){++heap212::attempts;throw std::bad_alloc();}if(auto*p=std::malloc(n?n:1))return p;throw std::bad_alloc();}
void operator delete(void*p)noexcept{std::free(p);}void operator delete(void*p,size_t)noexcept{std::free(p);}
void*operator new[](size_t n){return ::operator new(n);}void operator delete[](void*p)noexcept{::operator delete(p);}void operator delete[](void*p,size_t)noexcept{::operator delete(p);}
void*operator new(size_t n,const std::nothrow_t&)noexcept{try{return ::operator new(n);}catch(...){return nullptr;}}void operator delete(void*p,const std::nothrow_t&)noexcept{::operator delete(p);}
void*operator new[](size_t n,const std::nothrow_t&)noexcept{try{return ::operator new[](n);}catch(...){return nullptr;}}void operator delete[](void*p,const std::nothrow_t&)noexcept{::operator delete[](p);}
using namespace vy;using namespace vy::expedition;namespace fs=std::filesystem;
static unsigned checks=0;static void ck(bool b,const char*s){++checks;if(!b)throw std::runtime_error(s);}template<class F>static void bad(F f){bool hit=false;try{f();}catch(const std::exception&){hit=true;}ck(hit,"212 invalid argument rejected");}
static std::string file(const fs::path&p){std::ifstream in(p,std::ios::binary);return {std::istreambuf_iterator<char>(in),{}};}
static void preferences(const fs::path&root){auto path=root/"render-presentation.txt";auto c=JourneyRenderSettings::load(path);ck(c.percent==100&&!c.adaptive&&!fs::exists(path),"212 default off no file");
 for(int n=50;n<=400;n+=25)for(bool on:{false,true}){c.percent=n;c.adaptive=on;c.save(path);auto loaded=JourneyRenderSettings::load(path);ck(loaded.percent==n&&loaded.adaptive==on,"212 preferences full range roundtrip");}
 c={};for(int n=0;n<100;++n)c.adjust(1);ck(c.percent==400,"212 upper clamp");for(int n=0;n<100;++n)c.adjust(-1);ck(c.percent==50,"212 lower clamp");bad([&]{c.adjust(0);});c.percent=49;bad([&]{c.save(path);});
 atomicWrite(path,"VOYAGER_RENDER_PRESENTATION 1\nscale 150\nadaptive 1\nscale 40\nscale 150.5\nscale inf\nadaptive 2\nadaptive 0 trailing\nunknown 17\n");auto next=JourneyRenderSettings::load(path);ck(next.percent==150&&next.adaptive,"212 malformed rows do not poison previous valid");
 for(auto text:std::vector<std::string>{"BAD\nscale 50\n","VOYAGER_RENDER_PRESENTATION 2\nscale 50\n",std::string(5000,'x')}){atomicWrite(path,text);next=JourneyRenderSettings::load(path);ck(next.percent==100&&!next.adaptive,"212 header/size bounded defaults");}
 c={};c.save(path);auto before=file(path);auto tmp=fs::path(path.string()+".tmp."+std::to_string(long(getpid())));ck(fs::create_directory(tmp),"212 IO fault directory");c.percent=50;bad([&]{c.save(path);});ck(file(path)==before,"212 failed preference write leaves previous file intact");
}
static void plans(){
 for(auto size:{std::pair{480,272},std::pair{800,450},std::pair{960,540},std::pair{1920,1080},std::pair{3840,2160},std::pair{16384,16384},std::pair{1,16384},std::pair{16384,1}})for(int cap:{0,64,256,1024,2048,4096,16384,32768})for(int pct=50;pct<=400;pct+=25){
  auto p=JourneyRenderPlan::make(size.first,size.second,pct,cap);if(!p.usable){ck(cap<1||p.width==0,"212 unavailable plan empty");continue;}
  ck(p.width>0&&p.height>0&&p.tw>=p.width&&p.th>=p.height&&p.tw<=cap&&p.th<=cap,"212 raster and POT inside hardware limits");ck((p.tw&(p.tw-1))==0&&(p.th&(p.th-1))==0&&uint64_t(p.tw)*p.th<=JourneyRenderPlan::MAX_TEXELS,"212 POT memory bounded at64MiB");
  ck(p.width<=size.first*pct/100.+1&&p.height<=size.second*pct/100.+1,"212 never exceeds request");ck(std::abs(double(p.width)/size.first-double(p.height)/size.second)<=1./size.first+1./size.second,"212 aspect preserved within rounding pixel");}
 auto a=JourneyRenderPlan::make(960,540,50,4096);ck(a.width==480&&a.height==270&&a.tw==512&&a.th==512,"212 half actual raster");auto b=JourneyRenderPlan::make(960,540,400,4096);ck(b.width==3840&&b.height==2160&&b.tw==4096&&b.th==4096,"212 real4x raster within budget");auto c=JourneyRenderPlan::make(960,540,400,1024);ck(c.usable&&c.limited&&c.width==1024,"212 device cap explicit effective output");
 for(int badPct:{0,49,51,401})bad([&]{JourneyRenderPlan::make(960,540,badPct,4096);});bad([&]{JourneyRenderPlan::make(0,540,100,4096);});bad([&]{JourneyRenderPlan::make(16385,540,100,4096);});bad([&]{JourneyRenderPlan::make(960,540,100,-1);});
}
static void adaptive(const fs::path&oracle){
 static_assert(sizeof(JourneyAdaptive)<=96);JourneyAdaptive a;a.reset(100);std::ifstream in(oracle);double work;int fps,eligible,ceiling,expected;unsigned count=0;
 while(in>>work>>fps>>eligible>>ceiling>>expected){a.observe(work,fps,eligible,ceiling);ck(a.percent()==expected,"212 adaptive matches independent oracle every feedback");++count;}ck(count>2000&&a.changes()>0,"212 complete adaptive timeline");
 a.reset(400);for(int n=0;n<5000;++n)a.observe(100,60,true,400);ck(a.percent()==50,"212 floor clamp");for(int n=0;n<5000;++n)a.observe(1,60,true,400);ck(a.percent()==400,"212 recovers no higher than manual ceiling");auto changes=a.changes();for(int n=0;n<200;++n)a.observe(100,60,false,400);ck(a.percent()==400&&a.changes()==changes,"212 modal/focus/QA feedback cannot lower quality");
 for(double invalid:{-1.,double(NAN),double(INFINITY),10001.})bad([&]{a.observe(invalid,60,true,400);});bad([&]{a.observe(1,17,true,400);});bad([&]{a.reset(49);});
 heap212::deny=true;JourneyAdaptive fixed;fixed.reset(100);for(int n=0;n<10000;++n){fixed.observe(n%2?1:100,0,true,100);auto p=JourneyRenderPlan::make(960,540,50+n%15*25,4096);(void)p;}heap212::deny=false;ck(heap212::attempts==0,"212 policy and controller zero heap cold/hot");std::cout<<"RENDER212_ADAPTIVE_PASS oracle_feedback="<<count<<" bounded_history=1 no_heap=1\n";
}
int main(int argc,char**argv){try{ck(argc==3,"212 scratch args");fs::path root=argv[2];ck(fs::create_directory(root),"212 fresh scratch");preferences(root);plans();adaptive(argv[1]);std::cout<<"RENDER212_CPU_PASS checks="<<checks<<" bits="<<sizeof(void*)*8<<'\n';return 0;}catch(const std::exception&e){heap212::deny=false;std::cerr<<"RENDER212_CPU_FAIL "<<e.what()<<'\n';return 1;}}

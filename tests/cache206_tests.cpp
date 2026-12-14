#include "../src/journey_background.hpp"
#include "reference-background206.hpp" // generated from pinned Git205, not rewritten algorithms
#include <chrono>
#include <iostream>
#include <limits>
#include <new>
#include <cstdlib>
namespace heap206 {static bool track=false,fail=false;static size_t count=0;}
void*operator new(std::size_t n){if(heap206::track){++heap206::count;if(heap206::fail)throw std::bad_alloc();}if(auto p=std::malloc(n?n:1))return p;throw std::bad_alloc();}
void operator delete(void*p)noexcept{std::free(p);}void operator delete(void*p,std::size_t)noexcept{std::free(p);}
void*operator new[](std::size_t n){return ::operator new(n);}void operator delete[](void*p)noexcept{::operator delete(p);}void operator delete[](void*p,std::size_t)noexcept{::operator delete(p);}
void*operator new(std::size_t n,const std::nothrow_t&)noexcept{try{return ::operator new(n);}catch(...){return nullptr;}}
void operator delete(void*p,const std::nothrow_t&)noexcept{::operator delete(p);}
void*operator new[](std::size_t n,const std::nothrow_t&)noexcept{try{return ::operator new[](n);}catch(...){return nullptr;}}
void operator delete[](void*p,const std::nothrow_t&)noexcept{::operator delete[](p);}
using namespace vy;using namespace vy::expedition;
static size_t checks206=0;static void ck206(bool ok,const char*s){++checks206;if(!ok)throw std::runtime_error(s);}template<class F>static void bad206(F f){bool caught=false;try{f();}catch(const std::exception&){caught=true;}ck206(caught,"206 rejects invalid input");}
static bool eq206(BiomeMix a,BiomeMix b){return a.a==b.a&&a.b==b.b&&a.t==b.t;}
static uint32_t rnd206=206;static uint32_t next206(){rnd206^=rnd206<<13;rnd206^=rnd206>>17;rnd206^=rnd206<<5;return rnd206;}
using Cmd206=std::array<double,5>;using Rows206=std::vector<Cmd206>;
static void context206(){
 static_assert(sizeof(JourneyBiomeContext)<10*1024);static_assert(sizeof(JourneySkyRows)<1024);
 JourneyBiomeContext cache;World w;w.rows=256;
 for(int cols:{16,17,32,64,127,512,1024,2048}){w.cols=cols;std::vector<generation::Biome>b(size_t(cols),generation::Template);
  for(int round=0;round<500;++round){if(round%9==0)for(auto&v:b)v=generation::Biome(next206()%10);else if(round%7==0)b[next206()%b.size()]=generation::Biome(next206()%10);
   double x=round%13==0?-1e12:round%11==0?1e12:round%5==0?double(round%cols)*16:double(int64_t(next206())-2147483648ll)/1000.;
   auto expected=ReferenceBackground206::mix(w,b,x);ck206(eq206(expected,JourneyBackground::mix(w,b,x)),"206 stateless blend bitexact to205");ck206(eq206(expected,cache.get(w,b,x)),"206 cached blend bitexact to205");
   auto before=cache.stats();auto again=cache.get(w,b,x);ck206(eq206(expected,again)&&cache.stats().hits==before.hits+1,"206 repeated content/focus hits cache");
   auto copy=b;ck206(eq206(expected,cache.get(w,copy,x)),"206 relocated equal collection safe");
   if(round%17==0){auto s=cache.stats();auto mutated=b;mutated.back()=generation::Biome((int(mutated.back())+1)%10);ck206(eq206(ReferenceBackground206::mix(w,mutated,x),cache.get(w,mutated,x))&&cache.stats().builds==s.builds+1,"206 equal-size mutation invalidates even outside local window");}
  }
 }
 w.cols=64;std::vector<generation::Biome>b(64,generation::Desert);cache.get(w,b,0);auto prior=cache.stats();cache.get(w,b,w.width());ck206(cache.stats().hits==prior.hits+1,"206 exact circumference shares canonical key");
 for(int value:{10,11,15}){auto broken=b;broken.back()=generation::Biome(value);auto s=cache.stats();bad206([&]{cache.get(w,broken,0);});bad206([&]{JourneyBackground::mix(w,broken,0);});ck206(cache.stats().builds==s.builds&&cache.stats().hits==s.hits&&eq206(cache.get(w,b,0),ReferenceBackground206::mix(w,b,0)),"206 invalid far biome cannot poison valid cache");}
 for(double x:{std::numeric_limits<double>::quiet_NaN(),std::numeric_limits<double>::infinity(),-std::numeric_limits<double>::infinity(),1e12+1.,-1e12-1.})bad206([&]{cache.get(w,b,x);});
 auto broken=b;broken.pop_back();bad206([&]{cache.get(w,broken,0);});for(int cols:{-1,0,15,2049,std::numeric_limits<int>::max()}){auto q=w;q.cols=cols;bad206([&]{cache.get(q,b,0);});}
 // Valid cold/moving/hot paths also work with the allocator refusing EVERY request.
 heap206::count=0;heap206::track=true;heap206::fail=true;JourneyBiomeContext fresh;auto a=JourneyBackground::mix(w,b,0);for(int i=0;i<1000;++i){auto c=fresh.get(w,b,(i/2)*.125);a.t+=c.t;}heap206::track=false;heap206::fail=false;ck206(heap206::count==0&&a.a==BIO_DESERT,"206 no heap even cold stateless/cache/changed focus");
 std::cout<<"CONTEXT206 stats_builds="<<cache.stats().builds<<" hits="<<cache.stats().hits<<" bytes="<<sizeof(cache)<<" zero_valid_allocations=1\n";
}
static Rows206 oldSky206(BiomeMix m,double light,double space){atmosphere::Field atmosphere;Daylight day{};day.light=light;day.stars=0;Rows206 rows;background::sky(674,445,atmosphere,0,[&](double x,double y,double w,double h,RGB c,double a){c=colorMix(c,{5,9,20},space);rows.push_back({x,y,w,h,double(uint32_t(c.r)<<24|uint32_t(c.g)<<16|uint32_t(c.b)<<8|uint32_t(jr(a*255)))});},0,m,day);return rows;}
static void sky206(){JourneySkyRows cache;
 for(int a=0;a<10;++a)for(int b=0;b<10;++b)for(double t:{0.,std::nextafter(.02,0.),.02,.125,.5})for(double light:{0.,.35,1.})for(double space:{0.,.37,1.}){
  BiomeMix m{a,b,t};auto expected=oldSky206(m,light,space);Rows206 got;cache.draw(m,light,space,[&](double x,double y,double w,double h,uint32_t c){got.push_back({x,y,w,h,double(c)});});ck206(got==expected&&got.size()==112,"206 sky112commands exact for palette/daylight/blend/space");
  auto s=cache.stats();got.clear();cache.draw(m,light,space,[&](double x,double y,double w,double h,uint32_t c){got.push_back({x,y,w,h,double(c)});});ck206(got==expected&&cache.stats().hits==s.hits+1,"206 hot sky exact and reused");
 }
 int visits=0;try{cache.draw({0,0,0},1,0,[&](double,double,double,double,uint32_t){if(++visits==3)throw std::runtime_error("sink");});}catch(const std::runtime_error&){}Rows206 got;cache.draw({0,0,0},1,0,[&](double x,double y,double w,double h,uint32_t c){got.push_back({x,y,w,h,double(c)});});ck206(got==oldSky206({0,0,0},1,0),"206 interrupted sink never leaves partial cache");
 for(double v:{std::numeric_limits<double>::quiet_NaN(),std::numeric_limits<double>::infinity(),-1.,1.01}){bad206([&]{cache.draw({0,0,0},v,0,[](auto...){ });});bad206([&]{cache.draw({0,0,0},0,v,[](auto...){ });});}
 heap206::count=0;heap206::track=true;heap206::fail=true;JourneySkyRows fresh;uint64_t sum=0;for(int i=0;i<1000;++i)fresh.draw({i%10,(i+1)%10,.25},double(i%7)/6,double(i%3)/2,[&](double,double,double,double,uint32_t c){sum+=c;});heap206::track=false;heap206::fail=false;ck206(heap206::count==0&&sum>0,"206 sky cold and changing paths never allocate");
 std::cout<<"SKY206 stats_builds="<<cache.stats().builds<<" hits="<<cache.stats().hits<<" bytes="<<sizeof(cache)<<" zero_valid_allocations=1\n";
}
template<class BG>static Rows206 background206(BG&bg,const World&w,const std::vector<generation::Biome>&b,int q,double clock,double x,double space){Rows206 r;bg.draw(w,b,clock,x,x-337,w.surface[0]-300,space,q,[&](double x,double y,double w,double h,uint32_t c){r.push_back({x,y,w,h,double(c)});});return r;}
static void commands206(){JourneyBackground current;ReferenceBackground206 prior;World w;w.cols=64;w.rows=256;w.seed=206;w.surface.assign(64,500);std::vector<generation::Biome>b(64,generation::Template);size_t frames=0;
 for(int kind=0;kind<3;++kind){for(size_t i=0;i<b.size();++i)b[i]=generation::Biome(kind==0?0:kind==1?int(i%2):int(i%10));w.seed=206+kind;
  for(int q=0;q<6;++q)for(double clock:{0.,330.,720.})for(double space:{0.,.5,1.}){
   double x=frames%2?-1.25:1023.75;auto expected=background206(prior,w,b,q,clock,x,space),got=background206(current,w,b,q,clock,x,space);ck206(got==expected,"206 complete background command sequence identical205");auto s=current.stats();ck206(background206(current,w,b,q,clock,x,space)==expected,"206 hot full background exact");auto hot=current.stats();ck206(hot.mixHits>s.mixHits&&hot.skyHits>s.skyHits,"206 real consumer hits both caches");++frames;
  }
 }
 std::cout<<"BACKGROUND206 differential_frames="<<frames*2<<" COMMANDS_EXACT=1\n";
}
static volatile double sink206=0;
__attribute__((noinline)) static BiomeMix oldMix206(const World&w,const std::vector<generation::Biome>&b,double x){return ReferenceBackground206::mix(w,b,x);}
__attribute__((noinline)) static BiomeMix newMix206(const World&w,const std::vector<generation::Biome>&b,double x){return JourneyBackground::mix(w,b,x);}
__attribute__((noinline)) static BiomeMix cacheMix206(JourneyBiomeContext&c,const World&w,const std::vector<generation::Biome>&b,double x){return c.get(w,b,x);}
static void bench206(){World w;w.cols=2048;std::vector<generation::Biome>b(2048);for(size_t i=0;i<b.size();++i)b[i]=generation::Biome(i%10);JourneyBiomeContext cache;cache.get(w,b,1024.);
 auto measure=[&](int mode){auto start=std::chrono::steady_clock::now();for(int n=0;n<30000;++n){double x=mode==3?1024.+(n%100)*.125:1024.;auto m=mode==0?oldMix206(w,b,x):mode==1?newMix206(w,b,x):cacheMix206(cache,w,b,x);sink206=m.a+m.b+m.t;}return std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-start).count();};
 std::array<std::array<double,5>,4>times{};for(int k=0;k<5;++k)for(int n=0;n<4;++n){int mode=k%2?3-n:n;times[mode][k]=measure(mode);}for(int n=0;n<4;++n){std::sort(times[n].begin(),times[n].end());std::cout<<"CACHE206_CPU_BENCH mode="<<n<<" calls=30000 median_ms="<<times[n][2]<<" old_over_new="<<times[0][2]/times[n][2]<<'\n';}
}
int main(int argc,char**){try{context206();sky206();commands206();if(argc>1)bench206();std::cout<<"CACHE206_CPU_PASS checks="<<checks206<<" bits="<<sizeof(void*)*8<<'\n';return 0;}catch(const std::exception&e){heap206::track=heap206::fail=false;std::cerr<<"CACHE206_CPU_FAIL "<<e.what()<<'\n';return 1;}}

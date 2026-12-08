#define VY120_NO_MAIN
#include "local120_tests.cpp"
#include "../src/journey_background.hpp"
#include "background121_legacy.hpp"
using Background121=expedition::JourneyBackground;
using Commands121=std::vector<std::array<double,8>>;
static void nativeCommands121(){
 static_assert(std::is_same_v<decltype(Strata::p),const World*>);
 legacy121::Native old;old.atmosphere.generate(0xffffffffu,480,270);
 for(int biome=0;biome<10;++biome)for(int quality=0;quality<6;++quality)for(double hour:{0.,6.,12.,18.,23.5})for(double t:{0.,.125,.5}){
  BiomeMix mix{biome,(biome+1)%10,t};auto day=cycle(hour);const auto&q=qualities[quality];Commands121 a,b;
  std::function<void(double,double,double,double,RGB,double)>emit=[&](double x,double y,double w,double h,RGB c,double alpha){a.push_back({x,y,w,h,double(c.r),double(c.g),double(c.b),alpha});};
  legacy121::Native::Painter ink{emit};old.currentStars=q.stars;old.sky(ink,-87,mix,day);old.sun(ink,-81,mix,hour,q);old.clouds(ink,319,127,mix,q);
  auto next=[&](double x,double y,double w,double h,RGB c,double alpha){b.push_back({x,y,w,h,double(c.r),double(c.g),double(c.b),alpha});};
  background::sky(674,445,old.atmosphere,q.stars,next,-87,mix,day);background::sun(674,445,next,-81,mix,hour,q);background::clouds(674,old.atmosphere,next,319,127,mix,q);
  ck(a==b,"121 shared background commands identical to frozen pre121 native compositor");
 }
}
static Commands121 paint121(J88&j,Background121&b,int quality=1){
 ck(j.phase()==J88::Phase::Flight||j.phase()==J88::Phase::Return,"121 background only real flight/ground phases");const auto&f=j.phase()==J88::Phase::Flight?j.flight():j.returning().trajectory();const auto&s=f.ship();const auto&w=j.surfaceActive()?j.surface().world():f.world();auto camera=j.surfaceActive()&&ship::accessPhase(s.phase)?expedition::JourneyVisual::camera(j.surface()):expedition::JourneyVisual::camera(f);
 const auto&biomes=(j.surfaceActive()||j.phase()==J88::Phase::Return)?j.surface().vegetation().nativeBiomes:f.habitat().biomes;
 double clock=j.phase()==J88::Phase::Return?j.returning().surface().clock():j.surfaceActive()?j.surface().clock():f.retainedMeta().clock;
 Commands121 commands;b.draw(w,biomes,clock,s.free()?(j.surfaceActive()?j.surface().passenger().x:f.passenger().x):s.x,camera.x-337,camera.y,s.spaceBlend,quality,[&](double x,double y,double width,double height,uint32_t color){commands.push_back({x,y,width,height,double(color),0,0,0});});return commands;
}
static void background121(){
 nativeCommands121();auto j=J88::openInitialSurface(Fresh117{}.native());Background121 b;auto before=Ar88::encode(*j);auto a=paint121(*j,b);auto first=b.stats();auto repeat=paint121(*j,b);auto second=b.stats();
 ck(a==repeat&&first.frameBuilds==second.frameBuilds&&first.bandBuilds==second.bandBuilds&&first.panoramaRevisions==second.panoramaRevisions,"121 repeated identical draw reuses bounded exact-key caches");ck(Ar88::encode(*j)==before,"121 initial full world resources clocks archive unchanged by drawing");
 auto raw=before;round120(j);ck(paint121(*j,b)==a&&Ar88::encode(*j)==raw,"121 reload owner at new address preserves presentation and complete bytes");
 auto view=j->surface();const auto&w=view.world();const auto&biomes=view.vegetation().nativeBiomes;Strata independent;independent.p=&w;constexpr uint8_t ids[]={BIO_TEMPLATE,BIO_DESERT,BIO_TUNDRA,BIO_VOLCANIC,BIO_CRYSTAL,BIO_BARREN,BIO_PRAIRIE,BIO_HOT_WASTE,BIO_ICE_WASTE,BIO_REGOLITH};for(auto n:biomes)independent.biomes.push_back(ids[int(n)]);
 for(double x:{-w.width()-1.,-1.,0.,15.,w.width()-1.,w.width()+1.}){auto m=Background121::mix(w,biomes,x),v=independent.mixAt(x);ck(m.a==v.a&&m.b==v.b&&m.t==v.t,"121 exact native biome blend and cylindrical seam");}
 auto sink=[](double,double,double,double,uint32_t){};
 for(double n:{std::numeric_limits<double>::infinity(),std::numeric_limits<double>::quiet_NaN(),-1.})bad([&]{b.draw(w,biomes,n,0,0,0,0,1,sink);});
 bad([&]{b.draw(w,biomes,0,0,0,0,0,6,sink);});bad([&]{auto invalid=biomes;invalid.pop_back();b.draw(w,invalid,0,0,0,0,0,1,sink);});
 auto wrong=biomes;wrong[0]=static_cast<generation::Biome>(10);bad([&]{Background121::mix(w,wrong,0);});ck(Ar88::encode(*j)==before,"121 invalid render arguments never mutate game");
 auto drawKey=[&](uint32_t seed,int bio,double cx,double time,int q,double space){World world=w;world.seed=seed;std::vector<generation::Biome>types(w.cols,static_cast<generation::Biome>(bio));size_t count=0;uint64_t hash=1469598103934665603ull;
  b.draw(world,types,time,0,cx,world.surface[0]-300,space,q,[&](double x,double y,double width,double height,uint32_t color){++count;for(double v:{x,y,width,height,double(color)}){uint64_t bits;std::memcpy(&bits,&v,8);hash=(hash^bits)*1099511628211ull;}});ck(count>100,"121 actual rich background command output");ck(b.stats().bands<=6,"121 horizon cache bounded across all families planets and qualities");return hash;};
 auto base=drawKey(w.seed,0,0,0,1,0);ck(drawKey(w.seed,0,0,0,1,0)==base,"121 identical canonical identity is deterministic");ck(drawKey(w.seed,0,0,720,1,0)!=base,"121 day night from supplied owner clock only");
 for(int n=0;n<12;++n)drawKey(w.seed+uint32_t(n),n%10,n*91,51,n%6,0);
 ck(drawKey(w.seed,0,0,0,1,0)==base,"121 revisiting an evicted planet regenerates identical art no model regeneration");auto seamBefore=b.stats().panoramaRevisions;drawKey(w.seed,0,w.width(),0,1,0);ck(b.stats().panoramaRevisions==seamBefore,"121 horizon full-width seam reuses identical raster; sun/cloud native parallax has its own period");ck(drawKey(w.seed,0,0,0,0,0)!=base,"121 existing low quality affects background without mechanics");ck(drawKey(w.seed,0,0,0,1,1)!=base,"121 orbit space fade changes presentation only");
 // Real extended equipment/owner and current destination, not a cloned historical stock.
 j=orbital120(true);before=Ar88::encode(*j);paint121(*j,b);ck(Ar88::encode(*j)==before,"121 paid Return orbit drawing preserves current receipt and purchased gear");auto destination=destination118(*j);j->beginTransit(destination);complete118(*j);land93(*j);before=Ar88::encode(*j);a=paint121(*j,b);round120(j);ck(paint121(*j,b)==a&&Ar88::encode(*j)==before,"121 new body paid landing and reloaded environment use same visual state");
 for(long site:{0,1,2,10,100}){Background121 fresh;alloc103::count=0;alloc103::fail=site;alloc103::track=true;try{paint121(*j,fresh);}catch(const std::bad_alloc&){}alloc103::track=false;alloc103::fail=-1;ck(Ar88::encode(*j)==before,"121 sampled presentation allocation failure leaves complete owner intact");paint121(*j,fresh);ck(Ar88::encode(*j)==before,"121 renderer retry cannot duplicate or restore stock");}
}
#ifndef VY121_NO_MAIN
int main(int argc,char**argv){try{background121();if(argc==1){local120(true);consumedCore120();local118(true);}std::cout<<"BACKGROUND121_CPU_PASS checks="<<checks<<" pointerBits="<<sizeof(void*)*8<<'\n';return 0;}catch(const std::exception&e){alloc103::track=false;alloc103::fail=-1;std::cerr<<"BACKGROUND121_FAIL "<<e.what()<<'\n';return 1;}}
#endif

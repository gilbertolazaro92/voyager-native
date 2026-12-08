#include "../src/journey_environment.hpp"
#include <iostream>
using namespace vy;using namespace vy::expedition;
static int checks=0;static void ck(bool v,const char*m){++checks;if(!v)throw std::runtime_error(m);}
using Cmd=std::array<double,5>;using Commands=std::vector<Cmd>;
static World world123(){World w;w.seed=123;w.cols=64;w.rows=64;w.tiles.assign(4096,0);w.original=w.tiles;w.surface.assign(64,320);for(int x=0;x<64;++x)for(int y=20;y<64;++y)w.tiles[y*64+x]=3;w.original=w.tiles;return w;}
static void test123(){
 auto w=world123();auto old=w.tiles;auto original=w.original;std::vector<generation::Biome>b(64,generation::Biome{});
 for(int id=0;id<10;++id)for(int q=0;q<6;++q){
  std::fill(b.begin(),b.end(),static_cast<generation::Biome>(id));weather::Field f;f.reset(w,480,270);
  f.active=true;f.intensity=.85;f.count=116;for(auto&p:f.particles){p.live=true;p.x=100;p.y=150;p.size=1;p.height=3;}
  auto rng=f.random.a;auto particles=f.particles;Commands a,expected;
  JourneyEnvironment::climate(w,b,f,80,-14,80,q,[&](double x,double y,double width,double height,uint32_t c){a.push_back({x,y,width,height,double(c)});});
  auto direct=f;direct.resize(674,445);direct.count=std::min(f.count,qualities[q].maxParticles);auto mix=weather::fromVisual(JourneyBackground::mix(w,b,80));
  direct.draw(w,mix,-14,80,[&](double x,double y,double width,double height,RGB c,double alpha){expected.push_back({x,y,width,height,double(JourneyEnvironment::rgba(c,alpha))});});
  ck(a==expected&&!a.empty(),"123 exact native weather projection including palette and quality");
  ck(f.width==480&&f.height==270&&f.intensity==.85&&f.random.a==rng&&f.particles[0].x==particles[0].x,"123 weather display never advances/resets owner field");
  ck(w.tiles==old&&w.original==original,"123 weather terrain exact readonly");
 }
 for(double clock:{0.,360.,720.,1080.,1440.})for(double space:{0.,.5,1.}){
  Commands a;JourneyEnvironment::tint(clock,space,[&](double x,double y,double width,double height,uint32_t c){a.push_back({x,y,width,height,double(c)});});auto day=cycle(wrap(12+clock/60,24.));
  ck(a.size()==size_t(day.alpha>.01&&space<1),"123 day/night uses exact owner clock and fades tospace");
  if(!a.empty())ck(a[0]==Cmd{0,0,674,445,double(JourneyEnvironment::rgba(day.tint,day.alpha*(1-space)))},"123 exact native cycle tint world-only");
 }
 JourneyLamp l;ck(l.on&&!l.sample(true,true,-1),"123 held entry fenced");ck(!l.sample(false,true,-1)&&l.sample(true,true,-1)&&!l.on,"123 neutral press toggles");ck(!l.sample(true,true,-1)&&!l.on,"123 held no repeat");l.fence();ck(!l.sample(true,true,-1),"123 resize/focus fence");l.sample(false,true,-1);ck(!l.sample(true,false,-1),"123 paused/modal disabled");ck(!l.sample(true,true,-1),"123 held after modal blocked");l.sample(false,true,-1);ck(!l.sample(true,true,12),"123 hotplug held blocked");l.sample(false,true,12);ck(l.sample(true,true,12)&&l.on,"123 new device neutral then edge");
 int rejected=0;for(double c:{-1.,std::numeric_limits<double>::quiet_NaN(),1e13})try{JourneyEnvironment::hour(c);}catch(const std::runtime_error&){++rejected;}ck(rejected==3,"123 reject invalid clock");
}
int main(){try{test123();std::cout<<"ENVIRONMENT123_CPU_PASS checks="<<checks<<" pointerBits="<<sizeof(void*)*8<<" NATIVE_DIFFERENTIAL_READONLY_TINT_WEATHER_LAMP_FENCES=1\n";return 0;}catch(const std::exception&e){std::cerr<<"ENVIRONMENT123_CPU_FAIL "<<e.what()<<'\n';return 1;}}

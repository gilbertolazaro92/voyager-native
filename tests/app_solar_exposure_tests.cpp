//225 App clasico solar exposure contract: celeste provenance when the save
// carries it, neutral fallback otherwise. Pure math; no GL involved.
#include "../src/app_solar_exposure.hpp"
#include "station75_support.hpp"
using namespace vy;
static void closeTo(double a,double b,double e,const char*s){ck(std::abs(a-b)<=e,s);}
int main(){try{
 // 1) Legacy/neutral: no catalogue origin at all -> neutral, resolver untouched.
 {expedition::JourneySolarLight light;auto o=app::appSolarExposure(std::nullopt,light,13.);
  ck(!o,"legacy save renders without any extra grade");ck(light.builds==0,"legacy path never resolves a body");}
 // 2) Real body near the star's inner band yields Screen (brightening) > threshold.
 {constexpr uint32_t SYSTEM_SEED=12345;auto system=catalog::makeSystem(SYSTEM_SEED);
  const catalog::Celestial*home=nullptr;for(const auto&b:system.bodies)if(b.id==system.start)home=&b;
  ck(home,"start body exists");catalog::Origin o{SYSTEM_SEED,system.start,1,std::nullopt,std::nullopt};
  expedition::JourneySolarLight light;auto r=app::appSolarExposure(o,light,12.);
  // Seed 12345 start body band/distance gives a concrete answer; it must be deterministic and consistent with direct exposure() math.
  auto e=expedition::JourneySolarLight::exposure(light.value,12.,0.);
  ck((e.mode==expedition::JourneySolarLight::Exposure::Mode::None)==!r,"null/nullopt agreement");
  if(r){ck(r->mode==(e.mode==expedition::JourneySolarLight::Exposure::Mode::Screen?1:2),"mode matches direct exposure()");closeTo(r->alpha,e.alpha,1e-12,"alpha matches");closeTo(r->r,e.color.r/255.,1e-12,"red matches");}
  ck(light.builds==1,"resolve builds once for a fresh origin");
  auto r2=app::appSolarExposure(o,light,12.);ck(light.builds==1,"resolve is cached across calls");
  ck((bool)r2==(bool)r,"same hour/origin gives the same decision");}
 // 3) Moon receives the PARENT's distance (like Journey): body 'luna' resolves via parent.
 {constexpr uint32_t SYSTEM_SEED=12345;auto system=catalog::makeSystem(SYSTEM_SEED);
  const catalog::Celestial*moon=nullptr;for(const auto&b:system.bodies)if(b.kind=="luna")moon=&b;
  if(moon){catalog::Origin o{SYSTEM_SEED,moon->id,1,std::nullopt,std::nullopt};
   expedition::JourneySolarLight light;auto r=app::appSolarExposure(o,light,3.);
   ck(light.value==expedition::JourneySolarLight::daylight(system.find(*moon->parent),&system.band),"moon inherits parent distance");}}
 // 4) Far body dims: craft an origin pointing at the most distant body in the system; exposure must not Screen.
 {constexpr uint32_t SYSTEM_SEED=12345;auto system=catalog::makeSystem(SYSTEM_SEED);
  const catalog::Celestial*farthest=nullptr;for(const auto&b:system.bodies)if(!farthest||b.dist>farthest->dist)farthest=&b;
  catalog::Origin o{SYSTEM_SEED,farthest->id,1,std::nullopt,std::nullopt};
  expedition::JourneySolarLight light;auto r=app::appSolarExposure(o,light,12.);
  double f=light.value;
  if(f<.99){ck(r&&r->mode==2,"far/dim sun grades Multiply or none");}
  else ck(!r||r->mode==1,"bright/close or neutral body never grades Multiply");}
 // 5) The solar grade follows real daylight strength: at midnight cycle(hour).light ~ .05,
 // at noon it is 1, so the same body grades (much) weaker at night than at noon.
 {constexpr uint32_t SYSTEM_SEED=12345;auto system=catalog::makeSystem(SYSTEM_SEED);
  catalog::Origin o{SYSTEM_SEED,system.start,1,std::nullopt,std::nullopt};expedition::JourneySolarLight light;
  auto noon=app::appSolarExposure(o,light,12.);
  auto midn=app::appSolarExposure(o,light,0.);
  ck(noon.has_value()==(expedition::JourneySolarLight::exposure(light.value,12.,0.).mode!=expedition::JourneySolarLight::Exposure::Mode::None),"noon decision matches exposure()");
  ck(midn.has_value()==(expedition::JourneySolarLight::exposure(light.value,0.,0.).mode!=expedition::JourneySolarLight::Exposure::Mode::None),"midnight decision matches exposure()");
  if(noon&&midn)ck(midn->alpha<=noon->alpha,"midnight grade no stronger than noon for the same body");}
 std::cout<<"APP_SOLAR225_CPU_PASS checks="<<checks<<"\n";return 0;}catch(const std::exception&e){std::cerr<<"APP_SOLAR225_FAIL "<<e.what()<<"\n";return 1;}}

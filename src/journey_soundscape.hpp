#pragma once
#include "journey_scene.hpp"
#include "field_sound.hpp"
#include "action_sound.hpp"
namespace vy::expedition {
//150 Main-thread acoustic projection of accepted owner ticks. Never owns, ticks,
// writes or retains pointers to a world. All RNG below belongs ONLY to sound.
struct JourneySoundscape {
 struct Commands {
  struct Cue {const char*id;double gain,pan,pitch;};
  std::array<Cue,32>items{};size_t size=0;bool stop=false;double jet=0;bool dry=false;
  void play(const char*id,double gain=1,double pan=0,double pitch=1){if(size<items.size())items[size++]={id,gain,pan,pitch};}
  void stopPrecipitation(){stop=true;}
 };
 struct Exposure {double sky=0,wind=0,front=0,amount=0;int kind=-1;};
 static Exposure exposure(const World&w,const ship::Flight&s,const ship::Passenger&e,const weather::Field&c,bool moon){
  double x=s.aboard()?s.x:e.x,y=s.aboard()?s.y:e.y;
  double cover=clamp(1-std::max(0.,y-w.surfaceAt(x)-14)/82,0.,1.);
  double sky=moon?0:cover*(s.aboard()?.22*clamp(1-s.altitude/320,0.,1.):1);
  double soon=c.active?clamp(1-c.t/4,0.,1.):clamp(1-(c.next-c.t)/4,0.,1.);
  return {sky,std::abs(c.wind)/38,std::max(soon,c.intensity),c.intensity,int(c.kind)};
 }
 sound::Field field;sound::Wildlife wildlife;
 bool valid=false,moon=false,full=false;uint32_t seed=0;uint64_t generation=0,sequence=0,steps=0;
 Journey::Phase phase=Journey::Phase::Flight;double clock=-1;
 void reset(){valid=false;wildlife.reset();}
 Commands observe(const Journey&j,uint64_t gen,const JourneyController::Result::GroundFeedback*ground,double elapsed,bool accepted){
  Commands out;
  if(!accepted||!std::isfinite(elapsed)||elapsed<=0||elapsed>1)return out;
  if((j.phase()!=Journey::Phase::Flight&&j.phase()!=Journey::Phase::Return)||(j.phase()==Journey::Phase::Return&&!j.returning().arrived())){reset();return out;}
  const auto&f=j.phase()==Journey::Phase::Flight?j.flight():j.returning().trajectory();const auto&s=f.ship();
  if(j.surfaceActive()&&j.surface().rooms()&&j.surface().rooms()->inside){reset();out.stop=true;return out;}
  bool active=j.surfaceActive();double now=ground&&ground->tick&&active?j.surface().clock():s.clock;
  bool prime=!valid||gen!=generation||phase!=j.phase()||seed!=f.world().seed||full!=active;
  if(prime){field.reset(f.world().seed);wildlife.reset();moon=f.retainedMeta().origin&&catalog::originBody(*f.retainedMeta().origin).kind=="luna";sequence=0;clock=-1;}
  valid=true;generation=gen;phase=j.phase();seed=f.world().seed;full=active;
  if(ground&&ground->tick){if(ground->generation!=gen||ground->sequence<=sequence)return out;sequence=ground->sequence;}
  if(!prime&&now==clock)return out;clock=now;++steps;
  if(!active||s.mooredWreck){wildlife.reset();out.stop=true;return out;}
  auto v=j.surface();const auto&e=v.passenger();
  // Only the current owner's actual climate: no particles-as-rain, historical
  // stock/metadata import or independent climate simulation during flight.
  auto a=exposure(v.world(),s,e,v.weather(),moon);
  field.step(elapsed,a.sky,a.wind,a.front,a.amount,a.kind,out);
  wildlife.step(v.world(),v.prairie(),v.sails(),s.free(),!v.recovery().phase,
                {s.aboard()?s.x:e.x,s.aboard()?s.y:e.y,s.aboard()?0:e.h},out);
  if(ground&&ground->tick&&!v.recovery().phase){
   out.jet=s.free()?e.power:0;out.dry=e.jetLatch;
   if(ground->boot)out.play(sound::bootCue(ground->bootTile),.7);
   if(ground->jump)out.play("jump",.7);if(ground->land)out.play("land",.7);
   if(ground->excavated)out.play(sound::mineralCue(ground->tile,Inventory::item(minedItem(ground->tile))?items::catalog[minedItem(ground->tile)].id:""),.8);
  }
  return out;
 }
};
} // namespace vy::expedition

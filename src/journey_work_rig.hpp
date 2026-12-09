#pragma once
#include "journey_solar_light.hpp"
#include "lighting.hpp"
namespace vy::expedition {
//136 Private presentation identity, never a pointer into a replaceable Journey.
struct JourneyWorkRig {
 lighting::Rig rig;
 uint64_t generation=0;int owner=-1;
 void clear(){rig={};generation=0;owner=-1;}
 void fence(){rig.quiet=true;}
 static double amount(bool on,double travel){return on?clamp((travel-.12)/.88,0.,1.):0;}
 template<class Sound>void step(const ship::Flight&s,const ship::Passenger&e,double width,double clock,double daylight,uint64_t gen,int phase,double dt,bool live,Sound&sound,const JourneySolarLight::Visit&visit={},bool reduce=false){
  if(!JourneySolarLight::surfaceShip(s,visit)){clear();return;}
  if(generation!=gen||owner!=phase){clear();generation=gen;owner=phase;}
  bool target=JourneySolarLight::workTarget(daylight,s,JourneyEnvironment::hour(clock),visit);
  if(visit.inside&&rig.initialized){rig.reset(target);return;}
  rig.step(target,dt,live,wrapDelta(e.x,s.x,width),e.y-s.y,s.free(),sound,reduce);
 }
 double position(const ship::Flight&s,double clock,double daylight,uint64_t gen,int phase,const JourneySolarLight::Visit&visit={})const{
  bool target=JourneySolarLight::workTarget(daylight,s,JourneyEnvironment::hour(clock),visit);
  if(!JourneySolarLight::outsideHull(s,visit))return JourneySolarLight::lowVisit(daylight,s,visit)?double(target):0;
  return rig.initialized&&generation==gen&&owner==phase?rig.travel:double(target);
 }
};
} // namespace vy::expedition

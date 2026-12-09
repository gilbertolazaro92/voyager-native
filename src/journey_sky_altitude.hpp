#pragma once
#include "ship_flight.hpp"
namespace vy::expedition {
//137 Presentation only. Input generations also change at pause/focus: they are
// NOT a world identity and must not snap this interpolation on those fences.
struct JourneySkyAltitude {
 bool ready=false;uint32_t seed=0;int owner=-1;double value=0,clock=0;uint64_t steps=0;
 static double initial(const ship::Flight&s){return s.aboard()||s.mooredWreck?s.altitude:0;}
 static double advance(double current,bool aboard,double altitude,double dt){return current+((aboard?altitude:0)-current)*(1-std::exp(-3.5*dt));}
 void clear(){ready=false;owner=-1;value=clock=0;}
 void observe(const ship::Flight&s,uint32_t worldSeed,int phase,double dt=0,bool applied=false){
  if(!ready||seed!=worldSeed||owner!=phase){ready=true;seed=worldSeed;owner=phase;value=initial(s);clock=s.clock;return;}
  // Action-only Applied outcomes (boarding/context) are not elapsed world time.
  // The current ship clock is an advancement witness, never a catch-up budget.
  if(applied&&dt>0&&s.clock>clock){value=advance(value,s.aboard(),s.altitude,dt);++steps;}
  clock=s.clock;
 }
 double current(const ship::Flight&s,uint32_t worldSeed,int phase)const{return ready&&seed==worldSeed&&owner==phase?value:initial(s);}
};
} // namespace vy::expedition

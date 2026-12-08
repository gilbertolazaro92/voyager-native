#pragma once
#include <algorithm>
#include <cmath>
#include <stdexcept>
namespace vy::expedition {
//091 Scheduling only: no Journey/resources/path/token, no worker or disk IO.
// Time is validated host time, capped per frame; never catches up after a stall.
class JourneyAutosave {
 double elapsed_=0,idle_=0;
 bool inhibited_=false;
public:
 static constexpr double interval=30.,neutralWindow=.5;
 struct Sample {
  double dt=0;
  bool dirty=false,blocked=false,confirming=false,closing=false;
  bool focused=true,paused=false,neutral=false,suspendEdge=false;
 };
 bool inhibited()const noexcept{return inhibited_;}
 void confirmed()noexcept{elapsed_=idle_=0;inhibited_=false;}
 void inhibit()noexcept{inhibited_=true;idle_=0;}
 bool due(const Sample&s){
  if(!std::isfinite(s.dt)||s.dt<=0||s.dt>1)throw std::runtime_error("Invalid autosave tick");
  if(inhibited_)return false;
  if(!s.dirty){elapsed_=idle_=0;return false;}
  elapsed_=std::min(interval,elapsed_+s.dt);
  if(s.blocked||s.confirming||s.closing){idle_=0;return false;}
  if(s.suspendEdge){inhibit();return true;}
  // Continuous controls defer IO, rather than revoking a held flight command.
  if(!s.focused||s.paused||!s.neutral){idle_=0;return false;}
  idle_=std::min(neutralWindow,idle_+s.dt);
  if(elapsed_>=interval&&idle_>=neutralWindow){inhibit();return true;}
  return false;
 }
};
} // namespace vy::expedition

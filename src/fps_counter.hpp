#pragma once
#include <cmath>
#include <cstdint>
#include <string>
namespace vy::pc {
// Presentation cadence, not simulation ticks or GPU/monitor refresh. Feed once
// AFTER each SwapWindow using the same monotonic wall clock. No allocations
// or formatting per frame; refresh label at most twice per second normally.
class FpsCounter {
 bool started_=false,ready_=false;
 double begin_=0,last_=0,value_=0;
 uint64_t intervals_=0;
 std::string label_="FPS --";
public:
 static std::string text(double value){
  if(!std::isfinite(value)||value<0)return "FPS --";
  if(value>9999.)return "FPS 9999+";
  if(value<10.){unsigned tenth=unsigned(std::floor(value*10.+.5));return "FPS "+std::to_string(tenth/10)+"."+std::to_string(tenth%10);}
  return "FPS "+std::to_string(unsigned(std::floor(value+.5)));
 }
 void reset(){started_=ready_=false;begin_=last_=value_=0;intervals_=0;label_="FPS --";}
 void presented(double seconds){
  if(!std::isfinite(seconds)||seconds<0){reset();return;}
  if(!started_||seconds<=last_){reset();started_=true;begin_=last_=seconds;return;}
  last_=seconds;++intervals_;
  const double elapsed=seconds-begin_;
  if(elapsed>=.5){value_=double(intervals_)/elapsed;ready_=true;label_=text(value_);begin_=seconds;intervals_=0;}
 }
 bool ready()const{return ready_;}
 double value()const{return value_;}
 const std::string&label()const{return label_;}
};
} // namespace vy::pc

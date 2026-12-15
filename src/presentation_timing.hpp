#pragma once
#include "core.hpp"
#include <string>
#include <stdexcept>
namespace vy {
//211 Presentation targets, not a simulation time scale. 0 means no software cap.
inline bool validFrameLimit(int n){return n==0||n==30||n==45||n==60;}
inline int nextFrameLimit(int current,int direction=1){
 // Preserve the historical first 30 -> 60 action; add the two new choices.
 constexpr int choices[]={30,60,45,0};
 if(direction!=1&&direction!=-1)throw std::runtime_error("Invalid frame limit direction");
 for(int i=0;i<4;++i)if(choices[i]==current)return choices[(i+direction+4)%4];
 return 30;
}
inline std::string frameLimitLabel(int n,bool spanish=true){
 if(!validFrameLimit(n))throw std::runtime_error("Invalid frame limit");
 return n?std::to_string(n)+" FPS":spanish?"SIN LIMITE":"UNLIMITED";
}
inline int frameSwapInterval(int n){if(!validFrameLimit(n))throw std::runtime_error("Invalid frame limit");return n==30||n==60?1:0;}
class PresentationPacer {
 int target_=-1;double deadline_=0,last_=0;
 static void check(double now,int rate){if(!std::isfinite(now)||now<0||now>1e12||!validFrameLimit(rate))throw std::runtime_error("Invalid presentation clock");}
 public:
 bool due(double now,int rate){
  check(now,rate);if(target_!=rate||now<last_){target_=rate;deadline_=now;}last_=now;
  return !rate||now+1e-12>=deadline_;
 }
 void drawn(double began,int rate){check(began,rate);target_=rate;last_=began;deadline_=rate?began+1./rate:began;}
 double deadline()const{return deadline_;}
};
// Entry-loop adapter ONLY: same STEP as App, bounded .05s/three ticks per turn.
// Excess wall time is discarded, not saved for a later burst. No model/RNG owner.
class PresentationTicks {
 double remainder_=0;
 public:
 unsigned take(double elapsed){
  if(!std::isfinite(elapsed)||elapsed<0)throw std::runtime_error("Invalid update clock");
  remainder_+=std::min(elapsed,.05);unsigned n=0;
  while(remainder_+1e-12>=STEP&&n<3){remainder_-=STEP;++n;}
  remainder_=std::max(0.,remainder_);return n;
 }
 double remainder()const{return remainder_;}
 void reset(){remainder_=0;}
};
}

#pragma once
#include "foley_audio.hpp"
#include "recorded_audio.hpp"
namespace vy::expedition::interior162 {
// Presentation snapshots only: no owner pointers, RNG, input or save authority.
struct Sample {bool interior=false;uint32_t seed=0;int site=-1;double phase=0,walk=0,clock=0;};
struct Observation {
 struct Cue {const char*id;double gain,pan,pitch;};
 std::array<Cue,3>cues{};size_t size=0;bool updated=false,room=false;
 void play(const char*id,double gain=1,double pan=0,double pitch=1){if(size<cues.size())cues[size++]={id,gain,pan,pitch};}
};
struct Observer {
 Sample old;bool valid=false;uint64_t generation=0,sequence=0,steps=0;
 void reset(){valid=false;sequence=0;}
 static int64_t foot(double phase){return int64_t(std::floor(phase/3.141592653589793));}
 static Observation project(const Sample&now,const Sample*last){
  Observation out;out.updated=true;out.room=now.interior;
  if(last&&last->interior!=now.interior)out.play("hatchOpen",.73);
  if(now.interior&&last&&last->interior){
   if(last->site!=now.site)out.play("hatchSeal",.67);
   else if(foot(now.phase)!=foot(last->phase)&&now.walk>.13){auto step=foot(now.phase);out.play("bootMetal",.58,step&1?.08:-.08,step&1?1.03:.98);}
  }
  return out;
 }
 Observation observe(const Sample&now,uint64_t gen,uint64_t serial,bool tick,bool accepted){
  Observation out;
  if(!accepted||!std::isfinite(now.phase)||std::abs(now.phase)>1e12||!std::isfinite(now.walk)||!std::isfinite(now.clock))return out;
  if(valid&&generation==gen){if(tick&&serial<=sequence)return out;if(!tick&&now.clock==old.clock&&now.interior==old.interior&&now.site==old.site)return out;}
  bool same=valid&&old.seed==now.seed;
  // A generation change within the same room is a fence, not a footstep. A
  // normal doorway command changes generation AND region, and may play once.
  const Sample*last=same&&(generation==gen||old.interior!=now.interior)?&old:nullptr;
  out=project(now,last);old=now;valid=true;generation=gen;sequence=tick?serial:0;++steps;return out;
 }
};
inline std::vector<float> roomPCM(){
 using namespace foley;const auto*s=interiorRoomSpec;const int n=2*RATE,seam=1024;std::vector<float>out(n);Noise rand("room");double x=0,y=0;double a=coef(s[2]),b=coef(s[1]);
 for(int j=0;j<n+seam;++j){double ph=TAU*double(j)/RATE;x+=a*(rand.next()-x);y+=b*(x-y);double flutter=s[5]?.82+.18*std::sin(ph*s[5]):1;double v=1.85*(x-y)*s[4]*flutter*(.8+.12*std::sin(ph*1.5)+.08*std::cos(ph*2));if(s[0]){double k=ph*s[0];v+=s[3]*(.49*std::sin(k)+.26*std::sin(2*k)+.17*std::sin(3*k)+.08*std::sin(5*k))*(.91+.09*std::sin(ph*3.5));}if(j<n)out[j]=float(v);else{int i=j-n;double k=double(i)/seam;out[i]=float(out[i]*k+v*(1-k));}}
 return out;
}
inline const std::vector<float>&roomBank(){static const auto pcm=[](){if(recorded::enabled())if(const auto*r=recorded::find("room"))return *r;return roomPCM();}();return pcm;}
// Lease protects against a stalled producer. No allocations or random numbers in
// the callback; roomBank MUST be warmed on the main thread before opening audio.
struct Bed {
 double position=0,gain=0,target=0,lease=0;uint64_t starts=0,frames=0;
 void clear(){position=gain=target=lease=0;}
 void drive(bool interior){if(!interior){target=lease=0;return;}if(lease<=0)++starts;target=.14;lease=.18;}
 void sample(double&left,double&right,bool allowed,double master,double family){
  constexpr double dt=1./foley::RATE;lease=std::max(0.,lease-dt);if(!allowed||lease<=0)target=0;gain+=(target-gain)*std::min(1.,dt/.025);if(gain<1e-8){gain=0;return;}
  const auto&pcm=roomBank();size_t i=size_t(position);double u=position-i;double v=(pcm[i]*(1-u)+pcm[(i+1)%pcm.size()]*u)*gain*master*family*.47;
  // Original room bed pitch1 and pan-.1 for L07/D12; no bunk/habitat branch.
  left+=v*std::cos(.9*foley::TAU/8);right+=v*std::sin(.9*foley::TAU/8);position+=1;if(position>=pcm.size())position-=pcm.size();++frames;
 }
};
}

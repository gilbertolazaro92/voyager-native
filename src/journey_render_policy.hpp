#pragma once
#include "state.hpp"
#include "presentation_timing.hpp"
namespace vy::expedition {
struct JourneyRenderSettings {
 int percent=100;bool adaptive=false;
 static bool validPercent(int n){return n>=50&&n<=400&&n%25==0;}
 void adjust(int direction){if(direction!=1&&direction!=-1)throw std::runtime_error("Invalid render scale direction");percent=std::clamp(percent+direction*25,50,400);}
 static JourneyRenderSettings load(const std::filesystem::path&p){
  JourneyRenderSettings out;std::ifstream in(p,std::ios::binary|std::ios::ate);if(!in||in.tellg()<0||in.tellg()>4096)return out;in.seekg(0);std::string line;
  if(!std::getline(in,line)||line!="VOYAGER_RENDER_PRESENTATION 1")return out;
  while(std::getline(in,line)){std::istringstream row(line);std::string key,tail;double n;if(!(row>>key>>n)||!std::isfinite(n)||n!=std::floor(n)||n<0||n>400||(row>>tail))continue;
   if(key=="scale"&&validPercent(int(n)))out.percent=int(n);if(key=="adaptive"&&(n==0||n==1))out.adaptive=n!=0;
  }return out;
 }
 void save(const std::filesystem::path&p)const{if(!validPercent(percent))throw std::runtime_error("Invalid render scale");atomicWrite(p,"VOYAGER_RENDER_PRESENTATION 1\nscale "+std::to_string(percent)+"\nadaptive "+std::to_string(adaptive)+"\n");}
};
struct JourneyRenderPlan {
 static constexpr uint64_t MAX_TEXELS=16*1024*1024;
 int width=0,height=0,tw=0,th=0;bool limited=false,usable=false;
 static int pot(int n){int p=1;while(p<n&&p<32768)p*=2;return p;}
 static JourneyRenderPlan make(int dw,int dh,int percent,int maxTexture){
  if(dw<1||dh<1||dw>16384||dh>16384||!JourneyRenderSettings::validPercent(percent)||maxTexture<0)throw std::runtime_error("Invalid world raster plan");
  JourneyRenderPlan out;if(maxTexture<1)return out;
  int cap=1;while(cap<=maxTexture/2&&cap<16384)cap*=2;
  double scale=std::min({percent/100.,double(cap)/dw,double(cap)/dh});
  for(int n=0;n<64;++n){int w=std::max(1,int(std::floor(dw*scale))),h=std::max(1,int(std::floor(dh*scale)));int tw=pot(w),th=pot(h);
   if(uint64_t(tw)*th<=MAX_TEXELS&&tw<=cap&&th<=cap){
    if(scale<.5-1e-12||(percent>=100&&scale<1-1e-12))return out;
    out={w,h,tw,th,scale+1e-12<percent/100.,true};return out;
   }scale*=.9;
  }return out;
 }
};
struct JourneyRenderInfo {
 int width=0,height=0,sourceWidth=0,sourceHeight=0,requested=100,effectivePercent=100;
 enum Mode{Direct,Scaled,Limited,Unsupported,Resources,Unavailable};Mode mode=Direct;
 const char*status()const{switch(mode){case Direct:return "NATIVA";case Scaled:return "ESCALADA";case Limited:return "LIMITADA GPU";case Unsupported:return "SIN FBO EXT";case Resources:return "FALLO RECURSOS";case Unavailable:return "LIMITE GPU";}return "NATIVA";}
};
//212 Fixed-storage workload controller. Only explicit post-swap feedback can learn.
class JourneyAdaptive {
 int ceiling_=100,current_=100,target_=30,warmup_=60,cooldown_=0,count_=0,over_=0,under_=0;
 double sum_=0;uint64_t samples_=0,changes_=0;
 void window(){count_=0;sum_=0;over_=under_=0;}
 public:
 void reset(int ceiling){if(!JourneyRenderSettings::validPercent(ceiling))throw std::runtime_error("Invalid adaptive ceiling");ceiling_=current_=ceiling;warmup_=60;cooldown_=0;window();}
 int percent()const{return current_;}uint64_t samples()const{return samples_;}uint64_t changes()const{return changes_;}
 void observe(double workMs,int fps,bool eligible,int ceiling){
  if(!std::isfinite(workMs)||workMs<0||workMs>10000||!validFrameLimit(fps)||!JourneyRenderSettings::validPercent(ceiling))throw std::runtime_error("Invalid adaptive feedback");
  if(ceiling!=ceiling_){reset(ceiling);return;}
  if(!eligible||workMs>500){window();return;}
  if(fps!=target_){target_=fps;window();cooldown_=0;}
  ++samples_;if(warmup_){--warmup_;return;}if(cooldown_){--cooldown_;window();return;}
  sum_+=workMs;if(++count_<30)return;double average=sum_/count_,budget=1000./(fps?fps:60);sum_=0;count_=0;
  if(average>budget*1.2){over_=std::min(2,over_+1);under_=0;}else if(average<budget*.72){under_=std::min(6,under_+1);over_=0;}else over_=under_=0;
  int next=current_;if(over_>=2)next=std::max(50,current_-25);else if(under_>=6)next=std::min(ceiling_,current_+25);
  if(next!=current_){current_=next;++changes_;cooldown_=60;window();}
 }
};
}

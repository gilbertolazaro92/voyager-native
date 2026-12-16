#pragma once
#include <algorithm>
#include <array>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <exception>
#include <iostream>
#include <stdexcept>
namespace vy::expedition {
//208 Native counterpart of the optional Web diagnostic API. Never a model clock,
// simulation step, adaptive-quality controller or persistent preference.
class JourneyDiagnostics {
 public:
 enum Timer:size_t {Update,Render,Background,Terrain,Vegetation,Lighting,TimerCount};
 static constexpr size_t CAPACITY=240;
 struct Distribution {size_t samples=0;uint64_t total=0;double mean=0,p50=0,p95=0,p99=0,max=0;};
 struct Counters {
  int drawableW=0,drawableH=0;uint64_t pixels=0;
  uint64_t batches=0,quads=0,terrainPages=0,fieldBuilds=0,pageBuilds=0,invalidations=0;
  uint64_t mixBuilds=0,mixHits=0,skyBuilds=0,skyHits=0;
  uint64_t bandBytes=0,frameBuilds225=0,frameBytes=0,blendBuilds=0,blendBytes=0;
  uint64_t panoramaSpans=0; //225 §6.2 panorama runtime spans live at this revision
  //227 §5.1 paso1: atribución de coste (marco noop/por desplazamiento/por clave; entradas early-return/set del panorama)
  uint64_t frameNoop227=0,frameShiftOnly227=0,frameKeyRebuilds227=0,panoramaNoChange227=0,panoramaSetRebuilds227=0,panoramaSetSkips227=0;
  uint64_t treeCandidates=0,treeTotal=0,plantCandidates=0,plantTotal=0;
  bool hasVegetation=false;
 };
 struct Snapshot {bool enabled=false,collecting=false;std::array<Distribution,TimerCount>timers{};Counters counters{};};
 private:
 struct Ring {std::array<double,CAPACITY>values{};size_t count=0,next=0;uint64_t total=0;};
 std::array<Ring,TimerCount>rings_{};
 bool enabled_=false,collecting_=false,terminal_=false;
 uint64_t epoch_=0;Counters counters_{};
 static const char*label(size_t i){constexpr const char*names[]={"host_update_cpu_ms","render_submit_cpu_ms","background_cpu_ms","terrain_cpu_ms","vegetation_cpu_ms","lighting_cpu_ms"};return names[i];}
 public:
 explicit JourneyDiagnostics(bool environment=true){const char*v=environment?std::getenv("VOYAGER_DIAGNOSTICS"):nullptr;terminal_=v&&std::strcmp(v,"1")==0;enabled_=collecting_=terminal_;}
 JourneyDiagnostics(const JourneyDiagnostics&)=delete;JourneyDiagnostics&operator=(const JourneyDiagnostics&)=delete;
 ~JourneyDiagnostics(){if(terminal_&&enabled_&&rings_[Render].total%CAPACITY)try{report(std::cout);}catch(...){}}
 bool active()const{return enabled_&&collecting_;}
 void start(){enabled_=collecting_=true;++epoch_;}
 void pause(){collecting_=false;++epoch_;}
 void disable(){enabled_=collecting_=false;++epoch_;}
 void reset(){for(auto&r:rings_)r=Ring{};counters_=Counters{};++epoch_;}
 Counters counters()const{return counters_;}
 void counters(const Counters&value){if(active())counters_=value;}
 void record(Timer timer,double ms){
  if(!active())return;
  if(size_t(timer)>=TimerCount||!std::isfinite(ms)||ms<0||ms>86400000)throw std::runtime_error("Invalid diagnostic sample");
  auto&r=rings_[timer];r.values[r.next]=ms;r.next=(r.next+1)%CAPACITY;r.count=std::min(CAPACITY,r.count+1);++r.total;
  if(terminal_&&timer==Render&&r.total%CAPACITY==0)try{report(std::cout);}catch(...){} // diagnostics must not break play
 }
 Snapshot snapshot()const{
  Snapshot out;out.enabled=enabled_;out.collecting=active();out.counters=counters_;
  for(size_t i=0;i<TimerCount;++i){const auto&r=rings_[i];auto&d=out.timers[i];d.samples=r.count;d.total=r.total;if(!r.count)continue;
   auto sorted=r.values;std::sort(sorted.begin(),sorted.begin()+r.count);for(size_t k=0;k<r.count;++k)d.mean+=sorted[k];d.mean/=r.count;
   auto percentile=[&](double p){return sorted[size_t(std::ceil(r.count*p))-1];};
   d.p50=percentile(.5);d.p95=percentile(.95);d.p99=percentile(.99);d.max=sorted[r.count-1];
  }return out;
 }
 void report(std::ostream&out)const{
  const auto s=snapshot();if(!s.enabled)return;
  out<<"VOYAGER_DIAGNOSTICS native_host window=240 logical=960x540 world=674x445 drawable="<<s.counters.drawableW<<'x'<<s.counters.drawableH<<" pixels="<<s.counters.pixels<<" collecting="<<s.collecting<<" CPU_submission_not_GPU_or_FPS=1\n";
  for(size_t i=0;i<TimerCount;++i){const auto&d=s.timers[i];out<<"VOYAGER_DIAGNOSTICS timer="<<label(i)<<" samples="<<d.samples<<" total="<<d.total<<" mean="<<d.mean<<" p50="<<d.p50<<" p95="<<d.p95<<" p99="<<d.p99<<" max="<<d.max<<'\n';}
  const auto&c=s.counters;out<<"VOYAGER_DIAGNOSTICS counters batches="<<c.batches<<" quads="<<c.quads<<" terrain_pages="<<c.terrainPages<<" field_builds="<<c.fieldBuilds<<" page_builds="<<c.pageBuilds<<" invalidations="<<c.invalidations<<" mix_builds="<<c.mixBuilds<<" mix_hits="<<c.mixHits<<" sky_builds="<<c.skyBuilds<<" sky_hits="<<c.skyHits<<" band_bytes="<<c.bandBytes<<" frame_builds="<<c.frameBuilds225<<" frame_bytes="<<c.frameBytes<<" blend_builds="<<c.blendBuilds<<" blend_bytes="<<c.blendBytes<<" panorama_spans="<<c.panoramaSpans<<" frame_noop="<<c.frameNoop227<<" frame_shift_only="<<c.frameShiftOnly227<<" frame_key_rebuilds="<<c.frameKeyRebuilds227<<" panorama_no_change="<<c.panoramaNoChange227<<" panorama_set_rebuilds="<<c.panoramaSetRebuilds227<<" panorama_set_skips="<<c.panoramaSetSkips227<<" vegetation_current="<<c.hasVegetation<<" trees_candidates="<<c.treeCandidates<<" trees_total="<<c.treeTotal<<" plants_candidates="<<c.plantCandidates<<" plants_total="<<c.plantTotal<<'\n';
 }
 class Scope {
  JourneyDiagnostics*owner_;Timer timer_;uint64_t epoch_;int exceptions_;
  std::chrono::steady_clock::time_point start_;
  public:
  Scope(JourneyDiagnostics&owner,Timer timer):owner_(owner.active()?&owner:nullptr),timer_(timer),epoch_(owner.epoch_),exceptions_(std::uncaught_exceptions()){
   if(owner_)start_=std::chrono::steady_clock::now();
  }
  Scope(const Scope&)=delete;Scope&operator=(const Scope&)=delete;
  ~Scope(){if(owner_&&owner_->active()&&owner_->epoch_==epoch_&&std::uncaught_exceptions()==exceptions_)try{owner_->record(timer_,std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-start_).count());}catch(...){} }
 };
 Scope measure(Timer timer){return Scope(*this,timer);}
};
} // namespace vy::expedition

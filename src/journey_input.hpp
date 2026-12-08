#pragma once
#include <atomic>
#include <cmath>
#include <cstdint>
#include <limits>
#include <stdexcept>
namespace vy::expedition {
//079 Normalized PC input boundary. SDL/key/mouse/pad mapping stays in pc_controls
// and the future scene adapter; this gate contains no device APIs or game state.
class JourneyInput {
 inline static std::atomic<uint64_t>sequence_{1};
 static uint64_t nextGeneration(){
  auto next=sequence_.load(std::memory_order_relaxed);
  for(;;){
   if(next==std::numeric_limits<uint64_t>::max())throw std::runtime_error("Journey input generation exhausted");
   if(sequence_.compare_exchange_weak(next,next+1,std::memory_order_relaxed))return next;
  }
 }
 uint64_t generation_=nextGeneration(),lastCommand_=0;
 bool focused_=true,paused_=false,armed_=false,previousA_=false,previousB_=false,previousTool_=false;
public:
 JourneyInput()=default;
 JourneyInput(const JourneyInput&)=delete;JourneyInput&operator=(const JourneyInput&)=delete;
 struct Frame {uint64_t generation=0;double dt=0,x=0,y=0;bool a=false,b=false,tool=false,toggle=false,pointer=false,pad=false;double aimX=0,aimY=0;};
 enum class Kind {Stale,Suspended,ReleaseRequired,Armed,Ready};
 struct Sample {Kind kind;double dt=0,x=0,y=0;bool a=false,b=false,heldTool=false,toggle=false;};
 uint64_t generation()const{return generation_;}uint64_t lastCommand()const{return lastCommand_;}
 bool focused()const{return focused_;}bool paused()const{return paused_;}
 bool active()const{return focused_&&!paused_;}bool armed()const{return armed_;}
 // Call BEFORE storage work. Exhaustion must never throw after publication.
 void fence(){
  // Process-wide uniqueness also fences queued work from a replaced controller.
  // Not persisted and not an authentication token or durable purchase ledger.
  auto generation=nextGeneration();
  generation_=generation;lastCommand_=0;armed_=previousA_=previousB_=previousTool_=false;
 }
 void focus(bool value){if(value!=focused_){fence();focused_=value;}}
 void pause(bool value){if(value!=paused_){fence();paused_=value;}}
 Sample sample(const Frame&f){
  if(!std::isfinite(f.dt)||f.dt<=0||f.dt>1||!std::isfinite(f.x)||!std::isfinite(f.y)||std::abs(f.x)>1||std::abs(f.y)>1||!std::isfinite(f.aimX)||!std::isfinite(f.aimY)||std::abs(f.aimX)>1e9||std::abs(f.aimY)>1e9||(f.pad&&(std::abs(f.aimX)>1||std::abs(f.aimY)>1)))
   throw std::runtime_error("Invalid normalized journey frame");
  if(f.generation!=generation_)return {Kind::Stale};
  if(!active())return {Kind::Suspended};
  if(!armed_){
   if(f.a||f.b||f.tool||f.toggle||(f.pad&&std::hypot(f.aimX,f.aimY)>.18)||std::abs(f.x)>.18||std::abs(f.y)>.18)return {Kind::ReleaseRequired};
   armed_=true;previousA_=previousB_=previousTool_=false;return {Kind::Armed};
  }
  Sample out{Kind::Ready,f.dt,std::abs(f.x)>.18?f.x:0,std::abs(f.y)>.18?f.y:0,f.a&&!previousA_,f.b&&!previousB_,f.tool,f.toggle&&!previousTool_};
  previousA_=f.a;previousB_=f.b;previousTool_=f.toggle;return out;
 }
 // Session-local, generation-scoped deduplication, NOT a persistent ledger.
 // Consume before any service mutation, even if that service is refused later.
 bool command(uint64_t generation,uint64_t serial){
  if(generation!=generation_||!active()||!armed_||!serial||serial<=lastCommand_)return false;
  lastCommand_=serial;return true;
 }
};
} // namespace vy::expedition

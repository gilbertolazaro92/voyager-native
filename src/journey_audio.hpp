#pragma once
#include "journey_scene.hpp"
#include "audio241.hpp"
#include "journey_audio_data.hpp"
#include "foley_audio.hpp"
#include "action_sound.hpp"
#include "journey_music_synth.hpp"
#include "journey_music_theme.hpp"
#include "journey_soundscape.hpp"
#include "journey_interior_audio.hpp"
#include <SDL2/SDL.h>
#include "recorded_audio.hpp"
#include "recorded_music.hpp"
#include "reentry.hpp"
namespace vy::expedition {
namespace audio84 {
enum Cue : int {Ramp,Open,Seal,Boot,Ignition,GearUp,GearDown,Skids,Dock,KitDrop,KitLatch,Reserve,Dry,Send,Receive,Deny,Panel,Press,COUNT};
inline std::vector<float> turbinePCM(){
 const int n=2*foley::RATE,seam=1024;std::vector<float>out(n);foley::Noise noise("turbine");double x=0,y=0,a=foley::coef(turbine[2]),b=foley::coef(turbine[1]);
 for(int j=0;j<n+seam;++j){double ph=foley::TAU*j/foley::RATE;x+=a*(noise.next()-x);y+=b*(x-y);double v=1.85*(x-y)*turbine[4]*(.82+.18*std::sin(ph*turbine[5]))*(.8+.12*std::sin(ph*1.5)+.08*std::cos(ph*2)),k=ph*turbine[0];v+=turbine[3]*(.49*std::sin(k)+.26*std::sin(2*k)+.17*std::sin(3*k)+.08*std::sin(5*k))*(.91+.09*std::sin(ph*3.5));if(j<n)out[j]=float(v);else{int i=j-n;double u=double(i)/seam;out[i]=float(out[i]*u+v*(1-u));}}return out;
}
// Turbine bed: the 1.8.1 clip carries its own circular crossfade offline; use it raw.
inline std::vector<float> motorBed(){if(recorded::enabled())if(const auto*t=recorded::find("turbine"))return *t;return turbinePCM();}
struct Bank {std::array<std::vector<float>,COUNT>cue;std::vector<float>motor;Bank():motor(motorBed()){for(int i=0;i<COUNT;++i)cue[i]=foley::synth(specs[i]);if(recorded::enabled()){for(int i=0;i<COUNT;++i)if(const auto*p=recorded::find(specs[i].id))cue[i]=*p;}}};
inline const Bank&bank(){static const Bank value;return value;}
// Fixed memory, no synthesis/allocation/file access in sample/callback.
struct Mixer {
 struct Voice {int cue=-1;double pos=0,rate=1,gain=0,left=0,right=0;};
 std::array<Voice,16>voices{};std::array<double,COUNT>last{};std::array<uint64_t,COUNT>started{};
 std::array<double,9>levels{{1,.25,1,1,1,1,1,1,1}};
 double clock=0,lease=0,master=1,motorLeft=0,motorRight=0,targetLeft=0,targetRight=0,rateLeft=1,rateRight=1,posLeft=0,posRight=.439*foley::RATE;
 bool focused=true,world=false,muted=false;uint64_t frames=0,dropped=0;
 Mixer(){last.fill(-5);}
 void clear(){for(auto&v:voices)v.cue=-1;targetLeft=targetRight=motorLeft=motorRight=lease=0;last.fill(-5);}
 bool play(Cue cue,double gain=1,double pan=0,double speed=1,bool ui=false){
  if(cue<0||cue>=COUNT||!focused||muted||(!world&&!ui)||master<=0||levels[0]<=0||levels[specs[cue].family]<=0)return false;
  if(!std::isfinite(gain)||!std::isfinite(pan)||!std::isfinite(speed)||gain<=0||speed<.45||speed>1.9)return false;
  double gap=cue==Ignition?.024:cue==Deny?.21:.028;if(clock-last[cue]<gap)return false;
  auto it=std::find_if(voices.begin(),voices.end(),[](const Voice&v){return v.cue<0;});if(it==voices.end()){++dropped;return false;}
  double angle=(std::clamp(pan,-1.,1.)+1)*foley::TAU/8;
  *it={int(cue),0,speed,std::clamp(gain,0.,1.),std::cos(angle),std::sin(angle)};last[cue]=clock;++started[cue];return true;
 }
 void drive(double left,double right,bool orbit){
  if(!world||!focused||muted){targetLeft=targetRight=lease=0;return;}
  left=std::clamp(left,0.,1.);right=std::clamp(right,0.,1.);double cabin=orbit?.79:1;
  targetLeft=left*.67*cabin;targetRight=right*.65*cabin;rateLeft=.64+left*.7;rateRight=.67+right*.72;lease=.18;
 }
 void sample(float*out,size_t count){const auto&b=bank();
  for(size_t i=0;i<count;++i){constexpr double dt=1./foley::RATE;double l=0,r=0;
   lease=std::max(0.,lease-dt);if(lease<=0)targetLeft=targetRight=0;
   motorLeft+=(targetLeft-motorLeft)*std::min(1.,dt/.065);motorRight+=(targetRight-motorRight)*std::min(1.,dt/.065);
   if(motorLeft<1e-7)motorLeft=0;if(motorRight<1e-7)motorRight=0;
   auto value=[](const std::vector<float>&pcm,double p){size_t a=size_t(p);double f=p-a;return pcm[a]*(1-f)+pcm[(a+1)%pcm.size()]*f;};
   if(focused&&!muted){
    if(motorLeft){double v=value(b.motor,posLeft)*motorLeft*levels[3];l+=v*std::sqrt(.76);r+=v*std::sqrt(.24);}
    if(motorRight){double v=value(b.motor,posRight)*motorRight*levels[3];l+=v*std::sqrt(.24);r+=v*std::sqrt(.76);}
    for(auto&v:voices)if(v.cue>=0){auto&pcm=b.cue[v.cue];if(v.pos>=pcm.size()){v.cue=-1;continue;}double sample=value(pcm,v.pos)*v.gain*levels[specs[v.cue].family];l+=sample*v.left;r+=sample*v.right;v.pos+=v.rate;}
   }
   posLeft=std::fmod(posLeft+rateLeft,double(b.motor.size()));posRight=std::fmod(posRight+rateRight,double(b.motor.size()));
   double volume=focused&&!muted?master*levels[0]*.18:0;out[i*2]=float(std::clamp(l*volume,-1.,1.));out[i*2+1]=float(std::clamp(r*volume,-1.,1.));clock+=dt;++frames;
  }
 }
};
// Observes only successful model ticks. Generation discontinuities re-prime without
// replaying historical ignition, gear, footsteps or resource-service effects.
struct Observer {
 struct State {Journey::Phase phase=Journey::Phase::Flight;std::string mode,node;double ramp=0,hatch=0,left=0,right=0,gear=1,sale=0;int64_t step=0;bool emergency=false,reserve=false;};
 State old;bool valid=false;uint64_t generation=0;
 void reset(){valid=false;}
 State state(const Journey&j)const{State s;s.phase=j.phase();
  if(s.phase==Journey::Phase::Flight||s.phase==Journey::Phase::Return){auto&f=s.phase==Journey::Phase::Flight?j.flight():j.returning().trajectory();auto&h=f.ship();s.mode=h.phase;s.ramp=h.ramp;s.hatch=h.hatch;s.left=h.leftPower;s.right=h.rightPower;s.gear=h.gear;s.step=int64_t(std::floor((j.phase()==Journey::Phase::Return?j.returning().surface().passenger():f.passenger()).phase/3.141592653589793));s.emergency=h.emergency;s.reserve=h.aboard()&&(h.fuel<25||(h.fuel<28&&old.reserve));}
  else if(s.phase==Journey::Phase::Station){auto&v=j.station().session().yard().visit();s.mode=v.stage;s.node=v.node;s.sale=v.saleTime;s.step=int64_t(std::floor(v.eva.phase/3.141592653589793));}
  return s;
 }
 template<class Bus>void update(const Journey&j,uint64_t gen,Bus&bus){auto now=state(j);
  if(valid&&generation==gen&&now.phase==old.phase){
   if(now.phase==Journey::Phase::Flight||now.phase==Journey::Phase::Return){
    if(now.mode!=old.mode){if(now.mode=="closing")bus.play(Ramp);if(now.mode=="opening")bus.play(Open);if(now.mode=="touchdown")bus.play(Skids);}
    if(now.mode=="opening"&&old.ramp<.07&&now.ramp>=.07)bus.play(Ramp,.76,0,1.08);
    if(now.mode=="closing"&&old.hatch>.02&&now.hatch<=.02)bus.play(Seal);
    if(now.mode=="ignition"){if(old.left<.055&&now.left>=.055)bus.play(Ignition,.88,-.61,.91);if(old.right<.055&&now.right>=.055)bus.play(Ignition,.84,.61,1.08);}
    if(old.gear>=.92&&now.gear<.92)bus.play(GearUp,.84);if(old.gear<=.08&&now.gear>.08)bus.play(GearDown,.88);
    if(now.mode==old.mode&&now.step!=old.step&&(now.mode=="boarding"||now.mode=="disembark"))bus.play(Boot,.71,now.step&1?.085:-.085);
    if(now.emergency&&!old.emergency)bus.play(Dry);else if(!now.emergency&&now.reserve&&!old.reserve)bus.play(Reserve,.91);
   }else if(now.phase==Journey::Phase::Station){
    if(now.mode!=old.mode){if(now.mode=="capture")bus.play(GearDown,.75);if(now.mode=="release")bus.play(GearUp,.75);if(now.mode=="berth")bus.play(old.mode=="capture"?Dock:Seal);if(now.mode=="exit")bus.play(Open);}
    if(now.mode==old.mode&&now.node==old.node&&now.step!=old.step&&(now.mode=="walk"||now.mode=="exit"||now.mode=="board"))bus.play(Boot,.58,now.step&1?.08:-.08);
    if(now.mode=="walk"&&old.node==now.node){if(old.sale>1.34&&now.sale<=1.34)bus.play(KitDrop,.82);if(old.sale>.37&&now.sale<=.37)bus.play(KitLatch,.86);}
   }
  }
  old=std::move(now);generation=gen;valid=true;
 }
};
} // namespace audio84
class JourneyAudio {
 uint64_t pages_=0,logs_=0,servos_=0,lampTones_=0,materialTones_=0;double servoGain_=0,servoPan_=0,lampHz_=0;bool servoDeploy_=false;
 SDL_AudioDeviceID device_=0;audio84::Mixer mixer_;audio84::Observer observer_;
 bool previousWorld_=false;uint64_t generation_=0;foley::Mixer ground_;music134::Mixer music_;JourneySoundscape soundscape_;std::array<uint64_t,foley::CUE_CAPACITY>soundscapeStarts_{};
 vy::music181::Engine music181_;bool transitWas_=false,arrivalWas_=false;
 bool roomEventValid_=false;uint64_t roomEventGen_=0,roomEventHash_=0;double roomEventClock_=0;uint64_t reentryRumbles_=0;
 interior162::Observer interior_;interior162::Bed room_;std::array<uint64_t,foley::CUE_CAPACITY>roomStarts_{};
 void lock(){if(device_)SDL_LockAudioDevice(device_);}void unlock(){if(device_)SDL_UnlockAudioDevice(device_);}
 static void callback(void*user,Uint8*data,int length){std::memset(data,0,size_t(std::max(0,length)));if(length>0){auto*self=static_cast<JourneyAudio*>(user);auto*out=reinterpret_cast<float*>(data);size_t n=size_t(length)/(2*sizeof(float));self->mixer_.sample(out,n);bool midiServe=self->music181_.audible();for(size_t k=0;k<n;++k){double l=0,r=0;self->ground_.sample(l,r,foley::RATE);self->room_.sample(l,r,self->mixer_.focused&&!self->mixer_.muted,self->mixer_.master*self->mixer_.levels[0],self->mixer_.levels[3]);double music=midiServe?double(self->music181_.nextFrame())*self->mixer_.master*self->mixer_.levels[0]*self->mixer_.levels[1]:self->music_.sample()*self->mixer_.master*self->mixer_.levels[0]*self->mixer_.levels[1];if(!self->mixer_.focused||self->mixer_.muted)music=0;out[k*2]=float(clamp(out[k*2]+l+music,-1.,1.));out[k*2+1]=float(clamp(out[k*2+1]+r+music,-1.,1.));}}}
public:
 static std::array<int,9> settingsLevels(){
  const char*x=std::getenv("XDG_CONFIG_HOME"),*home=std::getenv("HOME");
  if((!x||!*x)&&(!home||!*home))return mixDefaults;
  auto root=x&&*x?std::filesystem::path(x):std::filesystem::path(home)/".config";
  return loadConfig(root/"voyager-native-prototype/settings.txt").levels; // read only, never mkdir
 }
 struct Options {bool enabled=true,muted=false;int volume=100;};
 selene201::Receiver seleneReceiver_;
 beacon199::Receiver beaconReceiver_;uint64_t beaconTones_=0;double beaconHz_=0;uint64_t jumpCharges_=0;uint64_t uiOpens_=0;
 audio241::RiskDwell risk_;
 vy::reentry::Model reentry_;
 struct Stats {bool available,muted,world;int volume;uint64_t frames,dropped;std::array<uint64_t,audio84::COUNT>started;double left,right,lease;uint64_t groundStarts=0,pageTurns=0,logEntries=0;music134::Theme musicTheme=music134::None;uint64_t musicLanes=0,musicNotes=0,musicDropped=0;double musicGain=0,musicPeak=0;uint64_t servos=0,lampTones=0,materialTones=0;double servoGain=0,servoPan=0,lampHz=0;bool servoDeploy=false;std::array<uint64_t,foley::CUE_CAPACITY>soundscapeStarts{};std::array<uint64_t,foley::CUE_CAPACITY>roomStarts{};double roomGain=0,roomLease=0;uint64_t roomFrames=0,roomObservations=0;uint64_t soundscapeSteps=0,jetGrains=0,drillGrains=0,reentryRumbles=0;double jetPower=0,jetLease=0,drillLevel=0,drillLease=0,reentryLevel=0;uint64_t beaconTones=0;double beaconHz=0;uint64_t jumpCharges=0;uint64_t uiOpens=0;};
 JourneyAudio()=default;JourneyAudio(const JourneyAudio&)=delete;JourneyAudio&operator=(const JourneyAudio&)=delete;
 ~JourneyAudio(){if(device_)SDL_CloseAudioDevice(device_);}
 void init(Options options,const std::array<int,9>&levels){
  if(device_)throw std::runtime_error("Audio already initialized");
  mixer_.muted=options.muted;mixer_.master=std::clamp(options.volume,0,100)/100.;for(size_t i=0;i<levels.size();++i)mixer_.levels[i]=std::clamp(levels[i],0,100)/100.;
  transitWas_=false;arrivalWas_=false;
  if(!options.enabled)return;
  try{(void)audio84::bank();(void)foley::bank();(void)interior162::roomBank();(void)music134::tables();}catch(...){return;}
  if(!recorded::musicDir().empty())(void)music181_.open(recorded::musicDir());
  if(SDL_InitSubSystem(SDL_INIT_AUDIO))return;SDL_AudioSpec want{},got{};want.freq=foley::RATE;want.format=AUDIO_F32SYS;want.channels=2;want.samples=512;want.callback=callback;want.userdata=this;device_=SDL_OpenAudioDevice(nullptr,0,&want,&got,0);
  if(device_)SDL_PauseAudioDevice(device_,0); // device failure is non-fatal, never a failed save
 }
 Stats stats(){lock();Stats out{device_!=0,mixer_.muted,mixer_.world,int(mixer_.master*100+.5),mixer_.frames,mixer_.dropped,mixer_.started,mixer_.motorLeft,mixer_.motorRight,mixer_.lease,ground_.starts,pages_,logs_};out.musicTheme=music_.sequencer.current<0?music134::None:music_.sequencer.lanes[music_.sequencer.current].theme;out.musicLanes=music_.sequencer.serial;out.musicNotes=music_.started;out.musicDropped=music_.dropped+music_.sequencer.droppedLanes;for(auto&lane:music_.sequencer.lanes)if(lane.used)out.musicGain+=lane.volume(music_.now);out.musicPeak=music_.peak;out.servos=servos_;out.lampTones=lampTones_;out.servoGain=servoGain_;out.servoPan=servoPan_;out.servoDeploy=servoDeploy_;out.lampHz=lampHz_;out.materialTones=materialTones_;out.roomGain=room_.gain;out.roomLease=room_.lease;out.roomFrames=room_.frames;out.roomObservations=interior_.steps;out.roomStarts=roomStarts_;out.soundscapeStarts=soundscapeStarts_;out.soundscapeSteps=soundscape_.steps;out.jetPower=ground_.power;out.jetLease=ground_.lease;out.jetGrains=ground_.grains;out.drillGrains=ground_.drillGrains;out.drillLevel=ground_.drillLevel;out.drillLease=ground_.drillLease;out.reentryRumbles=reentryRumbles_;out.reentryLevel=reentry_.nivel;out.beaconTones=beaconTones_;out.beaconHz=beaconHz_;out.jumpCharges=jumpCharges_;out.uiOpens=uiOpens_;unlock();return out;}
 // Main-thread commands only, admitted through the same synchronized world gate.
 void play(const char*cue,double gain,double pan){
  lock();if(device_&&mixer_.world){auto before=ground_.starts;ground_.play(cue,gain,pan);if(ground_.starts!=before){++servos_;servoGain_=gain;servoPan_=pan;servoDeploy_=std::strcmp(cue,"lampDeploy")==0;}}unlock();
 }
 struct LampCue {double hz,seconds=.035,volume=.11;bool triangle=true,ui=true;};
 static LampCue lampCue(bool on){return {on?650.:405.};}
 void lampTone(bool on){
  auto c=lampCue(on);lock();if(device_&&mixer_.world&&ground_.tone(c.hz,c.seconds,c.triangle,c.volume,c.ui)){++lampTones_;lampHz_=c.hz;}unlock();
 }
 static LampCue materialCue(){return {880,.04,.12,true,false};}
 void materialArrivals(size_t count){
  auto c=materialCue();lock();if(device_&&mixer_.world)for(size_t i=0;i<std::min(size_t(24),count);++i)if(ground_.tone(c.hz,c.seconds,c.triangle,c.volume,c.ui))++materialTones_;unlock();
 }
 bool toggleMute(){lock();mixer_.muted=!mixer_.muted;bool nowMuted=mixer_.muted;mixer_.clear();ground_=foley::Mixer{};music_.clear();room_.clear();unlock();observer_.reset();soundscape_.reset();interior_.reset();reentry_.reset();return nowMuted;}
 void switchOn(){lock();if(device_&&mixer_.focused&&!mixer_.muted&&mixer_.master>0&&mixer_.levels[0]>0&&mixer_.levels[7]>0){bool open=ground_.open;ground_.open=true;ground_.play("switchOn",.59);ground_.open=open;}unlock();}
 void levels202(const std::array<int,9>&levels){lock();for(size_t i=0;i<9;++i)mixer_.levels[i]=std::clamp(levels[i],0,100)/100.;unlock();}
 void silence(){lock();mixer_.clear();ground_=foley::Mixer{};music_.clear();room_.clear();unlock();observer_.reset();soundscape_.reset();interior_.reset();reentry_.reset();previousWorld_=false;}
 //241 Riesgo de aterrizaje (1.8.1 RiskChime): dwell de 0.26 s sobre el estado
 // entero del radar; cadencia y canal (6=herramientas) intactos.
 void riskObservation(bool valid,int state,double dt){
  if(!std::isfinite(dt)||dt<=0)dt=1./120;
  int ev=risk_.step(valid,valid?state:-1,dt);
  lock();
  if(device_&&mixer_.focused&&!mixer_.muted&&mixer_.master>0&&mixer_.levels[0]>0&&mixer_.levels[6]>0&&(ev==audio241::RiskDwell::Risk||ev==audio241::RiskDwell::Calm)){bool open=ground_.open;ground_.open=true;ground_.play(ev==audio241::RiskDwell::Risk?"radarRisk":"radarSafe",.8);ground_.open=open;}
  unlock();
 }
 void sync(const JourneyScene&scene,bool closing=false,const JourneyScene::Outcome*outcome=nullptr,double elapsed=0){
  auto p=scene.panel();auto v=p.state;
  bool audible=v.focused,active=audible&&!v.paused&&!v.blocked&&!closing&&!p.confirming&&!p.panelFocus&&!p.library.open&&!p.gear.open&&!p.atlas.open()&&!p.orbitMap.open()&&!p.cargoOpen&&p.modal.empty()&&!p.releaseRequired;
  // Observer allocates strings on main thread, before audio lock. A tiny command
  // array avoids any main-thread allocation while holding the device mutex.
  struct Commands {struct C{audio84::Cue cue;double gain,pan,speed;};std::array<C,16>items{};size_t n=0;void play(audio84::Cue cue,double g=1,double p=0,double s=1){if(n<items.size())items[n++]={cue,g,p,s};}} commands;
  if(active)observer_.update(scene.controller().journey(),v.generation,commands);else observer_.reset();
  const auto selection=active&&!p.roomInterior?music134::observe(scene.controller().journey()):music134::Selection{};
  //257 COMBAT orbital (combat.mid; 150 BPM, 25,60 s, loop, gain 1.25 — soundscape.js
  //verbatim; kTrackGain[11]): mientras vive el asalto AC-01 del trayecto pagado
  //(legAir()!=null: alert→morph→fly→boarding→result) la música del slot 181 es la
  //pista de combate; al liquidarse (SettleLeg ⇒ legAir null) cede a la selección por
  //bioma (en tránsito/llegada: stop .1, como antes). Costura de puerto sobre el evento
  //del trayecto, igual que warpTravel/warpArrive; sin gemelo procedural en el port
  //(silencio+cues si el banco no sirve — el comportamiento previo del warp en 1.8.1
  //hasta esta ronda). El delta 1.8.1 no publica la fuente JS del disparo: el seam es
  //la frontera legAir, legible desde la escena sin tocar el modelo.
  const auto*legAir=active?scene.controller().journey().legAir():nullptr;
  // Main thread owns observation/RNG; callback sees only fixed mixer commands.
  // Consume only successful owner ticks, never a redraw, save or UI action.
  bool accepted=outcome&&outcome->kind==JourneyScene::Kind::Model&&outcome->result.code==JourneyController::Code::Applied;
  bool groundTick=outcome&&outcome->result.ground.tick;
  bool soundOpen=active&&device_&&!mixer_.muted&&mixer_.master>0&&mixer_.levels[0]>0;
  if(!soundOpen||(outcome&&(outcome->result.code==JourneyController::Code::Reloaded||outcome->kind==JourneyScene::Kind::Failure)))soundscape_.reset();
  auto ambient=soundOpen?soundscape_.observe(scene.controller().journey(),v.generation,groundTick?&outcome->result.ground:nullptr,groundTick?outcome->result.ground.elapsed:elapsed,accepted):JourneySoundscape::Commands{};
  bool interiorOpen=audible&&!v.paused&&!v.blocked&&!closing&&!p.confirming&&!p.panelFocus&&!p.library.open&&!p.gear.open&&!p.atlas.open()&&!p.orbitMap.open()&&!p.cargoOpen&&p.modal.empty();
  interior162::Observation roomCommands;
  if(!interiorOpen||!device_||mixer_.muted||mixer_.master<=0||mixer_.levels[0]<=0||outcome&&(outcome->result.code==JourneyController::Code::Reloaded||outcome->kind==JourneyScene::Kind::Failure))interior_.reset();
  else if(accepted){const auto&j=scene.controller().journey();if(j.surfaceActive()){
   auto view=j.surface();interior162::Sample s;s.seed=view.world().seed;s.phase=view.passenger().phase;s.clock=view.clock();
   if(view.rooms()&&view.rooms()->inside&&!view.recovery().phase){const auto&a=*view.rooms()->inside;s.interior=true;s.site=a.site;s.phase=a.phase;s.walk=a.walk;}
   if(view.habitatVisit()&&!view.recovery().phase){const auto&a=*view.habitatVisit();s.interior=true;s.site=a.bunk?-3:-2;s.phase=a.phase;s.walk=a.walk;}
   roomCommands=interior_.observe(s,v.generation,groundTick?outcome->result.ground.sequence:0,groundTick,true);
  }else interior_.reset();}
  bool newRoomEvents=false;double eventClock=0;uint64_t eventHash=1469598103934665603ull;
  if(outcome&&!outcome->result.roomEvents.empty()){
   const auto&j=scene.controller().journey();if(j.surfaceActive())eventClock=j.surface().clock();
   auto hash=[&](const std::string&s){for(unsigned char c:s){eventHash^=c;eventHash*=1099511628211ull;}};
   for(const auto&e:outcome->result.roomEvents){hash(e.type);hash(e.id);hash(std::to_string(e.value));hash(std::to_string(e.pan));hash(std::to_string(e.duration));hash(std::to_string(e.pitch));hash(e.dialogue?"overlay":"world");}
   newRoomEvents=!roomEventValid_||roomEventGen_!=v.generation||roomEventClock_!=eventClock||roomEventHash_!=eventHash;
   roomEventValid_=true;roomEventGen_=v.generation;roomEventClock_=eventClock;roomEventHash_=eventHash;
  }
  bool seleneNew=outcome&&outcome->result.code==JourneyController::Code::Applied&&outcome->result.selene.generation==v.generation&&seleneReceiver_.accept(outcome->result.selene);
  bool beaconNew=outcome&&outcome->result.code==JourneyController::Code::Applied&&outcome->result.beacon.generation==v.generation&&beaconReceiver_.accept(outcome->result.beacon);
  lock();
  if(!interiorOpen||!device_||mixer_.muted||mixer_.master<=0||mixer_.levels[0]<=0||outcome&&outcome->result.code==JourneyController::Code::Reloaded)room_.clear();
  if(outcome&&outcome->result.code==JourneyController::Code::Reloaded)roomEventValid_=false;
  if(!audible||!active&&previousWorld_||generation_&&generation_!=v.generation){mixer_.clear();ground_=foley::Mixer{};music_.clear();transitWas_=false;arrivalWas_=false;reentry_.reset();}
  {const auto phase=scene.controller().journey().phase();bool transitNow=phase==Journey::Phase::Transit,arrivalNow=phase==Journey::Phase::Arrival;
   if(transitNow!=transitWas_){if(transitNow){if(active&&device_&&!mixer_.muted&&mixer_.master>0&&mixer_.levels[0]>0){bool open=ground_.open;ground_.open=true;ground_.play("warpTravel",.78);ground_.play("jumpLaunch",.16);ground_.open=open;}}transitWas_=transitNow;}
   if(arrivalNow!=arrivalWas_){if(arrivalNow){if(active&&device_&&!mixer_.muted&&mixer_.master>0&&mixer_.levels[0]>0){bool open=ground_.open;ground_.open=true;ground_.play("warpArrive",.78);ground_.open=open;}}arrivalWas_=arrivalNow;}}
  bool musicGate=active&&device_&&!mixer_.muted&&mixer_.master>0&&mixer_.levels[0]>0&&mixer_.levels[1]>0;
  if(!musicGate){music_.clear();music181_.stop(.22);}
  else if(legAir||selection.theme!=music134::None){
   if((music181_.select(legAir?vy::music181::kCombat:int(selection.theme),3.0),music181_.serving()))music_.clear();
   else if(legAir){music181_.stop(.1);music_.select(music134::None,selection.seed);} // COMBAT sin gemelo: silencio, el asalto sigue con sus cues
   else music_.select(selection.theme,selection.seed); // gemelo procedural del bioma
  }
  else{if(selection.theme==music134::None)music181_.stop(.1);music_.select(selection.theme,selection.seed);}
  ground_.visible=audible;ground_.open=active&&device_!=0;ground_.muted=mixer_.muted;
  ground_.target=mixer_.levels;ground_.target[0]*=mixer_.master;
  mixer_.focused=audible;mixer_.world=active;generation_=v.generation;previousWorld_=active;
  if(active){auto&j=scene.controller().journey();if(j.phase()==Journey::Phase::Flight||(j.phase()==Journey::Phase::Return&&j.returning().arrived())){auto&s=(j.phase()==Journey::Phase::Flight?j.flight():j.returning().trajectory()).ship();mixer_.drive(s.leftPower,s.rightPower,s.inOrbit);
   // 1.8.1 reentrada del descenso desde órbita (scene_game·1012): nivel exponencial y trueno
   // grabado (tone 52–78 Hz saw vol .05·nivel, cue reentryRumble) con cadencia .22 s y nivel>.25.
   // Sólo vuelo superficial (los tránsitos interplanetarios no arden). dt sólo con sync cargado de marco.
   double edt=std::isfinite(elapsed)&&elapsed>0&&elapsed<=1?elapsed:0;
   if(j.phase()==Journey::Phase::Flight){
    reentry_.update(s.inOrbit,s.phase=="landed",s.vy,s.altitude,edt);
    if(edt>0&&reentry_.rumble(edt)&&device_&&!mixer_.muted&&mixer_.master>0&&mixer_.levels[0]>0&&mixer_.levels[3]>0){
     bool open=ground_.open;ground_.open=true;ground_.play("reentryRumble",.05*reentry_.nivel);++reentryRumbles_;ground_.open=open;
    }
   }
  }else mixer_.drive(0,0,false);for(size_t i=0;i<commands.n;++i){auto&c=commands.items[i];mixer_.play(c.cue,c.gain,c.pan,c.speed);}}
  if(seleneNew&&audible&&!v.paused&&!v.blocked&&!closing&&!p.confirming&&!p.panelFocus&&p.modal.empty()&&device_&&!mixer_.muted){auto e=outcome->result.selene.event;bool was=ground_.open;ground_.open=true;if(e!=selene201::Event::Found){ground_.tone(e==selene201::Event::Lit?880:390,.15,true,.22,false);if(e==selene201::Event::Lit)ground_.tone(1174,.24,false,.12,false);}else{ground_.tone(496,.2,false,.1512,false);ground_.tone(993,.24,false,.2268,false);}ground_.open=was;}
  //252 1.8.2 ice_beacon.js·tone(...,"world","field","beaconPing"): the cue DECODES THE
  //ASSET, not the oscillator (760 bFit / 490 others, .1s triangle .16). The family-6
  //recorded bus carries it now; the oscillator no longer fires.
  if(beaconNew&&audible&&!v.paused&&!v.blocked&&!closing&&!p.confirming&&!p.panelFocus&&p.modal.empty()&&device_&&!mixer_.muted){double hz=beacon199::tone(outcome->result.beacon.event);bool open=ground_.open;ground_.open=true;if(hz&&ground_.play("beaconPing",.57)){++beaconTones_;beaconHz_=hz;}ground_.open=open;}
  if(newRoomEvents&&outcome&&outcome->result.code==JourneyController::Code::Applied&&audible&&!v.paused&&!v.blocked&&!closing&&device_&&!mixer_.muted&&mixer_.master>0&&mixer_.levels[0]>0){
   bool wasOpen=ground_.open;ground_.open=true;
   for(auto&e:outcome->result.roomEvents){if(e.type=="play"){int k=foley::index(e.id);if(ground_.play(e.id,e.value,e.pan,e.pitch,e.dialogue)&&k>=0)++roomStarts_[size_t(k)];}else if(e.type=="tone")ground_.tone(e.value,e.duration,true,e.gain,false);}
   ground_.open=wasOpen;
   }
  if(interiorOpen&&device_&&!mixer_.muted&&roomCommands.updated){
   bool wasOpen=ground_.open;ground_.open=true;
   for(size_t n=0;n<roomCommands.size;++n){const auto&c=roomCommands.cues[n];int k=foley::index(c.id);if(ground_.play(c.id,c.gain,c.pan,c.pitch)&&k>=0)++roomStarts_[size_t(k)];}
   ground_.open=wasOpen;if(groundTick)room_.drive(roomCommands.room&&mixer_.levels[3]>0);
  }
  if(soundOpen&&accepted){
   if(ambient.stop)ground_.clearFamily(2);
   for(size_t i=0;i<ambient.size;++i){auto&c=ambient.items[i];if(ground_.play(c.id,c.gain,c.pan,c.pitch)){int k=foley::index(c.id);if(k>=0)++soundscapeStarts_[size_t(k)];}}
   ground_.driveJet(ambient.jet,ambient.dry);
   ground_.driveDrill(ambient.drill,ambient.drillRate,ambient.drillPan); //242 1.8.1 drillBeam bed (.36, .90+.28·progreso, pan al tile)
  }
  //251 Tablero del encuentro 1.6.7/1.8.1 (encounter_score.js → Result::sortieCues):
  //cues del viaje pagado — combate del warp (acRay/acSeeker/acIncoming/reactorBurst/
  //acImpact) y ventana de abordaje (boardApproach al abrir, boardClamp/boardTransfer/
  //manifestSeal por boardingBeat). Mismo gate que los one-shots del outcome.
  if(outcome&&outcome->result.sortieCues.size&&audible&&!v.paused&&!v.blocked&&!closing&&device_&&!mixer_.muted&&mixer_.master>0){
   bool open=ground_.open;ground_.open=true;
   for(size_t i=0;i<outcome->result.sortieCues.size;++i){const auto&c=outcome->result.sortieCues.items[i];ground_.play(c.id,c.gain,c.pan);}
   ground_.open=open;
  }
  //252 1.8.2 jump_drive.js·engageDrive → tone(180,.32,"sine",.18,"ui","ship","jumpCharge"):
  //the paid interstellar crossing was committed and published (Result has no action
  //tag; the scene tags it). Decoded asset, family 4 (jet); gain .64 == bound(.18/0.28).
  //Plays even while the panel is open — it is the confirm click, like JS; only
  //device/closing/mute/blocked gate it (same shape as the recovered one-shot).
  if(outcome&&outcome->jumpCommit&&device_&&!closing&&!mixer_.muted&&!v.blocked){bool open=ground_.open;ground_.open=true;if(ground_.play("jumpCharge",.64))++jumpCharges_;ground_.open=open;}
  //264 1.8.2 scene_game.js:808/:1545 → tone(...,"ui","ui","uiOpen"): the decoded asset
  //(not the synth) fires on the two OPEN success edges — Mochila (CargoOpen, 620 analog
  //amp .64 == bound(.18/.28)) and the orbital/stellar chart (OrbitOpen/AtlasOpen, 720
  //analog amp .79 == bound(.22/.28)). Analog mapping, NOT 1:1; no synth retained. Family 7
  //(ui default). Device/closing/mute/blocked gate it, like the other one-shots.
  if(outcome&&outcome->uiOpenAmp>0&&device_&&!closing&&!mixer_.muted&&!v.blocked){bool open=ground_.open;ground_.open=true;if(ground_.play("uiOpen",outcome->uiOpenAmp))++uiOpens_;ground_.open=open;}
  if(outcome&&audible&&device_&&!v.paused&&!v.blocked){
   if(outcome->result.pageRead){bool open=ground_.open;ground_.open=true;auto count=ground_.starts;ground_.play("pageTurn",.64);pages_+=ground_.starts-count;ground_.open=open;}
   if(active&&outcome->result.discoveries){auto count=ground_.starts;ground_.play("logEntry",.68);logs_+=ground_.starts-count;}
  }
  if(outcome&&device_&&!closing&&!mixer_.muted&&!v.blocked){
   auto oneShot=[&](const char*cue,double gain,bool world){
    if(world&&(!audible||v.paused))return;
    bool open=ground_.open;ground_.open=true;ground_.play(cue,gain);ground_.open=open;};
   if(outcome->result.toolSwitched)oneShot("toolSwitch",.12,true);
   if(outcome->result.habitatFound&&outcome->result.code==JourneyController::Code::Applied)oneShot("bayCraft",.2,false); // 1.8.1 supply_ui·227 ui/ui
   if(outcome->result.vendKit&&outcome->result.code==JourneyController::Code::Applied)oneShot("kitMotor",.86,false); // panel ORBE: world-mix cerrado, voice temporal como returnLatch
   if(outcome->result.mill.ore>=0)oneShot("orePress",.74,false); // 1.8.1 mill_art.js·press (sólo si hay recibo-ore)
  }
  if(outcome){using Code=JourneyController::Code;auto code=outcome->result.code;
   if(outcome->result.recovered){
    // Accepted one-shot UI event, not continuous world ambience. The panel
    // normally closes the ground mixer; admit ONLY this cue then restore it.
    bool open=ground_.open;ground_.open=audible&&device_!=0&&!v.paused&&!v.blocked;
    ground_.play("returnLatch",.66);ground_.open=open;
   }
   else if(code==Code::Saved)mixer_.play(audio84::Send,.65,0,1,true);
   else if(outcome->kind==JourneyScene::Kind::Failure||code==Code::Refused||code==Code::PublishedUncertain)mixer_.play(audio84::Deny,.65,0,1,true);
   else if(code==Code::Reloaded)mixer_.play(audio84::Receive,.55,0,1,true);
   else if(code==Code::Applied&&outcome->result.amount)mixer_.play(audio84::Receive,.65,0,1,true);
   else if(code==Code::Applied&&outcome->result.mill.ore>=0)mixer_.play(audio84::Press,.65,0,1,true);
  }
  unlock();
 }
};
} // namespace vy::expedition

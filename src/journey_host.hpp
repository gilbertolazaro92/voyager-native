#pragma once
#include "journey_text.hpp"
#include "journey_hud.hpp"
#include "journey_pack.hpp"
#include "journey_pause.hpp"
#include "journey_notebooks.hpp"
#include "journey_local_nav.hpp"
#include "journey_navigation.hpp"
#include "journey_interior_panels.hpp"
#include "journey_survey_panels.hpp"
#include "journey_console.hpp"
#include "journey_trade.hpp"
#include "journey_bench.hpp"
#include "habitat_art.hpp"
#include "vestige_exterior_art.hpp"
#include "beacon_art.hpp"
#include "selene_art.hpp"
#include "journey_room_art.hpp"
#include "journey_habitat_art.hpp"
#include "hardware_report.hpp"
#include "journey_rect_batch_gl.hpp"
#include "journey_rect_alpha.hpp"
#include "save_exchange.hpp"
#include "build_identity.hpp"
#include "journey_scene.hpp"
#include "sdl_pad.hpp"
#include "startup_canvas.hpp"
#include "journey_visual.hpp"
#include "journey_station_gl.hpp"
#include "journey_deck_gl.hpp"
#include "journey_service_art.hpp"
#include "journey_background.hpp"
#include "journey_terrain_gl.hpp"
#include "journey_lighting_gl.hpp"
#include "journey_sky_altitude.hpp"
#include "journey_surface_fx_gl.hpp"
#include "journey_suit_art.hpp"
#include "journey_clouds_gl.hpp"
#include "journey_harvest_gl.hpp"
#include "journey_material_fx.hpp"
#include "journey_audio.hpp"
#include "journey_autosave.hpp"
#include "return_ui.hpp"
#include <SDL2/SDL_opengl.h>
#include <fstream>
#include <iostream>
namespace vy::expedition {
//082 Opt-in technical scene. Same owner/record as079; no mutable world adapter.
// Caller owns SDL lifetime/window/context. Devices close BEFORE SDL_Quit.
class JourneyHost {
 std::unique_ptr<JourneyScene>scene_;
 SDL_Window*window_;
 pc::Devices devices_;
 JourneyRectBatchGL rectBatch_;
 JourneyVisual visual_;JourneyVisual::Sprite bookSprite_,gearSprite_,atlasSprite_,orbitSprite_,signalSprite_,suitSprite_;uint64_t suitFlames_=0;
 JourneyHarvestFX harvest_;JourneyHarvestGL harvestGL_;JourneyMaterialFX materials_;
 JourneyCloudsGL clouds_;JourneySky sky_;JourneySolarLight solar_;JourneyBackground background_;JourneyTerrainGL terrain_;JourneyLightingGL lighting_;JourneySurfaceFXGL surfaceFX_;JourneyLamp lamp_;bool lampGesture_=false;int visualQuality_=1;
 JourneyStationGL stationGL_;JourneyDeckGL deckGL_;
 JourneyAudio audio_;JourneyWorkRig workRig_;JourneySkyAltitude skyAltitude_;
 JourneyAutosave autosave_;
 pc::FpsCounter fps_;
 bool autosaveSuspend_=false;
 bool muteHeld_=false,audioGesture_=false;
 std::array<bool,SDL_NUM_SCANCODES>keys_{};
 JourneyScene::Pointer pointer_;
 bool quit_=false,closing_=false,closeReady_=false,wasPaused_=false;
 bool previousEnter_=false,previousClick_=false;
 int closeSelection_=1,width_=960,height_=540;
 int64_t dialogDevice_=-2;
 std::string textInput_;bool textActive_=false,textReady_=false;uint64_t textGeneration_=0;
 void syncText(){auto generation=scene_->controller().view().generation;if(generation!=textGeneration_){textGeneration_=generation;textReady_=false;}if(!textReady_&&scene_->acceptsText()&&!pointer_.left&&!pointer_.right&&std::none_of(keys_.begin(),keys_.end(),[](bool k){return k;}))textReady_=true;bool enabled=textReady_&&!closing_&&scene_->acceptsText();if(enabled!=textActive_){textActive_=enabled;if(enabled)SDL_StartTextInput();else SDL_StopTextInput();}if(!enabled)textInput_.clear();}
 std::string notice_;JourneyHUDMessages hudMessages_;selene201::Receiver seleneMessages_;
 beacon199::Receiver beaconMessages_;
 void setNotice(std::string value,bool toast=true){
  if(value.size()>512)value.resize(512);notice_=std::move(value);
  if(toast)try{hudMessages_.push(notice_);}catch(const std::bad_alloc&){hudMessages_.clear();} // Optional display cannot invalidate a successful command.
 }
 static bool key(const std::array<bool,SDL_NUM_SCANCODES>&k,SDL_Scancode a,SDL_Scancode b){return k[a]||k[b];}
 JourneyScene::Keys semantic()const{
  JourneyScene::Keys k;
  k.left=key(keys_,SDL_SCANCODE_A,SDL_SCANCODE_LEFT);k.right=key(keys_,SDL_SCANCODE_D,SDL_SCANCODE_RIGHT);
  k.up=key(keys_,SDL_SCANCODE_W,SDL_SCANCODE_UP);k.down=key(keys_,SDL_SCANCODE_S,SDL_SCANCODE_DOWN);
  k.actions=keys_[SDL_SCANCODE_F];k.pack=keys_[SDL_SCANCODE_I];k.tool=keys_[SDL_SCANCODE_C];k.toggle=keys_[SDL_SCANCODE_Q];k.primary=keys_[SDL_SCANCODE_SPACE];k.context=keys_[SDL_SCANCODE_E];k.enter=keys_[SDL_SCANCODE_RETURN];
  k.one=keys_[SDL_SCANCODE_1];k.two=keys_[SDL_SCANCODE_2];k.three=keys_[SDL_SCANCODE_3];k.book=keys_[SDL_SCANCODE_K];k.tab=keys_[SDL_SCANCODE_TAB];k.pause=keys_[SDL_SCANCODE_ESCAPE];k.save=keys_[SDL_SCANCODE_F5];
  if(scene_->controller().journey().modal()=="name"){
   k.left=keys_[SDL_SCANCODE_LEFT];k.right=keys_[SDL_SCANCODE_RIGHT];k.up=keys_[SDL_SCANCODE_UP];k.down=keys_[SDL_SCANCODE_DOWN];k.context=k.primary=k.tool=k.toggle=k.book=k.pack=k.actions=k.one=k.two=k.three=false;k.erase=keys_[SDL_SCANCODE_BACKSPACE]||keys_[SDL_SCANCODE_DELETE];
  }return k;
 }
 static bool neutral(const JourneyScene::Keys&k,const JourneyScene::Pointer&m,const pc::Snapshot&p){
  if(k.erase||k.one||k.two||k.three||k.left||k.right||k.up||k.down||k.primary||k.context||k.enter||k.tab||k.pause||k.save||k.tool||k.toggle||k.book||k.pack||k.actions||m.left||m.right||m.wheel)return false;
  for(bool b:p.buttons)if(b)return false;for(double a:p.axes)if(std::abs(a)>.18)return false;return true;
 }
 void stepWorkRig(double dt){
  const auto&j=scene_->controller().journey();auto panel=scene_->panel();
  if((j.phase()!=Journey::Phase::Flight&&j.phase()!=Journey::Phase::Return)||(j.phase()==Journey::Phase::Return&&!j.returning().arrived())){workRig_.clear();return;}
  const auto&f=j.phase()==Journey::Phase::Return?j.returning().trajectory():j.flight();const auto&s=f.ship();
  const auto&e=j.surfaceActive()?j.surface().passenger():f.passenger();
  const auto&origin=f.retainedMeta().origin;double daylight=origin?solar_.resolve(origin->systemSeed,origin->body,origin->stellar):1;
  double clock=j.phase()==Journey::Phase::Return?j.returning().surface().clock():j.surfaceActive()?j.surface().clock():f.retainedMeta().clock;
  bool live=dt>0&&panel.state.focused&&!panel.state.paused&&!panel.state.blocked&&!closing_&&!panel.confirming&&!panel.panelFocus&&!panel.library.open&&!panel.gear.open&&!panel.returnBook.open()&&!panel.atlas.open()&&!panel.orbitMap.open()&&!panel.releaseRequired&&panel.modal.empty()&&!panel.cargoOpen;
  workRig_.step(s,e,f.world().width(),clock,daylight,panel.state.generation,int(j.phase()),dt,live,audio_);
 }
 void syncSkyAltitude(const JourneyScene::Outcome*o=nullptr,double dt=0){
  if(o&&(o->result.code==JourneyController::Code::Reloaded||o->kind==JourneyScene::Kind::Failure))skyAltitude_.clear();
  const auto&j=scene_->controller().journey();
  if((j.phase()!=Journey::Phase::Flight&&j.phase()!=Journey::Phase::Return)||(j.phase()==Journey::Phase::Return&&!j.returning().arrived())){skyAltitude_.clear();return;}
  const auto&f=j.phase()==Journey::Phase::Return?j.returning().trajectory():j.flight();
  bool applied=o&&o->kind==JourneyScene::Kind::Model&&o->result.code==JourneyController::Code::Applied;
  skyAltitude_.observe(f.ship(),f.world().seed,int(j.phase()),o&&o->result.ground.tick?o->result.ground.elapsed:dt,applied);
 }
 void message(const JourneyScene::Outcome&o,double dt=0,bool toast=true){
  auto notify=[&](std::string value){setNotice(std::move(value),toast);};
  if(o.result.code==JourneyController::Code::Reloaded)hudMessages_.clear();
  syncSkyAltitude(&o,dt);
  try{harvest_.observe(*scene_,o);}catch(const std::bad_alloc&){harvest_.clear();++harvest_.dropped;} // Optional FX can never turn a successful tool tick into a replay.
  size_t arrivals=materials_.observe(*scene_,o); //130 fixed storage; no model writes, allocations or IO.
  // Only a confirmed write (manual, phase boundary or automatic) re-arms a
  // failed/uncertain automatic saver. A read/recovery is not confirmation.
  if(o.result.code==JourneyController::Code::Saved&&o.result.durable)autosave_.confirmed();
  else if(o.kind==JourneyScene::Kind::Failure||o.result.code==JourneyController::Code::PublishedUncertain||o.result.code==JourneyController::Code::Reloaded)autosave_.inhibit();
  audio_.sync(*scene_,closing_,&o,dt);
  audio_.materialArrivals(arrivals);
  if(o.result.code==JourneyController::Code::Applied&&o.result.selene.generation==scene_->controller().view().generation&&seleneMessages_.accept(o.result.selene))try{auto e=o.result.selene.event;setNotice(selene201::text(e),false);hudMessages_.push(notice_,e==selene201::Event::Found||e==selene201::Event::Needs||e==selene201::Event::Import?0xffcd80ff:0xa5f6d9ff,e==selene201::Event::Found?3.2:3.7);}catch(const std::bad_alloc&){hudMessages_.clear();}
  if(o.result.code==JourneyController::Code::Applied&&o.result.beacon.generation==scene_->controller().view().generation&&beaconMessages_.accept(o.result.beacon)){try{auto e=o.result.beacon.event;setNotice(beacon199::text(e),false);hudMessages_.push(notice_,e==beacon199::Event::Snow?0xa8e7fcff:0x98e0edff,e==beacon199::Event::Snow?3.6:3.4);}catch(const std::bad_alloc&){hudMessages_.clear();}}
  if(o.result.code==JourneyController::Code::Applied&&!o.result.trailHeading.empty())try{setNotice(o.result.trailHeading,false);hudMessages_.push(notice_,0xa4ded8ff,4.);}catch(const std::bad_alloc&){hudMessages_.clear();}
  using Code=JourneyController::Code;
  if(o.kind==JourneyScene::Kind::Failure){notify("ERROR: "+o.result.message.substr(0,480));return;}
  switch(o.result.code){
   case Code::Refused:case Code::NeedsCheckpoint:notify(o.result.message.empty()?"Accion rechazada: revisar permisos/estado":o.result.message);break;
   case Code::Saved:notify("Guardado confirmado");break;
   case Code::PublishedUncertain:notify("Publicado, durabilidad incierta: reintenta guardar");break;
   case Code::Reloaded:notify("Registro recuperado; entrada revocada");break;
   case Code::Applied:
    if(o.result.recovered||o.result.message.rfind("RI-01",0)==0)notify(o.result.message);
    else if(o.result.amount)notify("Intercambio: "+std::to_string(o.result.amount));
    else if(o.result.mill.ore>=0)notify("Prensa: mineral "+std::to_string(o.result.mill.ore));
    else if(!o.result.message.empty())notify(o.result.message);
    else if(o.kind==JourneyScene::Kind::Interface)notify("Accion aplicada");
    break;
   default:break;
  }
 }
 void automaticSave(double dt,bool controlsNeutral,bool pauseEdge){
  auto p=scene_->panel();const auto&s=p.state;
  JourneyAutosave::Sample sample{dt,s.dirty,s.blocked,p.confirming,closing_,s.focused,s.paused,controlsNeutral,autosaveSuspend_||pauseEdge};
  autosaveSuspend_=false;
  if(!autosave_.due(sample))return;
  auto outcome=scene_->automaticCheckpoint();message(outcome,0,false);
  if(outcome.result.code==JourneyController::Code::Saved&&outcome.result.durable)setNotice("Autoguardado confirmado");
  else if(outcome.kind==JourneyScene::Kind::Failure)setNotice("Autoguardado detenido: "+notice_+" / F5 para reintentar");
  else if(outcome.result.code==JourneyController::Code::PublishedUncertain)setNotice(notice_);
 }
 void finishClose(int selection){
  if(selection==1){closing_=false;scene_->pause(wasPaused_);audio_.sync(*scene_);return;}
  if(selection==2){quit_=true;return;} // explicit local discard; NEVER deletes disk
  auto p=scene_->panel();size_t i=0;for(;i<p.buttons.size();++i)if(p.buttons[i].kind==JourneyPanel::Kind::Checkpoint)break;
  if(i==p.buttons.size()||!p.buttons[i].enabled){setNotice("Suelta controles antes de guardar");return;}
  auto result=scene_->activate(p.stamp,i);message(result);
  auto state=scene_->controller().view();
  // Publication is not enough when directory sync was uncertain. Keep the dialog
  // for another explicit checkpoint; never report a durable save from a read.
  if(result.kind!=JourneyScene::Kind::Failure&&!state.dirty&&!state.blocked&&state.durability==JourneyController::Durability::Confirmed)quit_=true;
  else{closeReady_=false;closeSelection_=1;}
 }
public:
 JourneyHost(SDL_Window*window,std::unique_ptr<JourneyScene>scene,JourneyAudio::Options options=JourneyAudio::Options{},const std::array<int,9>&levels=mixDefaults,int visualQuality=JourneyBackground::settingsQuality()):scene_(std::move(scene)),window_(window),visualQuality_(std::clamp(visualQuality,0,5)){
  if(!window_||!scene_)throw std::runtime_error("Journey host needs window and scene");
  SDL_StopTextInput();SDL_GetWindowSize(window_,&width_,&height_);scene_->resize(width_,height_);scene_->focus((SDL_GetWindowFlags(window_)&SDL_WINDOW_INPUT_FOCUS)!=0);devices_.init();audio_.init(options,levels);audio_.sync(*scene_);syncSkyAltitude();
 }
 JourneyHost(const JourneyHost&)=delete;JourneyHost&operator=(const JourneyHost&)=delete;
 const JourneyScene&scene()const{return *scene_;}
 struct RenderStats193{uint64_t batches,quads;};
 RenderStats193 renderStats193()const{return {rectBatch_.draws,rectBatch_.quads};}
 JourneyCloudsGL::Stats cloudStats()const{return clouds_.stats();}
 JourneyBackground::Stats backgroundStats()const{return background_.stats();}
 JourneyTerrain::Stats terrainStats()const{return terrain_.cacheStats();}
 JourneyTerrainGL::Stats terrainGLStats()const{return terrain_.stats();}
 struct SuitStats{uint64_t revisions,flames;};
 SuitStats suitStats()const{return {suitSprite_.revisions,suitFlames_};}
 struct SkyStats{uint64_t resolves,builds,suns,parents,moons;size_t images;double radius,altitude;};
 SkyStats skyStats()const{return {sky_.resolves,sky_.builds,sky_.suns,sky_.parents,sky_.moonDraws,sky_.images.size(),sky_.lastRadius,sky_.lastAltitude};}
 struct CanopyStats{size_t images;uint64_t builds,windUses;double time,wind;uint64_t fallingWindSections;double fallingTime,fallingWind;};
 CanopyStats canopyStats()const{return {visual_.foliage.size(),visual_.floraBuilds,visual_.floraWindUses,visual_.floraTime,visual_.floraWind,harvestGL_.windSectionsDrawn,harvestGL_.canopyTime,harvestGL_.canopyWind};}
 bool lampOn()const{return lamp_.on;}
 lighting::Rig workRigStats()const{return workRig_.rig;}
 JourneySurfaceFXGL::Stats surfaceFXStats()const{return surfaceFX_.stats();}
 struct HarvestStats {size_t blocks,trees;uint64_t blocksStarted,treesStarted,dropped,sections;};
 HarvestStats harvestStats()const{return {harvest_.blockCount,harvest_.treeCount,harvest_.blocksStarted,harvest_.treesStarted,harvest_.dropped,harvestGL_.sectionsDrawn};}
 struct MaterialStats {size_t active;uint64_t started,dropped;double age;uint64_t arrived;};
 MaterialStats materialStats()const{return {materials_.count,materials_.started,materials_.dropped,materials_.count?materials_.flyers[0].age:0,materials_.arrived};}
 double solarDaylight()const{return solar_.value;}
 uint64_t solarBuilds()const{return solar_.builds;}
 struct SkyAltitudeStats{double value;uint64_t steps;};
 SkyAltitudeStats skyAltitudeStats()const{return {skyAltitude_.value,skyAltitude_.steps};}
 JourneyLightingGL::Stats lightingStats()const{return lighting_.stats();}
 JourneyDeckGL::Stats deckStats()const{return deckGL_.stats();}
 JourneyStationGL::Stats stationStats()const{return stationGL_.stats();}
 JourneyAudio::Stats audioStats(){return audio_.stats();}
 void toggleAudioMute(){audio_.toggleMute();}
 ~JourneyHost(){if(textActive_)SDL_StopTextInput();audio_.silence();}
 // Called by the presentation loop, not draw()/frame(): QA and simulation
 // never fabricate FPS from forced frame budgets or bounded physics dt.
 void presented(double seconds){if(scene_->controller().view().focused)fps_.presented(seconds);else fps_.reset();}
 const pc::FpsCounter&fpsCounter()const{return fps_;}
 bool quitting()const{return quit_;}bool closing()const{return closing_;}
 const std::string&notice()const{return notice_;}
 const JourneyHUDMessages&hudMessages()const{return hudMessages_;}
 void requestQuit(){
  textInput_.clear();if(textActive_){SDL_StopTextInput();textActive_=false;}
  if(quit_||closing_)return;
  if(scene_->panel().confirming){setNotice("Resuelve primero el dialogo de recuperacion");return;}
  auto s=scene_->controller().view();if(!s.dirty&&!s.blocked&&s.durability==JourneyController::Durability::Confirmed){quit_=true;return;}
  wasPaused_=s.paused;closing_=true;closeReady_=false;closeSelection_=1;dialogDevice_=-2;scene_->pause(true);workRig_.fence();audio_.sync(*scene_,true);
 }
 void event(const SDL_Event&e){
  devices_.event(e);
  if(e.type==SDL_QUIT){requestQuit();return;}
  const Uint32 id=SDL_GetWindowID(window_);
  if(e.type==SDL_TEXTINPUT&&e.text.windowID==id){if(textActive_&&!closing_&&textGeneration_==scene_->controller().view().generation&&scene_->acceptsText()){size_t n=strnlen(e.text.text,sizeof e.text.text);if(n<sizeof e.text.text&&textInput_.size()+n<=256)textInput_.append(e.text.text,n);}return;}
  if(e.type==SDL_WINDOWEVENT&&e.window.windowID==id){
   if(e.window.event==SDL_WINDOWEVENT_FOCUS_LOST||e.window.event==SDL_WINDOWEVENT_FOCUS_GAINED||e.window.event==SDL_WINDOWEVENT_MINIMIZED||e.window.event==SDL_WINDOWEVENT_RESTORED)fps_.reset();
   textInput_.clear();
   lamp_.fence();workRig_.fence();
   if(e.window.event==SDL_WINDOWEVENT_CLOSE)requestQuit();
   else if(e.window.event==SDL_WINDOWEVENT_FOCUS_LOST){autosaveSuspend_=autosaveSuspend_||scene_->controller().view().focused;scene_->focus(false);keys_.fill(false);pointer_.left=pointer_.right=false;closeReady_=false;}
   else if(e.window.event==SDL_WINDOWEVENT_FOCUS_GAINED){scene_->focus(true);closeReady_=false;}
   else if(e.window.event==SDL_WINDOWEVENT_SIZE_CHANGED){
    // SDL may transiently report zero while minimized. Do not feed an invalid
    // viewport to080; there is no simulation or time catch-up while minimized.
    if(e.window.data1>=320&&e.window.data2>=180&&e.window.data1<=16384&&e.window.data2<=16384){width_=e.window.data1;height_=e.window.data2;scene_->resize(width_,height_);closeReady_=false;}
   }else if(e.window.event==SDL_WINDOWEVENT_MINIMIZED){autosaveSuspend_=autosaveSuspend_||scene_->controller().view().focused;scene_->focus(false);closeReady_=false;}
   else if(e.window.event==SDL_WINDOWEVENT_RESTORED){scene_->focus((SDL_GetWindowFlags(window_)&SDL_WINDOW_INPUT_FOCUS)!=0);closeReady_=false;}
  }
  if(e.type==SDL_WINDOWEVENT&&e.window.windowID==id)audio_.sync(*scene_,closing_);
  if((e.type==SDL_KEYDOWN||e.type==SDL_KEYUP)&&e.key.windowID==id){auto sc=e.key.keysym.scancode;if(sc>=0&&sc<SDL_NUM_SCANCODES)keys_[sc]=e.type==SDL_KEYDOWN;}
  if(e.type==SDL_MOUSEMOTION&&e.motion.windowID==id){pointer_.present=true;pointer_.x=e.motion.x;pointer_.y=e.motion.y;}
  if((e.type==SDL_MOUSEBUTTONDOWN||e.type==SDL_MOUSEBUTTONUP)&&e.button.windowID==id){pointer_.present=true;pointer_.x=e.button.x;pointer_.y=e.button.y;if(e.button.button==SDL_BUTTON_LEFT)pointer_.left=e.type==SDL_MOUSEBUTTONDOWN;if(e.button.button==SDL_BUTTON_RIGHT)pointer_.right=e.type==SDL_MOUSEBUTTONDOWN;}
  if(e.type==SDL_MOUSEWHEEL&&e.wheel.windowID==id){int amount=std::clamp(e.wheel.y,-64,64);if(e.wheel.direction==SDL_MOUSEWHEEL_FLIPPED)amount=-amount;pointer_.wheel=std::clamp(pointer_.wheel+amount,-64,64);}
 }
 void pump(){SDL_Event e;while(SDL_PollEvent(&e))event(e);SDL_GameControllerUpdate();}
 void frame(double dt,bool physical=true){
  if(!std::isfinite(dt)||dt<=0||dt>1)throw std::runtime_error("Invalid host tick");
  syncText();
  if(quit_){audio_.silence();return;}
  if(physical&&scene_->controller().view().focused){
   const Uint8*k=SDL_GetKeyboardState(nullptr);for(size_t i=0;i<keys_.size();++i)keys_[i]=k[i]!=0;
   int x=0,y=0;Uint32 buttons=SDL_GetMouseState(&x,&y);pointer_.present=true;pointer_.x=x;pointer_.y=y;pointer_.left=buttons&SDL_BUTTON_LMASK;pointer_.right=buttons&SDL_BUTTON_RMASK;
  }
  auto k=semantic();auto pad=devices_.read();auto mouse=pointer_;pointer_.wheel=0;
  auto panel=scene_->panel();hudMessages_.update(dt,panel.state.focused&&!panel.visible()&&!closing_);
  auto lampPoint=mouse.present?panel.layout.point(mouse.x,mouse.y):std::optional<std::pair<double,double>>{};
  bool lampClick=mouse.left&&lampPoint&&JourneyPanel::hudLamp().contains(lampPoint->first,lampPoint->second);
  bool lampEligible=panel.state.focused&&!panel.state.paused&&!panel.releaseRequired&&!closing_&&!panel.confirming&&!panel.panelFocus&&!panel.cargoOpen&&!panel.library.open&&!panel.gear.open&&!panel.returnBook.open()&&!panel.atlas.open()&&!panel.orbitMap.open()&&panel.modal.empty()&&scene_->controller().journey().surfaceActive();
  bool oldLamp=lamp_.on;lamp_.sample(keys_[SDL_SCANCODE_L]||pad.buttons[4]||lampClick,lampEligible,pad.device);
  if(oldLamp!=lamp_.on){audio_.sync(*scene_,closing_);audio_.lampTone(lamp_.on);}
  if(lampGesture_||(lampEligible&&lampClick)){
   lampGesture_=mouse.left||mouse.right;scene_->focus(panel.state.focused);audio_.sync(*scene_,closing_);stepWorkRig(0);return;
  }
  bool mute=(panel.modal!="name"&&keys_[SDL_SCANCODE_M])||pad.buttons[11];
  if(mute&&!muteHeld_&&panel.state.focused&&!panel.releaseRequired)audio_.toggleMute();muteHeld_=mute;
  if(!closing_&&panel.state.focused){auto pt=mouse.present?panel.layout.point(mouse.x,mouse.y):std::optional<std::pair<double,double>>{};
   if(!panel.visible()&&!audioGesture_&&mouse.left&&pt&&JourneyPanel::hudAudio().contains(pt->first,pt->second)){audioGesture_=true;audio_.toggleMute();scene_->focus(panel.state.focused);}
   if(audioGesture_){if(!mouse.left&&!mouse.right)audioGesture_=false;audio_.sync(*scene_,closing_);stepWorkRig(0);return;}
  }
  // Refresh an expiring motor lease only from the host tick, never from draw.
  audio_.sync(*scene_,closing_);
  if(closing_){
   if(pad.device!=dialogDevice_){dialogDevice_=pad.device;closeReady_=false;}
   if(!scene_->controller().view().focused)return;
   if(!closeReady_){
    if(neutral(k,mouse,pad)){JourneyScene::Frame f;f.stamp=scene_->panel().stamp;f.dt=dt;f.pad=pad;scene_->tick(f);closeReady_=!scene_->panel().releaseRequired;previousEnter_=previousClick_=false;}
    return;
   }
   bool enter=k.enter||k.primary||pad.buttons[0],click=mouse.present&&mouse.left;
   if(k.pause||pad.buttons[1]){finishClose(1);return;}
   // Navigation is press-to-select, not an action repeat. Re-arm dialog after a
   // move so holding direction and confirm cannot choose a destructive row.
   if(k.up||k.down||pad.buttons[12]||pad.buttons[13]||std::abs(pad.axes[1])>.55){closeSelection_=std::clamp(closeSelection_+((k.down||pad.buttons[13]||pad.axes[1]>.55)?1:-1),0,2);closeReady_=false;return;}
   if(click&&!previousClick_){auto p=scene_->panel().layout.point(mouse.x,mouse.y);if(p)for(int i=0;i<3;++i)if([&](){auto l=JourneyPauseLayout::fit(3,size_t(closeSelection_),false);auto a=l.row(size_t(i));return JourneyPanel::Rect{a.x*2,a.y*2,a.w*2,a.h*2}.contains(p->first,p->second);}()){finishClose(i);break;}}
   else if(enter&&!previousEnter_)finishClose(closeSelection_);
   previousEnter_=enter;previousClick_=click;return;
  }
  const bool pausedBefore=scene_->controller().view().paused;
  JourneyScene::Frame f;f.stamp=scene_->panel().stamp;f.dt=dt;f.keys=k;f.mouse=mouse;f.pad=pad;f.text=std::move(textInput_);textInput_.clear();message(scene_->tick(f),dt);syncText();
  stepWorkRig(dt);
  automaticSave(dt,neutral(k,mouse,pad),!pausedBefore&&scene_->controller().view().paused);
 }
 // Fixed-function GL1.4 view in logical960x540. Rectangles/bitmap spans are a
 // technical visualization of the actual model, NOT original-art/render parity.
 void draw(){
  suitFlames_=0;
  int dw=0,dh=0;SDL_GL_GetDrawableSize(window_,&dw,&dh);if(dw<=0||dh<=0)return;
  glViewport(0,0,dw,dh);glMatrixMode(GL_PROJECTION);glLoadIdentity();glOrtho(0,width_,height_,0,-1,1);glMatrixMode(GL_MODELVIEW);glLoadIdentity();
  glDisable(GL_DEPTH_TEST);glDisable(GL_TEXTURE_2D);glDisable(GL_SCISSOR_TEST);glDisable(GL_BLEND);glClearColor(.02f,.03f,.05f,1);glClear(GL_COLOR_BUFFER_BIT);
  auto panel=scene_->panel();auto layout=panel.layout.world();
  JourneyPanel::Rect clip{0,0,960,540};
  JourneyRectAlpha presentationAlpha;
  auto rect=[&](double x,double y,double w,double h,uint32_t c){
   double l=std::max(x,clip.x),r=std::min(x+w,clip.x+clip.w),t=std::max(y,clip.y),b=std::min(y+h,clip.y+clip.h);if(l>=r||t>=b)return;
   l=layout.offsetX+l*layout.scale;r=layout.offsetX+r*layout.scale;t=layout.offsetY+t*layout.scale;b=layout.offsetY+b*layout.scale;
   rectBatch_.rect(l,t,r,b,presentationAlpha.apply(c));
  };
  JourneyText textRaster(layout.scale,layout.offsetX,layout.offsetY,width_,height_,dw,dh);
  auto glyphs=[&](const std::vector<uint32_t>&chars,double x,double y,uint32_t color){
   textRaster.draw(chars,x,y,{clip.x,clip.y,clip.w,clip.h},[&](double xx,double yy,double w,double h){rect(xx,yy,w,h,color);});
  };
  auto text=[&](const std::string&s,double x,double y,uint32_t color){glyphs(JourneyVisual::codepoints(s),x,y,color);};
  auto paragraph=[&](const std::string&s,double x,double y,size_t cols,size_t rows,uint32_t color){
   cols=std::min(cols,textRaster.columns(clip.x+clip.w-x));
   const double lineStep=std::max(12.,textRaster.valid()?8./textRaster.sy:12.);
   if(clip.y+clip.h<=y)return;
   rows=std::min(rows,size_t(std::max(1.,std::floor((clip.y+clip.h-y)/lineStep))));
   auto lines=JourneyVisual::lines(s,cols,rows);for(size_t i=0;i<lines.size();++i)glyphs(lines[i],x,y+i*lineStep,color);
  };
  glEnable(GL_BLEND);glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);
  // Eye-space clipping survives nested scissor/matrix passes and keeps the
  // full-width uniform world zoom inside the UI's letterbox (GL1.4, no FBO).
  const auto ui=panel.layout;double left=ui.offsetX,right=left+960*ui.scale,top=ui.offsetY,bottom=top+540*ui.scale;
  rectBatch_.bounds(left,top,right,bottom);
  const GLdouble planes[4][4]={{1,0,0,-left},{-1,0,0,right},{0,1,0,-top},{0,-1,0,bottom}};
  for(int n=0;n<4;++n){glClipPlane(GL_CLIP_PLANE0+n,planes[n]);glEnable(GL_CLIP_PLANE0+n);}
  rectBatch_.begin();rect(0,0,674,540,0x0c1b2aff);clip={0,0,674,445};
  const auto&j=scene_->controller().journey();
  if(j.surfaceActive()&&j.surface().habitatVisit()){JourneyHabitatArt::draw(j.surface(),lamp_.on,rect,text);
  }else if(j.surfaceActive()&&j.surface().rooms()&&j.surface().rooms()->inside){JourneyRoomArt::draw(j.surface(),lamp_.on,rect,text);
  }else if(j.phase()==Journey::Phase::Flight||(j.phase()==Journey::Phase::Return&&j.returning().arrived())){
   const auto&f=j.phase()==Journey::Phase::Flight?j.flight():j.returning().trajectory();const auto&s=f.ship();const auto&w=j.surfaceActive()?j.surface().world():f.world();auto camera=j.surfaceActive()&&ship::accessPhase(s.phase)?JourneyVisual::camera(j.surface()):JourneyVisual::camera(f);auto at=camera.point(s.x,s.y);
   const auto&origin=f.retainedMeta().origin;const double daylight=origin?solar_.resolve(origin->systemSeed,origin->body,origin->stellar):1;
   //121 Same live/retained environment and clock; presentation never advances RNG/model.
   const auto&biomes=(j.surfaceActive()||j.phase()==Journey::Phase::Return)?j.surface().vegetation().nativeBiomes:f.habitat().biomes;
   double backgroundClock=j.phase()==Journey::Phase::Return?j.returning().surface().clock():j.surfaceActive()?j.surface().clock():f.retainedMeta().clock;
   if(origin)sky_.resolve(origin->systemSeed,origin->body,origin->stellar);
   double skyAltitude=skyAltitude_.current(s,w.seed,int(j.phase()));
   background_.draw(w,biomes,backgroundClock,s.free()?(j.surfaceActive()?j.surface().passenger().x:f.passenger().x):s.x,camera.x-337,camera.y,s.spaceBlend,visualQuality_,rect,origin?&sky_:nullptr,skyAltitude,daylight,[&](BiomeMix mix){
    JourneyClouds::Weather cloudWeather;cloudWeather.atmosphere=!origin||sky_.bodyAtmosphere;cloudWeather.moon=origin&&sky_.bodyMoon;
    // There is no retained meteorological owner in pre-ground historicalFlight.
    // Read live/returned weather when present, otherwise explicit calm, no RNG.
    if(j.surfaceActive()||j.phase()==Journey::Phase::Return){const auto&v=j.surface().weather();cloudWeather.kind=v.kind;cloudWeather.intensity=v.intensity;cloudWeather.wind=v.wind;}
    rectBatch_.end();clouds_.draw(w.seed,mix,camera.x-337,backgroundClock,skyAltitude,s.spaceBlend,cloudWeather,visualQuality_,layout,width_,height_,dw,dh);rectBatch_.begin();
   });
   double cx=camera.x-337,cy=camera.y;
   //122 Native terrain consumes retained pristine crust and CURRENT edited tiles; never a new Planet.
   const auto&crust=j.surfaceActive()?j.surface().crust():f.habitat().crust;
   rectBatch_.end();terrain_.draw(w,crust,biomes,cx,cy,visualQuality_,layout.offsetX,layout.offsetY,layout.scale);rectBatch_.begin();
   harvest_.drawBlocks(cx,cy,w.width(),rect);
   const auto&fluidWater=j.surfaceActive()?j.surface().water():f.retainedSystems().water;
   const auto&fluidLava=j.surfaceActive()?j.surface().lava():f.retainedSystems().lava;
   const auto&bootTrail=j.surfaceActive()?j.surface().trail():f.retainedSystems().trail;
   JourneySurfaceFX::trail(w,bootTrail,cx,cy,rect);
   //135 Same CURRENT weather and saved presentation clock for alive/falling
   // trees. Historical pre-ground flight has no Weather owner: explicit calm.
   const double canopyWind=(j.surfaceActive()||j.phase()==Journey::Phase::Return)?j.surface().weather().wind:0;
   if(j.surfaceActive())visual_.habitatImage(j.surface(),camera,rect,backgroundClock,canopyWind);else visual_.habitatImage(f,camera,rect,backgroundClock,canopyWind);
   rectBatch_.end();harvestGL_.draw(harvest_,visual_,w,camera,layout,width_,height_,dw,dh,backgroundClock,canopyWind);rectBatch_.begin();
   JourneySurfaceFX::water(fluidWater,cx,cy,backgroundClock,rect);
   rectBatch_.end();surfaceFX_.draw(fluidLava,cx,cy,backgroundClock,s.spaceBlend,false,layout,width_,height_,dw,dh);rectBatch_.begin();
   JourneySurfaceFX::frost(fluidWater,cx,cy,rect);
   if(j.surfaceActive()&&s.spaceBlend<1){auto v=j.surface();JourneyEnvironment::climate(w,biomes,v.weather(),s.free()?v.passenger().x:s.x,cx,cy,visualQuality_,[&](double x,double y,double ww,double hh,uint32_t c){rect(x,y,ww,hh,(c&0xffffff00u)|uint32_t(jr((c&255)*(1-s.spaceBlend))));});}
   double rigTravel=workRig_.position(s,backgroundClock,daylight,panel.state.generation,int(j.phase()));
   JourneyLightingGL::fixtures(s,backgroundClock,camera,rect,daylight,rigTravel);
   if(j.phase()==Journey::Phase::Return)visual_.articulatedImage(ship::flight_art::pose(w,s));else visual_.flightImage(f);
   visual_.vessel.draw(rect,at.first-140*MODEL_SCALE,at.second-128*MODEL_SCALE,MODEL_SCALE);
   const auto&e=j.surfaceActive()?j.surface().passenger():f.passenger();
   if(j.surfaceActive()){
    auto v=j.surface();auto emit=[&](double x,double y,double ww,double hh,const char*c){auto rgb=startup::rgb(c);rect(x,y,ww,hh,uint32_t(rgb.r)<<24|uint32_t(rgb.g)<<16|uint32_t(rgb.b)<<8|255);};
    for(const auto&q:v.recovery().rows)if(q.anchor&&!rooms::locator(v.rooms()?&*v.rooms():nullptr,q.id)){
     auto p=camera.point(q.anchor->x,q.anchor->y);
     if(p.first>=-20&&p.first<=694&&p.second>=0&&p.second<=465){
      recovery::caseArt(p.first,p.second,emit);
      if(q.id==v.recovery().selected){rect(p.first-12,p.second-22,25,2,0xf4cf82ff);text("#"+std::to_string(q.id),p.first+14,p.second-22,0xf4cf82ff);}
     }
    }
    if(v.selene()){selene201::draw(w,*v.selene(),cx,cy,674,445,emit);auto&q=*v.selene();double sx=jr(wrapDelta(cx,q.habX,w.width())),sy=jr(w.surfaceAt(q.habX+64)-cy)-61;if(q.seen&&sx> -40&&sx<640&&sy>0&&sy<430)text("SELENE 01",sx+12,sy,q.online?0x97f4d5ff:0xeac181ff);}
    if(v.beacon())beacon198::draw(w,*v.beacon(),cx,cy,674,445,emit);
    if(v.ruins())ruins::draw(w,*v.ruins(),cx,cy,674,445,emit);
    if(v.geodes())vesper::draw(w,*v.geodes(),cx,cy,674,445,emit);
    prairie::draw(v.prairie(),w,cx,cy,674,445,emit);sail::draw(v.sails(),w,cx,cy,674,445,emit);
    auto combatRect=[&](double x,double y,double ww,double hh,RGB c,double alpha){rect(x,y,ww,hh,uint32_t(c.r)<<24|uint32_t(c.g)<<16|uint32_t(c.b)<<8|uint32_t(clamp(alpha,0.,1.)*255));};
    combat::draw(v.encounter(),w,cx,cy,v.clock(),combatRect);
   }
   eva::Pose lightPose;
   if(s.visibleEVA()){
    eva::Pose pose;pose.time=e.t;pose.phase=e.phase;pose.walk=std::clamp(std::abs(e.vx)/100.,0.,1.);pose.direction=e.facing;
    if(j.surfaceActive()){
     auto v=j.surface();auto medium=water::sampleLiquids(w,v.water(),v.lava(),e,v.access().aboard());pose=scorch::pose(e,medium,v.swing());
    }
    pose.lamp=lamp_.on?1:0;lightPose=pose;
    auto ep=camera.point(e.x,e.y);double scale=MODEL_SCALE*e.evaScale;
    bool aboard=j.surfaceActive()?j.surface().access().aboard():s.aboard();
    const auto*wet=aboard||fluidWater.cells.empty()?nullptr:&fluidWater;const auto*hot=aboard||fluidLava.cells.empty()?nullptr:&fluidLava;
    const scorch::Marks clean;const auto&marks=aboard?clean:j.surfaceActive()?j.surface().marks():f.retainedSystems().marks;
    auto body=JourneySuitArt::body(pose,marks,ep.first,ep.second,scale,wet,hot,cx,cy);
    suitSprite_.set(std::move(body.image));suitSprite_.draw(rect,body.left,body.top,1);
    scorch::View burnView{w,fluidWater,fluidLava,e,j.surfaceActive()?j.surface().contact().in:f.retainedSystems().contact.in,aboard};
    JourneySuitArt::flames(burnView,pose,ep.first,ep.second,scale,[&](int x,int y,int ww,int hh,const char*c,double a){++suitFlames_;rect(x,y,ww,hh,JourneyEnvironment::rgba(startup::rgb(c),a));});
    if(j.surfaceActive()&&s.free()){
     auto v=j.surface();const auto&t=v.tool().fire?tool::weapon(v.tool().angle,v.tool().appearance(v.capabilities())):tool::get(v.swing(),v.clock());
     auto grip=eva::grip(pose,ep.first,ep.second,scale);
     auto toolRect=[&](double x,double y,double ww,double hh,RGB c,double a){rect(x,y,ww,hh,uint32_t(c.r)<<24|uint32_t(c.g)<<16|uint32_t(c.b)<<8|uint32_t(a*255));};
     auto hand=JourneySuitArt::hand(t,pose,ep.first,ep.second,scale,wet,hot,cx,cy);
     combat::rgba(hand.data.data(),hand.w,hand.h,jr(grip[0])-24*e.facing,jr(grip[1])-26,e.facing,toolRect);
    }
   }
   rectBatch_.end();if(!s.inOrbit)JourneyLightingGL::solar(daylight,backgroundClock,s.spaceBlend,layout,width_,height_,dw,dh);
   rectBatch_.begin();JourneyEnvironment::tint(backgroundClock,s.spaceBlend,rect);rectBatch_.end();
   surfaceFX_.draw(fluidLava,cx,cy,backgroundClock,s.spaceBlend,true,layout,width_,height_,dw,dh);
   lighting_.draw(w,crust,e,lightPose,s,backgroundClock,lamp_.on,camera,layout,width_,height_,dw,dh,daylight,rigTravel);rectBatch_.begin();
   if(j.surfaceActive()&&j.surface().habitat())habitat164::draw(j.surface().world(),*j.surface().habitat(),cx,cy,rect);
   if(j.surfaceActive()&&!j.surface().interior()&&s.free()&&j.surface().beacon())beacon198::clipped(w,*j.surface().beacon(),j.surface().passenger(),cx,cy,[&](double x,double y,double ww,double hh,const char*c){auto rgb=startup::rgb(c);rect(x,y,ww,hh,uint32_t(rgb.r)<<24|uint32_t(rgb.g)<<16|uint32_t(rgb.b)<<8|255);});
   panel.survey.draw(j,cx,cy,rect); //163 readable above ship/trees, still no collision.

  }else if(j.phase()==Journey::Phase::Station){
   const auto&v=j.station().session().yard().visit();auto cam=deck139::camera(v);double scale=cam.scale;
   bool exterior=station138::air(v);double progress=station138::progress(v),deckAlpha=station138::overlay(v);auto at=station138::poseAt(674,445,progress);
   rectBatch_.end();stationGL_.ensure(v.def());stationGL_.sky(layout);if(exterior)stationGL_.hull(layout,at);rectBatch_.begin();
   if(exterior){
    for(int k=1;k<=6;++k){double q=k/7.;auto g=station138::poseAt(674,445,q);bool on=int(std::floor(v.clock*3))%7==k-1||std::abs(q-progress)<.11;for(int dy:{5,11}){rect(jr(g.px-1),jr(g.py+dy),3,1,0x704938ff);rect(jr(g.px),jr(g.py+dy-1),2,1,on?0xffdc91ff:0xc2804eff);}}
    if(std::sin(v.clock*3)>.33)rect(jr(at.x+at.k*32),jr(at.top+(68-v.def().hull[1])*at.k),2,2,0xffe2a8ff);
    auto p=station138::attitude(v,progress);visual_.articulatedImage(p);double vs=station138::mix(std::min(.4,674./1320),at.k*.215,station138::smooth(progress)),bob=v.stage=="hold"?std::sin(v.clock*1.12)*1.3:0;visual_.vessel.draw(rect,at.px-140*vs,at.py+bob-128*vs,vs);
   }
   if(deckAlpha>0){
   if(exterior){rectBatch_.end();stationGL_.sky(layout,deckAlpha);rectBatch_.begin();}presentationAlpha.set(deckAlpha);
   deckGL_.architecture(v,cam,rect);rectBatch_.end();deckGL_.ensure(v.def(),v.cell());deckGL_.draw(layout,cam,deckAlpha);rectBatch_.begin();deckGL_.dynamic(v,cam,rect);
   services140::visit(v,cam,rect);
   if(v.node=="D0"){
    if(v.stage=="berth"||v.stage=="walk"||v.stage=="board"||v.stage=="exit"){
     visual_.dockImage(v);double vs=.7*scale;visual_.vessel.draw(rect,cam.x(v.def().shipX)-140*vs,cam.y(0)-128*vs,vs);
    }else if(exterior){auto d=station138::deckApproach(v.def().shipX,progress);visual_.articulatedImage(station138::attitude(v,progress));double vs=d.scale*scale;visual_.vessel.draw(rect,cam.x(d.x)-140*vs,cam.y(d.y)-128*vs,vs);}
   }
   if(auto near=v.near()){rect(cam.x(near->x)-13,cam.y(4),26,3,0x99e3dbff);text("E / X",cam.x(near->x)-14,cam.y(14),0x99e3dbff);}
   if(v.walk()||(v.stage=="exit"&&v.progress()>.31)||(v.stage=="board"&&v.progress()<.69)){eva::Pose pose;pose.time=v.clock;pose.walk=v.eva.walk;pose.phase=v.eva.phase;pose.direction=v.eva.facing;visual_.evaImage(pose);double es=.7*scale;visual_.actor.draw(rect,cam.x(v.eva.x)-42*es,cam.y(v.eva.y)-73*es,es);}
   deckGL_.dust(v,cam,rect);
   }presentationAlpha.set(1);

  } // Transit, pending arrival and return status are drawn in logical UI below.
  rectBatch_.end();for(int n=0;n<4;++n)glDisable(GL_CLIP_PLANE0+n);
  layout=panel.layout;textRaster=JourneyText(layout.scale,layout.offsetX,layout.offsetY,width_,height_,dw,dh);clip={0,0,960,540};rectBatch_.begin();
  if(panel.route.active||panel.actionSheet()){
   JourneyText consoleText(layout.scale*2,layout.offsetX,layout.offsetY,width_,height_,dw,dh);
   auto cr=[&](double x,double y,double w,double h,uint32_t c){rect(x*2,y*2,w*2,h*2,c);};
   auto ct=[&](const std::string&s,double x,double y,double w,uint32_t c){consoleText.draw(JourneyVisual::codepoints(s),x,y,{x,y,w+1,11},[&](double xx,double yy,double ww,double hh){cr(xx,yy,ww,hh,c);});};
   JourneyConsole::backdrop(panel,cr,ct);if(panel.actionSheet()&&!closing_)JourneyConsole::menu(panel,cr,ct,notice_);
  }
  if(!panel.visible()&&!closing_){
   JourneyText hudText(layout.scale*2,layout.offsetX,layout.offsetY,width_,height_,dw,dh);
   auto hr=[&](double x,double y,double w,double h,uint32_t c){rect(x*2,y*2,w*2,h*2,c);};
   auto ht=[&](const std::string&s,double x,double y,uint32_t c){hudText.draw(JourneyVisual::codepoints(s),x,y,{0,0,480,270},[&](double xx,double yy,double w,double h){hr(xx,yy,w,h,c);});};
   auto audio=audio_.stats();JourneyHUD::draw(j,panel,lamp_.on,audio.muted,audio.available,notice_,hr,ht,&hudMessages_,fps_.label());
   // Preserve confirmed material flyers: their origins are historic world-view
   // coordinates; their new destination is the real bag control, not SACO text.
   const double zoom=960./674.;auto wl=layout.world();
   double tx=(layout.offsetX+932*layout.scale-wl.offsetX)/wl.scale,ty=(layout.offsetY+76*layout.scale-wl.offsetY)/wl.scale;
   materials_.draw(tx,ty,[&](double x,double y,double w,double h,uint32_t c){rect(x*zoom+(wl.offsetX-layout.offsetX)/layout.scale,y*zoom+(wl.offsetY-layout.offsetY)/layout.scale,w*zoom,h*zoom,c);});
  }
  if(!panel.pauseSheet()&&!panel.confirming&&(panel.cargoOpen||panel.tradeOpen||panel.bench.open())){
   clip={0,0,960,540};JourneyText packText(layout.scale*2,layout.offsetX,layout.offsetY,width_,height_,dw,dh);
   auto pr=[&](double x,double y,double w,double h,uint32_t c){rect(x*2,y*2,w*2,h*2,c);};
   auto pt=[&](const std::string&s,double x,double y,double w,uint32_t c){packText.draw(JourneyVisual::codepoints(s),x,y,{x,y,w,11},[&](double xx,double yy,double ww,double hh){pr(xx,yy,ww,hh,c);});};
   if(panel.cargoOpen)JourneyPack::draw(panel,pr,pt);else if(panel.tradeOpen)JourneyTrade::draw(panel,pr,pt);else JourneyBench::draw(panel,pr,pt);
  }
  for(const auto&paint:panel.paint()){clip=paint.rect;if(paint.kind==JourneyPanel::Paint::Kind::Fill)rect(clip.x,clip.y,clip.w,clip.h,paint.rgba);else text(paint.text,clip.x,clip.y,paint.rgba);}
  if(panel.orbitMap.open()||panel.returnBook.open()){
   clip={0,0,960,540};JourneyText navText(layout.scale*2,layout.offsetX,layout.offsetY,width_,height_,dw,dh);
   auto nr=[&](double x,double y,double w,double h,uint32_t c){rect(x*2,y*2,w*2,h*2,c);};
   auto nt=[&](const std::string&s,double x,double y,double w,uint32_t c){navText.draw(JourneyVisual::codepoints(s),x,y,{x,y,w+1,11},[&](double xx,double yy,double ww,double hh){nr(xx,yy,ww,hh,c);});};
   if(panel.orbitMap.open()){orbitSprite_.set(panel.orbitMap.render(j,panel.orbitNotice).r);orbitSprite_.draw(rect,0,0,2);JourneyLocalNav::orbit(panel,nr,nt);}
   else JourneyLocalNav::signalCard(panel,nr,nt);
  }
  if(panel.survey.open&&!panel.confirming){
   clip={0,0,960,540};JourneyText surveyText(layout.scale*2,layout.offsetX,layout.offsetY,width_,height_,dw,dh);
   auto sr=[&](double x,double y,double w,double h,uint32_t c){rect(x*2,y*2,w*2,h*2,c);};
   auto st=[&](const std::string&s,double x,double y,double w,uint32_t c){surveyText.draw(JourneyVisual::codepoints(s),x,y,{x,y,w+1,11},[&](double xx,double yy,double ww,double hh){sr(xx,yy,ww,hh,c);});};
   JourneySurveyPanels::draw(panel,sr,st);
  }
  if(JourneyInteriorData::accepts(panel.modal)&&!panel.confirming){
   clip={0,0,960,540};JourneyText interiorText(layout.scale*2,layout.offsetX,layout.offsetY,width_,height_,dw,dh);
   auto ir=[&](double x,double y,double w,double h,uint32_t c){rect(x*2,y*2,w*2,h*2,c);};
   auto it=[&](const std::string&s,double x,double y,double w,uint32_t c){interiorText.draw(JourneyVisual::codepoints(s),x,y,{x,y,w+1,11},[&](double xx,double yy,double ww,double hh){ir(xx,yy,ww,hh,c);});};
   JourneyInteriorPanels::draw(panel,ir,it);
  }
  if(panel.atlas.open()||panel.modal=="natural-confirm"){
   clip={0,0,960,540};JourneyText navigationText(layout.scale*2,layout.offsetX,layout.offsetY,width_,height_,dw,dh);
   auto nr=[&](double x,double y,double w,double h,uint32_t c){rect(x*2,y*2,w*2,h*2,c);};
   auto nt=[&](const std::string&s,double x,double y,double w,uint32_t c){navigationText.draw(JourneyVisual::codepoints(s),x,y,{x,y,w+1,11},[&](double xx,double yy,double ww,double hh){nr(xx,yy,ww,hh,c);});};
   if(panel.atlas.open()){if(!panel.atlas.remote()){atlasSprite_.set(panel.atlas.render().r);atlasSprite_.draw(rect,0,0,2);}JourneyNavigation::atlas(panel,nr,nt);}
   else JourneyNavigation::natural(panel,nr,nt);
  }
  if(panel.gear.open||panel.library.open){
   clip={0,0,960,540};JourneyText notebookText(layout.scale*2,layout.offsetX,layout.offsetY,width_,height_,dw,dh);
   auto nr=[&](double x,double y,double w,double h,uint32_t c){rect(x*2,y*2,w*2,h*2,c);};
   auto nt=[&](const std::string&s,double x,double y,double w,uint32_t c){notebookText.draw(JourneyVisual::codepoints(s),x,y,{x,y,w,11},[&](double xx,double yy,double ww,double hh){nr(xx,yy,ww,hh,c);});};
   if(panel.gear.open)JourneyNotebooks::draw(panel,JourneyGearBook::work(j),nr,nt);
   else if(j.surfaceActive()){bookSprite_.set(panel.library.render(j.surface().book(),devices_.preferred>=0).r);bookSprite_.draw(rect,0,0,2);JourneyNotebooks::close(nr,nt);}
  }
  if(panel.pauseSheet()||panel.confirming||closing_){
   clip={0,0,960,540};JourneyText pauseText(layout.scale*2,layout.offsetX,layout.offsetY,width_,height_,dw,dh);
   auto pr=[&](double x,double y,double w,double h,uint32_t c){rect(x*2,y*2,w*2,h*2,c);};
   auto pt=[&](const std::string&s,double x,double y,double w,uint32_t c){pauseText.draw(JourneyVisual::codepoints(s),x,y,{x,y,w,9},[&](double xx,double yy,double ww,double hh){pr(xx,yy,ww,hh,c);});};
   if(closing_)JourneyPause::close(closeSelection_,closeReady_,pr,pt,notice_);else JourneyPause::panel(panel,pr,pt,notice_);
  }
  rectBatch_.end();glDisable(GL_BLEND);
 }
};
inline std::string readJourneyNative(const std::string&path){
 std::ifstream f(path,std::ios::binary);if(!f)throw std::runtime_error("Cannot read Native source");
 f.seekg(0,std::ios::end);auto length=f.tellg();if(length<=0||length>16*1024*1024)throw std::runtime_error("Native source size outside host limit");f.seekg(0);
 std::string bytes(size_t(length),'\0');if(!f.read(bytes.data(),length))throw std::runtime_error("Cannot read complete Native source");return bytes;
}
inline int journeyEntry(int argc,char**argv){
 SDL_Window*window=nullptr;SDL_GLContext context=nullptr;int result=0;
 try{
  std::string create,resume,directory,hardwarePath;double probeSeconds=0;int frames=0;bool frameOption=false;JourneyAudio::Options sound;
  for(int i=1;i<argc;++i){std::string a=argv[i];auto value=[&](){if(++i>=argc)throw std::runtime_error("Missing journey option value");return std::string(argv[i]);};
   if(a=="--journey-create")create=value();else if(a=="--journey-resume")resume=value();else if(a=="--journey-dir")directory=value();
   else if(a=="--hardware-report")hardwarePath=value();
   else if(a=="--probe-seconds")probeSeconds=hardware::duration(value());
   else if(a=="--journey-silent")sound.muted=true;
   else if(a=="--journey-no-audio")sound.enabled=false;
   else if(a=="--journey-volume"){auto s=value();size_t used=0;sound.volume=std::stoi(s,&used);if(used!=s.size()||sound.volume<0||sound.volume>100)throw std::runtime_error("Invalid journey volume");}
   else if(a=="--journey-frames"){auto s=value();size_t used=0;frames=std::stoi(s,&used);if(used!=s.size()||frames<1||frames>10000)throw std::runtime_error("Invalid journey frame limit");frameOption=true;}
   else throw std::runtime_error("Unknown journey option: "+a);
  }
  if((create.empty()==resume.empty())||(!resume.empty()&&!directory.empty())||(!create.empty()&&directory.empty()))throw std::runtime_error("Use --journey-create Native --journey-dir EXISTING_DIR OR --journey-resume EXISTING_DIR");
  if(!hardwarePath.empty())hardware::Report::destination(hardwarePath);
  if(probeSeconds>0&&(hardwarePath.empty()||frameOption||!create.empty()))throw std::runtime_error("Journey wall-clock probe requires --journey-resume and --hardware-report, without --journey-frames/create");
  // Validate data/create-only before device setup. Opening a saved record never
  // falls back to Native, and no new profile/slot migrates implicitly.
  auto scene=create.empty()?JourneyScene::resume(resume):JourneyScene::create(directory,readJourneyNative(create));
  if(SDL_Init(SDL_INIT_VIDEO|SDL_INIT_GAMECONTROLLER))throw std::runtime_error(SDL_GetError());
  SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION,1);SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION,4);SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER,1);SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE,0);
  window=SDL_CreateWindow(VY_BUILD_TITLE " / Expedicion",SDL_WINDOWPOS_CENTERED,SDL_WINDOWPOS_CENTERED,960,540,SDL_WINDOW_OPENGL|SDL_WINDOW_RESIZABLE|SDL_WINDOW_ALLOW_HIGHDPI);
  if(!window)throw std::runtime_error(SDL_GetError());SDL_SetWindowMinimumSize(window,320,180);context=SDL_GL_CreateContext(window);if(!context)throw std::runtime_error(SDL_GetError());SDL_GL_SetSwapInterval(1);
  {
   auto levels=JourneyAudio::settingsLevels();JourneyHost host(window,std::move(scene),sound,levels);Uint64 before=SDL_GetPerformanceCounter();int rendered=0;
   std::optional<hardware::Report> report;
   if(!hardwarePath.empty())report.emplace(window,"journey_host",frameOption?"deterministic_frame_budget":probeSeconds>0?"render_only_wall_clock_probe":"interactive");
   while(!host.quitting()){
    double updateBegin=report?report->elapsed():0;
    host.pump();auto now=SDL_GetPerformanceCounter();double dt=double(now-before)/SDL_GetPerformanceFrequency();before=now;
    // QA frame-budget is deliberately render-only: no hidden unsaved simulation
    // on a forced exit. Interactive simulation uses bounded dt, never catch-up.
    if(!frameOption&&probeSeconds==0&&dt>0)host.frame(std::min(dt,.05));
    double drawBegin=report?report->elapsed():0;host.draw();
    if(glGetError()!=GL_NO_ERROR)throw std::runtime_error("Journey OpenGL error");
    double drawEnd=report?report->elapsed():0;SDL_GL_SwapWindow(window);
    if(!frameOption)host.presented(double(SDL_GetPerformanceCounter())/double(SDL_GetPerformanceFrequency()));
    if(report)report->frame(drawBegin-updateBegin,drawEnd-drawBegin,report->elapsed()-drawEnd);
    if((frameOption&&++rendered>=frames)||(probeSeconds>0&&report->elapsed()>=probeSeconds))break;SDL_Delay(1);
   }
   if(report){exportNewFile(hardwarePath,report->json(window));std::cout<<"HARDWARE_REPORT_WRITTEN=1\n";}
  }
 }catch(const std::exception&e){std::cerr<<"JOURNEY_HOST_ERROR "<<e.what()<<'\n';result=1;}
 if(context)SDL_GL_DeleteContext(context);if(window)SDL_DestroyWindow(window);SDL_Quit();return result;
}
} // namespace vy::expedition

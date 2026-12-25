#pragma once
#include <cctype>
#include "journey_text.hpp"
#include "journey_diagnostics.hpp"
#include "journey_world_target_gl.hpp"
#include "journey_hud.hpp"
#include "journey_pack.hpp"
#include "journey_pause.hpp"
#include "pause202.hpp"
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
#include "drill_beam.hpp"
#include "cave_relief_session.hpp" //276 relieve de cueva en expedición (ítem 4)
#include "journey_room_art.hpp"
#include "journey_habitat_art.hpp"
#include "hardware_report.hpp"
#include "journey_rect_batch_gl.hpp"
#include "journey_rect_alpha.hpp"
#include "save_exchange.hpp"
#include "build_identity.hpp"
#include "dev_banco.hpp"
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
#include "drill.hpp"
#include "journey_clouds_gl.hpp"
#include "journey_panorama_gl.hpp"
#include "journey_harvest_gl.hpp"
#include "journey_material_fx.hpp"
#include "journey_audio.hpp"
#include "journey_autosave.hpp"
#include "return_ui.hpp"
#include <SDL2/SDL_opengl.h>
#include <fstream>
#include <iostream>
#include "gl_frame_check.hpp"
namespace vy::expedition {
//082 Opt-in technical scene. Same owner/record as079; no mutable world adapter.
// Caller owns SDL lifetime/window/context. Devices close BEFORE SDL_Quit.
class JourneyHost {
 std::unique_ptr<JourneyScene>scene_;
 SDL_Window*window_;
 pc::Devices devices_;
 JourneyRectBatchGL rectBatch_;
 JourneyDiagnostics diagnostics_;
 JourneyVisual visual_;JourneyVisual::Sprite bookSprite_,gearSprite_,atlasSprite_,orbitSprite_,signalSprite_,suitSprite_,quarrySprite_;std::array<int,3>quarryKey_{{-1,-1,-1}};uint64_t suitFlames_=0;
 relief::Session relief_;uint32_t reliefSeed_=0;int reliefCols_=-1,reliefRows_=-1;bool reliefAllow_=false,reliefBuilt_=false,reliefAtlasTried_=false;std::vector<uint8_t>reliefAtlas_;std::map<int,JourneyVisual::Sprite>reliefCells_; //276 relieve (ítem 4): Field+atlas CPU, sprites por slot
 JourneyHarvestFX harvest_;JourneyHarvestGL harvestGL_;JourneyMaterialFX materials_;
 JourneyCloudsGL clouds_;JourneyPanoramaGL panoramaGl_;JourneySky sky_;JourneySolarLight solar_;JourneyBackground background_;JourneyTerrainGL terrain_;JourneyLightingGL lighting_;JourneySurfaceFXGL surfaceFX_;JourneyLamp lamp_;bool lampGesture_=false;int visualQuality_=1;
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
 JourneyRenderSettings renderSettings212_;JourneyAdaptive adaptive212_;JourneyWorldTargetGL worldTarget212_;double drawWork212_=-1;
 void renderPreferences212(){adaptive212_.reset(renderSettings212_.percent);worldTarget212_.retry();try{renderSettings212_.save(userDir(true)/"render-presentation.txt");pauseUI_.status.clear();}catch(const std::exception&e){pauseUI_.status="Aplicado; no se guardo render";setNotice(e.what(),false);}}
 JourneyGraphics graphics210_;
 void preferences210(){try{graphics210_.save(userDir(true)/"graphics-effects.txt");pauseUI_.status.clear();}catch(const std::exception&e){pauseUI_.status="Aplicado; no se guardaron efectos";setNotice(e.what(),false);}}
 Pause202 pauseUI_;Config settings202_;Radar202 radar202_;bool wasPause202_=false;std::string slotRoot202_,autoToken202_;bool autoUsable202_=true,legacy202_=false;
 //238 warp destination cache: galaxy/system generation runs once per leg, not per frame.
 std::string warpDestKey_,warpDestName_;std::optional<catalog::Celestial> warpDest_;
 static std::string slotsRoot202(){const char*x=std::getenv("XDG_DATA_HOME"),*h=std::getenv("HOME");if((!x||!*x)&&(!h||!*h))throw std::runtime_error("HOME/XDG no configurado");auto root=x&&*x?std::filesystem::path(x):std::filesystem::path(h)/".local/share";std::filesystem::create_directories(root);return (root/"voyager-native-game-slots").string();}
 void preferences202(){try{saveConfig(settings202_);std::ofstream out(userDir(true)/"pause-preferences.txt");out<<radar202_.enabled<<' '<<audio_.stats().muted<<'\n';if(!out)throw std::runtime_error("No se guardaron preferencias");}catch(const std::exception&e){pauseUI_.status="Aplicado; no se guardaron preferencias";setNotice(e.what(),false);}}
 void adopt202(const std::string&path,const std::string&expected){
  auto next=JourneyScene::resume(path);if(JourneyArchive::encode(next->controller().journey())!=expected)throw std::runtime_error("La ranura cambio; vuelve a seleccionarla");next->resize(width_,height_);next->worldZoom(settings202_.zoom);next->focus(scene_->controller().view().focused);next->pause(true);
  audio_.silence();scene_.swap(next);hudMessages_.clear();seleneMessages_={};beaconMessages_={};harvest_.clear();materials_.clear();workRig_.fence();skyAltitude_={};autosave_={};autosaveSuspend_=true;pauseUI_.root();audio_.sync(*scene_);syncSkyAltitude();
 }
 void slots202(bool save,bool legacy=false){legacy202_=legacy;slotRoot202_=legacy?(std::filesystem::path(slotsRoot202()).parent_path()/"voyager-native-expeditions").string():slotsRoot202();JourneySlots bank(slotRoot202_);pauseUI_.slots=bank.scan();pauseUI_.page=legacy?Pause202::Page::LegacyLoad:save?Pause202::Page::Save:Pause202::Page::Load;pauseUI_.selected=0;pauseUI_.status.clear();pauseUI_.ready=false;}
 void saveSlot202(){JourneySlots bank(slotRoot202_);auto raw=JourneyArchive::encode(scene_->controller().journey());auto result=bank.saveSnapshot(pauseUI_.target,raw,pauseUI_.expected);if(!result.published||!result.durable){pauseUI_.status="Guardado sin confirmar; revisar y volver a abrir";pauseUI_.expected.clear();setNotice(result.message,false);slots202(true);pauseUI_.status="Publicacion incierta: no repetir sin revisar";return;}adopt202(bank.boundPath(pauseUI_.target),raw);setNotice("Partida guardada en ranura",false);}
 void pauseAction202(size_t choice,int adjust=0){
  using Page=Pause202::Page;auto page=pauseUI_.page;
  try{
   if(page==Page::Root){switch(choice){case 0:scene_->pause(false);pauseUI_.root();break;case 1:slots202(true);break;case 2:slots202(false);break;case 3:pauseUI_.page=Page::Settings;pauseUI_.selected=0;break;case 4:radar202_.toggle();preferences202();break;case 5:requestQuit();break;}return;}
   if(page==Page::Experimental){if(choice==0){scene_->experimental();pauseUI_.root();}else if(choice==1)slots202(false,true);else{pauseUI_.page=Page::Settings;pauseUI_.selected=2;}return;}
   if(page==Page::Settings){if(choice==3)pauseUI_.root();else if(choice==2){pauseUI_.page=Page::Experimental;pauseUI_.selected=0;}else{pauseUI_.page=choice==0?Page::Audio:Page::Graphics;pauseUI_.selected=0;}return;}
   if(page==Page::Audio){if(choice==11){pauseUI_.page=Page::Settings;pauseUI_.selected=0;return;}if(choice==0){if(!audio_.toggleMute())audio_.switchOn();}else if(choice==10){settings202_.levels=mixDefaults;audio_.levels202(settings202_.levels);}else{auto&v=settings202_.levels.at(choice-1);v=std::clamp(v+(adjust?adjust:1)*5,0,100);audio_.levels202(settings202_.levels);}preferences202();return;}
   if(page==Page::Rendering){if(choice==6){pauseUI_.page=Page::Graphics;pauseUI_.selected=5;return;}if(choice==0)renderSettings212_.adjust(adjust?adjust:1);else if(choice==1)renderSettings212_.adaptive=!renderSettings212_.adaptive;else if(choice==4)renderSettings212_={};else if(choice==5){worldTarget212_.retry();return;}else return;renderPreferences212();return;}
   if(page==Page::Effects){if(choice==10){pauseUI_.page=Page::Graphics;pauseUI_.selected=4;return;}if(choice==9)graphics210_.reset();else graphics210_.adjust(choice,adjust?adjust:1,visualQuality_);preferences210();return;}
   if(page==Page::Graphics){int dir=adjust?adjust:1;if(choice==5){pauseUI_.page=Page::Rendering;pauseUI_.selected=0;return;}if(choice==4){pauseUI_.page=Page::Effects;pauseUI_.selected=0;return;}if(choice==3){pauseUI_.page=Page::Settings;pauseUI_.selected=1;return;}if(choice==0){settings202_.quality=(settings202_.quality+dir+6)%6;visualQuality_=settings202_.quality;graphics210_.reset();preferences210();}if(choice==1){settings202_.zoom=std::clamp(settings202_.zoom+5*dir,75,180);scene_->worldZoom(settings202_.zoom);}if(choice==2)settings202_.fps=nextFrameLimit(settings202_.fps,dir);preferences202();return;}
   if(page==Page::Save||page==Page::Load||page==Page::LegacyLoad){if(choice==(page==Page::LegacyLoad?6:page==Page::Save?3:4)){pauseUI_.root();return;}auto status=pauseUI_.slots.at(choice).status;if(status==JourneySlots::Status::Invalid||(page!=Page::Save&&status!=JourneySlots::Status::Valid))return;JourneySlots bank(slotRoot202_);pauseUI_.target=int(choice);pauseUI_.expected=status==JourneySlots::Status::Valid?bank.snapshot(int(choice)):std::string{};if(page==Page::Save&&status==JourneySlots::Status::Empty){saveSlot202();return;}pauseUI_.page=page==Page::Save?Page::Overwrite:Page::LoadConfirm;pauseUI_.selected=0;return;}
   if(page==Page::Overwrite||page==Page::LoadConfirm){if(choice==0){slots202(page==Page::Overwrite,legacy202_);return;}if(page==Page::Overwrite)saveSlot202();else{JourneySlots bank(slotRoot202_);if(bank.snapshot(pauseUI_.target)!=pauseUI_.expected)throw std::runtime_error("La ranura cambio; selecciona de nuevo");if(pauseUI_.target==3||legacy202_){JourneySlots normal(slotsRoot202());auto path=normal.workspace(pauseUI_.expected);adopt202(path,pauseUI_.expected);}else adopt202(bank.boundPath(pauseUI_.target),pauseUI_.expected);setNotice("Partida cargada de ranura",false);}return;}
  }catch(const std::exception&e){setNotice(std::string("PAUSA: ")+e.what(),false);pauseUI_.status="No completado: revisa la terminal y vuelve a seleccionar";if(page==Page::Overwrite||page==Page::LoadConfirm){pauseUI_.page=Page::Root;pauseUI_.selected=0;pauseUI_.expected.clear();}}
 }
 void pauseFrame202(double dt,const JourneyScene::Keys&k,const JourneyScene::Pointer&mouse,const pc::Snapshot&pad){
  if(!scene_->controller().view().focused){pauseUI_.ready=false;return;}
  if(pad.device!=pauseUI_.device){pauseUI_.device=pad.device;pauseUI_.ready=false;}
  if(!pauseUI_.ready){if(neutral(k,mouse,pad)){JourneyScene::Frame f;f.stamp=scene_->panel().stamp;f.dt=dt;f.pad=pad;scene_->tick(f);pauseUI_.ready=!scene_->panel().releaseRequired;}return;}
  bool back=k.pause||pad.buttons[1]||pad.buttons[9];if(back){if(pauseUI_.page==Pause202::Page::Root){scene_->pause(false);pauseUI_.root();}else if(pauseUI_.page==Pause202::Page::Rendering){pauseUI_.page=Pause202::Page::Graphics;pauseUI_.selected=5;}else if(pauseUI_.page==Pause202::Page::Effects){pauseUI_.page=Pause202::Page::Graphics;pauseUI_.selected=4;}else if(pauseUI_.page==Pause202::Page::Audio||pauseUI_.page==Pause202::Page::Graphics){pauseUI_.page=Pause202::Page::Settings;pauseUI_.selected=0;}else if(pauseUI_.page==Pause202::Page::Experimental){pauseUI_.page=Pause202::Page::Settings;pauseUI_.selected=2;}else pauseUI_.root();pauseUI_.ready=false;return;}
  auto rows=pauseUI_.rows(settings202_,audio_.stats().muted,radar202_.enabled,&graphics210_,&renderSettings212_,&worldTarget212_.info());
  int nav=(k.down||pad.buttons[13]||pad.axes[1]>.55?1:0)-(k.up||pad.buttons[12]||pad.axes[1]<-.55?1:0);
  if(nav||mouse.wheel){int count=int(rows.size());pauseUI_.selected=size_t((int(pauseUI_.selected)+nav-std::clamp(mouse.wheel,-1,1)+count)%count);pauseUI_.ready=false;return;}
  int adjust=(k.right||pad.buttons[15]||pad.axes[0]>.55?1:0)-(k.left||pad.buttons[14]||pad.axes[0]<-.55?1:0);
  if(adjust&&(pauseUI_.page==Pause202::Page::Audio||pauseUI_.page==Pause202::Page::Graphics||pauseUI_.page==Pause202::Page::Effects||pauseUI_.page==Pause202::Page::Rendering)){pauseAction202(pauseUI_.selected,adjust);pauseUI_.ready=false;return;}
  if(mouse.present&&mouse.left){auto pt=scene_->panel().layout.point(mouse.x,mouse.y);if(pt){size_t first=pauseUI_.selected/8*8,last=std::min(rows.size(),first+8);for(size_t i=first;i<last;++i){auto r=pauseUI_.hitRow(rows.size(),i);if(JourneyPanel::Rect{r.x*2,r.y*2,r.w*2,r.h*2}.contains(pt->first,pt->second)){pauseUI_.selected=i;if(rows[i].enabled)pauseAction202(i);break;}}}pauseUI_.ready=false;return;}
  if(k.enter||k.primary||pad.buttons[0]){if(rows.at(pauseUI_.selected).enabled)pauseAction202(pauseUI_.selected);pauseUI_.ready=false;}
 }

 std::string notice_;JourneyHUDMessages hudMessages_;selene201::Receiver seleneMessages_;
 beacon199::Receiver beaconMessages_;
 void setNotice(std::string value,bool toast=true){
  if(value.size()>512)value.resize(512);notice_=std::move(value);
  if(!notice_.empty())std::cout<<"VOYAGER "<<notice_<<'\n'; //202 Native diagnostics belong to Linux terminal.
  (void)toast; // Optional display cannot invalidate a successful command.
 }
 static bool key(const std::array<bool,SDL_NUM_SCANCODES>&k,SDL_Scancode a,SDL_Scancode b){return k[a]||k[b];}
 JourneyScene::Keys semantic()const{
  JourneyScene::Keys k;
  k.left=key(keys_,SDL_SCANCODE_A,SDL_SCANCODE_LEFT);k.right=key(keys_,SDL_SCANCODE_D,SDL_SCANCODE_RIGHT);
  k.up=key(keys_,SDL_SCANCODE_W,SDL_SCANCODE_UP);k.down=key(keys_,SDL_SCANCODE_S,SDL_SCANCODE_DOWN);
  k.actions=keys_[SDL_SCANCODE_F];k.pack=keys_[SDL_SCANCODE_I];k.tool=keys_[SDL_SCANCODE_C];k.toggle=keys_[SDL_SCANCODE_Q];k.primary=keys_[SDL_SCANCODE_SPACE];k.context=keys_[SDL_SCANCODE_E];k.enter=keys_[SDL_SCANCODE_RETURN];
  k.one=keys_[SDL_SCANCODE_1];k.two=keys_[SDL_SCANCODE_2];k.three=keys_[SDL_SCANCODE_3];k.four=keys_[SDL_SCANCODE_4];k.book=keys_[SDL_SCANCODE_K];k.map=keys_[SDL_SCANCODE_M];k.tab=keys_[SDL_SCANCODE_TAB];k.pause=keys_[SDL_SCANCODE_ESCAPE]||keys_[SDL_SCANCODE_P];k.save=keys_[SDL_SCANCODE_F5]; //286 four: retirarse tras ganar la fase
  if(scene_->controller().journey().modal()=="name"){
   k.left=keys_[SDL_SCANCODE_LEFT];k.right=keys_[SDL_SCANCODE_RIGHT];k.up=keys_[SDL_SCANCODE_UP];k.down=keys_[SDL_SCANCODE_DOWN];k.context=k.primary=k.tool=k.toggle=k.book=k.pack=k.actions=k.one=k.two=k.three=k.four=false;k.erase=keys_[SDL_SCANCODE_BACKSPACE]||keys_[SDL_SCANCODE_DELETE];
  }return k;
 }
 static bool neutral(const JourneyScene::Keys&k,const JourneyScene::Pointer&m,const pc::Snapshot&p){
  if(k.erase||k.one||k.two||k.three||k.four||k.left||k.right||k.up||k.down||k.primary||k.context||k.enter||k.tab||k.pause||k.save||k.tool||k.toggle||k.book||k.pack||k.actions||m.left||m.right||m.wheel)return false;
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
  //285 Aviso de la visita F0 (botín recogido / zona despejada): se consume aquí.
  if(o.result.code==JourneyController::Code::Applied&&scene_->controller().journey().phase()==Journey::Phase::Station&&scene_->controller().journey().station().fortress()){auto t=scene_->controller().journey().station().fortToast();if(!t.empty())try{setNotice(t,false);hudMessages_.push(notice_,0xffcd80ff,3.2);}catch(const std::bad_alloc&){hudMessages_.clear();}}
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
  if(!autoUsable202_){autosave_.inhibit();setNotice("Autoguardado no disponible: registro incompatible; no se sustituye",false);return;}
  try{JourneySlots bank(slotsRoot202());auto raw=JourneyArchive::encode(scene_->controller().journey());auto result=bank.saveSnapshot(3,raw,autoToken202_);if(result.published)autoToken202_=raw;if(result.published&&result.durable){autosave_.confirmed();setNotice("Autoguardado independiente confirmado",false);}else{autosave_.inhibit();setNotice("Autoguardado publicado sin durabilidad confirmada; revisar terminal",false);}}
  catch(const std::exception&e){autosave_.inhibit();setNotice(std::string("Autoguardado detenido: ")+e.what(),false);}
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
  renderSettings212_=JourneyRenderSettings::load(userDir(true)/"render-presentation.txt");adaptive212_.reset(renderSettings212_.percent);
  graphics210_=JourneyGraphics::load(userDir(true)/"graphics-effects.txt");
  settings202_=loadConfig(userDir(true)/"settings.txt");settings202_.quality=visualQuality_;settings202_.levels=levels;std::ifstream pref(userDir(true)/"pause-preferences.txt");int r=1,m=-1;if(pref>>r>>m){radar202_.enabled=r!=0;options.muted=m!=0;}scene_->worldZoom(settings202_.zoom);
  {slotRoot202_=slotsRoot202();JourneySlots bank(slotRoot202_);auto status=bank.scan()[3].status;if(status==JourneySlots::Status::Valid){autoToken202_=bank.snapshot(3);std::error_code sameError;if(std::filesystem::equivalent(scene_->sourceDirectory202(),bank.boundPath(3),sameError)&&!sameError){auto copy=bank.workspace(autoToken202_);scene_=JourneyScene::resume(copy);scene_->worldZoom(settings202_.zoom);}}else if(status==JourneySlots::Status::Invalid)autoUsable202_=false;}
  SDL_StopTextInput();SDL_GetWindowSize(window_,&width_,&height_);scene_->resize(width_,height_);scene_->focus((SDL_GetWindowFlags(window_)&SDL_WINDOW_INPUT_FOCUS)!=0);devices_.init();audio_.init(options,levels);audio_.sync(*scene_);syncSkyAltitude();
 }
 JourneyHost(const JourneyHost&)=delete;JourneyHost&operator=(const JourneyHost&)=delete;
 //254 Dev banco: aviso de entrada (HUD + terminal); sólo lo llama el host tras
 //conceder mejoras al crear/cargar.
 void benchToast(const std::string&text){setNotice(text,false);try{hudMessages_.push(text,0xffcd80ff,4.2);}catch(const std::bad_alloc&){hudMessages_.clear();}}
 //276 relieve de expedición: (re)construye el Field cuando cambia el mundo
 //(semilla/dimensiones/flag); el atlas se carga una sola vez y las celdas se
 //recortan perezosamente por slot. Todo fallo degrada a «sin relieve» sin
 //derribar el host (el clásico, en cambio, aborta la carga si falta el atlas).
 void ensureRelief276(const GroundSurfaceView&v,const World&w){
  bool allow=v.reliefEnabled();
  if(reliefBuilt_&&reliefAllow_==allow&&reliefSeed_==w.seed&&reliefCols_==w.cols&&reliefRows_==w.rows)return;
  reliefBuilt_=true;reliefAllow_=allow;reliefSeed_=w.seed;reliefCols_=w.cols;reliefRows_=w.rows;
  reliefCells_.clear();
  try{relief_.build(w,v.crust(),v.vegetation().nativeBiomes,allow);}
  catch(...){relief_.field.enabled=false;std::cerr<<"RELIEF276 build failed; cave relief disabled in expedition\n";}
 }
 JourneyVisual::Sprite&reliefCell276(int slot){
  auto it=reliefCells_.find(slot);
  if(it!=reliefCells_.end())return it->second;
  JourneyVisual::Sprite spr;
  if(!reliefAtlasTried_){
   reliefAtlasTried_=true;
   try{
    if(char*base=SDL_GetBasePath()){auto path=std::filesystem::path(base)/"../assets"/"relief.rgba.gz";SDL_free(base);reliefAtlas_=relief::readAtlas(path);}
   }catch(...){reliefAtlas_.clear();std::cerr<<"RELIEF276 atlas unavailable; cave relief disabled in expedition\n";}
  }
  if(reliefAtlas_.size()==size_t(512)*512*4&&slot>=0&&slot<1024){
   Raster cell(16,16);int sx=(slot%32)*16,sy=(slot/32)*16;
   for(int j=0;j<16;++j)for(int i=0;i<16;++i){size_t d=(size_t(j)*16+i)*4,s=(size_t(sy+j)*512+(sx+i))*4;for(int k=0;k<4;++k)cell.data[d+k]=reliefAtlas_[s+k];}
   spr.set(std::move(cell));
  }
  return reliefCells_.emplace(slot,std::move(spr)).first->second;
 }
 const JourneyScene&scene()const{return *scene_;}
 JourneyDiagnostics&diagnostics208(){return diagnostics_;}
 const JourneyDiagnostics&diagnostics208()const{return diagnostics_;}
 struct RenderStats193{uint64_t batches,quads;};
 RenderStats193 renderStats193()const{return {rectBatch_.draws,rectBatch_.quads};}
 JourneyCloudsGL::Stats cloudStats()const{return clouds_.stats();}
 JourneyBackground::Stats backgroundStats()const{return background_.stats();}
 JourneyPanoramaGL::Stats panoramaGlStats()const{return panoramaGl_.stats();}
 JourneyTerrain::Stats terrainStats()const{return terrain_.cacheStats();}
 JourneyTerrainGL::Stats terrainGLStats()const{return terrain_.stats();}
 struct SuitStats{uint64_t revisions,flames,scaledCalls,handBuilds,tintPixels,windowCells;};
 JourneySuitArt::Stats suitArtStats_{};
 SuitStats suitStats()const{return {suitSprite_.revisions,suitFlames_,suitArtStats_.scaledCalls,suitArtStats_.handBuilds,suitArtStats_.tintPixels,suitArtStats_.windowCells};}
 struct ShipStats{uint64_t articulatedBuilds,articulatedHits,shipImageBuilds,shipImageHits,evaBuilds,evaHits,renders,rotations,tiltZeroMoves;};
 ShipStats shipStats()const{const auto&v=visual_;return {v.articulatedBuilds,v.articulatedHits,v.shipImageBuilds,v.shipImageHits,v.evaBuilds,v.evaHits,v.artStats.renders,v.artStats.rotations,v.artStats.tiltZeroMoves};}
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
 size_t hudMessageCount202()const{return hudMessages_.count;}
 const Pause202&pauseDesk202()const{return pauseUI_;}
 const JourneyRenderSettings&renderSettings212()const{return renderSettings212_;}
 const JourneyRenderInfo&renderInfo212()const{return worldTarget212_.info();}
 JourneyWorldTargetGL::Stats renderTargetStats212()const{return worldTarget212_.stats();}
 const JourneyAdaptive&adaptiveStats212()const{return adaptive212_;}
 const JourneyGraphics&graphics210()const{return graphics210_;}
 const Config&settings202()const{return settings202_;}
 const Radar202&radar202()const{return radar202_;}
 int fpsLimit202()const{return settings202_.fps;}
 void toggleAudioMute(){audio_.toggleMute();}
 ~JourneyHost(){if(textActive_)SDL_StopTextInput();audio_.silence();}
 // Called by the presentation loop, not draw()/frame(): QA and simulation
 // never fabricate FPS from forced frame budgets or bounded physics dt.
 void presented(double seconds,double swapMs=-1,bool allowAdaptive=true){
  auto state=scene_->controller().view();if(state.focused)fps_.presented(seconds);else fps_.reset();
  if(renderSettings212_.adaptive&&swapMs>=0&&drawWork212_>=0){bool eligible=allowAdaptive&&state.focused&&!state.paused&&!closing_&&!scene_->panel().visible();adaptive212_.observe(std::min(10000.,drawWork212_+swapMs),settings202_.fps,eligible,renderSettings212_.percent);}
  drawWork212_=-1;
 }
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
   textInput_.clear();pauseUI_.ready=false;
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
  auto updateMeasurement208=diagnostics_.measure(JourneyDiagnostics::Update);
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
  bool mute=false; // M belongs to original star map, mute remains in Audio / HUD.
  if(mute&&!muteHeld_&&panel.state.focused&&!panel.releaseRequired)audio_.toggleMute();muteHeld_=mute;
  if(!closing_&&panel.state.focused){auto pt=mouse.present?panel.layout.point(mouse.x,mouse.y):std::optional<std::pair<double,double>>{};
   if(!panel.visible()&&!audioGesture_&&mouse.left&&pt&&JourneyPanel::hudAudio().contains(pt->first,pt->second)){audioGesture_=true;{bool wasMuted=audio_.toggleMute();if(!wasMuted)audio_.switchOn();}scene_->focus(panel.state.focused);}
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
  if(panel.state.paused){if(!wasPause202_){pauseUI_.root();wasPause202_=true;}pauseFrame202(dt,k,mouse,pad);audio_.sync(*scene_,closing_);return;}wasPause202_=false;
  const bool pausedBefore=scene_->controller().view().paused;
  JourneyScene::Frame f;f.stamp=scene_->panel().stamp;f.dt=dt;f.keys=k;f.mouse=mouse;f.pad=pad;f.text=std::move(textInput_);textInput_.clear();message(scene_->tick(f),dt);syncText();
  {const auto&j=scene_->controller().journey();bool read=false;int state=-1;if(!scene_->panel().visible()&&(j.phase()==Journey::Phase::Flight||j.phase()==Journey::Phase::Return)){const auto&f=j.phase()==Journey::Phase::Flight?j.flight():j.returning().trajectory();radar202_.update(j.surfaceActive()?j.surface().world():f.world(),f.ship(),dt);read=radar202_.reading.has_value();state=read?radar202_.reading->state:-1;}else radar202_.reset();audio_.riskObservation(read,state,dt);}
  stepWorkRig(dt);
  automaticSave(dt,neutral(k,mouse,pad),!pausedBefore&&scene_->controller().view().paused);
 }
 // Fixed-function GL1.4 view in logical960x540. Rectangles/bitmap spans are a
 // technical visualization of the actual model, NOT original-art/render parity.
 void draw(){
  auto renderMeasurement208=diagnostics_.measure(JourneyDiagnostics::Render);
  std::optional<std::chrono::steady_clock::time_point> drawBegin212;drawWork212_=-1;if(renderSettings212_.adaptive)drawBegin212=std::chrono::steady_clock::now();
  bool measuredVegetation208=false;
  suitFlames_=0;
  int dw=0,dh=0;SDL_GL_GetDrawableSize(window_,&dw,&dh);if(dw<=0||dh<=0)return;
  const int nativeDW212=dw,nativeDH212=dh;int scale212=renderSettings212_.adaptive?adaptive212_.percent():renderSettings212_.percent;
  auto worldPass212=worldTarget212_.begin(dw,dh,scale212);bool scaled212=worldTarget212_.stats().active;dw=worldTarget212_.info().width;dh=worldTarget212_.info().height;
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
  const bool warpPhase=j.phase()==Journey::Phase::Transit||j.phase()==Journey::Phase::Arrival;
  if(warpPhase){
   clip={0,0,960,540};rect(0,0,960,540,0x04050cff);
   const auto passage=j.passage();const double u=std::clamp(passage.duration>0?passage.elapsed/passage.duration:1.,0.,1.);
   auto hash=[](int i,uint32_t salt){uint32_t x=salt+uint32_t(i)*2654435761u;x^=x>>16;x*=2246822519u;x^=x>>13;return x;};
   for(int i=0;i<90;++i){const uint32_t h=hash(i,0x9e3779b9u);const double x=double(h%960),y=double((hash(i,0x85ebca6bu))%470),v=.32+.68*double(hash(i,0xc2b2ae35u)%1000)/1000.;int len=int(2+v*78.*std::sin(u*3.141592653589793));uint8_t a=uint8_t(90+v*165);rect(x,y,len,1,(uint32_t(0xc8)<<24)|(uint32_t(0xdc)<<16)|(uint32_t(0xff)<<8)|a);}
   const std::string warpKey=(j.naturalPassage()?std::string("nat "):std::string("leg "))+passage.from+">"+passage.to;
   if(warpDestKey_!=warpKey){warpDestKey_=warpKey;warpDestName_=passage.to;warpDest_.reset();try{auto origins=j.surfaceOrigins();if(j.naturalPassage()&&!origins.empty()){auto o=origins.back();auto system=catalog::originSystem(o.systemSeed,o.stellar);if(const auto*b=system.find(o.body)){warpDest_=*b;warpDestName_=b->name;}}}catch(...){}}
   const std::string&name=warpDestName_;const std::optional<catalog::Celestial>&dest=warpDest_;
   if(u>.45){const double k=(u-.45)/.55;const int r=int(3+k*k*82);const double cx=480,cy=214;const RGB c=dest?startup::rgb(dest->tint.c_str()):RGB{110,150,175};uint32_t col=(uint32_t(c.r)<<24)|(uint32_t(c.g)<<16)|(uint32_t(c.b)<<8)|0xff;for(int y=-r;y<=r;++y){const double f=double(y)/double(std::max(1,r));const int span=int(r*std::sqrt(std::max(0.,1.-f*f)));rect(cx-span,cy+y,2*span+1,1,col);if(std::abs(y)<r/3)rect(cx-span,cy+y,2*span+1,1,(col&0xffffff00u)|uint32_t(0xdd));}}
   const double shipX=240+211.2*u,shipY=354;rect(shipX-58,shipY-8,116,16,0x536270ff);rect(shipX+42,shipY-5,34,10,0xa9c1d0ff);rect(shipX-78,shipY-5,26,10,0x78e7ea88);rect(shipX-58,shipY-12,64,4,0x78e7ea66);if(u<1.){int flick=8+int(hash(int(std::floor(u*1000.)),0x27d4eb2fu)%18);rect(shipX-58-flick-10,shipY-3,flick+10,6,0xffcf6bff);rect(shipX-58-flick,shipY-1,flick,3,0xfff2b0ff);}
   const std::string caption=std::string(u>=1?"LLEGADA A ":"VIAJE A ")+name;const double tw=caption.size()*4.;text(caption,std::max(8.,480-tw),22,0xf4cf82ff);rect(330,501,300,5,0x294b65ff);rect(330,501,300*u,5,0x64d8b5ff);
   //250 Representación del sorteo en el warp: panel miniatura del asalto en curso
   // (solo lectura de legAir(); el modelo no se toca desde la escena).
   if(const vy::sortie::Sortie*sortie=j.legAir();sortie&&!sortie->sim){
    if(sortie->phase=="alert"&&std::fmod(j.passage().elapsed,.5)<.25){rect(0,0,960,2,0xffb84dff);rect(0,538,960,2,0xffb84dff);}
    const int px=742,py=30,pw=182,ph=96;
    rect(px-3,py-3,pw+6,ph+6,0x060d14e0);rect(px-3,py-3,pw+6,1,0x3a5a74ff);rect(px-3,py+ph+2,pw+6,1,0x3a5a74ff);rect(px-3,py-3,1,ph+6,0x3a5a74ff);rect(px+pw+2,py-3,1,ph+6,0x3a5a74ff);
    std::string phaseName=sortie->phase;for(auto&ch:phaseName)ch=(char)std::toupper((unsigned char)ch);
    const uint32_t phaseInk=sortie->phase=="fly"?0xff8f7eff:sortie->phase=="hold"||sortie->phase=="result"||sortie->phase=="boarding"?0xffd27dff:0x97f4d5ff;
    text("ASALTO AC-01",double(px+6),double(py+4),0x64d8b5ff);text(phaseName,double(px+6),double(py+15),phaseInk);
    const int goal=vy::sortie::goalOf(*sortie);
    for(int i=0;i<goal;++i){const int gx=px+6+i*13;if(i<sortie->down)rect(gx,py+27,10,5,0x8fffc0ff);else{rect(gx,py+27,10,1,0x3a5a74ff);rect(gx,py+31,10,1,0x3a5a74ff);rect(gx,py+27,1,5,0x3a5a74ff);rect(gx+9,py+27,1,5,0x3a5a74ff);}}
    const double tx0=double(px+6),ty0=double(py+38),twd=double(pw-12),tht=double(ph-46);
    rect(tx0,ty0,twd,tht,0x0c1a26ff);rect(tx0,ty0,twd,1,0x223a4dff);rect(tx0,ty0+tht-1,twd,1,0x223a4dff);
    const double kx=twd/vy::sortie::TRACK_W,ky=tht/vy::sortie::TRACK_H;
    for(const auto&foe:sortie->foes){if(foe.life<=0)continue;const int fx=int(tx0+foe.x*kx),fy=int(ty0+foe.y*ky);rect(fx-1,fy-1,3,3,0xff6f6fff);}
    rect(int(tx0+sortie->x*kx)-2,int(ty0+sortie->y*ky)-2,5,5,0x78e7eaff);
    if(sortie->stock){const double hull=std::clamp(sortie->stock->hull/100.,0.,1.),shield=std::clamp(sortie->stock->shield/50.,0.,1.);const int bw=44;rect(double(px+pw-6-bw),double(py+5),bw*1.,4,0x223a4dff);rect(double(px+pw-6-bw),double(py+5),bw*hull,4,hull>.3?0x8fffc0ff:0xffcf6bff);rect(double(px+pw-6-bw),double(py+11),bw,2,0x223a4dff);rect(double(px+pw-6-bw),double(py+11),bw*shield,2,0x78e7eaff);}
   }
  }else if(j.surfaceActive()&&j.surface().habitatVisit()){JourneyHabitatArt::draw(j.surface(),lamp_.on,rect,text);
  }else if(j.surfaceActive()&&j.surface().rooms()&&j.surface().rooms()->inside){JourneyRoomArt::draw(j.surface(),lamp_.on,rect,text);
  }else if(j.phase()==Journey::Phase::Flight||(j.phase()==Journey::Phase::Return&&j.returning().arrived())){
   const auto&effects210=graphics210_.get(visualQuality_);const auto*profile210=&effects210.quality;
   const auto&f=j.phase()==Journey::Phase::Flight?j.flight():j.returning().trajectory();const auto&s=f.ship();const auto&w=j.surfaceActive()?j.surface().world():f.world();auto camera=j.surfaceActive()&&ship::accessPhase(s.phase)?JourneyVisual::camera(j.surface()):JourneyVisual::camera(f);auto at=camera.point(s.x,s.y);
   const auto&origin=f.retainedMeta().origin;const double daylight=origin?solar_.resolve(origin->systemSeed,origin->body,origin->stellar):1;
   //121 Same live/retained environment and clock; presentation never advances RNG/model.
   const auto&biomes=(j.surfaceActive()||j.phase()==Journey::Phase::Return)?j.surface().vegetation().nativeBiomes:f.habitat().biomes;
   double backgroundClock=j.phase()==Journey::Phase::Return?j.returning().surface().clock():j.surfaceActive()?j.surface().clock():f.retainedMeta().clock;
   if(origin)sky_.resolve(origin->systemSeed,origin->body,origin->stellar);
   double skyAltitude=skyAltitude_.current(s,w.seed,int(j.phase()));
   {auto backgroundMeasurement208=diagnostics_.measure(JourneyDiagnostics::Background);
   //230 ruta alternativa de familia única: bandas del panorama como tejas GL
   // (biomas mezclados -> camino de spans intacto). glPano se salta el
   // re-composición 674×160 y la reconstrucción de spans en cada cambio de cx.
   auto glPano=[&](JourneyBackground&bg,const World&ww,int layers,int family,double cx,int y)->bool{
    std::array<const landscape::Band*,3>bands{};
    for(int l=3-layers;l<3;++l)bands[l]=&bg.glBand(ww,family,l);
    const auto shifts=bg.glShifts(ww,family,layers,cx);
    rectBatch_.end();
    const bool engaged=panoramaGl_.draw(ww,family,bands,shifts,3-layers,y,layout,width_,height_,dw,dh);
    rectBatch_.begin();
    return engaged;
   };
   background_.draw(w,biomes,backgroundClock,s.free()?(j.surfaceActive()?j.surface().passenger().x:f.passenger().x):s.x,camera.x-337,camera.y,s.spaceBlend,visualQuality_,rect,origin?&sky_:nullptr,skyAltitude,daylight,[&](BiomeMix mix){
    JourneyClouds::Weather cloudWeather;cloudWeather.atmosphere=!origin||sky_.bodyAtmosphere;cloudWeather.moon=origin&&sky_.bodyMoon;
    // There is no retained meteorological owner in pre-ground historicalFlight.
    // Read live/returned weather when present, otherwise explicit calm, no RNG.
    if(j.surfaceActive()||j.phase()==Journey::Phase::Return){const auto&v=j.surface().weather();cloudWeather.kind=v.kind;cloudWeather.intensity=v.intensity;cloudWeather.wind=v.wind;}
    rectBatch_.end();clouds_.draw(w.seed,mix,camera.x-337,backgroundClock,skyAltitude,s.spaceBlend,cloudWeather,visualQuality_,layout,width_,height_,dw,dh,profile210);rectBatch_.begin();
   },profile210,effects210.horizonBlend,glPano);}
   double cx=camera.x-337,cy=camera.y;
   //122 Native terrain consumes retained pristine crust and CURRENT edited tiles; never a new Planet.
   const auto&crust=j.surfaceActive()?j.surface().crust():f.habitat().crust;
   {auto terrainMeasurement208=diagnostics_.measure(JourneyDiagnostics::Terrain);
   rectBatch_.end();terrain_.draw(w,crust,biomes,cx,cy,visualQuality_,layout.offsetX,layout.offsetY,layout.scale,profile210);rectBatch_.begin();}
   harvest_.drawBlocks(cx,cy,w.width(),rect);
   const auto&fluidWater=j.surfaceActive()?j.surface().water():f.retainedSystems().water;
   const auto&fluidLava=j.surfaceActive()?j.surface().lava():f.retainedSystems().lava;
   const auto&bootTrail=j.surfaceActive()?j.surface().trail():f.retainedSystems().trail;
   JourneySurfaceFX::trail(w,bootTrail,cx,cy,rect);
   //135 Same CURRENT weather and saved presentation clock for alive/falling
   // trees. Historical pre-ground flight has no Weather owner: explicit calm.
   const double canopyWind=effects210.canopyWind&&(j.surfaceActive()||j.phase()==Journey::Phase::Return)?j.surface().weather().wind:0;
   {auto vegetationMeasurement208=diagnostics_.measure(JourneyDiagnostics::Vegetation);
   if(j.surfaceActive())visual_.habitatImage(j.surface(),camera,rect,backgroundClock,canopyWind);else visual_.habitatImage(f,camera,rect,backgroundClock,canopyWind);measuredVegetation208=true;}
   rectBatch_.end();harvestGL_.draw(harvest_,visual_,w,camera,layout,width_,height_,dw,dh,backgroundClock,canopyWind);rectBatch_.begin();
   JourneySurfaceFX::water(fluidWater,cx,cy,backgroundClock,rect);
   rectBatch_.end();surfaceFX_.draw(fluidLava,cx,cy,backgroundClock,s.spaceBlend,false,layout,width_,height_,dw,dh);rectBatch_.begin();
   JourneySurfaceFX::frost(fluidWater,cx,cy,rect);
   if(j.surfaceActive()&&s.spaceBlend<1){auto v=j.surface();JourneyEnvironment::climate(w,biomes,v.weather(),s.free()?v.passenger().x:s.x,cx,cy,visualQuality_,[&](double x,double y,double ww,double hh,uint32_t c){rect(x,y,ww,hh,(c&0xffffff00u)|uint32_t(jr((c&255)*(1-s.spaceBlend))));},profile210);}
   double rigTravel=workRig_.position(s,backgroundClock,daylight,panel.state.generation,int(j.phase()));
   if(!panel.visible()&&radar202_.reading){const auto&r=*radar202_.reading;for(const auto&t:{r.left,r.right,r.ramp}){auto pt=camera.point(t.x,t.y);rect(pt.first-6,pt.second-4,13,4,0x0b1924ff);rect(pt.first-5,pt.second-2,11,1,t.warn?0xffcd80ff:0x97f4d5ff);}}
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
   //276 relieve de cueva en expedición (ítem 4): mismo Field/atlas que el
   //clásico; tras el terreno y la vegetación, antes del traje (como
   //relief.draw en main.cpp). Sprites CPU por spans con el alpha del parte.
   if(j.surfaceActive()){
    auto v=j.surface();
    ensureRelief276(v,w);
    if(relief_.enabled()){
     bool cave=lighting::area(w,v.crust(),e,s.free(),JourneyEnvironment::hour(backgroundClock))==lighting::Area::Cave;
     if(auto eye=relief_.eyeFor(e.x,e.y,e.h,lamp_.on,e.facing,cave)){
      relief_.field.visible(w,eye,cx,cy,674,445,[&](const relief::Part&p){
       double qa=std::clamp(p.alpha,0.,1.);
       reliefCell276(relief::atlasSlot(p.anchor,p.part)).draw([&](double x,double y,double ww,double hh,uint32_t c){rect(x,y,ww,hh,(c&0xffffff00u)|uint32_t((c&255)*qa));},p.x,p.y,1);
      });
     }
    }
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
    auto body=JourneySuitArt::body(pose,marks,ep.first,ep.second,scale,wet,hot,cx,cy,&suitArtStats_);
    suitSprite_.set(std::move(body.image));suitSprite_.draw(rect,body.left,body.top,1);
    scorch::View burnView{w,fluidWater,fluidLava,e,j.surfaceActive()?j.surface().contact().in:f.retainedSystems().contact.in,aboard};
    JourneySuitArt::flames(burnView,pose,ep.first,ep.second,scale,[&](int x,int y,int ww,int hh,const char*c,double a){++suitFlames_;rect(x,y,ww,hh,JourneyEnvironment::rgba(startup::rgb(c),a));});
    if(j.surfaceActive()&&s.free()){
     auto v=j.surface();const auto&t=v.tool().fire?tool::weapon(v.tool().angle,v.tool().appearance(v.capabilities())):tool::get(v.swing(),v.clock());
     auto grip=eva::grip(pose,ep.first,ep.second,scale);
     auto toolRect=[&](double x,double y,double ww,double hh,RGB c,double a){rect(x,y,ww,hh,uint32_t(c.r)<<24|uint32_t(c.g)<<16|uint32_t(c.b)<<8|uint32_t(a*255));};
     auto hand=JourneySuitArt::hand(t,pose,ep.first,ep.second,scale,wet,hot,cx,cy,&suitArtStats_);
     combat::rgba(hand.data.data(),hand.w,hand.h,jr(grip[0])-24*e.facing,jr(grip[1])-26,e.facing,toolRect);
     //274 Ítem 3 + 276 drawToolAim completo (scene_game 1.8.4): haz al
     //disparar (fisura sobre tile, disco sobre flora), quarryMark siempre
     //sobre el tile, marco fino al señalar flora sin disparar y cruz
     //apagada fuera de alcance. Precedencia única tile→flora, como el rayo.
     const auto&run=v.drill();
     auto tip=tool::tip(t,grip,e.facing);
     auto beamSink=[&](double x,double y,int bw,int bh,BeamColor c){
      rect(jr(x),jr(y),bw,bh,(uint32_t(std::clamp(c.r,0.f,1.f)*255)<<24)|(uint32_t(std::clamp(c.g,0.f,1.f)*255)<<16)|(uint32_t(std::clamp(c.b,0.f,1.f)*255)<<8)|uint32_t(std::clamp(c.a,0.f,1.f)*255));
     };
     if(run.ray){
      bool near=inMiningRange(w,e.x,e.y,run.ray->x,run.ray->y,e.facing);
      double prog=run.target&&run.target->x==run.ray->x&&run.target->y==run.ray->y?run.progress:0;
      std::array<int,3>key{{int(near),near&&prog>.08?std::min(7,int(std::ceil(prog*7))):0,(run.ray->x^run.ray->y)&1}};
      if(key!=quarryKey_){quarrySprite_.set(tool::quarry(near,prog,run.ray->x,run.ray->y));quarryKey_=key;}
      auto c=camera.point((run.ray->x+.5)*16,(run.ray->y+.5)*16);
      if(run.firing)drillBeam(tip[0],tip[1],c.first,c.second,v.clock(),true,prog,true,beamSink);
      quarrySprite_.draw(rect,jr(c.first)-8,jr(c.second)-8,1);
     }else if(const auto&fr=v.flora();fr.ray){
      const auto&q=*fr.ray;
      const auto&veg=v.vegetation();
      bool inRange=q.tree?q.index<veg.nativeTrees.size():q.index<veg.nativePlants.size();
      double sx=inRange?(q.tree?veg.nativeTrees[q.index].x:veg.nativePlants[q.index].x):(q.x+.5)*16;
      double sy=inRange?(q.tree?veg.nativeTrees[q.index].y:veg.nativePlants[q.index].y):(q.y+.5)*16;
      auto c=camera.point(sx,sy);
      bool near=inMiningRange(w,e.x,e.y,q.x,q.y,e.facing);
      double prog=fr.target&&fr.target->index==q.index&&fr.target->tree==q.tree?fr.progress:0;
      if(fr.firing){
       drillBeam(tip[0],tip[1],c.first,c.second,v.clock(),true,prog,false,beamSink);
       if(!near){
        uint32_t col=(uint32_t(0xff8f6b)<<8)|uint32_t(.55*255);
        for(int i=-4;i<=4;++i){rect(jr(c.first)+i,jr(c.second)+i,1,1,col);rect(jr(c.first)+i,jr(c.second)-i,1,1,col);}
       }
      }else{
       bool item=q.tree||(inRange&&!veg.nativePlants[q.index].drop.empty());
       if(item){
        uint32_t col=((near?0x7ee7efu:0x8a93a8u)<<8)|uint32_t(.55*255);
        int cx=jr(c.first),cy=jr(c.second);
        rect(cx-5,cy-5,11,1,col);rect(cx-5,cy+5,11,1,col);rect(cx-5,cy-5,1,11,col);rect(cx+5,cy-5,1,11,col);
       }
      }
     }
    }
   }
   rectBatch_.end();if(!s.inOrbit)JourneyLightingGL::solar(daylight,backgroundClock,s.spaceBlend,layout,width_,height_,dw,dh);
   rectBatch_.begin();JourneyEnvironment::tint(backgroundClock,s.spaceBlend,rect);rectBatch_.end();
   if(effects210.lavaGlow)surfaceFX_.draw(fluidLava,cx,cy,backgroundClock,s.spaceBlend,true,layout,width_,height_,dw,dh);
   {auto lightingMeasurement208=diagnostics_.measure(JourneyDiagnostics::Lighting);
   lighting_.draw(w,crust,e,lightPose,s,backgroundClock,lamp_.on,camera,layout,width_,height_,dw,dh,daylight,rigTravel);}rectBatch_.begin();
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
   //285 Interior F0 (fort_watch.js): guarnición de la sala, pulsos enemigos, bolts
   //EVA, ráfagas, botín en suelo y cofres de la sala actual.
   if(v.def().fortress&&v.walk()){
    if(auto fv=v.fortView()){
     for(auto&c:fv->chests){double bx=cam.x(c.first);rect(jr(bx-12),jr(cam.y(-16)),24,14,c.second?0x6b5436ff:0xffcf7dff);rect(jr(bx-12),jr(cam.y(-16)),24,3,c.second?0x8a6f47ff:0xffe9b0ff);}
     for(auto&u:fv->units){double gx=cam.x(u.x);uint32_t body=u.glow>.05?0xffb35cff:0x9fb4c8ff;rect(jr(gx-7),jr(cam.y(-26)),14,22,body);rect(jr(gx-4),jr(cam.y(-30)),8,6,0xdfe9f2ff);rect(jr(gx+(u.facing>0?2:-4)),jr(cam.y(-35)),3,3,0xff5a4eff);double frac=u.max>0?u.hp/u.max:0;rect(jr(gx-11),jr(cam.y(-40)),22,3,0x3a2b22ff);rect(jr(gx-11),jr(cam.y(-40)),jr(22*std::clamp(frac,0.,1.)),3,frac>.5?0x7dd87dff:0xff8a5cff);}
     for(auto&b:fv->pulses)rect(jr(cam.x(b.x)-3),jr(cam.y(b.y)-2),6,4,0xff6a5eff);
     for(auto&b:fv->bolts)rect(jr(cam.x(b.x)-4),jr(cam.y(b.y)-1),8,2,0x9fe8ffff);
     for(auto&b:fv->bursts){double a=1.-std::clamp(b.t/.43,0.,1.);rect(jr(cam.x(b.x)-6),jr(cam.y(b.y)-6),jr(12*a)+1,jr(12*a)+1,0xffe2a8ff);}
     for(auto&l:fv->loot){double lx=cam.x(l.x);rect(jr(lx-3),jr(cam.y(l.y)-3),6,6,0xffd98aff);rect(jr(lx-1),jr(cam.y(l.y)-5),2,2,0xfff2c4ff);}
    }
   }
   deckGL_.dust(v,cam,rect);
   }presentationAlpha.set(1);

  } // Transit, pending arrival and return status are drawn in logical UI below.
  rectBatch_.end();for(int n=0;n<4;++n)glDisable(GL_CLIP_PLANE0+n);
  worldPass212.finish();dw=nativeDW212;dh=nativeDH212;if(scaled212){glViewport(0,0,dw,dh);glMatrixMode(GL_PROJECTION);glLoadIdentity();glOrtho(0,width_,height_,0,-1,1);glMatrixMode(GL_MODELVIEW);glLoadIdentity();}
  layout=panel.layout;textRaster=JourneyText(layout.scale,layout.offsetX,layout.offsetY,width_,height_,dw,dh);clip={0,0,960,540};rectBatch_.begin();
  if(panel.route.active||panel.actionSheet()){
   JourneyText consoleText(layout.scale*2,layout.offsetX,layout.offsetY,width_,height_,dw,dh);
   auto cr=[&](double x,double y,double w,double h,uint32_t c){rect(x*2,y*2,w*2,h*2,c);};
   auto ct=[&](const std::string&s,double x,double y,double w,uint32_t c){consoleText.draw(JourneyVisual::codepoints(s),x,y,{x,y,w+1,11},[&](double xx,double yy,double ww,double hh){cr(xx,yy,ww,hh,c);});};
   JourneyConsole::backdrop(panel,cr,ct);if(panel.actionSheet()&&!closing_)JourneyConsole::menu(panel,cr,ct,{});
  }
  if(!panel.visible()&&!closing_&&!warpPhase){
   JourneyText hudText(layout.scale*2,layout.offsetX,layout.offsetY,width_,height_,dw,dh);
   auto hr=[&](double x,double y,double w,double h,uint32_t c){rect(x*2,y*2,w*2,h*2,c);};
   auto ht=[&](const std::string&s,double x,double y,uint32_t c){hudText.draw(JourneyVisual::codepoints(s),x,y,{0,0,480,270},[&](double xx,double yy,double w,double h){hr(xx,yy,w,h,c);});};
   auto audio=audio_.stats();auto hint202=Pause202::hint(j,panel,devices_.preferred>=0);JourneyHUD::draw(j,panel,lamp_.on,audio.muted,audio.available,notice_,hr,ht,&hudMessages_,fps_.label(),&hint202);
   if(radar202_.reading){const auto&r=*radar202_.reading;uint32_t c=r.state==0?0x97f4d5ff:r.state==1?0xff8f7eff:0xffcd80ff;JourneyInk::plate(hr,4,52,132,48,JourneyInk::caseInk,JourneyInk::rim);ht(Pause202::text("rdPanel"),11,56,JourneyInk::dim);const auto&f=j.phase()==Journey::Phase::Return?j.returning().trajectory():j.flight();ht(std::to_string(int(std::round(f.ship().vy)))+" M/S",76,76,JourneyInk::type);ht(Pause202::text(Radar202::key(r.state)),11,90,c);hr(8,76,48,2,JourneyInk::dim);hr(14,78,2,6,c);hr(49,78,2,6,c);}
   // Preserve confirmed material flyers: their origins are historic world-view
   // coordinates; their new destination is the real bag control, not SACO text.
   const double zoom=960./674.*layout.zoom;auto wl=layout.world();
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
  if(panel.state.paused||panel.confirming||closing_){
   clip={0,0,960,540};JourneyText pauseText(layout.scale*2,layout.offsetX,layout.offsetY,width_,height_,dw,dh);
   auto pr=[&](double x,double y,double w,double h,uint32_t c){rect(x*2,y*2,w*2,h*2,c);};
   auto pt=[&](const std::string&s,double x,double y,double w,uint32_t c){pauseText.draw(JourneyVisual::codepoints(s),x,y,{x,y,w,9},[&](double xx,double yy,double ww,double hh){pr(xx,yy,ww,hh,c);});};
   if(closing_)JourneyPause::close(closeSelection_,closeReady_,pr,pt,{});else if(panel.state.paused)pauseUI_.draw(settings202_,audio_.stats().muted,radar202_.enabled,pr,pt,&graphics210_,&renderSettings212_,&worldTarget212_.info());else JourneyPause::panel(panel,pr,pt,{});
  }
  rectBatch_.end();glDisable(GL_BLEND);
  if(drawBegin212)drawWork212_=std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-*drawBegin212).count();
  if(diagnostics_.active()){
   JourneyDiagnostics::Counters c;c.drawableW=dw;c.drawableH=dh;c.pixels=uint64_t(dw)*uint64_t(dh);
   c.batches=rectBatch_.draws;c.quads=rectBatch_.quads;
   auto terrain=terrain_.cacheStats();c.terrainPages=terrain.pages;c.fieldBuilds=terrain.fieldBuilds;c.pageBuilds=terrain.pageBuilds;c.invalidations=terrain.invalidations;
   auto bg=background_.stats();c.mixBuilds=bg.mixBuilds;c.mixHits=bg.mixHits;c.skyBuilds=bg.skyBuilds;c.skyHits=bg.skyHits;
   //225 Diagnostics (§6.2): bytes de banda, builds/bytes de marco y mezcla; None/0 cuando no hay diagnostics.
   c.bandBytes=bg.bandBytes;c.frameBuilds225=bg.frameBuilds;c.frameBytes=bg.frameBytes;c.blendBuilds=bg.blendBuilds;c.blendBytes=bg.blendBytes;c.panoramaSpans=bg.panoramaSpans;
   //227 §5.1 paso1: atribución de coste del panorama (marco/set) en VOYAGER_DIAGNOSTICS.
   c.frameNoop227=bg.frameNoop;c.frameShiftOnly227=bg.frameShiftOnly;c.frameKeyRebuilds227=bg.frameKeyRebuilds;c.panoramaNoChange227=bg.panoramaNoChange;c.panoramaSetRebuilds227=bg.panoramaSetRebuilds;c.panoramaSetSkips227=bg.panoramaSetSkips;
   c.hasVegetation=measuredVegetation208;
   if(measuredVegetation208){auto t=visual_.treeIndex207.stats(),p=visual_.plantIndex207.stats();c.treeCandidates=t.candidates;c.treeTotal=t.total;c.plantCandidates=p.candidates;c.plantTotal=p.total;}
   diagnostics_.counters(c);
  }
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
  //254 Dev banco: lo marcado en el menú principal se aplica aquí, al empezar o
  //cargar, nunca a una expedición ya en marcha. Las marcas se consumen al
  //entrar (sólo cuentan para la próxima expedición). Persistencia aparte
  //(voyager.banco.v1).
  std::string bancoToast;
  try {
    auto dir=userDir(true);
    if(auto b=dev::load(dir); b.any()){ bancoToast=dev::apply(scene->controllerMut().journeyMut(),b); scene->controllerMut().devMarkDirty(); dev::consume(dir); }
  } catch(const std::exception&e){ bancoToast.clear(); std::cerr<<"BANCO_ERROR "<<e.what()<<'\n'; }
  if(SDL_Init(SDL_INIT_VIDEO|SDL_INIT_GAMECONTROLLER))throw std::runtime_error(SDL_GetError());
  SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION,1);SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION,4);SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER,1);SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE,0);
  window=SDL_CreateWindow(VY_BUILD_TITLE " / Expedicion",SDL_WINDOWPOS_CENTERED,SDL_WINDOWPOS_CENTERED,960,540,SDL_WINDOW_OPENGL|SDL_WINDOW_RESIZABLE|SDL_WINDOW_ALLOW_HIGHDPI);
  if(!window)throw std::runtime_error(SDL_GetError());SDL_SetWindowMinimumSize(window,320,180);context=SDL_GL_CreateContext(window);if(!context)throw std::runtime_error(SDL_GetError());SDL_GL_SetSwapInterval(1);
  {
   auto levels=JourneyAudio::settingsLevels();JourneyHost host(window,std::move(scene),sound,levels);if(!bancoToast.empty())host.benchToast(bancoToast);Uint64 before=SDL_GetPerformanceCounter();int rendered=0;uint64_t glErrorCheckFrames222=0;PresentationPacer pacing211;PresentationTicks ticks211;int swap211=frameSwapInterval(host.fpsLimit202());SDL_GL_SetSwapInterval(swap211);double updatePending211=0;
   std::optional<hardware::Report> report;
   if(!hardwarePath.empty())report.emplace(window,"journey_host",frameOption?"deterministic_frame_budget":probeSeconds>0?"render_only_wall_clock_probe":"interactive");
   while(!host.quitting()){
    double updateBegin=report?report->elapsed():0;
    host.pump();auto now=SDL_GetPerformanceCounter();double dt=double(now-before)/SDL_GetPerformanceFrequency();before=now;
    // Frame budgets/probes stay render-only. Interactive updates use the same
    // fixed STEP regardless of presentation target, capped at three per turn.
    if(!frameOption&&probeSeconds==0){auto n=ticks211.take(std::max(0.,dt));for(unsigned i=0;i<n&&!host.quitting();++i)host.frame(STEP);}
    if(host.quitting())break;
    double seconds=double(now)/SDL_GetPerformanceFrequency();int rate=host.fpsLimit202();
    int interval=frameSwapInterval(rate);if(interval!=swap211){SDL_GL_SetSwapInterval(interval);swap211=interval;}
    if(report)updatePending211+=report->elapsed()-updateBegin;
    if(!frameOption&&!pacing211.due(seconds,rate)){SDL_Delay(1);continue;}
    double drawBegin=report?report->elapsed():0;host.draw();
    ++glErrorCheckFrames222;
    if(vy::glFrameCheckDue(glErrorCheckFrames222,report.has_value())&&glGetError()!=GL_NO_ERROR)throw std::runtime_error("Journey OpenGL error");
    double drawEnd=report?report->elapsed():0;auto swapBegin212=host.renderSettings212().adaptive?SDL_GetPerformanceCounter():0;SDL_GL_SwapWindow(window);pacing211.drawn(seconds,rate);
    if(!frameOption)host.presented(double(SDL_GetPerformanceCounter())/double(SDL_GetPerformanceFrequency()),swapBegin212?1000.*double(SDL_GetPerformanceCounter()-swapBegin212)/SDL_GetPerformanceFrequency():-1,probeSeconds==0);
    if(report){report->frame(updatePending211,drawEnd-drawBegin,report->elapsed()-drawEnd);updatePending211=0;}
    if((frameOption&&++rendered>=frames)||(probeSeconds>0&&report->elapsed()>=probeSeconds))break;
   }
   if(report){exportNewFile(hardwarePath,report->json(window));std::cout<<"HARDWARE_REPORT_WRITTEN=1\n";}
  }
 }catch(const std::exception&e){std::cerr<<"JOURNEY_HOST_ERROR "<<e.what()<<'\n';result=1;}
 if(context)SDL_GL_DeleteContext(context);if(window)SDL_DestroyWindow(window);SDL_Quit();return result;
}
} // namespace vy::expedition

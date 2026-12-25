#pragma once
#include "journey_panel.hpp"
#include "pc_controls.hpp"

namespace vy::expedition {
//080 Prepared scene adapter, NOT instantiated by App. Receives sampled PC levels
// from a future SDL host. Owns the079 controller, no second game/resource state.
class JourneyScene {
public:
 using Controller=JourneyController;using Panel=JourneyPanel;
 struct Keys {bool one=false,two=false,three=false,four=false,left=false,right=false,up=false,down=false,primary=false,context=false,enter=false,tab=false,pause=false,save=false,tool=false,toggle=false,book=false;bool erase=false,pack=false,actions=false,map=false;}; //286 four: retirarse con la fase ganada (withdraw)
 struct Pointer {bool present=false,left=false,right=false;double x=0,y=0;int wheel=0;};
 struct Frame {Panel::Stamp stamp;double dt=0;Keys keys;Pointer mouse;pc::Snapshot pad;std::string text;};
 enum class Kind {Fenced,Rejected,Model,Interface,Failure};
 //252 Additive (audio): one-shot tag that the interstellar paid crossing was just
 //committed and published. Never serialized; consumed by the host→audio bridge for
 //the engageDrive jumpCharge cue. 1.8.2 jump_drive.js plays jumpCharge at confirm.
 //264 Additive (audio): non-zero when the interface just OPENED an in-game overlay that
 //1.8.2 flags with uiOpen (620 Hz square .06s .18 → analog .64 for the Mochila/cargo slot;
 //720 Hz triangle .09s .22 → analog .79 for the star/orbit chart). Never serialized; consumed
 //by the host→audio bridge. Analog mapping, NOT 1:1 (see rounds/000264-ui-open-cues.json):
 //the JS fires scene_game.js:808 (620, inventario) and :1545 (720, mapa estelar); the port
 //opens those overlays via the Mochila button (Panel::Kind::CargoOpen) and the chart
 //buttons (Panel::Kind::OrbitOpen / AtlasOpen).
 struct Outcome {Kind kind=Kind::Fenced;Controller::Result result;bool jumpCommit=false;double uiOpenAmp=0;};
private:
 std::unique_ptr<Controller>controller_;std::string sourceDirectory202_;
 pc::Controls controls_;
 Keys previous_;bool roomPointerKnown_=false;double roomPointerX_=0,roomPointerY_=0;
 bool previousLeft_=false,seenDevice_=false,released_=false,panelFocus_=false,confirming_=false;
 int64_t device_=-1;
 uint64_t revision_=1,observedGeneration_=0;
 size_t selected_=0;bool gateChoice_=false; //161 no implicit Enter/A answer before selecting.
 bool nameWasOpen_=false;std::optional<std::string>nameDraft_; //167 UI draft only, never an owner or archive field.
 JourneyHabitatSurvey survey_;
 JourneyRecoveryBook returnBook_;JourneyBook library_;JourneyGearBook gear_;JourneyAtlas atlas_;JourneyOrbitMap orbitMap_;
 std::string benchNotice_;bool benchReceipt_=false;
 size_t benchRow_=0;int benchSoil_=4,benchKey_=0; //174 ephemeral selection/mixture, never a paid order.
 size_t tradeRow_=0;int tradeModal_=0; //173 UI selection only, not an order or saved quote.
 bool exchangeOne_=false; //146 UI only; owner/archive never stores a batch or stale quote.
 std::string bodyTarget_; //118 ephemeral confirmation only, never travel authority
 bool cargoOpen_=false,cargoHold_=false,cargoActions_=false;size_t cargoSlot_=0;int cargoQty_=1;
 int width_=960,height_=540;double zoom_=1;bool previousMap202_=false;
 explicit JourneyScene(std::unique_ptr<Controller>controller,const std::string&directory):controller_(std::move(controller)),sourceDirectory202_(directory),observedGeneration_(controller_->view().generation){}
 bool current(Panel::Stamp stamp)const{return stamp.generation==controller_->view().generation&&stamp.revision==revision_;}
 void bump(){if(revision_==std::numeric_limits<uint64_t>::max())throw std::runtime_error("Journey scene revision exhausted");++revision_;}
 void release()noexcept{roomPointerKnown_=false;released_=false;previous_={};previousLeft_=false;controls_.requireRelease();}
 void sync()noexcept{
  const auto&m=controller_->journey().modal();int trade= m=="shop"?1:m=="recycle"?2:m=="orbeOre"?3:m=="orbeMetals"?4:0;if(trade!=tradeModal_){tradeRow_=0;if(trade)selected_=4;tradeModal_=trade;}
  int bench=m=="workbench"?(controller_->journey().station().session().yard().page()=="env"?2:1):m=="shipyard"?3:m=="systems"?4:m=="mineralMill"?5:0;if(bench!=benchKey_){benchNotice_.clear();benchReceipt_=false;benchRow_=0;benchSoil_=4;if(bench)selected_=4;benchKey_=bench;}
  bool nameNow=controller_->journey().modal()=="name";if(nameNow&&!nameWasOpen_)selected_=0;nameWasOpen_=nameNow;if(!nameNow)nameDraft_.reset();
  if(controller_->journey().modal()!="passcode")gateChoice_=false;
  if(controller_->journey().modal()!="recycle")exchangeOne_=false;
  const bool warpPhase=controller_->view().phase==Journey::Phase::Transit||controller_->view().phase==Journey::Phase::Arrival;
  if(warpPhase){panelFocus_=false;cargoOpen_=false;}
  if(controller_->view().phase!=Journey::Phase::Flight&&controller_->view().phase!=Journey::Phase::Station&&controller_->view().phase!=Journey::Phase::Return)cargoOpen_=false;
  if(!controller_->journey().cargoPanelReady())cargoOpen_=false;
  if(survey_.open&&!JourneyHabitatSurvey::available(controller_->journey())){survey_.close();panelFocus_=false;}
  if(gear_.open&&!JourneyGearBook::available(controller_->journey())){gear_.close();panelFocus_=false;}
  if(atlas_.open()&&!JourneyAtlas::available(controller_->journey())){atlas_.close();panelFocus_=false;}
  if(orbitMap_.open()){auto at=controller_->journey().orbit();if(!JourneyOrbitMap::available(controller_->journey())||!at||at->systemSeed!=orbitMap_.data->system.seed||at->body!=orbitMap_.data->origin){orbitMap_.close();panelFocus_=false;}}
  auto generation=controller_->view().generation;
  if(generation!=observedGeneration_){observedGeneration_=generation;release();}
 }
 static bool neutral(const Frame&f){
  const auto&k=f.keys;
  if(!f.text.empty()||k.erase||k.map||k.one||k.two||k.three||k.left||k.right||k.up||k.down||k.primary||k.context||k.enter||k.tab||k.pause||k.save||k.tool||k.toggle||k.book||k.pack||k.actions||f.mouse.left||f.mouse.right||f.mouse.wheel)return false;
  if(f.pad.device>=0){for(bool b:f.pad.buttons)if(b)return false;for(double a:f.pad.axes)if(std::abs(a)>.18)return false;}
  return true;
 }
 static void validate(const Frame&f){
  if(f.text.size()>256)throw std::runtime_error("Text input size limit");
  if(!std::isfinite(f.dt)||f.dt<=0||f.dt>1||f.mouse.wheel<-64||f.mouse.wheel>64||
     (f.mouse.present&&(!std::isfinite(f.mouse.x)||!std::isfinite(f.mouse.y))))throw std::runtime_error("Invalid PC scene frame");
  if(f.pad.device < -1)throw std::runtime_error("Invalid PC scene device identity");
  for(double a:f.pad.axes)if(!std::isfinite(a)||std::abs(a)>1||(f.pad.device<0&&a!=0))throw std::runtime_error("Invalid PC scene pad axis");
  if(f.pad.device<0)for(bool b:f.pad.buttons)if(b)throw std::runtime_error("Disconnected PC scene button");
 }
 Outcome perform(const Panel::Button&button,Controller::Fault fault){
  const auto generation=controller_->view().generation;
  try{
   Controller::Result result;bool jumpCommit=false;double uiOpenAmp=0;
   switch(button.kind){
    case Panel::Kind::NameChar:case Panel::Kind::NameSpace:case Panel::Kind::NameDelete:{
     auto v=controller_->view();if(!acceptsText())break;auto draft=nameDraft_?*nameDraft_:controller_->journey().surface().habitatName().value_or("");if(button.kind==Panel::Kind::NameDelete)draft=habitat167::erased(draft);else{auto ch=button.kind==Panel::Kind::NameSpace?std::string(" "):button.id;if(draft.size()+ch.size()<=256)draft+=ch;}nameDraft_=std::move(draft);break;
    }
    case Panel::Kind::NameApply:case Panel::Kind::NameCancel:{
     auto v=controller_->view();Controller::Command c;c.generation=v.generation;c.serial=v.lastCommand+1;c.action=button.kind==Panel::Kind::NameApply?Controller::Action::NameApply:Controller::Action::NameClose;if(button.kind==Panel::Kind::NameApply)c.habitatText=nameDraft_?*nameDraft_:controller_->journey().surface().habitatName().value_or("");result=controller_->execute(c,fault);break;
    }
    case Panel::Kind::SurveyOpen:
     if(!survey_.open&&!orbitMap_.open()&&!atlas_.open()&&!gear_.open&&!library_.open&&!cargoOpen_&&!returnBook_.open()&&!confirming_&&bodyTarget_.empty()&&!controller_->view().paused&&!controller_->view().blocked&&survey_.show(controller_->journey()))panelFocus_=true;
     break;
    case Panel::Kind::SurveyKit:survey_.slot=button.cargoIndex;survey_.confirm=false;break;
    case Panel::Kind::SurveyConfirm:survey_.confirm=true;selected_=0;break;
    case Panel::Kind::SurveyFound:{
     auto v=controller_->view();Controller::Command c;c.action=Controller::Action::HabitatFound;c.generation=v.generation;c.serial=v.lastCommand+1;c.cargoIndex=survey_.slot;c.habitatOffset=survey_.offset;
     result=controller_->execute(c,fault);if(result.code==Controller::Code::Applied){survey_.close();panelFocus_=false;}else survey_.confirm=false;break;
    }
    case Panel::Kind::SurveyClose:survey_.close();panelFocus_=false;break;
    case Panel::Kind::SurveyLeft:survey_.move(-16);break;
    case Panel::Kind::SurveyRight:survey_.move(16);break;
    case Panel::Kind::SignalsOpen:
     if(orbitMap_.open()||atlas_.open()||gear_.open||library_.open||cargoOpen_||confirming_||!bodyTarget_.empty()||controller_->view().paused||controller_->view().blocked)break;
     if(returnBook_.show(controller_->journey()))panelFocus_=true;break;
    case Panel::Kind::SignalsClose:returnBook_.close();panelFocus_=false;break;
    case Panel::Kind::SignalsPrevious:returnBook_.move(-1);break;
    case Panel::Kind::SignalsNext:returnBook_.move(1);break;
    case Panel::Kind::SignalAtlas:{auto s=returnBook_.current();if(s){JourneyAtlas next;if(next.signal(controller_->journey(),s->key)){atlas_=std::move(next);returnBook_.close();panelFocus_=true;}}break;}
    case Panel::Kind::SignalOrbit:{auto s=returnBook_.current();if(s){JourneyOrbitMap next;auto at=controller_->journey().orbit();if(at&&at->systemSeed==s->key.seed&&at->stellar==s->key.stellar&&next.show(controller_->journey())){auto i=std::find(next.data->ids.begin(),next.data->ids.end(),s->key.body);if(i!=next.data->ids.end()){next.select(size_t(i-next.data->ids.begin()));orbitMap_=std::move(next);returnBook_.close();panelFocus_=true;}}}break;}
    case Panel::Kind::DeferredDestination:
     //126 Pure feedback: never create a command/confirmation/transaction or
     // advance the serial. In particular, F0 must never fall back to S0.
     result.code=Controller::Code::Refused;result.message=JourneyDestinationScope::message();break;
    case Panel::Kind::OrbitOpen:
     if(gear_.open||library_.open||atlas_.open()||cargoOpen_||confirming_||!bodyTarget_.empty()||controller_->view().paused||controller_->view().blocked)break;
     if(orbitMap_.show(controller_->journey())){panelFocus_=true;uiOpenAmp=.79;}break; //264 scene_game.js:1545 (720 analog)
    case Panel::Kind::OrbitClose:orbitMap_.close();panelFocus_=false;break;
    case Panel::Kind::OrbitPrevious:orbitMap_.move(-1);break;
    case Panel::Kind::OrbitNext:orbitMap_.move(1);break;
    case Panel::Kind::OrbitSelect:orbitMap_.select(size_t(button.cargoIndex));break;
    case Panel::Kind::OrbitAccept:{
     auto view=panel();if(!view.orbitOffer||!view.orbitOffer->enabled)break;
     auto action=*view.orbitOffer;orbitMap_.close();return perform(action,fault);
    }
    case Panel::Kind::BodyPlan:bodyTarget_=button.id;panelFocus_=true;break;
    case Panel::Kind::BodyCancel:bodyTarget_.clear();break;
    case Panel::Kind::AtlasOpen:
     if(orbitMap_.open()||gear_.open||library_.open||cargoOpen_||confirming_||!bodyTarget_.empty()||controller_->view().paused||controller_->view().blocked)break;
     if(atlas_.show(controller_->journey())){panelFocus_=true;uiOpenAmp=.79;}break; //264 scene_game.js:1545 (720 analog)
    case Panel::Kind::AtlasClose:atlas_.close();panelFocus_=false;break;
    case Panel::Kind::AtlasCommand:atlas_.command(button.cargoIndex);panelFocus_=atlas_.open();break;
    case Panel::Kind::GearOpen:
     if(orbitMap_.open()||!JourneyGearBook::available(controller_->journey())||cargoOpen_||library_.open||confirming_||!bodyTarget_.empty()||controller_->view().paused||controller_->view().blocked)break;
     gear_.show();panelFocus_=true;break;
    case Panel::Kind::GearClose:gear_.close();panelFocus_=false;break;
    case Panel::Kind::GearBack:gear_.back();panelFocus_=gear_.open;break;
    case Panel::Kind::GearRow:gear_.choose(button.cargoIndex);break;
    case Panel::Kind::GearPrevious:gear_.turn(JourneyGearBook::work(controller_->journey()),-1);break;
    case Panel::Kind::GearNext:gear_.turn(JourneyGearBook::work(controller_->journey()),1);break;
    case Panel::Kind::BookOpen:
     if(orbitMap_.open()||!controller_->journey().bookReason().empty()||cargoOpen_||confirming_||controller_->view().paused||controller_->view().blocked)break;
     library_.show(controller_->journey().surface().book());panelFocus_=false;break;
    case Panel::Kind::BookClose:library_.close();panelFocus_=false;break;
    case Panel::Kind::BenchNextBatch:benchReceipt_=false;benchNotice_.clear();break;
    case Panel::Kind::BenchRow:benchNotice_.clear();benchRow_=size_t(std::max(0,button.cargoIndex));selected_=controller_->journey().station().session().yard().page()=="env"?9:13;break;
    case Panel::Kind::BenchAdjust:benchNotice_.clear();benchSoil_=std::clamp(button.soil,0,8);break;
    case Panel::Kind::TradeRow:tradeRow_=size_t(std::max(0,button.cargoIndex));selected_=controller_->journey().modal()=="recycle"?12:7;break;
    case Panel::Kind::CargoOpen:cargoActions_=false;cargoOpen_=true;cargoHold_=false;cargoSlot_=0;cargoQty_=1;panelFocus_=true;uiOpenAmp=.64;break; //264 scene_game.js:808 (620 analog)
    case Panel::Kind::CargoClose:cargoOpen_=false;panelFocus_=false;cargoActions_=false;break;
    case Panel::Kind::CargoContainer:cargoHold_=!cargoHold_;cargoSlot_=0;break;
    case Panel::Kind::CargoPrevious:cargoSlot_=(cargoSlot_+(cargoHold_?32:16)-1)%(cargoHold_?32:16);break;
    case Panel::Kind::CargoNext:cargoSlot_=(cargoSlot_+1)%(cargoHold_?32:16);break;
    case Panel::Kind::ExchangeBatch:exchangeOne_=!exchangeOne_;break;
    case Panel::Kind::CargoQuantity:cargoQty_=10;break;
    case Panel::Kind::CargoAmount:if(button.cargoQty==1||button.cargoQty==64)cargoQty_=button.cargoQty;break;
    case Panel::Kind::CargoPage:if(cargoHold_)cargoSlot_=(cargoSlot_+16)%32;break;
    case Panel::Kind::CargoTab:break;
    case Panel::Kind::Checkpoint:result=controller_->checkpoint(fault);break;
    case Panel::Kind::Reload:result=controller_->recover();break;
    case Panel::Kind::AskDiscard:confirming_=true;break;
    case Panel::Kind::CancelDiscard:confirming_=false;break;
    case Panel::Kind::ConfirmDiscard:
     //081 A failed read closes this one-shot decision too: retrying discard
     // requires opening and explicitly confirming a fresh dialog.
     confirming_=false;result=controller_->recover(Controller::Recovery::DiscardLocal);break;
    case Panel::Kind::Pause:panelFocus_=false;controller_->pause(true);break;
    case Panel::Kind::Resume:controller_->pause(false);break;
    case Panel::Kind::Game:{
     auto view=controller_->view();if(view.lastCommand==std::numeric_limits<uint64_t>::max())throw std::runtime_error("Journey scene command serial exhausted");
     Controller::Command command;command.generation=view.generation;command.serial=view.lastCommand+1;
     command.action=button.action;command.batch=button.batch;command.id=button.id;command.soil=button.soil;command.cargoIndex=button.cargoIndex;command.cargoQty=button.cargoQty;command.recoveryId=button.recoveryId;command.recoveryKey=button.recoveryKey;
     if(command.action==Controller::Action::BeginTransit)bodyTarget_.clear();
     result=controller_->execute(command,fault);
     if(JourneyBenchData::accepts(controller_->journey())){
      if(command.action==Controller::Action::Mill){benchReceipt_=result.mill.ore>=0;benchNotice_=benchReceipt_?"ENTREGADO: "+std::string(items::catalog[result.mill.ore].es):result.mill.error=="space"?"SIN HUECO. LOTE INTACTO.":"NO SE HA RECICLADO";}
      else if(result.code==Controller::Code::Applied&&(command.action==Controller::Action::Upgrade||command.action==Controller::Action::Liner))benchNotice_="INSTALADO";
      else if(result.code==Controller::Code::Applied&&command.action==Controller::Action::BuyCore)benchNotice_="NUCLEO EN MOCHILA / NO INSTALADO";
      else if(result.code==Controller::Code::Applied&&command.action==Controller::Action::ReactorRecharge)benchNotice_="RECARGA +"+std::to_string(result.amount);
     }
     if((command.action==Controller::Action::RecoverySelect||command.action==Controller::Action::RecoveryCollect)&&(result.code==Controller::Code::Applied||result.code==Controller::Code::NoEffect)){returnBook_.close();panelFocus_=true;}if(command.action==Controller::Action::Jump&&result.published){atlas_.close();orbitMap_.close();panelFocus_=true;jumpCommit=true;}if(button.action==Controller::Action::SystemsOpen&&result.code==Controller::Code::Applied)panelFocus_=true;break;
    }
   }
   // Writes/recovery/boundaries already fenced BEFORE publication in079. Only
   // non-publishing interface/service paths may need an additional input fence.
   if(controller_->view().generation==generation&&!result.published)controller_->releaseInput();
   selected_=(button.kind==Panel::Kind::AskDiscard||button.kind==Panel::Kind::BodyPlan||button.kind==Panel::Kind::AtlasOpen||button.kind==Panel::Kind::AtlasCommand)?1:button.kind==Panel::Kind::CargoOpen?4:(cargoOpen_||JourneyBenchData::accepts(controller_->journey())||JourneyTradeLayout::accepts(controller_->journey().modal())||controller_->journey().modal()=="passcode"||controller_->journey().modal()=="name")?selected_:0; // cancel outside a persistent code selection
   if(button.kind==Panel::Kind::OrbitPrevious||button.kind==Panel::Kind::OrbitNext||button.kind==Panel::Kind::OrbitSelect)selected_=3;
   if(result.code==Controller::Code::Reloaded){benchNotice_.clear();benchReceipt_=false;benchRow_=0;benchSoil_=4;tradeRow_=0;if(JourneyTradeLayout::accepts(controller_->journey().modal()))selected_=4;exchangeOne_=false;library_.close();gear_.close();atlas_.close();orbitMap_.close();returnBook_.close();survey_.close();panelFocus_=false;}
   sync();release();Outcome out;out.kind=Kind::Interface;out.result=std::move(result);out.jumpCommit=jumpCommit;out.uiOpenAmp=uiOpenAmp;return out;
  }catch(const std::exception&e){
   if(controller_->view().generation==generation)controller_->releaseInput();
   sync();release();Outcome out;out.kind=Kind::Failure;out.result.code=Controller::Code::Refused;out.result.message=e.what();return out;
  }
 }
 Outcome bookCommand(int id){
  try{
   if(id==-3)library_.back();
   else if(id==-1)library_.move(-7);
   else if(id==-2)library_.move(7);
   else if(library_.sheet<0&&Inventory::item(id)){
    library_.selected=id;auto view=controller_->view();Controller::Command cmd;
    if(view.lastCommand==std::numeric_limits<uint64_t>::max())throw std::runtime_error("Book serial exhausted");
    cmd.action=Controller::Action::BookRead;cmd.generation=view.generation;cmd.serial=view.lastCommand+1;cmd.bookId=id;
    auto result=controller_->execute(cmd);if(result.pageRead)library_.sheet=id;
    controller_->releaseInput();sync();release();return {Kind::Interface,std::move(result)};
   }
   controller_->releaseInput();sync();release();return {Kind::Interface};
  }catch(const std::exception&e){controller_->releaseInput();sync();release();Outcome out;out.kind=Kind::Failure;out.result.code=Controller::Code::Refused;out.result.message=e.what();return out;}
 }
 void moveSelection(int delta,const Panel&panel){
  if(panel.buttons.empty())selected_=0;
  else selected_=size_t(std::clamp<int64_t>(int64_t(panel.selected)+delta,0,int64_t(panel.buttons.size()-1)));
 }
public:
 JourneyScene(const JourneyScene&)=delete;JourneyScene&operator=(const JourneyScene&)=delete;
 static std::unique_ptr<JourneyScene>create(const std::string&directory,const std::string&native,Controller::Fault fault=Controller::Fault::None){
  return std::unique_ptr<JourneyScene>(new JourneyScene(Controller::create(directory,native,fault),directory));
 }
 static std::unique_ptr<JourneyScene>resume(const std::string&directory){return std::unique_ptr<JourneyScene>(new JourneyScene(Controller::resume(directory),directory));}
 bool acceptsText()const{auto v=controller_->view();return released_&&v.armed&&v.focused&&!v.paused&&!v.blocked&&controller_->journey().modal()=="name";}
 const std::string&sourceDirectory202()const{return sourceDirectory202_;}
 const Controller&controller()const{return *controller_;}
 //254 Dev banco (entrada a la expedición): acceso no constante para el host
 //(concesiones en memoria + marca de sucio). Nunca expone el estado al frame.
 Controller&controllerMut(){return *controller_;}
 Panel panel()const{auto out=Panel::project(*controller_,revision_,released_,panelFocus_,confirming_,selected_,width_,height_,cargoOpen_,cargoHold_,cargoSlot_,cargoQty_,library_,bodyTarget_,gear_,atlas_,exchangeOne_,orbitMap_,returnBook_,survey_,nameDraft_?&*nameDraft_:nullptr,cargoActions_,tradeRow_,benchRow_,benchSoil_,benchNotice_,benchReceipt_);if(out.modal=="passcode"){const auto&d=*controller_->journey().surface().roomGate();if(!d.result.empty())out.selected=size_t(d.focus);else if(!gateChoice_)out.selected=out.buttons.size();}out.layout.zoom=zoom_;return out;}
 void worldZoom(int percent){zoom_=std::clamp(percent,75,180)/100.;}
 void experimental(){pause(false);const auto phase=controller_->view().phase;if(phase==Journey::Phase::Transit||phase==Journey::Phase::Arrival)return;panelFocus_=true;selected_=0;}
 // These are host events, not queued gameplay commands. No focus toggling hack
 // is used to handle a controller hotplug or a world/panel context switch.
 void focus(bool value){bump();if(controller_->view().focused==value)controller_->releaseInput();else controller_->focus(value);sync();release();}
 void pause(bool value){bump();if(controller_->view().paused==value)controller_->releaseInput();else controller_->pause(value);sync();release();}
 void resize(int width,int height){Panel::Layout::fit(width,height,selected_);bump();controller_->releaseInput();width_=width;height_=height;sync();release();}
 //091 Host-only automatic checkpoint. Same token/owner/write path as F5;
 // never retries a blocked writer or acts inside a discard confirmation.
 // Suspension is allowed: no gameplay command or focus spoof is required.
 Outcome automaticCheckpoint(Controller::Fault fault=Controller::Fault::None){
  const auto state=controller_->view();
  if(!state.dirty||state.blocked||confirming_)return {Kind::Fenced};
  bump();
  try{
   auto result=controller_->checkpoint(fault);sync();release();
   return {Kind::Interface,std::move(result)};
  }catch(const std::exception&e){
   sync();release();Outcome out;out.kind=Kind::Failure;
   out.result.code=Controller::Code::Refused;out.result.message=e.what();return out;
  }
 }
 Outcome activate(Panel::Stamp stamp,size_t index,Controller::Fault fault=Controller::Fault::None){
  if(!current(stamp))return {Kind::Rejected};
  auto view=panel();bump();
  if(index>=view.buttons.size()||!view.buttons[index].enabled){controller_->releaseInput();sync();release();return {Kind::Rejected};}
  return perform(view.buttons[index],fault);
 }
 Outcome tick(const Frame&f){
  validate(f);if(!current(f.stamp))return {Kind::Rejected};
  auto view=panel();bump();sync();
  if(seenDevice_&&f.pad.device!=device_){
   controller_->releaseInput();device_=f.pad.device;controls_.begin(f.pad,f.dt);sync();release();return {Kind::Fenced};
  }
  seenDevice_=true;device_=f.pad.device;controls_.begin(f.pad,f.dt);
  if(!released_){
   if(!neutral(f))return {Kind::Fenced};
   released_=true;previous_={};previousLeft_=false;
   // A neutral frame arms079 without simulating. While paused/blocked there is
   // no need to arm gameplay: storage/recovery/resume buttons remain reachable.
   auto state=controller_->view();
   if(survey_.open){controller_->neutralInterface();return {Kind::Fenced};}
   if(!survey_.open&&state.focused&&!state.paused&&!state.blocked){auto result=controller_->frame({state.generation,f.dt,0,0,false,false});sync();return {Kind::Fenced,std::move(result)};}
   return {Kind::Fenced};
  }
  const auto&k=f.keys;const auto&m=f.mouse;
  //158 PC room aim follows actual activity, not an idle OS cursor. This does
  // not change the established outdoor pointer policy.
  if((k.left&&!previous_.left)||(k.right&&!previous_.right)||(k.tool&&!previous_.tool)||(k.toggle&&!previous_.toggle))controls_.activity(pc::Mode::Keys);
  if(m.present&&((roomPointerKnown_&&(m.x!=roomPointerX_||m.y!=roomPointerY_))||(m.left&&!previousLeft_)))controls_.activity(pc::Mode::Mouse);
  roomPointerKnown_=m.present;roomPointerX_=m.x;roomPointerY_=m.y;
  bool pauseEdge=(k.pause&&!previous_.pause)||controls_.edges[9];
  bool tabEdge=false; //202 Tab/Select belong to inventory, not a parallel menu.
  bool actionsEdge=(k.actions&&!previous_.actions)||controls_.edges[2];
  bool packEdge=(k.pack&&!previous_.pack)||(k.tab&&!previous_.tab)||controls_.edges[8];
  bool bookEdge=(k.book&&!previous_.book)||controls_.edges[10];
  bool backEdge=(k.context&&!previous_.context)||(k.toggle&&!previous_.toggle)||controls_.edges[1];
  int page=(k.right&&!previous_.right?1:0)-(k.left&&!previous_.left?1:0);
  bool saveEdge=(k.save&&!previous_.save);
  //250 Emisor del viaje pagado (warp a pantalla completa): 1=contacto, 2=abordaje en seco, 3=liquidar.
  //286 4=retirarse tras ganar una fase (withdraw sin encadenar ni descender).
  bool contactKeyEdge=(k.one&&!previous_.one),boardingKeyEdge=(k.two&&!previous_.two),settleKeyEdge=(k.three&&!previous_.three),withdrawKeyEdge=(k.four&&!previous_.four);
  bool choose=(k.enter&&!previous_.enter)||(k.primary&&!previous_.primary)||controls_.edges[0];
  bool click=m.present&&m.left&&!previousLeft_;
  int nav=(k.down&&!previous_.down?1:0)-(k.up&&!previous_.up?1:0);
  if(controls_.nav==2)++nav;else if(controls_.nav==-2)--nav;
  if(controls_.nav==1)++page;else if(controls_.nav==-1)--page;
  bool eraseEdge=k.erase&&!previous_.erase,enterNameEdge=k.enter&&!previous_.enter,primaryNameEdge=k.primary&&!previous_.primary;
  previous_=k;previousLeft_=m.left;
  if(!view.state.focused)return {Kind::Fenced};
  if(survey_.open){
   if(pauseEdge)return perform({view.state.paused?Panel::Kind::Resume:Panel::Kind::Pause,"",true},Controller::Fault::None);
   if(saveEdge)return perform({Panel::Kind::Checkpoint,"",true},Controller::Fault::None);
   if(backEdge||tabEdge)return perform({Panel::Kind::SurveyClose,"",true},Controller::Fault::None);
   if(click){auto hit=view.layout.hit(m.x,m.y,view.buttons.size());if(hit&&view.buttons[*hit].enabled){selected_=*hit;return perform(view.buttons[*hit],Controller::Fault::None);}}
   if(nav||m.wheel){moveSelection(nav-std::clamp(m.wheel,-64,64),view);return {Kind::Interface};}
   if(choose&&!click&&view.selected<view.buttons.size()&&view.buttons[view.selected].enabled)return perform(view.buttons[view.selected],Controller::Fault::None);
   if(!view.state.paused&&!view.state.blocked)survey_.move(f.dt*102*controls_.moveX(double(k.right)-double(k.left)));
   return {Kind::Interface}; // Never reaches owner frame, tools, travel or cargo.
  }
  if(view.modal=="beaconLog"){
   if(pauseEdge)return perform({view.state.paused?Panel::Kind::Resume:Panel::Kind::Pause,"",true},Controller::Fault::None);
   if(saveEdge)return perform({Panel::Kind::Checkpoint,"",true},Controller::Fault::None);
   if(view.state.paused||view.state.blocked)return {Kind::Fenced};
   if(backEdge||tabEdge||controls_.edges[2])return perform({Panel::Kind::Game,"",true,Controller::Action::BeaconLogClose},Controller::Fault::None);
   if(choose&&!click&&view.selected<view.buttons.size()&&view.buttons[view.selected].enabled)return perform(view.buttons[view.selected],Controller::Fault::None);
   if(nav||m.wheel){moveSelection(nav-m.wheel,view);return {Kind::Interface};}
   if(click){auto hit=view.layout.hit(m.x,m.y,view.buttons.size());if(hit&&view.buttons[*hit].enabled)return perform(view.buttons[*hit],Controller::Fault::None);}
   return {Kind::Interface};
  }
  if(view.modal=="passcode"){
   if(pauseEdge)return perform({view.state.paused?Panel::Kind::Resume:Panel::Kind::Pause,"",true},Controller::Fault::None);
   if(saveEdge)return perform({Panel::Kind::Checkpoint,"",true},Controller::Fault::None);
   if(view.state.paused||view.state.blocked)return {Kind::Fenced};
   if(nav||page){if(!gateChoice_){selected_=0;gateChoice_=true;}else moveSelection(nav?nav:page,view);return {Kind::Interface};}
   int digit=k.one?0:k.two?1:k.three?2:-1;
   if(digit>=0&&view.buttons[size_t(digit)].enabled)return perform(view.buttons[size_t(digit)],Controller::Fault::None);
   if(click){auto hit=view.layout.hit(m.x,m.y,view.buttons.size());if(hit&&view.buttons[*hit].enabled)return perform(view.buttons[*hit],Controller::Fault::None);}
   if(choose&&gateChoice_&&!view.buttons.empty()&&view.buttons[view.selected].enabled)return perform(view.buttons[view.selected],Controller::Fault::None);
   JourneyInput::Frame input{controller_->view().generation,f.dt,0,0,k.enter||k.primary||k.one||k.two||k.three||controls_.sample.buttons[0]||m.left,k.context||controls_.sample.buttons[2]};
   try{auto result=controller_->frame(input);sync();return {Kind::Model,std::move(result)};}catch(const std::exception&e){controller_->releaseInput();sync();release();Outcome out;out.kind=Kind::Failure;out.result.code=Controller::Code::Refused;out.result.message=e.what();return out;}
  }
  if(view.modal=="name"){
   if(pauseEdge)return perform({view.state.paused?Panel::Kind::Resume:Panel::Kind::Pause,"",true},Controller::Fault::None);
   if(tabEdge||controls_.edges[2]||controls_.edges[1])return perform({Panel::Kind::NameCancel,"",true},Controller::Fault::None);
   if(saveEdge)return perform({Panel::Kind::Checkpoint,"",true},Controller::Fault::None);
   if(view.state.paused||view.state.blocked)return {Kind::Fenced};
   if(!f.text.empty()){
    if(!acceptsText())return {Kind::Fenced};try{habitat167::decode(f.text);auto d=view.nameText;if(d.size()+f.text.size()>256)return {Kind::Rejected};d+=f.text;habitat167::decode(d);nameDraft_=std::move(d);return {Kind::Interface};}catch(const std::exception&e){Outcome out;out.kind=Kind::Failure;out.result.message=e.what();return out;}
   }
   if(eraseEdge)return perform({Panel::Kind::NameDelete,"",true},Controller::Fault::None);
   if(enterNameEdge)return perform({Panel::Kind::NameApply,"",!view.namePreview.empty()},Controller::Fault::None);
   if(nav||page||m.wheel){moveSelection(nav?nav:page?page:-m.wheel,view);return {Kind::Interface};}
   if(click){auto hit=view.layout.hit(m.x,m.y,view.buttons.size());if(hit&&view.buttons[*hit].enabled)return perform(view.buttons[*hit],Controller::Fault::None);}
   if((controls_.edges[0]||(primaryNameEdge))&&view.buttons[view.selected].enabled)return perform(view.buttons[view.selected],Controller::Fault::None);
   return {Kind::Interface};
  }
  if(view.modal=="chest"||view.modal=="locker"){
   if(pauseEdge)return perform({view.state.paused?Panel::Kind::Resume:Panel::Kind::Pause,"",true},Controller::Fault::None);
   if(backEdge||tabEdge||controls_.edges[2])return perform({Panel::Kind::Game,"",true,view.modal=="locker"?Controller::Action::LockerClose:Controller::Action::ChestClose},Controller::Fault::None);
   if(saveEdge)return perform({Panel::Kind::Checkpoint,"",true},Controller::Fault::None);
   if(nav){moveSelection(nav,view);return {Kind::Interface};}
   if(click){auto hit=view.layout.hit(m.x,m.y,view.buttons.size());if(hit&&view.buttons[*hit].enabled)return perform(view.buttons[*hit],Controller::Fault::None);}
   if(choose&&view.buttons[view.selected].enabled)return perform(view.buttons[view.selected],Controller::Fault::None);
   return {Kind::Interface}; // book, cargo, world aim and movement never fall through
  }
  if(!bodyTarget_.empty()){
   if(backEdge||tabEdge||pauseEdge)return perform({Panel::Kind::BodyCancel,"",true},Controller::Fault::None);
   if(click){auto hit=view.layout.hit(m.x,m.y,view.buttons.size());if(hit&&view.buttons[*hit].enabled)return perform(view.buttons[*hit],Controller::Fault::None);}
   if(nav){moveSelection(nav,view);return {Kind::Interface};}
   if(choose&&view.buttons[view.selected].enabled)return perform(view.buttons[view.selected],Controller::Fault::None);
   return {Kind::Interface}; // save/tool/book cannot fall through a pending choice
  }
  if(returnBook_.open()){
   if(pauseEdge||backEdge||tabEdge)return perform({Panel::Kind::SignalsClose,"",true},Controller::Fault::None);
   if(page||m.wheel)return perform({page>0||m.wheel<0?Panel::Kind::SignalsNext:Panel::Kind::SignalsPrevious,"",true},Controller::Fault::None);
   if(click){auto hit=view.layout.hit(m.x,m.y,view.buttons.size());if(hit&&view.buttons[*hit].enabled)return perform(view.buttons[*hit],Controller::Fault::None);}
   if(nav){moveSelection(nav,view);return {Kind::Interface};}if(choose&&!click&&view.buttons[view.selected].enabled)return perform(view.buttons[view.selected],Controller::Fault::None);return {Kind::Interface};
  }
  if(orbitMap_.open()){
   if(pauseEdge||backEdge||tabEdge)return perform({Panel::Kind::OrbitClose,"",true},Controller::Fault::None);
   if(page||m.wheel)return perform({page>0||m.wheel<0?Panel::Kind::OrbitNext:Panel::Kind::OrbitPrevious,"",true},Controller::Fault::None);
   if(click){auto point=view.layout.point(m.x,m.y);if(point){if(auto hit=orbitMap_.hit(point->first,point->second)){Panel::Button b{Panel::Kind::OrbitSelect,"",true};b.cargoIndex=int(*hit);return perform(b,Controller::Fault::None);}}auto hit=view.layout.hit(m.x,m.y,view.buttons.size());if(hit&&view.buttons[*hit].enabled)return perform(view.buttons[*hit],Controller::Fault::None);}
   if(nav){moveSelection(nav,view);return {Kind::Interface};}
   if(choose&&!click&&view.buttons[view.selected].enabled)return perform(view.buttons[view.selected],Controller::Fault::None);
   return {Kind::Interface}; // F5/tools/book/pause cannot reach world or save.
  }
  if(atlas_.open()){
   if(pauseEdge||backEdge||tabEdge){Panel::Button b{Panel::Kind::AtlasCommand,"",true};b.cargoIndex=8;return perform(b,Controller::Fault::None);}
   auto command=[&](int id){Panel::Button b{Panel::Kind::AtlasCommand,"",true};b.cargoIndex=id;return perform(b,Controller::Fault::None);};
   if(page)return command(page>0?2:1);
   if(m.wheel)return command(m.wheel>0?1:2);
   if(click){auto point=view.layout.point(m.x,m.y);if(point){if(auto hit=atlas_.hit(point->first,point->second))return command(*hit);}auto hit=view.layout.hit(m.x,m.y,view.buttons.size());if(hit&&view.buttons[*hit].enabled)return perform(view.buttons[*hit],Controller::Fault::None);}
   if(nav){moveSelection(nav,view);return {Kind::Interface};}
   if(choose&&!click&&view.buttons[view.selected].enabled)return perform(view.buttons[view.selected],Controller::Fault::None);
   return {Kind::Interface}; // F5/book/tool/world input cannot reach a game command
  }
  if(gear_.open){
   // Pure modal. F5/tool/context/book/primary in world never reach the owner.
   if(pauseEdge||backEdge||tabEdge)return perform({Panel::Kind::GearBack,"",true},Controller::Fault::None);
   if(page&&gear_.sheet>=0){gear_.turn(JourneyGearBook::work(controller_->journey()),page);return {Kind::Interface};}
   if(m.wheel){if(gear_.sheet>=0)gear_.turn(JourneyGearBook::work(controller_->journey()),-m.wheel);else moveSelection(-m.wheel,view);return {Kind::Interface};}
   if(click){auto hit=view.layout.hit(m.x,m.y,view.buttons.size());if(hit&&view.buttons[*hit].enabled){selected_=*hit;return perform(view.buttons[*hit],Controller::Fault::None);}}
   if(nav){moveSelection(nav,view);return {Kind::Interface};}
   if(choose&&!click&&view.buttons[view.selected].enabled)return perform(view.buttons[view.selected],Controller::Fault::None);
   return {Kind::Interface};
  }
  if(library_.open){
   // A true modal: F5/pause/tools/context/panel clicks cannot fall through.
   if(pauseEdge||backEdge||tabEdge||bookEdge)return bookCommand(-3);
   if(click){auto point=view.layout.point(m.x,m.y);if(point){auto id=library_.hit(controller_->journey().surface().book(),point->first,point->second);if(id)return bookCommand(*id);auto hit=view.layout.hit(m.x,m.y,view.buttons.size());if(hit&&view.buttons[*hit].kind==Panel::Kind::BookClose)return perform(view.buttons[*hit],Controller::Fault::None);}}
   if(library_.sheet<0){if(nav||page||m.wheel){library_.move(nav+page*7-m.wheel);return {Kind::Interface};}if(choose)return bookCommand(library_.selected);}
   return {Kind::Interface};
  }
  if(bookEdge&&!confirming_&&!cargoOpen_&&!view.state.paused&&!view.state.blocked&&controller_->journey().bookReason().empty())return perform({Panel::Kind::BookOpen,"",true},Controller::Fault::None);
  // A destructive confirmation has its own input context; save/pause shortcuts
  // cannot silently replace its explicit confirm/cancel choice.
  if(confirming_){
   if(click){auto hit=view.layout.hit(m.x,m.y,view.buttons.size());if(hit&&view.buttons[*hit].enabled)return perform(view.buttons[*hit],Controller::Fault::None);}
   if(nav){moveSelection(nav,view);return {Kind::Interface};}
   if(choose&&view.buttons[view.selected].enabled)return perform(view.buttons[view.selected],Controller::Fault::None);
   return {Kind::Interface};
  }
  if(pauseEdge)return perform({view.state.paused?Panel::Kind::Resume:Panel::Kind::Pause,"",true},Controller::Fault::None);
  if(view.pauseSheet()){
   // The paused canvas is a modal, including inventory/service backgrounds.
   // Keep original native action indices, shortcut semantics and release fence.
   if(saveEdge)return perform({Panel::Kind::Checkpoint,"",true},Controller::Fault::None);
   if(click){auto hit=view.layout.hit(m.x,m.y,view.buttons.size());if(hit){selected_=*hit;if(view.buttons[*hit].enabled)return perform(view.buttons[*hit],Controller::Fault::None);}return {Kind::Interface};}
   if(nav||m.wheel){moveSelection(nav-std::clamp(m.wheel,-64,64),view);return {Kind::Interface};}
   if(choose&&!click&&view.selected<view.buttons.size()&&view.buttons[view.selected].enabled)return perform(view.buttons[view.selected],Controller::Fault::None);
   return {Kind::Interface};
  }
  if(view.tradeOpen||view.bench.open()){
   // Consume the whole canvas: a disabled control/drag must not reach EVA.
   if(tabEdge||backEdge){for(const auto&b:view.buttons)if(b.kind==Panel::Kind::Game&&(b.action==Controller::Action::ClosePanel||b.action==Controller::Action::CounterClose||b.action==Controller::Action::ExchangeClose||b.action==Controller::Action::SystemsClose)&&b.enabled)return perform(b,Controller::Fault::None);}
   if(saveEdge)return perform({Panel::Kind::Checkpoint,"",true},Controller::Fault::None);
   if(click){auto hit=view.layout.hit(m.x,m.y,view.buttons.size());if(hit){selected_=*hit;if(view.buttons[*hit].enabled)return perform(view.buttons[*hit],Controller::Fault::None);}controller_->releaseInput();sync();release();return {Kind::Interface};}
   if(m.left||m.right){controller_->releaseInput();sync();release();return {Kind::Interface};}
   if(nav||page||m.wheel){moveSelection(nav?nav:page?page:-m.wheel,view);controller_->releaseInput();sync();release();return {Kind::Interface};}
   if(choose&&view.selected<view.buttons.size()&&view.buttons[view.selected].enabled)return perform(view.buttons[view.selected],Controller::Fault::None);
   return {Kind::Interface};
  }
  if(cargoOpen_){
   if(packEdge||tabEdge||controls_.edges[1])return perform({Panel::Kind::CargoClose,"",true},Controller::Fault::None);
   if(saveEdge)return perform({Panel::Kind::Checkpoint,"",true},Controller::Fault::None);
   if(actionsEdge){cargoActions_=!cargoActions_;selected_=4;controller_->releaseInput();sync();release();return {Kind::Interface};}
   if(click){
    if(auto slot=view.cargoHit(m.x,m.y)){cargoSlot_=*slot;cargoActions_=false;selected_=4;controller_->releaseInput();sync();release();return {Kind::Interface};}
    if(auto hit=view.layout.hit(m.x,m.y,view.buttons.size());hit&&view.buttons[*hit].enabled){selected_=*hit;return perform(view.buttons[*hit],Controller::Fault::None);}
   }
   if(m.left||m.right||m.wheel){controller_->releaseInput();sync();release();return {Kind::Interface};}
   if(!cargoActions_){if(nav||page){int count=cargoHold_?32:16;cargoSlot_=size_t((int(cargoSlot_)+page+4*nav+count)%count);controller_->releaseInput();sync();release();return {Kind::Interface};}if(choose){cargoActions_=true;selected_=4;controller_->releaseInput();sync();release();}return {Kind::Interface};}
   if(nav||page){moveSelection(nav?nav:page,view);return {Kind::Interface};}
   if(choose&&view.selected<view.buttons.size()&&view.buttons[view.selected].enabled)return perform(view.buttons[view.selected],Controller::Fault::None);
   return {Kind::Interface}; // No inventory gesture reaches tools, movement or travel.
  }
  if(((k.map&&!previousMap202_)||controls_.edges[3])&&!view.visible()){previousMap202_=true;return perform({JourneyOrbitMap::available(controller_->journey())?Panel::Kind::OrbitOpen:Panel::Kind::AtlasOpen,"",true},Controller::Fault::None);}previousMap202_=k.map;
  if(packEdge&&!view.visible()){for(const auto&b:view.buttons)if(b.kind==Panel::Kind::CargoOpen&&b.enabled)return perform(b,Controller::Fault::None);}
  auto hudPoint=m.present?view.layout.point(m.x,m.y):std::optional<std::pair<double,double>>{};
  if(!view.visible()&&hudPoint&&view.hudControl(hudPoint->first,hudPoint->second)&&(m.left||m.right||m.wheel)){
   if(click&&view.surfaceView&&Panel::hudTool().contains(hudPoint->first,hudPoint->second)){
    try{JourneyInput::Frame input;input.generation=controller_->view().generation;input.dt=f.dt;input.toggle=true;auto result=controller_->frame(input);sync();release();return {Kind::Model,std::move(result)};}
    catch(const std::exception&e){controller_->releaseInput();sync();release();Outcome out;out.kind=Kind::Failure;out.result.code=Controller::Code::Refused;out.result.message=e.what();return out;}
   }
   if(click&&Panel::hudMenu().contains(hudPoint->first,hudPoint->second))return perform({Panel::Kind::Pause,"",true},Controller::Fault::None);
   else if(click&&Panel::hudBag().contains(hudPoint->first,hudPoint->second)){
    for(const auto&b:view.buttons)if(b.kind==Panel::Kind::CargoOpen&&b.enabled)return perform(b,Controller::Fault::None);
    controller_->releaseInput();sync();release();return {Kind::Interface};
   }else{controller_->releaseInput();sync();release();return {Kind::Interface};}
  }
  if(tabEdge&&view.modal=="systems")return perform({Panel::Kind::Game,"",true,Controller::Action::SystemsClose},Controller::Fault::None);
  if(tabEdge){controller_->releaseInput();panelFocus_=!panelFocus_;selected_=0;sync();release();return {Kind::Interface};}
  if(saveEdge)return perform({Panel::Kind::Checkpoint,"",true},Controller::Fault::None);
  //238 ddc/xdc flow: no TRANSITO LOCAL card, no cancel. The warp plays as a
  //full-screen scene; the leg advances on its own clock, Esc still pauses.
  if(view.state.phase==Journey::Phase::Transit||view.state.phase==Journey::Phase::Arrival){
   if(pauseEdge)return perform({view.state.paused?Panel::Kind::Resume:Panel::Kind::Pause,"",true},Controller::Fault::None);
   if(saveEdge)return perform({Panel::Kind::Checkpoint,"",true},Controller::Fault::None);
   if(view.state.paused||view.state.blocked)return {Kind::Fenced};
   if(view.state.phase==Journey::Phase::Arrival){
    //238 xdc: auto-accept at the scene boundary. The synthetic button is never
    //projected or painted (Panel::Kind::Game + AcceptArrival); perform() turns it
    //into an ordinary boundary command (checkpoint first when dirty), never a panel.
    Panel::Button accept{Panel::Kind::Game,"Aceptar llegada",true,Controller::Action::AcceptArrival};
    return perform(accept,Controller::Fault::None);
   }
   //250 El trayecto pagado con asalto en curso SÍ consume input: los mismos
   //ejes del vuelo (guiñada/cabeceo) y el FUEGO (primary=láser, contexto=misil,
   //clics del mundo como en vuelo). El reloj del trayecto se congela en el
   //controlador mientras el asalto viva; sin asalto el warp sigue inerte (238).
   const bool sortie=bool(controller_->journey().legAir());
   double x=0,y=0;bool a=false,b=false;
   if(sortie){
    x=controls_.moveX(double(k.right)-double(k.left));
    y=double(k.down)-double(k.up);
    if(controls_.sample.device>=0){double axis=controls_.sample.axes[1];if(std::abs(axis)>.28)y+=axis;y+=controls_.sample.buttons[13]-controls_.sample.buttons[12];}
    y=std::clamp(y,-1.,1.);
    auto point=m.present?view.layout.worldPoint(m.x,m.y):std::optional<std::pair<double,double>>{};
    const bool worldPointer=point&&point->first>=0&&point->first<674&&point->second>=0&&point->second<445;
    a=k.primary||controls_.sample.buttons[0]||(worldPointer&&m.left);
    b=k.context||controls_.sample.buttons[2]||(worldPointer&&m.right);
   }
   //250 Emisión por teclado del viaje pagado (sin panel: el warp sigue a
   //full-screen): 1=armar contacto (no-op si ya está), 2=abordaje en seco,
   //3=liquidar (won/lost tomados del resultado; boarded tras la ventana de
   //abordaje; retired en alarma en seco). 286: 3 tras ganar con la
   //siguiente pendiente = «Siguiente» (encadena); 4 = «Retirarse».
   //Las puertas del controlador revalidan.
   if(contactKeyEdge)return perform({Panel::Kind::Game,"",true,Controller::Action::AlcaudonContact},Controller::Fault::None);
   if(boardingKeyEdge)return perform({Panel::Kind::Game,"",true,Controller::Action::BeginBoarding},Controller::Fault::None);
   if(withdrawKeyEdge){
    //286 withdraw (contact_art.js): sólo con la fase ganada en result/won;
    //liquida el won conservando la fase, sin encadenar la siguiente ni descender.
    if(controller_->journey().airPhaseWon()){
     Panel::Button settle{Panel::Kind::Game,"",true,Controller::Action::SettleLeg};settle.id="wonWithdraw";return perform(settle,Controller::Fault::None);
    }
   }
   if(settleKeyEdge){
    std::string outcome="retired";
    if(const auto*air=controller_->journey().legAir()){
     if(air->phase=="stationLanding"){sync();Outcome out;out.kind=Kind::Model;return out;} //280: en pleno descenso no se liquida (ni retired)
     if(air->phase=="result"){
      outcome=air->result;
      //286 finish con siguiente pendiente (flight_scene.js): encadena en el mismo trayecto.
      if(outcome=="won"&&controller_->journey().airNextPhase())outcome="wonContinue";
     }
     else if(air->phase=="boarding")outcome="boarded";
    }
    Panel::Button settle{Panel::Kind::Game,"",true,Controller::Action::SettleLeg};settle.id=outcome;return perform(settle,Controller::Fault::None);
   }
   JourneyInput::Frame input{controller_->view().generation,f.dt,x,y,a,b};
   try{auto result=controller_->frame(input);sync();return {Kind::Model,std::move(result)};}
   catch(const std::exception&e){controller_->releaseInput();sync();release();Outcome out;out.kind=Kind::Failure;out.result.code=Controller::Code::Refused;out.result.message=e.what();return out;}
  }
  const bool overPanel=view.visible()&&m.present&&view.layout.panel(m.x,m.y);
  if(overPanel&&(m.left||m.right||m.wheel)){
   if(m.wheel)moveSelection(-m.wheel,view);
   if(click){auto hit=view.layout.hit(m.x,m.y,view.buttons.size());if(hit){selected_=*hit;if(view.buttons[*hit].enabled)return perform(view.buttons[*hit],Controller::Fault::None);}}
   // A drag starting on disabled/empty UI must not become a world action when
   // it leaves the panel. Revoke even though no economic action was accepted.
   controller_->releaseInput();sync();release();return {Kind::Interface};
  }
  if(panelFocus_||cargoOpen_||view.modal=="systems"){
   if(nav){moveSelection(nav,view);return {Kind::Interface};}
   if(choose&&view.buttons[view.selected].enabled)return perform(view.buttons[view.selected],Controller::Fault::None);
   return {Kind::Interface};
  }
  if(view.state.paused||view.state.blocked)return {Kind::Fenced};
  double x=controls_.moveX(double(k.right)-double(k.left));
  double y=double(k.down)-double(k.up);
  if(controls_.sample.device>=0){double axis=controls_.sample.axes[1];if(std::abs(axis)>.28)y+=axis;y+=controls_.sample.buttons[13]-controls_.sample.buttons[12];}
  y=std::clamp(y,-1.,1.);
  // Mouse primary/context work only over the letterboxed world rectangle.
  auto point=m.present?view.layout.worldPoint(m.x,m.y):std::optional<std::pair<double,double>>{};
  const bool worldPointer=point&&point->first>=0&&point->first<674&&point->second>=0&&point->second<445;
  bool a=k.primary||controls_.sample.buttons[0]||(worldPointer&&m.left);
  bool b=k.context||controls_.sample.buttons[2]||(worldPointer&&m.right);
  JourneyInput::Frame input{controller_->view().generation,f.dt,x,y,a,b};
  if(view.state.phase==Journey::Phase::Return||(view.state.phase==Journey::Phase::Flight&&controller_->journey().surfaceActive())){
   // Space/A jump (or ship primary); C/RB/left mouse sustained tool; Q/B toggle;
   // right stick aims weapons. No mouse press can silently become a jump.
   input.a=k.primary||controls_.sample.buttons[0];
   input.tool=k.tool||controls_.sample.buttons[5]||(worldPointer&&m.left);
   input.toggle=k.toggle||controls_.sample.buttons[1];
   input.pad=controls_.sample.device>=0&&(controls_.sample.buttons[5]||std::hypot(controls_.sample.axes[2],controls_.sample.axes[3])>.22||!worldPointer);
   bool room=controller_->journey().surfaceActive()&&controller_->journey().surface().rooms()&&controller_->journey().surface().rooms()->inside;
   if(room)input.pad=controls_.sample.device>=0&&controls_.mode==pc::Mode::Pad;
   input.pointer=worldPointer&&!input.pad&&(!room||controls_.mode==pc::Mode::Mouse);
   if(input.pointer){input.aimX=point->first;input.aimY=point->second;}
   else if(input.pad){input.aimX=controls_.sample.axes[2];input.aimY=controls_.sample.axes[3];}
  }
  try{auto result=controller_->frame(input);sync();return {Kind::Model,std::move(result)};}
  catch(const std::exception&e){controller_->releaseInput();sync();release();Outcome out;out.kind=Kind::Failure;out.result.code=Controller::Code::Refused;out.result.message=e.what();return out;}
 }
};
} // namespace vy::expedition

#pragma once
#include "journey_repository.hpp"
#include "journey_input.hpp"
#include "encounter_score.hpp" //251 Tablero de cues del encuentro (encounter_score.js): hoja CPU pura
#include "morph_sequence.hpp" //256 Rig morph Alondra<->Alcaudón (encounter_score.js/flight_rig.js 1.8.1): cue sheet verbatim
#include "journey_ground_view.hpp"
#include "journey_uproot_feedback.hpp"

namespace vy::expedition {
//079 Headless consumer of078, NOT an enabled App scene or another resource owner.
// Owns the single Journey and its exact repository revision; callers cannot pass
// arbitrary tokens, mutate children, replace native stock or install callbacks.
class JourneyController {
 JourneyRepository repository_;
 std::unique_ptr<Journey>live_;
 std::string token_;
 JourneyInput input_;
 JourneyUprootFeedback uproot_; //133 reusable pre-tick cut bits only; never archive authority.
 bool dirty_=false,blocked_=false;uint64_t feedbackStep_=0; //129 local presentation delivery token, never archived/command authority.
public:
 enum class Durability {Unknown,Confirmed,Uncertain};
 enum class Code {NoEffect,InputFenced,Applied,Refused,NeedsCheckpoint,AwaitingArrival,Saved,PublishedUncertain,Reloaded};
 enum class Recovery {KeepLocal,DiscardLocal};
 enum class Action {Jump,BeginReturn,BeginTransit,CancelTransit,AcceptArrival,AcceptDeparture,DockAgain,
                    ClosePanel,ExchangeOpen,ExchangeClose,EnvironmentOpen,EnvironmentClose,
                    VendKit,Recycle,Upgrade,Liner,Mill,BuyCore,CargoSend,CargoWithdraw,CargoMatch,CargoFavoriteEva,CargoFavoriteHold,SystemsOpen,SystemsClose,ReactorInstall,ReactorRecharge,RecoveryNext,RecoveryCollect,ActivateInitialSurface,BookRead,CounterOpen,CounterClose,BuyLot,BuyMetal,RecoverySelect,HabitatFound,GateAnswer,ChestOpen,ChestClose,ChestTake,LockerOpen,LockerClose,LockerTake,LockerPut,LockerFavorite,LockerFavoriteEva,NameOpen,NameClose,NameApply,BeaconLogClose,AlcaudonInstall,BuyAlcaudon,ShipyardPage,AlcaudonContact,SettleLeg,BeginBoarding};
 using Fault=JourneyRepository::Fault;
 struct Command {
  std::string habitatText; //167 bounded typed name only, never generic paths/JSON.
  double habitatOffset=0;
  Action action=Action::ClosePanel;uint64_t generation=0,serial=0;
  std::string id,batch="all";int soil=4;int cargoIndex=0,cargoQty=1;uint64_t recoveryId=0;int bookId=-1;std::optional<signals::Key>recoveryKey;
 };
 struct Result {
  struct MaterialRemoval {int x=0,y=0,item=-1;}; //130 confirmed plant-removal fact, not a reward claim.
  struct GroundFeedback {bool tick=false,boot=false,jump=false,land=false,excavated=false,firing=false;int tile=0,bootTile=0;double elapsed=0;uint64_t generation=0,sequence=0;std::optional<drill::Target>brokenTile;std::optional<size_t>cutTree;std::optional<MaterialRemoval>plantRemoved;JourneyUprootFeedback::Batch uprooted;
  //241 Aditivo (audio): medio, arma, encuentro y caída; nunca serializado.
  bool lavaEntry=false,inLava=false,inWater=false,weaponFired=false,weaponLocked=false,weaponReady=false;int fallHit=0,combatWarnings=0,combatShots=0,pickupsItem=0,pickupsHeart=0,shieldCue=0,kills=0,hits=0,walls=0;
  //242 Aditivo (audio): bed drillBeam (progreso/pan 1.8.1) y pulso del rover de ruedas (robotBeam); nunca serializado.
  double drillProgress=0,drillPan=0;int wheelPulses=0,dronePulses=0;};
  selene201::Delivery selene;
  beacon199::Delivery beacon;std::string trailHeading;
  watchroom::Events roomEvents;
  GroundFeedback ground;
  Code code=Code::NoEffect;bool published=false,durable=false,recovered=false,pageRead=false;int discoveries=0;
  bool vendKit=false,toolSwitched=false,habitatFound=false; //241 Aditivo (audio): acción aplicada discriminada.
  std::string message;int amount=0;supply::MillResult mill;
  //251 Aditivo (audio): cues del encuentro 1.6.7/1.8.1 (encounter_score.js) del
  //viaje pagado — literal-cues (acRay/acSeeker/acIncoming/reactorBurst/acImpact,
  //boardApproach/boardClamp/boardTransfer/manifestSeal). Nunca serializado.
  vy::sortie::CueList sortieCues;
 };
 struct View {
  Journey::Phase phase;bool dirty,blocked,focused,paused,armed;
  Durability durability;uint64_t generation,lastCommand;
 };
private:
 //251 Buffer por-frame del tablero del encuentro; se vuelca a Result::sortieCues
 //en el retorno único de frame(). Reutilizado, sin heap por frame.
 vy::sortie::CueList frameCues_{};
 Durability durability_=Durability::Unknown;
 explicit JourneyController(const std::string&directory):repository_(directory){}
 // Written already owns both strings before rename. Move/swap only afterwards;
 // do not allocate an error message or advance the input generation here.
 Result published(JourneyRepository::Written&&written)noexcept{
  Result result;
  result.code=written.durable?Code::Saved:Code::PublishedUncertain;
  result.published=written.published;result.durable=written.durable;
  result.message=std::move(written.warning);
  token_.swap(written.token);dirty_=false;blocked_=false;
  durability_=written.durable?Durability::Confirmed:Durability::Uncertain;
  return result;
 }
 static Result status(Code code,const char*message=""){Result r;r.code=code;r.message=message;return r;}
 static bool boundary(Action a){return a==Action::Jump||a==Action::BeginReturn||a==Action::BeginTransit||a==Action::CancelTransit||a==Action::AcceptArrival||a==Action::AcceptDeparture||a==Action::DockAgain;}
 //248/249: la acción de liquidación/abordaje es la frontera transaccional del libro
 //(inyecta checkpoint propio sobre JourneyRepository::save, rollback verbatim si
 //falla). NO es un boundary clásico: no pre-guarda; el libro es el checkpoint.
 static bool settlementAction(Action a){return a==Action::SettleLeg||a==Action::BeginBoarding;}
 static bool cargoAction(Action a){return a==Action::CargoSend||a==Action::CargoWithdraw||a==Action::CargoMatch||a==Action::CargoFavoriteEva||a==Action::CargoFavoriteHold;}
 bool suitable(Action a)const{
  const auto p=live_->phase();
  if(a==Action::HabitatFound)return p==Journey::Phase::Flight||p==Journey::Phase::Return;
  if(a==Action::GateAnswer)return p==Journey::Phase::Flight||p==Journey::Phase::Return;
  if(a==Action::BeaconLogClose)return p==Journey::Phase::Flight||p==Journey::Phase::Return;
  if(a==Action::NameOpen||a==Action::NameClose||a==Action::NameApply)return p==Journey::Phase::Flight||p==Journey::Phase::Return;
  if(a==Action::LockerOpen||a==Action::LockerClose||a==Action::LockerTake||a==Action::LockerPut||a==Action::LockerFavorite||a==Action::LockerFavoriteEva)return p==Journey::Phase::Flight||p==Journey::Phase::Return;
  if(a==Action::ChestOpen||a==Action::ChestClose||a==Action::ChestTake)return p==Journey::Phase::Flight||p==Journey::Phase::Return;
  if(a==Action::BookRead)return p==Journey::Phase::Flight||p==Journey::Phase::Return;
  if(a==Action::ActivateInitialSurface)return p==Journey::Phase::Flight;
  if(a==Action::RecoveryNext||a==Action::RecoveryCollect||a==Action::RecoverySelect)return p==Journey::Phase::Return||p==Journey::Phase::Flight;
  if(cargoAction(a))return p==Journey::Phase::Flight||p==Journey::Phase::Station||p==Journey::Phase::Return;
  if(a==Action::SystemsOpen||a==Action::SystemsClose||a==Action::ReactorInstall||a==Action::ReactorRecharge||a==Action::AlcaudonInstall)return p==Journey::Phase::Station||p==Journey::Phase::Return;
  if(a==Action::Jump)return p==Journey::Phase::Return;
  if(a==Action::BeginTransit)return p==Journey::Phase::Flight||p==Journey::Phase::Return;
  if(a==Action::CancelTransit)return p==Journey::Phase::Transit;
  if(a==Action::AcceptArrival)return p==Journey::Phase::Arrival;
  if(a==Action::AlcaudonContact||settlementAction(a))return p==Journey::Phase::Flight||p==Journey::Phase::Return||p==Journey::Phase::Transit;
  return p==Journey::Phase::Station;
 }
 Result transition(const Command&c,Fault fault){
  //236: los viajes naturales no se bloquean por un checkpoint previo fallido.
  //Se intenta guardar primero; si no puede confirmarse, el cruce se hace en
  //memoria y el propietario real queda sucio para el siguiente guardado. Nunca
  //se usa como excusa para borrar la partida ni para duplicar recursos.
  bool forced=false;
  if(dirty_&&c.action==Action::BeginTransit){
   try{const auto saved=checkpoint(Fault::None);forced=saved.code!=Code::Saved&&saved.code!=Code::NoEffect;}catch(...){blocked_=false;forced=true;}
  }else if(dirty_&&c.action==Action::AcceptArrival){
   try{const auto saved=checkpoint(Fault::None);forced=saved.code!=Code::Saved&&saved.code!=Code::NoEffect;}catch(...){blocked_=false;forced=true;}
  }else if(dirty_&&(c.action==Action::CancelTransit)){
   //229 (decisión del usuario): cancelar el tránsito autoguarda SIEMPRE.
   checkpoint(Fault::None); // el fallo inyectado por el llamador llega a la frontera, no al autoguardado
   if(durability_==Durability::Uncertain)
    return status(Code::NeedsCheckpoint,"Partida no confirmada en disco; revisa y reintenta la cancelación/llegada");
  }else if(dirty_&&c.action!=Action::Jump)return status(Code::NeedsCheckpoint,"Checkpoint current changes before changing journey phase");
  if(forced){
   input_.fence();
   //238 Atomic in-memory crossing: the same encode/decode validation the
   //repository boundary uses, applied to a disposable candidate. The real
   //owner only swaps in on success; nothing reaches disk, so the previous
   //durable bytes stay exactly as they were.
   try{
    auto candidate=JourneyArchive::decode(JourneyArchive::encode(*live_));
    bool ok=false;
    if(c.action==Action::BeginTransit){candidate->beginTransit(c.id);ok=true;}
    else ok=candidate->acceptArrival();
    if(!ok)return status(Code::Refused,"La llegada no esta disponible todavia");
    live_.swap(candidate);
    dirty_=true;blocked_=false;durability_=Durability::Uncertain;
    Result r;r.code=Code::Applied;r.published=false;r.durable=false;r.message="Viaje sin guardado confirmado; la partida sigue sucia";return r;
   }catch(const std::exception&e){
    blocked_=false;dirty_=true;durability_=Durability::Uncertain;return status(Code::Refused,e.what());
   }
  }
  input_.fence(); // also fences unsuccessful attempts; before any possible rename
  try{
   JourneyRepository::Written written;
   switch(c.action){
    case Action::Jump:written=JourneyTransaction::jumpInto(live_,repository_,token_,c.id,fault);break;
    case Action::BeginReturn:written=JourneyTransaction::returnInto(live_,repository_,token_,fault);break;
    case Action::BeginTransit:written=JourneyTransaction::beginTransitInto(live_,repository_,token_,c.id,fault);break;
    case Action::CancelTransit:written=JourneyTransaction::cancelTransitInto(live_,repository_,token_,fault);break;
    case Action::AcceptArrival:written=JourneyTransaction::arriveInto(live_,repository_,token_,fault);break;
    case Action::AcceptDeparture:written=JourneyTransaction::acceptDepartureInto(live_,repository_,token_,fault);break;
    case Action::DockAgain:written=JourneyTransaction::dockAgainInto(live_,repository_,token_,fault);break;
    default:return status(Code::Refused,"Not a journey boundary");
   }
   if(!written.published){Result r;r.code=Code::Refused;r.message=std::move(written.warning);return r;}
   return published(std::move(written));
  }catch(...){blocked_=true;throw;}
 }
public:
 JourneyController(const JourneyController&)=delete;JourneyController&operator=(const JourneyController&)=delete;
 static std::unique_ptr<JourneyController>create(const std::string&directory,const std::string&native,Fault fault=Fault::None){
  auto out=std::unique_ptr<JourneyController>(new JourneyController(directory));
  auto candidate=Journey::open(native);auto written=out->repository_.save(*candidate,{},fault);
  out->live_.swap(candidate);out->published(std::move(written));return out;
 }
 static std::unique_ptr<JourneyController>resume(const std::string&directory){
  auto out=std::unique_ptr<JourneyController>(new JourneyController(directory));auto loaded=out->repository_.load();
  out->live_.swap(loaded.session);out->token_.swap(loaded.token);return out;
 }
 const Journey&journey()const{return *live_;}
 //254 Dev banco (DEV ENTRY ONLY): concesión en memoria ANTES del primer frame
 //(entrada a la expedición). Cierra la entrada al primer frame; no es para
 //vuelo en marcha. Ver dev_banco.hpp.
 Journey&journeyMut(){return *live_;}
 View view()const{return {live_->phase(),dirty_,blocked_,input_.focused(),input_.paused(),input_.armed(),durability_,input_.generation(),input_.lastCommand()};}
 //254 Dev banco (entrada): si lo marcado concede algo, la expedición debe
 //publicarse como sucia para que F5/autoguardado persistent el cambio.
 void devMarkDirty(){dirty_=true;}
 //080 Device/context changes may revoke queued input without toggling real focus.
 //164 Arm a verified neutral modal frame WITHOUT advancing the owner.
 void neutralInterface(){if(!blocked_)input_.sample({input_.generation(),.000001,0,0,false,false});}
 void releaseInput(){input_.fence();}
 void focus(bool value){input_.focus(value);}
 void pause(bool value){input_.pause(value);}
 // Explicit checkpoint. Failure freezes further gameplay, but keeps current live
 // resources/modal and old token for a retry. Never reload or reconstruct native
 // as an implicit response to IO/corruption/conflict. No stale-token overwrite.
 Result checkpoint(Fault fault=Fault::None){
  if(!dirty_&&!blocked_&&durability_==Durability::Confirmed)return status(Code::NoEffect);
  input_.fence();
  try{auto written=repository_.save(*live_,token_,fault);return published(std::move(written));}
  catch(...){blocked_=true;throw;}
 }
 Result recover(Recovery choice=Recovery::KeepLocal){
  if((dirty_||blocked_)&&choice!=Recovery::DiscardLocal)return status(Code::Refused,"Explicit discard of local state required");
  input_.fence();
  try{
   auto loaded=repository_.load(); // all allocation/validation before replacing owner/token
   Result result;result.code=Code::Reloaded;
   live_.swap(loaded.session);token_.swap(loaded.token);dirty_=blocked_=false;
   durability_=Durability::Unknown; // reading bytes is NOT a directory fsync
   return result;
  }catch(...){blocked_=true;throw;}
 }
 Result frame(const JourneyInput::Frame&frame){
  frameCues_ = vy::sortie::CueList{}; //251 los cues obsoletos nunca cruzan un frame
  // Validate framing even when blocked; sample may update only ephemeral input.
  auto sample=input_.sample(frame);
  if(blocked_)return status(Code::Refused,"Storage recovery required before gameplay");
  if(sample.kind!=JourneyInput::Kind::Ready)return status(Code::InputFenced);
  const auto phase=live_->phase();
  if(phase==Journey::Phase::Arrival)return status(dirty_?Code::NeedsCheckpoint:Code::AwaitingArrival,dirty_?"Llegada pendiente: Enter guarda y acepta (F5 solo guarda)":"Llegada lista: Enter acepta");
  if(live_->modal()=="beaconLog"||live_->modal()=="systems"||live_->modal()=="chest"||live_->modal()=="locker"||live_->modal()=="name")return status(Code::NoEffect);
  if(phase==Journey::Phase::Station&&live_->station().holding())return status(Code::NoEffect);

  // Conservative dirty marking precedes any potentially allocating owner action.
  // A refused action/error may leave dirty=true even when durable bytes are equal.
  dirty_=true;bool seleneSeen=live_->surfaceActive()&&live_->surface().selene()&&live_->surface().selene()->seen;bool beaconSaid=live_->surfaceActive()&&live_->surface().beacon()&&live_->surface().beacon()->site.said;
  if(phase==Journey::Phase::Return||(phase==Journey::Phase::Flight&&live_->surfaceActive())){
   bool active=live_->surfaceActive();const auto&ship=phase==Journey::Phase::Return?live_->returning().trajectory().ship():live_->flight().ship();
   // A landed return B enters the existing full owner; never the historical
   // flight context. Held actions are disjoint from jump/flight primary edges.
   if(active&&(live_->surface().roomGate()||([&]{auto v=live_->surface();if(!v.rooms()||!v.rooms()->inside||v.roomChest()>=0)return false;const auto&g=v.rooms()->guards.at(size_t(v.rooms()->inside->site));return g.hp>0&&g.answer.empty();})())){
    surface::TickInput i;i.dt=sample.dt;i.gateEnabled=true;i.gateInput.keyHeld=frame.a||frame.b||frame.tool||frame.toggle||std::abs(frame.x)>.18||std::abs(frame.y)>.18;
    const auto&d=live_->surface().roomGate();if(!d||(!d->result.empty()&&d->age+sample.dt>gate::closeAt(*d)))input_.fence();
    auto out=live_->stepSurface(i);Result r;r.code=Code::Applied;r.roomEvents=std::move(out.roomEvents);return r;
   }
   if(sample.b){input_.fence();if(active){auto v=live_->surface();if(v.rooms()&&v.rooms()->inside&&([&]{bool lab=v.ruins()->sites[size_t(v.rooms()->inside->site)].kind=="lab";return std::min(std::abs(v.rooms()->inside->x-(lab?145:137)),std::abs(v.rooms()->inside->x-(lab?280:258)))<=25;})())return status(live_->chestChange(1)>=0?Code::Applied:Code::NoEffect);}auto site=active?selene201::near(live_->surface()):selene201::Event::None;auto signal=active?beacon199::near(live_->surface()):beacon199::Event::None;auto relay=active?notes200::relay(live_->surface()):std::string{};bool ok=live_->surfaceContext();Result r;r.code=ok?Code::Applied:Code::NoEffect;if(ok){r.trailHeading=std::move(relay);if(site!=selene201::Event::None)r.selene={site,input_.generation(),++feedbackStep_};}if(ok&&signal!=beacon199::Event::None)r.beacon={signal,input_.generation(),++feedbackStep_};return r;}
   if(sample.toggle&&active){input_.fence();bool ok=live_->toggleSurfaceTool();auto r=status(ok?Code::Applied:Code::NoEffect);if(ok)r.toolSwitched=true;return r;}
   if(sample.a&&(!active||!live_->surface().access().free())){input_.fence();return status(live_->primary()?Code::Applied:Code::NoEffect);}
   if(active&&ship::accessPhase(ship.phase)){
    auto v=live_->surface();auto c=GroundView::from(v);surface::TickInput i;
    i.generation=input_.generation();i.dt=sample.dt;i.drive=sample.x;i.thrust=std::max(0.,-sample.y);i.swim=sample.y;i.jump=sample.a;
    i.toolHeld=i.fireHeld=sample.heldTool;i.pointer=frame.pointer;i.pad=frame.pad;
    i.width=674;i.height=445;i.followY=300;i.aim.view={c.x-337,c.y,674,445};i.aim.pad=!frame.pointer;
    i.aim.x=frame.aimX;i.aim.y=frame.aimY;i.toolX=wrap(c.x-337+frame.aimX,c.width);i.toolY=c.y+frame.aimY;
    //133 Capture only tool-eligible ticks, BEFORE the authoritative in-place
    // kernel. The fixed result batch below cannot allocate after mining.
    if(i.toolHeld&&v.access().free()&&!(v.encounter().enabled&&v.tool().fire))uproot_.capture(v.vegetation());else uproot_.clear();
    auto known=v.book().data.known.size();auto out=live_->stepSurface(i);Result result;result.code=Code::Applied;
    if(out.seleneEvent!=selene201::Event::None)result.selene={out.seleneEvent,input_.generation(),++feedbackStep_};if(out.beaconEvent!=beacon199::Event::None)result.beacon={out.beaconEvent,input_.generation(),++feedbackStep_};result.roomEvents=std::move(out.roomEvents);result.discoveries=int(live_->surface().book().data.known.size()-known);result.ground={true,out.motion.events.boot,out.motion.events.jump,out.motion.events.land&&out.landAudible,bool(out.tool.excavated),out.tool.firing,out.tool.tile,out.bootTile};result.ground.elapsed=sample.dt;result.ground.generation=input_.generation();result.ground.sequence=++feedbackStep_;result.ground.brokenTile=out.tool.excavated;
    result.ground.lavaEntry=out.lavaEntry;result.ground.inLava=out.inLava;result.ground.inWater=out.inWater;
    result.ground.weaponFired=out.fire.fired;result.ground.weaponLocked=out.fire.fired&&out.fire.locked;result.ground.weaponReady=out.fire.unlocked;
    result.ground.combatWarnings=out.encounter.warnings;result.ground.combatShots=out.encounter.pulses; // foso enemigo (1.8.1 patrol)
    result.ground.pickupsItem=out.encounter.pickupsItem;result.ground.pickupsHeart=out.encounter.pickupsHeart;
    result.ground.fallHit=out.vitals.fallDamage;
    result.ground.shieldCue=out.encounter.shieldCue;
    result.ground.kills=out.encounter.kills;result.ground.hits=out.encounter.hits;result.ground.walls=out.encounter.walls;
    result.ground.drillProgress=out.tool.progress;result.ground.drillPan=out.tool.pan;
    result.ground.wheelPulses=out.encounter.wheelPulses;result.ground.dronePulses=out.encounter.dronePulses;
    result.ground.uprooted=uproot_.finish(live_->surface().world(),live_->surface().vegetation(),out.tool.excavated);
    if(out.tool.loot.changed&&out.tool.harvest){
     const auto&t=*out.tool.harvest;if(t.tree)result.ground.cutTree=t.index;
     else{const auto&p=live_->surface().vegetation().nativePlants.at(t.index);int item=p.drop=="fiber"?9:p.drop=="crystal"?10:-1;if(item>=0)result.ground.plantRemoved=Result::MaterialRemoval{t.x,t.y-1,item};}
    }return result;
   }else live_->stepFlight(sample.dt,sample.x,sample.y);
  }else if(phase==Journey::Phase::Flight){
   if(sample.b)live_->context();else if(sample.a)live_->primary();
   live_->stepFlight(sample.dt,sample.x,sample.y);
  }else if(phase==Journey::Phase::Transit){
   //250 El warp a pantalla completa pasa a ser un combate real durante el
   //trayecto pagado: la escena dispara el asalto en el .55 (como la clave
   //flight_route.js), el piloto vuela con los MISMOS ejes/disparo del vuelo
   //(x/y + primary=láser, contexto=misil) y el reloj del trayecto se congela
   //mientras el asalto no esté liquidado (settleLeg/beginBoarding reanudan).
   const vy::sortie::Command cmd{sample.x,sample.y,sample.a,sample.b};
   //251 Audio del encuentro (encounter_score.js verbatim): snapshot pre-tick y
   //plan post-tick. Sin asalto no hay cues (las piernas pacíficas van mudas,
   //como 1.6.7: sortieSounds sólo corre en fase fly).
   const auto*airBefore=live_->legAir();
   const vy::sortie::Capture pre=airBefore?vy::sortie::sortieCapture(*airBefore):vy::sortie::Capture{};
   const bool sortie=live_->sortieTick(sample.dt,cmd);
   live_->stepTransit(sample.dt,/*suspended=*/sortie);
   if(airBefore){
    if(const auto*after=live_->legAir()){
     if(pre.fly)vy::sortie::sortieSounds(frameCues_,*after,pre,sample.dt);
     else if(pre.boarding)vy::sortie::boardingBeat(frameCues_,pre.age,after->age,vy::ledger::boardTime(/*reduceMotion=*/false));
     //256 Suite morph (1.8.1): morphSeal al confirmar la transformación
     //(arista alert→morph del reloj nativo del trayecto) y el cue sheet
     //[morphWings .25 / morphDrum .50 / morphRail .75 / morphLock .885] en las
     //fracciones verbatim del reloj morph (.9 s del trayecto, NO el RIG_TIME
     //3.6 s de la cinemática — pacing de ronda-250, decision del port).
     if(pre.phase=="alert"&&after->phase=="morph")
      frameCues_.play("morphSeal",vy::alcaudon::SEAL_BEAT.level,vy::alcaudon::SEAL_BEAT.pan);
     if(pre.phase=="morph"){
      //morph→fly resetea age a 0: el límite superior del reloj es MORPH_SECONDS.
      const double morphNext=std::min(after->phase=="morph"?after->age:vy::sortie::MORPH_SECONDS,vy::sortie::MORPH_SECONDS);
      vy::alcaudon::morphBeat(frameCues_,pre.age,std::max(morphNext,pre.age),vy::sortie::MORPH_SECONDS);
     }
    }
   }
   if(!sortie&&live_->phase()==Journey::Phase::Arrival){input_.fence();auto r=status(Code::NeedsCheckpoint);r.sortieCues=frameCues_;frameCues_=vy::sortie::CueList{};return r;} //251 no perder los bordes del último tick
  }else{
   Result r;r.code=Code::Applied;r.message=live_->stepStation(sample.dt,sample.x,sample.a,sample.b,sample.heldTool);
   if(live_->phase()==Journey::Phase::Station&&live_->station().fortress())r.roomEvents=live_->station().drainFortEvents(); //285 cues F0 (watchroom::Events)
   return r;
  }
  Result result;result.code=Code::Applied;if(!seleneSeen&&live_->surfaceActive()&&live_->surface().selene()&&live_->surface().selene()->seen)result.selene={selene201::Event::Found,input_.generation(),++feedbackStep_};if(!beaconSaid&&live_->surfaceActive()&&live_->surface().beacon()&&live_->surface().beacon()->site.said)result.beacon={beacon199::Event::Snow,input_.generation(),++feedbackStep_};result.sortieCues=frameCues_;frameCues_=vy::sortie::CueList{};return result;
 }
 Result execute(const Command&c,Fault fault=Fault::None){
  // Bounded, typed UI payload. No arbitrary JSON/resources/path/token imports.
  if(c.habitatText.size()>256||c.id.size()>64||c.batch.size()>32||c.soil<0||c.soil>8)return status(Code::Refused,"Invalid command payload");
  switch(c.action){
   case Action::Jump:case Action::BeginReturn:case Action::BeginTransit:case Action::CancelTransit:case Action::AcceptArrival:case Action::AcceptDeparture:case Action::DockAgain:
   case Action::ClosePanel:case Action::ExchangeOpen:case Action::ExchangeClose:case Action::EnvironmentOpen:case Action::EnvironmentClose:
   case Action::CargoSend:case Action::CargoWithdraw:case Action::CargoMatch:case Action::CargoFavoriteEva:case Action::CargoFavoriteHold:
   case Action::BeaconLogClose:case Action::NameOpen:case Action::NameClose:case Action::NameApply:
   case Action::LockerOpen:case Action::LockerClose:case Action::LockerTake:case Action::LockerPut:case Action::LockerFavorite:case Action::LockerFavoriteEva:
   case Action::HabitatFound:case Action::GateAnswer:case Action::ChestOpen:case Action::ChestClose:case Action::ChestTake:
   case Action::BookRead:case Action::ActivateInitialSurface:case Action::RecoveryNext:case Action::RecoveryCollect:case Action::RecoverySelect:
   case Action::SystemsOpen:case Action::SystemsClose:case Action::ReactorInstall:case Action::ReactorRecharge:case Action::AlcaudonInstall:case Action::BuyAlcaudon:case Action::ShipyardPage:
   case Action::AlcaudonContact:case Action::SettleLeg:case Action::BeginBoarding:
   case Action::VendKit:case Action::Recycle:case Action::Upgrade:case Action::Liner:case Action::Mill:case Action::BuyCore:case Action::CounterOpen:case Action::CounterClose:case Action::BuyLot:case Action::BuyMetal:break;
   default:return status(Code::Refused,"Unknown journey action");
  }
  if(cargoAction(c.action)&&(c.cargoIndex<0||c.cargoIndex>=32||(c.cargoQty!=1&&c.cargoQty!=10&&c.cargoQty!=64)))return status(Code::Refused,"Invalid cargo command");
  if(c.action==Action::HabitatFound&&(!std::isfinite(c.habitatOffset)||std::abs(c.habitatOffset)>174||c.cargoIndex<0||c.cargoIndex>=16))return status(Code::Refused,"Invalid habitat command");
  if(c.action==Action::BookRead&&!Inventory::item(c.bookId))return status(Code::Refused,"Invalid field book entry");
  if(c.action==Action::ReactorInstall&&(c.cargoIndex<0||c.cargoIndex>=16))return status(Code::Refused,"Invalid reactor slot");
  if(c.action==Action::AlcaudonInstall&&(c.cargoIndex<0||c.cargoIndex>=16))return status(Code::Refused,"Invalid AC-01 slot");
  if(c.action==Action::ShipyardPage&&(c.cargoIndex<0||c.cargoIndex>1))return status(Code::Refused,"Invalid shipyard page");
  if(c.action==Action::SettleLeg&&c.id!="won"&&c.id!="wonContinue"&&c.id!="wonWithdraw"&&c.id!="retired"&&c.id!="lost"&&c.id!="boarded") //286: wonContinue=finish/encadenar, wonWithdraw=retirarse con la fase ganada
   return status(Code::Refused,"Invalid settlement outcome");
  if(blocked_)return status(Code::Refused,"Storage recovery required before gameplay");
  if(!input_.command(c.generation,c.serial))return status(Code::InputFenced);
  if(!suitable(c.action))return status(Code::Refused,"Action does not belong to the current journey phase");
  if(c.action==Action::Jump){auto why=live_->jumpReason(c.id);if(!why.empty())return status(Code::Refused,("Salto: "+why).c_str());}
  if(c.action==Action::BeginTransit){
   auto presence=live_->orbit();
   if(!presence)return status(Code::Refused,"Physical linked orbit required");
   auto system=catalog::originSystem(presence->systemSeed,presence->stellar);
   if((!system.yard||system.yard->id!=c.id)&&!live_->bodyTravelReason(c.id).empty())return status(Code::Refused,"Natural destination unavailable or not integrated");
  }
  if(live_->modal()=="passcode"&&c.action!=Action::GateAnswer)return status(Code::Refused,"Custodian channel active");
  if(c.action==Action::GateAnswer){
   if(live_->modal()!="passcode"||c.cargoIndex<0||c.cargoIndex>2)return status(Code::Refused,"Invalid passcode choice");
   const auto&d=*live_->surface().roomGate();if(!d.armed||!d.result.empty()||d.age<gate::readyAt(d))return status(Code::Refused,"Channel not armed");
   dirty_=true;surface::TickInput i;i.dt=.000001;i.gateEnabled=true;i.gateInput.digits[size_t(c.cargoIndex)]=true;
   input_.fence();auto out=live_->stepSurface(i);Result r;r.code=Code::Applied;r.roomEvents=std::move(out.roomEvents);return r;
  }
  if(live_->modal()=="beaconLog"&&c.action!=Action::BeaconLogClose)return status(Code::Refused,"Close field log first");
  if(c.action==Action::BeaconLogClose){input_.fence();return status(live_->modal()=="beaconLog"&&live_->surfaceContext()?Code::Applied:Code::Refused);}
  bool nameAction=c.action==Action::NameOpen||c.action==Action::NameClose||c.action==Action::NameApply;
  if(live_->modal()=="name"&&(!nameAction||c.action==Action::NameOpen))return status(Code::Refused,"Close N01 name editor first");
  if(nameAction){if(c.habitatText.size()>256||(!live_->modal().empty()&&live_->modal()!="name"))return status(Code::Refused,"Invalid name command/modal");input_.fence();int op=c.action==Action::NameOpen?1:c.action==Action::NameClose?0:2;bool ok=live_->nameChange(op,c.habitatText);if(ok&&op==2)dirty_=true;return status(ok?Code::Applied:Code::Refused);}
  bool lockerAction=c.action==Action::LockerOpen||c.action==Action::LockerClose||c.action==Action::LockerTake||c.action==Action::LockerPut||c.action==Action::LockerFavorite||c.action==Action::LockerFavoriteEva;
  if(live_->modal()=="locker"&&(!lockerAction||c.action==Action::LockerOpen))return status(Code::Refused,"Close N01 locker first");
  if(lockerAction){
   if(!live_->modal().empty()&&live_->modal()!="locker")return status(Code::Refused,"Close other modal first");
   int op=c.action==Action::LockerOpen?1:c.action==Action::LockerClose?0:c.action==Action::LockerTake?2:c.action==Action::LockerPut?3:c.action==Action::LockerFavorite?4:5;
   if(c.cargoIndex<0||c.cargoIndex>=16||c.cargoQty<1||c.cargoQty>64)return status(Code::Refused,"Invalid locker command");
   input_.fence();int n=live_->lockerChange(op,c.cargoIndex,c.cargoQty);Result r;r.code=n<0?Code::Refused:Code::Applied;r.amount=std::max(0,n);if(n>=0&&op!=0)dirty_=true;return r; // Closing only changes the ephemeral modal.
  }
  if(live_->modal()=="chest"&&c.action!=Action::ChestClose&&c.action!=Action::ChestTake)return status(Code::Refused,"Close chest first");
  if(c.action==Action::ChestOpen||c.action==Action::ChestClose||c.action==Action::ChestTake){
   input_.fence();int n=live_->chestChange(c.action==Action::ChestOpen?1:c.action==Action::ChestClose?0:2,c.cargoIndex,c.cargoQty);Result r;r.code=n<0?Code::Refused:Code::Applied;r.amount=std::max(0,n);if(n>=0)dirty_=true;return r;
  }
  if(c.action==Action::HabitatFound){
   input_.fence();Result r;r.code=Code::Refused;r.message="Emplazamiento o kit ya no valido";
   if(live_->foundHabitat(c.cargoIndex,c.habitatOffset)){dirty_=true;r.code=Code::Applied;r.amount=1;r.message.clear();r.habitatFound=true;}return r;
  }
  if(c.action==Action::BookRead){
   auto why=live_->bookReason(c.bookId);if(!why.empty())return status(Code::Refused,("Libro: "+why).c_str());
   input_.fence();Result r;r.pageRead=true;
   if(live_->readBook(c.bookId)){dirty_=true;r.code=Code::Applied;}
   return r;
  }
  if(c.action==Action::ActivateInitialSurface){
   input_.fence();Result r;r.code=Code::Applied;r.message="Suelo inicial completo activado; F5 guarda";
   if(live_->activateInitialSurface())dirty_=true;else{r.code=Code::NoEffect;r.message.clear();}return r;
  }
  if(c.action==Action::RecoverySelect){
   if(!c.recoveryKey)return status(Code::Refused,"Missing signal identity");auto why=live_->signalReason(*c.recoveryKey);if(!why.empty())return status(Code::Refused,why.c_str());
   input_.fence();auto change=live_->selectSignal(*c.recoveryKey);Result r;r.code=change.changed?Code::Applied:Code::NoEffect;r.message="Senal local seleccionada; guarda para confirmar";if(change.changed)dirty_=true;return r;
  }
  if(c.action==Action::RecoveryNext||c.action==Action::RecoveryCollect){
   const bool collect=c.action==Action::RecoveryCollect;
   if(collect&&c.recoveryKey){if(c.recoveryKey->id!=c.recoveryId)return status(Code::Refused,"Signal/id mismatch");auto keyWhy=live_->signalReason(*c.recoveryKey);if(!keyWhy.empty())return status(Code::Refused,keyWhy.c_str());}
   auto why=live_->recoveryReason(collect,c.recoveryId);
   if(!why.empty())return status(Code::Refused,("Recuperacion: "+why).c_str());
   input_.fence();Result r;r.code=Code::Applied;
   r.message=collect?"Carga recuperada en mochila; guarda para confirmar":"Senal de carga seleccionada";
   auto change=live_->recoveryChange(collect,c.recoveryId);r.amount=change.n;r.recovered=collect&&change.changed;
   if(change.changed)dirty_=true;else{r.code=Code::NoEffect;r.message.clear();}return r;
  }
  if(cargoAction(c.action)){
   using Op=SurfaceFlight::CargoOp;Op op=c.action==Action::CargoSend?Op::Send:c.action==Action::CargoWithdraw?Op::Withdraw:c.action==Action::CargoMatch?Op::Match:c.action==Action::CargoFavoriteEva?Op::FavoriteEva:Op::FavoriteHold;
   auto why=live_->cargoReason(op,c.cargoIndex,c.cargoQty);
   if(!why.empty())return status(Code::Refused,("Carga: "+why).c_str());
   // Fence and allocate feedback before mutation; stale/held commands cannot replay.
   input_.fence();Result r;r.code=Code::Applied;
   r.message=c.action==Action::CargoFavoriteEva||c.action==Action::CargoFavoriteHold?"Proteccion de pila actualizada":"Transferencia de carga aplicada";
   auto changed=live_->cargoChange(op,c.cargoIndex,c.cargoQty);r.amount=changed.n;
   if(changed.changed)dirty_=true;else{r.code=Code::NoEffect;r.message.clear();}
   return r;
  }
  if(c.action==Action::AlcaudonInstall){
   auto why=live_->alcaudonReason(c.cargoIndex);
   if(!why.empty())return status(Code::Refused,("AC-01: "+why).c_str());
   input_.fence();Result r;r.code=Code::Applied;r.message="AC-01 acoplado; 18 laser / 3 misiles";
   auto applied=live_->alcaudonChange(c.cargoIndex);r.amount=applied.n;if(!applied.changed){r.code=Code::NoEffect;r.message.clear();}
   dirty_=true;return r;
  }
  if(c.action==Action::BuyAlcaudon||c.action==Action::ShipyardPage){
   input_.fence();Result r;r.code=Code::Applied;
   if(c.action==Action::ShipyardPage){
    if(!live_->shipyardPage(c.cargoIndex==1))r.code=Code::Refused;
    else r.message=c.cargoIndex==1?"Pestaña AC-01":"Pestaña RI-01";
   }else{
    r.message=live_->buyAlcaudon();
    if(!r.message.empty())r.code=Code::Refused;
   }
   if(r.code==Code::Applied)dirty_=true;
   return r;
  }
  if(c.action==Action::SystemsOpen||c.action==Action::SystemsClose||c.action==Action::ReactorInstall||c.action==Action::ReactorRecharge){
   const bool card=c.action==Action::SystemsOpen||c.action==Action::SystemsClose;
   auto why=card?live_->systemsReason(c.action==Action::SystemsOpen):c.action==Action::ReactorInstall?live_->installReason(c.cargoIndex):live_->chargeQuote().why;
   if(!why.empty())return status(Code::Refused,("Reactor: "+why).c_str());
   input_.fence();Result r;r.code=Code::Applied;r.message=card?"Panel de sistemas actualizado":c.action==Action::ReactorInstall?"RI-01 instalado; reserva 0/100":"RI-01 recarga +"+std::to_string(live_->chargeQuote().n);
   bool changed=false;
   if(card)changed=live_->systems(c.action==Action::SystemsOpen);
   else{auto applied=live_->reactorChange(c.action==Action::ReactorInstall,c.cargoIndex);changed=applied.changed;r.amount=applied.n;}
   if(changed)dirty_=true;else{r.code=Code::NoEffect;r.message.clear();}return r;
  }
  //249 Trayecto pagado del sorteo: armar el contacto, liquidar o abordar. Sin GL,
  //sin cues: el recorrido llega por el controlador (y por el harness headless).
  //Contact es in-memory (lo arma la escena real en .55 en 1.8.1); settle/board son
  //la frontera transaccional (checkpoint ligado al repositorio, rollback verbatim).
  if(c.action==Action::AlcaudonContact&&live_->modal()=="systems")return status(Code::Refused,"Close systems before arming the sortie contact");
  if(c.action==Action::AlcaudonContact){
   if(live_->modal()=="beaconLog"||live_->modal()=="chest"||live_->modal()=="locker"||live_->modal()=="name")return status(Code::Refused,"Close interface before arming the sortie contact");
   const bool before=bool(live_->legAir());
   live_->makeContact(); // no-op verbatim si no hay contacto por asumir
   const bool after=bool(live_->legAir());
   if(!before&&after){input_.fence();dirty_=true;return status(Code::Applied,"Contacto real armado");}
   if(before)return status(Code::NoEffect,"El contacto ya está armado");
   return status(Code::Refused,"El contacto no puede armarse: trayecto pacífico, ya liquidado o sin Alcaudón instalado");
  }
  if(settlementAction(c.action)&&live_->modal()=="systems")return status(Code::Refused,"Close systems before settling the paid leg");
  if(settlementAction(c.action)){
   if(live_->modal()=="beaconLog"||live_->modal()=="chest"||live_->modal()=="locker"||live_->modal()=="name")return status(Code::Refused,"Close interface before settling the paid leg");
   input_.fence(); // contrato con los boundaries: el fallo de frontera exige recuperación explícita
   //280 «Aterrizar en estación»: el won de result/guns NO liquida a la primera;
   //arma el descenso (bandera+stationLanding en memoria, como el contacto AC).
   //Al volver a result tras el descenso, el siguiente won liquida con la bandera.
   if(c.action==Action::SettleLeg&&c.id=="won"&&live_->requestFortressLanding()){dirty_=true;return status(Code::Applied,"Aterrizaje en la estacion fortaleza: en descenso"); }
   try{
    //286 «Siguiente» (wonContinue) encadena la oleada; «Retirarse» (wonWithdraw) liquida el won sin encadenar ni descender a F0.
    const bool continueSiege=c.action==Action::SettleLeg&&c.id=="wonContinue";
    const std::string settleOutcome=(c.id=="wonContinue"||c.id=="wonWithdraw")?"won":c.id;
    auto written = c.action==Action::SettleLeg
      ? JourneyTransaction::settleLegInto(live_,repository_,token_,settleOutcome,/*reduceMotion=*/false,fault,continueSiege)
      : JourneyTransaction::beginBoardingInto(live_,repository_,token_,fault);
    if(!written.published){Result r;r.code=Code::Refused;r.message=std::move(written.warning);return r;}
    auto applied=published(std::move(written));
    if(c.action==Action::BeginBoarding){ //251 flight_route.js: checkpoint ok ⇒ approach (boardTime>1) o clamp (fast)
     const double bt=vy::ledger::boardTime(/*reduceMotion=*/false);
     if(bt>1.0)applied.sortieCues.play("boardApproach",0.66,0.46);else applied.sortieCues.play("boardClamp",0.49,0.0);
    }
    if(c.action==Action::SettleLeg) //256 al plegar de vuelta (retirarse/finish): la sesión de asalto concluye → el Alcaudón vuelve a Alondra
     applied.sortieCues.play("morphFold",vy::alcaudon::FOLD_BEAT.level,vy::alcaudon::FOLD_BEAT.pan);
    return applied;
   }catch(...){blocked_=true;throw;}
  }
  if(boundary(c.action)&&live_->modal()=="systems")return status(Code::Refused,"Close systems before changing station phase");
  if(boundary(c.action))return transition(c,fault);
  if(live_->station().holding())return status(Code::Refused,"No active station visit");
  dirty_=true;Result r;r.code=Code::Applied;
  switch(c.action){
   case Action::ClosePanel:live_->close();break;
   case Action::ExchangeOpen:case Action::ExchangeClose:
    if(!live_->exchange(c.action==Action::ExchangeOpen))r.code=Code::Refused;break;
   case Action::EnvironmentOpen:case Action::EnvironmentClose:
    if(!live_->environment(c.action==Action::EnvironmentOpen))r.code=Code::Refused;break;
   case Action::CounterOpen:case Action::CounterClose:if(!live_->counter(c.action==Action::CounterClose?"":c.id))r.code=Code::Refused;break;
   case Action::BuyLot:r.message=live_->buyLot();if(r.message.empty())r.amount=supply::LOT_UNITS;break;
   case Action::BuyMetal:r.amount=live_->buyMetal(c.id);if(!r.amount)r.code=Code::Refused;break;
   case Action::VendKit:r.message=live_->vendKit();r.vendKit=true;break;
   case Action::Recycle:r.amount=live_->recycle(c.id.empty()?"scrap":c.id,c.batch);if(!r.amount)r.code=Code::Refused;break;
   case Action::Upgrade:r.message=live_->upgrade(c.id);break;
   case Action::Liner:r.message=live_->liner(c.id);break;
   case Action::Mill:r.mill=live_->mill(catalog::json(c.soil));if(!r.mill.error.empty())r.code=Code::Refused;break;
   case Action::BuyCore:r.message=live_->buyCore();break;
   default:break; // exhaustively classified above; boundary actions already returned
  }
  if(!r.message.empty())r.code=Code::Refused;
  return r;
 }
};
} // namespace vy::expedition

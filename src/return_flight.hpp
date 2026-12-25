#pragma once
#include "station_archive.hpp"
#include "alcaudon_model.hpp"
#include "surface_tick.hpp"
#include "habitat_interior.hpp"
#include "beacon_flight_weather.hpp"
#include "selene_runtime.hpp"
namespace vy::expedition {
class JourneyArchive;
//090 The settled station owns ALL extended resources; trajectory owns ONLY
// physical motion/fuel. The old Native stock is frozen history, never spendable.
// No reset/checkpoint import, resource setter, free EVA or second departure API.
class ReturnFlight {
 friend class JourneyArchive;
 friend class Journey;
 //285 freshStation_: esta salida nació de una F0 hacia una S0 fresca (stageFreshArrival);
 //el retorno se consume en acceptArrival con la expedición ya construida, no con repeatPassage.
 std::optional<double>freshStation_;
 bool freshStationPending()const{return bool(freshStation_);} //285
 std::unique_ptr<StationExpedition>departure_;
 std::unique_ptr<SurfaceFlight>trajectory_;
 //103 A private live materialization, never a second spendable receipt. Every
 // change stages BOTH this State and the settled Session before publication.
 //110 Complete ground simulation is private; Journey4 persists environment,
 // current receipt and physical frame together. UI remains fenced separately.
 std::unique_ptr<surface::State>surface_;
 static void physical(surface::State&s,const SurfaceFlight::Frame&f,ship::Access a)noexcept{
  s.access=std::move(a);s.player=f.eva;
 }
 void syncPhysical(){
  if(surface::insideRoom(*surface_)&&!trajectory_->ship().free())throw std::runtime_error("Interior requires free returned EVA");
  auto a=static_cast<const ship::Access&>(trajectory_->ship());
  physical(*surface_,*trajectory_->live_,std::move(a));
 }
 // Resource-only projection: the retained world, flora, liquids and renderer's
 // mechanical backing NEVER need copying for a cargo/favorite/RI-01 operation.
 struct Current {
  Inventory inventory,cargo;ship::Passenger player;recovery::Vital vital;
  combat::Shield shield;combat::Unit unit;book::Field fieldBook;std::optional<int64_t>credits;
 };
 static Current project(const surface::State&s,const yard::Session::Departure&r,const SurfaceFlight&f){
  const auto&v=r.state();auto caps=suit::Capabilities::fromLevels(v.work.levels,v.work.mine);
  Current p{v.eva,v.cargo,f.passenger(),s.vital,s.encounter.shield,{}, {}};
  if(s.credits)p.credits=v.work.credits;
  p.player.fuel=v.jetFuel;p.vital.health=v.health;p.shield.value=v.shield;p.shield.delay=v.shieldRechargeDelay;
  auto&u=p.unit;
  if(const auto&t=r.tool()){
   if(t->cap()!=caps.shots())throw std::runtime_error("Returned tool and current suit disagree");
   u.fire=t->fire();u.waitRelease=t->waitRelease();u.heat=t->heat();u.lock=t->lock();u.delay=t->delay();u.angle=t->angle();u.flash=t->flash();
  }
  if(!p.inventory.valid()||!p.cargo.valid()||p.inventory.slots.size()!=16||p.cargo.slots.size()!=32||
     !std::isfinite(p.player.fuel)||p.player.fuel<0||p.player.fuel>caps.maxJet()||f.passenger().fuel!=v.jetFuel)
   throw std::runtime_error("Invalid current returned surface resources");
  p.vital.validate(caps);
  // Session1 bounds, not the stricter Native combat export rules (103).
  const auto&shield=p.shield;
  if(!std::isfinite(shield.value)||shield.value<0||shield.value>caps.maxShield()||
     !std::isfinite(shield.delay)||shield.delay<0||shield.delay>99||
     !std::isfinite(u.heat)||u.heat<0||u.heat>caps.shots()||
     !std::isfinite(u.lock)||u.lock<0||u.lock>2||!std::isfinite(u.delay)||u.delay<0||u.delay>.18)
   throw std::runtime_error("Invalid returned Session resource projection");
  p.fieldBook.bind(s.fieldBook.capture(s.inventory,s.cargoHold),p.inventory,p.cargo);
  return p;
 }
 static void publishCurrent(surface::State&s,Current&&p)noexcept{
  static_assert(std::is_nothrow_move_assignable_v<Inventory>&&std::is_nothrow_move_assignable_v<book::Field>&&
    std::is_nothrow_copy_assignable_v<ship::Passenger>&&std::is_nothrow_copy_assignable_v<recovery::Vital>&&
    std::is_nothrow_copy_assignable_v<combat::Shield>&&std::is_nothrow_copy_assignable_v<combat::Unit>);
  s.credits=p.credits;s.inventory=std::move(p.inventory);s.cargoHold=std::move(p.cargo);s.player=p.player;s.vital=p.vital;
  s.encounter.shield=p.shield;s.encounter.unit=p.unit;s.fieldBook=std::move(p.fieldBook);
 }
 static void current(surface::State&s,const StationExpedition&station,const SurfaceFlight&f){
  auto p=project(s,station.resources(),f);publishCurrent(s,std::move(p));
 }
 template<class Change>cargo::Change resourceChange(Change change){
  auto pending=change(*departure_);if(!pending.result.changed)return std::move(pending.result);
  // Every throwing copy/validation, including FieldBook, precedes ALL commits.
  auto next=project(*surface_,*pending.resources.delivery,*trajectory_);
  auto result=std::move(pending.result);
  departure_->publishReturned(std::move(pending));publishCurrent(*surface_,std::move(next));return result;
 }
 template<class Step>bool physicalChange(Step step){
  auto frame=std::make_unique<SurfaceFlight::Frame>(*trajectory_->live_);
  bool changed=step(*frame);SurfaceFlight::validate(*frame);
  if(frame->eva.fuel!=resources().state().jetFuel)throw std::runtime_error("Return physics changed captive EVA resources");
  // Access contains a string: copy it before publishing, then only no-throw moves.
  auto access=static_cast<const ship::Access&>(frame->ship);
  trajectory_->live_.swap(frame);physical(*surface_,*trajectory_->live_,std::move(access));return changed;
 }
 //106 Physics and captive suit service share one publication boundary.
 // Modal/transit guards are checked by step BEFORE either candidate exists.
 void stepPhysical(double dt,double x,double y){
  auto frame=std::make_unique<SurfaceFlight::Frame>(*trajectory_->live_);
  frame->ship.step(surface_->world,frame->eva,dt,x,y,surface::habitatReservations(*surface_));SurfaceFlight::validate(*frame);
  if(frame->eva.fuel!=resources().state().jetFuel)throw std::runtime_error("Return physics changed captive EVA resources");
  auto access=static_cast<const ship::Access&>(frame->ship);
  auto sky=surface::prepareBeaconFlightSky(*surface_,dt,frame->ship.x,frame->ship.spaceBlend);
  auto pending=departure_->prepareReturnedService(dt);
  std::optional<Current>next;
  if(pending.result.changed)next.emplace(project(*surface_,*pending.resources.delivery,*trajectory_));
  // No throw after the first owner commit; retained environment backing stays put.
  if(next){departure_->publishReturned(std::move(pending));publishCurrent(*surface_,std::move(*next));}
  trajectory_->live_.swap(frame);physical(*surface_,*trajectory_->live_,std::move(access));if(surface_->selene&&trajectory_->ship().spaceBlend<.5)selene201::survey(*surface_->selene,surface_->world,trajectory_->ship().x,trajectory_->ship().y);if(sky)surface::publishBeaconFlightSky(*surface_,std::move(*sky));if(surface_->habitat)surface_->habitat->t=habitat164::progress(surface_->habitat->t,dt);
 }
 //110 A complete mutable candidate, never caller-supplied resources. Existing
 // UI context stays fenced until scene binding; the bounded owner API below is
 // consumed by Journey/archive/repository and supports the WHOLE shared tick.
 bool surfaceActive_=false;
 static void sameEnvironment(const surface::State&s,const SurfaceFlight&history){
  const auto&w=history.world();const auto&m=history.retainedMeta();const auto&old=history.retainedSystems();
  if(s.world.seed!=w.seed||s.world.cols!=w.cols||s.world.rows!=w.rows||s.world.original!=w.original||
     s.activeIdentity.terrain!=m.identity.terrain||!s.catalogueOrigin||!m.origin||
     !(*s.catalogueOrigin==*m.origin)||
     s.surfaceShipX!=old.anchorX||!selene201::same(s.selene,m.selene)||!notes200::sameTopology(s.fieldNotes,m.fieldNotes)||bool(s.beacon)!=bool(m.beacon)||(s.beacon&&(s.beacon->site.tx!=m.beacon->site.tx||s.beacon->site.lead!=m.beacon->site.lead))||bool(s.ruins)!=bool(old.ruins)||bool(s.geodes)!=bool(old.geodes)||bool(s.ioliteVeins)!=bool(old.iolite)||bool(s.meadowWatch)!=bool(old.meadow)||bool(s.probeField)!=bool(old.probes)||
     s.rescue.enabled!=old.returns.first.enabled||s.encounter.enabled!=old.combat.enabled||s.encounter.patrolEnabled!=old.combat.patrolEnabled||
     s.surfaceWater.enabled!=old.water.enabled||s.surfaceLava.enabled!=old.lava.enabled)
   throw std::runtime_error("Returned environment identity or feature presence changed");
 }
 void commitSurface(std::unique_ptr<surface::State>candidate,std::unique_ptr<SurfaceFlight::Frame>frame){
  SurfaceFlight::validate(*frame);sameEnvironment(*candidate,*trajectory_);
  auto pending=departure_->prepareReturnedSurface(*candidate);
  // From this first commit onward: only noexcept swaps/deletes. No formatting,
  // callbacks, frame validation, receipt allocation or book work may follow.
  if(pending.result.changed)departure_->publishReturned(std::move(pending));
  trajectory_->live_.swap(frame);surface_.swap(candidate);
 }
 struct SilentBook {void play(const char*,double)const{}};
 surface::TickResult stepGround(const surface::TickInput&i){
  surface::validate(i);
  if(!surfaceActive_||!arrived()||outbound_||!ship::accessPhase(trajectory_->ship().phase))throw std::runtime_error("No active returned ground simulation");
  if(systemsOpen_||surface_->beaconLogOpen||surface_->roomChest>=0)return {};
  auto candidate=std::make_unique<surface::State>(*surface_);
  // Reuse the exact App biome blending algorithm, with CPU-only owned data.
  // No terrain generation, art field construction or external climate callback.
  Strata climate;climate.p=&candidate->world;constexpr uint8_t ids[]={BIO_TEMPLATE,BIO_DESERT,BIO_TUNDRA,BIO_VOLCANIC,BIO_CRYSTAL,BIO_BARREN,BIO_PRAIRIE,BIO_HOT_WASTE,BIO_ICE_WASTE,BIO_REGOLITH};
  for(auto b:candidate->vegetation->nativeBiomes)climate.biomes.push_back(ids[int(b)]);
  auto input=i;input.beaconBlend=trajectory_->ship().spaceBlend;if(!resources().state().toolAvailable)input.toolHeld=input.fireHeld=false;
  auto result=surface::advance(*candidate,input,[&](double x){return weather::fromVisual(climate.mixAt(x));},capabilities());
  SilentBook quiet;if(!result.gateActive)candidate->fieldBook.step(candidate->inventory,candidate->cargoHold,i.dt,false,quiet);
  auto frame=std::make_unique<SurfaceFlight::Frame>(*trajectory_->live_);
  static_cast<ship::Access&>(frame->ship)=candidate->access;frame->eva=candidate->player;frame->ship.altitudeAt(candidate->world);
  static_assert(std::is_nothrow_move_constructible_v<surface::TickResult>);
  commitSurface(std::move(candidate),std::move(frame));return result;
 }
 // Full existing Native PERSISTENT environment contract. The embedded Native
 // is NOT a playable/current resource save: stock is empty, suit/tool are base
 // sentinels and access is a harmless outside surrogate at the ORIGINAL anchor.
 // Actual pose/resources/equipment come ONLY from frame/current Session. Weather,
 // particles/projectiles, input/aim/drill partials and derived caches reset on
 // load exactly like Native; persistent ecology/liquids/hazards/ledgers do not.
 std::string environment()const{
  const auto&s=*surface_;auto m=s.capture(trajectory_->retainedMeta().relief.value_or(false),1);
  if(m.credits)m.credits=0;
  m.inventory=Inventory{};m.cargoHold=Inventory{32};m.combat->unit={};m.combat->shield={};
  m.returns->second.health=s.rescue.phase==1?0:100;
  ship::Passenger dummy;dummy.putOnSurface(s.world,s.surfaceShipX);dummy.fuel=100;
  ship::Access access;access.x=s.surfaceShipX;access.y=ship::floor(s.world,access.x);
  m.access=ship::AccessState::capture(access,dummy);int bag[5]{};
  auto bytes=serializePrototype(s.world,dummy,bag,&m);
  if(bytes.size()>4*1024*1024)throw std::runtime_error("Returned environment archive limit exceeded");
  return bytes;
 }
 // Freeze the evolved environment only at a REAL orbit/trip boundary. Its empty
 // historical stock cannot replace the current settled resource receipt.
 std::unique_ptr<SurfaceFlight>frozenEnvironment()const{
  auto next=SurfaceFlight::open(environment());auto frame=std::make_unique<SurfaceFlight::Frame>(*trajectory_->live_);
  SurfaceFlight::validate(*frame);next->live_.swap(frame);return next;
 }
 void debitCrossing(int cost){departure_->debitCrossing(cost);}
 double elapsed_=0;
 bool systemsOpen_=false; //096 ephemeral card, never authority in an archive
 //094 No cloned resource owner while outbound. A bounded optional timer marks
 // this SAME current return owner as unavailable until cancel or arrival commit.
 std::optional<double>outbound_;
 void beginOutbound(const std::string&destination){
  if(departure_->visitNumber()==std::numeric_limits<uint64_t>::max())throw std::runtime_error("Station visit counter exhausted");
  if(systemsOpen_||outbound_||!arrived())throw std::runtime_error("Return orbit is not ready");
  auto p=trajectory_->orbit();if(!p)throw std::runtime_error("Actual returned orbit required");
  auto system=catalog::originSystem(p->systemSeed,p->stellar);
  if(!system.yard||destination!=system.yard->id||destination!=from()||destination==p->body)
   throw std::runtime_error("Same ordinary station in actual system required");
  if(!anchoredHere()){
   const auto&so=resources().state().storage;auto target="native-system-seed:"+std::to_string(p->systemSeed);
   if(!p->stellar||so.star==target||so.habitation||so.locker.used()||so.locker.stockEpoch||so.distant.has(web::u16(so.star))||(so.distant.has(web::u16(target))&&so.distant.get(web::u16(target)).type!=catalog::J::Object))throw std::runtime_error("Regional source partition not representable");
  }
  if((surface_->roomChest>=0||surface_->roomGate.modal))throw std::runtime_error("Close chest before transit");
  if(surfaceActive_){auto next=frozenEnvironment();trajectory_.swap(next);}
  outbound_=0.;
 }
 bool stepOutbound(double dt,bool suspended){
  if(!outbound_)throw std::runtime_error("No repeat transit");
  if(!std::isfinite(dt)||dt<=0||dt>1)throw std::runtime_error("Invalid repeat transit tick");
  if(suspended||outboundArrived())return false;
  *outbound_=std::min(DURATION,*outbound_+dt);return outboundArrived();
 }
 bool cancelOutbound(){if(!outbound_||outboundArrived())return false;outbound_.reset();return true;}
 ReturnFlight(std::unique_ptr<StationExpedition>s,std::unique_ptr<SurfaceFlight>f):departure_(std::move(s)),trajectory_(std::move(f)){
  if(departure_->session().yard().visit().def().fortress)freshStation_=0.; //285 toda salida de F0 es fresca
  surface_=trajectory_->materialize();
  current(*surface_,*departure_,*trajectory_);syncPhysical();
  //199 A live Native40 online sky must travel in the existing full environment
  // envelope even before the first ramp opening; never lose a warning in v2.
  surfaceActive_=surface_->selene.has_value()||(surface_->beacon&&surface_->beacon->signals&&beacon198::online(*surface_->beacon));
 }
public:
 // Read-only borrowed view. No mutable State, generic callback, Native writer,
 // historical inventory import or permission to run a partial EVA can escape.
 using SurfaceView=GroundSurfaceView;
 SurfaceView surface()const{return SurfaceView(*surface_,capabilities());}
 bool surfaceActive()const{return surfaceActive_;}
 //110 Explicit model API, NOT connected to the old UI B/context action yet.
 // No raw State/token/pose/resource import. Exit and boarding use actual physics.
 bool nameChange(int operation,const std::string&text={}){
  if(surface_&&surface_->beaconLogOpen)return false;
  if(!surfaceActive_||!arrived()||outbound_||systemsOpen_||!surface_||!ship::accessPhase(trajectory_->ship().phase))return false;auto next=std::make_unique<surface::State>(*surface_);if(!surface::nameChange(*next,operation,text))return false;auto frame=std::make_unique<SurfaceFlight::Frame>(*trajectory_->live_);commitSurface(std::move(next),std::move(frame));return true;
 }
 int lockerChange(int operation,int slot=0,int qty=1){
  if(surface_&&surface_->beaconLogOpen)return -1;
  if(!surfaceActive_||!arrived()||outbound_||systemsOpen_||!surface_||!ship::accessPhase(trajectory_->ship().phase))return -1;
  auto next=std::make_unique<surface::State>(*surface_);int n=surface::lockerChange(*next,operation,slot,qty);if(n<0)return -1;
  SilentBook quiet;next->fieldBook.step(next->inventory,next->cargoHold,0,false,quiet);auto frame=std::make_unique<SurfaceFlight::Frame>(*trajectory_->live_);commitSurface(std::move(next),std::move(frame));return n;
 }
 int chestChange(int operation,int slot=0,int qty=1){
  if(surface_&&surface_->beaconLogOpen)return -1;
  if(!surfaceActive_||!arrived()||outbound_||systemsOpen_)return -1;
  auto next=std::make_unique<surface::State>(*surface_);int n=surface::chestChange(*next,operation,slot,qty,resources().state().work.credits);if(n<0)return -1;
  SilentBook quiet;next->fieldBook.step(next->inventory,next->cargoHold,0,false,quiet);auto frame=std::make_unique<SurfaceFlight::Frame>(*trajectory_->live_);commitSurface(std::move(next),std::move(frame));return n;
 }
 bool surfaceContext(){
  if(!arrived()||outbound_||systemsOpen_||surface_->rescue.phase||(!surfaceActive_&&!cabinReady()))return false;
  if((surface_->roomChest>=0||surface_->roomGate.modal))return false;
  if(surfaceActive_){auto next=std::make_unique<surface::State>(*surface_);bool inside=surface::insideRoom(*next);if((next->beaconLogOpen&&surface::beaconContext(*next))||(surface::nearName(*next)&&surface::nameChange(*next,1))||(surface::nearLocker(*next)&&surface::lockerChange(*next,1)>=0)||surface::habitatContext(*next)||surface::roomContext(*next)||selene201::context(*next)!=selene201::Event::None||surface::beaconContext(*next)){auto frame=std::make_unique<SurfaceFlight::Frame>(*trajectory_->live_);frame->eva=next->player;commitSurface(std::move(next),std::move(frame));return true;}if(inside)return false;}
  bool changed=physicalChange([&](SurfaceFlight::Frame&f){return f.ship.context(surface_->world,f.eva);});
  if(changed)surfaceActive_=true;return changed;
 }
 surface::TickResult stepSurface(const surface::TickInput&i){return stepGround(i);}
 bool foundHabitat(int slot,double offset){
  if(surface_&&surface_->beaconLogOpen)return false;
  if(!surfaceActive_||!arrived()||outbound_||systemsOpen_||!trajectory_->ship().free())return false;
  auto next=std::make_unique<surface::State>(*surface_);if(!surface::foundHabitat(*next,slot,offset))return false;
  auto frame=std::make_unique<SurfaceFlight::Frame>(*trajectory_->live_);commitSurface(std::move(next),std::move(frame));return true;
 }
 bool toggleSurfaceTool(){
  if(surface_&&surface_->beaconLogOpen)return false;
  if(surface_->habitatVisit)return false;
  if(!surfaceActive_||!arrived()||outbound_||systemsOpen_||(surface_->roomChest>=0||surface_->roomGate.modal)||surface_->rescue.phase||!surface_->access.free()||!resources().tool())return false;
  auto candidate=std::make_unique<surface::State>(*surface_);candidate->encounter.unit.toggle();candidate->drillRun.reset();candidate->floraTool.reset();candidate->padFireAim.reset();
  auto frame=std::make_unique<SurfaceFlight::Frame>(*trajectory_->live_);commitSurface(std::move(candidate),std::move(frame));return true;
 }
 static constexpr double DURATION=YardTransit::DURATION;
 ReturnFlight(const ReturnFlight&)=delete;ReturnFlight&operator=(const ReturnFlight&)=delete;
 bool arrived()const{return elapsed_>=DURATION;}
 bool outbound()const{return outbound_.has_value();}
 bool outboundArrived()const{return outbound_&&*outbound_>=DURATION;}
 bool freshOutbound()const{return outbound_&&freshStation_;} //285 F0→S0: la salida es F0→S0 fresca
 void freshStationArrived(){freshStation_.reset();outbound_.reset();} //285 consume (acceptArrival)
 double outboundElapsed()const{if(!outbound_)throw std::runtime_error("No repeat transit");return *outbound_;}
 double elapsed()const{return elapsed_;}
 // Geometry only. Its Native metadata/stock is NOT current expedition resources.
 bool anchoredHere()const{return trajectory_->retainedMeta().origin&&departure_->retainedSurfaceHistory().retainedMeta().origin&&trajectory_->retainedMeta().origin->stellar==departure_->retainedSurfaceHistory().retainedMeta().origin->stellar;}
 const SurfaceFlight&trajectory()const{return *trajectory_;}
 const yard::Session::Departure&resources()const{return departure_->resources();}
 const std::string&from()const{return departure_->body();}
 const std::string&to()const{return trajectory_->retainedMeta().origin->body;}
 suit::Capabilities capabilities()const{return suit::Capabilities::fromLevels(resources().state().work.levels,resources().state().work.mine);}
 const Inventory&evaStock()const{return surface_->inventory;}
 const Inventory&holdStock()const{return surface_->cargoHold;}
 //248 El trayecto pagado ES el dueño del AC-01 en vuelo: la sesión se publicó
 // settled y el sobre del trayecto persiste el AC completo (yard_archive::state
 // incluye alcaudon), así que las mutaciones del asalto viajan por el
 // checkpoint del journey. Privada: sólo Journey/JourneyArchive (amigas).
 void devGrant(const vy::workshop::DevSeed&seed){
  //254 Dev banco (entrada a la expedición; jamás en marcha): mejoras del taller
  //al máximo sobre el registro del taller (estación egresada / actual) y
  //recarga del hardware físico del propietario actual.
  departure_->devGrant(seed);
  trajectory_->devGrant(seed.ammo,0);
  if(surfaceActive_&&surface_){surface_->encounter.unit.heat=0;surface_->encounter.unit.lock=0;surface_->encounter.unit.delay=0;if(seed.work.credits>0&&surface_->credits)surface_->credits=std::max(*surface_->credits,seed.work.credits);}
 }
 alcaudon::Record&alcaudonMut()const{return const_cast<alcaudon::Record&>(departure_->resources().state().alcaudon);}
 //093 Closed landed cabin only; the historical trajectory bags are NEVER a target.
 bool cabinReady()const{
  const auto&s=trajectory_->ship();
  return !outbound_&&arrived()&&(s.phase=="landed"||(surfaceActive_&&s.phase=="ready"))&&s.seated()&&s.aboard()&&!s.mooredWreck&&
    s.altitude<=.05&&s.hatch<=.001&&s.ramp<=.001&&s.pilot>=.999&&s.engine()<=.01&&s.gear>=.999;
 }
 bool cargoReady()const{return cabinReady()&&!systemsOpen_;}
 //112 Bag inspection and EVA favorites are usable anywhere on stable active
 // ground. Geometry, never this UI permission, decides whether deposit is near.
 bool cargoPanelReady()const{
  if(surface_->rescue.phase)return false;
  return cargoReady()||(surfaceActive_&&arrived()&&!outbound_&&!systemsOpen_&&
   !surface_->rescue.phase&&ship::accessPhase(surface_->access.phase)&&surface_->access.free());
 }
 recovery::Context recoveryContext()const{
  const auto&s=*surface_;return {s.world,s.surfaceWater,s.crust,ship::foot(s.world,s.access.x),ship::footY(s.world,s.access.x),s.player.h,&s.surfaceLava};
 }
 std::string bookReason(int id=-1)const{
  if(!surfaceActive_||!arrived()||outbound_||systemsOpen_||!trajectory_->ship().seated()||surface_->rescue.phase)return "cabin";
  if(id!=-1&&(!Inventory::item(id)||!book::contains(surface_->fieldBook.data.known,id)))return "unknown";
  return "";
 }
 bool readBook(int id){
  if(surface_&&surface_->beaconLogOpen)return false;
  if(id<0||!bookReason(id).empty()||!book::contains(surface_->fieldBook.data.unread,id))return false;
  auto next=surface_->fieldBook;next.read(id);book::validate(next.data);
  static_assert(std::is_nothrow_move_assignable_v<book::Field>);
  surface_->fieldBook=std::move(next);return true; // No Session resource/frame changes.
 }
 std::string recoveryReason(bool collect,uint64_t id=0)const{
  if(surface_&&surface_->beaconLogOpen)return "beacon-log";
  if(!surfaceActive_||!arrived()||outbound_||systemsOpen_||(surface_->roomChest>=0||surface_->roomGate.modal)||!surface_->access.free()||surface_->rescue.phase)return "ground-free";
  const auto&s=*surface_;if(!s.rescue.enabled||s.rescue.rows.empty())return "no-load";
  if(!collect)return "";
  const auto*q=s.rescue.get(id);
  if(!q||s.rescue.selected!=id)return "selection";
  if(!surface::roomReach(s,id,recoveryContext().reachable(s.player,*q,true)))return "out-of-reach";
  if(s.inventory.stockEpoch>=9007199254740991ULL)return "epoch";
  int missing=recovery::plan(s.inventory,*q).missing;
  return missing?"capacity:"+std::to_string(missing):"";
 }
 cargo::Change recoveryChange(bool collect,uint64_t id=0,bool exact=false){
  auto why=recoveryReason(collect,id);if(!why.empty())return {0,std::move(why),false};
  if(!collect&&exact&&!surface_->rescue.get(id))return {0,"missing-signal",false};
  auto candidate=std::make_unique<surface::State>(*surface_);int amount=0;
  if(collect){
   for(const auto&a:candidate->rescue.get(id)->load)if(a)amount+=a.n;
   auto context=recoveryContext();
   if(surface::roomCollect(*candidate,id,context)!=0)
    throw std::runtime_error("Recovery preflight disagrees with candidate");
   SilentBook quiet;candidate->fieldBook.step(candidate->inventory,candidate->cargoHold,0,false,quiet);
  }else{
   const auto&rows=candidate->rescue.rows;size_t next=0;
   for(size_t k=0;k<rows.size();++k)if(exact?rows[k].id==id:rows[k].id==candidate->rescue.selected){next=exact?k:(k+1)%rows.size();break;}
   if(candidate->rescue.selected==rows[next].id)return {0,"",false};
   candidate->rescue.selected=rows[next].id;
  }
  auto frame=std::make_unique<SurfaceFlight::Frame>(*trajectory_->live_);
  commitSurface(std::move(candidate),std::move(frame));return {amount,"",true};
 }
 std::string modal()const{return systemsOpen_?"systems":"";}
 std::string systemsReason(bool open)const{
  if(!open)return systemsOpen_?"":"riAtCard";
  if(systemsOpen_)return "service";
  return cabinReady()?"":"return-cabin";
 }
 bool systems(bool open){if(!systemsReason(open).empty())return false;systemsOpen_=open;return true;}
 // Advisory copy of CURRENT receipt only. Geometry's old Native is never read.
 reactor::State reactorState()const{
  reactor::State r;r.core=resources().state().core;r.eva=evaStock();
  r.cabin={cabinReady(),false,outbound()||!arrived(),trajectory_->ship().phase};
  if(systemsOpen_)r.service={"systems","reactor","","",false};return r;
 }
 std::string installReason(int index)const{
  if(systemsOpen_)return "service";
  if(!cabinReady())return "return-cabin";
  return reactor::installReason(reactorState(),index);
 }
 alcaudon::Reading alcaudonReading()const{return alcaudon::reading(resources().state().alcaudon);}
 std::string alcaudonReason(int index)const{
  if(systemsOpen_)return "service";
  if(!cabinReady())return "return-cabin";
  reactor::Cabin cabin{cabinReady(),false,outbound()||!arrived(),trajectory_->ship().phase};
  return alcaudon::installReason(evaStock(),cabin,resources().state().alcaudon,index);
 }
 cargo::Change alcaudonChange(int index){
  auto why=alcaudonReason(index);if(!why.empty())return {0,std::move(why),false};
  return resourceChange([&](StationExpedition&s){return s.prepareReturnedAlcaudon(index);});
 }
 reactor::ChargeQuote chargeQuote()const{
  auto r=reactorState();
  if(!systemsOpen_)return {"riAtCard",reactor::spendable(r.eva,reactor::ORE_ITEM),0};
  return reactor::chargeQuote(r);
 }
 cargo::Change reactorChange(bool install,int index=0){
  auto why=install?installReason(index):chargeQuote().why;
  if(!why.empty())return {0,std::move(why),false};
  return resourceChange([&](StationExpedition&s){return s.prepareReturnedReactor(install,index);});
 }
 cargo::Context cargoContext()const{
  if(surfaceActive_&&cargoPanelReady())return cargo::ground(surface_->world,surface_->access,surface_->player);
  auto c=trajectory_->cargoContext();c.free=false;c.aboard=cargoReady();return c;
 }
 std::string cargoReason(cargo::Operation op,int index,int qty=1)const{
  if(surface_&&surface_->beaconLogOpen)return "beacon-log";
  if((surface_->roomChest>=0||surface_->roomGate.modal))return "chest";
  if(!cargoPanelReady())return "return-cabin";
  return cargo::commandReason(evaStock(),holdStock(),cargoContext(),op,index,qty);
 }
 cargo::Change cargoChange(cargo::Operation op,int index,int qty=1){
  auto why=cargoReason(op,index,qty);if(!why.empty())return {0,std::move(why),false};
  if(surfaceActive_){
   auto candidate=std::make_unique<surface::State>(*surface_);
   auto result=cargo::change(candidate->inventory,candidate->cargoHold,cargoContext(),op,index,qty);
   if(!result.changed)return result;
   SilentBook quiet;candidate->fieldBook.step(candidate->inventory,candidate->cargoHold,0,false,quiet);
   auto frame=std::make_unique<SurfaceFlight::Frame>(*trajectory_->live_);
   commitSurface(std::move(candidate),std::move(frame));return result;
  }
  // Session publishes live+resource baseline+immutable held receipt together;
  // candidate copies/allocations complete before any no-throw ownership swap.
  return resourceChange([&](StationExpedition&s){return s.prepareReturnedCargo(op,index,qty);});
 }
 bool primary(){return !surface::insideRoom(*surface_)&&!systemsOpen_&&!outbound_&&arrived()&&physicalChange([](SurfaceFlight::Frame&f){return f.ship.primary();});}
 void step(double dt,double x=0,double y=0){
  if(!std::isfinite(dt)||dt<=0||dt>1||!std::isfinite(x)||!std::isfinite(y)||std::abs(x)>1||std::abs(y)>1)throw std::runtime_error("Invalid return flight input");
  if(outbound_)throw std::runtime_error("Flight suspended during repeat transit");
  if(systemsOpen_||surface_->beaconLogOpen)return; // modal suspends physical clock/fuel, including direct owner calls
  if(!arrived()){elapsed_=std::min(DURATION,elapsed_+dt);return;}
  if(surfaceActive_&&ship::accessPhase(trajectory_->ship().phase)){
   surface::TickInput i;i.dt=dt;i.drive=x;i.thrust=-y;i.swim=y;i.aim.view={surface_->cameraX,surface_->cameraY,480,270};
   stepGround(i);return;
  }
  stepPhysical(dt,x,y);
 }
};
} // namespace vy::expedition

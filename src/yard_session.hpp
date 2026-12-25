#pragma once
#include "yard_workshop.hpp"
#include "alcaudon_model.hpp"
#include "yard_region.hpp"
#include "screw_unit.hpp"
#include "surface_state.hpp"
#include <memory>
//070 complete ordinary-yard in-memory transaction owner. NOT a disk/save/arrival format.
namespace vy::expedition {class StationExpedition;class StationArchive;}
namespace vy::yard {
class SessionArchive; //071 strict isolated session archive, not native game save.
class Session {
 friend class SessionArchive;
 friend class ::vy::expedition::StationExpedition;
 friend class ::vy::expedition::StationArchive;
 struct Frame {
  WorkshopVisit yard;
  std::optional<screw::Unit> tool;
  bool captured=false,departed=false;
  watchroom::Events events; //285 cues del combate F0 del tick; se drenan fuera de la transacción
  Frame(uint32_t seed,supply::State s,double fuel,const J&toolData):yard(seed,s,fuel){
   if(!s.fitRequests.empty()||!s.storage.locker.valid()||s.storage.locker.slots.size()!=8||s.core.charge<0||s.core.charge>100||(!s.core.installed&&s.core.charge)||!safeInteger(s.millCount)||s.millCount<0||s.millCount>=4294967295.)throw std::runtime_error("Invalid yard session resources");
   if(s.toolAvailable)tool.emplace(toolData,catalog::json(workshop::shotLimit(s.work)));
   yard.state_.ctx={}; // No caller-supplied modal, station authority, cooldown or balance override.
  }
 };
 std::unique_ptr<Frame> live_,origin_;
 std::shared_ptr<const int>lineage_=std::make_shared<const int>(0);
 uint64_t epoch_=0;bool settled_=false;
 void active()const{if(settled_)throw std::runtime_error("Yard session already settled");}
 void epochAvailable()const{if(epoch_==std::numeric_limits<uint64_t>::max())throw std::runtime_error("Yard checkpoint epoch exhausted");}
 template<class F>auto transact(F fn){active();auto candidate=std::make_unique<Frame>(*live_);auto result=fn(*candidate);live_.swap(candidate);return result;}
 static void consumeFits(Frame&f){for(int cap:f.yard.state_.fitRequests)if(f.tool)f.tool->fit(catalog::json(cap));f.yard.state_.fitRequests.clear();}
 static supply::State resources(const Frame&f){auto s=f.yard.state_;const auto&e=f.yard.visit_.eva;s.health=e.health;s.shield=e.shield;s.jetFuel=e.jetFuel;s.shieldRechargeDelay=e.shieldRechargeDelay;s.ctx={};s.fitRequests.clear();return s;}
public:
 // Opaque typed value: only this owner can manufacture a checkpoint; no JSON restore privilege.
 class Checkpoint {
  friend class Session;
  std::shared_ptr<const int>lineage_;uint64_t epoch_;Frame frame_;
  Checkpoint(std::shared_ptr<const int>id,uint64_t epoch,const Frame&f):lineage_(std::move(id)),epoch_(epoch),frame_(f){}
 public:Checkpoint(const Checkpoint&)=default;Checkpoint(Checkpoint&&)=default;
 };
 class Departure {
  friend class Session;
  supply::State resources_;std::optional<screw::Unit>tool_;double fuel_;uint32_t seed_;
  explicit Departure(const Frame&f):resources_(resources(f)),tool_(f.tool),fuel_(f.yard.visit().fuel),seed_(f.yard.visit().def().seed){}
 public:
  Departure(const Departure&)=delete;Departure&operator=(const Departure&)=delete;
  const supply::State&state()const{return resources_;}const std::optional<screw::Unit>&tool()const{return tool_;}double fuel()const{return fuel_;}uint32_t stationSeed()const{return seed_;}
 };
 Session(uint32_t systemSeed,supply::State state,double fuel=100,const J&toolData={}):live_(std::make_unique<Frame>(systemSeed,std::move(state),fuel,toolData)),origin_(std::make_unique<Frame>(*live_)){}
 Session(const Session&)=delete;Session&operator=(const Session&)=delete;
 Session(Session&&)=delete;Session&operator=(Session&&)=delete;
 const WorkshopVisit&yard()const{return live_->yard;}const std::optional<screw::Unit>&tool()const{return live_->tool;}bool settled()const{return settled_;}
 //080 Advisory const UI readback; takeDeparture remains the sole consuming gate.
 bool departureReady()const{return !settled_&&live_->departed&&live_->yard.visit().stage=="hold"&&live_->yard.modal().empty();}
 Checkpoint checkpoint()const{active();return Checkpoint(lineage_,epoch_,*live_);}
 bool restore(const Checkpoint&point){
  if(settled_||point.lineage_!=lineage_||point.epoch_!=epoch_)return false;
  auto candidate=std::make_unique<Frame>(point.frame_);candidate->yard.close();if(candidate->tool)candidate->tool->interrupt();live_.swap(candidate);return true;
 }
 void reset(){active();epochAvailable();auto candidate=std::make_unique<Frame>(*origin_);live_.swap(candidate);++epoch_;}
 void close(){transact([](Frame&f){f.yard.close();return true;});}
 //254 Dev banco (entrada a la expedición; jamás en marcha): mejoras del
 //taller, créditos y Alcaudón al máximo. En sitio, antes de la primera venta.
 void devGrant(const vy::workshop::DevSeed&seed){
  supply::devBenchGrantState(live_->yard.state_,seed);
  auto&w=live_->yard.state_.work;
  if(live_->tool){auto&t=*live_->tool;if(seed.ammo||seed.work.levels[5])t.cap_=workshop::shotLimit(w);t.heat_=0;t.lock_=0;t.delay_=0;t.angle_=0;t.flash_=0;}
 }
 bool counter(const std::string&id){return transact([&](Frame&f){return f.yard.counter(id);});}
 std::string buyLot(){return transact([](Frame&f){return f.yard.buyLot();});}
 int buyMetal(const std::string&id){return transact([&](Frame&f){return f.yard.buyMetal(id);});}
 bool exchange(bool open){return transact([&](Frame&f){return f.yard.exchange(open);});}
 bool environment(bool open){return transact([&](Frame&f){return f.yard.environment(open);});}
 std::string step(double dt,double move,bool a,bool b,bool toolHeld=false){
  // Validate even while modal. Candidate-copy before any Visit or tool publication.
  if(!std::isfinite(dt)||dt<=0||dt>3600||!std::isfinite(move))throw std::runtime_error("Invalid yard session tick");
  return transact([&](Frame&f){auto before=f.yard.visit().stage;auto panel=f.yard.step(dt,move,a,b);auto after=f.yard.visit().stage;
   if(before=="hold"&&after=="capture")f.captured=true;
   if(before=="release"&&after=="hold"&&f.captured)f.departed=true;
   const bool fort=f.yard.visit().def().fortress;
   //285 En F0 embarcar (board→berth) suelta amarras al instante, como dejarFortaleza:
   //al completar release→hold la sesión queda departed y sale por el flujo ordinario.
   if(fort&&before=="board"&&after=="berth")f.yard.visit_.go("release");
   if(!panel.empty()){
    if(f.tool)f.tool->interrupt();
    if(fort&&panel=="chest")watchroom::play(f.events,"panel",1);
   }else if(fort){
    if(f.tool)f.tool->forceFire(); //285 forceFortressWeapon cada frame (scene_game.js)
    f.yard.visit_.fortRecharge(dt); //285 player.service: la recarga corre en el astillero
    if(f.yard.visit().walk())stepFortFrame(f,dt,toolHeld);
    if(!f.yard.state_.eva.valid())throw std::runtime_error("Invalid fort loot state");
   }
   return panel;
  });
 }
 //285 stepFort (fort_watch.js): efectos, botín en suelo, guarnición, bolts y herramienta.
 void stepFortFrame(Frame&f,double dt,bool held){
  auto&v=f.yard.visit_;
  v.fortStepEffects(dt);
  v.fortStepLoot(dt,f.yard.state_.eva,f.events);
  if(!v.fortGuardAlive())return;
  v.fortStepGuards(dt,f.events);
  v.fortStepBolts(dt,f.events);
  if(!f.tool)return;
  auto&u=*f.tool;
  if(held&&u.fire()){
   auto view=v.fortView();
   if(view){
    const FortUnitView*best=nullptr;double bd=96;
    for(auto&q:view->units){double d=std::abs(q.x-v.eva.x);if(d<=bd){bd=d;best=&q;}}
    if(best){int s=watchroom::sign(best->x-v.eva.x);if(s)v.eva.facing=s;}
   }
  }
  if(!held)u.release();
  if(u.step(dt,held&&u.fire())){
   v.fortSpawnBolt(u.angle());
   watchroom::tone(f.events,315,.047,.16);
   if(u.lock()>0)watchroom::tone(f.events,157,.12,.065);
  }
 }
 watchroom::Events drainEvents()const{auto out=std::move(live_->events);live_->events.clear();return out;}
 std::string fortToast()const{return live_->yard.visit_.fortTakeToast();}
 //285 Cofre F0 (operaciones del controlador: 0 cerrar, 2 tomar; slot/qty como Chest*).
 int fortChestChange(int operation,int slot,double qty){
  active();
  if(!live_->yard.visit().def().fortress)return -1;
  return transact([&](Frame&f)->int{
   if(f.yard.modal()!="chest")return -1;
   if(operation==0){f.yard.fortChestClose();return 0;}
   if(operation!=2)return -1;
   return f.yard.fortChestTake(slot,qty);
  });
 }
 //285 Expulsión forzada (yardDefeat de scene_game.js): deja la sesión lista para
 //takeDeparture con las constantes del traje restauradas si heal (sin tocar el fuel).
 bool forceFortressEject(bool heal){
  if(settled_||!live_->yard.visit().def().fortress)return false;
  transact([&](Frame&f){
   f.captured=true;f.departed=true;
   f.yard.close();
   auto&v=f.yard.visit_;v.fortCloseBox();v.go("hold");
   v.node="D0";v.eva.x=v.doorFoot();v.eva.y=0;v.eva.facing=1; //285 el archivo exige hold en D0: la visita queda aparcada en el muelle
   if(heal){v.eva.health=v.eva.maxHealth;v.eva.shield=v.eva.maxShield;v.eva.shieldRechargeDelay=0;}
   if(f.tool)f.tool->interrupt();
   return 0;
  });
  return true;
 }
 //285 Factoría de sesión fortaleza: la misma puerta que el ctor ordinario, con el
 //plano F0 adoptado en ambos frames y la visita puesta en berth (o walk si es prueba).
 static std::unique_ptr<Session> fortress(uint32_t systemSeed,supply::State state,double fuel,const J&toolData,const catalog::Station&def,const J&body,const J&record,bool testMode=false){
  auto out=std::make_unique<Session>(systemSeed,std::move(state),fuel,toolData);
  out->adoptFortress(def,body,record,testMode);
  return out;
 }
 bool systems(bool open){active();return systemsOwned(open);}
 cargo::Change reactorChange(bool install,int index=0){active();return reactorChangeOwned(install,index,nullptr);}
 cargo::Context cargoContext()const{return live_->yard.cargoContext();}
 std::string cargoReason(cargo::Operation op,int index,int qty=1)const{return live_->yard.cargoReason(op,index,qty);}
 cargo::Change cargoChange(cargo::Operation op,int index,int qty=1){active();return cargoChangeOwned(op,index,qty,nullptr);}
private:
 // The station owner alone may refresh its settled receipt; never reopen a settled Session.
 cargo::Change cargoChangeOwned(cargo::Operation op,int index,int qty,std::unique_ptr<const Departure>*receipt){
  if(settled_&&(!receipt||!*receipt))return {0,"settled",false};
  auto why=cargoReason(op,index,qty);if(!why.empty())return {0,std::move(why),false};
  epochAvailable();auto candidate=std::make_unique<Frame>(*live_);auto r=candidate->yard.cargoChange(op,index,qty);if(!r.changed)return r;
  publishResources(std::move(candidate),receipt);return r;
 }
 //104 Candidates never leave the private Station/ReturnFlight call chain. No
 // token, callback, raw resource import or asynchronous commit is exposed.
 struct PreparedResources {
  std::unique_ptr<Frame>live,origin;
  std::unique_ptr<const Departure>delivery;
 };
 struct ReturnedChange {cargo::Change result;PreparedResources resources;};
 PreparedResources prepareResources(std::unique_ptr<Frame>candidate)const{
  auto origin=std::make_unique<Frame>(*origin_);
  // Rebase ALL resources, not just bags, preserving the original reset boundary.
  origin->yard.publish(resources(*candidate));origin->tool=candidate->tool;
  if(origin->tool)origin->tool->interrupt();
  auto &oe=origin->yard.visit_.eva;const auto &ce=candidate->yard.visit_.eva;
  oe.health=ce.health;oe.shield=ce.shield;oe.jetFuel=ce.jetFuel;oe.shieldRechargeDelay=ce.shieldRechargeDelay;
  origin->yard.visit_.fuel=candidate->yard.visit_.fuel;
  std::unique_ptr<const Departure>delivery;if(settled_)delivery.reset(new Departure(*candidate));
  return {std::move(candidate),std::move(origin),std::move(delivery)};
 }
 void commitResources(PreparedResources&&p,std::unique_ptr<const Departure>*receipt)noexcept{
  live_.swap(p.live);origin_.swap(p.origin);if(settled_)receipt->swap(p.delivery);++epoch_;
 }
 void publishResources(std::unique_ptr<Frame>candidate,std::unique_ptr<const Departure>*receipt){
  auto prepared=prepareResources(std::move(candidate));commitResources(std::move(prepared),receipt);
 }
 //106 Captive suit service is computed from THIS settled live owner only.
 // No caller supplies vitals, maxima, tool snapshot, stocks or elapsed history.
 ReturnedChange prepareReturnedService(double dt,const Departure*receipt)const{
  if(!settled_||!receipt)throw std::runtime_error("No settled return suit");
  if(!std::isfinite(dt)||dt<=0||dt>1)throw std::runtime_error("Invalid returned suit service tick");
  const auto&before=live_->yard.visit_.eva;
  double delay=before.shieldRechargeDelay>0?std::max(0.,before.shieldRechargeDelay-dt):0;
  double shield=before.shieldRechargeDelay>0?before.shield:std::min(before.maxShield,before.shield+dt*25);
  auto tool=live_->tool;bool changed=shield!=before.shield||delay!=before.shieldRechargeDelay;
  if(tool){const auto&old=*live_->tool;tool->interrupt();tool->step(dt,false);
   changed=changed||old.waitRelease()!=tool->waitRelease()||old.heat()!=tool->heat()||old.lock()!=tool->lock()||old.delay()!=tool->delay()||old.flash()!=tool->flash();}
  if(!changed)return {{0,"",false},{}};
  epochAvailable();auto candidate=std::make_unique<Frame>(*live_);
  auto&e=candidate->yard.visit_.eva;e.shield=shield;e.shieldRechargeDelay=delay;candidate->tool=std::move(tool);
  return {{0,"",true},prepareResources(std::move(candidate))};
 }
 //110 Sole caller is the settled Station/Return chain, never a public State
 // import. Equipment/core/locker remain owned here; only the actual
 // simulated suit/bags/tool and opted-in CR return from the complete private surface candidate.
 ReturnedChange prepareReturnedSurface(const surface::State&s,const Departure*receipt)const{
  if(!settled_||!receipt)throw std::runtime_error("No current returned surface receipt");
  const auto&v=live_->yard.state_;auto caps=suit::Capabilities::fromLevels(v.work.levels);
  if(s.credits&&(*s.credits<0||*s.credits>workshop::MAX_CREDITS))throw std::runtime_error("Invalid current portable balance");
  const auto&u=s.encounter.unit;const auto&sh=s.encounter.shield;
  if(!s.inventory.valid()||!s.cargoHold.valid()||s.inventory.slots.size()!=16||s.cargoHold.slots.size()!=32||
     s.inventory.stockEpoch>9007199254740991ULL||s.cargoHold.stockEpoch>9007199254740991ULL||
     !std::isfinite(s.player.fuel)||s.player.fuel<0||s.player.fuel>caps.maxJet()||
     !std::isfinite(sh.value)||sh.value<0||sh.value>caps.maxShield()||!std::isfinite(sh.delay)||sh.delay<0||sh.delay>99||
     !std::isfinite(u.heat)||u.heat<0||u.heat>caps.shots()||!std::isfinite(u.lock)||u.lock<0||u.lock>2||
     !std::isfinite(u.delay)||u.delay<0||u.delay>.18||!std::isfinite(u.angle)||!std::isfinite(u.flash)||u.flash<0||u.flash>.065)
   throw std::runtime_error("Invalid simulated current surface resources");
  s.vital.validate(caps);s.rescue.validate(s.world.width(),s.world.height());recovery::requirePair(s.rescue,s.vital,&s.inventory,caps);
  auto tool=live_->tool;
  if(tool){auto&t=*tool;t.fire_=u.fire;t.waitRelease_=u.waitRelease;t.cap_=caps.shots();t.heat_=u.heat;t.lock_=u.lock;t.delay_=u.delay;t.angle_=u.angle;t.flash_=u.flash;}
  const auto&old=live_->tool;const auto&ev=live_->yard.visit_.eva;
  bool changed=(s.credits&&*s.credits!=v.work.credits)||s.inventory.slots!=v.eva.slots||s.cargoHold.slots!=v.cargo.slots||s.inventory.stockEpoch!=v.eva.stockEpoch||s.cargoHold.stockEpoch!=v.cargo.stockEpoch||
   s.vital.health!=ev.health||s.player.fuel!=ev.jetFuel||sh.value!=ev.shield||sh.delay!=ev.shieldRechargeDelay;
  if(tool)changed=changed||tool->fire()!=old->fire()||tool->waitRelease()!=old->waitRelease()||tool->heat()!=old->heat()||tool->lock()!=old->lock()||tool->delay()!=old->delay()||tool->angle()!=old->angle()||tool->flash()!=old->flash();
  if(!changed)return {{0,"",false},{}};
  epochAvailable();auto candidate=std::make_unique<Frame>(*live_);
  auto&st=candidate->yard.state_;auto&eva=candidate->yard.visit_.eva;
  if(s.credits)st.work.credits=*s.credits;
  st.eva=s.inventory;st.cargo=s.cargoHold;st.health=eva.health=s.vital.health;st.shield=eva.shield=sh.value;
  st.jetFuel=eva.jetFuel=s.player.fuel;st.shieldRechargeDelay=eva.shieldRechargeDelay=sh.delay;candidate->tool=std::move(tool);
  return {{0,"",true},prepareResources(std::move(candidate))};
 }
 // Same closed landed cabin authority as093/096, now prepare-only so ReturnFlight
 // can finish its resource projection BEFORE Session, origin or receipt changes.
 ReturnedChange prepareReturnedCargo(cargo::Operation op,int index,int qty,const Departure*receipt)const{
  if(!settled_||!receipt)return {{0,"settled",false},{}};
  cargo::Context c;c.aboard=true;c.free=false;c.phase="landed";
  auto why=cargo::commandReason(live_->yard.state_.eva,live_->yard.state_.cargo,c,op,index,qty);
  if(!why.empty())return {{0,std::move(why),false},{}};
  epochAvailable();auto candidate=std::make_unique<Frame>(*live_);
  auto r=cargo::change(candidate->yard.state_.eva,candidate->yard.state_.cargo,c,op,index,qty);
  if(!r.changed)return {std::move(r),{}};
  auto prepared=prepareResources(std::move(candidate));return {std::move(r),std::move(prepared)};
 }
 //153 Fixed private debit, used ONLY after Journey validates a physical jump.
 ReturnedChange prepareReturnedJump(int cost,const Departure*receipt)const{
  if(!settled_||!receipt||(cost!=20&&cost!=40&&cost!=60)||!live_->yard.state_.core.installed||live_->yard.state_.core.charge<cost)throw std::runtime_error("Invalid RI-01 crossing debit");
  epochAvailable();auto candidate=std::make_unique<Frame>(*live_);candidate->yard.state_.core.charge-=cost;
  return {{cost,"",true},prepareResources(std::move(candidate))};
 }
 //165 Igual que prepareReturnedReactor pero sin lado "recarga": sólo intenta instalar.
 ReturnedChange prepareReturnedAlcaudon(int index,const Departure*receipt)const{
  if(!settled_||!receipt)return {{0,"settled",false},{}};
  auto why=alcaudon::installReason(live_->yard.state_.eva,reactor::Cabin{true,false,false,"landed"},live_->yard.state_.alcaudon,index);
  if(!why.empty())return {{0,std::move(why),false},{}};
  epochAvailable();
  auto eva=live_->yard.state_.eva;auto mod=live_->yard.state_.alcaudon;
  why=alcaudon::installAlcaudon(eva,mod,reactor::Cabin{true,false,false,"landed"},index);if(!why.empty())return {{0,std::move(why),false},{}};
  auto candidate=std::make_unique<Frame>(*live_);candidate->yard.state_.eva=std::move(eva);candidate->yard.state_.alcaudon=mod;
  return {{1,"",true},prepareResources(std::move(candidate))};
 }
 ReturnedChange prepareReturnedReactor(bool install,int index,const Departure*receipt)const{
  if(!settled_||!receipt)return {{0,"settled",false},{}};
  reactor::State r;r.core=live_->yard.state_.core;r.eva=live_->yard.state_.eva;
  r.cabin={true,false,false,"landed"};if(!install)r.service={"systems","reactor","","",false};
  auto why=install?reactor::installReason(r,index):reactor::chargeQuote(r).why;
  if(!why.empty())return {{0,std::move(why),false},{}};
  epochAvailable();int n=1;
  if(install){why=reactor::installCore(r,index);if(!why.empty())return {{0,std::move(why),false},{}};}
  else {auto charged=reactor::rechargeCore(r);if(!charged.why.empty())return {{0,std::move(charged.why),false},{}};n=charged.n;}
  auto candidate=std::make_unique<Frame>(*live_);
  candidate->yard.state_.eva=std::move(r.eva);candidate->yard.state_.core=r.core;
  return {{n,"",true},prepareResources(std::move(candidate))};
 }
 //089 Same resource publication path as cargo, including rebased origin and held receipt.
 cargo::Change reactorChangeOwned(bool install,int index,std::unique_ptr<const Departure>*receipt){
  if(settled_&&(!receipt||!*receipt))return {0,"settled",false};
  auto why=install?live_->yard.installReason(index):live_->yard.chargeQuote().why;if(!why.empty())return {0,std::move(why),false};
  epochAvailable();auto candidate=std::make_unique<Frame>(*live_);auto r=candidate->yard.reactorChange(install,index);if(!r.changed)return r;
  publishResources(std::move(candidate),receipt);return r;
 }
 bool systemsOwned(bool open){
  if(!live_->yard.systemsReason(open).empty())return false;
  auto candidate=std::make_unique<Frame>(*live_);if(!candidate->yard.systems(open))return false;live_.swap(candidate);return true;
 }

public:
 std::string vendKit(){return transact([](Frame&f){return f.yard.vendKit();});}
 int recycle(const std::string&id="scrap",const std::string&batch="all"){return transact([&](Frame&f){return f.yard.recycle(id,batch);});}
 std::string upgrade(const std::string&id){return transact([&](Frame&f){auto result=f.yard.upgrade(id);consumeFits(f);return result;});}
 std::string liner(const std::string&id){return transact([&](Frame&f){return f.yard.liner(id);});}
 supply::MillResult mill(const J&want={}){return transact([&](Frame&f){return f.yard.mill(want);});}
 std::string buyCore(){return transact([](Frame&f){return f.yard.buyCore();});}
 bool shipyardPage(bool shrike){return live_->yard.shipyardPage(shrike);}
 std::string buyAlcaudon(){return transact([](Frame&f){return f.yard.buyAlcaudon();});}
 //165 Instalación AC-01 en cabina; mismo patrón que reactorChangeOwned (transacción
 // cerrada sobre candidate). No hay "recarga" de AC-01.
 std::string alcaudonReason(int index)const{return live_->yard.alcaudonReason(index);}
 cargo::Change alcaudonChangeOwned(int index,std::unique_ptr<const Departure>*receipt){
  if(settled_&&(!receipt||!*receipt))return {0,"settled",false};
  auto why=live_->yard.alcaudonReason(index);if(!why.empty())return {0,std::move(why),false};
  epochAvailable();auto candidate=std::make_unique<Frame>(*live_);why=candidate->yard.alcaudonChange(index);if(!why.empty())return {0,std::move(why),false};
  publishResources(std::move(candidate),receipt);return {1,"",true};
 }
 cargo::Change alcaudonChange(int index){return alcaudonChangeOwned(index,nullptr);}
 std::unique_ptr<const Departure> takeDeparture(){
  if(settled_||!live_->departed||live_->yard.visit().stage!="hold"||!live_->yard.modal().empty())return {};
  std::unique_ptr<const Departure>out(new Departure(*live_));settled_=true;return out;
 }
private:
 //076 rebuild the immutable receipt from the ONE settled session in a joint
 // archive. Do not unset settled_ and call takeDeparture() a second time.
 static std::unique_ptr<const Departure> settledReceipt(const Session&s) {
  if(!s.settled_)throw std::runtime_error("Station receipt needs a settled session");
  return std::unique_ptr<const Departure>(new Departure(*s.live_));
 }
 //075 only the actual station owner can request a repeat visit. No raw inventory
 // setter, origin-surface reload, settled-session reset or arbitrary station ticket.
 void rebaseArrivalFuel(double fuel){
  if(settled_||!std::isfinite(fuel)||fuel<=0||fuel>100)throw std::runtime_error("Invalid repeat arrival fuel");
  live_->yard.visit_.fuel=fuel;origin_->yard.visit_.fuel=fuel;
 }
 //285 Adopta el plano F0 en ambos frames y pone la visita en berth (acoplado, como
 //fondeaFortaleza) o en walk/D0 si es la prueba del Banco. El frame origin queda en
 //hold con relojes a cero: es la base de rebase, nunca una visita.
 void adoptFortress(const catalog::Station&def,const J&body,const J&record,bool testMode){
  live_->yard.visit_.adoptFortress(def,body,record);
  origin_->yard.visit_.adoptFortress(def,body,record);
  auto&v=live_->yard.visit_;
  v.go(testMode?"walk":"berth");v.node="D0";v.eva.x=v.doorFoot();v.eva.y=0;v.eva.facing=1;v.seen={"D0"};
  live_->captured=true;
  if(live_->tool)live_->tool->forceFire();
  origin_->tool=live_->tool;
 }
 //154 Fixed private physical-arrival factory. It never reopens the old Session.
 // Stock/work/core/tool/millCount remain the expedition's current paid values.
 static std::unique_ptr<Session> regionalArrival(uint32_t seed,const Session&previous,const Departure&current,double fuel,const Region*memory){
  if(!previous.settled_||current.stationSeed()!=previous.yard().visit().def().seed||!std::isfinite(fuel)||fuel<=0||fuel>100)throw std::runtime_error("Invalid regional arrival");
  auto state=current.state();auto&so=state.storage;auto target="native-system-seed:"+std::to_string(seed);
  if(so.star==target||so.habitation||so.locker.used()||so.locker.stockEpoch)throw std::runtime_error("Regional source alias or unsupported occupied locker");
  // Each progress object changes partitions exactly once. Never overwrite an
  // existing source entry, duplicate a remote locker, or normalize caller data.
  auto oldkey=web::u16(so.star),newkey=web::u16(target);
  if(so.distant.has(oldkey))throw std::runtime_error("Duplicate regional source partition");
  auto progress=catalog::object();if(so.distant.has(newkey)){
   progress=so.distant.get(newkey);if(progress.type!=J::Object)throw std::runtime_error("Invalid target source partition");
   auto it=std::find(so.distant.keys.begin(),so.distant.keys.end(),newkey);auto at=size_t(it-so.distant.keys.begin());so.distant.keys.erase(it);so.distant.values.erase(so.distant.values.begin()+at);
  }
  catalog::put(so.distant,web::narrow(oldkey).c_str(),so.progress);so.progress=std::move(progress);so.star=target;so.body="S0";
  auto out=std::make_unique<Session>(seed,std::move(state),fuel);out->live_->tool=current.tool();if(out->live_->tool)out->live_->tool->interrupt();
  if(memory){memory->validate(seed);auto&v=out->live_->yard.visit_;v.seen=memory->seen;v.clock=memory->clock;v.saleTime=memory->sale;v.millTime=memory->mill;}
  out->origin_=std::make_unique<Frame>(*out->live_);out->origin_->yard.visit_.clock=0;
  return out;
 }
 static std::unique_ptr<Session> revisit(uint32_t systemSeed,const Session&previous,
                                       const Departure&current) {
  if(!previous.settled_ || current.stationSeed()!=previous.yard().visit().def().seed ||
     current.stationSeed()!=catalog::makeYard(systemSeed).seed)
   throw std::runtime_error("Repeat visit must use the same completed ordinary station");
  auto candidate=std::make_unique<Session>(systemSeed,current.state(),current.fuel());
  // The constructor accepts save-shaped tool data and normalizes it. NEVER use
  // that normalization to reimport a live upgraded tool (heat<cap while locked is
  // legitimate after fit). Copy the exact unit, fencing input but not heat/lock.
  candidate->live_->tool=current.tool();
  if(candidate->live_->tool)candidate->live_->tool->interrupt();
  auto&next=candidate->live_->yard.visit_;
  const auto&old=previous.live_->yard.visit_;
  next.seen=old.seen;
  next.clock=old.clock;
  next.saleTime=old.saleTime;
  next.millTime=old.millTime;
  // Reset/checkpoint base belongs to THIS new visit, never to the first migration.
  candidate->origin_=std::make_unique<Frame>(*candidate->live_);
  // Archive071 requires every visit origin to start at clock=timer=0. The live
  // presentation clock may continue; origin metadata must still obey that codec.
  candidate->origin_->yard.visit_.clock=0;
  return candidate;
 }
};
} // namespace vy::yard

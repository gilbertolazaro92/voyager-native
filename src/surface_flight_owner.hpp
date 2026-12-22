#pragma once
#include "surface_state.hpp"
#include "cargo_command.hpp"
#include "ship_flight.hpp"
#include "surface_tick.hpp"
#include "ground_surface_view.hpp"
#include "habitat_foundation.hpp"
#include <memory>
//073 owns the actual edited native surface + ground passenger + physical flight.
// Legacy frame-only branch remains compatible;113 adds explicit complete initial
// State/tick and Journey5 consumption through the actual PC scene.
#include "habitat_interior.hpp"
#include "beacon_flight_weather.hpp"
#include "selene_runtime.hpp"
namespace vy::expedition {
class StationArchive; //076 reads/restores frozen history ONLY, never a public flight import.
class JourneyArchive; //078 unified record; no exposed physical-frame setter.
class SurfaceFlight {
 friend class JourneyArchive;
 friend class Journey; //118 private natural-body staging; no public stock/frame injection
 friend class YardTransit;
 friend class ReturnFlight; //103 stages physical frames jointly with its current surface view
 friend class StationArchive;
 struct Surface {
  std::string raw,name;World world;SaveMeta meta;Player player;surface::Habitat habitat;surface::Systems systems;
  explicit Surface(const std::string&bytes):raw(bytes){
   auto record=parsePrototype(bytes);
   if(record.version<24||record.version>43||!record.meta.access||!record.meta.inventory||!record.meta.cargoHold)throw std::runtime_error("Surface flight requires complete native24to43");
   auto staged=surface::restore(record);name=staged.natural.name;world=std::move(staged.world);meta=std::move(staged.meta);player=staged.player;habitat=std::move(staged.habitat);systems=std::move(staged.systems);
  }
 };
 struct Frame {ship::Flight ship;ship::Passenger eva;};
 std::shared_ptr<const Surface>surface_;
 std::unique_ptr<Frame>live_,origin_;
 std::shared_ptr<const int>lineage_=std::make_shared<const int>(0);
 uint64_t epoch_=0;
 std::unique_ptr<surface::State>ground_;
 struct Quiet {void play(const char*,double)const{}};
 void epochAvailable()const{if(epoch_==std::numeric_limits<uint64_t>::max())throw std::runtime_error("Initial ground epoch exhausted");}
 static void syncGround(surface::State&s,const Frame&f){if(surface::insideRoom(s)&&!f.ship.free())throw std::runtime_error("Interior requires free physical EVA");s.access=static_cast<const ship::Access&>(f.ship);s.player=f.eva;}
 void commitGround(std::unique_ptr<surface::State>s,std::unique_ptr<Frame>f){
  epochAvailable();validate(*f);s->vital.validate();s->encounter.unit.validate();s->encounter.shield.validate();s->rescue.validate(s->world.width(),s->world.height());recovery::requirePair(s->rescue,s->vital,&s->inventory);
  if(!s->inventory.valid()||!s->cargoHold.valid()||s->inventory.slots.size()!=16||s->cargoHold.slots.size()!=32||s->inventory.stockEpoch>9007199254740991ULL||s->cargoHold.stockEpoch>9007199254740991ULL)throw std::runtime_error("Invalid initial current stock");
  rooms::validateCash(s->credits,s->rooms?&*s->rooms:nullptr,s->ruins?&*s->ruins:nullptr,s->catalogueOrigin?std::optional<uint32_t>{catalog::originBody(*s->catalogueOrigin).seed}:std::nullopt);
  // Nothing allocates or validates after the first publication.
  ground_.swap(s);live_.swap(f);++epoch_;
 }
 std::string currentNative()const{
  if(!ground_)return retainedSurface();
  const auto&s=*ground_;auto m=s.capture(surface_->meta.relief.value_or(false),1);
  // Full persistent Native environment AND actual initial base-suit stock.
  // Physical frame is separate; never serialize flight phases as Native access.
  ship::Passenger dummy;dummy.putOnSurface(s.world,s.surfaceShipX);dummy.fuel=s.player.fuel;
  ship::Access access;access.x=s.surfaceShipX;access.y=ship::floor(s.world,access.x);m.access=ship::AccessState::capture(access,dummy);
  int bag[5]{};for(int k=0;k<5;++k)bag[k]=s.inventory.count(bagItemIds[k]);
  auto raw=serializePrototype(s.world,dummy,bag,&m);if(raw.size()>4*1024*1024)throw std::runtime_error("Initial ground archive limit");return raw;
 }
 // Freeze evolved history at the ACTUAL transit boundary only. Keep a private
 // runtime copy for cancellation; arrival consumes frozen history, not old stock.
 std::unique_ptr<SurfaceFlight>freezeCurrent()const{
  if(!ground_)return stageHistory(*this);
  auto next=SurfaceFlight::open(currentNative());next->live_=std::make_unique<Frame>(*live_);next->ground_=std::make_unique<surface::State>(*ground_);return next;
 }
 static void validate(const Frame&f){
  for(double n:{f.ship.x,f.ship.y,f.ship.vx,f.ship.vy,f.ship.fuel,f.ship.altitude,f.ship.spaceBlend,f.ship.clock,f.ship.elapsed,f.ship.targetY,f.eva.x,f.eva.y,f.eva.t})if(!std::isfinite(n)||std::abs(n)>1e12)throw std::runtime_error("Unbounded surface flight state");
  if(f.ship.fuel<0||f.ship.fuel>100)throw std::runtime_error("Invalid surface flight fuel");
 }
 template<class Fn>auto transact(Fn fn){auto next=std::make_unique<Frame>(*live_);auto result=fn(*next);validate(*next);live_.swap(next);return result;}
 explicit SurfaceFlight(const std::string&raw):surface_(std::make_shared<const Surface>(raw)){
  auto frame=std::make_unique<Frame>();frame->ship=ship::Flight(surface_->systems.access);frame->eva=surface_->systems.passenger;frame->ship.altitudeAt(surface_->world);validate(*frame);origin_=std::make_unique<Frame>(*frame);live_.swap(frame);
 }
 //109 Typed staging of a VALIDATED immutable history, not a raw loader or a
 // checkpoint import. Fresh lineage/epoch; mutable physical frames never alias.
 // Only the existing Station/Journey friends can use it. Raw decode stays strict.
 struct StagedTag {};
 SurfaceFlight(StagedTag,const SurfaceFlight&s):surface_(s.surface_),live_(std::make_unique<Frame>(*s.live_)),origin_(std::make_unique<Frame>(*s.origin_)){
  live_->eva.events={};origin_->eva.events={};validate(*live_);validate(*origin_);
 }
 static std::unique_ptr<SurfaceFlight>stageHistory(const SurfaceFlight&s){
  return std::unique_ptr<SurfaceFlight>(new SurfaceFlight(StagedTag{},s));
 }
 // No procedural replay, no fieldLayout, and no Native stock projection into
 // the current receipt. All mutable flora/liquids/etc are copied by value.
 std::unique_ptr<surface::State>materialize()const{
  const auto&s=*surface_;
  return std::make_unique<surface::State>(surface::State::assemble(s.meta.identity,s.name,s.world,s.meta,s.habitat,s.systems,480,270));
 }
public:
 using CargoOp=cargo::Operation;
 using CargoResult=cargo::Change;
 struct Presence {uint32_t systemSeed;std::string body;double x,altitude;std::optional<catalog::StellarOrigin>stellar;};
 class Checkpoint {
  friend class SurfaceFlight;
  std::shared_ptr<const int>lineage_;uint64_t epoch_;Frame frame_;
  Checkpoint(std::shared_ptr<const int>id,uint64_t epoch,const Frame&f):lineage_(std::move(id)),epoch_(epoch),frame_(f){}
 public:Checkpoint(const Checkpoint&)=default;Checkpoint(Checkpoint&&)=default;
 };
 SurfaceFlight(const SurfaceFlight&)=delete;SurfaceFlight&operator=(const SurfaceFlight&)=delete;
 static std::unique_ptr<SurfaceFlight>open(const std::string&raw){return std::unique_ptr<SurfaceFlight>(new SurfaceFlight(raw));}
 static void replace(std::unique_ptr<SurfaceFlight>&target,const std::string&raw){auto candidate=open(raw);target.swap(candidate);}
 const World&world()const{return ground_?ground_->world:surface_->world;}const SaveMeta&retainedMeta()const{return surface_->meta;}
 const std::string&retainedSurface()const{return surface_->raw;}
 // Immutable restored environment. Its Native resource metadata is historical
 // during ReturnFlight; it must NEVER become a source of spendable stock.
 const surface::Habitat&habitat()const{return surface_->habitat;}
 const surface::Systems&retainedSystems()const{return surface_->systems;}
 const ship::Flight&ship()const{return live_->ship;}const ship::Passenger&passenger()const{return live_->eva;}
 //087 Cargo uses the same live physical access and one immutable surface snapshot.
 // No caller-supplied geometry, inventories, prices or resource snapshots.
 int64_t credits()const{return ground_?ground_->credits.value_or(0):surface_->meta.credits.value_or(0);}
 //080 Unknown is not zero: a fresh import without credits metadata reports nullopt so the HUD shows CR / -- instead of fabricating 0.
 std::optional<int64_t> creditsOption()const{return ground_?ground_->credits:surface_->meta.credits;}
 //254 Dev banco (entrada a la expedición; jamás en marcha): combustible y
 //crédito al máximo + unidad EVA recargada. Las mejoras del taller (niveles,
 //filtros, AC) viajan por work/alcaudon del propietario real (ver Journey);
 //aquí viven el casco y la cuenta portátil.
 void devGrant(bool ammo,int64_t creditFloor){
  if(ammo){live_->ship.fuel=100.;if(ground_){ground_->encounter.unit.heat=0;ground_->encounter.unit.lock=0;ground_->encounter.unit.delay=0;}}
  if(creditFloor>0&&ground_){auto current=ground_->credits.value_or(0);ground_->credits=std::max(current,creditFloor);}
 }
 const Inventory&evaStock()const{return ground_?ground_->inventory:*surface_->meta.inventory;}
 const Inventory&holdStock()const{return ground_?ground_->cargoHold:*surface_->meta.cargoHold;}
 cargo::Context cargoContext()const{return cargo::ground(world(),ship(),passenger());}
 std::string cargoReason(CargoOp op,int index,int qty=1)const{
  if(ground_&&ground_->beaconLogOpen)return "beacon-log";
  if(op!=CargoOp::Send&&op!=CargoOp::Withdraw&&op!=CargoOp::Match&&op!=CargoOp::FavoriteEva&&op!=CargoOp::FavoriteHold)return "unknown";
  if(qty!=1&&qty!=10&&qty!=64)return "amount";
  if(ground_){if((ground_->roomChest>=0||ground_->roomGate.modal))return "chest";if(ground_->rescue.phase)return "recovery";return cargo::commandReason(evaStock(),holdStock(),cargoContext(),op,index,qty);}
  const auto&m=surface_->meta;
  if(m.returns&&m.returns->first.phase)return "recovery";
  const bool hold=op==CargoOp::Withdraw||op==CargoOp::FavoriteHold;
  const auto&stock=hold?holdStock():evaStock();
  if(op!=CargoOp::Match&&(!stock.index(index)||!stock.slots[size_t(index)]))return "empty";
  auto context=cargoContext();auto link=cargo::link(context);
  if(op==CargoOp::FavoriteEva)return context.free||context.aboard?"":"ramp";
  if(op==CargoOp::FavoriteHold)return link.withdraw?"":"cabin";
  return cargo::reason(evaStock(),holdStock(),op==CargoOp::Send?"send":op==CargoOp::Withdraw?"withdraw":"match",index,link);
 }
 CargoResult cargoChange(CargoOp op,int index,int qty=1){
  CargoResult result;result.why=cargoReason(op,index,qty);if(!result.why.empty())return result;
  if(ground_){
   auto next=std::make_unique<surface::State>(*ground_);auto r=cargo::change(next->inventory,next->cargoHold,cargoContext(),op,index,qty);if(!r.changed)return r;
   Quiet quiet;next->fieldBook.step(next->inventory,next->cargoHold,0,false,quiet);
   auto frame=std::make_unique<Frame>(*live_);commitGround(std::move(next),std::move(frame));return r;
  }
  if(epoch_==std::numeric_limits<uint64_t>::max())throw std::runtime_error("Cargo checkpoint epoch exhausted");
  // Copy the RESTORED world and complete metadata, never generate fresh terrain.
  // All resource edits/serialization/validation finish BEFORE a single pointer swap.
  auto next=std::make_shared<Surface>(*surface_);auto&e=*next->meta.inventory;auto&h=*next->meta.cargoHold;
  if(op==CargoOp::FavoriteEva||op==CargoOp::FavoriteHold){(op==CargoOp::FavoriteEva?e:h).favorite(index);result.changed=true;}
  else{auto moved=cargo::execute(e,h,cargoContext(),op==CargoOp::Send?"send":op==CargoOp::Withdraw?"withdraw":"match",index,qty);result.n=moved.n;result.why=std::move(moved.why);result.changed=result.n>0;}
  if(!result.changed)return result;
  if(!e.valid()||!h.valid()||e.slots.size()!=16||h.slots.size()!=32)throw std::runtime_error("Invalid staged cargo stock");
  int bag[5]{};for(int i=0;i<5;++i)bag[i]=e.count(bagItemIds[i]);
  next->systems.inventory=e;next->systems.cargo=h;next->systems.book.bind(next->meta.book.value_or(book::Record{}),next->systems.inventory,next->systems.cargo);
  next->raw=serializePrototype(next->world,next->player,bag,&next->meta);(void)parsePrototype(next->raw);
  surface_=std::move(next);++epoch_; // no allocation/IO after joint publication
  // Pre-cargo trajectory checkpoints cannot roll back/duplicate resource changes.
  return result;
 }
 bool nameChange(int operation,const std::string&text={}){
  if(ground_&&ground_->beaconLogOpen)return false;
  if(!ground_||!ship::accessPhase(ship().phase))return false;auto next=std::make_unique<surface::State>(*ground_);if(!surface::nameChange(*next,operation,text))return false;auto frame=std::make_unique<Frame>(*live_);commitGround(std::move(next),std::move(frame));return true;
 }
 int lockerChange(int operation,int slot=0,int qty=1){
  if(ground_&&ground_->beaconLogOpen)return -1;
  if(!ground_||!ship::accessPhase(ship().phase))return -1;
  auto next=std::make_unique<surface::State>(*ground_);int n=surface::lockerChange(*next,operation,slot,qty);if(n<0)return -1;
  Quiet quiet;next->fieldBook.step(next->inventory,next->cargoHold,0,false,quiet);auto frame=std::make_unique<Frame>(*live_);commitGround(std::move(next),std::move(frame));return n;
 }
 int chestChange(int operation,int slot=0,int qty=1){
  if(ground_&&ground_->beaconLogOpen)return -1;
  if(!ground_||!ship::accessPhase(ship().phase))return -1;
  auto next=std::make_unique<surface::State>(*ground_);int n=surface::chestChange(*next,operation,slot,qty,ground_->credits.value_or(0));if(n<0)return -1;
  Quiet quiet;next->fieldBook.step(next->inventory,next->cargoHold,0,false,quiet);auto frame=std::make_unique<Frame>(*live_);commitGround(std::move(next),std::move(frame));return n;
 }
 bool context(){
  if(!ground_)return transact([&](Frame&f){return f.ship.context(surface_->world,f.eva);});
  if(ground_->rescue.phase||(ground_->roomChest>=0||ground_->roomGate.modal))return false;
  {auto next=std::make_unique<surface::State>(*ground_);bool inside=surface::insideRoom(*next);if((next->beaconLogOpen&&surface::beaconContext(*next))||(surface::nearName(*next)&&surface::nameChange(*next,1))||(surface::nearLocker(*next)&&surface::lockerChange(*next,1)>=0)||surface::habitatContext(*next)||surface::roomContext(*next)||selene201::context(*next)!=selene201::Event::None||surface::beaconContext(*next)){auto frame=std::make_unique<Frame>(*live_);frame->eva=next->player;commitGround(std::move(next),std::move(frame));return true;}if(inside)return false;}
  auto frame=std::make_unique<Frame>(*live_);bool changed=frame->ship.context(world(),frame->eva);if(!changed)return false;
  auto next=std::make_unique<surface::State>(*ground_);syncGround(*next,*frame);commitGround(std::move(next),std::move(frame));return true;
 }
 bool primary(){
  if(!ground_)return transact([](Frame&f){return f.ship.primary();});
  if(ground_->beaconLogOpen||ground_->rescue.phase||surface::insideRoom(*ground_))return false;
  auto frame=std::make_unique<Frame>(*live_);bool changed=frame->ship.primary();if(!changed)return false;
  auto next=std::make_unique<surface::State>(*ground_);syncGround(*next,*frame);commitGround(std::move(next),std::move(frame));return true;
 }
 void step(double dt,double axisX=0,double axisY=0){
  if(!ground_){transact([&](Frame&f){f.ship.step(surface_->world,f.eva,dt,axisX,axisY);return true;});return;}
  if(!std::isfinite(dt)||dt<=0||dt>1||!std::isfinite(axisX)||!std::isfinite(axisY)||std::abs(axisX)>1||std::abs(axisY)>1)throw std::runtime_error("Invalid initial flight tick");
  if(ground_->beaconLogOpen)return;
  if(ship::accessPhase(live_->ship.phase)){surface::TickInput i;i.dt=dt;i.drive=axisX;i.thrust=std::max(0.,-axisY);i.swim=axisY;stepSurface(i);return;}
  auto frame=std::make_unique<Frame>(*live_);frame->ship.step(world(),frame->eva,dt,axisX,axisY,surface::habitatReservations(*ground_));
  auto next=std::make_unique<surface::State>(*ground_);if(next->habitat)next->habitat->t=habitat164::progress(next->habitat->t,dt);if(auto sky=surface::prepareBeaconFlightSky(*next,dt,frame->ship.x,frame->ship.spaceBlend))surface::publishBeaconFlightSky(*next,std::move(*sky));syncGround(*next,*frame);if(next->selene&&frame->ship.spaceBlend<.5)selene201::survey(*next->selene,next->world,frame->ship.x,frame->ship.y);commitGround(std::move(next),std::move(frame));
 }
 using SurfaceView=GroundSurfaceView;
 bool surfaceActive()const{return bool(ground_);}
 SurfaceView surface()const{if(!ground_)throw std::runtime_error("Initial ground inactive");return SurfaceView(*ground_,{});}
 bool activateSurface(){
  if(ground_||!ship::accessPhase(ship().phase)||ship().mooredWreck)return false;
  auto next=materialize();syncGround(*next,*live_);auto frame=std::make_unique<Frame>(*live_);commitGround(std::move(next),std::move(frame));return true;
 }
 std::string bookReason(int id=-1)const{
  if(!ground_||!ship().seated()||ground_->rescue.phase)return "cabin";
  if(id!=-1&&(!Inventory::item(id)||!book::contains(ground_->fieldBook.data.known,id)))return "unknown";
  return "";
 }
 bool readBook(int id){
  if(ground_&&ground_->beaconLogOpen)return false;
  if(id<0||!bookReason(id).empty()||!book::contains(ground_->fieldBook.data.unread,id))return false;
  epochAvailable();auto next=ground_->fieldBook;next.read(id);book::validate(next.data);
  static_assert(std::is_nothrow_move_assignable_v<book::Field>);
  ground_->fieldBook=std::move(next);++epoch_;return true;
 }
 bool foundHabitat(int slot,double offset){
  if(ground_&&ground_->beaconLogOpen)return false;
  if(!ground_||!ship().free())return false;
  auto next=std::make_unique<surface::State>(*ground_);if(!surface::foundHabitat(*next,slot,offset))return false;
  auto frame=std::make_unique<Frame>(*live_);commitGround(std::move(next),std::move(frame));return true;
 }
 bool toggleSurfaceTool(){
  if(ground_&&ground_->beaconLogOpen)return false;
  if(ground_&&ground_->habitatVisit)return false;
  if(!ground_||(ground_->roomChest>=0||ground_->roomGate.modal)||ground_->rescue.phase||!ground_->access.free())return false;
  auto next=std::make_unique<surface::State>(*ground_);next->encounter.unit.toggle();next->drillRun.reset();next->floraTool.reset();next->padFireAim.reset();auto frame=std::make_unique<Frame>(*live_);commitGround(std::move(next),std::move(frame));return true;
 }
 surface::TickResult stepSurface(const surface::TickInput&i){
  surface::validate(i);if(!ground_||!ship::accessPhase(ship().phase))throw std::runtime_error("No initial ground tick authority");
  if(ground_->beaconLogOpen||ground_->roomChest>=0)return {};
  auto next=std::make_unique<surface::State>(*ground_);Strata climate;climate.p=&next->world;
  constexpr uint8_t ids[]={BIO_TEMPLATE,BIO_DESERT,BIO_TUNDRA,BIO_VOLCANIC,BIO_CRYSTAL,BIO_BARREN,BIO_PRAIRIE,BIO_HOT_WASTE,BIO_ICE_WASTE,BIO_REGOLITH};for(auto b:next->vegetation->nativeBiomes)climate.biomes.push_back(ids[int(b)]);
  auto input=i;input.beaconBlend=ship().spaceBlend;auto result=surface::advance(*next,input,[&](double x){return weather::fromVisual(climate.mixAt(x));});Quiet quiet;if(!result.gateActive)next->fieldBook.step(next->inventory,next->cargoHold,i.dt,false,quiet);
  auto frame=std::make_unique<Frame>(*live_);static_cast<ship::Access&>(frame->ship)=next->access;frame->eva=next->player;frame->ship.altitudeAt(next->world);commitGround(std::move(next),std::move(frame));return result;
 }
 recovery::Context recoveryContext()const{const auto&s=*ground_;return {s.world,s.surfaceWater,s.crust,ship::foot(s.world,s.access.x),ship::footY(s.world,s.access.x),s.player.h,&s.surfaceLava};}
 std::string recoveryReason(bool collect,uint64_t id=0)const{
  if(ground_&&ground_->beaconLogOpen)return "beacon-log";
  if(!ground_||(ground_->roomChest>=0||ground_->roomGate.modal)||ground_->rescue.phase||!ground_->access.free())return "ground-free";
  const auto&s=*ground_;if(!s.rescue.enabled||s.rescue.rows.empty())return "no-load";if(!collect)return "";
  auto*q=s.rescue.get(id);if(!q||s.rescue.selected!=id)return "selection";
  if(!surface::roomReach(s,id,recoveryContext().reachable(s.player,*q,true)))return "out-of-reach";
  if(s.inventory.stockEpoch>=9007199254740991ULL)return "epoch";
  auto missing=recovery::plan(s.inventory,*q).missing;return missing?"capacity:"+std::to_string(missing):"";
 }
 cargo::Change recoveryChange(bool collect,uint64_t id=0,bool exact=false){
  auto why=recoveryReason(collect,id);if(!why.empty())return {0,std::move(why),false};
  if(!collect&&exact&&!ground_->rescue.get(id))return {0,"missing-signal",false};
  auto next=std::make_unique<surface::State>(*ground_);int amount=0;
  if(collect){for(auto&a:next->rescue.get(id)->load)if(a)amount+=a.n;auto ctx=recoveryContext();if(surface::roomCollect(*next,id,ctx))throw std::runtime_error("Initial recovery disagreement");Quiet quiet;next->fieldBook.step(next->inventory,next->cargoHold,0,false,quiet);}
  else{auto&v=next->rescue;size_t k=0;for(size_t n=0;n<v.rows.size();++n)if(exact?v.rows[n].id==id:v.rows[n].id==v.selected){k=exact?n:(n+1)%v.rows.size();break;}if(v.selected==v.rows[k].id)return {0,"",false};v.selected=v.rows[k].id;}
  auto frame=std::make_unique<Frame>(*live_);commitGround(std::move(next),std::move(frame));return {amount,"",true};
 }
 // Current observation only, NOT a transferable permission/token. Future consumers
 // must ask THIS owner live, not accept a cached view as station/travel authority.
 std::optional<Presence>orbit()const{
  if(!surface_->meta.origin||!live_->ship.canNavigate())return {};
  const auto&o=*surface_->meta.origin;return Presence{o.systemSeed,o.body,live_->ship.x,live_->ship.altitude,o.stellar};
 }
 Checkpoint checkpoint()const{return Checkpoint(lineage_,epoch_,*live_);}
 bool restore(const Checkpoint&p){if(ground_||p.lineage_!=lineage_||p.epoch_!=epoch_)return false;auto next=std::make_unique<Frame>(p.frame_);validate(*next);live_.swap(next);return true;}
 void reset(){if(ground_)throw std::runtime_error("Frame-only reset cannot roll back active initial ground");if(epoch_==std::numeric_limits<uint64_t>::max())throw std::runtime_error("Surface flight checkpoint epoch exhausted");auto next=std::make_unique<Frame>(*origin_);live_.swap(next);++epoch_;}
};
} // namespace vy::expedition

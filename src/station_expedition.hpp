#pragma once
#include "yard_transit.hpp"
#include "yard_departure_commit.hpp"

namespace vy::expedition {
//075 in-memory authoritative receiver of a REAL074 ordinary station departure.
// It is station hold, NOT a teleport back to the historical planet, a disk save,
// an App scene or a claim of route/contact parity. Borrowed views expire on commit.
class ReturnFlight;
class StationArchive; //076 bounded joint station record, not a native App save.
class StationExpedition {
 friend class StationArchive;
 friend class ReturnFlight;
 std::unique_ptr<SurfaceFlight>surfaceHistory_;
 std::unique_ptr<yard::Session>session_; // settled in hold; active during a repeat visit
 std::unique_ptr<const yard::Session::Departure>held_;
 uint32_t systemSeed_;
 std::string body_;
 uint64_t visitNumber_=1;
 StationExpedition(uint32_t seed,std::string body):systemSeed_(seed),body_(std::move(body)){}
 //104 Only this settled owner's real ReturnFlight may stage/publish these.
 // The candidate is stack-confined; no public prepare handle or stale token.
 auto prepareReturnedCargo(cargo::Operation op,int index,int qty)const{
  return session_->prepareReturnedCargo(op,index,qty,held_.get());
 }
 void debitCrossing(int cost){auto p=session_->prepareReturnedJump(cost,held_.get());publishReturned(std::move(p));}
 auto prepareReturnedReactor(bool install,int index)const{
  return session_->prepareReturnedReactor(install,index,held_.get());
 }
 auto prepareReturnedAlcaudon(int index)const{
  return session_->prepareReturnedAlcaudon(index,held_.get());
 }
 auto prepareReturnedSurface(const surface::State&s)const{
  return session_->prepareReturnedSurface(s,held_.get());
 }
 auto prepareReturnedService(double dt)const{
  return session_->prepareReturnedService(dt,held_.get());
 }
 void publishReturned(yard::Session::ReturnedChange&&p)noexcept{
  session_->commitResources(std::move(p.resources),&held_);
 }
 void visiting()const {
  if(!session_ || held_ || session_->settled())
   throw std::runtime_error("No active station visit");
 }
public:
 StationExpedition(const StationExpedition&)=delete;
 StationExpedition&operator=(const StationExpedition&)=delete;
 // Returns null for a missing, travelling, cancelled, incomplete or already
 // externally consumed departure. No source mutation in any of those cases.
 static std::unique_ptr<StationExpedition>accept(std::unique_ptr<YardTransit>&source) {
  if(!source || !source->origin_ || !source->arrived_ || source->candidate_ ||
     source->arrived_->settled())return {};
  auto system=catalog::originSystem(*source->origin_->retainedMeta().origin);
  if(!system.yard || system.yard->id!=source->to_ ||
     source->arrived_->yard().visit().def().seed!=system.yard->seed)
   throw std::runtime_error("Transit station identity mismatch");
  // Allocate the receiver and all copied resources BEFORE touching the source.
  auto out=std::unique_ptr<StationExpedition>(new StationExpedition(source->systemSeed_,source->to_));
  if(!yard::DepartureCommit::into(source->arrived_,out->held_))return {};
  // Only no-throw moves/deletion after the staged session+delivery publication.
  out->surfaceHistory_=std::move(source->origin_);
  out->session_=std::move(source->arrived_);
  source.reset();
  return out;
 }
 uint32_t systemSeed()const{return systemSeed_;}
 const std::string&body()const{return body_;}
 uint64_t visitNumber()const{return visitNumber_;}
 //254 Dev banco (entrada a la expedición; jamás en marcha): concesiones sobre
 //el taller actual (visita activa o egreso liquidado). Nunca toca el historial
 //helado de la superficie.
 void devGrant(const vy::workshop::DevSeed&seed){
  if(session_){session_->devGrant(seed);return;}
  if(held_){const auto&d=*held_;auto&state=const_cast<vy::supply::State&>(d.state());supply::devBenchGrantState(state,seed);return;}
 }
 bool holding()const{return bool(held_);}
 const SurfaceFlight&retainedSurfaceHistory()const{return *surfaceHistory_;}
 const yard::Session&session()const{return *session_;}
 const yard::Session::Departure&resources()const {
  if(!held_)throw std::runtime_error("Resources are owned by the active visit");
  return *held_;
 }
 // Re-docking in the SAME station. No transit, different destination or fuel gift.
 // Allocations happen before losing the held receiver; the old Session is settled.
 bool dockAgain() {
  if(!held_||!session_->yard().modal().empty())return false;
  if(session_->yard().visit().def().fortress)return false; //285: F0 se reaborda desde órbita (stageFortress), nunca dockAgain
  if(visitNumber_==std::numeric_limits<uint64_t>::max())
   throw std::runtime_error("Station visit counter exhausted");
  auto candidate=yard::Session::revisit(systemSeed_,*session_,*held_);
  session_.swap(candidate);
  held_.reset();
  ++visitNumber_;
  return true;
 }
 // One coordinated in-memory acceptance; repeated calls cannot apply a delivery
 // twice. No external callback, separate inventory assignment or raw-snapshot load.
 bool acceptDeparture() {
  if(held_)return false;
  return yard::DepartureCommit::into(session_,held_);
 }
 // Deliberately no mutable Session/SurfaceFlight getter, reset, restore, arbitrary
 // resource import or takeDeparture escape hatch while this owner is active.
 //088 Both visiting and held cargo belong to this station. Frozen planet is history only.
 const Inventory&evaStock()const{return session_->yard().state().eva;}
 const Inventory&holdStock()const{return session_->yard().state().cargo;}
 cargo::Context cargoContext()const{return session_->cargoContext();}
 std::string cargoReason(cargo::Operation op,int index,int qty=1)const{return session_->cargoReason(op,index,qty);}
 cargo::Change cargoChange(cargo::Operation op,int index,int qty=1){return session_->cargoChangeOwned(op,index,qty,holding()?&held_:nullptr);}
 std::string systemsReason(bool open)const{return session_->yard().systemsReason(open);}
 bool systems(bool open){return session_->systemsOwned(open);}
 std::string installReason(int index)const{return session_->yard().installReason(index);}
 reactor::ChargeQuote chargeQuote()const{return session_->yard().chargeQuote();}
 cargo::Change reactorChange(bool install,int index=0){return session_->reactorChangeOwned(install,index,holding()?&held_:nullptr);}
 reactor::CoreQuote coreQuote()const{return reactor::coreQuote(session_->yard().reactorState());}
 reactor::Reading reserve()const{return reactor::reserve(session_->yard().state().core);}
 void close(){visiting();session_->close();}
 std::string step(double dt,double move,bool a,bool b,bool toolHeld=false){visiting();return session_->step(dt,move,a,b,toolHeld);}
 //285 Interior F0: predicado, cofre, cues de combate y avisos de la visita.
 bool fortress()const{return session_->yard().visit().def().fortress;}
 int fortChestChange(int operation,int slot,double qty){visiting();return session_->fortChestChange(operation,slot,qty);}
 watchroom::Events drainFortEvents()const{return session_->drainEvents();}
 bool fortEject(bool heal){return session_->forceFortressEject(heal);} //285 yardDefeat
 const yard::Visit&fortVisit()const{return session_->yard().visit();}
 std::string fortToast()const{return session_->fortToast();}
 const std::optional<yard::FortBoxLive>&fortBoxLive()const{return session_->yard().visit().fortBoxLive();}
 bool counter(const std::string&id){visiting();return session_->counter(id);}
 std::string buyLot(){visiting();return session_->buyLot();}
 int buyMetal(const std::string&id){visiting();return session_->buyMetal(id);}
 bool exchange(bool open){visiting();return session_->exchange(open);}
 bool environment(bool open){visiting();return session_->environment(open);}
 std::string vendKit(){visiting();return session_->vendKit();}
 int recycle(const std::string&id="scrap",const std::string&batch="all"){visiting();return session_->recycle(id,batch);}
 std::string upgrade(const std::string&id){visiting();return session_->upgrade(id);}
 std::string liner(const std::string&id){visiting();return session_->liner(id);}
 supply::MillResult mill(const catalog::J&want={}){visiting();return session_->mill(want);}
 std::string buyCore(){visiting();return session_->buyCore();}
 //165 AC-01: misma ceremonia que el RI-01 pero sin "recarga".
 bool shipyardPage(bool shrike){visiting();return session_->shipyardPage(shrike);}
 std::string buyAlcaudon(){visiting();return session_->buyAlcaudon();}
 std::string alcaudonReason(int index)const{if(holding())return "service";return session_->alcaudonReason(index);}
 cargo::Change alcaudonChange(int index){return session_->alcaudonChangeOwned(index,holding()?&held_:nullptr);}
};
} // namespace vy::expedition

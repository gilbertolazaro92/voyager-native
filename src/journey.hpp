#pragma once
#include "return_flight.hpp"
#include "surface_new_game.hpp"
#include "jump_quote.hpp"
#include "journey_recovery_index.hpp"

namespace vy::expedition {
class JourneyArchive;
//078 One authoritative owner for the SUPPORTED chain. No mutable child getters,
// cross-phase checkpoint restore, station->old-planet reset or generic callback.
class Journey {
 friend class JourneyArchive;
 std::unique_ptr<SurfaceFlight>flight_;
 std::unique_ptr<YardTransit>transit_;
 std::unique_ptr<StationExpedition>station_;
 std::unique_ptr<ReturnFlight>return_;
 //118 Parked full Native environments are inert, stock-empty. Only flight_ (or
 // existing station/return resource owner) is spendable. Pending arrival is private.
 std::map<std::string,std::string>parked_;
 struct BodyLeg {std::string destination;double elapsed=0;std::unique_ptr<SurfaceFlight>next;std::unique_ptr<ReturnFlight>paid;std::map<std::string,std::string>parked;};
 std::unique_ptr<BodyLeg>bodyLeg_;
 //153 Other stars contain ONLY inert environments, never resource owners.
 bool crossed_=false;uint32_t galaxySeed_=0;
 using Worlds=std::map<std::string,std::string>;
 std::map<int,Worlds>away_;
 //154 No resource owner in dormant ordinary-station memories.
 std::map<int,yard::Region>regions_;
 static constexpr size_t MAX_GALACTIC_WORLDS=64;
 size_t galacticWorlds()const{size_t n=1+parked_.size();for(const auto&v:away_)n+=v.second.size();return n;}

 static constexpr size_t MAX_PARKED=24;
 static std::string parkedNative(const SurfaceFlight&source);
 static void validateParked(const std::string&raw,uint32_t seed,const std::string&id,const std::optional<catalog::StellarOrigin>&stellar={});
 std::unique_ptr<BodyLeg>prepareBody(const std::string&destination)const;

 Journey()=default;
 void flying()const{if(!flight_||bodyLeg_)throw std::runtime_error("Journey is not in surface/flight state");}
 void travelling()const{if(!transit_)throw std::runtime_error("Journey has no local transit");}
 void atStation()const{if(!station_)throw std::runtime_error("Journey has no station owner");}
public:
 enum class Phase {Flight,Transit,Arrival,Station,Return};
 Journey(const Journey&)=delete;Journey&operator=(const Journey&)=delete;
 static std::unique_ptr<Journey>open(const std::string&native){
  auto out=std::unique_ptr<Journey>(new Journey);out->flight_=SurfaceFlight::open(native);return out;
 }
 //116 Explicit NEW import policy. Legacy open()/archive resume never silently
 // activates an old journey. Prepare the full113 owner before any disk write.
 static std::unique_ptr<Journey>openInitialSurface(const std::string&native){
  auto candidate=open(native);
  if(!candidate->activateInitialSurface())throw std::runtime_error("Native no admite EVA inicial completa");
  return candidate;
 }
 Phase phase()const{
  if(bodyLeg_)return bodyLeg_->elapsed>=YardTransit::DURATION?Phase::Arrival:Phase::Transit;
  if(return_)return return_->outbound()?(return_->outboundArrived()?Phase::Arrival:Phase::Transit):Phase::Return;
  if(flight_)return Phase::Flight;
  if(transit_)return transit_->arrived()?Phase::Arrival:Phase::Transit;
  if(station_)return Phase::Station;
  throw std::runtime_error("Empty journey owner");
 }
 const SurfaceFlight&flight()const{flying();return *flight_;}
 const YardTransit&transit()const{travelling();return *transit_;}
 const StationExpedition&station()const{atStation();return *station_;}
 const ReturnFlight&returning()const{if(!return_)throw std::runtime_error("No return owner");return *return_;}
 // Read-only dispatch for consumers of either the first or a repeat passage.
 struct Passage {std::string from,to;double elapsed,duration,fuel,jet;bool arrived;};
 bool naturalPassage()const{return bool(bodyLeg_);}
 size_t parkedCount()const{return parked_.size();}
 bool visitedBody(const std::string&id)const{return parked_.count(id)!=0;}
 //155 Extract only provenance from already validated inert Native text. These
 // records are private; callers cannot inject unvalidated text through this view.
 std::vector<catalog::Origin> surfaceOrigins()const{
  std::vector<catalog::Origin> out;
  auto inert=[&](const std::string&raw){size_t pos=raw.find("\nCATALOG26 ");if(pos==std::string::npos)pos=raw.find("\nCATALOG25 ");if(pos==std::string::npos)throw std::runtime_error("Missing inert surface provenance");
   std::istringstream in(raw.substr(pos+1,raw.find('\n',pos+1)-pos-1));std::string tag;int rev=0;catalog::Origin o;in>>tag>>rev>>o.systemSeed>>o.body;o.recipe=tag=="CATALOG26"?2:1;
   if(rev>=3){catalog::StellarOrigin st;in>>st.galaxySeed>>st.star;o.stellar=st;}if(rev==4){int v=0,w=0;uint32_t seed=0;in>>v>>seed>>w;o.surfaceWidth=w;}if(!in)throw std::runtime_error("Invalid inert chart provenance");out.push_back(std::move(o));};
  for(const auto&v:parked_)inert(v.second);for(const auto&star:away_)for(const auto&v:star.second)inert(v.second);
  const SurfaceFlight* current=flight_.get();if(return_)current=&return_->trajectory();if(station_)current=&station_->retainedSurfaceHistory();if(transit_)current=&transit_->retainedOrigin();
  if(current&&current->retainedMeta().origin)out.push_back(*current->retainedMeta().origin);
  if(bodyLeg_){const auto* pending=bodyLeg_->next.get();if(bodyLeg_->paid)pending=&bodyLeg_->paid->trajectory();if(pending&&pending->retainedMeta().origin)out.push_back(*pending->retainedMeta().origin);}
  return out;
 }
 std::string bodyTravelReason(const std::string&destination)const;
 bool interstellar()const{return crossed_;}
 size_t regionalStations()const{return regions_.size();}
 size_t distantStars()const{return away_.size();}
 std::string jumpReason(const std::string&star)const;
 bool jump(const std::string&star);
 bool repeatPassage()const{return return_&&return_->outbound();}
 std::optional<SurfaceFlight::Presence>orbit()const{
  if(bodyLeg_)return {};
  if(return_)return return_->arrived()&&!return_->outbound()?return_->trajectory().orbit():std::optional<SurfaceFlight::Presence>{};
  return flight_?flight_->orbit():std::optional<SurfaceFlight::Presence>{};
 }
 Passage passage()const{
  if(bodyLeg_){const auto&source=return_?return_->trajectory():*flight_;auto o=source.retainedMeta().origin;return {o->body,bodyLeg_->destination,bodyLeg_->elapsed,YardTransit::DURATION,source.ship().fuel,source.passenger().fuel,bodyLeg_->elapsed>=YardTransit::DURATION};}
  if(repeatPassage())return {return_->to(),return_->from(),return_->outboundElapsed(),ReturnFlight::DURATION,return_->trajectory().ship().fuel,return_->resources().state().jetFuel,return_->outboundArrived()};
  travelling();return {transit_->from(),transit_->to(),transit_->elapsed(),YardTransit::DURATION,transit_->retainedOrigin().ship().fuel,transit_->retainedOrigin().passenger().fuel,transit_->arrived()};
 }
 bool beginReturn(); // defined at the joint archive staging boundary
 bool context(){if(return_)return false;flying();return flight_->context();}
 suit::Capabilities capabilities()const{
  if(return_)return return_->capabilities();
  if(station_)return suit::Capabilities::fromLevels(station_->session().yard().state().work.levels,station_->session().yard().state().work.mine);
  return {}; // initial flight/transit are still Native base suits, not historical station stock
 }
 const Inventory&evaStock()const{if(return_)return return_->evaStock();if(flight_)return flight_->evaStock();atStation();return station_->evaStock();}
 const Inventory&holdStock()const{if(return_)return return_->holdStock();if(flight_)return flight_->holdStock();atStation();return station_->holdStock();}
 cargo::Context cargoContext()const{if(return_)return return_->cargoContext();if(flight_)return flight_->cargoContext();atStation();return station_->cargoContext();}
 std::string cargoReason(cargo::Operation op,int index,int qty=1)const{if(bodyLeg_)return "phase";
  if(return_)return return_->cargoReason(op,index,qty);
  if(flight_)return flight_->cargoReason(op,index,qty);
  if(station_)return station_->cargoReason(op,index,qty);return "phase";
 }
 cargo::Change cargoChange(cargo::Operation op,int index,int qty=1){if(bodyLeg_)return {0,"phase",false};
  if(return_)return return_->cargoChange(op,index,qty);
  if(flight_)return flight_->cargoChange(op,index,qty);
  if(station_)return station_->cargoChange(op,index,qty);return {0,"phase",false};
 }
 std::optional<catalog::Origin> recoveryLocation()const{
  if(bodyLeg_||transit_||return_&&(!return_->arrived()||return_->outbound()))return {};
  if(station_)return station_->retainedSurfaceHistory().retainedMeta().origin;
  if(return_)return return_->trajectory().retainedMeta().origin;
  return flight_?flight_->retainedMeta().origin:std::nullopt;
 }
 std::vector<signals::Signal> recoveryIndex()const{
  auto location=recoveryLocation();if(!location)return {};std::vector<signals::Signal> out;
  auto append=[&](const std::string&raw){auto v=signals::inert(raw);out.insert(out.end(),std::make_move_iterator(v.begin()),std::make_move_iterator(v.end()));};
  for(const auto&v:parked_)append(v.second);for(const auto&star:away_)for(const auto&v:star.second)append(v.second);
  const recovery::State* state=nullptr;const rooms::Record*room=nullptr;int width=0;
  if(station_){const auto&f=station_->retainedSurfaceHistory();if(f.retainedMeta().returns)state=&f.retainedMeta().returns->first;width=f.world().cols;if(f.retainedMeta().rooms)room=&*f.retainedMeta().rooms;}
  else if(return_){state=&return_->surface_->rescue;width=return_->surface_->world.cols;if(return_->surface_->rooms)room=&*return_->surface_->rooms;}
  else if(flight_){state=flight_->ground_?&flight_->ground_->rescue:flight_->retainedMeta().returns?&flight_->retainedMeta().returns->first:nullptr;width=flight_->world().cols;room=flight_->ground_&&flight_->ground_->rooms?&*flight_->ground_->rooms:flight_->retainedMeta().rooms?&*flight_->retainedMeta().rooms:nullptr;}
  if(state&&!state->rows.empty()){auto name=catalog::originBody(*location).name;for(const auto&r:state->rows){auto s=signals::summary(*location,width,r,true,state->selected,name);signals::interior(s,room);out.push_back(std::move(s));}}
  return out;
 }
 std::string signalReason(const signals::Key&key)const{auto at=recoveryLocation();if(!at||!signals::sameWorld(key,*at))return "different-world";auto why=recoveryReason(false);if(!why.empty())return why;return surface().recovery().get(key.id)?"":"missing-signal";}
 cargo::Change selectSignal(const signals::Key&key){auto why=signalReason(key);if(!why.empty())return {0,std::move(why),false};return return_?return_->recoveryChange(false,key.id,true):flight_->recoveryChange(false,key.id,true);}
 std::string recoveryReason(bool collect,uint64_t id=0)const{if(bodyLeg_)return "phase";return return_?return_->recoveryReason(collect,id):flight_?flight_->recoveryReason(collect,id):"phase";}
 cargo::Change recoveryChange(bool collect,uint64_t id=0){if(bodyLeg_)return {0,"phase",false};return return_?return_->recoveryChange(collect,id):flight_?flight_->recoveryChange(collect,id):cargo::Change{0,"phase",false};}
 bool surfaceActive()const{if(bodyLeg_)return false;return return_?return_->surfaceActive():flight_&&flight_->surfaceActive();}
 GroundSurfaceView surface()const{if(bodyLeg_)throw std::runtime_error("Ground suspended during local travel");if(return_)return return_->surface();flying();return flight_->surface();}
 std::string bookReason(int id=-1)const{if(bodyLeg_)return "phase";return flight_?flight_->bookReason(id):return_?return_->bookReason(id):"phase";}
 bool readBook(int id){if(bodyLeg_)return false;return flight_?flight_->readBook(id):return_&&return_->readBook(id);}
 bool activateInitialSurface(){if(bodyLeg_)return false;return flight_&&flight_->activateSurface();}
 bool cargoPanelReady()const{
  if(bodyLeg_)return false;
  if(return_)return return_->cargoPanelReady();
  if(flight_)return !flight_->surfaceActive()||(!surface().recovery().phase&&ship::accessPhase(flight_->ship().phase)&&(flight_->ship().free()||flight_->ship().seated()));
  return bool(station_);
 }
 bool foundHabitat(int slot,double offset){if(bodyLeg_||!modal().empty())return false;return return_?return_->foundHabitat(slot,offset):flight_&&flight_->foundHabitat(slot,offset);}
 bool surfaceContext(){if(bodyLeg_)return false;return return_?return_->surfaceContext():flight_&&flight_->surfaceActive()&&flight_->context();}
 surface::TickResult stepSurface(const surface::TickInput&i){if(bodyLeg_)throw std::runtime_error("Ground suspended during natural travel");if(return_)return return_->stepSurface(i);flying();return flight_->stepSurface(i);}
 bool toggleSurfaceTool(){if(bodyLeg_)return false;return return_?return_->toggleSurfaceTool():flight_&&flight_->toggleSurfaceTool();}
 bool primary(){if(bodyLeg_)return false;if(return_)return return_->primary();flying();return flight_->primary();}
 void stepFlight(double dt,double x=0,double y=0){if(bodyLeg_)throw std::runtime_error("Flight suspended during natural travel");if(return_){return_->step(dt,x,y);return;}flying();flight_->step(dt,x,y);}
 void resetFlight(){flying();flight_->reset();}
 void beginTransit(const std::string&destination){
  if(bodyLeg_)throw std::runtime_error("Natural leg already active");
  if(return_){auto p=orbit();auto sys=p?catalog::originSystem(p->systemSeed,p->stellar):catalog::System{};
   if(sys.yard&&destination==sys.yard->id){
    if(!return_->anchoredHere()){if(!crossed_||!p->stellar)throw std::runtime_error("Regional arrival requires a completed stellar crossing");auto m=regions_.find(p->stellar->star);if(m!=regions_.end()&&m->second.visits==std::numeric_limits<uint64_t>::max())throw std::runtime_error("Regional visit counter exhausted");}
    return_->beginOutbound(destination);return;}
   auto next=prepareBody(destination);bodyLeg_.swap(next);return;
  }
  flying();auto presence=flight_->orbit();auto system=presence?catalog::originSystem(presence->systemSeed,presence->stellar):catalog::System{};
  if(system.yard&&destination==system.yard->id){auto next=YardTransit::depart(flight_,destination);transit_.swap(next);return;}
  auto next=prepareBody(destination);bodyLeg_.swap(next);
 }
 bool stepTransit(double dt,bool suspended=false){if(bodyLeg_){if(!std::isfinite(dt)||dt<=0||dt>1)throw std::runtime_error("Invalid natural transit tick");if(suspended||bodyLeg_->elapsed>=YardTransit::DURATION)return false;bodyLeg_->elapsed=std::min(YardTransit::DURATION,bodyLeg_->elapsed+dt);return bodyLeg_->elapsed>=YardTransit::DURATION;}if(repeatPassage())return return_->stepOutbound(dt,suspended);travelling();return transit_->step(dt,suspended);}
 bool cancelTransit(){
  if(bodyLeg_){if(bodyLeg_->elapsed>=YardTransit::DURATION)return false;bodyLeg_.reset();return true;}
  if(repeatPassage())return return_->cancelOutbound();
  travelling();if(!transit_->cancelInto(flight_))return false;transit_.reset();return true;
 }
 bool acceptArrival(); //094 defined at the same bounded joint staging boundary
 int64_t credits()const{if(return_)return return_->resources().state().work.credits;if(flight_)return flight_->credits();if(transit_)return transit_->retainedOrigin().credits();atStation();return station_->session().yard().state().work.credits;}
 bool nameChange(int operation,const std::string&text={}){if(bodyLeg_)return false;if(return_)return return_->nameChange(operation,text);return flight_?flight_->nameChange(operation,text):false;}
 int lockerChange(int operation,int slot=0,int qty=1){if(bodyLeg_)return -1;if(return_)return return_->lockerChange(operation,slot,qty);return flight_?flight_->lockerChange(operation,slot,qty):-1;}
 int chestChange(int operation,int slot=0,int qty=1){if(bodyLeg_)return -1;if(return_)return return_->chestChange(operation,slot,qty);if(flight_)return flight_->chestChange(operation,slot,qty);return -1;}
 std::string modal()const{if(surfaceActive()&&surface().beaconLogOpen())return "beaconLog";if(surfaceActive()&&surface().roomChest()==habitat167::OPEN)return "name";if(surfaceActive()&&surface().roomChest()==habitat166::OPEN)return "locker";if(surfaceActive()&&surface().roomGate())return "passcode";if(surfaceActive()&&surface().roomChest()>=0)return "chest";if(return_)return return_->modal();return station_?station_->session().yard().modal():"";}
 std::string systemsReason(bool open)const{if(bodyLeg_)return "phase";if(return_)return return_->systemsReason(open);atStation();return station_->systemsReason(open);}
 std::string installReason(int index)const{if(bodyLeg_)return "phase";if(return_)return return_->installReason(index);atStation();return station_->installReason(index);}
 reactor::ChargeQuote chargeQuote()const{if(return_)return return_->chargeQuote();atStation();return station_->chargeQuote();}
 bool systems(bool open){if(bodyLeg_)return false;if(return_)return return_->systems(open);atStation();return station_->systems(open);}
 cargo::Change reactorChange(bool install,int index=0){if(bodyLeg_)return {0,"phase",false};if(return_)return return_->reactorChange(install,index);atStation();return station_->reactorChange(install,index);}
 bool acceptDeparture(){atStation();return station_->acceptDeparture();}
 bool dockAgain(){atStation();return station_->dockAgain();}
 void close(){atStation();station_->close();}
 std::string stepStation(double dt,double move,bool a,bool b){atStation();return station_->step(dt,move,a,b);}
 bool counter(const std::string&id){atStation();return station_->counter(id);}
 std::string buyLot(){atStation();return station_->buyLot();}
 int buyMetal(const std::string&id){atStation();return station_->buyMetal(id);}
 bool exchange(bool open){atStation();return station_->exchange(open);}
 bool environment(bool open){atStation();return station_->environment(open);}
 std::string vendKit(){atStation();return station_->vendKit();}
 int recycle(const std::string&id="scrap",const std::string&batch="all"){atStation();return station_->recycle(id,batch);}
 std::string upgrade(const std::string&id){atStation();return station_->upgrade(id);}
 std::string liner(const std::string&id){atStation();return station_->liner(id);}
 supply::MillResult mill(const catalog::J&want={}){atStation();return station_->mill(want);}
 std::string buyCore(){atStation();return station_->buyCore();}
 bool shipyardPage(bool shrike){atStation();return station_->shipyardPage(shrike);}
 std::string buyAlcaudon(){atStation();return station_->buyAlcaudon();}
 //165 AC-01: espejo de installReason/reactorChange para la cabina Alondra.
 std::string alcaudonReason(int index)const{if(bodyLeg_)return "phase";if(return_)return return_->alcaudonReason(index);atStation();return station_->alcaudonReason(index);}
 cargo::Change alcaudonChange(int index){if(bodyLeg_)return {0,"phase",false};if(return_)return return_->alcaudonChange(index);atStation();return station_->alcaudonChange(index);}
};
//118 All allocations, canonical environment loads and carry reconciliation precede
// pointer/map publication. No public arbitrary world, stock or orbit setter.
inline std::string Journey::bodyTravelReason(const std::string&destination)const{
 if(bodyLeg_||(!return_&&(!flight_||!flight_->ground_)))return "complete-surface";
 if(return_&&(!return_->arrived()||return_->outbound()||!return_->modal().empty()))return "return-not-ready";
 auto live=orbit();if(!live)return "physical-linked-orbit";
 const auto&f=return_?return_->trajectory().ship():flight_->ship();
 bool rescue=return_?return_->surface_->rescue.phase:flight_->ground_->rescue.phase;
 if(!f.aboard()||f.hatch>.001||f.ramp>.001||f.pilot<.999||rescue)return "sealed-cabin";
 auto system=catalog::originSystem(live->systemSeed,live->stellar);auto body=system.find(destination);auto origin=system.find(live->body);
 if(!origin||origin->danger||origin->fortress.value_or(false))return "hostile-origin-not-integrated";
 if(!body||body->id==live->body)return "different-natural-body";
 // Orbital combat/blockades are not implemented by this peaceful leg.
 if(body->danger||body->fortress.value_or(false))return "hostile-orbit-not-integrated";
 if(!parked_.count(destination)&&(parked_.size()>=MAX_PARKED||(crossed_&&galacticWorlds()>=MAX_GALACTIC_WORLDS)))return "visited-world-limit";
 return "";
}
inline std::string Journey::parkedNative(const SurfaceFlight&source){
 auto copy=source.freezeCurrent();auto&s=*copy->ground_;s.habitatVisit.reset();
 if(s.credits)s.credits=0;
 s.inventory=Inventory(16);s.cargoHold=Inventory(32);s.fieldBook={};s.fieldBook.bind({},s.inventory,s.cargoHold);
 s.player.fuel=100;s.vital.health=100;s.encounter.shield={};s.encounter.unit={};
 return copy->currentNative();
}
inline void Journey::validateParked(const std::string&raw,uint32_t seed,const std::string&id,const std::optional<catalog::StellarOrigin>&stellar){
 auto s=surface::State::open(raw);if(!s.catalogueOrigin||s.catalogueOrigin->systemSeed!=seed||s.catalogueOrigin->body!=id||s.catalogueOrigin->stellar!=stellar||
  s.habitatVisit||s.credits.value_or(0)||s.inventory.used()||s.cargoHold.used()||s.inventory.stockEpoch||s.cargoHold.stockEpoch||!s.fieldBook.data.known.empty()||!s.fieldBook.data.unread.empty()||
  s.player.fuel!=100||s.vital.health!=100||s.rescue.phase||s.encounter.shield.value!=100||s.encounter.shield.delay||s.encounter.unit.fire||s.encounter.unit.heat||s.encounter.unit.lock||s.encounter.unit.delay)
  throw std::runtime_error("Invalid inert parked full environment");
 auto system=catalog::originSystem(seed,stellar);if(!system.find(id))throw std::runtime_error("Invalid parked natural identity");
}
inline std::unique_ptr<Journey::BodyLeg>Journey::prepareBody(const std::string&destination)const{
 auto why=bodyTravelReason(destination);if(!why.empty())throw std::runtime_error("Natural travel: "+why);
 auto presence=*orbit();auto found=parked_.find(destination);
 auto raw=found==parked_.end()?surface::FreshOrigin{presence.systemSeed,destination,presence.stellar,bool(presence.stellar),bool(presence.stellar)}.native():found->second;
 if(found!=parked_.end())validateParked(raw,presence.systemSeed,destination,presence.stellar);
 auto next=SurfaceFlight::open(raw);next->ground_=next->materialize();
 auto&to=*next->ground_;const auto&from=return_?*return_->surface_:*flight_->ground_;
 to.credits=from.credits?from.credits:to.credits;to.inventory=from.inventory;to.cargoHold=from.cargoHold;to.fieldBook=from.fieldBook;
 to.fieldBook.bind(from.fieldBook.capture(from.inventory,from.cargoHold),to.inventory,to.cargoHold);
 to.vital=from.vital;to.encounter.shield=from.encounter.shield;to.encounter.unit=from.encounter.unit;
 auto frame=std::make_unique<SurfaceFlight::Frame>();auto&s=frame->ship;
 s=ship::Flight(to.access);s.x=to.surfaceShipX;s.y=ship::floor(to.world,s.x)-ship::SPACE_ALT;s.targetY=s.y;
 s.phase="flight";s.ramp=s.hatch=0;s.pilot=1;s.gear=0;s.fuel=return_?return_->trajectory().ship().fuel:flight_->ship().fuel;s.altitudeAt(to.world);
 frame->eva=return_?return_->trajectory().passenger():flight_->passenger();frame->eva.x=s.x;frame->eva.y=s.y-24*MODEL_SCALE;frame->eva.vx=frame->eva.vy=frame->eva.power=0;frame->eva.onGround=false;
 SurfaceFlight::syncGround(to,*frame);SurfaceFlight::validate(*frame);
 // Extended vitals/tool are validated by the existing Session projection below.
 if(!return_){to.vital.validate();to.encounter.shield.validate();to.encounter.unit.validate();}
 recovery::requirePair(to.rescue,to.vital,&to.inventory,capabilities());
 next->origin_=std::make_unique<SurfaceFlight::Frame>(*frame);next->live_.swap(frame);
 auto leg=std::make_unique<BodyLeg>();leg->destination=destination;leg->parked=parked_;
 std::string inert;
 if(return_){
  // Strip portable book too: only the live current owner carries discoveries.
  auto old=SurfaceFlight::open(return_->environment());old->ground_=old->materialize();inert=parkedNative(*old);
  // Destination history must be base-sentinel Native, never paid resources.
  auto clean=SurfaceFlight::open(raw);clean->ground_=clean->materialize();auto history=SurfaceFlight::open(parkedNative(*clean));
  history->live_=std::make_unique<SurfaceFlight::Frame>(*next->live_);
  auto held=return_->anchoredHere()?StationArchive::stageNaturalHeld(*return_->departure_,*history):StationArchive::stageHeld(*return_->departure_);
  auto paid=std::unique_ptr<ReturnFlight>(new ReturnFlight(std::move(held),std::move(history)));
  paid->surface_=std::move(next->ground_);ReturnFlight::current(*paid->surface_,*paid->departure_,*paid->trajectory_);paid->syncPhysical();
  paid->surfaceActive_=true;paid->elapsed_=ReturnFlight::DURATION;leg->paid.swap(paid);
 }else{inert=parkedNative(*flight_);leg->next.swap(next);}
 validateParked(inert,presence.systemSeed,presence.body,presence.stellar);
 leg->parked.erase(destination);leg->parked[presence.body]=std::move(inert);return leg;
}
} // namespace vy::expedition

#include "journey_crossing.hpp"

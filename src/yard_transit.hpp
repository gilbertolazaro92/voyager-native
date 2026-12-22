#pragma once
#include "surface_flight_owner.hpp"
#include "yard_session.hpp"
//074 transfer the physical surface-flight owner to its ordinary local station.
// In-memory only, no App activation, destination world fabrication or Native30.
namespace vy::expedition {
class StationExpedition; //075 consumes only a physically completed, unaccepted visit.
class StationArchive; //077 stages an arrived first visit without consuming this owner.
class JourneyArchive; //078 unified record; no exposed physical-frame setter.
class YardTransit {
 friend class JourneyArchive;
 friend class StationArchive;
 friend class StationExpedition;
 std::unique_ptr<SurfaceFlight>origin_;
 std::unique_ptr<yard::Session>candidate_,arrived_;
 uint32_t systemSeed_=0;std::string from_,to_;double elapsed_=0;
 YardTransit(uint32_t seed,std::string from,std::string to,std::unique_ptr<yard::Session>session):candidate_(std::move(session)),systemSeed_(seed),from_(std::move(from)),to_(std::move(to)){}
 static catalog::J tool(const combat::Unit&u){auto j=catalog::object();catalog::put(j,"v",catalog::json(1));catalog::put(j,"mode",catalog::json(u.fire?"fuego":"broca"));catalog::put(j,"heat",catalog::json(u.heat));catalog::put(j,"lock",catalog::json(u.lock));catalog::put(j,"delay",catalog::json(u.delay));return j;}
public:
 static constexpr double DURATION=1.7;
 YardTransit(const YardTransit&)=delete;YardTransit&operator=(const YardTransit&)=delete;
 // Strong ownership transfer: all validation/allocation completes before consuming source.
 static std::unique_ptr<YardTransit>depart(std::unique_ptr<SurfaceFlight>&source,const std::string&destination,const vy::workshop::DevSeed*seed=nullptr){
  if(!source)throw std::runtime_error("Missing physical flight owner");
  auto live=source->orbit();if(!live)throw std::runtime_error("Physical linked orbit required");
  auto system=catalog::originSystem(live->systemSeed,live->stellar);
  if(!system.yard||destination!=system.yard->id||destination==live->body)throw std::runtime_error("Ordinary station in this actual system required");
  auto frozen=source->surfaceActive()?source->freezeCurrent():nullptr;const auto&current=frozen?*frozen:*source;
  const auto&m=current.retainedMeta();if(!m.inventory||!m.cargoHold||!m.returns||!m.combat)throw std::runtime_error("Incomplete crew resources");
  supply::State state;state.work.credits=m.credits.value_or(0);state.eva=*m.inventory;state.cargo=*m.cargoHold;state.health=m.returns->second.health;state.shield=m.combat->shield.value;state.shieldRechargeDelay=m.combat->shield.delay;state.jetFuel=source->passenger().fuel;
  state.storage.star="native-system-seed:"+std::to_string(live->systemSeed);state.storage.body=destination;
  //254 Dev banco: el traje base nunca vuela con las mejoras; la síntesis del
  //primer taller las recibe de la semilla transitoria marcada en el menú.
  if(seed)supply::devBenchGrantState(state,*seed);
  auto session=std::make_unique<yard::Session>(live->systemSeed,std::move(state),source->ship().fuel,tool(m.combat->unit));
  auto out=std::unique_ptr<YardTransit>(new YardTransit(live->systemSeed,live->body,destination,std::move(session)));
  if(frozen){out->origin_=std::move(frozen);source.reset();}else out->origin_=std::move(source);return out;
 }
 const SurfaceFlight&retainedOrigin()const{if(!origin_)throw std::runtime_error("Transit cancelled");return *origin_;}
 uint32_t systemSeed()const{return systemSeed_;}const std::string&from()const{return from_;}const std::string&to()const{return to_;}double elapsed()const{return elapsed_;}
 bool travelling()const{return bool(candidate_);}bool arrived()const{return bool(arrived_);}
 // No ship, regeneration, suit service or free fuel ticking during the local transition.
 // Publication is a no-throw pointer move, never a partially installed destination.
 bool step(double dt,bool suspended=false){
  if(!std::isfinite(dt)||dt<=0||dt>1)throw std::runtime_error("Invalid local transit tick");
  if(!origin_||arrived_||suspended)return false;
  double next=elapsed_+dt;if(next<DURATION){elapsed_=next;return false;}
  elapsed_=next;arrived_=std::move(candidate_);return true;
 }
 // Only before arrival; no exposed destination/session can have earned rewards yet.
 bool cancelInto(std::unique_ptr<SurfaceFlight>&target){if(!candidate_||target)return false;candidate_.reset();target=std::move(origin_);return true;}
 yard::Session&yard(){if(!arrived_)throw std::runtime_error("No arrived station resource owner");return *arrived_;}
 const yard::Session&yard()const{if(!arrived_)throw std::runtime_error("No arrived station resource owner");return *arrived_;}
};
} // namespace vy::expedition

#pragma once
#include "station_expedition.hpp"
#include <charconv>
#include <set>

namespace vy::expedition {
//076 PREPARED, NOT COMPILED. Complete record of the supported station owner only.
// Never decodes into mutable SurfaceFlight or an App slot. Not a Native30 format.
class StationTransaction; //077 sole publisher of staged initial arrival.
class Journey; //078 integrates the existing initial-arrival staging.
class JourneyArchive;
class StationArchive {
 friend class Journey;
 friend class JourneyArchive;
 friend class StationTransaction;
 using J=catalog::J;
 static void need(bool b){if(!b)throw std::runtime_error("Invalid joint station archive");}
 static double number(const J&j,double lo=-1e12,double hi=1e12){
  need(j.type==J::Number&&std::isfinite(j.number)&&j.number>=lo&&j.number<=hi);return j.number;
 }
 static bool bit(const J&j){need(j.type==J::Bool);return j.boolean;}
 static std::string text(const J&j,size_t max){need(j.type==J::String&&j.string.size()<=max);auto s=web::narrow(j.string);need(s.size()<=max);return s;}
 static void keys(const J&j,const std::set<std::u16string>&expected){
  need(j.type==J::Object&&j.keys.size()==j.values.size()&&j.keys.size()==expected.size());
  std::set<std::u16string>actual(j.keys.begin(),j.keys.end());need(actual==expected);
 }
 static void shape(const J&j,std::initializer_list<const char*>expected){
  std::set<std::u16string>want;for(auto k:expected)want.insert(web::u16(k));keys(j,want);
 }
 struct ShipField {const char*name;double ship::Flight::*member;};
 struct EvaField {const char*name;double ship::Passenger::*member;};
 // Explicit lists are schema1. Any future member added to these physical models
 // requires a schema/coverage review; dumping object bytes/padding is forbidden.
 inline static const ShipField SHIP[]={
  {"x",&ship::Flight::x},{"y",&ship::Flight::y},{"clock",&ship::Flight::clock},
  {"elapsed",&ship::Flight::elapsed},{"fuel",&ship::Flight::fuel},{"ramp",&ship::Flight::ramp},
  {"hatch",&ship::Flight::hatch},{"pilot",&ship::Flight::pilot},{"stuck",&ship::Flight::stuck},
  {"lastDelta",&ship::Flight::lastDelta},{"vx",&ship::Flight::vx},{"vy",&ship::Flight::vy},
  {"gear",&ship::Flight::gear},{"leftPower",&ship::Flight::leftPower},{"rightPower",&ship::Flight::rightPower},
  {"compression",&ship::Flight::compression},{"rcs",&ship::Flight::rcs},{"tilt",&ship::Flight::tilt},
  {"targetY",&ship::Flight::targetY},{"fromH",&ship::Flight::fromH},{"descT",&ship::Flight::descT},
  {"flareH",&ship::Flight::flareH},{"brakeGear",&ship::Flight::brakeGear},{"trips",&ship::Flight::trips},
  {"altitude",&ship::Flight::altitude},{"spaceBlend",&ship::Flight::spaceBlend}
 };
 inline static const EvaField EVA[]={
  {"x",&ship::Passenger::x},{"y",&ship::Passenger::y},{"w",&ship::Passenger::w},{"h",&ship::Passenger::h},
  {"vx",&ship::Passenger::vx},{"vy",&ship::Passenger::vy},{"fuel",&ship::Passenger::fuel},
  {"phase",&ship::Passenger::phase},{"t",&ship::Passenger::t},{"prep",&ship::Passenger::prep},
  {"buffer",&ship::Passenger::buffer},{"power",&ship::Passenger::power},{"walk",&ship::Passenger::walk},
  {"air",&ship::Passenger::air},{"fly",&ship::Passenger::fly},{"crouch",&ship::Passenger::crouch},
  {"land",&ship::Passenger::land},{"impact",&ship::Passenger::impact},{"stroke",&ship::Passenger::stroke},
  {"evaScale",&ship::Passenger::evaScale},{"fallStartY",&ship::Passenger::fallStartY}
 };
 static J frozen(const SurfaceFlight&owner){
  const auto&s=owner.ship();const auto&e=owner.passenger();auto j=catalog::object(),a=catalog::object(),b=catalog::object();
  for(auto f:SHIP)catalog::put(a,f.name,catalog::json(s.*(f.member)));
  catalog::put(a,"phase",catalog::json(s.phase));catalog::put(a,"mooredWreck",catalog::json(s.mooredWreck));
  catalog::put(a,"inOrbit",catalog::json(s.inOrbit));catalog::put(a,"emergency",catalog::json(s.emergency));catalog::put(a,"padDeparture",catalog::json(s.padDeparture));
  for(auto f:EVA)catalog::put(b,f.name,catalog::json(e.*(f.member)));
  catalog::put(b,"facing",catalog::json(e.facing));catalog::put(b,"onGround",catalog::json(e.onGround));
  catalog::put(b,"jetLatch",catalog::json(e.jetLatch));catalog::put(b,"swimCarry",catalog::json(e.swimCarry));catalog::put(b,"swimGuard",catalog::json(e.swimGuard));
  catalog::put(b,"iceApex",e.iceApex?catalog::json(*e.iceApex):J{});
  catalog::put(j,"ship",a);catalog::put(j,"passenger",b);return j;
 }
 static void installFrozen(SurfaceFlight&owner,const J&j,double maxJet=100){
  shape(j,{"ship","passenger"});const auto&a=j.get(u"ship");const auto&b=j.get(u"passenger");
  std::set<std::u16string>sk,ek;for(auto f:SHIP)sk.insert(web::u16(f.name));for(auto f:EVA)ek.insert(web::u16(f.name));
  for(auto k:{"phase","mooredWreck","inOrbit","emergency","padDeparture"})sk.insert(web::u16(k));
  for(auto k:{"facing","onGround","jetLatch","swimCarry","swimGuard","iceApex"})ek.insert(web::u16(k));keys(a,sk);keys(b,ek);
  auto candidate=std::make_unique<SurfaceFlight::Frame>(*owner.live_);auto&s=candidate->ship;auto&e=candidate->eva;
  for(auto f:SHIP)s.*(f.member)=number(a.get(web::u16(f.name)));
  s.phase=text(a.get(u"phase"),16);s.mooredWreck=bit(a.get(u"mooredWreck"));s.inOrbit=bit(a.get(u"inOrbit"));s.emergency=bit(a.get(u"emergency"));s.padDeparture=bit(a.get(u"padDeparture"));
  for(auto f:EVA)e.*(f.member)=number(b.get(web::u16(f.name)));
  e.facing=int(number(b.get(u"facing"),-1,1));need(e.facing==-1||e.facing==1);
  e.onGround=bit(b.get(u"onGround"));e.jetLatch=bit(b.get(u"jetLatch"));e.swimCarry=bit(b.get(u"swimCarry"));e.swimGuard=bit(b.get(u"swimGuard"));
  const auto&apex=b.get(u"iceApex");if(apex.type==J::Null)e.iceApex.reset();else e.iceApex=number(apex,-1e9,1e9);
  e.events={}; // one-frame feedback is never replayed by a load
  // This is a frozen ORBITAL ORIGIN, not a general mutable flight loader.
  const auto&w=owner.world();need(s.canNavigate()&&s.x>=0&&s.x<w.width()&&s.clock>=0&&s.elapsed>=0&&s.elapsed<=s.clock);
  need(s.ramp==0&&s.hatch==0&&s.pilot==1&&s.gear==0&&!s.padDeparture);
  need(e.w==16&&e.h==49.6&&e.fuel>=0&&e.fuel<=maxJet&&e.vx==0&&e.vy==0&&e.power==0&&e.t>=0);
  need(e.evaScale==.77&&e.stroke>=0&&e.stroke<=6.283185307179586);
  need(e.phase>=0&&e.prep>=0&&e.prep<=.18&&e.buffer>=0&&e.buffer<=.18&&e.land>=0&&e.land<=.25);
  for(double n:{e.power,e.walk,e.air,e.fly,e.crouch,e.impact})need(n>=0&&n<=1);
  need(std::abs(e.fallStartY)<=1e9&&s.trips>=0&&std::floor(s.trips)==s.trips&&s.descT>0&&s.flareH>=0);
  auto near=[](double x,double y){return std::abs(x-y)<=1e-8*std::max({1.,std::abs(x),std::abs(y)});};
  need(near(e.x,s.x)&&near(e.y,s.y-24*MODEL_SCALE));
  double altitude=std::max(0.,ship::floor(w,s.x)-s.y);
  need(altitude>=ship::SPACE_ALT-ship::SPACE_FADE&&near(s.altitude,altitude));
  need(near(s.spaceBlend,ship::Flight::unit((altitude-(ship::SPACE_ALT-ship::SPACE_FADE))/ship::SPACE_FADE)));
  for(double n:{s.fuel,s.gear,s.leftPower,s.rightPower,s.brakeGear})need(n>=0&&n<=100);
  need(s.leftPower<=1&&s.rightPower<=1&&s.brakeGear<=1&&std::abs(s.rcs)<=1&&std::abs(s.tilt)<=.109001);
  SurfaceFlight::validate(*candidate);owner.live_.swap(candidate);
 }
 static uint64_t serial(const J&j){
  auto s=text(j,20);uint64_t n=0;auto parsed=std::from_chars(s.data(),s.data()+s.size(),n);
  need(parsed.ec==std::errc{}&&parsed.ptr==s.data()+s.size()&&n>0&&std::to_string(n)==s);return n;
 }
 static void bind(const StationExpedition&s){
  need(s.surfaceHistory_&&s.session_&&s.visitNumber_>0);
  auto presence=s.surfaceHistory_->orbit();need(bool(presence)&&presence->systemSeed==s.systemSeed_);
  const auto&visit=s.session_->yard().visit();const auto&stock=s.session_->yard().state();
  need(stock.storage.star=="native-system-seed:"+std::to_string(s.systemSeed_));
  need(s.holding()==s.session_->settled());
  if(visit.def().fortress){
   //285 F0: body_ es el id de estación "F0"; el cuerpo padre es el planeta del origen
   //retenido, y el plano debe ser exactamente makeFortress de ese cuerpo en este sistema.
   need(s.body_=="F0"&&presence->body!=s.body_);
   auto origin=s.surfaceHistory_->retainedMeta().origin;need(bool(origin));
   auto system=catalog::originSystem(*origin);auto body=system.find(origin->body);
   need(body&&presence->body==body->id); //285: fortaleza-en-plan no se exige (prueba Banco la fuerza, como JS)
   auto expect=catalog::makeFortress(body->seed,body->id,body->name,s.systemSeed_);
   need(visit.def().seed==expect.seed&&visit.def().id=="F0"&&visit.def().parent==body->id&&visit.def().name==expect.name);
   need(stock.storage.body==body->id);
   need(visit.fortBody().get(u"id").is(body->id.c_str())&&visit.fortBody().get(u"seed").number==double(body->seed));
   need(yard::SessionArchive::payload(*s.session_).get(u"systemSeed").number==double(expect.seed^0xaef35197u));
   return;
  }
  auto system=catalog::originSystem(*s.surfaceHistory_->retainedMeta().origin);
  need(system.yard&&system.yard->id==s.body_&&presence->body!=s.body_);
  need(visit.def().seed==system.yard->seed&&stock.storage.body==s.body_);
  need(yard::SessionArchive::payload(*s.session_).get(u"systemSeed").number==s.systemSeed_);
  // A hold receipt is DERIVED from the single settled session, not a second JSON
  // inventory. While visiting there is no independently loadable held stock.
 }
 static std::unique_ptr<StationExpedition>fromPayload(const J&j){
  shape(j,{"format","version","phase","systemSeed","body","visitNumber","historyRole","nativeSurface","frozenOrigin","session"});
  need(j.get(u"format").is("VoyagerStationExpedition")&&number(j.get(u"version"),1,1)==1);
  need(j.get(u"historyRole").is("frozen-origin-not-current-stock"));
  auto phase=text(j.get(u"phase"),8);need(phase=="hold"||phase=="visit");
  double seed=number(j.get(u"systemSeed"),0,4294967295.);need(std::floor(seed)==seed);
  auto out=std::unique_ptr<StationExpedition>(new StationExpedition(uint32_t(seed),text(j.get(u"body"),64)));
  out->visitNumber_=serial(j.get(u"visitNumber"));
  out->surfaceHistory_=SurfaceFlight::open(text(j.get(u"nativeSurface"),4*1024*1024));
  need(out->surfaceHistory_->retainedMeta().origin.has_value());
  out->session_=yard::SessionArchive::decode(text(j.get(u"session"),yard::SessionArchive::MAX_BYTES));
  installFrozen(*out->surfaceHistory_,j.get(u"frozenOrigin"),out->session_->yard().state().stats.maxJet);
  need(out->session_->settled()==(phase=="hold"));
  if(phase=="hold")out->held_=yard::Session::settledReceipt(*out->session_);
  bind(*out);return out;
 }
 //077 Private staging only: no public cloning of a live transit's resource owner.
 // Completion of the local trip is necessary, but capture/berth/deck services are
 // NOT required. The first visit itself must be persistable before player input.
 static std::unique_ptr<StationExpedition>stageArrival(const YardTransit&source){
  if(!source.origin_||source.candidate_||!source.arrived_||source.arrived_->settled())return {};
  need(std::isfinite(source.elapsed_)&&source.elapsed_>=YardTransit::DURATION);
  auto presence=source.origin_->orbit();
  need(presence&&presence->systemSeed==source.systemSeed_&&presence->body==source.from_);
  auto out=std::unique_ptr<StationExpedition>(new StationExpedition(source.systemSeed_,source.to_));
  // The immutable native history is not an inventory seed for the new session.
  // Copy current session state, fuel and tool through its existing archive only.
  out->surfaceHistory_=SurfaceFlight::stageHistory(*source.origin_);
  installFrozen(*out->surfaceHistory_,frozen(*source.origin_));
  out->session_=yard::SessionArchive::stage(*source.arrived_);
  bind(*out);return out;
 }
 //109 Private complete station candidate. Only immutable history is shared;
 // Session live/origin/resources/tool are re-created through their strict typed
 // payload validator (same load fences as disk), never a second public receipt.
 // No IO, text envelope or procedural planet generation in this live transition.
 static std::unique_ptr<StationExpedition>stageHeld(const StationExpedition&source){
  bind(source);need(source.holding());
  auto out=std::unique_ptr<StationExpedition>(new StationExpedition(source.systemSeed_,source.body_));
  out->visitNumber_=source.visitNumber_;
  out->surfaceHistory_=SurfaceFlight::stageHistory(*source.surfaceHistory_);
  out->session_=yard::SessionArchive::stage(*source.session_);
  installFrozen(*out->surfaceHistory_,frozen(*source.surfaceHistory_),out->session_->yard().state().stats.maxJet);
  out->held_=yard::Session::settledReceipt(*out->session_);bind(*out);
  // The old disk roundtrip also imposed the JOINT escaped-envelope bound.
  // Keep that rejection without invoking its untrusted world loader.
  need(web::stringify(payload(*out)).size()<=MAX_BYTES-96);return out;
 }
 //120 Relink ONLY validated inert destination geometry within the same system.
 // The settled Session/receipt and visit counter are unchanged; no new visit,
 // service/refill or Native resource import. Caller is the private Journey leg.
 static std::unique_ptr<StationExpedition>stageNaturalHeld(const StationExpedition&source,const SurfaceFlight&physical){
  auto p=physical.orbit();need(bool(p)&&p->systemSeed==source.systemSeed_);
  need(p->stellar==source.surfaceHistory_->retainedMeta().origin->stellar);
  auto system=catalog::originSystem(p->systemSeed,p->stellar);auto body=system.find(p->body);
  need(body); //280: el destino peligroso/fortaleza es legal (el asedio va en el trayecto); sólo se exige existencia
  auto out=stageHeld(source);out->surfaceHistory_=SurfaceFlight::stageHistory(physical);
  installFrozen(*out->surfaceHistory_,frozen(physical),out->resources().state().stats.maxJet);
  bind(*out);return out;
 }
 //154 Only Journey's completed physical outbound leg may invoke this factory.
 // Detached station memory contains no authority or resources.
 static yard::Region regionalMemory(const StationExpedition&s){
  bind(s);need(s.holding());const auto&v=s.session().yard().visit();yard::Region r{s.visitNumber_,v.seen,v.clock,v.saleTime,v.millTime};r.validate(s.systemSeed_);return r;
 }
 static std::unique_ptr<StationExpedition>stageRegionalArrival(const StationExpedition&source,const SurfaceFlight&physical,const yard::Region*memory){
  bind(source);need(source.holding()&&source.session().yard().modal().empty());auto p=physical.orbit();need(p&&p->stellar);
  auto origin=source.retainedSurfaceHistory().retainedMeta().origin;need(origin&&origin->stellar&&origin->stellar->galaxySeed==p->stellar->galaxySeed&&origin->stellar!=p->stellar);
  auto system=catalog::originSystem(p->systemSeed,p->stellar);need(system.yard&&system.yard->id=="S0"&&p->body!="S0");auto body=system.find(p->body);need(body); //280: sin filtro peligro/fortaleza (compuerta retirada)
  if(memory&&memory->visits==std::numeric_limits<uint64_t>::max())throw std::runtime_error("Regional visit counter exhausted");
  auto out=std::unique_ptr<StationExpedition>(new StationExpedition(p->systemSeed,system.yard->id));out->surfaceHistory_=SurfaceFlight::stageHistory(physical);
  installFrozen(*out->surfaceHistory_,frozen(physical),source.resources().state().stats.maxJet);
  out->session_=yard::Session::regionalArrival(p->systemSeed,*source.session_,source.resources(),physical.ship().fuel,memory);out->visitNumber_=memory?memory->visits+1:1;
  bind(*out);need(web::stringify(payload(*out)).size()<=MAX_BYTES-96);return out;
 }
 //094 Private arrival factory; the current receipt supplies ALL resources,
 // while actual returned orbital geometry supplies the physical ship fuel.
 static std::unique_ptr<StationExpedition>stageRevisit(const StationExpedition&source,const SurfaceFlight&physical){
  if(!source.holding()||!source.session().yard().modal().empty())return {};
  auto p=physical.orbit();if(!p||p->systemSeed!=source.systemSeed_||p->body==source.body_||
    p->body!=source.surfaceHistory_->orbit()->body||p->stellar!=source.surfaceHistory_->retainedMeta().origin->stellar||physical.world().seed!=source.surfaceHistory_->world().seed||
    physical.world().cols!=source.surfaceHistory_->world().cols||physical.world().rows!=source.surfaceHistory_->world().rows||
    physical.world().original!=source.surfaceHistory_->world().original||physical.retainedMeta().surfaceShipX!=source.surfaceHistory_->retainedMeta().surfaceShipX)return {};
  if(source.visitNumber_==std::numeric_limits<uint64_t>::max())throw std::runtime_error("Station visit counter exhausted");
  auto next=std::unique_ptr<StationExpedition>(new StationExpedition(source.systemSeed_,source.body_));
  next->surfaceHistory_=SurfaceFlight::stageHistory(physical);
  installFrozen(*next->surfaceHistory_,frozen(physical),source.resources().state().stats.maxJet);
  next->session_=yard::Session::revisit(source.systemSeed_,*source.session_,source.resources());
  // No public resource/fuel setter. Rebase only the new visit's physical fuel,
 // not its paid equipment or inventories. Both session baselines agree.
  next->session_->rebaseArrivalFuel(physical.ship().fuel);
  next->visitNumber_=source.visitNumber_+1;bind(*next);return next;
 }
 //285 J del cuerpo fortaleza para la visita (misma forma que valida la raíz
 //"fortress" del archivo de sesión; nombre incluido para regenerar el plano).
 static J fortressBodyJ(const catalog::Celestial&b){
  auto j=catalog::object();
  catalog::put(j,"id",catalog::json(b.id));
  catalog::put(j,"danger",catalog::json(double(b.danger)));
  catalog::put(j,"widthTiles",catalog::json(double(b.width)));
  catalog::put(j,"seed",catalog::json(double(b.seed)));
  catalog::put(j,"name",catalog::json(b.name));
  catalog::put(j,"fortress",catalog::json(true));
  return j;
 }
 //285 Retarget de la partición de progreso al cambiar de sistema estelar, exactamente
 //una vez (espejo de la partición en Session::regionalArrival).
 static void retargetStorage(supply::State&state,uint32_t systemSeed){
  auto&so=state.storage;
  auto target="native-system-seed:"+std::to_string(systemSeed);
  if(so.star==target)return;
  need(!so.habitation&&!so.locker.used()&&!so.locker.stockEpoch);
  auto oldkey=web::u16(so.star),newkey=web::u16(target);
  need(!so.distant.has(oldkey));
  auto progress=catalog::object();
  if(so.distant.has(newkey)){progress=so.distant.get(newkey);need(progress.type==J::Object);so.distant=vy::fort::eraseKey(so.distant,web::narrow(newkey));}
  catalog::put(so.distant,web::narrow(oldkey).c_str(),so.progress);
  so.progress=std::move(progress);so.star=target;
 }
 //285 Llegada a F0 desde un recibo asentado (stationLanding de la pierna pagada o
 //abordaje desde el propietario return_): recursos del Departure, destino físico.
 static std::unique_ptr<StationExpedition>stageFortressArrival(const StationExpedition&source,const SurfaceFlight&physical,const catalog::Celestial&body,J record){
  bind(source);need(source.holding()&&body.fortress.value_or(false));
  auto p=physical.orbit();need(p&&p->body==body.id);
  auto state=source.resources().state();
  retargetStorage(state,p->systemSeed);
  state.storage.body=body.id;
  auto def=catalog::makeFortress(body.seed,body.id,body.name,p->systemSeed);
  J toolData;if(source.resources().tool())toolData=source.resources().tool()->save();
  const J&srcRecord=source.session().yard().visit().fortRecord();if(source.session().yard().visit().def().fortress)record=srcRecord; //285 reabordaje: el registro vivo de la F0 liquidada
  auto out=std::unique_ptr<StationExpedition>(new StationExpedition(p->systemSeed,"F0"));
  out->surfaceHistory_=SurfaceFlight::stageHistory(physical);
  out->session_=yard::Session::fortress(p->systemSeed,std::move(state),physical.ship().fuel,toolData,def,fortressBodyJ(body),record,false);
  installFrozen(*out->surfaceHistory_,frozen(physical),out->session_->yard().state().stats.maxJet);
  bind(*out);need(web::stringify(payload(*out)).size()<=MAX_BYTES-96);return out;
 }
 //285 Abordaje F0 desde el vuelo en superficie (espejo de YardTransit::depart y de
 //fondeaFortaleza): la ficha sale de la meta retenida del vuelo actual. En modo
 //prueba la tripulación entra plena y caminando en D0 (startFortressTest).
 static std::unique_ptr<StationExpedition>stageFortressFromSurface(const SurfaceFlight&source,const catalog::Celestial&body,const J&record,const workshop::DevSeed*seed=nullptr,bool testMode=false){
  need(body.fortress.value_or(false));
  auto live=source.orbit();need(live&&live->body==body.id);
  auto frozenSrc=source.surfaceActive()?source.freezeCurrent():nullptr;
  const auto&current=frozenSrc?*frozenSrc:source;
  const auto&m=current.retainedMeta();need(m.inventory&&m.cargoHold&&m.returns&&m.combat);
  supply::State state;state.work.credits=m.credits.value_or(0);state.eva=*m.inventory;state.cargo=*m.cargoHold;state.health=m.returns->second.health;state.shield=m.combat->shield.value;state.shieldRechargeDelay=m.combat->shield.delay;state.jetFuel=source.passenger().fuel;
  state.storage.star="native-system-seed:"+std::to_string(live->systemSeed);state.storage.body=body.id;
  if(seed)supply::devBenchGrantState(state,*seed);
  if(testMode){auto stats=workshop::suitStats(state.work);state.health=stats.maxHealth;state.shield=stats.maxShield;state.jetFuel=stats.maxJet;state.shieldRechargeDelay=0;}
  auto def=catalog::makeFortress(body.seed,body.id,body.name,live->systemSeed);
  auto out=std::unique_ptr<StationExpedition>(new StationExpedition(live->systemSeed,"F0"));
  out->surfaceHistory_=SurfaceFlight::stageHistory(current);
  out->session_=yard::Session::fortress(live->systemSeed,std::move(state),testMode?100.:source.ship().fuel,YardTransit::tool(m.combat->unit),def,fortressBodyJ(body),record,testMode);
  installFrozen(*out->surfaceHistory_,frozen(current),out->session_->yard().state().stats.maxJet);
  bind(*out);need(web::stringify(payload(*out)).size()<=MAX_BYTES-96);return out;
 }
 //285 Salida de F0 hacia S0: llegada FRESCA a la estación ordinaria. El repeatPassage
 //ordinario (stageRevisit) exige la misma estación; F0→S0 no lo es. Cruzando de
 //estrella se reutiliza la partición regional de Session::regionalArrival.
 static std::unique_ptr<StationExpedition>stageFreshArrival(const StationExpedition&source,const SurfaceFlight&physical,const yard::Region*memory){
  bind(source);need(source.holding()&&source.session().yard().visit().def().fortress);
  auto p=physical.orbit();need(bool(p));
  std::unique_ptr<StationExpedition>out;
  if(p->systemSeed!=source.systemSeed()){
   auto session=yard::Session::regionalArrival(p->systemSeed,*source.session_,source.resources(),physical.ship().fuel,memory);
   out=std::unique_ptr<StationExpedition>(new StationExpedition(p->systemSeed,"S0"));
   out->surfaceHistory_=SurfaceFlight::stageHistory(physical);
   out->session_=std::move(session);
   out->visitNumber_=memory?memory->visits+1:1;
  }else{
   auto state=source.resources().state();state.storage.body="S0";
   J toolData;if(source.resources().tool())toolData=source.resources().tool()->save();
   out=std::unique_ptr<StationExpedition>(new StationExpedition(p->systemSeed,"S0"));
   out->surfaceHistory_=SurfaceFlight::stageHistory(physical);
   out->session_=std::make_unique<yard::Session>(p->systemSeed,std::move(state),physical.ship().fuel,toolData);
  }
  installFrozen(*out->surfaceHistory_,frozen(physical),out->session_->yard().state().stats.maxJet);
  bind(*out);need(web::stringify(payload(*out)).size()<=MAX_BYTES-96);return out;
 }
public:
 static constexpr size_t MAX_BYTES=8*1024*1024;
 static J payload(const StationExpedition&s){
  bind(s);auto j=catalog::object();
  catalog::put(j,"format",catalog::json("VoyagerStationExpedition"));catalog::put(j,"version",catalog::json(1));
  catalog::put(j,"phase",catalog::json(s.holding()?"hold":"visit"));catalog::put(j,"systemSeed",catalog::json(s.systemSeed_));
  catalog::put(j,"body",catalog::json(s.body_));catalog::put(j,"visitNumber",catalog::json(std::to_string(s.visitNumber_)));
  catalog::put(j,"historyRole",catalog::json("frozen-origin-not-current-stock"));catalog::put(j,"nativeSurface",catalog::json(s.surfaceHistory_->retainedSurface()));
  catalog::put(j,"frozenOrigin",frozen(*s.surfaceHistory_));catalog::put(j,"session",catalog::json(yard::SessionArchive::encode(*s.session_)));return j;
 }
 static std::string encode(const StationExpedition&s){
  auto j=payload(s);auto checked=fromPayload(j);(void)checked;
  auto body=web::stringify(j);need(body.size()<=MAX_BYTES-96);
  return "VY-STATION-EXPEDITION-1\n"+std::to_string(body.size())+"\n"+std::to_string(::crc32(0,reinterpret_cast<const Bytef*>(body.data()),uInt(body.size())))+"\n"+body;
 }
 static std::unique_ptr<StationExpedition>decode(const std::string&raw){
  const std::string header="VY-STATION-EXPEDITION-1\n";
  need(raw.size()<=MAX_BYTES&&raw.rfind(header,0)==0);
  auto a=raw.find('\n',header.size()),b=a==std::string::npos?a:raw.find('\n',a+1);
  need(a!=std::string::npos&&b!=std::string::npos&&a-header.size()<=7&&b-a<=11);
  auto body=raw.substr(b+1);
  need(std::to_string(body.size())==raw.substr(header.size(),a-header.size()));
  need(std::to_string(::crc32(0,reinterpret_cast<const Bytef*>(body.data()),uInt(body.size())))==raw.substr(a+1,b-a-1));
  web::Parser parser{body};parser.maxDepth=8;parser.maxNodes=256;auto j=parser.parse();
  need(web::stringify(j)==body);return fromPayload(j);
 }
 static void replace(std::unique_ptr<StationExpedition>&target,const std::string&raw){
  auto candidate=decode(raw);target.swap(candidate);
 }
};
} // namespace vy::expedition

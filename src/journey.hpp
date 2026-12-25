#pragma once
#include "return_flight.hpp"
#include "surface_new_game.hpp"
#include "jump_quote.hpp"
#include "flight_fields.hpp"
#include "blockade.hpp"
#include "journey_recovery_index.hpp"
#include "workshop.hpp"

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
 //254 Dev banco: semilla transitoria del taller. NUNCA serializa; vive sólo
 //hasta la primera síntesis de taller tras esta entrada.
 std::optional<vy::workshop::DevSeed>devBenchSeed_;
 //118 Parked full Native environments are inert, stock-empty. Only flight_ (or
 // existing station/return resource owner) is spendable. Pending arrival is private.
 std::map<std::string,std::string>parked_;
 struct BodyLeg {std::string destination;double elapsed=0;std::unique_ptr<SurfaceFlight>next;std::unique_ptr<ReturnFlight>paid;std::map<std::string,std::string>parked;
 //248 Ticket del sorteo AC-01 (viaje.ticket) y asalto en curso (s.air). Ausentes
 // en trayectos pacíficos (sin módulo instalado o cuerpos no naturales).
 std::optional<fields::Ticket>ticket;
 std::unique_ptr<vy::sortie::Sortie>air;
 std::optional<vy::ledger::Boarding>board;};
 std::unique_ptr<BodyLeg>bodyLeg_;
 //248 Libro de cuentas del sorteo (flightLog): serial y chatarra pendiente.
 vy::ledger::FlightLog flightLog_;
 //280 Progreso del asedio orbital por cuerpo fortaleza (progreso[id].cleared
 //upstream): fases ganadas en orden canónico. Persiste en la raíz del sobre
 //como siegeProgress (opcional, igual que flightLog); vacío = sin asedio ganado.
 std::map<std::string,std::vector<std::string>> siegeProgress_;
 //285 Registro interior F0 por cuerpo (progreso[id].inside upstream): se captura al
 //liquidar la visita y se readopta al reabordar. Persiste como raíz opcional
 //fortressInside (patrón siegeProgress); vacío = ninguna F0 visitada.
 std::map<std::string,catalog::J> fortProgress_;
 //282 Guarda fortLandDenied acotada a vuelos *llegados* por tránsito: en JS el
 //mundo inicial nunca es fortaleza (fortress.js excluye `inicio` de assignFortress)
 //y una fortaleza limpia persiste limpia, así que scene_game.js:957 jamás bloquea
 //un vuelo que *empezó* en la superficie; el port sí admite orígenes fortaleza
 //(recipe 2 y saves legados tipo native29), donde bloquear el reaterrizaje tras
 //despegar o al volver del astillero vararía la expedición en órbita.
 //El flag marca «este vuelo ya estuvo sentado en la superficie de este cuerpo»
 //(spawn, aterrizaje o restore sentado; beginReturn lo enciende para la vuelta
 //a origen) y acceptArrival lo apaga al llegar por tránsito —también en la rama
 //pagada, donde la llegada vive en return_, no en flight_.
 bool flightSurfaceBound_=false;
 //248 Resolución del bastimento del trayecto pagado (acuerda expedición+dueño).
 surface::State*legExpedition();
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
 //248 flight_route.js issueTicket: pierna elegible ⇒ serial+1 y ticket
 // {v:1, star, from, to, serial, contact, formation, settled:""}. El checkpoint
 // real es el guardado transaccional del propietario (JourneyTransaction opera
 // sobre candidatura y publica atómicamente): si falla, la candidatura se
 // descarta y flightLog_ conserva el serial anterior (rollback estructural).
 void issueTicket(const std::string&destination);
 //248 flightLog.lastPort = estrella del puerto al atracar (kind=estacion);
 // se llama sólo en los caminos que stagean una estación en acceptArrival.
 void markDocked();
 Journey()=default;
 void flying()const{if(!flight_||bodyLeg_)throw std::runtime_error("Journey is not in surface/flight state");}
 void travelling()const{if(!transit_)throw std::runtime_error("Journey has no local transit");}
 void atStation()const{if(!station_)throw std::runtime_error("Journey has no station owner");}
public:
 enum class Phase {Flight,Transit,Arrival,Station,Return};
 Journey(const Journey&)=delete;Journey&operator=(const Journey&)=delete;
 static std::unique_ptr<Journey>open(const std::string&native){
  auto out=std::unique_ptr<Journey>(new Journey);out->flight_=SurfaceFlight::open(native);out->flightSurfaceBound_=true;return out;
 }
 //116 Explicit NEW import policy. Legacy open()/archive resume never silently
 // activates an old journey. Prepare the full113 owner before any disk write.
 static std::unique_ptr<Journey>openInitialSurface(const std::string&native){
  auto candidate=open(native);
  if(!candidate->activateInitialSurface())throw std::runtime_error("Native no admite EVA inicial completa");
  return candidate;
 }
 //254 Dev banco (entrada a la expedición; jamás en marcha): concesiones en
 //memoria, sólo para lo que el propietario actual admite + la semilla para el
 //primer taller. Lo estructurado fuera del propietario vive en esta semilla.
 void devBenchGrant(const vy::workshop::DevSeed&seed){
  if(transit_){
   if(transit_->arrived()){transit_->yard().devGrant(seed);return;} // ya hay taller vivo: directo, sin semilla
   devBenchSeed_=seed;return; // en vuelo hacia el taller: la síntesis lo necesita
  }
  if(flight_){flight_->devGrant(seed.ammo,seed.work.credits);devBenchSeed_=seed;return;}// semilla para el primer taller
  if(station_){station_->devGrant(seed);return;} // taller abierto: directo, sin semilla
  if(return_){return_->devGrant(seed);return;} // recibo del taller en memoria: directo
 }
 std::optional<vy::workshop::DevSeed>&devBenchSeed(){return devBenchSeed_;}
 //285 startFortressTest (main.js): expedición fresca en órbita ⇒ primera fortaleza
 //del plan (o el cuerpo actual forzado, efímero) con EVA/alcaudón al máximo y a pie
 //en D0. La marca la consume el host ANTES de crearla; aquí sólo se entra.
 bool startFortressTest(){
  if(bodyLeg_||return_||station_||transit_||!flight_)return false;
  auto pres=flight_->orbit();if(!pres)return false;
  auto system=catalog::originSystem(pres->systemSeed,pres->stellar);
  const catalog::Celestial*found=nullptr;
  for(const auto&b:system.bodies)if(b.fortress.value_or(false)&&pres->body==b.id){found=&b;break;}
  if(!found)found=system.find(pres->body);
  if(!found)return false;
  auto body=*found;body.fortress=true; // efímero: sólo esta partida (scene_game.js:244-251)
  const auto*seed=devBenchSeed_?&*devBenchSeed_:nullptr;
  try{
   auto next=StationArchive::stageFortressFromSurface(*flight_,body,fortRecordFor(body.id),seed,true);
   station_.swap(next);flight_.reset();devBenchSeed_.reset();flightSurfaceBound_=false;markDocked();return true;
  }catch(...){return false;}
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
 //248 Vistas de sólo lectura del libro del sorteo (flightLog y leg).
 const vy::ledger::FlightLog&flightLog()const{return flightLog_;}
 const fields::Ticket*legTicket()const{return bodyLeg_?bodyLeg_->ticket?&*bodyLeg_->ticket:nullptr:nullptr;}
 const vy::sortie::Sortie*legAir()const{return bodyLeg_?bodyLeg_->air.get():nullptr;}
 const vy::ledger::Boarding*legBoard()const{return bodyLeg_&&bodyLeg_->board?&*bodyLeg_->board:nullptr;}
 //280 Lectura del asedio: registro J {body:{cleared:[...]}} para el puerto puro
 //vy::blockade, lista por cuerpo y sello de órbita (canLand).
 catalog::J siegeRecord()const{
  auto rec=catalog::object();
  for(const auto&kv:siegeProgress_){
   auto inner=catalog::object(),arr=catalog::array();
   for(const auto&k:kv.second)arr.values.push_back(catalog::json(k));
   catalog::put(inner,"cleared",std::move(arr));
   catalog::put(rec,kv.first.c_str(),std::move(inner));
  }
  return rec;
 }
 std::vector<std::string> siegeCleared(const std::string&bodyId)const{
  auto it=siegeProgress_.find(bodyId);return it==siegeProgress_.end()?std::vector<std::string>{}:it->second;
 }
 const std::map<std::string,std::vector<std::string>>&siegeProgress()const{return siegeProgress_;}
 //286 Siguiente oleada tras ganar la fase en curso (contact_art.js nextName):
 //marca hipotéticamente la fase del asalto vivo y busca la primera pendiente.
 std::optional<std::string> nextSiegeKey()const{
  if(!bodyLeg_||!bodyLeg_->air||bodyLeg_->air->siegeKey.empty())return {};
  auto cleared=siegeCleared(bodyLeg_->air->siegeBody);
  cleared.push_back(bodyLeg_->air->siegeKey);
  auto canon=vy::blockade::canonicalCleared(cleared);
  for(auto&p:vy::blockade::PHASES)if(std::find(canon.begin(),canon.end(),p.key)==canon.end())return std::string(p.key);
  return {};
 }
 //286 Predicados para la escena: fase ganada (result/won con clave) y
 //siguiente pendiente; la vista no nombra el vocabulario del asedio.
 bool airPhaseWon()const{return bodyLeg_&&bodyLeg_->air&&bodyLeg_->air->phase=="result"&&bodyLeg_->air->result=="won"&&!bodyLeg_->air->siegeKey.empty();}
 bool airNextPhase()const{return nextSiegeKey().has_value();}
 //285 Registro interior del cuerpo: {} si nunca se entró (inside vacío al adoptar).
 catalog::J fortRecordFor(const std::string&bodyId)const{
  auto it=fortProgress_.find(bodyId);return it==fortProgress_.end()?catalog::object():it->second;
 }
 const std::map<std::string,catalog::J>&fortProgress()const{return fortProgress_;}
 //285 Captura el registro vivo de una expedición F0 liquidada (beginReturn/derrota).
 void captureFortRecord(const StationExpedition&exp){
  const auto&v=exp.session().yard().visit();if(!v.def().fortress)return;
  auto id=v.fortBody().get(u"id");if(id.type!=catalog::J::String||id.string.empty())return;
  const auto&wrapped=v.fortRecord();if(wrapped.type!=catalog::J::Object)return;
  const auto&per=wrapped.get(web::u16(web::narrow(id.string)));
  if(per.type==catalog::J::Object)fortProgress_[web::narrow(id.string)]=per;
 }
 //285 yardDefeat: equipo entero, el bloqueo queda probado conquistado y a órbita.
 void fortDefeatEject(){
  if(!station_||!station_->fortress())return;
  auto bodyId=web::narrow(station_->fortVisit().fortBody().get(u"id").string);
  station_->fortEject(true);
  station_->acceptDeparture(); //285 liquida el recibo (holding) para que stageReturn salga a órbita
  if(!bodyId.empty())siegeProgress_[bodyId]=vy::blockade::canonicalCleared({"ships","sats","guns"});
  beginReturn();
 }
 // J mínimo del cuerpo para blockadePlan (id/danger/widthTiles/seed/fortress).
 static catalog::J siegeBodyJ(const catalog::Celestial&b){
  auto j=catalog::object();
  catalog::put(j,"id",catalog::json(b.id));
  catalog::put(j,"danger",catalog::json(double(b.danger)));
  catalog::put(j,"widthTiles",catalog::json(double(b.width)));
  catalog::put(j,"seed",catalog::json(double(b.seed)));
  if(b.fortress.value_or(false))catalog::put(j,"fortress",catalog::json(true));
  return j;
 }
 bool siegeSealed(const catalog::Celestial&b,uint32_t systemSeed)const{
  auto plan=vy::blockade::blockadePlan(siegeBodyJ(b),systemSeed);
  return plan&&!vy::blockade::canLand(siegeRecord(),plan);
 }
 //248 Liquidación del trayecto pagado (flight_route.js settleLeg/beginBoarding)
 // y armado del contacto (makeContact). settleLeg/beginBoarding reciben el
 // checkpoint INYECTADO (mismo contrato que vy::ledger): quien llama decide la
 // durabilidad — JourneyTransaction lo liga a JourneyRepository::save (rollback
 // verbatim: si publica false o lanza, el libro revierte inv/bodega/log/settled).
 // makeContact NO guarda (verbatim); la escena de vuelo lo dispara en .55.
 //286 continueSiege (flight_route.js settleLeg): tras ganar una fase con
 //siguiente oleada pendiente, el mismo trayecto presenta el asalto siguiente
 //sin liquidar (ticket rearmado dentro del checkpoint; makeContact inmediato).
 vy::ledger::LedgerVerdict settleLeg(const std::string&outcome,bool reduceMotion,const std::function<bool()>&checkpoint,bool continueSiege=false);
 vy::ledger::LedgerVerdict beginBoarding(const std::function<bool()>&checkpoint,vy::ledger::Boarding&receipt);
 void syncPaidLegBack();
 void makeContact();
 //280 Botón «Aterrizar en estación» (scene_game.js): sólo en result/won de la
 //fase guns con ticket de asedio vivo sobre el destino fortaleza; fija
 //ticket.landFortress y pasa el frame a stationLanding (que settleLeg
 //conserva sólo si el won llega con la bandera viva). Devuelve false si no
 //aplica (el llamador liquida entonces el won normal).
 bool requestFortressLanding();
 //250 El trayecto pagado y el asalto se conducen DESDE EL CONTROLLER: el
 // contacto se arma solo en el .55 del trayecto (señal flight_route.js); la
 // alarma/transformación avanzan por reloj nativo; el fuego consume la
 // dotación del gemelo pagado. Devuelve true mientras el asalto exista (sin
 // liquidar): quien llama debe pasar `suspended=true` a stepTransit ese tick
 // — el reloj del trayecto no avanza bajo fuego, ni siquiera en result/boarding.
 bool sortieTick(double dt,const vy::sortie::Command&cmd);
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
 bool context(){
  if(return_)return false;flying();
  //285 fortBoarding: órbita de fortaleza limpia ⇒ abordar la estación (una vez).
  if(auto pres=flight_->orbit()){
   auto system=catalog::originSystem(pres->systemSeed,pres->stellar);
   if(const auto*body=system.find(pres->body))
    if(body->fortress.value_or(false)&&!siegeSealed(*body,pres->systemSeed)){
     try{
      const auto*seed=devBenchSeed_?&*devBenchSeed_:nullptr;
      auto next=StationArchive::stageFortressFromSurface(*flight_,*body,fortRecordFor(body->id),seed);
      station_.swap(next);flight_.reset();devBenchSeed_.reset();flightSurfaceBound_=false;markDocked();return true;
     }catch(...){return false;}
    }
  }
  return flight_->context();
 }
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
 bool surfaceContext(){
  if(bodyLeg_)return false;
  //285 fortBoarding desde el propietario de retorno: órbita (presencia) de una
  //fortaleza limpia ⇒ la F0 se abre sobre el recibo liquidado (S0 o la propia F0).
  if(return_&&!return_->outbound()){
   if(auto pres=return_->trajectory().orbit()){
    auto system=catalog::originSystem(pres->systemSeed,pres->stellar);
    if(const auto*body=system.find(pres->body))
     if(body->fortress.value_or(false)&&!siegeSealed(*body,pres->systemSeed)){
      try{
       auto next=StationArchive::stageFortressArrival(*return_->departure_,return_->trajectory(),*body,fortRecordFor(body->id));
       station_.swap(next);return_.reset();flightSurfaceBound_=false;markDocked();return true;
      }catch(...){return false;}
     }
   }
  }
  return return_?return_->surfaceContext():flight_&&flight_->surfaceActive()&&flight_->context();
 }
 surface::TickResult stepSurface(const surface::TickInput&i){if(bodyLeg_)throw std::runtime_error("Ground suspended during natural travel");if(return_)return return_->stepSurface(i);flying();return flight_->stepSurface(i);}
 bool toggleSurfaceTool(){if(bodyLeg_)return false;return return_?return_->toggleSurfaceTool():flight_&&flight_->toggleSurfaceTool();}
 bool primary(){
  if(bodyLeg_)return false;
  //280 Guarda de aterrizaje (scene_game fortLandDenied): en vuelo hacia una
  //fortaleza con la órbita sellada, la orden de aterrizar no empieza ni cuesta
  //nada; despegar/maniobrar siguen libres. Sólo bloquea la fase flight (en
  //tierra la fase es landed y la guarda no aplica).
  {
   const auto*shipPtr=return_?&return_->trajectory().ship():flight_?&flight_->ship():nullptr;
   auto origin=return_?return_->trajectory().retainedMeta().origin:flight_?flight_->retainedMeta().origin:std::nullopt;
   //282 Sólo muerde en el vuelo llegado por tránsito que aún no aterrizó aquí
   //(!flightSurfaceBound_, valga para flight_ o para return_): ver el flag.
   if(shipPtr&&shipPtr->phase=="flight"&&origin&&!flightSurfaceBound_){
    auto system=catalog::originSystem(origin->systemSeed,origin->stellar);
    if(const auto*body=system.find(origin->body))
     if(body->fortress.value_or(false)&&siegeSealed(*body,origin->systemSeed))return false;
   }
  }
  if(return_)return return_->primary();flying();return flight_->primary();}
 void stepFlight(double dt,double x=0,double y=0){if(bodyLeg_)throw std::runtime_error("Flight suspended during natural travel");if(return_){return_->step(dt,x,y);if(return_->trajectory().ship().seated())flightSurfaceBound_=true;return;}flying();flight_->step(dt,x,y);if(flight_->ship().seated())flightSurfaceBound_=true;}
 void resetFlight(){flying();flight_->reset();flightSurfaceBound_=true;}
 void beginTransit(const std::string&destination){
  if(bodyLeg_)throw std::runtime_error("Natural leg already active");
  if(return_){auto p=orbit();auto sys=p?catalog::originSystem(p->systemSeed,p->stellar):catalog::System{};
   if(sys.yard&&destination==sys.yard->id){
    if(!return_->anchoredHere()){if(!crossed_||!p->stellar)throw std::runtime_error("Regional arrival requires a completed stellar crossing");auto m=regions_.find(p->stellar->star);if(m!=regions_.end()&&m->second.visits==std::numeric_limits<uint64_t>::max())throw std::runtime_error("Regional visit counter exhausted");}
    return_->beginOutbound(destination);return;}
   auto next=prepareBody(destination);bodyLeg_.swap(next);issueTicket(destination);return;
  }
  flying();auto presence=flight_->orbit();auto system=presence?catalog::originSystem(presence->systemSeed,presence->stellar):catalog::System{};
  if(system.yard&&destination==system.yard->id){const auto*seed=devBenchSeed_?&*devBenchSeed_:nullptr;auto next=YardTransit::depart(flight_,destination,seed);transit_.swap(next);return;}// la semilla muere en acceptArrival (sintetizada ya)
  auto next=prepareBody(destination);bodyLeg_.swap(next);issueTicket(destination);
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
 int chestChange(int operation,int slot=0,int qty=1){if(bodyLeg_)return -1;if(return_)return return_->chestChange(operation,slot,qty);if(flight_)return flight_->chestChange(operation,slot,qty);if(station_&&station_->fortress())return station_->fortChestChange(operation,slot,qty);return -1;} //285 cofre F0 en fase Station
 std::string modal()const{if(surfaceActive()&&surface().beaconLogOpen())return "beaconLog";if(surfaceActive()&&surface().roomChest()==habitat167::OPEN)return "name";if(surfaceActive()&&surface().roomChest()==habitat166::OPEN)return "locker";if(surfaceActive()&&surface().roomGate())return "passcode";if(surfaceActive()&&surface().roomChest()>=0)return "chest";if(return_)return return_->modal();return station_?station_->session().yard().modal():"";}
 std::string systemsReason(bool open)const{if(bodyLeg_)return "phase";if(return_)return return_->systemsReason(open);atStation();return station_->systemsReason(open);}
 std::string installReason(int index)const{if(bodyLeg_)return "phase";if(return_)return return_->installReason(index);atStation();return station_->installReason(index);}
 reactor::ChargeQuote chargeQuote()const{if(return_)return return_->chargeQuote();atStation();return station_->chargeQuote();}
 bool systems(bool open){if(bodyLeg_)return false;if(return_)return return_->systems(open);atStation();return station_->systems(open);}
 cargo::Change reactorChange(bool install,int index=0){if(bodyLeg_)return {0,"phase",false};if(return_)return return_->reactorChange(install,index);atStation();return station_->reactorChange(install,index);}
 bool acceptDeparture(){atStation();return station_->acceptDeparture();}
 bool dockAgain(){atStation();return station_->dockAgain();}
 void close(){atStation();station_->close();}
 std::string stepStation(double dt,double move,bool a,bool b,bool toolHeld=false){atStation();auto panel=station_->step(dt,move,a,b,toolHeld);
  //285 yardDefeat: EVA a 0 dentro de F0 en el mismo paso ⇒ eyección inmediata a órbita.
  if(panel.empty()&&station_&&station_->fortress()){const auto&v=station_->fortVisit();if(v.stage=="walk"&&v.eva.health<=0)fortDefeatEject();}
  return panel;
 }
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
 if(!origin||!body||body->id==live->body)return "different-natural-body";
 //280 eligibleLeg (flight_route.js) no filtra peligro ni fortaleza: cualquier
 //cuerpo natural distinto en el mismo sistema es destino; si es fortaleza con
 //defensas pendientes, el ticket fuerza el asedio (issueTicket).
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
//248 issueTicket (flight_route.js, tag v1.8.1): leg elegible ⇒ serial+1, la
//señal de legNoise (mulberry32 del origen>destino) decide contacto (<0.25) y
//// formación (floor(señal·4096)%3). El Alcaudón instalado viaja en el
//propietario suspendido (return_) o en el envío pagado (leg->paid); sin él el
//trayecto es pacífico y no emite ticket, como upstream. El serial NUNCA se
//reutiliza (cancelar un trayecto no lo devuelve): la misma ranura no permite
//volver a tirar la misma ruta.
inline void Journey::issueTicket(const std::string&destination){
 if(!bodyLeg_)return; // defensivo: sólo se llama con un leg recién swapeado
 const SurfaceFlight*source=return_?&return_->trajectory():flight_.get();
 if(!source)return; // trayecto pacífico
 auto origin=source->retainedMeta().origin;if(!origin)return;
 bool ac=bodyLeg_->paid&&bodyLeg_->paid->resources().state().alcaudon.installed;
 if(!ac&&return_)ac=return_->resources().state().alcaudon.installed; // mismo registro, propietario suspendido
 auto system=catalog::originSystem(origin->systemSeed,origin->stellar);
 auto from=system.find(origin->body),to=system.find(destination);
 if(!ac||!from||!to||!vy::sortie::naturalBody(from->kind)||!vy::sortie::naturalBody(to->kind)||from->id==to->id)return;
 if(flightLog_.serial==std::numeric_limits<uint32_t>::max())return; // ranura agotada: trayecto pacífico, jamás wrap
 uint32_t serial=flightLog_.serial+1;
 double signal=vy::sortie::legNoise(origin->systemSeed,serial,origin->body,destination);
 fields::Ticket ticket;ticket.v=1;ticket.star=origin->stellar?fields::starId(origin->stellar->star):std::string("G00");
 ticket.from=origin->body;ticket.to=destination;ticket.serial=serial;
 auto siege=vy::blockade::siegeTicket(siegeRecord(),siegeBodyJ(*to),origin->systemSeed);
 ticket.contact=signal<0.25||siege.has_value();ticket.formation=int(std::floor(signal*4096.0))%3;ticket.settled.clear();
 if(siege){ticket.siegeBody=siege->body;ticket.siegeKey=siege->key;}
 bodyLeg_->ticket=std::move(ticket);flightLog_.serial=serial;
}
//248 Liquidación del trayecto (flight_route.js settleLeg/beginBoarding verbatim,
//sin asedio): el libro (LegBook) se construye desde el estado vivo y SÓLO se
//devuelve al propietario cuando el checkpoint INYECTADO publica true. Si
//devuelve false o lanza, vy::ledger revierte inv/bodega/log/settled/t íntegros y
//el propietario queda como estaba — rollback estructural por copia, como upstream.
//El inventario/bodega del trayecto pagado viven en leg->paid->surface_ (la
//materialización del envío); un trayecto natural no tiene bastimento AC y no
//puede liquidar (pacífico).
//248 El entorno del bastimento pagado NO sobrevive al roundtrip del archivo:
// legJson sólo persiste {destination,elapsed,ticket,air} y prepareBody
// re-stagia el gemelo copiando el propietario suspendido, mientras que
// ReturnFlight::current() re-proyecta inventario/bodega/AC desde el Session
// (la autoridad persistente del Session: eva/cargo/alcaudon viajan en el
// sobre de la estación). Sin esta publicación de vuelta, el botín descargado
// y el desgaste del AC morirían en el primer guardado posterior a liquidar.
// Al aplicarse (y SÓLO al aplicarse) la liquidación/abordaje publicamos el
// estado post-compromiso en AMBOS bastimentos —el suspendido (fuente de
// re-staging al decodificar) y el gemelo (el que se hace vivo en
// acceptArrival y persiste el Session destino)— en Session Y en su proyección
// sobre surface_, para que decodificar y re-proyectar sean idempotentes. Un
// checkpoint fallido NO publica nada.
inline void Journey::syncPaidLegBack(){
 if(!bodyLeg_||!bodyLeg_->paid||!return_)return;
 const auto&twin=*bodyLeg_->paid->surface_;
 const alcaudon::Record ac=bodyLeg_->paid->alcaudonMut();
 auto syncOne=[&](ReturnFlight&r){
  auto&exp=*r.departure_;
  // (1) La autoridad persistida: el Session visit (se codifica en el sobre de
  //     la estación). Sin esto, el primer guardado post-liquidación revierte
  //     el botín al reconstruir el recibo (settledReceipt) desde el Session.
  auto&live=const_cast<std::remove_const_t<std::remove_reference_t<decltype(exp.session().yard().state())>>&>(exp.session().yard().state());
  live.eva=twin.inventory;live.cargo=twin.cargoHold;live.alcaudon=ac;
  // (2) El recibo en vivo (Departure): lo lee current() y los paneles de
  //     carga actuales; se reconstruye del Session al decodificar (1).
  auto&receipt=const_cast<std::remove_const_t<std::remove_reference_t<decltype(exp.resources().state())>>&>(exp.resources().state());
  receipt.eva=twin.inventory;receipt.cargo=twin.cargoHold;receipt.alcaudon=ac;
 };
 syncOne(*return_);syncOne(*bodyLeg_->paid);
 ReturnFlight::current(*return_->surface_,*return_->departure_,*return_->trajectory_);
 ReturnFlight::current(*bodyLeg_->paid->surface_,*bodyLeg_->paid->departure_,*bodyLeg_->paid->trajectory_);
}
inline surface::State*Journey::legExpedition(){
 return bodyLeg_&&bodyLeg_->paid?bodyLeg_->paid->surface_.get():nullptr;
}
inline vy::ledger::LedgerVerdict Journey::settleLeg(const std::string&outcome,bool reduceMotion,const std::function<bool()>&checkpoint,bool continueSiege){
 if(!bodyLeg_||!bodyLeg_->ticket||!bodyLeg_->air)return vy::ledger::LedgerVerdict::Refused;
 //280 settleLeg upstream: una fase fortaleza sólo se liquida contra el mismo
 //objetivo grabado en el ticket (body+key); si divergen, no hay liquidación.
 if(!bodyLeg_->air->siegeKey.empty()&&(bodyLeg_->air->siegeBody!=bodyLeg_->ticket->siegeBody||bodyLeg_->air->siegeKey!=bodyLeg_->ticket->siegeKey))return vy::ledger::LedgerVerdict::Refused;
 auto*expedition=legExpedition();if(!expedition)return vy::ledger::LedgerVerdict::Refused;
 vy::ledger::LegBook book;
 book.contact=bodyLeg_->ticket->contact;book.settled=bodyLeg_->ticket->settled;book.t=bodyLeg_->elapsed;book.log=flightLog_;
 const vy::ledger::Boarding*board=bodyLeg_->board?&*bodyLeg_->board:nullptr;
 //280 La fase ganada y landFortress se fijan DENTRO del checkpoint (como
 //upstream: el guardado incluye progreso+ticket); si no publica, se revierten.
 const std::string siegeBody=bodyLeg_->air->siegeBody,siegeKey=bodyLeg_->air->siegeKey;
 //286 Oleada encadenada: won con siguiente pendiente ⇒ el ticket se rearma
 //sobre ella dentro del checkpoint y al presentar nadie vuelve a órbita.
 const std::optional<std::string> chainNext=(continueSiege&&outcome=="won"&&!siegeKey.empty())?nextSiegeKey():std::nullopt;
 const auto progressBefore=siegeProgress_;const bool landBefore=bodyLeg_->ticket->landFortress;
 const std::string ticketKeyBefore=bodyLeg_->ticket->siegeKey,ticketSettledBefore=bodyLeg_->ticket->settled;
 const std::function<bool()>wrapped=[&](){
  if(outcome=="won"&&!siegeKey.empty()){
   auto cleared=siegeCleared(siegeBody);cleared.push_back(siegeKey);
   siegeProgress_[siegeBody]=vy::blockade::canonicalCleared(cleared);
  }
  bodyLeg_->ticket->landFortress=(outcome=="won"&&siegeKey=="guns"&&landBefore&&!bodyLeg_->ticket->siegeBody.empty()&&bodyLeg_->ticket->siegeBody==siegeBody);
  if(chainNext){bodyLeg_->ticket->settled="";bodyLeg_->ticket->siegeKey=*chainNext;} //286 k.settled=""; k.siege=next
  return checkpoint&&checkpoint();
 };
 vy::ledger::LedgerVerdict verdict;
 try{verdict=vy::ledger::settleLeg(*bodyLeg_->air,book,expedition->inventory,expedition->cargoHold,outcome,board,reduceMotion,wrapped);}
 catch(...){siegeProgress_=progressBefore;bodyLeg_->ticket->landFortress=landBefore;bodyLeg_->ticket->siegeKey=ticketKeyBefore;bodyLeg_->ticket->settled=ticketSettledBefore;throw;}
 if(verdict!=vy::ledger::LedgerVerdict::Applied){siegeProgress_=progressBefore;bodyLeg_->ticket->landFortress=landBefore;bodyLeg_->ticket->siegeKey=ticketKeyBefore;bodyLeg_->ticket->settled=ticketSettledBefore;return verdict;} // libro revirtió; propietario intacto
 syncPaidLegBack(); // botín/desgaste del gemelo quedan en el bastimento persistido
 flightLog_=std::move(book.log);bodyLeg_->elapsed=book.t;
 if(chainNext){bodyLeg_->ticket->settled="";bodyLeg_->ticket->siegeKey=*chainNext;}
 else bodyLeg_->ticket->settled=std::move(book.settled);
 bodyLeg_->air.reset();bodyLeg_->board.reset(); // s.air=null tras liquidar (el recibo ya no hace falta)
 if(chainNext)makeContact(); //286 s.air=makeContact(s): la siguiente oleada entra en alerta en el mismo trayecto
 return verdict;
}
inline vy::ledger::LedgerVerdict Journey::beginBoarding(const std::function<bool()>&checkpoint,vy::ledger::Boarding&receipt){
 receipt=vy::ledger::Boarding{};
 if(!bodyLeg_||!bodyLeg_->ticket||!bodyLeg_->air)return vy::ledger::LedgerVerdict::Refused;
 auto*expedition=legExpedition();if(!expedition)return vy::ledger::LedgerVerdict::Refused;
 vy::ledger::LegBook book;
 book.contact=bodyLeg_->ticket->contact;book.settled=bodyLeg_->ticket->settled;book.t=bodyLeg_->elapsed;book.log=flightLog_;
 auto verdict=vy::ledger::beginBoarding(*bodyLeg_->air,book,expedition->inventory,expedition->cargoHold,checkpoint,receipt);
 if(verdict!=vy::ledger::LedgerVerdict::Applied)return verdict;
 syncPaidLegBack(); // el reparto del banco queda en el bastimento persistido
 bodyLeg_->board=receipt; // recibo {pack,hold} anotado en el leg (v=boarding)
 return verdict;
}
//248 makeContact (flight_route.js): arma el asalto real en el .55 del
//trayecto. sim=false, stock AC del bastimento pagado, formación del ticket,
//fase alert. NO guarda (la escena de vuelo decide cuándo llamarlo).
inline void Journey::makeContact(){
 if(!bodyLeg_||!bodyLeg_->ticket||!bodyLeg_->ticket->contact||!bodyLeg_->ticket->settled.empty()||bodyLeg_->air)return;
 if(!bodyLeg_->paid)return; // sin bastimento AC no hay asalto
 auto f=vy::sortie::newSortie();
 //280 makeContact (flight_route.js): la fase del ticket es la autoridad; el
 //plan del cuerpo pone foe/goal y guns entra como boss. Sin ticket.siege se
 //re-infiere la fase pendiente del destino (compat. saves antiguos).
 auto&ticket=*bodyLeg_->ticket;
 bool armed=false;
 auto originNow=[&]()->std::optional<catalog::Origin>{
  if(return_)return return_->trajectory().retainedMeta().origin;
  if(flight_)return flight_->retainedMeta().origin;
  return std::nullopt;
 };
 if(!ticket.siegeKey.empty()){
  if(auto origin=originNow()){
   auto system=catalog::originSystem(origin->systemSeed,origin->stellar);
   if(const auto*to=system.find(ticket.siegeBody)){
    auto plan=vy::blockade::blockadePlan(siegeBodyJ(*to),origin->systemSeed);
    if(auto info=vy::blockade::phaseInfo(plan,ticket.siegeKey)){
     vy::sortie::armSiege(f,&bodyLeg_->paid->alcaudonMut(),ticket.formation,plan->body,ticket.siegeKey,info->foe,info->count);
     armed=true;
    }
   }
  }
 }
 if(!armed&&!ticket.siegeKey.empty()){ // ticket malformado para este cuerpo: reconciliar a la fase pendiente
  if(auto origin=originNow()){
   auto system=catalog::originSystem(origin->systemSeed,origin->stellar);
   if(const auto*to=system.find(ticket.to))
    if(auto st=vy::blockade::siegeTicket(siegeRecord(),siegeBodyJ(*to),origin->systemSeed)){
     ticket.siegeBody=st->body;ticket.siegeKey=st->key;
     vy::sortie::armSiege(f,&bodyLeg_->paid->alcaudonMut(),ticket.formation,st->body,st->key,st->foe,st->count);
     armed=true;
    }
  }
 }
 if(!armed)vy::sortie::armForFlight(f,&bodyLeg_->paid->alcaudonMut(),ticket.formation);
 bodyLeg_->air=std::make_unique<vy::sortie::Sortie>(std::move(f));
}
inline bool Journey::requestFortressLanding(){
 if(!bodyLeg_||!bodyLeg_->ticket||!bodyLeg_->air)return false;
 auto&t=*bodyLeg_->ticket;auto*f=bodyLeg_->air.get();
 if(t.landFortress||!t.contact||!t.settled.empty())return false;
 if(f->phase!="result"||f->result!="won")return false;
 if(t.siegeKey!="guns"||t.siegeBody!=bodyLeg_->destination)return false;
 t.landFortress=true;vy::sortie::changePhase(*f,"stationLanding");return true;
}
//250 Máquina del asalto durante el trayecto pagado. Sin combate si el ticket
//es pacífico; el .55 lo arma (la escena dispara el contacto, como upstream);
//alert→morph→fly por reloj ALERT_SECONDS/MORPH_SECONDS; fly deriva en
//flyTick (que en result concluye won|lost). boarding acumula age para que
//settleLeg("boarded") llegue a su ventana. Mientras haya asalto, devuelve
//true (la pierna se congela); sin asalto, false.
inline bool Journey::sortieTick(double dt,const vy::sortie::Command&cmd){
 if(!bodyLeg_)return false;
 if(!bodyLeg_->air&&bodyLeg_->ticket&&bodyLeg_->ticket->contact&&bodyLeg_->ticket->settled.empty()
    &&bodyLeg_->elapsed>=vy::sortie::FLIGHT_CONTACT_AT*YardTransit::DURATION){
  makeContact(); // el .55 arma el asalto (in-memory; no guarda: igual que en la escena real).
                 // Sin bastimento AC, makeContact rehúsa en silencio y la pierna corre.
  if(bodyLeg_->air)return true; // el frame que ARMA sólo arma; la alarma empieza el siguiente tick
 }
 auto*f=bodyLeg_->air.get();
 if(!f)return false;
 if(!std::isfinite(dt)||dt<=0)return true; // asalto vivo: la pierna sigue congelada
 if(f->phase=="alert"){f->age+=dt;if(f->age>=vy::sortie::ALERT_SECONDS)vy::sortie::changePhase(*f,"morph");return true;}
 if(f->phase=="morph"){f->age+=dt;if(f->age>=vy::sortie::MORPH_SECONDS)vy::sortie::changePhase(*f,"fly");return true;}
 if(f->phase=="boarding"){f->age+=dt;return true;} // la ventana de abordaje madura a reloj propio
 if(f->phase=="stationLanding"){ //280: 3.6 s (flight_scene.js) y a result; la liquidación won la hace settleLeg
  f->clock+=dt;f->age+=dt;
  if(f->age>=3.6){std::string r=f->result;vy::sortie::changePhase(*f,"result");f->result=r.empty()?"won":r;}
  return true;
 }
 if(f->phase!="fly")return true;                  // hold/result: nada que avanzar aquí
 vy::sortie::flyTick(*f,bodyLeg_->paid->alcaudonMut(),dt,cmd);
 return true;
}
//248 lastPort (scene_game.js: se anota al atracar en una estación): estrella
//del puerto actual; G00 en el sistema local. Sólo caminos que stagean estación.
inline void Journey::markDocked(){
 if(!station_)return;
 const SurfaceFlight&history=station_->retainedSurfaceHistory();auto meta=history.retainedMeta();auto origin=meta.origin;
 flightLog_.lastPort=origin&&origin->stellar?fields::starId(origin->stellar->star):std::string("G00");
}
} // namespace vy::expedition

#include "journey_crossing.hpp"

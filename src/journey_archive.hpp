#pragma once
#include "journey.hpp"
#include "flight_fields.hpp"

namespace vy::expedition {
//078 experimental joint envelope;110 full returned environment,113 full initial
// Native-persistent environment/current initial stock + independent flight frame.
class JourneyArchive {
 using J=catalog::J;
 static void need(bool ok){if(!ok)throw std::runtime_error("Invalid unified journey archive");}
 static double number(const J&j,double lo,double hi){return StationArchive::number(j,lo,hi);}
 static std::string text(const J&j,size_t max){return StationArchive::text(j,max);}
 static void shape(const J&j,std::initializer_list<const char*>keys){StationArchive::shape(j,keys);}
 //248 La raíz de todo sobre VoyagerJourney puede llevar flightLog (libro de
 // cuentas del sorteo). Las envolventes ≤9 no viajan en binarios antiguos con
 // la clave; el sobre ≤9 sigue siendo estricto en sus claves de contenido.
 static void rootShape(const J&j,std::initializer_list<const char*>keys){
  std::set<std::u16string>want;for(auto k:keys)want.insert(web::u16(k));if(vy::fields::opt(j,"flightLog"))want.insert(web::u16("flightLog"));if(vy::fields::opt(j,"siegeProgress"))want.insert(web::u16("siegeProgress")); //280
  if(vy::fields::opt(j,"fortressInside"))want.insert(web::u16("fortressInside")); //285
  std::set<std::u16string>have(j.keys.begin(),j.keys.end());
  need(j.type==J::Object&&j.keys.size()==j.values.size()&&have==want);
 }
 //248 flightLog del sobre: ausente ⇒ valores iniciales (saves anteriores al
 // sorteo); presente ⇒ validación estricta de tipos y avisos verbatim de
 // readFlightLog (rangos seguros, lastPort ^G[0-9][0-9]$, fallback G00).
 static vy::ledger::FlightLog readFlightLog(const J&j){
  if(const J*f=vy::fields::opt(j,"flightLog"))return vy::fields::flightLogFromJson(*f);
  return vy::fields::flightLogSynthesized();
 }
 //280 siegeProgress (raíz opcional, patrón flightLog): registro
 //{body:{cleared:[...]}} saneado por el puerto puro (claves válidas, orden
 //canónico); ausente ⇒ sin progreso. Claves con 0 fases se caen solas.
 static std::map<std::string,std::vector<std::string>> readSiegeProgress(const J&j){
  std::map<std::string,std::vector<std::string>> out;
  const J*rec=vy::fields::opt(j,"siegeProgress");if(!rec)return out;
  need(rec->type==J::Object&&rec->keys.size()==rec->values.size()&&rec->keys.size()<=64);
  for(size_t i=0;i<rec->keys.size();++i){
   auto id=web::narrow(rec->keys[i]);
   need(!id.empty()&&id.size()<=64);
   auto cleared=vy::blockade::clearedPhases(*rec,id);
   if(!cleared.empty())out.emplace(id,std::move(cleared));
  }
  return out;
 }
 static void putSiegeProgress(J&root,const Journey&s){
  if(!s.siegeProgress_.empty())catalog::put(root,"siegeProgress",s.siegeRecord());
 }
 //285 fortressInside (raíz opcional): {body: registro F0 por cuerpo}. Se valida
 //sólo la forma (objeto de registros); el saneamiento fino vive en fort_inside
 //cuando la visita adopta el registro. Ausente ⇒ ninguna F0 visitada.
 static std::map<std::string,J> readFortInside(const J&j){
  std::map<std::string,J> out;
  const J*rec=vy::fields::opt(j,"fortressInside");if(!rec)return out;
  need(rec->type==J::Object&&rec->keys.size()==rec->values.size()&&rec->keys.size()<=64);
  for(size_t i=0;i<rec->keys.size();++i){
   auto id=web::narrow(rec->keys[i]);
   need(!id.empty()&&id.size()<=64&&rec->values[i].type==J::Object);
   out.emplace(id,rec->values[i]);
  }
  return out;
 }
 static void putFortInside(J&root,const Journey&s){
  if(s.fortProgress_.empty())return;
  auto rec=catalog::object();
  for(const auto&kv:s.fortProgress_)catalog::put(rec,kv.first.c_str(),kv.second);
  catalog::put(root,"fortressInside",std::move(rec));
 }
 //248 leg: {destination, elapsed} + opcional {ticket, air}. Claves extra ⇒ corrupt.
 static void legShape(const J&leg){
  std::set<std::u16string>want{web::u16("destination"),web::u16("elapsed")};
  if(vy::fields::opt(leg,"ticket"))want.insert(web::u16("ticket"));
  if(vy::fields::opt(leg,"air"))want.insert(web::u16("air"));
  std::set<std::u16string>have(leg.keys.begin(),leg.keys.end());
  need(leg.type==J::Object&&leg.keys.size()==leg.values.size()&&have==want);
 }
 static bool near(double a,double b){return std::abs(a-b)<=1e-8*std::max({1.,std::abs(a),std::abs(b)});}
 static void installFlight(SurfaceFlight&owner,const J&j,double maxJet=100){
  shape(j,{"ship","passenger"});const auto&a=j.get(u"ship");const auto&b=j.get(u"passenger");
  std::set<std::u16string>sk,ek;
  for(auto f:StationArchive::SHIP)sk.insert(web::u16(f.name));
  for(auto f:StationArchive::EVA)ek.insert(web::u16(f.name));
  for(auto k:{"phase","mooredWreck","inOrbit","emergency","padDeparture"})sk.insert(web::u16(k));
  for(auto k:{"facing","onGround","jetLatch","swimCarry","swimGuard","iceApex"})ek.insert(web::u16(k));
  StationArchive::keys(a,sk);StationArchive::keys(b,ek);
  auto frame=std::make_unique<SurfaceFlight::Frame>(*owner.live_);auto&s=frame->ship;auto&e=frame->eva;
  for(auto f:StationArchive::SHIP)s.*(f.member)=number(a.get(web::u16(f.name)),-1e12,1e12);
  for(auto f:StationArchive::EVA)e.*(f.member)=number(b.get(web::u16(f.name)),-1e12,1e12);
  s.phase=text(a.get(u"phase"),16);s.mooredWreck=StationArchive::bit(a.get(u"mooredWreck"));
  s.inOrbit=StationArchive::bit(a.get(u"inOrbit"));s.emergency=StationArchive::bit(a.get(u"emergency"));s.padDeparture=StationArchive::bit(a.get(u"padDeparture"));
  double facing=number(b.get(u"facing"),-1,1);need(facing==-1||facing==1);e.facing=int(facing);
  e.onGround=StationArchive::bit(b.get(u"onGround"));e.jetLatch=StationArchive::bit(b.get(u"jetLatch"));e.swimCarry=StationArchive::bit(b.get(u"swimCarry"));e.swimGuard=StationArchive::bit(b.get(u"swimGuard"));
  if(b.get(u"iceApex").type==J::Null)e.iceApex.reset();else e.iceApex=number(b.get(u"iceApex"),-1e9,1e9);
  e.events={}; // transient feedback is not replayed on load
  bool phase=ship::accessPhase(s.phase);
  for(auto k:{"ignition","lift","flight","braking","descent","flare","touchdown"})phase=phase||s.phase==k;
  need(phase&&!s.mooredWreck);
  const auto&w=owner.world();
  need(s.x>=0&&s.x<w.width()&&e.x>=0&&e.x<w.width());
  need(std::abs(s.y)<=1e9&&std::abs(e.y)<=1e9&&std::abs(s.targetY)<=1e9&&std::abs(e.fallStartY)<=1e9);
  need(s.clock>=0&&s.elapsed>=0&&s.stuck>=0&&std::abs(s.lastDelta)<=w.width()/2+1e-7);
  need(s.fuel>=0&&s.fuel<=100&&e.fuel>=0&&e.fuel<=maxJet);
  need(e.w==16&&e.h==49.6&&e.evaScale>=.77&&e.evaScale<=1&&e.t>=0&&e.phase>=0&&e.phase<=1e8);
  need(e.prep>=0&&e.prep<=.18&&e.buffer>=0&&e.buffer<=.18&&e.land>=0&&e.land<=.25);
  for(double n:{s.ramp,s.hatch,s.pilot,s.gear,s.leftPower,s.rightPower,s.brakeGear,e.power,e.walk,e.air,e.fly,e.crouch,e.impact})need(n>=0&&n<=1);
  need(std::abs(s.rcs)<=1&&std::abs(s.tilt)<=.109001&&std::abs(s.compression)<=2);
  need(s.trips>=0&&std::floor(s.trips)==s.trips&&s.descT>0&&s.flareH>=0&&s.fromH>=0);
  need(e.stroke>=0&&e.stroke<=6.283185307179586);
  // Safety bounds for simulation loops, not proof of a historical trajectory.
  for(double n:{s.vx,s.vy,e.vx,e.vy})need(std::abs(n)<=10000);
  double altitude=std::max(0.,ship::floor(w,s.x)-s.y);
  need(near(s.altitude,altitude)&&near(s.spaceBlend,ship::Flight::unit((altitude-(ship::SPACE_ALT-ship::SPACE_FADE))/ship::SPACE_FADE)));
  // Preserve the original hysteresis in the fade band, rather than recomputing it.
  if(altitude>=ship::SPACE_ALT)need(s.inOrbit);
  if(altitude<ship::SPACE_ALT-ship::SPACE_FADE)need(!s.inOrbit);
  if(ship::Flight::ground(s.phase))need(near(s.y,ship::floor(w,s.x)));
  if(s.aboard())need(near(e.x,s.x)&&near(e.y,s.y-24*MODEL_SCALE)&&e.vx==0&&e.vy==0&&e.power==0);
  SurfaceFlight::validate(*frame);owner.live_.swap(frame);
  // origin_ remains reconstructed from the unchanged native record. SurfaceFlight
  // never changes its origin frame; epochs/checkpoints get a fresh load lineage.
 }
 static J moving(const SurfaceFlight&s){
  auto j=catalog::object();catalog::put(j,"nativeSurface",catalog::json(s.currentNative()));
  catalog::put(j,"frame",StationArchive::frozen(s));return j;
 }
 static std::unique_ptr<SurfaceFlight>flight(const J&j,bool active=false){
  auto out=SurfaceFlight::open(text(j.get(u"nativeSurface"),4*1024*1024));installFlight(*out,j.get(u"frame"));
  if(active){
   need(near(out->surface_->systems.passenger.fuel,out->passenger().fuel));
   out->ground_=out->materialize();SurfaceFlight::syncGround(*out->ground_,*out->live_);
   out->ground_->vital.validate();recovery::requirePair(out->ground_->rescue,out->ground_->vital,&out->ground_->inventory);
  }
  return out;
 }
 //120 Portable discoveries can outlive the item consumed in an inactive
 // returned cabin (e.g. purchased RI-01 installed before first EVA). Session
 // has no book. Preserve that delta too, before any transaction clone/travel.
 static book::Record currentBook(const Journey&s){return s.return_->surface_->fieldBook.capture(s.evaStock(),s.holdStock());}
 static std::string bookText(const book::Record&r){std::ostringstream out;book::write(out,book::index(r));if(!out)throw std::runtime_error("Portable book serialization failed");return out.str();}
 static bool extendedEnvelope(const Journey&s){
  if(!s.return_)return false;if(s.bodyLeg_)return true;if(s.return_->surfaceActive_)return false;
  auto expected=s.return_->trajectory_->retainedSystems().book;
  expected.bind(expected.capture(s.return_->trajectory_->retainedSystems().inventory,s.return_->trajectory_->retainedSystems().cargo),s.evaStock(),s.holdStock());
  return bookText(currentBook(s))!=bookText(expected.capture(s.evaStock(),s.holdStock()));
 }
 //153 Explicit galactic envelope. Old1-7 readers/validators stay strict.
 static const catalog::Origin&where(const Journey&s){
  const catalog::Origin*o=nullptr;
  if(s.return_&&s.return_->trajectory().retainedMeta().origin)o=&*s.return_->trajectory().retainedMeta().origin;
  else if(s.flight_&&s.flight_->retainedMeta().origin)o=&*s.flight_->retainedMeta().origin;
  else if(s.transit_&&s.transit_->retainedOrigin().retainedMeta().origin)o=&*s.transit_->retainedOrigin().retainedMeta().origin;
  else if(s.station_&&s.station_->retainedSurfaceHistory().retainedMeta().origin)o=&*s.station_->retainedSurfaceHistory().retainedMeta().origin;
  need(o&&o->stellar);catalog::originBody(*o);return *o;
 }
 static const char*phaseName(const Journey&s){return s.phase()==Journey::Phase::Flight?"flight":s.phase()==Journey::Phase::Transit?"transit":s.phase()==Journey::Phase::Arrival?"arrival":s.phase()==Journey::Phase::Return?"return":"station";}
 //248 flightFields(s): el leg viaja como {destination, elapsed} + opcional
 // {ticket, air}. destination≡ticket.to, elapsed≡ticket.t (0..1.7 s). El air
 // viaja sólo si existe; el board sólo si está colgado (boarding).
 static J legJson(const Journey&s){
  auto leg=J{};if(!s.bodyLeg_)return leg;
  leg=catalog::object();catalog::put(leg,"destination",catalog::json(s.bodyLeg_->destination));catalog::put(leg,"elapsed",catalog::json(s.bodyLeg_->elapsed));
  if(s.bodyLeg_->ticket)catalog::put(leg,"ticket",vy::fields::ticketJson(*s.bodyLeg_->ticket));
  if(s.bodyLeg_->air){auto a=vy::fields::frameJson(vy::sortie::snapshot(*s.bodyLeg_->air));if(s.bodyLeg_->board)catalog::put(a,"board",vy::fields::boardJson(*s.bodyLeg_->board));catalog::put(leg,"air",std::move(a));}
  return leg;
 }
 //248 restoreLeg (flight_route.js, tag v1.8.1): valida el ticket contra la
 // procedencia del propietario suspendido y la elegibilidad (AC-01 instalado +
 // cuerpos naturales distintos en el mismo sistema). Si no se cumple, el leg
 // queda DEGRADADO a pacífico (sin ticket/air) — igual que restoreLeg⇒false en
 // upstream: la partida carga, sin leg de combate. Nunca tira la ranura.
 static void restoreLegTicket(Journey&out,const J&leg,const vy::ledger::FlightLog&rootLog){
  const J*t=vy::fields::opt(leg,"ticket");const J*a=vy::fields::opt(leg,"air");
  if(!t)return; // coexistencia imposible desde el encoder; tolerante si aparece
  const catalog::Origin*origin=nullptr;std::optional<catalog::Origin>copied;
  if(out.return_)copied=out.return_->trajectory().retainedMeta().origin;
  else if(out.flight_)copied=out.flight_->retainedMeta().origin;
  if(!copied){out.bodyLeg_->ticket.reset();return;}
  origin=&*copied;
  vy::fields::Ticket ticket;
  try{ticket=vy::fields::ticketFromJson(*t);}catch(...){out.bodyLeg_->ticket.reset();return;} // tipos ajenos ⇒ pacífico
  std::string star=origin->stellar?vy::fields::starId(origin->stellar->star):std::string("G00");
  bool ok=ticket.serial==rootLog.serial&&ticket.star==star&&ticket.from==origin->body&&ticket.to==out.bodyLeg_->destination;
  if(ok){
   auto system=catalog::originSystem(origin->systemSeed,origin->stellar);auto from=system.find(origin->body),to=system.find(ticket.to);
   bool ac=out.bodyLeg_->paid&&out.bodyLeg_->paid->resources().state().alcaudon.installed;
   if(!ac&&out.return_)ac=out.return_->resources().state().alcaudon.installed;
   auto natural=[](const catalog::Celestial*b){return b&&vy::sortie::naturalBody(b->kind);};
   ok=ac&&natural(from)&&natural(to)&&from->id!=to->id;
  }
  if(!ok){out.bodyLeg_->ticket.reset();return;} // restoreLeg===false: sin combate
  out.bodyLeg_->ticket=std::move(ticket);
  if(out.bodyLeg_->ticket->contact&&out.bodyLeg_->ticket->settled.empty()&&a){
   std::optional<std::pair<vy::sortie::Frame,std::optional<vy::ledger::Boarding>>>parsed;
   try{parsed=vy::fields::airFromJson(*a);}catch(...){parsed.reset();}
   if(parsed){
    vy::sortie::Sortie sortie;
    vy::alcaudon::Record*stock=nullptr;
    if(out.bodyLeg_->paid)stock=&out.bodyLeg_->paid->alcaudonMut();
    else if(out.return_)stock=&out.return_->alcaudonMut();
    if(stock){
     auto f=vy::sortie::newSortie();
     vy::sortie::armForFlight(f,stock,out.bodyLeg_->ticket->formation);
     //280 restoreLeg: el ticket.siege manda (plan del cuerpo + fase grabada);
     //restoreFrame sólo rellena si el frame venía suelto. Sin plan/fase válida
     //se conserva el armado suelto (compat. saves antiguos).
     if(!out.bodyLeg_->ticket->siegeKey.empty()&&out.bodyLeg_->ticket->siegeBody==out.bodyLeg_->destination){
      auto system=catalog::originSystem(origin->systemSeed,origin->stellar);
      if(const auto*to=system.find(out.bodyLeg_->ticket->siegeBody)){
       auto plan=vy::blockade::blockadePlan(out.siegeBodyJ(*to),origin->systemSeed);
       if(auto info=vy::blockade::phaseInfo(plan,out.bodyLeg_->ticket->siegeKey))
        vy::sortie::armSiege(f,stock,out.bodyLeg_->ticket->formation,to->id,out.bodyLeg_->ticket->siegeKey,info->foe,info->count);
      }
     }
     if(vy::sortie::restoreFrame(f,parsed->first,*stock)){
      out.bodyLeg_->air=std::make_unique<vy::sortie::Sortie>(std::move(f));
      if(parsed->second)out.bodyLeg_->board=parsed->second;
     }
    }
   }
  }
 }
 static J worldRows(const Journey::Worlds&w){auto rows=catalog::array();for(const auto&v:w){auto r=catalog::object();catalog::put(r,"body",catalog::json(v.first));catalog::put(r,"native",catalog::json(v.second));rows.values.push_back(std::move(r));}return rows;}
 static Journey::Worlds readWorlds(const J&rows,uint32_t seed,const catalog::StellarOrigin&stellar,const std::string&current,size_t maximum){
  need(rows.type==J::Array&&rows.values.size()<=maximum);Journey::Worlds result;std::string previous;
  for(const auto&r:rows.values){shape(r,{"body","native"});auto id=text(r.get(u"body"),64);need(!id.empty()&&id!=current&&(previous.empty()||id>previous));auto raw=text(r.get(u"native"),4*1024*1024);Journey::validateParked(raw,seed,id,stellar);result.emplace(id,std::move(raw));previous=id;}return result;
 }
 static J mobilePayload(const Journey&s){
  need(s.return_&&!s.return_->anchoredHere()&&s.return_->arrived());auto p=catalog::object();catalog::put(p,"format",catalog::json("VoyagerMobileReturn"));catalog::put(p,"version",catalog::json(s.return_->outbound()?2:1));catalog::put(p,"phase",catalog::json(phaseName(s)));
  catalog::put(p,"departure",catalog::json(StationArchive::encode(*s.return_->departure_)));
  catalog::put(p,"environment",catalog::json(s.return_->environment()));catalog::put(p,"frame",StationArchive::frozen(*s.return_->trajectory_));catalog::put(p,"book",catalog::json(bookText(currentBook(s))));catalog::put(p,"worlds",worldRows(s.parked_));
  catalog::put(p,"leg",s.bodyLeg_?legJson(s):J{});if(s.return_->outbound())catalog::put(p,"outboundElapsed",catalog::json(s.return_->outboundElapsed()));catalog::put(p,"flightLog",vy::fields::flightLogJson(s.flightLog_));putSiegeProgress(p,s);putFortInside(p,s);return p;
 }
 static std::unique_ptr<Journey>galactic(const J&j){
  rootShape(j,{"format","version","phase","state"});need(j.get(u"format").is("VoyagerJourney"));auto rootLog=readFlightLog(j);auto&st=j.get(u"state");bool regional=j.get(u"version").number==9;if(regional)shape(st,{"galaxySeed","local","away","stations"});else shape(st,{"galaxySeed","local","away"});uint32_t root=uint32_t(number(st.get(u"galaxySeed"),0,4294967295.));need(std::floor(st.get(u"galaxySeed").number)==st.get(u"galaxySeed").number);
  auto&local=st.get(u"local");bool mobile=local.get(u"format").is("VoyagerMobileReturn");std::unique_ptr<Journey>out;
  if(mobile){
   bool outbound=local.get(u"version").number==2;need(!outbound||regional);
   if(outbound)rootShape(local,{"format","version","phase","departure","environment","frame","book","worlds","leg","outboundElapsed"});else rootShape(local,{"format","version","phase","departure","environment","frame","book","worlds","leg"});need(local.get(u"version").number==(outbound?2:1));
   auto station=StationArchive::decode(text(local.get(u"departure"),StationArchive::MAX_BYTES));need(station->holding());auto anchor=station->retainedSurfaceHistory().retainedMeta().origin;need(anchor&&anchor->stellar&&anchor->stellar->galaxySeed==root);
   auto environment=SurfaceFlight::open(text(local.get(u"environment"),4*1024*1024));auto candidate=environment->materialize();auto o=candidate->catalogueOrigin;need(o&&o->stellar&&o->stellar->galaxySeed==root&&o->stellar!=anchor->stellar);
   need(!candidate->credits.value_or(0)&&!candidate->inventory.used()&&!candidate->cargoHold.used()&&candidate->player.fuel==100&&candidate->vital.health==(candidate->rescue.phase==1?0:100)&&candidate->encounter.shield.value==100&&candidate->encounter.shield.delay==0&&!candidate->encounter.unit.fire&&candidate->encounter.unit.heat==0&&candidate->encounter.unit.lock==0&&candidate->encounter.unit.delay==0);
   // The inert Native has base fuel100; validate/install the CURRENT saved
   // frame before the constructor checks equality with the paid Session suit.
   installFlight(*environment,local.get(u"frame"),station->resources().state().stats.maxJet);
   auto next=std::unique_ptr<ReturnFlight>(new ReturnFlight(std::move(station),std::move(environment)));next->surface_.swap(candidate);next->surfaceActive_=true;next->elapsed_=ReturnFlight::DURATION;
   ReturnFlight::current(*next->surface_,*next->departure_,*next->trajectory_);next->syncPhysical();next->surface_->vital.validate(next->capabilities());recovery::requirePair(next->surface_->rescue,next->surface_->vital,&next->surface_->inventory,next->capabilities());
   out.reset(new Journey);out->return_.swap(next);
   auto bytes=text(local.get(u"book"),512);std::istringstream input(bytes);auto book=book::read(input);need(bookText(book)==bytes);for(int id:currentBook(*out).known)need(book::contains(book.known,id));out->return_->surface_->fieldBook.bind(book,out->evaStock(),out->holdStock());need(bookText(currentBook(*out))==bytes);
   out->parked_=readWorlds(local.get(u"worlds"),o->systemSeed,*o->stellar,o->body,Journey::MAX_PARKED);
  }else{need(local.get(u"version").number>=1&&local.get(u"version").number<=7);out=fromPayload(local);}
  out->crossed_=true;out->galaxySeed_=root;const auto&o=where(*out);need(o.stellar->galaxySeed==root);auto atlas=galaxy::makeGalaxy(root);auto&away=st.get(u"away");need(away.type==J::Array&&!away.values.empty()&&away.values.size()<=31);int previous=-1;
  for(const auto&r:away.values){shape(r,{"star","worlds"});int i=int(number(r.get(u"star"),0,31));need(r.get(u"star").number==i&&i>previous&&i!=o.stellar->star);catalog::StellarOrigin stellar{root,i};auto worlds=readWorlds(r.get(u"worlds"),atlas.stars[size_t(i)].seed,stellar,"",Journey::MAX_PARKED+1);need(!worlds.empty());out->away_.emplace(i,std::move(worlds));previous=i;}
  need(out->galacticWorlds()<=Journey::MAX_GALACTIC_WORLDS);
  if(mobile){
   const auto&anchor=*out->return_->departure_->retainedSurfaceHistory().retainedMeta().origin;auto it=out->away_.find(anchor.stellar->star);need(it!=out->away_.end()&&it->second.count(anchor.body));
   auto&leg=local.get(u"leg");if(leg.type!=J::Null){legShape(leg);out->bodyLeg_=out->prepareBody(text(leg.get(u"destination"),64));out->bodyLeg_->elapsed=number(leg.get(u"elapsed"),0,YardTransit::DURATION);restoreLegTicket(*out,leg,rootLog);}
   if(local.get(u"version").number==1)need(local.get(u"phase").is(phaseName(*out)));
  }
  if(regional){
   need(out->return_||out->station_);
   auto&rows=st.get(u"stations");need(rows.type==J::Array&&rows.values.size()<=31);int last=-1;
   const auto&history=out->return_?out->return_->departure_->retainedSurfaceHistory():out->station_->retainedSurfaceHistory();auto anchor=history.retainedMeta().origin;need(anchor&&anchor->stellar&&anchor->stellar->galaxySeed==root);
   for(const auto&r:rows.values){shape(r,{"star","memory"});int i=int(number(r.get(u"star"),0,31));need(r.get(u"star").number==i&&i>last&&i!=anchor->stellar->star&&(i==o.stellar->star||out->away_.count(i)));auto star=atlas.stars[size_t(i)];auto system=catalog::originSystem(star.seed,catalog::StellarOrigin{root,i});need(system.yard&&system.yard->id=="S0");out->regions_.emplace(i,yard::Region::read(r.get(u"memory"),star.seed));last=i;}
   if(mobile&&local.get(u"version").number==2){
    need(local.get(u"leg").type==J::Null);auto p=out->orbit();need(bool(p));auto system=catalog::originSystem(p->systemSeed,p->stellar);need(bool(system.yard));out->beginTransit(system.yard->id);out->return_->outbound_=number(local.get(u"outboundElapsed"),0,ReturnFlight::DURATION);
   }
   need(!out->regions_.empty()||(mobile&&local.get(u"version").number==2));
  }
  if(mobile)need(local.get(u"phase").is(phaseName(*out)));
  need(j.get(u"phase").is(phaseName(*out)));out->flightLog_=std::move(rootLog);if(vy::fields::opt(j,"siegeProgress"))out->siegeProgress_=readSiegeProgress(j);if(vy::fields::opt(j,"fortressInside"))out->fortProgress_=readFortInside(j); 
  if(out->flight_&&out->flight_->ship().seated())out->flightSurfaceBound_=true;return out;
 }
 static std::unique_ptr<Journey>fromPayload(const J&j){
  if(j.get(u"version").number==8||j.get(u"version").number==9)return galactic(j);
  auto rootLog=readFlightLog(j);
  if(j.get(u"version").number==6||j.get(u"version").number==7){
   bool paidLeg=j.get(u"version").number==7;
   rootShape(j,{"format","version","phase","state"});need(j.get(u"format").is("VoyagerJourney"));const auto&st=j.get(u"state");if(paidLeg)shape(st,{"base","worlds","leg","book"});else shape(st,{"base","worlds","leg"});
   const auto&base=st.get(u"base");need(base.get(u"version").number>=1&&base.get(u"version").number<=5);auto out=fromPayload(base);
   if(paidLeg){
    need(bool(out->return_));auto bytes=text(st.get(u"book"),512);std::istringstream in(bytes);auto record=book::read(in);need(bookText(record)==bytes);
    if(out->return_->surfaceActive_)need(bookText(currentBook(*out))==bytes);
    else{
     // Current inventory and retained discoveries may never be erased by the
     // auxiliary portable delta; bind must not silently invent missing rows.
     for(int id:currentBook(*out).known)need(book::contains(record.known,id));
     out->return_->surface_->fieldBook.bind(record,out->evaStock(),out->holdStock());need(bookText(currentBook(*out))==bytes);
    }
   }
   auto worlds=st.get(u"worlds");need(worlds.type==J::Array&&worlds.values.size()<=Journey::MAX_PARKED);
   uint32_t seed=0;std::string current;std::optional<catalog::StellarOrigin>stellar;
   if(out->flight_){need(bool(out->flight_->retainedMeta().origin));seed=out->flight_->retainedMeta().origin->systemSeed;current=out->flight_->retainedMeta().origin->body;stellar=out->flight_->retainedMeta().origin->stellar;}
   else if(out->transit_){seed=out->transit_->systemSeed();current=out->transit_->from();stellar=out->transit_->retainedOrigin().retainedMeta().origin->stellar;}
   else{auto&history=out->return_?out->return_->trajectory():out->station_->retainedSurfaceHistory();need(bool(history.retainedMeta().origin));seed=history.retainedMeta().origin->systemSeed;current=history.retainedMeta().origin->body;stellar=history.retainedMeta().origin->stellar;}
   std::string previous;
   for(const auto&row:worlds.values){shape(row,{"body","native"});auto id=text(row.get(u"body"),64);need(!id.empty()&&id!=current&&(previous.empty()||id>previous));auto raw=text(row.get(u"native"),4*1024*1024);Journey::validateParked(raw,seed,id,stellar);out->parked_.emplace(id,std::move(raw));previous=id;}
   const auto&leg=st.get(u"leg");need(!paidLeg||out->return_);need(paidLeg||leg.type==J::Null||out->flight_);if(leg.type!=J::Null){legShape(leg);auto destination=text(leg.get(u"destination"),64);out->bodyLeg_=out->prepareBody(destination);out->bodyLeg_->elapsed=number(leg.get(u"elapsed"),0,YardTransit::DURATION);restoreLegTicket(*out,leg,rootLog);}
   need(!out->parked_.empty()||out->bodyLeg_||paidLeg);need(!paidLeg||extendedEnvelope(*out));const char*phase=out->phase()==Journey::Phase::Flight?"flight":out->phase()==Journey::Phase::Transit?"transit":out->phase()==Journey::Phase::Arrival?"arrival":out->phase()==Journey::Phase::Return?"return":"station";need(j.get(u"phase").is(phase));out->flightLog_=std::move(rootLog);if(vy::fields::opt(j,"siegeProgress"))out->siegeProgress_=readSiegeProgress(j);if(vy::fields::opt(j,"fortressInside"))out->fortProgress_=readFortInside(j); 
  if(out->flight_&&out->flight_->ship().seated())out->flightSurfaceBound_=true;return out;
  }

  rootShape(j,{"format","version","phase","state"});need(j.get(u"format").is("VoyagerJourney"));double version=number(j.get(u"version"),1,5);need(version==1||version==2||version==3||version==4||version==5);
  auto phase=text(j.get(u"phase"),8);need(version==5?(phase=="flight"||phase=="transit"||phase=="arrival"):version==4?(phase=="return"||phase=="transit"||phase=="arrival"):version==3?(phase=="transit"||phase=="arrival"):((version==2)==(phase=="return")));const auto&state=j.get(u"state");
  auto out=std::unique_ptr<Journey>(new Journey);
  if(phase=="return"||version==3||version==4){
   if(version==4){
    if(phase=="return")shape(state,{"departure","frame","elapsed","environment"});
    else shape(state,{"departure","frame","elapsed","outboundElapsed","environment"});
   }else if(version==3)shape(state,{"departure","frame","elapsed","outboundElapsed"});else shape(state,{"departure","frame","elapsed"});
   auto station=StationArchive::decode(text(state.get(u"departure"),StationArchive::MAX_BYTES));
   auto next=stageReturn(*station);need(bool(next));
   const auto initialFrame=StationArchive::frozen(*next->trajectory_);
   if(version==4){
    auto environment=SurfaceFlight::open(text(state.get(u"environment"),4*1024*1024));
    auto candidate=environment->materialize();ReturnFlight::sameEnvironment(*candidate,*next->trajectory_);
    // The environmental Native carries NO second spendable backpack/cargo or
    // suit. Reject injected historical stock even though current() would ignore it.
    need(!candidate->credits.value_or(0)&&!candidate->inventory.used()&&!candidate->cargoHold.used()&&candidate->player.fuel==100&&
      candidate->vital.health==(candidate->rescue.phase==1?0:100)&&candidate->encounter.shield.value==100&&candidate->encounter.shield.delay==0&&
      !candidate->encounter.unit.fire&&candidate->encounter.unit.heat==0&&candidate->encounter.unit.lock==0&&candidate->encounter.unit.delay==0);
    next->trajectory_.swap(environment);next->surface_.swap(candidate);next->surfaceActive_=true;
   }
   installFlight(*next->trajectory_,state.get(u"frame"),next->resources().state().stats.maxJet);
   if(version==4)ReturnFlight::current(*next->surface_,*next->departure_,*next->trajectory_);
   next->syncPhysical(); //103 final decoded pose, never the reconstructed departure orbit
   if(version==4){next->surface_->vital.validate(next->capabilities());recovery::requirePair(next->surface_->rescue,next->surface_->vital,&next->surface_->inventory,next->capabilities());}
   next->elapsed_=number(state.get(u"elapsed"),0,ReturnFlight::DURATION);
   const auto&s=next->trajectory_->ship();
   if(version!=4)need(s.aboard()&&s.hatch<=.001&&s.ramp<=.001&&s.pilot>=.999);
   else need(next->arrived());
   bool phaseOK=version==4?ship::accessPhase(s.phase):s.phase=="landed";for(auto k:{"flight","ignition","lift","braking","descent","flare","touchdown"})phaseOK=phaseOK||s.phase==k;need(phaseOK);
   need(near(next->trajectory_->passenger().fuel,next->resources().state().jetFuel));
   if(!next->arrived())need(web::stringify(state.get(u"frame"))==web::stringify(initialFrame));
   if(version==3||(version==4&&phase!="return")){
    need(next->arrived()&&bool(next->trajectory_->orbit()));
    next->beginOutbound(next->from());
    next->outbound_=number(state.get(u"outboundElapsed"),0,ReturnFlight::DURATION);
    need(next->outboundArrived()==(phase=="arrival"));
   }
   out->return_.swap(next);
  }else if(phase=="flight"){
   shape(state,{"nativeSurface","frame"});out->flight_=flight(state,version==5);
  }else if(phase=="transit"||phase=="arrival"){
   shape(state,{"nativeSurface","frame","destination","elapsed"});auto source=flight(state,version==5);
   auto next=YardTransit::depart(source,text(state.get(u"destination"),64));
   double elapsed=number(state.get(u"elapsed"),0,YardTransit::DURATION+1);
   need(elapsed<YardTransit::DURATION+1);
   if(phase=="transit")need(elapsed<YardTransit::DURATION);
   else{need(elapsed>=YardTransit::DURATION);next->arrived_=std::move(next->candidate_);}
   next->elapsed_=elapsed;out->transit_.swap(next);
  }else{
   need(phase=="station");out->station_=StationArchive::decode(text(state,StationArchive::MAX_BYTES));
  }
  out->flightLog_=std::move(rootLog);if(vy::fields::opt(j,"siegeProgress"))out->siegeProgress_=readSiegeProgress(j);if(vy::fields::opt(j,"fortressInside"))out->fortProgress_=readFortInside(j); 
  if(out->flight_&&out->flight_->ship().seated())out->flightSurfaceBound_=true;return out;
 }
 friend class Journey;
 static std::unique_ptr<ReturnFlight>stageReturn(const StationExpedition&s){
  if(!s.holding()||!s.session().yard().modal().empty()||s.resources().fuel()<=0)return {};
  //285: la sesión F0 liquidada (holding) conserva su receipt F0 en ReturnFlight.departure_;
  //la chegada S0 fresca se construye en acceptArrival vía stageFreshArrival. Aquí no se toca.
  auto geometry=SurfaceFlight::stageHistory(s.retainedSurfaceHistory());
  installFlight(*geometry,StationArchive::frozen(s.retainedSurfaceHistory()),s.resources().state().stats.maxJet);need(bool(geometry->orbit()));
  auto station=StationArchive::stageHeld(s);
  auto frame=StationArchive::frozen(*geometry);
  auto a=frame.get(u"ship"),b=frame.get(u"passenger");
  catalog::put(a,"fuel",catalog::json(s.resources().fuel()));catalog::put(b,"fuel",catalog::json(s.resources().state().jetFuel));
  catalog::put(frame,"ship",a);catalog::put(frame,"passenger",b);
  installFlight(*geometry,frame,s.resources().state().stats.maxJet);
  return std::unique_ptr<ReturnFlight>(new ReturnFlight(std::move(station),std::move(geometry)));
 }
public:
 static constexpr size_t MAX_BYTES=12*1024*1024;
 static bool initialActive(const Journey&s){return s.flight_?s.flight_->surfaceActive():s.transit_&&s.transit_->origin_&&s.transit_->origin_->surfaceActive();}
 static J legacyPayload(const Journey&s){
  need(int(bool(s.flight_))+int(bool(s.transit_))+int(bool(s.station_))+int(bool(s.return_))==1);
  auto j=catalog::object();catalog::put(j,"format",catalog::json("VoyagerJourney"));catalog::put(j,"version",catalog::json(initialActive(s)?5:s.return_&&s.return_->surfaceActive_?4:s.repeatPassage()?3:s.return_?2:1));
  J state;const char*phase=nullptr;
  if(s.return_){
   phase="return";state=catalog::object();
   catalog::put(state,"departure",catalog::json(StationArchive::encode(*s.return_->departure_)));
   catalog::put(state,"frame",StationArchive::frozen(*s.return_->trajectory_));
   catalog::put(state,"elapsed",catalog::json(s.return_->elapsed_));
   if(s.return_->surfaceActive_)catalog::put(state,"environment",catalog::json(s.return_->environment()));
   if(s.repeatPassage()){
    phase=s.return_->outboundArrived()?"arrival":"transit";
    catalog::put(state,"outboundElapsed",catalog::json(s.return_->outboundElapsed()));
   }
  }else if(s.flight_){phase="flight";state=moving(*s.flight_);}
  else if(s.transit_){
   const auto&t=*s.transit_;need(t.origin_&&bool(t.candidate_)!=bool(t.arrived_));
   phase=t.arrived_?"arrival":"transit";state=moving(*t.origin_);
   catalog::put(state,"destination",catalog::json(t.to_));catalog::put(state,"elapsed",catalog::json(t.elapsed_));
   // Journey NEVER exposes mutable transit.yard(). Its unstarted session is
   // deterministic from the very same current source and is therefore DERIVED,
   // not saved as a second resource inventory. Refuse any future divergence.
   auto rebuilt=fromPayload([&]{auto p=catalog::object();catalog::put(p,"format",catalog::json("VoyagerJourney"));catalog::put(p,"version",catalog::json(initialActive(s)?5:1));catalog::put(p,"phase",catalog::json(phase));catalog::put(p,"state",state);return p;}());
   const auto&r=*rebuilt->transit_;need(t.systemSeed_==r.systemSeed_&&t.from_==r.from_&&t.to_==r.to_);
   const auto&original=t.arrived_?*t.arrived_:*t.candidate_;const auto&derived=r.arrived_?*r.arrived_:*r.candidate_;
   need(yard::SessionArchive::encode(original)==yard::SessionArchive::encode(derived));
  }else{phase="station";state=catalog::json(StationArchive::encode(*s.station_));}
  catalog::put(j,"phase",catalog::json(phase));catalog::put(j,"state",state);catalog::put(j,"flightLog",vy::fields::flightLogJson(s.flightLog_));putSiegeProgress(j,s);putFortInside(j,s);return j;
 }
 static J localPayload(const Journey&s){
  auto base=legacyPayload(s);bool extended=extendedEnvelope(s);if(s.parked_.empty()&&!s.bodyLeg_&&!extended)return base;
  auto j=catalog::object(),st=catalog::object();catalog::put(j,"format",catalog::json("VoyagerJourney"));catalog::put(j,"version",catalog::json(extended?7:6));
  const char*phase=s.phase()==Journey::Phase::Flight?"flight":s.phase()==Journey::Phase::Transit?"transit":s.phase()==Journey::Phase::Arrival?"arrival":s.phase()==Journey::Phase::Return?"return":"station";catalog::put(j,"phase",catalog::json(phase));
  catalog::put(st,"base",base);if(extended)catalog::put(st,"book",catalog::json(bookText(currentBook(s))));auto rows=catalog::array();for(const auto&[id,raw]:s.parked_){auto row=catalog::object();catalog::put(row,"body",catalog::json(id));catalog::put(row,"native",catalog::json(raw));rows.values.push_back(std::move(row));}catalog::put(st,"worlds",rows);
  catalog::put(st,"leg",s.bodyLeg_?legJson(s):J{});catalog::put(j,"state",st);catalog::put(j,"flightLog",vy::fields::flightLogJson(s.flightLog_));putSiegeProgress(j,s);putFortInside(j,s);return j;
 }
 static bool regionalEnvelope(const Journey&s){return !s.regions_.empty()||(s.return_&&s.return_->outbound()&&!s.return_->anchoredHere());}
 static J payload(const Journey&s){
  if(!s.crossed_)return localPayload(s);
  auto j=catalog::object(),st=catalog::object(),away=catalog::array();catalog::put(j,"format",catalog::json("VoyagerJourney"));catalog::put(j,"version",catalog::json(regionalEnvelope(s)?9:8));catalog::put(j,"phase",catalog::json(phaseName(s)));catalog::put(st,"galaxySeed",catalog::json(s.galaxySeed_));
  catalog::put(st,"local",s.return_&&!s.return_->anchoredHere()?mobilePayload(s):localPayload(s));
  for(const auto&v:s.away_){auto r=catalog::object();catalog::put(r,"star",catalog::json(v.first));catalog::put(r,"worlds",worldRows(v.second));away.values.push_back(std::move(r));}catalog::put(st,"away",away);
  if(regionalEnvelope(s)){auto rows=catalog::array();auto atlas=galaxy::makeGalaxy(s.galaxySeed_);for(const auto&v:s.regions_){need(v.first>=0&&v.first<32);auto r=catalog::object();catalog::put(r,"star",catalog::json(v.first));catalog::put(r,"memory",v.second.json(atlas.stars[size_t(v.first)].seed));rows.values.push_back(std::move(r));}catalog::put(st,"stations",rows);}
  catalog::put(j,"state",st);catalog::put(j,"flightLog",vy::fields::flightLogJson(s.flightLog_));putSiegeProgress(j,s);putFortInside(j,s);return j;
 }
 static std::string encode(const Journey&s){
  auto j=payload(s);auto checked=fromPayload(j);(void)checked;auto body=web::stringify(j);need(body.size()<=MAX_BYTES-96);
  return std::string(regionalEnvelope(s)?"VY-JOURNEY-9\n":s.crossed_?"VY-JOURNEY-8\n":extendedEnvelope(s)?"VY-JOURNEY-7\n":(!s.parked_.empty()||s.bodyLeg_)?"VY-JOURNEY-6\n":initialActive(s)?"VY-JOURNEY-5\n":s.return_&&s.return_->surfaceActive_?"VY-JOURNEY-4\n":s.repeatPassage()?"VY-JOURNEY-3\n":s.return_?"VY-JOURNEY-2\n":"VY-JOURNEY-1\n")+std::to_string(body.size())+"\n"+std::to_string(::crc32(0,reinterpret_cast<const Bytef*>(body.data()),uInt(body.size())))+"\n"+body;
 }
 static std::unique_ptr<Journey>decode(const std::string&raw){
  const std::string header=raw.rfind("VY-JOURNEY-9\n",0)==0?"VY-JOURNEY-9\n":raw.rfind("VY-JOURNEY-8\n",0)==0?"VY-JOURNEY-8\n":raw.rfind("VY-JOURNEY-7\n",0)==0?"VY-JOURNEY-7\n":raw.rfind("VY-JOURNEY-6\n",0)==0?"VY-JOURNEY-6\n":raw.rfind("VY-JOURNEY-5\n",0)==0?"VY-JOURNEY-5\n":raw.rfind("VY-JOURNEY-4\n",0)==0?"VY-JOURNEY-4\n":raw.rfind("VY-JOURNEY-3\n",0)==0?"VY-JOURNEY-3\n":raw.rfind("VY-JOURNEY-2\n",0)==0?"VY-JOURNEY-2\n":"VY-JOURNEY-1\n";need(raw.size()<=MAX_BYTES&&raw.rfind(header,0)==0);
  auto a=raw.find('\n',header.size()),b=a==std::string::npos?a:raw.find('\n',a+1);need(a!=std::string::npos&&b!=std::string::npos&&a-header.size()<=8&&b-a<=11);
  auto body=raw.substr(b+1);need(std::to_string(body.size())==raw.substr(header.size(),a-header.size()));
  need(std::to_string(::crc32(0,reinterpret_cast<const Bytef*>(body.data()),uInt(body.size())))==raw.substr(a+1,b-a-1));
  web::Parser parser{body};parser.maxDepth=12;parser.maxNodes=header=="VY-JOURNEY-9\n"?2048:1024;auto j=parser.parse();need(web::stringify(j)==body);need(j.get(u"version").number==(header=="VY-JOURNEY-9\n"?9:header=="VY-JOURNEY-8\n"?8:header=="VY-JOURNEY-7\n"?7:header=="VY-JOURNEY-6\n"?6:header=="VY-JOURNEY-5\n"?5:header=="VY-JOURNEY-4\n"?4:header=="VY-JOURNEY-3\n"?3:header=="VY-JOURNEY-2\n"?2:1));return fromPayload(j);
 }
 static void replace(std::unique_ptr<Journey>&live,const std::string&raw){auto candidate=decode(raw);live.swap(candidate);}
};
inline bool Journey::acceptArrival(){
 if(bodyLeg_){
  if(bodyLeg_->elapsed<YardTransit::DURATION)return false;
  //285 stationLanding liquidado (ticket.landFortress vivo tras el won en guns):
  //la pierna pagada aterriza DENTRO de la fortaleza, nunca presenta una S0.
  if(bodyLeg_->paid&&bodyLeg_->ticket&&bodyLeg_->ticket->landFortress){
   auto*paid=bodyLeg_->paid.get();
   if(auto pres=paid->trajectory().orbit()){
    auto system=catalog::originSystem(pres->systemSeed,pres->stellar);
    if(const auto*body=system.find(bodyLeg_->destination))
     if(body->fortress.value_or(false)){
      try{
       auto next=StationArchive::stageFortressArrival(*paid->departure_,paid->trajectory(),*body,fortRecordFor(body->id));
       station_.swap(next);return_.reset();parked_.swap(bodyLeg_->parked);bodyLeg_.reset();flightSurfaceBound_=false;markDocked();return true; //285 el recibo pagado se consume aquí
      }catch(...){return false;}
     }
   }
  }
  if(bodyLeg_->paid)return_.swap(bodyLeg_->paid);else flight_.swap(bodyLeg_->next);parked_.swap(bodyLeg_->parked);bodyLeg_.reset();flightSurfaceBound_=false;return true;
 }
 if(repeatPassage()&&return_->freshOutbound()){
  //285 Salida F0→S0 fresca (stageFreshArrival, incl. cruce regional). El recibo F0
  //viaja sin cambios en return_; la S0 nace aquí, fuera del dueño temporal.
  if(!return_->outboundArrived())return false;
  auto physical=return_->frozenEnvironment();
  auto memories=regions_;auto anchor=return_->departure_->retainedSurfaceHistory().retainedMeta().origin;
  const yard::Region*memory=nullptr;
  auto p=physical->orbit();
  if(p&&p->stellar){auto found=memories.find(p->stellar->star);memory=found==memories.end()?nullptr:&found->second;}
  auto next=StationArchive::stageFreshArrival(*return_->departure_,*physical,memory);
  if(!next)return false;
  if(p&&p->stellar&&p->stellar->star!=anchor->stellar->star){memories.erase(p->stellar->star);memories[anchor->stellar->star]=StationArchive::regionalMemory(*return_->departure_);}
  station_.swap(next);regions_.swap(memories);return_.reset();markDocked();return true;
 }
 if(repeatPassage()){
  if(!return_->outboundArrived())return false;
  // Full portable book follows the owner into station history too, including
  // items consumed before the first EVA. Never let inactive base2/3 geometry
  // erase that delta at the station handoff after a saved outbound passage.
  auto physical=return_->frozenEnvironment();
  if(!return_->anchoredHere()){
   auto p=physical->orbit();if(!p||!p->stellar)return false;auto anchor=return_->departure_->retainedSurfaceHistory().retainedMeta().origin;auto memories=regions_;auto found=memories.find(p->stellar->star);
   auto next=StationArchive::stageRegionalArrival(*return_->departure_,*physical,found==memories.end()?nullptr:&found->second);
   if(!next)return false;memories.erase(p->stellar->star);memories[anchor->stellar->star]=StationArchive::regionalMemory(*return_->departure_);
   station_.swap(next);regions_.swap(memories);return_.reset();markDocked();return true;
  }
  auto next=StationArchive::stageRevisit(*return_->departure_,*physical);
  if(!next)return false;station_.swap(next);return_.reset();markDocked();return true;
 }
 travelling();auto next=StationArchive::stageArrival(*transit_);if(!next)return false;
 station_.swap(next);transit_.reset();devBenchSeed_.reset();markDocked();return true;
}
inline bool Journey::beginReturn(){
 if(!station_)return false;captureFortRecord(*station_); //285 persistir inside de la F0 antes de liquidar
 auto next=JourneyArchive::stageReturn(*station_);if(!next)return false;
 return_.swap(next);station_.reset();flightSurfaceBound_=true;return true;
}
} // namespace vy::expedition

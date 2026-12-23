//277: viajes a planetas con enemigos en el modo expedicion. En el original 1.8.4
// `danger` NUNCA cierra un viaje: el unico cierre orbital es blockadePlan, que
// solo existe para fortalezas (blockade.js). El porte cerraba ambos. Este test
// fija: (A) que cuerpos admiten viaje y que las fortalezas siguen cerradas sin
// mutar la partida; (B) la lectura de hostiles de la ficha original antes de
// viajar; (C) el viaje completo por el propietario real: llegada, descenso, EVA,
// patrullas vivas que detectan y disparan, combate, guardado y carga; (D) que una
// patrulla destruida lo sigue estando al volver; (E) muerte y rescate en suelo
// hostil; (F) astillero S0 desde
// y hacia una orbita con riesgo; (G) mundos galacticos con labio de gruta construido.
#include "../src/core.hpp"
#include "../src/surface_new_game.hpp"
#include "../src/journey_scene.hpp"
#include "station88_support.hpp"
#include <unistd.h>
using Phase277=expedition::Journey::Phase;
using Panel277=expedition::JourneyPanel;
using Map277=expedition::JourneyOrbitMap;
using Scope277=expedition::JourneyDestinationScope;
// Sistema 3: P1 inicio en calma; P0 riesgo 2; P2 pradera riesgo 1; P3 fortaleza.
static constexpr uint32_t SYSTEM277=3;
static void same277(std::unique_ptr<J88>&j,const char*why){auto raw=Ar88::encode(*j);j=Ar88::decode(raw);ck(Ar88::encode(*j)==raw,why);}
// Nave fisica del propietario actual: antes o despues de pagar S0.
static const ship::Flight&ship277(const J88&j){return j.phase()==Phase277::Return?j.returning().trajectory().ship():j.flight().ship();}
static void walk277(J88&j){
 for(int n=0;n<6000&&!ship277(j).canBoard(j.surface().world(),j.surface().passenger());++n){auto v=j.surface();double dx=wrapDelta(v.passenger().x,ship::foot(v.world(),v.anchor()),v.world().width());surface::TickInput i;i.dt=.02;i.drive=dx<0?-1:1;i.thrust=v.passenger().onGround?0:std::abs(v.passenger().vx)<4?1:0;i.jump=v.passenger().onGround&&std::abs(v.passenger().vx)<4;j.stepSurface(i);}
}
static void ascend277(J88&j){
 walk277(j);ck(j.surfaceContext(),"277 EVA real aborda la nave");
 for(int n=0;n<600&&!ship277(j).seated();++n)j.stepFlight(.025);
 ck(j.primary(),"277 cabina sellada enciende");
 for(int n=0;n<2400&&!j.orbit();++n)j.stepFlight(.025,0,-1);
 ck(bool(j.orbit()),"277 orbita fisica alcanzada");
}
static void land277(J88&j){
 ck(j.primary(),"277 descenso real");for(int n=0;n<1500&&!ship277(j).seated();++n)j.stepFlight(.025);
 ck(ship277(j).seated()&&ship277(j).altitude==0,"277 posada");ck(j.surfaceContext(),"277 cabina abre");
 for(int n=0;n<800&&!ship277(j).free();++n)j.stepFlight(.025);ck(ship277(j).free(),"277 EVA en suelo hostil");
}
// Las cargas intermedias regeneran cada mundo aparcado: solo donde aportan.
static void travel277(std::unique_ptr<J88>&j,const std::string&to,bool archive=false){
 j->beginTransit(to);if(archive)same277(j,"277 trayecto pendiente canonico");
 for(int n=0;n<8&&j->phase()==Phase277::Transit;++n)j->stepTransit(.25);
 ck(j->phase()==Phase277::Arrival,"277 llegada pendiente");if(archive)same277(j,"277 llegada pendiente canonica");
 ck(j->acceptArrival(),"277 llegada aceptada");
}
static std::string roster277(const surface::State&s){std::string out;for(const auto&r:s.encounter.robots)out+=r.id+":"+std::to_string(r.hp)+":"+(r.paid?"1":"0")+";";return out;}
static std::string roster277(const J88&j){std::string out;for(const auto&r:j.surface().encounter().robots)out+=r.id+":"+std::to_string(r.hp)+":"+(r.paid?"1":"0")+";";return out;}
// Vista de camara centrada en el traje; el tick recibe la misma que usa la escena.
static surface::TickInput input277(const J88&j){auto v=j.surface();surface::TickInput i;i.dt=.02;i.aim.view={wrap(v.passenger().x-240,v.world().width()),v.passenger().y-182,480,270};return i;}
static const combat::Robot*nearest277(const J88&j,bool alive=true){auto v=j.surface();const combat::Robot*best=nullptr;double d=1e18;for(const auto&r:v.encounter().robots)if(!r.cave&&(!alive||r.hp>0)){double k=std::abs(wrapDelta(v.passenger().x,r.x,v.world().width()));if(k<d){d=k;best=&r;}}return best;}
struct Fight277 {int warnings=0,pulses=0,hits=0,kills=0,shots=0;double low=100;bool rescued=false;double health=100;};
// Conduce el traje real hacia la patrulla de superficie mas cercana.
static Fight277 engage277(J88&j,bool shoot,int limit){
 Fight277 f;if(shoot&&!j.surface().tool().fire)ck(j.toggleSurfaceTool(),"277 lanza equipada");
 for(int n=0;n<limit;++n){
  auto v=j.surface();const auto*r=nearest277(j);if(!r)break;auto i=input277(j);const auto&p=v.passenger();
  double dx=wrapDelta(p.x,r->x,v.world().width()),range=std::hypot(dx,r->y-(p.y-24));
  if(range>(shoot?150:20)){i.drive=dx<0?-1:1;if(std::abs(p.vx)<6){i.jump=p.onGround;i.thrust=p.onGround?0:1;}}
  i.aim.x=240+dx;i.aim.y=r->y-i.aim.view.y;i.fireHeld=shoot&&range<200&&v.tool().lock<=0;
  auto out=j.stepSurface(i);
  f.warnings+=out.encounter.warnings+out.encounter.patrolWarnings;f.pulses+=out.encounter.pulses+out.encounter.dronePulses+out.encounter.wheelPulses;f.hits+=out.encounter.hits;f.kills+=out.encounter.kills;f.shots+=out.fire.fired;
  f.low=std::min(f.low,j.surface().shield().value);f.health=std::min(f.health,j.surface().vital().health);
  if(out.recovering){f.rescued=true;break;}
  if(shoot&&f.kills)break;
 }
 return f;
}
static size_t index277(const Map277&m,const std::string&id){auto i=std::find(m.data->ids.begin(),m.data->ids.end(),id);if(i==m.data->ids.end())throw std::runtime_error("277 destino ausente en la carta");return size_t(i-m.data->ids.begin());}
static const Panel277::Button*button277(const Panel277&p,Panel277::Kind k){for(const auto&b:p.buttons)if(b.kind==k)return &b;return nullptr;}
static Panel277 panel277(C88&c,const Map277&m,const std::string&body={}){return Panel277::project(c,1,true,true,false,0,960,540,false,false,0,1,{},body,{},{},false,m);}

int main(){fs::path root;try{
 root=fs::temp_directory_path()/("travel277-"+std::to_string(getpid()));fs::remove_all(root);fs::create_directories(root);
 auto system=catalog::makeSystem(SYSTEM277);
 auto raw=surface::FreshOrigin{SYSTEM277,{}}.native();{auto s=surface::State::open(raw);s.inventory.add(18,7);s.inventory.favorite(0);s.cargoHold.add(2,11);raw=s.save(true,1);}
 auto j=J88::openInitialSurface(raw);ascend277(*j);const std::string home=j->orbit()->body;
 ck(home=="P1"&&system.find("P0")->danger==2&&system.find("P2")->danger==1&&system.find("P3")->fortress.value_or(false),"277 sistema de referencia esperado");
 // ===== A: destinos
 {
  auto before=Ar88::encode(*j);int open=0,closed=0;
  for(const auto&b:system.bodies){
   if(b.id==home){ck(j->bodyTravelReason(b.id)=="different-natural-body","277 cuerpo actual");continue;}
   if(b.fortress.value_or(false)){ck(j->bodyTravelReason(b.id)=="fortress-orbit-not-integrated","277 la fortaleza sigue cerrada");bad([&]{j->beginTransit(b.id);});ck(Ar88::encode(*j)==before,"277 una fortaleza rehusada no muta la partida");++closed;}
   else{ck(j->bodyTravelReason(b.id).empty(),"277 el riesgo en suelo no cierra el viaje");++open;}
  }
  ck(closed==1&&open==int(system.bodies.size())-2,"277 solo la fortaleza queda fuera");
 }
 // ===== B: ficha de riesgo antes de viajar
 {
  using R=std::optional<std::vector<std::string>>;
  ck(Scope277::risk(*system.find("P1")).text=="Hostiles / Ninguno"&&Scope277::risk(*system.find("P1")).level==0,"277 riesgo 0 original");
  ck(Scope277::risk(*system.find("P0")).text=="Hostiles: alto / Cuevas y superficie"&&Scope277::risk(*system.find("P0")).level==2,"277 riesgo 2 original");
  const auto&meadow=*system.find("P2");
  ck(Scope277::risk(meadow).text=="Hostiles: cuevas / posible en claro","277 pradera sin visitar: solo posible");
  ck(Scope277::risk(meadow,R{{"D/pradera/205"}}).text=="Hostiles: alto / Cuevas y claro"&&Scope277::risk(meadow,R{{"D/pradera/205"}}).level==2,"277 pradera visitada con patrulla");
  ck(Scope277::risk(meadow,R{std::vector<std::string>{}}).text=="Hostiles: bajo / Solo cuevas","277 pradera visitada sin patrulla");
  auto dir=root/"panel";fs::create_directory(dir);expedition::JourneyRepository repo(dir.string());ck(repo.save(*j,"").durable,"277 guardado del panel");
  auto c=C88::resume(dir.string());c->neutralInterface();c->focus(true);Map277 map;ck(map.show(c->journey()),"277 carta orbital");
  map.select(index277(map,"P0"));auto p=panel277(*c,map);const auto*accept=button277(p,Panel277::Kind::OrbitAccept);
  ck(accept&&accept->enabled&&p.orbitRisk.level==2&&p.orbitRisk.text=="Hostiles: alto / Cuevas y superficie","277 VIAJAR habilitado con el riesgo a la vista");
  ck(p.orbitNotice=="Preparar viaje: confirmacion con cancelar predeterminado.","277 confirmacion con cancelar por defecto");
  auto confirm=panel277(*c,{},"P0");ck(confirm.modal=="natural-confirm"&&confirm.destinationSummary.find("Hostiles: alto / Cuevas y superficie")!=std::string::npos,"277 la confirmacion avisa del riesgo");
  map.select(index277(map,"P3"));p=panel277(*c,map);accept=button277(p,Panel277::Kind::OrbitAccept);ck(accept&&p.orbitOffer&&p.orbitOffer->kind==Panel277::Kind::DeferredDestination&&p.orbitNotice=="Fortaleza: no porteado / En construccion.","277 fortaleza: aviso propio, nunca oferta de viaje");
 }
 // ===== C: viaje, suelo y combate
 auto bag=j->evaStock().slots,hold=j->holdStock().slots;auto homeTiles=j->surface().world().tiles;
 travel277(j,"P0",true);
 ck(j->orbit()->body=="P0"&&j->evaStock().slots==bag&&j->holdStock().slots==hold&&j->visitedBody(home),"277 llega con su carga una sola vez y el origen queda aparcado");
 auto fresh=surface::State::open(surface::FreshOrigin{SYSTEM277,"P0"}.native());
 ck(!fresh.encounter.robots.empty()&&roster277(*j)==roster277(fresh)&&j->surface().encounter().enabled&&j->surface().encounter().patrolEnabled&&bool(j->surface().encounter().post)==bool(fresh.encounter.post),"277 patrullas propias del mundo, no del origen");
 land277(*j);same277(j,"277 EVA hostil canonica");
 {auto probe=Ar88::decode(Ar88::encode(*j));auto f=engage277(*probe,false,9000);ck(f.warnings>0&&f.pulses>0&&f.low<100,"277 la patrulla detecta, avisa y golpea el escudo");
  // ===== E: caer en suelo hostil usa el rescate real y conserva el mundo
  for(int n=0;n<9000&&!f.rescued;++n){auto g=engage277(*probe,false,200);f.rescued=g.rescued;}
  ck(f.rescued&&probe->surface().recovery().phase,"277 perder la vida abre el rescate");same277(probe,"277 rescate hostil canonico");
  for(int n=0;n<4000&&probe->surface().recovery().phase;++n)probe->stepSurface(input277(*probe));
  ck(!probe->surface().recovery().phase&&probe->surface().vital().health>0,"277 el rescate devuelve el traje con vida");same277(probe,"277 tras el rescate canonico");ascend277(*probe);ck(probe->orbit()->body=="P0","277 tras el rescate se puede despegar");}
 auto f=engage277(*j,true,12000);ck(f.shots>0&&f.hits>0&&f.kills>0,"277 la lanza destruye una patrulla");
 auto beaten=roster277(*j);ck(beaten!=roster277(fresh)&&beaten.find(":0:")!=std::string::npos,"277 baja registrada");same277(j,"277 combate canonico");ck(roster277(*j)==beaten,"277 la baja sobrevive a guardar y cargar");
 // ===== D: salir, volver
 ascend277(*j);beaten=roster277(*j);auto carried=j->evaStock().slots;
 travel277(j,home);ck(j->orbit()->body==home&&j->surface().world().tiles==homeTiles&&j->evaStock().slots==carried,"277 regreso al mundo de origen intacto");
 ck(j->patrolUnits("P0")&&j->patrolUnits("P0")->empty()&&!j->patrolUnits("P2"),"277 lectura de patrullas: visitado sin pradera / sin visitar");
 travel277(j,"P0");ck(roster277(*j)==beaten,"277 la patrulla destruida no reaparece");same277(j,"277 revisita canonica");
 // Pradera con patrulla registrada: la lectura cambia de posible a confirmada.
 travel277(j,"P2");auto unit=j->patrolUnits("P2");ck(unit&&unit->size()==1&&unit->front().find("/pradera/")!=std::string::npos,"277 pradera actual registrada");
 travel277(j,"P0");unit=j->patrolUnits("P2");ck(unit&&unit->size()==1&&Scope277::risk(*system.find("P2"),unit).text=="Hostiles: alto / Cuevas y claro","277 pradera aparcada registrada");
 // ===== F: S0 desde una orbita con riesgo y vuelta a la misma orbita
 j->beginTransit(system.yard->id);same277(j,"277 trayecto a S0 canonico");for(int n=0;n<8&&j->phase()==Phase277::Transit;++n)j->stepTransit(.25);
 ck(j->acceptArrival()&&j->phase()==Phase277::Station,"277 S0 desde orbita con riesgo");same277(j,"277 estacion canonica");
 {Adapter88 a{*j};capture(a);release(a);}ck(j->acceptDeparture()&&j->beginReturn(),"277 salida de S0");j->stepFlight(1);j->stepFlight(1);
 ck(j->orbit()&&j->orbit()->body=="P0"&&roster277(*j)==beaten,"277 vuelta a la orbita con riesgo sin reponer patrullas");
 land277(*j);{auto g=engage277(*j,false,9000);ck(g.warnings>0,"277 tras S0 las patrullas siguen activas");}same277(j,"277 suelo hostil tras S0 canonico");
 ascend277(*j);travel277(j,home);ck(j->orbit()->body==home&&j->surface().world().tiles==homeTiles,"277 propietario pagado regresa a casa");
 // Disco real: guardar y reanudar en orbita con riesgo.
 travel277(j,"P0");{auto dir=root/"disk";fs::create_directory(dir);expedition::JourneyRepository repo(dir.string());ck(repo.save(*j,"").durable,"277 guardado durable");auto scene=expedition::JourneyScene::resume(dir.string());ck(scene->controller().journey().orbit()->body=="P0"&&roster277(scene->controller().journey())==beaten,"277 reanudar en orbita con riesgo");}
 // ===== G: mundos galacticos con labio de gruta construido. El envoltorio v43 no
 // llegaba a las envolturas interiores (baliza/notas/Selene/habitat/creditos): el
 // mundo no se podia generar y el viaje se rehusaba. G3/P2 calma, G5/P2 riesgo 1.
 {
  auto atlas=galaxy::makeGalaxy(41);
  auto calm=surface::FreshOrigin{atlas.stars[3].seed,"P2",catalog::StellarOrigin{41,3},true,true}.native();auto s=surface::State::open(calm);
  ck(s.grotto&&s.grotto->lips.size()&&s.grotto->lips[0].built&&s.save(true,1)==calm,"277 pradera en calma con labio construido: genera y guarda canonica");
  auto g=J88::openInitialSurface(surface::FreshOrigin{atlas.stars[5].seed,{},catalog::StellarOrigin{41,5},true,true}.native());ascend277(*g);auto from=g->orbit()->body;ck(from=="P3","277 inicio galactico G5");
  travel277(g,"P2",true);ck(g->orbit()->body=="P2"&&!g->surface().encounter().robots.empty(),"277 pradera galactica con riesgo alcanzada");auto units=roster277(*g);
  travel277(g,from);travel277(g,"P2");ck(roster277(*g)==units,"277 revisita galactica conserva patrullas");same277(g,"277 revisita galactica canonica");
 }
 fs::remove_all(root);
 std::cout<<"TRAVEL277_CPU_PASS checks="<<checks<<" pointerBits="<<sizeof(void*)*8<<" HOSTILE_TRAVEL_FORTRESS_DEFERRED CONTROLLER_ONLY_NOT_APP_SDL_GL_OR_HARDWARE=1\n";return 0;
}catch(const std::exception&e){fs::remove_all(root);std::cerr<<"TRAVEL277_CPU_FAIL "<<e.what()<<'\n';return 1;}}

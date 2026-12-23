//223: CARTA ORBITAL LOCAL con VIAJAR deshabilitado mostraba siempre "EL VIAJE
// GUARDA ANTES DE PARTIR" y nunca el motivo real (falta EVA inicial / orbita
// hostil / etc.); la pantalla de LLEGADA exigia ESC > EXPERIMENTAL > "Aceptar
// llegada guardada". Este test fija: (A) el aviso muestra la causa accionable
// cuando VIAJAR esta deshabilitado y el aviso de guardado solo aparece con una
// oferta realmente habilitada y pendiente; (B) con la EVA inicial activa el
// viaje pacifico vuelve a poder prepararse desde la carta; (C) Enter/A/Espacio
// en LLEGADA acepta la llegada en la propia pantalla sin abrir el panel
// EXPERIMENTAL; (D) la aceptacion nunca se publica sin llegada confirmada en
// disco: si el transito llega sucio, Enter guarda y acepta (y solo tras un
// checkpoint confirmado).
#include "../src/core.hpp"
#include "../src/surface_new_game.hpp"
#include "../src/journey_scene.hpp"
#include "station88_support.hpp"
#include <unistd.h>
namespace fs=std::filesystem;
using Phase223=expedition::Journey::Phase;
using Panel223=expedition::JourneyPanel;
using Map223=expedition::JourneyOrbitMap;
using Scene223=expedition::JourneyScene;
static void ascend223(J88&j){
 for(int n=0;n<400&&!j.flight().ship().canBoard(j.surface().world(),j.surface().passenger());++n){auto v=j.surface();double dx=wrapDelta(v.passenger().x,ship::foot(v.world(),v.anchor()),v.world().width());surface::TickInput i;i.dt=.05;i.drive=dx<0?-1:1;j.stepSurface(i);}
 ck(j.surfaceContext(),"223 real EVA boards the actual ship");
 for(int n=0;n<600&&!j.flight().ship().seated();++n)j.stepFlight(.025);
 ck(j.primary(),"223 sealed cabin ignition");
 for(int n=0;n<2400&&!j.orbit();++n)j.stepFlight(.025,0,-1);
 ck(bool(j.orbit()),"223 fixture reaches the actual linked orbit");
}
// EVA inicial activa en el origen: board real, ignicion sellada, orbita ligada.
static std::unique_ptr<J88>orbital223(){
 auto raw=surface::FreshOrigin{12345,{}}.native();
 auto j=J88::openInitialSurface(raw);
 ascend223(*j);
 return j;
}
static std::string peaceful223(const J88&j){
 auto o=j.orbit();if(!o)throw std::runtime_error("223 fixture has no linked orbit");
 auto sys=catalog::originSystem(o->systemSeed,o->stellar);
 for(const auto&b:sys.bodies)if(!b.danger&&j.bodyTravelReason(b.id).empty())return b.id; //277 el riesgo ya no cierra: pedir calma explicitamente
 throw std::runtime_error("223 fixture has no reachable peaceful body");
}
static void arm223(Scene223&s){if(s.panel().releaseRequired){Scene223::Frame f;f.stamp=s.panel().stamp;f.dt=.02;s.tick(f);}ck(!s.panel().releaseRequired,"223 fixture release accepted");}
static Scene223::Outcome touch223(Scene223&s,bool enter){Scene223::Frame f;f.stamp=s.panel().stamp;f.dt=.02;f.keys.enter=enter;return s.tick(f);}
static Panel223 panel223(C88&c,const Map223&map){return Panel223::project(c,1,true,true,false,0,960,540,false,false,0,1,{},"",{},{},false,map);}
static const Panel223::Button*button223(const Panel223&p,Panel223::Kind kind){for(const auto&b:p.buttons)if(b.kind==kind)return &b;return nullptr;}
static size_t indexOf223(const Map223&map,const std::string&id){auto i=std::find(map.data->ids.begin(),map.data->ids.end(),id);if(i==map.data->ids.end())throw std::runtime_error("223 missing target id");return size_t(i-map.data->ids.begin());}
int main(){fs::path root;try{
 root=fs::temp_directory_path()/("travel223-"+std::to_string(getpid()));fs::remove_all(root);fs::create_directories(root);
 // ===== A: mundo recien llegado, EVA inicial AUN no activada en el — el caso reportado
 {
  auto j=orbital223();
  auto dir=root/"hostile";fs::create_directory(dir);expedition::JourneyRepository repo(dir.string());
  ck(repo.save(*j,"").durable,"223 hostile fixture durable save");
  auto c=C88::resume(dir.string());c->neutralInterface();c->focus(true);
  Map223 map;ck(map.show(c->journey()),"223 map opens from the actual physical orbit");
  auto o=*c->journey().orbit();auto sys=catalog::originSystem(o.systemSeed,o.stellar);
  //277 El riesgo en suelo ya no cierra VIAJAR (paridad 1.8.4); solo la fortaleza.
  std::string hostile,fortress;for(const auto&b:sys.bodies){if(b.fortress.value_or(false)){if(fortress.empty())fortress=b.id;}else if(b.danger&&hostile.empty())hostile=b.id;}
  ck(!hostile.empty()&&!fortress.empty(),"223 fixture system carries a hostile body and a fortress");
  map.select(indexOf223(map,hostile));
  auto p=panel223(*c,map);
  const auto*accept=button223(p,Panel223::Kind::OrbitAccept);
  ck(accept&&accept->enabled&&p.orbitNotice=="Preparar viaje: confirmacion con cancelar predeterminado.","223 hostile ground no longer closes the local route (277)");
  map.select(indexOf223(map,fortress));auto closed=panel223(*c,map);
  ck(closed.orbitOffer&&closed.orbitOffer->kind==Panel223::Kind::DeferredDestination&&closed.orbitNotice=="Fortaleza: no porteado / En construccion.","223 fortress keeps the real reason, not the save notice");
  map.select(indexOf223(map,map.data->origin));
  auto current=panel223(*c,map);
  ck(current.orbitNotice=="Cuerpo actual: cierra carta para maniobrar.","223 origin keeps the actual-body notice");
  if(sys.yard){map.select(indexOf223(map,sys.yard->id));auto yard=panel223(*c,map);const auto*yardAccept=button223(yard,Panel223::Kind::OrbitAccept);ck(yardAccept&&yardAccept->enabled,"223 current-system yard keeps its existing local route");}
 }
 // ===== travelReasonText: mapa completo de códigos usados por el propietario
 {
  ck(Panel223::travelReasonText("complete-surface")=="Completa la EVA inicial del mundo para viajar.","223 complete-surface text points at the real fix");
  ck(Panel223::travelReasonText("return-not-ready").size()>0,"223 return-not-ready text");
  ck(Panel223::travelReasonText("physical-linked-orbit").size()>0,"223 physical-linked-orbit text");
  ck(Panel223::travelReasonText("sealed-cabin").size()>0,"223 sealed-cabin text");
  ck(Panel223::travelReasonText("fortress-origin-not-integrated").find("fortaleza")!=std::string::npos,"223 fortress-origin text");
  ck(Panel223::travelReasonText("different-natural-body").size()>0,"223 different-body text");
  ck(Panel223::travelReasonText("fortress-orbit-not-integrated").find("Fortaleza")!=std::string::npos,"223 fortress-orbit text");
  ck(Panel223::travelReasonText("visited-world-limit").size()>0,"223 visited-world-limit text");
  ck(Panel223::travelReasonText("unlisted-reason")=="unlisted-reason","223 unknown reason passes through unmodified");
 }
 // ===== B: EVA inicial activa — VIAJAR habilitado, aviso de guardado solo cuando toca
 {
  auto j=orbital223();auto destination=peaceful223(*j);
  auto dir=root/"eva";fs::create_directory(dir);expedition::JourneyRepository repo(dir.string());ck(repo.save(*j,"").durable,"223 EVA fixture durable save");
  auto c=C88::resume(dir.string());c->neutralInterface();c->focus(true);
  Map223 map;ck(map.show(c->journey()),"223 map opens for the EVA-activated orbit");map.select(indexOf223(map,destination));
  auto p=panel223(*c,map);
  const auto*accept=button223(p,Panel223::Kind::OrbitAccept);
  ck(accept&&accept->enabled,"223 peaceful destination VIAJAR enabled after the EVA initial activation");
  ck(p.orbitNotice=="Preparar viaje: confirmacion con cancelar predeterminado.","223 enabled offer and clean checkpoint show the prepare notice");
  auto o=*c->journey().orbit();auto sys=catalog::originSystem(o.systemSeed,o.stellar);
  if(sys.yard){map.select(indexOf223(map,sys.yard->id));auto yard=panel223(*c,map);const auto*yardAccept=button223(yard,Panel223::Kind::OrbitAccept);ck(yardAccept&&yardAccept->enabled&&yard.orbitNotice=="Astillero S0: ruta local existente, requiere combustible.","223 station destination keeps its local-route notice");map.select(indexOf223(map,destination));}
  // A tick in the Flight phase marks the session dirty; VIAJAR stays enabled and the save notice is the truthful one.
  ck(c->frame({c->view().generation,.025,0,-1,false,false}).code==Code88::Applied&&c->view().dirty,"223 in-flight tick is dirty");
  auto d=panel223(*c,map);
  const auto*dirtyAccept=button223(d,Panel223::Kind::OrbitAccept);
  ck(dirtyAccept&&dirtyAccept->enabled&&d.orbitNotice=="El viaje guarda antes de partir.","223 dirty session keeps VIAJAR enabled and shows only the accurate save notice");
 }
 // ===== C: LLEGADA ya guardada — Enter/A acepta en la propia pantalla, sin panel
 for(bool yardStop:{false,true}){
  auto j=orbital223();auto o=*j->orbit();auto sys=catalog::originSystem(o.systemSeed,o.stellar);
  std::string destination;
  if(yardStop){if(!sys.yard)throw std::runtime_error("223 fixture has no yard");destination=sys.yard->id;}else destination=peaceful223(*j);
  j->beginTransit(destination);
  for(int n=0;n<400&&j->phase()==Phase223::Transit;++n)j->stepTransit(.25);
  ck(j->phase()==Phase223::Arrival,"223 fixture reaches the pending arrival");
  auto dir=root/(yardStop?"arrive-yard":"arrive-natural");fs::create_directory(dir);expedition::JourneyRepository repo(dir.string());ck(repo.save(*j,"").durable,"223 arrival fixture durable save");
  auto scene=Scene223::resume(dir.string());scene->focus(true);arm223(*scene);
  ck(scene->controller().journey().phase()==Phase223::Arrival&&!scene->panel().state.dirty,"223 resumed arrival is clean and pending");
  auto out=touch223(*scene,true);
  ck(out.kind==Scene223::Kind::Interface,"223 Enter produces an interface outcome");
  ck(scene->controller().journey().phase()==(yardStop?Phase223::Station:Phase223::Flight),yardStop?"223 Enter accepts the S0 arrival straight into the station":"223 Enter accepts the natural arrival straight into the destination orbit");
  if(yardStop)ck(scene->controller().journey().station().body()==destination,"223 S0 arrival lands in the same station it travelled to");
  else{auto orbit=scene->controller().journey().orbit();ck(orbit&&orbit->body==destination,"223 accepted natural arrival lands in the actual destination body orbit");}
  ck(!scene->panel().panelFocus&&!scene->panel().state.dirty,"223 panel stays closed and the accepted arrival is durable");
 }
 // ===== D: LLEGADA sucia tras transito en vivo — Enter guarda y acepta (sin panel)
 {
  auto j=orbital223();auto destination=peaceful223(*j);
  j->beginTransit(destination);auto dir=root/"dirty-arrival";fs::create_directory(dir);expedition::JourneyRepository repo(dir.string());ck(repo.save(*j,"").durable,"223 transit fixture durable save");
  auto scene=Scene223::resume(dir.string());scene->focus(true);arm223(*scene);
  for(int n=0;n<600&&scene->controller().journey().phase()==Phase223::Transit;++n)touch223(*scene,false);
  ck(scene->controller().journey().phase()==Phase223::Arrival,"223 transit completes through actual scene ticks");
  arm223(*scene); // the arrival fence demands one neutral release before Enter is legal again
  ck(scene->panel().state.dirty,"223 transit ticks stay dirty until a confirmed checkpoint");
  auto out=touch223(*scene,true);
  ck(out.kind==Scene223::Kind::Interface,"223 Enter in the dirty arrival produces an interface outcome");
  ck(scene->controller().journey().phase()==Phase223::Flight,"223 Enter saves and accepts the arrival (no panel round trip)");
  ck(!scene->panel().state.dirty,"223 accepted arrival is durable after Enter");
  auto restored=Scene223::resume(dir.string());
  auto orbit=restored->controller().journey().orbit();
  ck(restored->controller().journey().phase()==Phase223::Flight&&orbit&&orbit->body==destination,"223 accepted natural arrival survives disk resume");
 }
 fs::remove_all(root);
 std::cout<<"TRAVEL223_CPU_PASS checks="<<checks<<" pointerBits="<<sizeof(void*)*8<<" CONTROLLER_ONLY_NOT_APP_SDL_GL_OR_HARDWARE=1\n";return 0;
}catch(const std::exception&e){fs::remove_all(root);std::cerr<<"TRAVEL223_CPU_FAIL "<<e.what()<<'\n';return 1;}}

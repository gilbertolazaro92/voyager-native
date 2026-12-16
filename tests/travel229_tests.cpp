//229 Transit/LLEGADA: cancelar o aceptar AUTOGUARDA SIEMPRE (decisión del usuario tras la ronda-223),
//igual que el viaje de la ronda-221. Antes se exigía F5 y el botón devolvía NeedsCheckpoint.
//Fija la nueva semántica y los límites (durabilidad incierta ⇒ NeedsCheckpoint sin destruir nada).
#include "../src/journey_controller.hpp"
#include "station75_support.hpp"
#include <filesystem>
namespace fs=std::filesystem;
using Controller229=expedition::JourneyController;
using Archive229=expedition::JourneyArchive;
using Repo229=expedition::JourneyRepository;
using Code229=Controller229::Code;
using Action229=Controller229::Action;
using Phase229=expedition::Journey::Phase;
static std::string bytes229(const Controller229&c){return Archive229::encode(c.journey());}
static Controller229::Result frame229(Controller229&c,double dt=.025,double x=0,double y=0,bool a=false,bool b=false){return c.frame({c.view().generation,dt,x,y,a,b});}
static void arm229(Controller229&c){if(!c.view().armed)ck(frame229(c).code==Code229::InputFenced&&c.view().armed,"neutral frame arms without ticking");}
static Controller229::Command command229(const Controller229&c,Action229 action,const std::string&id=""){
 Controller229::Command out;out.action=action;out.generation=c.view().generation;out.serial=c.view().lastCommand+1;out.id=id;return out;
}
static Controller229::Result send229(Controller229&c,Action229 action,const std::string&id="",Controller229::Fault fault=Controller229::Fault::None){if(!c.view().blocked)arm229(c);return c.execute(command229(c,action,id),fault);}
static void advance229(Controller229&c,double duration,double x=0,double y=0,bool a=false,bool b=false){
 arm229(c);bool first=true;while(duration>1e-10){double dt=std::min(.25,duration);frame229(c,dt,x,y,first&&a,first&&b);duration-=dt;first=false;}
}
static std::unique_ptr<Controller229>toOrbit229(const fs::path&dir,const std::string&nativeBytes){
 auto c=Controller229::create(dir.string(),nativeBytes);
 arm229(*c);
 frame229(*c,.025,0,0,false,true);
 arm229(*c);
 advance229(*c,.025,0,0,false,true);
 for(int n=0;n<1000&&!c->journey().flight().ship().seated();++n)frame229(*c);
 ck(c->journey().flight().ship().seated(),"229 physical boarding completes");
 frame229(*c,.025,0,0,true,false);
 for(int n=0;n<2500&&!c->journey().flight().ship().canNavigate();++n)frame229(*c,.025,0,-1);
 ck(c->journey().flight().ship().canNavigate(),"229 controller reaches actual orbit");
 return c;
}
int main(){fs::path root;try{
 root=fs::temp_directory_path()/("travel229-"+std::to_string(getpid()));fs::remove_all(root);fs::create_directories(root);
 const auto nativeBytes=doorstep(native(25));
 // ===== Fixture 1: cancel sucio autoguarda; el fallo inyectado llega a la frontera, no al autoguardado
 {
  auto dir=root/"dirtycancel";fs::create_directory(dir);
  auto c=toOrbit229(dir,nativeBytes);Repo229 repo(dir.string());
  ck(c->view().dirty,"flight ticks are dirty before travel");
  auto begin=send229(*c,Action229::BeginTransit,catalog::makeSystem(c->journey().flight().orbit()->systemSeed).yard->id);
  ck(begin.published&&c->view().phase==Phase229::Transit&&!c->view().dirty,"229 departure one-shot as in 221");
  advance229(*c,.8);
  ck(c->view().dirty,"229 transit ticks are dirty");
  const auto pending=bytes229(*c),tokenBefore=repo.load().token;
  bad([&]{send229(*c,Action229::CancelTransit,"",Controller229::Fault::BeforeRename);});
  ck(c->view().blocked,"229 boundary failure after auto-save still blocks storage");
  ck(bytes229(*c)==pending,"229 local pending state is never consumed by the failed cancel");
  ck(repo.load().token!=tokenBefore,"229 dirty cancel auto-saved the pending ticks BEFORE the failed boundary");
  c->checkpoint();
  ck(!c->view().blocked&&!c->view().dirty,"229 checkpoint unblocks after auto-saved revision");
  auto clean=send229(*c,Action229::CancelTransit);
  ck(clean.published&&c->view().phase==Phase229::Flight,"229 clean cancel returns to flight");
 }
 // ===== Fixture 2: cancel sucio sin fallo — una sola acción
 {
  auto dir=root/"dirtycancel2";fs::create_directory(dir);
  auto c=toOrbit229(dir,nativeBytes);Repo229 repo(dir.string());
  auto begin=send229(*c,Action229::BeginTransit,catalog::makeSystem(c->journey().flight().orbit()->systemSeed).yard->id);
  ck(begin.published,"229 departure one-shot");
  advance229(*c,.8);
  const auto tokenBefore=repo.load().token;
  auto cancel=send229(*c,Action229::CancelTransit);
  ck(cancel.published&&c->view().phase==Phase229::Flight&&!c->view().dirty,"229 dirty cancel publishes without an explicit F5");
  ck(repo.load().token!=tokenBefore,"229 dirty cancel advanced the durable revision");
 }
 // ===== Fixture 3: llegada sucia autoguarda — la fase Estación se publica
 {
  auto dir=root/"dirtyarrival";fs::create_directory(dir);
  auto c=toOrbit229(dir,nativeBytes);Repo229 repo(dir.string());
  auto begin=send229(*c,Action229::BeginTransit,catalog::makeSystem(c->journey().flight().orbit()->systemSeed).yard->id);
  ck(begin.published,"229 departure one-shot");
  advance229(*c,1.8);
  ck(c->view().phase==Phase229::Arrival&&c->view().dirty,"229 pending arrival is dirty");
  const auto pending=bytes229(*c);
  auto accept=send229(*c,Action229::AcceptArrival);
  ck(accept.published&&c->view().phase==Phase229::Station&&!c->view().dirty,"229 dirty arrival publishes the station phase in one action");
  ck(bytes229(*c)!=pending,"229 arrival published a new revision (not the pending local bytes)");
 }
 // ===== Fixture 4: llegada sucia con fallo en la frontera — el autoguardado ya está en disco
 {
  auto dir=root/"dirtyarrival2";fs::create_directory(dir);
  auto c=toOrbit229(dir,nativeBytes);Repo229 repo(dir.string());
  auto begin=send229(*c,Action229::BeginTransit,catalog::makeSystem(c->journey().flight().orbit()->systemSeed).yard->id);
  ck(begin.published,"229 departure one-shot");
  advance229(*c,1.8);
  const auto pending=bytes229(*c),tokenBefore=repo.load().token;
  bad([&]{send229(*c,Action229::AcceptArrival,"",Controller229::Fault::BeforeRename);});
  ck(c->view().blocked,"229 boundary failure blocks after auto-save");
  ck(bytes229(*c)==pending,"229 live pending state is preserved on a failed arrival");
  ck(repo.load().token!=tokenBefore,"229 dirty arrival auto-saved before the failed boundary");
  c->checkpoint();
  auto accept=send229(*c,Action229::AcceptArrival);
  ck(accept.published&&c->view().phase==Phase229::Station,"229 clean arrival publishes after unblock");
 }
 // ===== Fixture 5: llegada limpia (sin cambios) — semántica intacta
 {
  auto dir=root/"cleanarrival";fs::create_directory(dir);
  auto c=toOrbit229(dir,nativeBytes);Repo229 repo(dir.string());
  auto begin=send229(*c,Action229::BeginTransit,catalog::makeSystem(c->journey().flight().orbit()->systemSeed).yard->id);
  ck(begin.published,"229 departure one-shot");
  advance229(*c,1.8);
  ck(c->view().dirty,"229 arrival became dirty again by the final ticks boundary");
  ck(c->checkpoint().published,"229 arrival checkpoint to a clean state");
  auto accept=send229(*c,Action229::AcceptArrival);
  ck(accept.published&&c->view().phase==Phase229::Station,"229 clean arrival publishes station");
 }
 fs::remove_all(root);
 std::cout<<"TRAVEL229_CPU_PASS checks="<<checks<<" pointerBits="<<sizeof(void*)*8<<" CONTROLLER_ONLY_NOT_APP_SDL_GL_OR_HARDWARE=1\n";
 return 0;
 }catch(const std::exception&e){fs::remove_all(root);std::cerr<<"TRAVEL229_CPU_FAIL "<<e.what()<<'\n';return 1;}
}

//221: viaje (BeginTransit) autoguarda ANTES de partir. Petición del usuario:
// el botón VIAJAR salía deshabilitado si había cambios sin guardar y obligaba
// a guardar a mano antes. Este test fija la nueva semántica, incluidos los límites.
#include "../src/journey_controller.hpp"
#include "station75_support.hpp"
#include <filesystem>
namespace fs=std::filesystem;
using Controller221=expedition::JourneyController;
using Archive221=expedition::JourneyArchive;
using Repo221=expedition::JourneyRepository;
using Code221=Controller221::Code;
using Action221=Controller221::Action;
using Phase221=expedition::Journey::Phase;
static std::string bytes221(const Controller221&c){return Archive221::encode(c.journey());}
static Controller221::Result frame221(Controller221&c,double dt=.025,double x=0,double y=0,bool a=false,bool b=false){return c.frame({c.view().generation,dt,x,y,a,b});}
static void arm221(Controller221&c){if(!c.view().armed)ck(frame221(c).code==Code221::InputFenced&&c.view().armed,"neutral frame arms without ticking");}
static Controller221::Command command221(const Controller221&c,Action221 action,const std::string&id=""){
 Controller221::Command out;out.action=action;out.generation=c.view().generation;out.serial=c.view().lastCommand+1;out.id=id;return out;
}
static Controller221::Result send221(Controller221&c,Action221 action,const std::string&id="",Controller221::Fault fault=Controller221::Fault::None){if(!c.view().blocked)arm221(c);return c.execute(command221(c,action,id),fault);}
static void advance221(Controller221&c,double duration,double x=0,double y=0,bool a=false,bool b=false){
 arm221(c);bool first=true;while(duration>1e-10){double dt=std::min(.25,duration);frame221(c,dt,x,y,first&&a,first&&b);duration-=dt;first=false;}
}
static std::unique_ptr<Controller221>toOrbit221(const fs::path&dir,const std::string&nativeBytes){
 auto c=Controller221::create(dir.string(),nativeBytes);
 arm221(*c);
 frame221(*c,.025,0,0,false,true); // held boarding input is fenced pre-neutral
 arm221(*c);
 advance221(*c,.025,0,0,false,true);
 for(int n=0;n<1000&&!c->journey().flight().ship().seated();++n)frame221(*c);
 ck(c->journey().flight().ship().seated(),"221 physical boarding completes");
 frame221(*c,.025,0,0,true,false);
 for(int n=0;n<2500&&!c->journey().flight().ship().canNavigate();++n)frame221(*c,.025,0,-1);
 ck(c->journey().flight().ship().canNavigate(),"221 controller reaches actual orbit");
 return c;
}
int main(){fs::path root;try{
 root=fs::temp_directory_path()/("travel221-"+std::to_string(getpid()));fs::remove_all(root);fs::create_directories(root);
 const auto nativeBytes=doorstep(native(25));
 std::string savedBytes,savedToken;
 // ===== Fixture 1: autoguardado antes de partir + recuperación tras fallo en la frontera
 {
  auto dir=root/"autosave";fs::create_directory(dir);
  auto c=toOrbit221(dir,nativeBytes);Repo221 repo(dir.string());
  ck(c->view().dirty,"flight ticks are dirty before travel");
  const auto pending=bytes221(*c);const auto diskBefore=repo.load().token;ck(pending!=diskBefore,"pending ticks are not on disk before travel");
  // Refusal path: invalid destination refuses WITHOUT publishing (no spurious save).
  auto badDir=root/"invalid";fs::create_directory(badDir);
  {
   auto c2=toOrbit221(badDir,nativeBytes);Repo221 repo2(badDir.string());
   const auto token2=repo2.load().token;const auto local2=bytes221(*c2);
   auto refused=send221(*c2,Action221::BeginTransit,"NOPE");
   ck(refused.code==Code221::Refused&&c2->view().dirty&&bytes221(*c2)==local2&&repo2.load().token==token2,"invalid destination refuses without saving or publishing anything");
  }
  // Boundary failure with dirty state: the auto-save still publishes pending ticks first.
  bad([&]{send221(*c,Action221::BeginTransit,catalog::makeSystem(c->journey().flight().orbit()->systemSeed).yard->id,Controller221::Fault::BeforeRename);});
  ck(c->view().blocked,"221 boundary failure after auto-save still blocks storage");
  ck(bytes221(*c)==pending,"221 local pending state is never consumed by a refused/blocked departure");
  ck(repo.load().token!=diskBefore,"221 auto-save published the pending ticks before the failed departure");
  c->checkpoint();
  ck(!c->view().dirty&&!c->view().blocked,"221 retry checkpoint confirms the auto-saved state");
  const auto orbital=bytes221(*c),token=repo.load().token;
  bad([&]{send221(*c,Action221::BeginTransit,catalog::makeSystem(c->journey().flight().orbit()->systemSeed).yard->id,Controller221::Fault::BeforeRename);});
  ck(c->view().blocked&&!c->view().dirty&&bytes221(*c)==orbital&&repo.load().token==token,"221 clean boundary failure leaves auto-saved revision intact");
  c->checkpoint();
  auto begin=send221(*c,Action221::BeginTransit,catalog::makeSystem(c->journey().flight().orbit()->systemSeed).yard->id);
  ck(begin.published&&c->view().phase==Phase221::Transit&&!c->view().dirty&&!c->view().armed,"221 departure publishes and clears the pending state");
  savedBytes=bytes221(*c);savedToken=repo.load().token;
 }
 // ===== Fixture 2: un solo salto basta; cancel/llegada siguen exigiendo checkpoint (fuera del alcance pedido)
 {
  auto dir=root/"oneshot";fs::create_directory(dir);
  auto c=toOrbit221(dir,nativeBytes);Repo221 repo(dir.string());
  const auto pending=bytes221(*c);
  auto begin=send221(*c,Action221::BeginTransit,catalog::makeSystem(c->journey().flight().orbit()->systemSeed).yard->id);
  ck(begin.published&&c->view().phase==Phase221::Transit&&!c->view().dirty,"221 one action auto-saves and departs");
  ck(repo.load().token!=pending,"221 published departure revision differs from pre-travel local bytes");
  advance221(*c,.8);
  ck(c->view().dirty,"221 transit ticks require checkpoint");
  ck(send221(*c,Action221::CancelTransit).code==Code221::NeedsCheckpoint,"221 cancel transit is NOT auto-saved (policy unchanged)");
  ck(c->checkpoint().published,"221 checkpoint before legal cancel");
  ck(send221(*c,Action221::CancelTransit).published&&c->view().phase==Phase221::Flight,"221 clean cancel returns to the actual pretrip frame");
  savedBytes=bytes221(*c);savedToken=repo.load().token;
  // Reach arrival: departure again then ride to pending arrival.
  auto begin2=send221(*c,Action221::BeginTransit,catalog::makeSystem(c->journey().flight().orbit()->systemSeed).yard->id);
  ck(begin2.published&&c->view().phase==Phase221::Transit,"221 second departure also one-shot");
  advance221(*c,1.7);
  ck(c->view().phase==Phase221::Arrival&&c->view().dirty,"221 pending arrival is unsaved");
  ck(send221(*c,Action221::AcceptArrival).code==Code221::NeedsCheckpoint,"221 pending arrival is NOT auto-saved (policy unchanged)");
  ck(c->checkpoint().published,"221 checkpoint before arrival");
  ck(send221(*c,Action221::AcceptArrival).published&&c->view().phase==Phase221::Station,"221 clean arrival publishes station phase");
 }
 // ===== Fixture 3: durabilidad incierta impide el salto y no destruye nada
 {
  auto dir=root/"uncertain";fs::create_directory(dir);
  auto c=toOrbit221(dir,nativeBytes);Repo221 repo(dir.string());
  const auto pending=bytes221(*c);const auto diskBefore=repo.load().token;
  auto begin=send221(*c,Action221::BeginTransit,catalog::makeSystem(c->journey().flight().orbit()->systemSeed).yard->id,Controller221::Fault::DirectorySync);
  // DirectorySync injection reaches the boundary save (auto-save uses Fault::None);
  // an Uncertain publication is either Saved (durable) or PublishedUncertain.
  ck(begin.published||begin.code==Code221::NeedsCheckpoint,"221 directory-sync fault yields only a confirmed or explicitly refused departure");
  if(!begin.published){ck(c->view().phase==Phase221::Flight,"221 refused travel stays put");ck(bytes221(*c)==pending,"221 refused travel preserves local bytes");ck(repo.load().token!=diskBefore,"221 auto-save published before boundary anyway");}
  else {ck(c->view().phase==Phase221::Transit,"221 uncertain-but-published departure proceeds");}
 }
 ck(!savedBytes.empty()&&!savedToken.empty(),"221 fixtures exercised");
 fs::remove_all(root);
 std::cout<<"TRAVEL221_CPU_PASS checks="<<checks<<" pointerBits="<<sizeof(void*)*8<<" CONTROLLER_ONLY_NOT_APP_SDL_GL_OR_HARDWARE=1\n";
 return 0;
 }catch(const std::exception&e){fs::remove_all(root);std::cerr<<"TRAVEL221_CPU_FAIL "<<e.what()<<'\n';return 1;}
}

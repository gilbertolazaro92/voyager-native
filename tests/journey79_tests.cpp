//079 PREPARED ONLY, NOT COMPILED/EXECUTED. Storage and input assertions are intentions.
#include "../src/journey_controller.hpp"
#include "station75_support.hpp"
#include <filesystem>
namespace fs=std::filesystem;
using Controller79=expedition::JourneyController;
using Input79=expedition::JourneyInput;
using Archive79=expedition::JourneyArchive;
using Repo79=expedition::JourneyRepository;
using Code79=Controller79::Code;
using Action79=Controller79::Action;
using Durability79=Controller79::Durability;
using Phase79=expedition::Journey::Phase;
static std::string bytes79(const Controller79&c){return Archive79::encode(c.journey());}
static Controller79::Result frame79(Controller79&c,double dt=.025,double x=0,double y=0,bool a=false,bool b=false){return c.frame({c.view().generation,dt,x,y,a,b});}
static void arm79(Controller79&c){if(!c.view().armed)ck(frame79(c).code==Code79::InputFenced&&c.view().armed,"neutral frame arms without ticking");}
static Controller79::Command command79(const Controller79&c,Action79 action,const std::string&id=""){
 Controller79::Command out;out.action=action;out.generation=c.view().generation;out.serial=c.view().lastCommand+1;out.id=id;return out;
}
static Controller79::Result send79(Controller79&c,Action79 action,const std::string&id="",Controller79::Fault fault=Controller79::Fault::None){if(!c.view().blocked)arm79(c);return c.execute(command79(c,action,id),fault);}
static void advance79(Controller79&c,double duration,double x=0,double y=0,bool a=false,bool b=false){
 arm79(c);bool first=true;while(duration>1e-10){double dt=std::min(.25,duration);frame79(c,dt,x,y,first&&a,first&&b);duration-=dt;first=false;}
}
struct Deck79 {
 Controller79&c;
 const yard::Session&session()const{return c.journey().station().session();}
 void close(){auto r=send79(c,Action79::ClosePanel);ck(r.code==Code79::Applied,"close actual station modal");}
 std::string step(double dt,double x,bool a,bool b){advance79(c,dt,x,0,a,b);return {};}
};
static void write79(const fs::path&p,const std::string&raw){std::ofstream out(p,std::ios::binary|std::ios::trunc);ck(bool(out),"test file");out<<raw;}
int main(){try{
 auto root=fs::path("qa")/("journey79-temp-"+std::to_string(getpid()));ck(!fs::exists(root),"fresh own test directory");fs::create_directories(root);
 int tours=0,faults=0;
 // Pure normalized-input boundary: no device APIs and no claim about physical SDL.
 {
  Input79 gate;auto generation=gate.generation();Input79 replacement;
  ck(replacement.sample({generation,.1,0,0}).kind==Input79::Kind::Stale,"replacement controller cannot reuse old process generation");
  ck(gate.sample({generation,.1,0,0,true,false}).kind==Input79::Kind::ReleaseRequired,"held startup key blocked");
  ck(gate.sample({generation,.1,0,0,false,false}).kind==Input79::Kind::Armed,"neutral arms");
  auto first=gate.sample({generation,.1,.4,0,true,true});ck(first.a&&first.b&&first.x==.4,"one edge each");
  auto held=gate.sample({generation,.1,.4,0,true,true});ck(!held.a&&!held.b,"held buttons never replay");
  ck(gate.command(generation,1)&&!gate.command(generation,1)&&!gate.command(generation,0),"serial dedup");
  gate.pause(true);auto paused=gate.generation();ck(gate.sample({paused,.1,0,0}).kind==Input79::Kind::Suspended,"paused input");
  gate.pause(false);ck(gate.sample({generation,.1,0,0}).kind==Input79::Kind::Stale,"queued old-generation input rejected");
  ck(!gate.command(gate.generation(),1),"command requires neutral after resume");
  for(double dt:{0.,-1.,1.01,std::numeric_limits<double>::quiet_NaN()})bad([&]{gate.sample({gate.generation(),dt,0,0});});
  bad([&]{gate.sample({gate.generation(),.1,2,0});});
 }
 for(int version=24;version<=29;++version){
  auto dir=root/std::to_string(version);fs::create_directory(dir);const auto nativeBytes=doorstep(native(version));
  bad([&]{Controller79::resume(dir.string());});
  auto c=Controller79::create(dir.string(),nativeBytes);Repo79 repo(dir.string());
  ck(!c->view().dirty&&!c->view().blocked&&c->view().durability==Durability79::Confirmed&&!c->view().armed,"new controller owns one confirmed record and fenced input");
  auto initial=bytes79(*c);bad([&]{Controller79::create(dir.string(),nativeBytes);});ck(bytes79(*c)==initial&&repo.load().token==initial,"create conflict cannot reset a saved journey");
  frame79(*c,.025,0,0,false,true);ck(bytes79(*c)==initial,"held boarding input before neutral ignored");arm79(*c);
  auto unavailable=send79(*c,Action79::BeginTransit,"S0");ck(unavailable.code==Code79::Refused&&!c->view().dirty&&!c->view().blocked,"invalid navigation is a refusal not a storage block");
  frame79(*c);auto unsaved=bytes79(*c);auto disk=repo.load().token;ck(c->view().dirty&&unsaved!=disk,"dirty state not silently advertised as saved");
  ck(c->recover().code==Code79::Refused&&bytes79(*c)==unsaved,"dirty reload needs explicit discard");
  for(auto point:{Controller79::Fault::BeforeTemp,Controller79::Fault::MidWrite,Controller79::Fault::AfterWrite,Controller79::Fault::AfterSync,Controller79::Fault::BeforeRename}){
   bad([&]{c->checkpoint(point);});ck(c->view().blocked&&c->view().dirty&&bytes79(*c)==unsaved&&repo.load().token==disk,"failed checkpoint preserves local state and previous disk revision");
   auto snapshot=bytes79(*c);frame79(*c,.1,1,0,true,true);ck(bytes79(*c)==snapshot,"blocked gameplay cannot progress");++faults;
  }
  auto saved=c->checkpoint();ck(saved.published&&saved.durable&&!c->view().dirty&&!c->view().blocked&&!c->view().armed,"retry checkpoints same pending state without repeating actions");
  arm79(*c);frame79(*c,.025,0,0,false,true);ck(c->journey().flight().ship().phase!="outside","actual boarding edge");
  auto boarding=bytes79(*c);auto queued=Input79::Frame{c->view().generation,.1,0,0,true,true};
  c->focus(false);auto unfocused=bytes79(*c);frame79(*c,.5,1,-1,true,true);ck(bytes79(*c)==unfocused,"focus loss freezes simulation");
  c->focus(true);ck(c->frame(queued).code==Code79::InputFenced&&bytes79(*c)==boarding,"old queued frame cannot cross focus boundary");
  frame79(*c,.1,0,0,false,true);ck(bytes79(*c)==boarding,"held context requires release after focus");
  arm79(*c);for(int n=0;n<1000&&!c->journey().flight().ship().seated();++n)frame79(*c);
  ck(c->journey().flight().ship().seated(),"physical boarding completes");
  frame79(*c,.025,0,0,true,false);
  for(int n=0;n<2500&&!c->journey().flight().ship().canNavigate();++n)frame79(*c,.025,0,-1);
  ck(c->journey().flight().ship().canNavigate(),"controller reaches actual orbit");
  c->pause(true);auto stopped=bytes79(*c);frame79(*c,.5,1,1,true,true);ck(bytes79(*c)==stopped,"pause does not simulate");c->pause(false);
  if(version==24){arm79(*c);ck(send79(*c,Action79::BeginTransit,"S0").code==Code79::Refused&&!c->view().blocked,"native24 never gets fictitious system context");c->checkpoint();++tours;continue;}
  auto system=catalog::makeSystem(c->journey().flight().orbit()->systemSeed);auto destination=system.yard->id;
  auto dirtyBefore79=bytes79(*c),diskBefore79=repo.load().token;ck(c->view().dirty&&dirtyBefore79!=diskBefore79,"flight ticks are unsaved before travel");
  bad([&]{send79(*c,Action79::BeginTransit,destination,Controller79::Fault::BeforeRename);});
  ck(c->view().blocked&&bytes79(*c)==dirtyBefore79,"boundary precommit failure cannot consume local pending state");
  ck(repo.load().token!=diskBefore79,"travel auto-saved the pending ticks before the failed departure");
  c->checkpoint();auto orbital=bytes79(*c);auto token=repo.load().token;
  bad([&]{send79(*c,Action79::BeginTransit,destination,Controller79::Fault::BeforeRename);});
  ck(c->view().blocked&&!c->view().dirty&&bytes79(*c)==orbital&&repo.load().token==token,"boundary precommit failure leaves previous clean phase intact");
  c->checkpoint();auto begin=send79(*c,Action79::BeginTransit,destination);
  ck(begin.published&&c->view().phase==Phase79::Transit&&!c->view().armed,"controller owns token after departure");
  advance79(*c,.8);ck(c->view().dirty,"transit ticks require checkpoint");c->checkpoint();
  auto travelling=bytes79(*c);
  bad([&]{send79(*c,Action79::CancelTransit,"",Controller79::Fault::BeforeRename);});
  ck(c->view().blocked&&bytes79(*c)==travelling,"cancel failure preserves transit");
  c->checkpoint();ck(send79(*c,Action79::CancelTransit).published&&bytes79(*c)==orbital,"cancel returns actual pretrip frame, no new Native seed");
  send79(*c,Action79::BeginTransit,destination);advance79(*c,.8);advance79(*c,.9);
  ck(c->view().phase==Phase79::Arrival&&c->view().dirty,"arrival frame fences subsequent gameplay");
  //229 (decisión del usuario): la aceptación AUTOGUARDA siempre antes de publicar la Estación; ya no exige F5.
  const auto dirtyBytes79=bytes79(*c),dirtyToken79=repo.load().token;
  bad([&]{send79(*c,Action79::AcceptArrival,"",Controller79::Fault::BeforeRename);});
  // con el autoguardado, el estado sucio queda a salvo en disco ANTES del fallo de la frontera
  ck(repo.load().token!=dirtyToken79,"dirty arrival auto-saved before the failed boundary");
  ck(bytes79(*c)==dirtyBytes79,"local pending arrival state is preserved on the failed boundary");
  c->checkpoint();auto pending=bytes79(*c);
  bad([&]{send79(*c,Action79::AcceptArrival,"",Controller79::Fault::BeforeRename);});
  ck(bytes79(*c)==pending&&c->view().blocked,"failed station publication remains arrived");
  c->checkpoint();auto arrived=send79(*c,Action79::AcceptArrival,"",version==29?Controller79::Fault::DirectorySync:Controller79::Fault::None);
  ck(arrived.published&&arrived.durable==(version!=29)&&c->view().phase==Phase79::Station&&c->journey().station().visitNumber()==1,"arrival replaces same record and advances controller token");
  if(version==29){ck(c->view().durability==Durability79::Uncertain,"directory fsync warning retained in view");auto current=bytes79(*c);auto confirmation=c->checkpoint();ck(confirmation.durable&&bytes79(*c)==current,"confirming durability never repeats arrival or earns resources");}
  Deck79 deck{*c};capture(deck);enter(deck,"A-01");
  ck(send79(*c,Action79::ExchangeOpen).code==Code79::Applied,"exchange page");
  auto recycle=command79(*c,Action79::Recycle,"scrap");auto sale=c->execute(recycle);ck(sale.amount==64,"real resources recycled once");
  auto afterSale=bytes79(*c);ck(c->execute(recycle).code==Code79::InputFenced&&bytes79(*c)==afterSale,"duplicate command cannot charge/reward again");
  ck(send79(*c,Action79::Recycle,"iron").amount==1,"second sale");
  ck(send79(*c,Action79::ExchangeClose).code==Code79::Applied&&send79(*c,Action79::VendKit).code==Code79::Applied,"actual kit purchase");
  auto earned=state(c->journey().station().session()),earnedTool=::tool(c->journey().station().session());
  bad([&]{c->checkpoint(Controller79::Fault::MidWrite);});
  ck(c->view().blocked&&state(c->journey().station().session())==earned&&!c->journey().station().session().yard().modal().empty(),"failed save retains earned resources and current live modal");
  ck(send79(*c,Action79::VendKit).code==Code79::Refused,"blocked controller refuses further purchase");
  c->checkpoint();ck(state(c->journey().station().session())==earned&&::tool(c->journey().station().session())==earnedTool,"retry saves same service result, no replay");
  auto oldGeneration=c->view().generation;
  ck(c->recover().code==Code79::Reloaded&&c->view().durability==Durability79::Unknown&&!c->view().armed,"clean reload installs a fully validated candidate, not a durability assertion");
  ck(c->view().generation!=oldGeneration&&c->journey().station().session().yard().modal().empty()&&state(c->journey().station().session())==earned,"reload revokes old input/modal but not inventory");
  enter(deck,"B-01");for(auto id:workshop::BRANCHES)ck(send79(*c,Action79::Upgrade,id).code==Code79::Applied,"upgrade routed through controller");
  ck(send79(*c,Action79::EnvironmentOpen).code==Code79::Applied,"environment page");for(auto id:workshop::CHANNELS)ck(send79(*c,Action79::Liner,id).code==Code79::Applied,"liner routed through controller");
  ck(send79(*c,Action79::EnvironmentClose).code==Code79::Applied,"back to modules");
  enter(deck,catalog::recyclerRoom(visit(deck).def()));auto milled=send79(*c,Action79::Mill);ck(milled.code==Code79::Applied&&milled.mill.error.empty()&&milled.mill.ore>=0,"mill result routed without raw JSON injection");
  enter(deck,"M-01");ck(send79(*c,Action79::BuyCore).code==Code79::Applied,"reactor purchase routed");release(deck);
  ck(send79(*c,Action79::AcceptDeparture).code==Code79::NeedsCheckpoint,"pending physical release is not silently autosaved");c->checkpoint();
  ck(send79(*c,Action79::AcceptDeparture).published&&c->journey().station().holding(),"controller persists first physical departure");
  auto held=bytes79(*c);arm79(*c);frame79(*c,.2,1,0,true,true);ck(bytes79(*c)==held&&!c->view().dirty,"held station does not tick a settled session");
  auto heldState=state(c->journey().station().session());ck(send79(*c,Action79::DockAgain).published&&c->journey().station().visitNumber()==2&&state(c->journey().station().session())==heldState,"same resources on repeated visit");
  ck(c->journey().station().retainedSurfaceHistory().retainedSurface()==nativeBytes,"no historical terrain/stock replacement");
  // Cooperating external writer advances the SAME record. Never refresh the token
  // behind an unsaved local state or overwrite the winner during retry.
  auto foreign=repo.load();arm79(*c);frame79(*c,.05);auto local=bytes79(*c);
  foreign.session->stepStation(.07,0,false,false);auto winner=repo.save(*foreign.session,foreign.token);
  bad([&]{c->checkpoint();});ck(c->view().blocked&&c->view().dirty&&bytes79(*c)==local&&repo.load().token==winner.token,"stale checkpoint preserves both local pending state and foreign winner");
  ck(c->recover().code==Code79::Refused,"conflict cannot implicitly discard local resources");
  auto path=dir/expedition::JourneyCodec::FILE_NAME;write79(path,"corrupt");
  bad([&]{c->recover(Controller79::Recovery::DiscardLocal);});ck(bytes79(*c)==local&&c->view().blocked,"failed explicit recovery still preserves valid live owner");
  write79(path,winner.token);auto recovered=c->recover(Controller79::Recovery::DiscardLocal);
  ck(recovered.code==Code79::Reloaded&&bytes79(*c)==winner.token&&!c->view().dirty&&!c->view().blocked&&!c->view().armed,"only explicit successful recovery discards old local state and replaces its token");
  auto resumed=Controller79::resume(dir.string());ck(bytes79(*resumed)==winner.token&&resumed->view().durability==Durability79::Unknown&&!resumed->view().armed,"restart uses current phase without Native fallback");
  ++tours;
 }
 // Creation errors never become an implicit new native session on resume.
 auto malformed=root/"malformed";fs::create_directory(malformed);auto malformedPath=malformed/expedition::JourneyCodec::FILE_NAME;
 write79(malformedPath,"not-a-journey");bad([&]{Controller79::resume(malformed.string());});bad([&]{Controller79::create(malformed.string(),doorstep(native(25)));});
 {std::ifstream in(malformedPath,std::ios::binary);std::string raw((std::istreambuf_iterator<char>(in)),{});ck(raw=="not-a-journey","corrupt existing save remains untouched");}
 int index=0;for(auto point:{Controller79::Fault::BeforeTemp,Controller79::Fault::MidWrite,Controller79::Fault::AfterWrite,Controller79::Fault::AfterSync,Controller79::Fault::BeforeRename}){
  auto dir=root/("create-failure-"+std::to_string(index++));fs::create_directory(dir);bad([&]{Controller79::create(dir.string(),doorstep(native(25)),point);});
  ck(!fs::exists(dir/expedition::JourneyCodec::FILE_NAME),"failed create has no published session");for(auto&e:fs::directory_iterator(dir))ck(e.path().extension()!=".tmp","failed create has no orphan temp");
 }
 auto uncertainDir=root/"uncertain-create";fs::create_directory(uncertainDir);auto uncertain=Controller79::create(uncertainDir.string(),doorstep(native(25)),Controller79::Fault::DirectorySync);
 ck(uncertain->view().durability==Durability79::Uncertain&&!uncertain->view().dirty&&!uncertain->view().blocked,"published uncertain creation returns a usable but warned controller");
 ck(uncertain->checkpoint().durable,"explicit checkpoint can confirm current record without re-creation");
 fs::remove_all(root);std::cout<<"JOURNEY79_CPU_PASS tours="<<tours<<" precommitFaults="<<faults<<" checks="<<checks<<" pointerBits="<<sizeof(void*)*8<<" CONTROLLER_ONLY_NOT_APP_OR_PHYSICAL_DEVICES=1\n";
}catch(const std::exception&e){std::cerr<<"JOURNEY79_FAIL "<<e.what()<<'\n';return 1;}}

//076 PREPARED ONLY. Not compiled, executed or used as a native oracle this round.
#include "../src/station_repository.hpp"
#include "station75_support.hpp"
#include <filesystem>
#include <sys/wait.h>
namespace fs=std::filesystem;
using Archive=expedition::StationArchive;
using Repo=expedition::StationRepository;
using Tx=expedition::StationTransaction;
using J=catalog::J;
static J&field76(J&j,const char*name){auto k=web::u16(name);auto p=std::find(j.keys.begin(),j.keys.end(),k);ck(p!=j.keys.end(),"mutation key");return j.values[size_t(p-j.keys.begin())];}
static std::string envelope(const J&j){auto body=web::stringify(j);return "VY-STATION-EXPEDITION-1\n"+std::to_string(body.size())+"\n"+std::to_string(::crc32(0,reinterpret_cast<const Bytef*>(body.data()),uInt(body.size())))+"\n"+body;}
static std::unique_ptr<Owner>initial(int version){
 auto f=Flight::open(doorstep(native(version)));ascend(*f);auto system=catalog::makeSystem(f->orbit()->systemSeed);
 auto t=Transit::depart(f,system.yard->id);t->step(.8);t->step(.9);
 {
  Arrival a{*t};capture(a);enter(a,"A-01");
  ck(t->yard().exchange(true)&&t->yard().recycle("scrap")==64&&t->yard().recycle("iron")==1,"earned initial credits");
  ck(t->yard().exchange(false)&&t->yard().vendKit().empty(),"kit purchase");enter(a,"B-01");
  for(auto id:workshop::BRANCHES)ck(t->yard().upgrade(id).empty(),"first upgrades");
  ck(t->yard().environment(true),"env page");for(auto id:workshop::CHANNELS)ck(t->yard().liner(id).empty(),"liner purchase");
  enter(a,catalog::recyclerRoom(visit(a).def()));ck(t->yard().mill(catalog::json(4)).error.empty(),"initial mill");
  enter(a,"M-01");ck(t->yard().buyCore().empty(),"core purchase");release(a);
 }
 return Owner::accept(t);
}
int main(){try{
 auto root=fs::path("qa")/("station76-temp-"+std::to_string(getpid()));ck(!fs::exists(root),"fresh test directory");fs::create_directories(root);
 int tours=0,roundtrips=0,corruptions=0,faults=0,concurrent=0;
 for(int version=25;version<=29;++version){
  auto owner=initial(version);ck(owner&&owner->holding(),"real owned station hold");
  const auto history=owner->retainedSurfaceHistory().retainedSurface();auto tiles=owner->retainedSurfaceHistory().world().tiles;
  auto trip=[&](){
   auto before=Archive::encode(*owner);auto next=Archive::decode(before);ck(Archive::encode(*next)==before,"joint canonical roundtrip");
   ck(next->retainedSurfaceHistory().retainedSurface()==history&&next->retainedSurfaceHistory().world().tiles==tiles,"all historical native bytes/excavations");
   ck(next->body()==owner->body()&&next->systemSeed()==owner->systemSeed()&&next->visitNumber()==owner->visitNumber(),"current station identity and counter");
   ck(state(next->session())==state(owner->session())&&::tool(next->session())==::tool(owner->session()),"only current session owns resource state");
   owner.swap(next);++roundtrips;
  };
  trip();auto dir=root/std::to_string(version);fs::create_directory(dir);Repo repo(dir.string());
  auto stored=repo.save(*owner);auto token=stored.token;
  auto before=Archive::encode(*owner);
  for(auto point:{Repo::Fault::BeforeTemp,Repo::Fault::MidWrite,Repo::Fault::AfterWrite,Repo::Fault::AfterSync,Repo::Fault::BeforeRename}){
   bad([&]{Tx::dockAgainInto(owner,repo,token,point);});ck(Archive::encode(*owner)==before&&repo.load().token==token,"redock precommit failure changes neither owner nor record");++faults;
  }
  bad([&]{Tx::dockAgainInto(owner,repo,"stale-token");});ck(Archive::encode(*owner)==before,"stale redock does not consume held resources");
  auto entered=Tx::dockAgainInto(owner,repo,token);ck(entered.published&&entered.durable&&!owner->holding(),"joint redock committed");token=entered.token;trip();
  auto early=Tx::acceptDepartureInto(owner,repo,token);ck(!early.published&&repo.load().token==token,"initial hold of new visit cannot skip departure");
  owner->step(.016,0,true,false);trip();owner->step(3.4,0,false,false);trip();
  owner->step(.016,0,false,true);trip();owner->step(1.55,0,false,false);trip();
  enter(*owner,"A-01");ck(!owner->session().yard().modal().empty(),"open real service modal");
  auto modal=Archive::encode(*owner);trip();ck(owner->session().yard().modal().empty()&&Archive::encode(*owner)==modal,"load revokes nonpersistent service authority");
  enter(*owner,"B-01");trip();release(*owner);trip();stored=repo.save(*owner,token);token=stored.token;
  before=Archive::encode(*owner);
  for(auto point:{Repo::Fault::BeforeTemp,Repo::Fault::MidWrite,Repo::Fault::AfterWrite,Repo::Fault::AfterSync,Repo::Fault::BeforeRename}){
   bad([&]{Tx::acceptDepartureInto(owner,repo,token,point);});ck(!owner->holding()&&Archive::encode(*owner)==before&&repo.load().token==token,"receiver remains pending on precommit failure");++faults;
  }
  bad([&]{Tx::acceptDepartureInto(owner,repo,"stale");});
  auto result=Tx::acceptDepartureInto(owner,repo,token,version==29?Repo::Fault::DirectorySync:Repo::Fault::None);
  ck(result.published&&result.durable==(version!=29)&&owner->holding(),"postrename uncertainty is still published in memory");
  if(version==29)ck(!result.warning.empty(),"durability warning");
  auto loaded=repo.load();ck(loaded.token==result.token&&loaded.session->holding(),"single record contains receiver and settled session together");
  owner.swap(loaded.session);ck(!Tx::acceptDepartureInto(owner,repo,result.token).published,"retry after reload is not a second acceptance");trip();
  auto valid=Archive::encode(*owner);auto j=Archive::payload(*owner);
  auto reject=[&](const J&badPayload){bad([&]{Archive::replace(owner,envelope(badPayload));});ck(Archive::encode(*owner)==valid,"failed replacement preserves complete owner");++corruptions;};
  for(const char*key:{"format","version","phase","systemSeed","body","visitNumber","historyRole","nativeSurface","frozenOrigin","session"}){
   auto broken=j;field76(broken,key)=J{};reject(broken);
  }
  for(const char*value:{"0","01","-1","18446744073709551616"}){auto broken=j;field76(broken,"visitNumber")=catalog::json(value);reject(broken);}
  {auto broken=j;field76(broken,"phase")=catalog::json("visit");reject(broken);}
  {auto broken=j;field76(broken,"systemSeed")=catalog::json(double(owner->systemSeed())+.5);reject(broken);}
  {auto broken=j;field76(broken,"body")=catalog::json("P0");reject(broken);}
  for(const char*key:{"inOrbit","emergency","mooredWreck"}){auto broken=j;auto&ship=field76(field76(broken,"frozenOrigin"),"ship");auto&flag=field76(ship,key);flag=catalog::json(!flag.boolean);reject(broken);}
  for(const char*key:{"x","y","w","h","fuel","facing"}){auto broken=j;auto&e=field76(field76(broken,"frozenOrigin"),"passenger");field76(e,key)=catalog::json(1e11);reject(broken);}
  {auto broken=j;catalog::put(broken,"unknown",catalog::json(1));reject(broken);}
  {auto broken=j;broken.keys.push_back(broken.keys[0]);broken.values.push_back(broken.values[0]);reject(broken);}
  bad([&]{Archive::replace(owner,valid+" ");});ck(Archive::encode(*owner)==valid,"trailing bytes rejected");
  bad([&]{Archive::replace(owner,valid.substr(0,valid.size()/2));});
  bad([&]{Archive::replace(owner,std::string(Archive::MAX_BYTES+1,'x'));});
  {auto max=j;field76(max,"visitNumber")=catalog::json("18446744073709551615");auto atLimit=Archive::decode(envelope(max));auto limit=Archive::encode(*atLimit);bad([&]{atLimit->dockAgain();});ck(Archive::encode(*atLimit)==limit,"visit uint64 overflow strong guarantee");}
  // Pending active departure from two writers: only one complete receiver wins.
  auto pending=Archive::decode(before);auto raceDir=dir/"race";fs::create_directory(raceDir);Repo race(raceDir.string());auto base=race.save(*pending);
  int children[2];for(int k=0;k<2;++k){pid_t pid=fork();ck(pid>=0,"fork");if(!pid){try{Repo child(raceDir.string());auto local=Archive::decode(base.token);auto out=Tx::acceptDepartureInto(local,child,base.token);_exit(out.published?0:3);}catch(...){_exit(2);}}children[k]=pid;}
  int winners=0,conflicts=0;for(int pid:children){int status=0;ck(waitpid(pid,&status,0)==pid&&WIFEXITED(status),"child exit");winners+=WEXITSTATUS(status)==0;conflicts+=WEXITSTATUS(status)==2;}
  ck(winners==1&&conflicts==1&&race.load().session->holding(),"single record winner without duplicated receiver");++concurrent;
  auto original=valid;auto extra=Archive::payload(*owner);field76(extra,"phase")=catalog::json("hold");ck(envelope(extra)==original,"phase and derived receipt canonical");
  ++tours;
 }
 fs::remove_all(root);
 std::cout<<"STATION76_CPU_PASS tours="<<tours<<" roundtrips="<<roundtrips<<" rejects="<<corruptions<<" faults="<<faults<<" concurrent="<<concurrent<<" checks="<<checks<<" pointerBits="<<sizeof(void*)*8<<" STATION_ONLY_NOT_APP_OR_FLIGHT_TRANSIT_SAVE=1\n";
}catch(const std::exception&e){std::cerr<<"STATION76_FAIL "<<e.what()<<'\n';return 1;}}

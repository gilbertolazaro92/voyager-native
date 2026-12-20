//077 PREPARED ONLY. No compilation or execution authorized this round.
#include "../src/station_repository.hpp"
#include "station75_support.hpp"
#include <filesystem>
#include <sys/wait.h>
namespace fs=std::filesystem;
using Archive77=expedition::StationArchive;
using Repo77=expedition::StationRepository;
using Tx77=expedition::StationTransaction;
static std::unique_ptr<Transit>trip77(int version,bool arrive=true){
 auto f=Flight::open(doorstep(native(version)));ascend(*f);
 auto system=catalog::makeSystem(f->orbit()->systemSeed);
 auto t=Transit::depart(f,system.yard->id);ck(!f&&t->travelling(),"physical transit owns source");
 if(arrive){t->step(.8);ck(t->step(.9)&&t->arrived(),"real local arrival");}
 return t;
}
static std::string session77(const Transit&t){return yard::SessionArchive::encode(t.yard());}
static void empty77(const fs::path&dir){
 ck(!fs::exists(dir/expedition::StationCodec::FILE_NAME),"no station record before publication");
 for(const auto&e:fs::directory_iterator(dir))ck(e.path().filename()==expedition::StationCodec::LOCK_NAME,"no temporary orphan after failure");
}
int main(){try{
 auto root=fs::path("qa")/("station77-temp-"+std::to_string(getpid()));ck(!fs::exists(root),"fresh isolated directory");fs::create_directories(root);
 int tours=0,faults=0,races=0;
 for(int version=25;version<=29;++version){
  auto dir=root/std::to_string(version);fs::create_directory(dir);Repo77 repo(dir.string());
  std::unique_ptr<Owner>live;std::unique_ptr<Transit>absent;
  ck(!Tx77::arriveInto(live,absent,repo).published&&!live&&!absent,"missing arrival rejected");empty77(dir);
  auto travelling=trip77(version,false);auto*travellingId=travelling.get();
  ck(!Tx77::arriveInto(live,travelling,repo).published&&travelling.get()==travellingId,"cannot snapshot a travelling first visit");
  travelling->step(.8,true);ck(travelling->elapsed()==0,"suspended trip cannot authorize station persistence");
  ck(!Tx77::arriveInto(live,travelling,repo).published,"suspended trip remains unavailable");
  std::unique_ptr<Flight>returned;ck(travelling->cancelInto(returned)&&returned,"prearrival cancellation");
  ck(!Tx77::arriveInto(live,travelling,repo).published&&returned,"cancelled transit cannot be adopted");empty77(dir);
  auto source=trip77(version);auto*sourceId=source.get();
  const auto rawSession=session77(*source),rawHistory=source->retainedOrigin().retainedSurface();
  const auto tiles=source->retainedOrigin().world().tiles;
  const double shipFuel=source->retainedOrigin().ship().fuel,jetFuel=source->retainedOrigin().passenger().fuel;
  ck(source->yard().yard().visit().stage=="hold","first arrival has not captured or earned services");
  for(auto point:{Repo77::Fault::BeforeTemp,Repo77::Fault::MidWrite,Repo77::Fault::AfterWrite,Repo77::Fault::AfterSync,Repo77::Fault::BeforeRename}){
   bad([&]{Tx77::arriveInto(live,source,repo,point);});
   ck(!live&&source.get()==sourceId&&session77(*source)==rawSession,"prepublication failure preserves source, session and target");
   ck(source->retainedOrigin().retainedSurface()==rawHistory&&source->retainedOrigin().world().tiles==tiles,"failure preserves all excavations");empty77(dir);++faults;
  }
  // Existing malformed files cannot be replaced, even with a real arrived source.
  {std::ofstream out(dir/expedition::StationCodec::FILE_NAME,std::ios::binary);out<<"foreign-or-corrupt";}
  bad([&]{Tx77::arriveInto(live,source,repo);});
  {std::ifstream in(dir/expedition::StationCodec::FILE_NAME,std::ios::binary);std::string old((std::istreambuf_iterator<char>(in)),{});ck(old=="foreign-or-corrupt","create-only never overwrites unknown record");}
  ck(!live&&source.get()==sourceId&&session77(*source)==rawSession,"create conflict retains arrived resources");fs::remove(dir/expedition::StationCodec::FILE_NAME);
  auto result=Tx77::arriveInto(live,source,repo,version==29?Repo77::Fault::DirectorySync:Repo77::Fault::None);
  ck(result.published&&result.durable==(version!=29)&&!source&&live&&!live->holding(),"first active visit published before any capture");
  ck(live->visitNumber()==1&&!live->session().settled(),"arrival is visit1, not a fabricated repeat visit");
  ck(yard::SessionArchive::encode(live->session())==rawSession,"first current session copied exactly, not reinitialized");
  ck(live->retainedSurfaceHistory().retainedSurface()==rawHistory&&live->retainedSurfaceHistory().world().tiles==tiles,"historical native and excavation bytes preserved");
  ck(live->retainedSurfaceHistory().ship().fuel==shipFuel&&live->retainedSurfaceHistory().passenger().fuel==jetFuel,"historical physical fuel preserved");
  ck(!Tx77::arriveInto(live,source,repo).published,"same arrival cannot be consumed twice");
  auto loaded=repo.load();ck(loaded.token==result.token&&Archive77::encode(*loaded.session)==Archive77::encode(*live),"restart immediately on arrival restores full station owner");
  live.swap(loaded.session);auto frozen=web::stringify(Archive77::payload(*live).get(u"frozenOrigin"));
  ck(!Tx77::acceptDepartureInto(live,repo,result.token).published,"first hold stage alone is not release authority");
  capture(*live);enter(*live,"A-01");ck(live->exchange(true),"first visit exchange");
  ck(live->recycle("scrap")==64&&live->recycle("iron")==1,"current inventory earns first credits");
  ck(live->exchange(false)&&live->vendKit().empty(),"first visit purchase");
  auto active=repo.save(*live,result.token);auto saved=repo.load();
  ck(state(saved.session->session())==state(live->session()),"earned resources survive first-visit save");
  ck(::tool(saved.session->session())==::tool(live->session()),"tool survives first-visit save");
  ck(saved.session->session().yard().modal().empty(),"load does not replay modal authority");
  live.swap(saved.session);release(*live);
  auto held=Tx77::acceptDepartureInto(live,repo,active.token);ck(held.published&&live->holding()&&live->visitNumber()==1,"first physical departure uses existing transaction");
  auto earned=state(live->session());auto redock=Tx77::dockAgainInto(live,repo,held.token);
  ck(redock.published&&!live->holding()&&live->visitNumber()==2&&state(live->session())==earned,"revisit starts only after real release with same resources");
  ck(web::stringify(Archive77::payload(*live).get(u"frozenOrigin"))==frozen,"services/revisit do not update historical flight");
  auto other=trip77(version);auto*otherId=other.get();auto occupied=Archive77::encode(*live);
  ck(!Tx77::arriveInto(live,other,repo).published&&other.get()==otherId&&Archive77::encode(*live)==occupied,"occupied target never consumes a second arrival");
  std::unique_ptr<Owner>emptyTarget;
  bad([&]{Tx77::arriveInto(emptyTarget,other,repo);});ck(!emptyTarget&&other.get()==otherId&&repo.load().token==redock.token,"existing valid station record cannot be overwritten by arrival");
  // Both children inherit the SAME real arrival before fork. Only one new record
  // can win; loser must still own its original transit. Not a global anti-rollback claim.
  auto raceDir=dir/"race";fs::create_directory(raceDir);int children[2];
  for(int k=0;k<2;++k){pid_t pid=fork();ck(pid>=0,"fork writers");if(!pid){
   Repo77 race(raceDir.string());std::unique_ptr<Owner>target;auto*id=other.get();auto before=session77(*other);
   try{auto out=Tx77::arriveInto(target,other,race);_exit(out.published&&target&&!other?0:4);}
   catch(const std::exception&){_exit(!target&&other.get()==id&&session77(*other)==before?2:5);}
  }children[k]=pid;}
  int won=0,lost=0;for(int pid:children){int status=0;ck(waitpid(pid,&status,0)==pid&&WIFEXITED(status),"writer exit");won+=WEXITSTATUS(status)==0;lost+=WEXITSTATUS(status)==2;}
  Repo77 race(raceDir.string());auto winner=race.load();ck(won==1&&lost==1&&!winner.session->holding()&&winner.session->visitNumber()==1,"single first-visit disk publication");++races;
  // Legacy075 has already consumed its departure: do not revive a settled session.
  Arrival adapter{*other};capture(adapter);release(adapter);auto consumed=other->yard().takeDeparture();ck(bool(consumed),"external legacy departure consumed");
  auto settledDir=dir/"settled";fs::create_directory(settledDir);Repo77 settled(settledDir.string());
  ck(!Tx77::arriveInto(emptyTarget,other,settled).published&&other&&!emptyTarget,"settled transit cannot be reimported");empty77(settledDir);
  // Migration of an already active074 visit also copies CURRENT resources.
  // This is not the preferred new caller order, but must not reload planet stock.
  auto late=trip77(version);Arrival lateAdapter{*late};capture(lateAdapter);enter(lateAdapter,"A-01");
  ck(late->yard().exchange(true)&&late->yard().recycle("scrap")==64,"legacy first visit earns before adoption");
  auto current=session77(*late),lateState=state(late->yard()),lateTool=::tool(late->yard());
  auto lateDir=dir/"late";fs::create_directory(lateDir);Repo77 lateRepo(lateDir.string());
  bad([&]{Tx77::arriveInto(emptyTarget,late,lateRepo,Repo77::Fault::BeforeRename);});
  ck(late&&!emptyTarget&&session77(*late)==current&&!late->yard().yard().modal().empty(),"failed late adoption preserves live modal and resources");
  auto adopted=Tx77::arriveInto(emptyTarget,late,lateRepo);
  ck(adopted.published&&!late&&emptyTarget&&!emptyTarget->holding()&&emptyTarget->visitNumber()==1,"active legacy first visit adoption is not redocking");
  ck(yard::SessionArchive::encode(emptyTarget->session())==current&&state(emptyTarget->session())==lateState&&::tool(emptyTarget->session())==lateTool,"current state/tool/origin preserved after legacy services");
  ck(emptyTarget->session().yard().modal().empty(),"successful adoption fences transient modal authority");
  ++tours;
 }
 fs::remove_all(root);
 std::cout<<"STATION77_CPU_PASS tours="<<tours<<" precommitFaults="<<faults<<" races="<<races<<" checks="<<checks<<" pointerBits="<<sizeof(void*)*8<<" FIRST_ARRIVAL_ONLY_NOT_TRANSIT_SAVE=1\n";
}catch(const std::exception&e){std::cerr<<"STATION77_FAIL "<<e.what()<<'\n';return 1;}}

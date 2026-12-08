//078 PREPARED ONLY: no compiler, native execution, IO/fork test or sanitizer run.
#include "../src/journey_repository.hpp"
#include "station75_support.hpp"
#include <filesystem>
#include <functional>
#include <sys/wait.h>
using Journey78=expedition::Journey;
using Archive78=expedition::JourneyArchive;
using Repo78=expedition::JourneyRepository;
using Tx78=expedition::JourneyTransaction;
using Phase78=Journey78::Phase;
namespace fs=std::filesystem;
struct Deck78 {
 std::unique_ptr<Journey78>&owner;
 const yard::Session&session()const{return owner->station().session();}
 void close(){owner->close();}
 std::string step(double dt,double move,bool a,bool b){return owner->stepStation(dt,move,a,b);}
};
static catalog::J&field78(catalog::J&j,const char*name){auto k=web::u16(name);auto p=std::find(j.keys.begin(),j.keys.end(),k);ck(p!=j.keys.end(),"mutation field");return j.values[size_t(p-j.keys.begin())];}
static std::string envelope78(const catalog::J&j){auto b=web::stringify(j);return "VY-JOURNEY-1\n"+std::to_string(b.size())+"\n"+std::to_string(::crc32(0,reinterpret_cast<const Bytef*>(b.data()),uInt(b.size())))+"\n"+b;}
static int roundtrips78=0;
static void trip78(std::unique_ptr<Journey78>&j){
 auto bytes=Archive78::encode(*j);auto next=Archive78::decode(bytes);ck(Archive78::encode(*next)==bytes,"all branches canonical exact roundtrip");j.swap(next);++roundtrips78;
}
static void until78(std::unique_ptr<Journey78>&j,const std::function<bool()>&done,double y=0){
 for(int n=0;n<6000&&!done();++n){auto phase=j->flight().ship().phase;j->stepFlight(.025,0,y);if(phase!=j->flight().ship().phase||n%173==0)trip78(j);}
 ck(done(),"physical phase reached");
}
int main(){try{
 auto root=fs::path("qa")/("journey78-temp-"+std::to_string(getpid()));ck(!fs::exists(root),"fresh isolated test directory");fs::create_directories(root);
 int tours=0,faults=0,races=0,rejects=0;
 for(int version=24;version<=29;++version){
  const auto raw=doorstep(native(version));auto j=Journey78::open(raw);auto tiles=j->flight().world().tiles;trip78(j);
  ck(j->context(),"physical boarding");trip78(j);until78(j,[&]{return j->flight().ship().seated();});
  ck(j->primary(),"physical ignition");trip78(j);until78(j,[&]{return j->flight().ship().canNavigate();},-1);
  auto orbital=Archive78::encode(*j);auto continuous=Archive78::decode(orbital);
  for(int n=0;n<12;++n){j->stepFlight(.025,.4,-.2);continuous->stepFlight(.025,.4,-.2);}
  ck(Archive78::encode(*j)==Archive78::encode(*continuous),"postload flight continuation exact");
  ck(j->primary(),"assisted braking");trip78(j);until78(j,[&]{return j->flight().ship().seated();});
  ck(j->context(),"ground exit after physical landing");trip78(j);until78(j,[&]{return j->flight().ship().free();});
  ck(j->flight().retainedSurface()==raw&&j->flight().world().tiles==tiles,"flight/landing does not reanchor historical native/excavations");
  j->resetFlight();trip78(j);ck(j->flight().ship().phase=="outside","reset uses original native frame after load");
  Journey78::Phase expected=Phase78::Flight;ck(j->phase()==expected,"exclusive flight phase");
  Archive78::replace(j,orbital);
  if(version==24){auto before=Archive78::encode(*j);bad([&]{j->beginTransit("S0");});ck(Archive78::encode(*j)==before&&!j->flight().orbit(),"native24 retains flight but cannot fabricate a linked destination");++tours;continue;}
  auto system=catalog::makeSystem(j->flight().orbit()->systemSeed);const auto destination=system.yard->id;
  auto dir=root/std::to_string(version);fs::create_directory(dir);Repo78 repo(dir.string());auto stored=repo.save(*j);auto token=stored.token;
  auto failure=[&](auto operation){auto before=Archive78::encode(*j);auto disk=repo.load().token;
   for(auto point:{Repo78::Fault::BeforeTemp,Repo78::Fault::MidWrite,Repo78::Fault::AfterWrite,Repo78::Fault::AfterSync,Repo78::Fault::BeforeRename}){
    bad([&]{operation(point);});ck(Archive78::encode(*j)==before&&repo.load().token==disk,"precommit failure preserves single owner and previous phase on disk");
    for(auto&e:fs::directory_iterator(dir))ck(e.path().extension()!=".tmp","no orphan staging file");++faults;
   }
  };
  failure([&](auto f){Tx78::beginTransitInto(j,repo,token,destination,f);});
  stored=Tx78::beginTransitInto(j,repo,token,destination);token=stored.token;ck(stored.published&&j->phase()==Phase78::Transit,"same record replaces physical flight by transit");trip78(j);
  ck(!Tx78::stepTransitInto(j,repo,token,.5,true).published&&repo.load().token==token,"suspended transition does not advance or publish");
  stored=Tx78::stepTransitInto(j,repo,token,.8);token=stored.token;ck(j->transit().elapsed()==.8,"elapsed transit resumes");
  failure([&](auto f){Tx78::cancelTransitInto(j,repo,token,f);});
  auto cancelled=Tx78::cancelTransitInto(j,repo,token);token=cancelled.token;ck(j->phase()==Phase78::Flight&&Archive78::encode(*j)==orbital,"cancel restores exact pretrip physical frame/resources");
  stored=Tx78::beginTransitInto(j,repo,token,destination);token=stored.token;
  stored=Tx78::stepTransitInto(j,repo,token,.8);token=stored.token;
  failure([&](auto f){Tx78::stepTransitInto(j,repo,token,.9,false,f);});
  stored=Tx78::stepTransitInto(j,repo,token,.9);token=stored.token;ck(j->phase()==Phase78::Arrival,"pending arrived state is also persistable");trip78(j);
  ck(!Tx78::cancelTransitInto(j,repo,token).published,"cannot cancel after real arrival");
  failure([&](auto f){Tx78::arriveInto(j,repo,token,f);});
  auto pending=Archive78::encode(*j);
  bad([&]{Tx78::arriveInto(j,repo,"stale");});ck(Archive78::encode(*j)==pending&&repo.load().token==token,"stale arrival token cannot duplicate delivery");
  stored=Tx78::arriveInto(j,repo,token,version==29?Repo78::Fault::DirectorySync:Repo78::Fault::None);token=stored.token;
  ck(stored.published&&stored.durable==(version!=29)&&j->phase()==Phase78::Station&&!j->station().holding()&&j->station().visitNumber()==1,"one file replaces pending trip by first active station visit");
  auto reload=repo.load();j.swap(reload.session);ck(reload.token==token&&j->phase()==Phase78::Station,"restart selects published station, no old transit file");
  auto stationBytes=Archive78::encode(*j);bad([&]{j->resetFlight();});bad([&]{j->context();});bad([&]{j->beginTransit(destination);});ck(Archive78::encode(*j)==stationBytes,"no mutable historic-flight escape after station adoption");
  Deck78 deck{j};capture(deck);enter(deck,"A-01");ck(j->exchange(true)&&j->recycle("scrap")==64&&j->recycle("iron")==1,"real first-visit service resources");ck(j->exchange(false)&&j->vendKit().empty(),"purchase");
  stored=repo.save(*j,token);token=stored.token;reload=repo.load();j.swap(reload.session);release(deck);
  stored=Tx78::acceptDepartureInto(j,repo,token);token=stored.token;ck(j->station().holding(),"physical departure enters held state inside same record");auto earned=state(j->station().session());
  stored=Tx78::dockAgainInto(j,repo,token);token=stored.token;ck(j->station().visitNumber()==2&&state(j->station().session())==earned,"repeat visit cannot reload native stock");trip78(j);
  ck(j->station().retainedSurfaceHistory().retainedSurface()==raw&&j->station().retainedSurfaceHistory().world().tiles==tiles,"excavations retained across all phases");
  // Competing replacement of THE SAME pending-journey token. One wins.
  auto raceDir=dir/"race";fs::create_directory(raceDir);Repo78 race(raceDir.string());auto initial=Archive78::decode(pending);auto base=race.save(*initial);int children[2];
  for(int k=0;k<2;++k){int pid=fork();ck(pid>=0,"fork");if(!pid){try{Repo78 child(raceDir.string());auto local=Archive78::decode(pending);auto result=Tx78::arriveInto(local,child,base.token);_exit(result.published?0:3);}catch(...){_exit(2);}}children[k]=pid;}
  int won=0,lost=0;for(int pid:children){int status=0;ck(waitpid(pid,&status,0)==pid&&WIFEXITED(status),"writer exit");won+=WEXITSTATUS(status)==0;lost+=WEXITSTATUS(status)==2;}
  ck(won==1&&lost==1&&race.load().session->phase()==Phase78::Station,"one disk phase, one cooperating arrival winner");++races;
  auto valid=Archive78::encode(*j);auto reject=[&](catalog::J payload){bad([&]{Archive78::replace(j,envelope78(payload));});ck(Archive78::encode(*j)==valid,"corruption never partially replaces owner");++rejects;};
  for(const char*key:{"format","version","phase","state"}){auto p=Archive78::payload(*j);field78(p,key)=catalog::J{};reject(p);}
  {auto p=Archive78::payload(*j);field78(p,"phase")=catalog::json("flight");reject(p);}
  auto sourcePayload=Archive78::payload(*Archive78::decode(orbital));
  for(const char*key:{"nativeSurface","frame"}){auto p=sourcePayload;field78(field78(p,"state"),key)=catalog::J{};reject(p);}
  for(const char*key:{"phase","x","fuel","inOrbit","gear","altitude","spaceBlend"}){auto p=sourcePayload;auto&ship=field78(field78(field78(p,"state"),"frame"),"ship");field78(ship,key)=catalog::J{};reject(p);}
  for(const char*key:{"facing","w","phase","vx","evaScale"}){auto p=sourcePayload;auto&e=field78(field78(field78(p,"state"),"frame"),"passenger");field78(e,key)=catalog::json(1e11);reject(p);}
  auto transitPayload=Archive78::payload(*Archive78::decode(pending));
  for(double elapsed:{-1.,.5,2.7,1e12}){auto p=transitPayload;field78(field78(p,"state"),"elapsed")=catalog::json(elapsed);reject(p);}
  {auto p=transitPayload;field78(field78(p,"state"),"destination")=catalog::json("P0");reject(p);}
  {auto p=sourcePayload;catalog::put(p,"extra",catalog::json(1));reject(p);}
  bad([&]{Archive78::replace(j,valid+" ");});bad([&]{Archive78::replace(j,valid.substr(0,valid.size()/2));});bad([&]{Archive78::replace(j,std::string(Archive78::MAX_BYTES+1,'x'));});ck(Archive78::encode(*j)==valid,"envelope/size failure preserves complete live journey");
  ++tours;
 }
 fs::remove_all(root);std::cout<<"JOURNEY78_CPU_PASS tours="<<tours<<" roundtrips="<<roundtrips78<<" precommitFaults="<<faults<<" races="<<races<<" corruptions="<<rejects<<" checks="<<checks<<" pointerBits="<<sizeof(void*)*8<<" SUPPORTED_CHAIN_ONLY_NOT_APP_OR_STATION_RETURN=1\n";
}catch(const std::exception&e){std::cerr<<"JOURNEY78_FAIL "<<e.what()<<'\n';return 1;}}

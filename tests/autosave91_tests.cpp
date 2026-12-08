#include "../src/journey_autosave.hpp"
#include "../src/journey_scene.hpp"
#include "station75_support.hpp"
#include <filesystem>
#include <unistd.h>
namespace fs=std::filesystem;
using Scene91=expedition::JourneyScene;
using C91=expedition::JourneyController;
using Ar91=expedition::JourneyArchive;
using Auto91=expedition::JourneyAutosave;
static std::string read91(const fs::path&p){std::ifstream f(p,std::ios::binary);ck(bool(f),"91 read fixture");return {std::istreambuf_iterator<char>(f),{}};}
static void put91(const fs::path&p,const std::string&s){std::ofstream f(p,std::ios::binary);f<<s;ck(bool(f),"91 write fixture");}
static void tick91(Scene91&s){Scene91::Frame f;f.stamp=s.panel().stamp;f.dt=.025;s.tick(f);}
static void dirty91(Scene91&s){s.focus(true);s.pause(false);tick91(s);tick91(s);ck(s.controller().view().dirty,"91 real tick dirties same owner");}
static Scene91::Outcome activate91(Scene91&s,expedition::JourneyPanel::Kind k){
 tick91(s);auto p=s.panel();for(size_t i=0;i<p.buttons.size();++i)if(p.buttons[i].kind==k){ck(p.buttons[i].enabled,"91 manual button enabled");return s.activate(p.stamp,i);}throw std::runtime_error("91 missing button");
}
static void policy91(){
 Auto91 a;Auto91::Sample s;s.dt=1;s.neutral=true;s.dirty=false;
 for(int n=0;n<120;++n)ck(!a.due(s),"91 clean never writes");s.dirty=true;
 for(int n=0;n<29;++n)ck(!a.due(s),"91 no early periodic save");ck(a.due(s)&&a.inhibited(),"91 periodic due and latch before IO");
 for(int n=0;n<100;++n)ck(!a.due(s),"91 no retry storm after attempt");
 a.confirmed();s.neutral=false;for(int n=0;n<60;++n)ck(!a.due(s),"91 held controls defer save");s.neutral=true;s.dt=.25;ck(!a.due(s)&&a.due(s),"91 continuous halfsecond neutral required");
 a.confirmed();s.dt=1;s.neutral=false;s.suspendEdge=true;s.focused=false;ck(a.due(s),"91 focus loss saves without neutral wait");
 for(auto reason:{0,1,2}){a.confirmed();s.blocked=reason==0;s.confirming=reason==1;s.closing=reason==2;ck(!a.due(s),"91 blocked/discard/close prevent automatic IO");}s.blocked=s.confirming=s.closing=false;
 a.confirmed();s.suspendEdge=false;s.paused=true;s.focused=true;s.neutral=true;for(int n=0;n<70;++n)ck(!a.due(s),"91 pause level alone does not repeat IO");s.suspendEdge=true;ck(a.due(s),"91 pause edge eligible");
 a.confirmed();s.suspendEdge=false;s.paused=false;for(double dt:{0.,-1.,1.001,std::numeric_limits<double>::quiet_NaN()}){s.dt=dt;bad([&]{a.due(s);});}
 a.confirmed();s.dt=1;s.dirty=false;s.suspendEdge=true;ck(!a.due(s),"91 clean suspend not written");
 a.confirmed();s.suspendEdge=false;s.dirty=true;s.neutral=false;for(int n=0;n<30;++n)a.due(s);s.dt=.25;s.neutral=true;ck(!a.due(s),"91 idle begins");s.neutral=false;ck(!a.due(s),"91 activity resets idle");s.neutral=true;ck(!a.due(s)&&a.due(s),"91 only consecutive idle counts");
}
static void io91(const fs::path&root,const std::string&raw,bool focused=false){
 auto dir=root/"store";ck(fs::create_directory(dir),"91 unique store");auto file=dir/"journey.vyjourney";put91(file,raw);auto s=Scene91::resume(dir.string());
 auto no=s->automaticCheckpoint();ck(!no.result.published&&read91(file)==raw,"91 clean load does not auto confirm durability");
 dirty91(*s);auto expected=Ar91::encode(s->controller().journey());auto stale=s->panel().stamp;s->pause(true);
 auto saved=s->automaticCheckpoint();ck(saved.result.durable&&saved.result.published&&!s->controller().view().dirty,"91 auto checkpoint allowed while paused");ck(read91(file)==expected&&Ar91::encode(s->controller().journey())==expected,"91 save never mutates world/current resources");ck(s->activate(stale,0).kind==Scene91::Kind::Rejected,"91 queued ticket invalid after autosave");
 for(auto f:{C91::Fault::BeforeTemp,C91::Fault::MidWrite,C91::Fault::AfterWrite,C91::Fault::AfterSync,C91::Fault::BeforeRename}){
  if(focused&&f!=C91::Fault::MidWrite&&f!=C91::Fault::BeforeRename)continue;
  dirty91(*s);auto current=Ar91::encode(s->controller().journey());auto before=read91(file);s->focus(false);
  auto failed=s->automaticCheckpoint(f);ck(failed.kind==Scene91::Kind::Failure&&s->controller().view().blocked&&s->controller().view().dirty,"91 IO failure freezes writer, keeps dirty");
  ck(read91(file)==before&&Ar91::encode(s->controller().journey())==current,"91 failed auto preserves complete disk and live owner");auto generation=s->controller().view().generation;
  ck(!s->automaticCheckpoint().result.published&&s->controller().view().generation==generation,"91 blocked writer not retried automatically");
  s->focus(true);auto retry=activate91(*s,expedition::JourneyPanel::Kind::Checkpoint);ck(retry.result.durable,"91 explicit F5 path recovers writer");
  for(auto&p:fs::directory_iterator(dir))ck(p.path().filename().string().rfind(".journey-",0)!=0,"91 own temp files cleaned after failure");
 }
 dirty91(*s);auto current=Ar91::encode(s->controller().journey());auto uncertain=s->automaticCheckpoint(C91::Fault::DirectorySync);
 ck(uncertain.result.published&&!uncertain.result.durable&&!s->controller().view().blocked&&s->controller().view().durability==C91::Durability::Uncertain,"91 postsync honest uncertainty");
 ck(read91(file)==current&&Ar91::encode(s->controller().journey())==current,"91 uncertain auto keeps newly published entire state");
 auto retry=activate91(*s,expedition::JourneyPanel::Kind::Checkpoint);ck(retry.result.durable,"91 explicit confirmation after uncertain auto");
 auto old=Scene91::resume(dir.string());
 expedition::JourneyRepository writer(dir.string());auto revision=writer.load();
 auto other=expedition::Journey::open(native(29));auto otherBytes=Ar91::encode(*other);
 ck(otherBytes!=read91(file),"91 other writer genuinely changes bytes");writer.save(*other,revision.token);
 auto newer=read91(file);dirty91(*old);
 ck(old->automaticCheckpoint().kind==Scene91::Kind::Failure&&old->controller().view().blocked&&read91(file)==newer,"91 autosave exact revision cannot overwrite another writer");
 // Corrupt replacement is never turned into an implicit reset/reload/overwrite.
 auto safe=Ar91::encode(s->controller().journey());dirty91(*s);auto live=Ar91::encode(s->controller().journey());put91(file,"corrupt");
 ck(s->automaticCheckpoint().kind==Scene91::Kind::Failure&&read91(file)=="corrupt"&&Ar91::encode(s->controller().journey())==live,"91 corrupt disk preserves valid live owner");
 put91(file,safe); // fixture restoration only, never production recovery
 // A discard dialog is not an opportunity for the automatic writer to commit.
 auto dialog=Scene91::resume(dir.string());dirty91(*dialog);activate91(*dialog,expedition::JourneyPanel::Kind::AskDiscard);ck(dialog->panel().confirming,"91 real discard dialog");auto before=read91(file);auto gen=dialog->controller().view().generation;
 ck(!dialog->automaticCheckpoint().result.published&&read91(file)==before&&dialog->controller().view().generation==gen,"91 automatic save cannot override explicit discard decision");
 fs::remove_all(dir);
}
int main(int argc,char**argv){try{
 const bool focused=argc==2&&std::string(argv[1])=="--focused-io";
 policy91();auto root=fs::absolute(fs::path("qa/autosave91-cpu-"+std::to_string(getpid())));ck(fs::create_directory(root),"91 unique test root");
 if(!focused)io91(root,Ar91::encode(*expedition::Journey::open(doorstep(native(29)))));
 // Existing retained real090 return snapshot; no regeneration of historical corpus.
 io91(root,read91("qa/sanitizers-i68690-timeout-state.vyjourney"),focused);
 fs::remove_all(root);std::cout<<"AUTOSAVE91_CPU_PASS checks="<<checks<<" pointerBits="<<sizeof(void*)*8<<'\n';return 0;
}catch(const std::exception&e){std::cerr<<e.what()<<'\n';return 1;}}

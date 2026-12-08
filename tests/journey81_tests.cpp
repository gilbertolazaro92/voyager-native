//081 Regression for issues found while validating the previously uncompiled scene.
#include "../src/journey_scene.hpp"
#include "station75_support.hpp"
#include <filesystem>
namespace fs=std::filesystem;
using Scene81=expedition::JourneyScene;
using Panel81=expedition::JourneyPanel;
using Controller81=expedition::JourneyController;
static std::string bytes81(const Scene81&s){return expedition::JourneyArchive::encode(s.controller().journey());}
static Scene81::Outcome tick81(Scene81&s,bool context=false){Scene81::Frame f;f.stamp=s.panel().stamp;f.dt=.05;f.keys.context=context;return s.tick(f);}
static void neutral81(Scene81&s){if(s.panel().releaseRequired)tick81(s);}
static size_t index81(const Panel81&p,Panel81::Kind kind){for(size_t i=0;i<p.buttons.size();++i)if(p.buttons[i].kind==kind)return i;throw std::runtime_error("missing test action");}
static Scene81::Outcome action81(Scene81&s,Panel81::Kind kind){neutral81(s);auto p=s.panel();auto i=index81(p,kind);ck(p.buttons[i].enabled,"regression action enabled");return s.activate(p.stamp,i);}
static void write81(const fs::path&p,const std::string&bytes){std::ofstream f(p,std::ios::binary|std::ios::trunc);ck(bool(f),"open own test file");f<<bytes;ck(bool(f),"write own test file");}
int main(){try{
 auto root=fs::path("qa")/("journey81-temp-"+std::to_string(getpid()));ck(!fs::exists(root),"fresh own test directory");fs::create_directories(root);
 int tours=0;
 for(int version=24;version<=29;++version){
  auto dir=root/std::to_string(version);fs::create_directory(dir);auto s=Scene81::create(dir.string(),doorstep(native(version)));
  auto start=bytes81(*s);neutral81(*s);ck(bytes81(*s)==start&&!s->controller().view().dirty,"startup neutral never simulates");
  // Repeated host notifications are legitimate. Even when079 does not need a
  // state change, local release MUST revoke079 armed input before the neutral.
  for(int repeat=0;repeat<3;++repeat){
   s->focus(true);auto generation=s->controller().view().generation;ck(!s->controller().view().armed,"same-focus host event revokes controller as well as local input");
   tick81(*s,true);ck(bytes81(*s)==start&&s->panel().releaseRequired,"held input stays blocked after repeated focus event");neutral81(*s);
   ck(bytes81(*s)==start&&!s->controller().view().dirty&&s->controller().view().generation==generation,"same-focus neutral arms without simulating");
   s->pause(false);ck(!s->controller().view().armed,"same-unpaused event also revokes controller input");neutral81(*s);
   ck(bytes81(*s)==start&&!s->controller().view().dirty,"same-unpaused neutral never advances world");
  }
  // Public activate() is another host input path, not permission to bypass
  // capture merely because an invalid/disabled row did not execute an action.
  tick81(*s);auto local=bytes81(*s);auto p=s->panel();auto reload=index81(p,Panel81::Kind::Reload);ck(!p.buttons[reload].enabled,"dirty reload disabled");
  ck(s->activate(p.stamp,reload).kind==Scene81::Kind::Rejected&&s->panel().releaseRequired,"external disabled activation revokes pending world input");
  tick81(*s,true);ck(bytes81(*s)==local,"external disabled click cannot fall through to context");neutral81(*s);
  p=s->panel();ck(s->activate(p.stamp,p.buttons.size()+5).kind==Scene81::Kind::Rejected&&s->panel().releaseRequired,"out-of-range activation consumes revision and fences");neutral81(*s);ck(bytes81(*s)==local,"invalid-row neutral does not tick");
  auto disk=expedition::JourneyRepository(dir.string()).load().token;
  action81(*s,Panel81::Kind::AskDiscard);ck(s->panel().confirming&&s->panel().selected==1,"new dialog defaults to cancel");
  auto path=dir/expedition::JourneyCodec::FILE_NAME;write81(path,"corrupt");
  auto fail=action81(*s,Panel81::Kind::ConfirmDiscard);ck(fail.kind==Scene81::Kind::Failure&&s->controller().view().blocked,"recover reports corrupt record without replacing owner");
  ck(!s->panel().confirming&&bytes81(*s)==local&&s->panel().releaseRequired,"failed discard decision is one-shot, closed and fenced");
  neutral81(*s);p=s->panel();ck(std::none_of(p.buttons.begin(),p.buttons.end(),[](auto&b){return b.kind==Panel81::Kind::ConfirmDiscard;}),"failed load does not leave a destructive retry pre-authorized");
  write81(path,disk);action81(*s,Panel81::Kind::AskDiscard);ck(s->panel().selected==1,"retry requires fresh safe-default dialog");
  action81(*s,Panel81::Kind::CancelDiscard);ck(bytes81(*s)==local&&s->controller().view().blocked,"cancelling retains local resources and storage block");
  action81(*s,Panel81::Kind::AskDiscard);auto success=action81(*s,Panel81::Kind::ConfirmDiscard);
  ck(success.result.code==Controller81::Code::Reloaded&&bytes81(*s)==disk&&!s->controller().view().dirty&&!s->controller().view().blocked,"new explicit decision restores validated record only");
  neutral81(*s);s->resize(1024,768);auto current=bytes81(*s);neutral81(*s);ck(bytes81(*s)==current&&!s->controller().view().dirty,"resize neutral remains non-simulating");++tours;
 }
 fs::remove_all(root);std::cout<<"JOURNEY81_CPU_PASS tours="<<tours<<" checks="<<checks<<" pointerBits="<<sizeof(void*)*8<<" HOST_EVENT_AND_RECOVERY_REGRESSION=1\n";
}catch(const std::exception&e){std::cerr<<"JOURNEY81_FAIL "<<e.what()<<'\n';return 1;}}

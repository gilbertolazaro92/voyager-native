#include "../src/presentation_preferences.hpp"
#include "../src/settings_ui.hpp"
#include "../src/startup_state.hpp"
#include <iostream>
using namespace vy;using namespace vy::startup;
static int checks192=0;
static void ck192(bool ok,const char*m){++checks192;if(!ok)throw std::runtime_error(m);}
int main(int argc,char**argv){try{
 ck192(argc==3,"scratch and oracle required");auto dir=std::filesystem::path(argv[1]);ck192(std::filesystem::create_directory(dir),"fresh scratch");auto path=dir/"presentation.txt";
 PresentationPreferences p;ck192(!p.reducedTitle,"default animated");p.reducedTitle=true;p.load(path);ck192(!p.reducedTitle&&!std::filesystem::exists(path),"missing preference resets default, no write");
 for(auto sample:std::vector<std::pair<std::string,bool>>{{"reduced_title 1\n",true},{"reduced_title 0\n",false},{"reduced_title yes\n",false},{"reduced_title 1 garbage\n",false},{"reduced_title\n",false},{"future 1\nreduced_title 1\n",true},{"",false}}){atomicWrite(path,sample.first);p.load(path);ck192(p.reducedTitle==sample.second,"strict load tolerant of unknown keys");}
 for(bool v:{true,false,true}){p.reducedTitle=v;p.save(path);PresentationPreferences q;q.load(path);ck192(q.reducedTitle==v,"atomic roundtrip");}
 std::filesystem::create_directory(dir/"blocked");bool failed=false;try{p.save(dir/"blocked");}catch(const std::exception&){failed=true;}ck192(failed&&p.reducedTitle,"failed IO preserves session effect");for(auto&e:std::filesystem::directory_iterator(dir))ck192(e.path().string().find(".tmp.")==std::string::npos,"no dangling temp");
 SettingsUI ui;ui.page=SettingsPage::Graphics;ui.focus=7;ui.move(1);ck192(ui.focus==9,"retained resolution order");ui.move(1);ck192(ui.focus==8,"retained FPS order");ui.move(1);ck192(ui.focus==10,"new toggle tab reachable");ui.move(1);ck192(ui.focus==0,"wrap to back");ui.move(-1);ck192(ui.focus==10,"reverse tab reachable");
 auto cs=ui.controls();for(auto a:cs){ck192(a.box.x>=0&&a.box.y>=0&&a.box.x+a.box.w<=480&&a.box.y+a.box.h<=245,"control inside shell");for(auto b:cs)if(a.id!=b.id)ck192(a.box.x+a.box.w<=b.box.x||b.box.x+b.box.w<=a.box.x||a.box.y+a.box.h<=b.box.y||b.box.y+b.box.h<=a.box.y,"nonoverlapping targets");}
 for(bool es:{true,false}){Config cfg;auto a=ui.render(cfg,false,es,false).r.data,b=ui.render(cfg,false,es,true).r.data;ck192(a!=b,"actual chosen state visible");auto r=ui.control(10).box;bool diff=false;for(int y=0;y<270;++y)for(int x=0;x<480;++x){auto k=(y*480+x)*4;bool equal=std::equal(a.begin()+k,a.begin()+k+4,b.begin()+k);if(r.contains(x,y))diff|=!equal;else if(!equal)throw std::runtime_error("toggle modifies unrelated settings pixels");}ck192(diff,"toggle-only paint");}
 std::ifstream oracle(argv[2]);ck192(bool(oracle),"fresh JS oracle");double t,u;int phase,ac;std::string card;int rows=0;while(oracle>>t>>phase>>u>>ac>>card){auto s=signalAt(t);ck192(s.phase==phase&&std::abs(s.u-u)<1e-12&&s.ac==bool(ac),"original1750 editorial state");ck192(card==(s.ac?"shipOpen":"shipIdle"),"reduced card uses editorial identity, no deploy/glitch");++rows;}ck192(rows==12929,"complete original oracle rows");
 std::cout<<"PRESENTATION192_CPU_PASS checks="<<checks192<<" oracle_rows="<<rows<<" bits="<<sizeof(void*)*8<<'\n';return 0;
 }catch(const std::exception&e){std::cerr<<"PRESENTATION192_CPU_FAIL "<<e.what()<<'\n';return 1;}}

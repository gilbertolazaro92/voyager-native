#define main policy212_regression_entry
#include "render212_tests.cpp"
#undef main
#include "settings_ui.hpp"
using namespace vy::startup;
int main(int argc,char**argv){if(policy212_regression_entry(argc,argv))return 1;try{
 ClassicPresentation p;ck(p.settings.percent==100&&!p.settings.adaptive&&p.percent()==100,"215 defaults native/OFF");p.drawMs=1;p.presented(1,60,true);ck(!p.adaptive.samples()&&p.drawMs<0,"215 OFF feedback no learning and transient cost cleared");p.settings.adaptive=true;p.changed();ck(p.retry&&p.percent()==100,"215 preference change resets policy and requests retry");
 for(int i=0;i<120;++i){p.drawMs=100;p.presented(0,60,true);}ck(p.percent()==75,"215 wrapper consumes actual explicit feedback");auto samples=p.adaptive.samples();for(int i=0;i<200;++i){p.drawMs=100;p.presented(0,60,false);}ck(p.percent()==75&&p.adaptive.samples()==samples,"215 ineligible modal/focus/QA feedback cannot learn");p.presented(0,60,true);ck(p.adaptive.samples()==samples,"215 no repeated stale sample");
 SettingsUI ui;Config cfg;ui.page=SettingsPage::Graphics;ck(ui.controls().size()==13,"215 appended render access keeps all214controls");ui.focus=7;for(int id:{9,8,10,11,12,0}){ui.move(1);ck(ui.focus==id,"215 original keyboard order preserved with one append");}auto link=ui.control(12).box;ck(link.x==326&&link.y==209&&link.w==132&&link.h==12,"215 new access in unused gap");ui.page=SettingsPage::Rendering;ck(ui.controls().size()==5,"215 rendering interactive controls only, status noninteractive");
 for(auto a:ui.controls())for(auto b:ui.controls())if(a.id!=b.id)ck(a.box.x+a.box.w<=b.box.x||b.box.x+b.box.w<=a.box.x||a.box.y+a.box.h<=b.box.y||b.box.y+b.box.h<=a.box.y,"215 no overlapping controls");
 ui.focus=1;ui.move(-1);ck(ui.focus==0,"215 back keyboard reachable");ck(!ui.back()&&ui.page==SettingsPage::Graphics&&ui.focus==12,"215 back returns exact access");
 for(bool es:{false,true}){ui.page=SettingsPage::Rendering;for(int percent:{50,100,400}){p.settings.percent=percent;auto canvas=ui.render(cfg,false,es,false,nullptr,&p);ck(canvas.r.w==480&&canvas.r.h==270,"215 bounded bilingual settings");}for(int mode=0;mode<6;++mode)ck(std::string(ClassicPresentation::status(expedition::JourneyRenderInfo::Mode(mode),es)).size()>0,"215 all statuses translated");}
 p.settings.percent=200;heap212::deny=true;p.changed();for(int i=0;i<1000;++i){p.drawMs=90;p.presented(2,60,i%5!=0);}heap212::deny=false;ck(heap212::attempts==0,"215 wrapper transitions zeroheap");std::cout<<"CLASSIC215_CPU_PASS checks="<<checks<<" bits="<<sizeof(void*)*8<<'\n';return 0;
 }catch(const std::exception&e){heap212::deny=false;std::cerr<<"CLASSIC215_CPU_FAIL "<<e.what()<<'\n';return 1;}}

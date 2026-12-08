#include "../src/build_identity.hpp"
#define VY126_NO_MAIN
#include "navigation126_tests.cpp"

static bool overlaps127(const Panel126::Rect&a,const Panel126::Rect&b){return a.x<b.x+b.w&&b.x<a.x+a.w&&a.y<b.y+b.h&&b.y<a.y+a.h;}
static void layers127(){
 Panel126 panel;panel.modal="natural-confirm";panel.destinationSummary="P0L0 / luna / scorched / hot / 121 C / Sin atmosfera";panel.recoverySummary="CARGAS SELLADAS: 0";panel.recoveryDetail="SIN CARGAS PENDIENTES";
 auto plan=panel.paint();size_t title=plan.size(),survey=plan.size();
 for(size_t i=0;i<plan.size();++i){if(plan[i].text==panel.destinationSummary)survey=i;if(plan[i].text=="DESTINO / FICHA ORBITAL 1.7.37")title=i;}
 ck(title<survey&&survey<plan.size(),"127 orbital title and full atmosphere survey both painted");
 for(size_t i=0;i<plan.size();++i){
  ck(plan[i].text!=panel.recoverySummary&&plan[i].text!=panel.recoveryDetail,"127 recovery HUD cannot draw over the natural confirmation survey");
  if(plan[i].kind==Panel126::Paint::Kind::Fill){if(i>title)ck(!overlaps127(plan[title].rect,plan[i].rect),"127 later fill cannot obscure orbital heading");if(i>survey)ck(!overlaps127(plan[survey].rect,plan[i].rect),"127 later fill cannot obscure atmosphere line");}
 }
 panel.modal.clear();auto ordinary=panel.paint();bool summary=false,detail=false;for(const auto&p:ordinary){summary|=p.text==panel.recoverySummary;detail|=p.text==panel.recoveryDetail;}
 ck(summary&&detail,"127 recovery HUD is retained outside natural confirmation");
}
int main(int argc,char**argv){try{layers127();ck(std::string(build::base)=="1.7.37"&&std::string(build::version)=="0.127.0","127 identity remains explicitly partial137");ck(argc==2,"127 isolated scratch required");fs::path root=fs::absolute(argv[1]);ck(fs::create_directory(root),"127 exclusive test parent");oracle126();scene126(root/"initial",false);scene126(root/"paid",true);std::cout<<"NAVIGATION127_CPU_PASS checks="<<checks<<" NO_SURVEY_OCCLUSION=1\n";return 0;}catch(const std::exception&e){std::cerr<<"NAVIGATION127_CPU_FAIL "<<e.what()<<'\n';return 1;}}

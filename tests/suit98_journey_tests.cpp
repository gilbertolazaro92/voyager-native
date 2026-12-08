#include "suit98_current_support.hpp"
int main(){try{
 auto j=returnedSuit98();auto before=Ar88::encode(*j);auto history=j->returning().trajectory().retainedSurface();auto cap=j->capabilities();
 auto original=parsePrototype(history);ck(original.meta.combat->shield.value<=100&&original.fuel<=100,"98 old Native remains base history, not current maxima");
 ck(j->returning().capabilities().maxJet()==120&&cap.maxHealth()==120&&cap.shots()==10,"98 actual ReturnFlight reads current paid suit not oldNative");
 for(int i=0;i<100;++i){auto c=j->capabilities();ck(c.levels()==cap.levels(),"98 stable derived readback");}ck(Ar88::encode(*j)==before,"98 capability inspection cannot mutate owner/archive/resources");
 auto re=Ar88::decode(before);ck(Ar88::encode(*re)==before&&re->capabilities().levels()==cap.levels(),"98 existing Journey2 exact archive carries paid profile derivation");
 ck(j->returning().resources().state().work.credits==2&&j->returning().resources().tool()->cap()==10,"98 no upgrade rebate or charger fallback on return");
 auto root=fs::absolute(fs::path("qa/suit98-current-"+std::to_string(getpid())));fs::create_directory(root);put88(root/"journey.vyjourney",before);auto c=C88::resume(root.string());auto bytes=Ar88::encode(c->journey());
 auto p=expedition::JourneyPanel::project(*c,1,true,false,false,0,960,540);ck(p.capabilities.levels()==cap.levels(),"98 actual panel uses current profile dispatch");bool jet=false,hp=false;for(auto&q:p.paint()){jet=jet||q.text.find("Jet "+std::to_string(int(p.jetFuel))+"/120")!=std::string::npos;hp=hp||q.text.find("/ Shield "+std::to_string(int(*p.shield))+"/120")!=std::string::npos;}ck(jet&&hp,"98 actual paint reports current denominators");ck(Ar88::encode(c->journey())==bytes&&!c->view().dirty,"98 projecting and painting cannot dirty archive");
 ck(c->checkpoint().durable,"98 existing record saves current work and resource owner");auto saved=disk88(root/"journey.vyjourney");ck(saved==bytes,"98 save adds no fake capabilities field or new format");put88(root/"journey.vyjourney","corrupt");bad([&]{c->recover(C88::Recovery::DiscardLocal);});ck(Ar88::encode(c->journey())==bytes&&c->journey().capabilities().maxJet()==120,"98 corrupt reload retains valid current suit");put88(root/"journey.vyjourney",saved);
 ck(c->journey().returning().trajectory().retainedSurface()==history,"98 terrain anchor and old Native never rewritten");ck(!j->context(),"98 no partial free EVA enabled by profile work");
 fs::remove_all(root);std::cout<<"SUIT98_CURRENT_PASS checks="<<checks<<" pointerBits="<<sizeof(void*)*8<<" PAID_PROFILE=1 NATIVE_UNCHANGED=1 JOURNEY2_EXACT=1\n";return 0;
}catch(const std::exception&e){std::cerr<<"SUIT98_CURRENT_FAIL "<<e.what()<<'\n';return 1;}}

#define VY120_NO_MAIN
#include "local120_tests.cpp"
#include "../src/journey_scene.hpp"
using Scope126=expedition::JourneyDestinationScope;
using Scene126=expedition::JourneyScene;using Panel126=expedition::JourneyPanel;
static auto tick126(Scene126&s){Scene126::Frame f;f.stamp=s.panel().stamp;f.dt=.025;return s.tick(f);}
static void arm126(Scene126&s){for(int n=0;n<5&&s.panel().releaseRequired;++n)tick126(s);ck(!s.panel().releaseRequired,"126 neutral scene armed");}
static void oracle126(){
 std::ifstream input("reference/navigation137-126/bodies.tsv");ck(bool(input),"126 independent original137 catalogue oracle present");uint32_t seed=0,bodySeed=0,last=0;std::string initial,start,id,kind,type,zone,parent,yard,previous;int temp=0,width=0,fort=0,atmo=0;catalog::System system;size_t rows=0;
 while(input>>seed>>initial>>start>>id>>kind>>bodySeed>>type>>zone>>temp>>width>>fort>>atmo>>parent>>yard){
  if(!rows||seed!=last||initial!=previous){system=catalog::makeSystem(seed,initial);last=seed;previous=initial;ck(system.start==start,"126 original137 exact start identity unchanged");ck(system.yard&&system.yard->id==yard&&!Scope126::fortress(*system.yard),"126 ordinary solar station not confused with deferred F0");}
  const auto*b=system.find(id);ck(b,"126 original137 body exists");ck(b->kind==kind&&b->seed==bodySeed&&b->type==type&&b->zone==zone&&b->temperature==temp&&b->width==width&&b->parent.value_or("-")==parent,"126 original137 current natural identity/climate preserved");
  ck(Scope126::fortress(*b)==bool(fort),"126 exact original137 fortress classifier including non-fortress moons");ck(Scope126::hasAtmosphere(*b)==bool(atmo),"126 original137 hasAtmosphere informational survey");ck(!Scope126::survey(*b).empty(),"126 actual destination survey composed from current catalogue");++rows;
 }
 ck(input.eof()&&rows==1575,"126 all175systems/1575original bodies read without truncation");catalog::Station f;f.id="F0";f.fortress=true;ck(Scope126::fortress(f),"126 fortress station excluded by classification, not S0 naming guess");
}
static void scene126(const fs::path&root,bool paid){
 ck(fs::create_directory(root),"126 own new CPU repository");auto j=paid?orbital120():orbital118();auto sys=catalog::makeSystem(j->orbit()->systemSeed);auto model=Ar88::encode(*j);
 //280 EVOLUCIÓN (convivencia justificada): el planeta fortaleza ya es destino
 //natural legal (eligibleLeg no filtra peligro/fortaleza); la compuerta
 //hostile-orbit-not-integrated desaparece. Lo diferido es sólo la F0 (yard).
 for(const auto&b:sys.bodies)if(Scope126::fortress(b)){ck(j->bodyTravelReason(b.id).empty(),"280 fortress planet is a legal natural destination (authoritative gate removed)");ck(Ar88::encode(*j)==model,"126/280 the reason query alone mutates nothing");}
 bad([&]{j->beginTransit("F0");});ck(Ar88::encode(*j)==model,"126 F0 never falls back to ordinary S0");Repo118 repo(root.string());repo.save(*j,"");j.reset();auto s=Scene126::resume(root.string());s->focus(true);s->pause(true);arm126(*s);auto before=Ar88::encode(s->controller().journey()),disk=disk88(root/"journey.vyjourney");auto serial=s->controller().view().lastCommand;size_t count=0;
 for(size_t i=0;i<s->panel().buttons.size();++i){auto p=s->panel();if(p.buttons[i].kind!=Panel126::Kind::DeferredDestination)continue;++count;ck(p.buttons[i].enabled&&p.buttons[i].action==expedition::JourneyController::Action::ClosePanel,"126 deferred rows are informational not travel commands, even while paused");
  auto oldStamp=p.stamp;auto out=s->activate(p.stamp,i);ck(out.result.code==expedition::JourneyController::Code::Refused&&out.result.message==Scope126::message(),"126 actual scene returns explicit unported/construction message");ck(s->panel().modal.empty()&&Ar88::encode(s->controller().journey())==before&&disk88(root/"journey.vyjourney")==disk&&s->controller().view().lastCommand==serial,"126 no confirmation, IO, serial, resource consumption or transit for fortress");ck(s->activate(oldStamp,i).kind==Scene126::Kind::Rejected,"126 stale click cannot replay placeholder selection");arm126(*s);
 }
 ck(count==(sys.yard&&Scope126::fortress(*sys.yard)?1:0),"280 only the F0 yard station remains a DeferredDestination row");
 s->focus(false);auto p=s->panel();for(size_t i=0;i<p.buttons.size();++i)if(p.buttons[i].kind==Panel126::Kind::DeferredDestination)ck(!p.buttons[i].enabled&&s->activate(p.stamp,i).kind==Scene126::Kind::Rejected,"126 unfocused placeholder selection refused");
 s->focus(true);s->pause(false);arm126(*s);
 //280: cada planeta fortaleza se ofrece como BodyPlan normal; prepararlo y
 //cancelar no consume nada (la confirmación es el único camino a viajar).
 for(const auto&b:sys.bodies){if(!Scope126::fortress(b))continue;arm126(*s);auto base=s->panel();size_t idx=0;bool found=false;
  for(size_t i=0;i<base.buttons.size();++i)if(base.buttons[i].kind==Panel126::Kind::BodyPlan&&base.buttons[i].id==b.id){idx=i;found=true;break;}
  ck(found&&base.buttons[idx].enabled,"280 fortress planet offered as an enabled BodyPlan");
  auto stable=Ar88::encode(s->controller().journey());
  s->activate(base.stamp,idx);auto modal=s->panel();
  ck(modal.modal=="natural-confirm"&&modal.destinationSummary.find("FORTALEZA")!=std::string::npos,"280 fortress preparation opens natural-confirm with the fortress seal");
  arm126(*s);s->activate(s->panel().stamp,1);arm126(*s);
  ck(s->panel().modal.empty()&&Ar88::encode(s->controller().journey())==stable,"280 cancelling fortress preparation mutates nothing");
 }
 p=s->panel();size_t selected=0;for(size_t i=0;i<p.buttons.size();++i)if(p.buttons[i].kind==Panel126::Kind::BodyPlan&&!Scope126::fortress(*sys.find(p.buttons[i].id))){selected=i;break;}ck(selected>0,"126 peaceful natural travel still offered");auto target=p.buttons[selected].id;auto stable=Ar88::encode(s->controller().journey());s->activate(p.stamp,selected);auto modal=s->panel();ck(modal.modal=="natural-confirm"&&modal.selected==1&&modal.buttons[1].kind==Panel126::Kind::BodyCancel,"126 cancel remains safe default");ck(modal.destinationSummary==Scope126::survey(*sys.find(target))+" / ancho "+std::to_string(sys.find(target)->width),"126 selected normal world displays original137 atmosphere/current climate (survey + ancho; expectativa actualizada)");ck(modal.destinationSummary.rfind(Scope126::survey(*sys.find(target)),0)==0,"126 atmospheric survey leads the destination summary the natural-confirm card renders (paint() is empty while the modal owns the screen)");arm126(*s);s->activate(s->panel().stamp,1);ck(s->panel().modal.empty()&&Ar88::encode(s->controller().journey())==stable,"126 cancel does not consume resources or advance actual orbit");
}
#ifndef VY126_NO_MAIN
int main(int argc,char**argv){try{ck(argc==2,"126 isolated scratch required");fs::path root=fs::absolute(argv[1]);ck(fs::create_directory(root),"126 exclusive test parent");oracle126();scene126(root/"initial",false);scene126(root/"paid",true);std::cout<<"NAVIGATION126_CPU_PASS checks="<<checks<<" ORIGINAL137_DIFFERENTIAL_FORTRESS_PLANET_TRAVEL=1\n";return 0;}catch(const std::exception&e){std::cerr<<"NAVIGATION126_CPU_FAIL "<<e.what()<<'\n';return 1;}}
#endif

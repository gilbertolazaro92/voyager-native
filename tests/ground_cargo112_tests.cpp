//112 Complete current owner consumers. No production setter/import API.
#define main regression110_for112
#include "returned_surface110_tests.cpp"
#undef main
#include "../src/journey_scene.hpp"
using Scene112=expedition::JourneyScene;
static auto tick112(Scene112&s,Scene112::Keys k={},Scene112::Pointer m={},pc::Snapshot pad={}){Scene112::Frame f;f.stamp=s.panel().stamp;f.dt=.05;f.keys=k;f.mouse=m;f.pad=pad;return s.tick(f);}
static void arm112(Scene112&s){for(int n=0;n<6&&s.panel().releaseRequired;++n)tick112(s);ck(!s.panel().releaseRequired,"112 neutral scene ready");}
static auto bytes112(const Scene112&s){return Ar88::encode(s.controller().journey());}
static auto command112(C88&c,A88 a,uint64_t id=0,int index=0,int qty=1){arm88(c);C88::Command k;k.generation=c.view().generation;k.serial=c.view().lastCommand+1;k.action=a;k.recoveryId=id;k.cargoIndex=index;k.cargoQty=qty;return c.execute(k);}
static void totals112(const J88&j,std::array<int,items::COUNT>&tot){tot.fill(0);for(auto*v:{&j.evaStock(),&j.holdStock()})for(auto&a:v->slots)if(a)tot[a.id]+=a.n;for(const auto&q:j.returning().surface().recovery().rows)for(const auto&a:q.load)if(a)tot[a.id]+=a.n;}
static std::unique_ptr<J88>ground112(){auto j=returnedSuit98();ck(j->surfaceContext(),"112 exit real paid trip");ground110(*j);return j;}
static std::unique_ptr<J88>sealed112(){
 auto j=ground112();surface::TickInput h;h.dt=.1;h.thrust=1;
 for(int n=0;n<400&&j->returning().surface().passenger().fuel>0&&!j->returning().surface().recovery().phase;++n)j->stepSurface(h);
 h.thrust=0;for(int n=0;n<700&&!j->returning().surface().recovery().phase;++n)j->stepSurface(h);
 ck(j->returning().surface().recovery().phase==1&&!j->evaStock().used(),"112 fatal fall really seals current bag");
 auto b=Ar88::encode(*j);auto re=Ar88::decode(b);ck(Ar88::encode(*re)==b,"112 lost phase canonical reload");j.swap(re);
 for(int n=0;n<60&&j->returning().surface().recovery().phase;++n)j->stepSurface(h);
 ck(!j->returning().surface().recovery().phase&&!j->returning().surface().recovery().rows.empty(),"112 genuine rescue leaves actual row");return j;
}
static void approach112(J88&j){surface::TickInput i;i.dt=.05;
 for(int n=0;n<500;++n){auto v=j.returning().surface();auto*q=v.recovery().get(v.recovery().selected);ck(q&&q->anchor,"112 actual safe anchor exists");if(j.recoveryReason(true,q->id).empty())return;double d=wrapDelta(v.passenger().x,q->anchor->x,v.world().width());i.drive=std::abs(d)>6?(d<0?-1:1):0;i.jump=n%22==0;j.stepSurface(i);}
 throw std::runtime_error("112 failed physical approach: "+j.recoveryReason(true,j.returning().surface().recovery().selected));
}
static void allMaterials112(){for(int id=0;id<items::COUNT;++id){Inventory e,h(32);e.slots[0]={id,12,false};e.slots[1]={id,7,true};h.slots[0]={id,3,false};cargo::Context c;c.aboard=true;auto r=cargo::change(e,h,c,Op88::Match,0,1);ck(r.n==12&&e.slots[1].n==7&&e.slots[1].favorite&&h.count(id)==15,"112 match independent expected all19IDs incl vesperita");}}
// Synthetic, VALIDATED on-disk fixture only: a second full load tests refusal
// at the real owner boundary, without adding a production stock/pose setter.
static std::unique_ptr<J88>twoRows112(const std::string&ready){
 auto j=Ar88::decode(ready);auto state=surface::State::open(env110(*j));auto row=state.rescue.rows.front();row.id=++state.rescue.serial;
 for(auto&a:row.load)a={items::VESPERITA,64,true};state.rescue.rows.push_back(row);
 auto p=Ar88::payload(*j),st=p.get(u"state");catalog::put(st,"environment",catalog::json(isolated110(state)));catalog::put(p,"state",st);return Ar88::decode(wire110(p));
}
static void refusal112(const std::string&ready){
 auto j=twoRows112(ready);auto id=j->returning().surface().recovery().selected;auto first=Ar88::encode(*j);
 ck(j->recoveryChange(false).changed&&j->returning().surface().recovery().selected!=id,"112 next selection persisted within same ground owner");round110(j);
 ck(j->recoveryChange(false).changed&&j->returning().surface().recovery().selected==id,"112 selection wraps all real fixture rows");
 ck(j->recoveryChange(true,id).changed,"112 first row collected leaving second row");
 auto second=j->returning().surface().recovery().selected;auto before=Ar88::encode(*j);auto why=j->recoveryReason(true,second);
 ck(why.rfind("capacity:",0)==0,"112 full synthetic second load is capacity-blocked");
 auto r=j->recoveryChange(true,second);ck(!r.changed&&r.why==why&&Ar88::encode(*j)==before,"112 insufficient capacity cannot partly collect/remove/protect");current110(*j);
 auto bad=Ar88::payload(*j),st=bad.get(u"state");auto state=surface::State::open(env110(*j));state.rescue.rows[0].load[0].n=65;
 // Native serialization rejects invalid row before any owner import/publication.
 ::bad([&]{isolated110(state);});ck(Ar88::encode(*j)==before,"112 invalid ledger cannot contaminate live owner");
}
#ifndef VY112_NO_MAIN
int main(int argc,char**argv){try{
 bool small=argc>1&&std::string(argv[1])=="--small";allMaterials112();auto j=ground112();auto v=j->returning().surface();
 ck(j->returning().cargoPanelReady()&&!j->returning().cargoReady(),"112 outside bag exposed, cabin authority not broadened");
 auto history=j->returning().trajectory().retainedSurface(),env=environment103(*j);auto before=Ar88::encode(*j);
 ck(!j->cargoReason(Op88::Withdraw,0).empty()&&!j->cargoReason(Op88::FavoriteHold,0).empty(),"112 outside cannot withdraw/unprotect hold");
 ck(!j->cargoChange(Op88::Withdraw,0).changed&&Ar88::encode(*j)==before,"112 refused withdrawal leaves ALL state untouched");
 int slot=-1;for(int n=0;n<16;++n)if(j->evaStock().slots[n]&&!j->evaStock().slots[n].favorite){slot=n;break;}ck(slot>=0,"112 fixture has actual free stock");
 ck(cargo::link(j->cargoContext()).deposit,"112 real exit near ship geometry");std::array<int,items::COUNT>a,b;totals112(*j,a);
 auto raw=Ar88::encode(*j);auto r=j->cargoChange(Op88::Send,slot,10);ck(r.n>0,"112 outside deposits selected free stack");totals112(*j,b);ck(a==b&&environment103(*j)==env&&j->returning().trajectory().retainedSurface()==history,"112 transfer conserves all19IDs and exact terrain/history");current110(*j);round110(j);
 if(!small)oom110(raw,[&](J88&x){ck(x.cargoChange(Op88::Send,slot,10).n>0,"112 OOM deposit");},"outside-deposit");
 surface::TickInput step;step.dt=.05;step.drive=1;
 for(int n=0;n<220&&cargo::link(j->cargoContext()).deposit;++n)j->stepSurface(step);
 ck(!cargo::link(j->cargoContext()).deposit&&j->returning().cargoPanelReady(),"112 far bag remains usable without remote deposit");before=Ar88::encode(*j);ck(!j->cargoChange(Op88::Match,0).changed&&Ar88::encode(*j)==before,"112 far match refused atomically");
 for(int n=0;n<16;++n)if(j->evaStock().slots[n]){ck(j->cargoChange(Op88::FavoriteEva,n).changed,"112 favorite bag usable far away");break;}current110(*j);
 auto lost=sealed112();auto q=lost->returning().surface().recovery().rows.front();std::cout<<"TRACE112 SEALED id="<<q.id<<" anchor="<<(q.anchor?q.anchor->x:0)<<","<<(q.anchor?q.anchor->y:0)<<" pos="<<lost->returning().surface().passenger().x<<","<<lost->returning().surface().passenger().y<<" why="<<lost->recoveryReason(true,q.id)<<std::endl;
 approach112(*lost);auto id=lost->returning().surface().recovery().selected;auto ready=Ar88::encode(*lost);refusal112(ready);int count=0;for(auto&s:q.load)if(s)count+=s.n;totals112(*lost,a);auto bag=q.load;
 if(!small)oom110(ready,[&](J88&x){ck(x.recoveryChange(true,id).n==count,"112 OOM collect");},"sealed-load-collect");
 auto root=fs::absolute(fs::path(argc>2?argv[2]:"qa/ground112-test-"+std::to_string(getpid())));ck(fs::create_directory(root),"112 own IO profile");put88(root/"journey.vyjourney",ready);auto c=C88::resume(root.string());arm88(*c);
 auto old=Ar88::encode(c->journey());ck(command112(*c,A88::RecoveryCollect,id+1).code==Code88::Refused&&Ar88::encode(c->journey())==old,"112 stale selection/id rejected no mutations");
 auto result=command112(*c,A88::RecoveryCollect,id);ck(result.code==Code88::Applied&&result.amount==count&&c->view().dirty,"112 controller collects real sealed current stock once");totals112(c->journey(),b);ck(a==b&&c->journey().evaStock().slots==bag&&c->journey().returning().surface().recovery().rows.empty(),"112 restore exact favorite layout and remove only recovered row");current110(c->journey());
 auto live=Ar88::encode(c->journey());ck(command112(*c,A88::RecoveryCollect,id).code==Code88::Refused&&Ar88::encode(c->journey())==live,"112 replay cannot duplicate stock");
 for(auto f:{C88::Fault::BeforeTemp,C88::Fault::MidWrite,C88::Fault::BeforeRename}){bad([&]{c->checkpoint(f);});ck(disk88(root/"journey.vyjourney")==ready&&Ar88::encode(c->journey())==live,"112 interrupted IO preserves old sealed disk/new collected live");}
 ck(c->checkpoint().durable,"112 retry writes collected archive");auto re=C88::resume(root.string());ck(Ar88::encode(re->journey())==live&&re->journey().returning().surface().recovery().rows.empty(),"112 resume has neither resurrection nor duplicate");
 // Restore test profile, never live production owner, for scene consumers.
 c.reset();re.reset();put88(root/"journey.vyjourney",ready);auto scene=Scene112::resume(root.string());arm112(*scene);auto panel=scene->panel();ck(!panel.recoverySummary.empty()&&!panel.recoveryDetail.empty(),"112 real panel projects actual selected ledger");
 for(size_t k=0;k<panel.buttons.size();++k)if(panel.buttons[k].action==A88::RecoveryCollect){ck(panel.buttons[k].enabled&&panel.buttons[k].recoveryId==id,"112 collect button bound to exact current id");auto out=scene->activate(panel.stamp,k);ck(out.result.amount==count,"112 scene executes controller operation");break;}
 current110(scene->controller().journey());scene.reset();fs::remove_all(root);
 std::cout<<"GROUND_CARGO112_CPU_PASS checks="<<checks<<" pointerBits="<<sizeof(void*)*8<<" ACTUAL_FALL_COLLECT_CURRENT_STOCK_SAVE_RESUME=1\n";return 0;
 }catch(const std::exception&e){alloc103::track=false;alloc103::fail=-1;std::cerr<<"GROUND_CARGO112_FAIL "<<e.what()<<'\n';return 1;}}

#endif

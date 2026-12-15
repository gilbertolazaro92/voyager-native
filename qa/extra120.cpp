#define VY120_NO_MAIN
#include "../tests/local120_tests.cpp"
static std::unique_ptr<J88>orbitalCore120(){
 auto state=surface::State::open(Fresh117{}.native());state.inventory=Inventory{};state.cargoHold=Inventory{32};
 state.inventory.slots[0]={4,30,false};state.inventory.slots[1]={3,40,false};state.inventory.slots[2]={2,60,false};state.inventory.slots[3]={2,7,true};state.cargoHold.slots[31]={2,64,false};
 state.world.mine(1,state.world.rows-4);auto j=J88::openInitialSurface(state.save(true,1));ascend118(*j);auto system=catalog::makeSystem(j->orbit()->systemSeed);j->beginTransit(system.yard->id);complete118(*j);
 Adapter88 a{*j};capture(a);enter(a,"A-01");ck(j->exchange(true)&&j->recycle("scrap")==40,"120 real exchange funds suit");a.close();enter(a,"B-01");for(auto id:workshop::BRANCHES)ck(j->upgrade(id).empty(),"120 six paid upgrades");a.close();enter(a,"M-01");ck(j->buyCore().empty(),"120 real core purchase after six upgrades");a.close();release(a);ck(j->acceptDeparture()&&j->beginReturn(),"120 purchased suit actual held departure");j->stepFlight(1);j->stepFlight(1);ck(bool(j->orbit()),"120 paid real peaceful linked orbit");return j;
}
int main(){try{
 auto j=orbitalCore120();land93(*j);ck(j->reactorChange(true,coreSlot89(*j)).changed,"120 install actual purchased core");ck(j->systems(true)&&j->reactorChange(false).n==60&&j->systems(false),"120 actual current ore charged once");
 for(int n=0;n<200&&ship120(*j).fuel<100;++n)j->stepFlight(.05);
 ck(j->primary(),"120 core paid relaunch");for(int n=0;n<6000&&!j->orbit();++n)j->stepFlight(.025,0,-1);ck(bool(j->orbit()),"120 core actual orbit");
 auto snap=nonstock93(*j),before=Ar88::encode(*j);auto book=book::index(j->surface().book().capture(j->evaStock(),j->holdStock()));auto d=destination118(*j);auto from=j->orbit()->body;
 ck(j->surface().shield().value>100&&j->capabilities().maxJet()==120,"120 actual extended resources exceed Native suit maxima");j->beginTransit(d);auto pending=Ar88::encode(*j);round120(j);ck(j->cancelTransit()&&Ar88::encode(*j)==before,"120 core cancel exact");j->beginTransit(d);complete118(*j);round120(j);
 for(int id:book.known)std::cerr<<"BEFOREKNOWN "<<id<<"\n";for(int id:book.unread)std::cerr<<"BEFOREUNREAD "<<id<<"\n";for(int id:j->surface().book().data.known)std::cerr<<"AFTERKNOWN "<<id<<"\n";for(int id:j->surface().book().data.unread)std::cerr<<"AFTERUNREAD "<<id<<"\n";ck(j->surface().book().data.known==book.known&&j->surface().book().data.unread==book.unread,"120 portable book known/read follows current resources");ck(nonstock93(*j)==snap&&j->returning().resources().state().core.charge==60&&j->capabilities().maxHealth()==120,"120 core60 and all Session fields conserved across actual body arrival/load");
 auto root=fs::absolute("qa/extra120-"+std::to_string(getpid()));ck(fs::create_directory(root),"120 own extra repository");Repo118 repo(root.string());auto saved=repo.save(*j,"");auto token=Tx118::beginTransitInto(j,repo,saved.token,from).token;j->stepTransit(1);j->stepTransit(1);auto done=repo.save(*j,token);auto arrival=Ar88::encode(*j);
 for(auto f:{Repo118::Fault::BeforeTemp,Repo118::Fault::MidWrite,Repo118::Fault::BeforeRename}){bad([&]{Tx118::arriveInto(j,repo,done.token,f);});ck(Ar88::encode(*j)==arrival&&repo.load().token==done.token,"120 failed paid arrival IO preserves arrived timer/current receipt/map");}
 auto accepted=Tx118::arriveInto(j,repo,done.token);ck(accepted.durable&&j->orbit()->body==from,"120 paid arrival publication is durable and entire");
 auto file=root/"copy.vyjourney";put88(file,pending);auto preview=Slots116::preview(file.string());ck(preview.version==7,"120 manager recognizes validated pending7");Slots116 slots((root/"slots").string());slots.import(0,preview);ck(disk88(root/"slots/slot-01/journey.vyjourney")==pending,"120 pending7 import byte exact");fs::remove_all(root);
 std::cout<<"EXTRA120_PASS checks="<<checks<<" pointerBits="<<sizeof(void*)*8<<'\n';return 0;
}catch(const std::exception&e){std::cerr<<"EXTRA120_FAIL "<<e.what()<<'\n';return 1;}}

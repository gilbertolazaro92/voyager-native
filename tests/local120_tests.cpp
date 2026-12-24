#define VY118_NO_MAIN
#include "local118_tests.cpp"
static const auto& ship120(const J88&j){return j.returning().trajectory().ship();}
static std::unique_ptr<J88>orbital120(bool core=false){
 auto state=surface::State::open(Fresh117{}.native());state.inventory=Inventory{};state.cargoHold=Inventory{32};
 state.inventory.slots[0]={4,30,false};state.inventory.slots[1]={3,core?40:20,false};state.inventory.slots[2]={2,60,false};state.inventory.slots[3]={2,7,true};state.cargoHold.slots[31]={2,64,false};
 state.world.mine(1,state.world.rows-4);auto j=J88::openInitialSurface(state.save(true,1));ascend118(*j);auto system=catalog::makeSystem(j->orbit()->systemSeed);j->beginTransit(system.yard->id);complete118(*j);
 Adapter88 a{*j};capture(a);enter(a,"A-01");ck(j->exchange(true)&&j->recycle("scrap")== (core?40:20),"120 real exchange funds suit");a.close();enter(a,"B-01");for(auto id:workshop::BRANCHES)ck(j->upgrade(id).empty(),"120 six paid upgrades");a.close();if(core){enter(a,"M-01");ck(j->buyCore().empty(),"120 core genuinely purchased after six suit upgrades");a.close();}release(a);ck(j->acceptDeparture()&&j->beginReturn(),"120 purchased suit actual held departure");j->stepFlight(1);j->stepFlight(1);ck(bool(j->orbit()),"120 paid real peaceful linked orbit");return j;
}
static void round120(std::unique_ptr<J88>&j){auto b=Ar88::encode(*j);j=Ar88::decode(b);ck(Ar88::encode(*j)==b,"120 canonical joint roundtrip");}
static void local120(bool small){
 auto j=orbital120();auto source=*j->orbit();auto dest=destination118(*j);auto before=Ar88::encode(*j);auto bag=j->evaStock().slots,hold=j->holdStock().slots;auto resources=nonstock93(*j);auto fuel=ship120(*j).fuel;auto tiles=j->surface().world().tiles;
 for(auto id:{source.body,std::string("INVALID"),std::string("G0")}){bad([&]{j->beginTransit(id);});ck(Ar88::encode(*j)==before,"120 invalid target preserves paid owner");}
 auto sys=catalog::makeSystem(source.systemSeed);for(auto&b:sys.bodies)if(b.danger||b.fortress.value_or(false)){ck(j->bodyTravelReason(b.id).empty(),"280 hostile/fortress bodies are legal natural destinations (gate removed)");ck(Ar88::encode(*j)==before,"120/280 the reason query alone mutates nothing");}
 ck(!j->bodyTravelReason(dest).size(),"120 natural departure allowed for paid orbit even before first EVA");
 j->beginTransit(dest);ck(j->naturalPassage()&&j->passage().from==source.body,"120 paid leg actual source");auto pending=Ar88::encode(*j);ck(pending.rfind("VY-JOURNEY-7\n",0)==0,"120 new pending extended-owner discriminator");
 ck(!j->primary()&&!j->surfaceContext()&&!j->systems(true)&&!j->reactorChange(false).changed&&!j->cargoChange(Op88::FavoriteEva,0).changed,"120 no resource/physics mutations while pending");bad([&]{j->stepFlight(.1);});bad([&]{surface::TickInput i;i.dt=.1;j->stepSurface(i);});bad([&]{j->beginTransit(dest);});ck(Ar88::encode(*j)==pending,"120 all denied APIs preserve pending bytes");
 // Structured CRC-valid attacks; replacement must retain the pending owner.
 auto reject=[&](auto edit){auto p=Ar88::payload(*j);edit(p);auto b=Ar88::encode(*j);bad([&]{Ar88::replace(j,wire110(p,7));});ck(Ar88::encode(*j)==b,"120 malformed pending extended archive preserves live owner");};
 reject([&](auto&p){catalog::put(const_cast<web::Json&>(p.get(u"state")),"leg",catalog::J{});});
 reject([&](auto&p){catalog::put(const_cast<web::Json&>(p.get(u"state").get(u"leg")),"elapsed",catalog::json(-1));});
 reject([&](auto&p){catalog::put(const_cast<web::Json&>(p.get(u"state").get(u"leg")),"destination",catalog::json(source.body));});
 reject([&](auto&p){catalog::put(p,"phase",catalog::json("return"));});
 reject([&](auto&p){catalog::put(const_cast<web::Json&>(p.get(u"state")),"book",catalog::json("BOOK15 1 0 0\n\n\n"));});
 reject([&](auto&p){catalog::put(const_cast<web::Json&>(p.get(u"state")),"book",catalog::json("BOOK15 1 1 0\n99 \n\n"));});
 auto seven=Ar88::payload(*j);catalog::put(seven,"version",catalog::json(6));bad([&]{Ar88::decode(wire110(seven,6));});
 round120(j);j->stepTransit(.5,true);ck(Ar88::encode(*j)==pending,"120 suspended passage byte exact");j->stepTransit(.5);round120(j);ck(j->cancelTransit()&&Ar88::encode(*j)==before,"120 cancellation exact pretrip paid source");
 j->beginTransit(dest);j->stepTransit(1);j->stepTransit(1);round120(j);ck(!j->cancelTransit()&&j->acceptArrival(),"120 arrival is explicit and no late cancellation");
 ck(j->phase()==J88::Phase::Return&&j->orbit()->body==dest&&j->capabilities().maxHealth()==120&&j->capabilities().shots()==10,"120 destination uses same extended suit not base Native owner");ck(nonstock93(*j)==resources&&j->evaStock().slots==bag&&j->holdStock().slots==hold&&ship120(*j).fuel==fuel,"120 entire receipt stock equipment storage tool fuel conserved");round120(j);
 auto payload=Ar88::payload(*j);auto inert=surface::State::open(web::narrow(payload.get(u"state").get(u"worlds").values.front().get(u"native").string));ck(inert.world.tiles==tiles&&!inert.inventory.used()&&!inert.cargoHold.used()&&inert.fieldBook.data.known.empty(),"120 parked entire environment not spendable gear/book clone");
 j->beginTransit(source.body);complete118(*j);ck(j->surface().world().tiles==tiles&&nonstock93(*j)==resources&&j->capabilities().maxJet()==120,"120 paid revisit restores actual source world resources once");round120(j);
 j->beginTransit(dest);complete118(*j);land93(*j);ck(j->surfaceContext(),"120 destination actual disembark");ground110(*j);surface::TickInput i;i.dt=.05;i.drive=.2;j->stepSurface(i);current110(*j);round120(j);
 auto preMine=j->surface().world().tiles;auto preStock=j->evaStock().slots;
 if(j->surface().tool().fire)ck(j->toggleSurfaceTool(),"120 real drill switch");bool dug=false;
 for(int n=0;n<180&&!dug;++n){auto v=j->surface();i.drive=0;i.toolHeld=true;i.pointer=true;i.toolX=v.passenger().x+10;i.toolY=v.passenger().y+5;dug=bool(j->stepSurface(i).tool.excavated);}
 ck(dug&&j->surface().world().tiles!=preMine&&j->evaStock().slots!=preStock,"120 real paid-destination mining changes terrain and same spendable stock");i.toolHeld=i.pointer=false;auto mined=j->surface().world().tiles;
 // Reuse physical ground boarding, no resource/pose injection.
 for(int n=0;n<600&&!ship120(*j).canBoard(j->surface().world(),j->surface().passenger());++n){auto v=j->surface();double dx=wrapDelta(v.passenger().x,ship::foot(v.world(),v.anchor()),v.world().width());i.drive=dx<0?-1:1;j->stepSurface(i);}
 ck(j->surfaceContext(),"120 physically reboard new body");for(int n=0;n<600&&!ship120(*j).seated();++n)j->stepFlight(.025);ck(j->primary(),"120 new body relaunch");for(int n=0;n<6000&&!j->orbit();++n)j->stepFlight(.025,0,-1);ck(bool(j->orbit()),"120 relaunch real destination orbit");
 j->beginTransit(source.body);complete118(*j);j->beginTransit(dest);complete118(*j);
 ck(j->surface().world().tiles==mined,"120 paid destination excavation survives leave/revisit without reseeding");round120(j);
 before=Ar88::encode(*j);auto root=fs::absolute("qa/local120-"+std::to_string(getpid()));ck(fs::create_directory(root),"120 private IO repository");Repo118 repo(root.string());auto saved=repo.save(*j,"");
 for(auto f:{Repo118::Fault::BeforeTemp,Repo118::Fault::MidWrite,Repo118::Fault::BeforeRename}){bad([&]{Tx118::beginTransitInto(j,repo,saved.token,source.body,f);});ck(Ar88::encode(*j)==before&&repo.load().token==saved.token,"120 failed joint IO preserves paid owner and world map");}
 auto next=Tx118::beginTransitInto(j,repo,saved.token,source.body);bad([&]{Tx118::cancelTransitInto(j,repo,saved.token);});ck(j->naturalPassage(),"120 stale writer fenced");auto cancel=Tx118::cancelTransitInto(j,repo,next.token,Repo118::Fault::DirectorySync);ck(cancel.published&&!cancel.durable&&!j->naturalPassage(),"120 uncertain publication whole paid owner");
 if(!small){alloc103::count=0;alloc103::track=true;j->beginTransit(source.body);alloc103::track=false;long total=alloc103::count;j->cancelTransit();auto b=Ar88::encode(*j);for(long site:std::set<long>{0,1,2,total/4,total/2,total*3/4,total-3,total-2,total-1}){alloc103::count=0;alloc103::fail=site;alloc103::track=true;bool failed=false;try{j->beginTransit(source.body);}catch(...){failed=true;}alloc103::track=false;alloc103::fail=-1;if(!failed)j->cancelTransit();ck(Ar88::encode(*j)==b,"120 sampled OOM leaves complete source");}std::cout<<"OOM120 allocations="<<total<<'\n';}
 j->beginTransit(sys.yard->id);complete118(*j);ck(j->phase()==J88::Phase::Station&&j->station().visitNumber()==2&&j->station().retainedSurfaceHistory().orbit()->body==dest,"120 existing strict revisit accepts relinked destination history");round120(j);Adapter88 a{*j};capture(a);release(a);ck(j->acceptDeparture()&&j->beginReturn(),"120 legitimate repeated paid departure");ck(j->returning().to()==dest&&j->capabilities().shots()==10,"120 station returns to current body not first home");round120(j);fs::remove_all(root);
}
static void consumedCore120(){
 auto j=orbital120(true);land93(*j);ck(j->reactorChange(true,coreSlot89(*j)).changed,"120 install actual purchased core");ck(j->systems(true)&&j->reactorChange(false).n==60&&j->systems(false),"120 actual current ore charged once");
 for(int n=0;n<200&&ship120(*j).fuel<100;++n)j->stepFlight(.05);
 ck(j->primary(),"120 core paid relaunch");for(int n=0;n<6000&&!j->orbit();++n)j->stepFlight(.025,0,-1);ck(bool(j->orbit()),"120 core actual orbit");
 auto snap=nonstock93(*j),before=Ar88::encode(*j);auto book=book::index(j->surface().book().capture(j->evaStock(),j->holdStock()));ck(before.rfind("VY-JOURNEY-7\n",0)==0&&!j->naturalPassage(),"120 consumed discovery delta retained before any travel transaction clone");round120(j);
 {auto repeat=Ar88::decode(before);auto sys=catalog::makeSystem(repeat->orbit()->systemSeed);repeat->beginTransit(sys.yard->id);round120(repeat);complete118(*repeat);round120(repeat);Adapter88 a{*repeat};capture(a);release(a);ck(repeat->acceptDeparture()&&repeat->beginReturn(),"120 pre-EVA core actual repeated station trip");ck(book::contains(repeat->returning().surface().book().data.known,reactor::CORE_ITEM),"120 saved inactive outbound station handoff retains consumed discovery");round120(repeat);}
 auto d=destination118(*j);auto from=j->orbit()->body;
 ck(j->surface().shield().value>100&&j->capabilities().maxJet()==120,"120 actual extended resources exceed Native suit maxima");j->beginTransit(d);auto pending=Ar88::encode(*j);round120(j);ck(j->cancelTransit()&&Ar88::encode(*j)==before,"120 core cancel exact");j->beginTransit(d);complete118(*j);round120(j);
 ck(j->surface().book().data.known==book.known&&j->surface().book().data.unread==book.unread,"120 portable book known/read follows current resources");ck(nonstock93(*j)==snap&&j->returning().resources().state().core.charge==60&&j->capabilities().maxHealth()==120,"120 core60 and all Session fields conserved across actual body arrival/load");
 auto root=fs::absolute("qa/extra120-"+std::to_string(getpid()));ck(fs::create_directory(root),"120 own extra repository");Repo118 repo(root.string());auto saved=repo.save(*j,"");auto token=Tx118::beginTransitInto(j,repo,saved.token,from).token;j->stepTransit(1);j->stepTransit(1);auto done=repo.save(*j,token);auto arrival=Ar88::encode(*j);
 for(auto f:{Repo118::Fault::BeforeTemp,Repo118::Fault::MidWrite,Repo118::Fault::BeforeRename}){bad([&]{Tx118::arriveInto(j,repo,done.token,f);});ck(Ar88::encode(*j)==arrival&&repo.load().token==done.token,"120 failed paid arrival IO preserves arrived timer/current receipt/map");}
 auto accepted=Tx118::arriveInto(j,repo,done.token);ck(accepted.durable&&j->orbit()->body==from,"120 paid arrival publication is durable and entire");
 auto file=root/"copy.vyjourney";put88(file,pending);auto preview=Slots116::preview(file.string());ck(preview.version==7,"120 manager recognizes validated pending7");Slots116 slots((root/"slots").string());slots.import(0,preview);ck(disk88(root/"slots/slot-01/journey.vyjourney")==pending,"120 pending7 import byte exact");
 auto sys=catalog::makeSystem(j->orbit()->systemSeed);j->beginTransit(sys.yard->id);round120(j);complete118(*j);round120(j);
 Adapter88 a{*j};capture(a);release(a);ck(j->acceptDeparture()&&j->beginReturn(),"120 consumed core actual repeat departure");
 ck(book::contains(j->returning().surface().book().data.known,reactor::CORE_ITEM)&&j->returning().resources().state().core.charge==60,"120 portable consumed-core discovery crosses station history and next return");round120(j);fs::remove_all(root);
}
#ifndef VY120_NO_MAIN
int main(int argc,char**argv){try{local120(argc>1);consumedCore120();local118(true);std::cout<<"LOCAL120_CPU_PASS checks="<<checks<<" pointerBits="<<sizeof(void*)*8<<'\n';return 0;}catch(const std::exception&e){alloc103::track=false;alloc103::fail=-1;std::cerr<<"LOCAL120_FAIL "<<e.what()<<'\n';return 1;}}
#endif

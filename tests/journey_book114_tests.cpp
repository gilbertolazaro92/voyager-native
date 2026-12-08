#define VY113_NO_MAIN
#include "initial_ground113_tests.cpp"
static void oracle114(){
 std::ifstream in("reference/journey-book-114/oracle.json");ck(bool(in),"114 new original guide oracle present");std::string raw{std::istreambuf_iterator<char>(in),{}};auto json=web::Parser{raw}.parse();Inventory a,h{32};book::Field b;b.bind({},a,h);struct Quiet{void play(const char*,double){}}quiet;
 auto names=[](const std::vector<int>&v){std::vector<std::string>n;for(int id:v)n.emplace_back(items::catalog[id].id);std::sort(n.begin(),n.end());return n;};
 auto expected=[](const web::Json&j){std::vector<std::string>n;for(auto&v:j.values)n.push_back(web::narrow(v.string));return n;};
 ck(json.get(u"ids").values.size()==items::COUNT,"114 entire current catalogue19 original names");
 for(int n=0;n<items::COUNT;++n){ck(json.get(u"ids").values[n].is(items::catalog[n].id),"114 explicit original/native ID mapping, no JS ordinal reinterpretation");auto&u=json.get(u"uses").values[n];ck(u.get(u"es").is(book::uses[n][0])&&u.get(u"en").is(book::uses[n][1]),"114 all original bilingual uses19 exact");}
 for(auto&q:json.get(u"rows").values){int i=int(q.get(u"i").number);if(i%71==0)b.bind(b.capture(a,h),a,h);int id=(i*7)%19;auto&bank=i%2?a:h;int op=i%5;if(op==0||op==1)bank.add(id,1+i%11);if(op==2)bank.remove(id,1+i%3);if(op==3){for(size_t n=0;n<bank.slots.size();++n)if(bank.slots[n]){bank.transferAt(n,i%2?h:a,1);break;}}bool accepted=b.read((i*11)%19);b.step(a,h,0,false,quiet);auto r=b.capture(a,h);ck(accepted==q.get(u"read").boolean&&names(r.known)==expected(q.get(u"known"))&&names(r.unread)==expected(q.get(u"unread")),"114 independent actual JS book oracle operations/read/persistence by names");}
}
static std::string libraryNative114(){auto r=parsePrototype(lab89());auto p=planetForRecord(r);Player e;e.spawn(p.world);SaveMeta m;int bag[5]{};applyPrototype(r,p.world,e,bag,&m);m.book=book::Record{{2,3,4},{2,3}};return serializePrototype(p.world,e,bag,&m);}
static std::unique_ptr<J88>library114(){auto j=J88::open(libraryNative114());ck(j->activateInitialSurface(),"114 opt-in current complete owner");return j;}
static void board114(J88&j){surface::TickInput i;i.dt=.05;for(int n=0;n<550&&!j.bookReason().empty();++n){auto v=j.surface();if(v.access().canBoard(v.world(),v.passenger())){j.surfaceContext();i.drive=0;}else{auto d=wrapDelta(v.passenger().x,v.access().x,v.world().width());i.drive=d<0?-1:1;}i.jump=n%20==0;j.stepSurface(i);}ck(j.bookReason().empty(),"114 stable physical cabin, not fake modal authority");}
static auto activate114(Scene113&s,expedition::JourneyPanel::Kind kind,C88::Fault fault=C88::Fault::None){arm113(s);auto p=s.panel();for(size_t n=0;n<p.buttons.size();++n)if(p.buttons[n].kind==kind){ck(p.buttons[n].enabled,"114 actual enabled library command");return s.activate(p.stamp,n,fault);}throw std::runtime_error("114 missing panel action");}
static auto tap114(Scene113&s,Scene113::Keys k){arm113(s);auto r=tick113(s,k);tick113(s);return r;}
static void model114(bool small){
 auto j=library114();auto before=Ar88::encode(*j);ck(!j->bookReason(2).empty()&&!j->readBook(2)&&Ar88::encode(*j)==before,"114 book inaccessible outside cabin, no unread consumption");board114(*j);
 auto stock=j->evaStock().slots;auto tiles=j->surface().world().tiles;before=Ar88::encode(*j);ck(!j->readBook(-1)&&!j->readBook(32)&&!j->readBook(18)&&Ar88::encode(*j)==before,"114 unknown/invalid pages cannot reveal material or change state");
 if(!small)oom113(before,[](J88&x){ck(x.readBook(2),"114 allocating actual initial page read");},"initial-book-read");
 ck(j->readBook(2)&&!book::contains(j->surface().book().data.unread,2),"114 read known removes unread in authoritative book");before=Ar88::encode(*j);ck(!j->readBook(2)&&Ar88::encode(*j)==before,"114 repeated read no persistent mutation");round113(j);ck(j->evaStock().slots==stock&&j->surface().world().tiles==tiles,"114 read never changes bags/current terrain");
 // First current library travels through actual station, then active paid return.
 orbit113(*j);ck(!j->bookReason().empty()&&!j->readBook(3),"114 airborne cabin not a library permission");auto sys=catalog::makeSystem(j->orbit()->systemSeed);j->beginTransit(sys.yard->id);j->stepTransit(1);j->stepTransit(1);ck(j->acceptArrival(),"114 legitimate first station");Adapter88 a{*j};capture(a);release(a);ck(j->acceptDeparture()&&j->beginReturn(),"114 real departure and return");land93(*j);ck(j->surfaceContext(),"114 activate complete returned owner");ground110(*j);board114(*j);
 ck(!book::contains(j->surface().book().data.unread,2)&&book::contains(j->surface().book().data.unread,3),"114 read/unread preserved across first actual Session/return");before=Ar88::encode(*j);if(!small)oom113(before,[](J88&x){ck(x.readBook(3),"114 allocating actual returned page read");},"returned-book-read");

 ck(j->readBook(3),"114 returned current library read");round110(j);ck(!book::contains(j->surface().book().data.unread,3),"114 returned read stays read after canonical4 resume");current110(*j);
}
static void scene114(const fs::path&root){
 ck(fs::create_directory(root),"114 exclusive scene profile");auto j=library114();board114(*j);auto original=Ar88::encode(*j);put88(root/"journey.vyjourney",original);j.reset();auto s=Scene113::resume(root.string());arm113(*s);
 auto unchanged=Ar88::encode(s->controller().journey());auto out=activate114(*s,expedition::JourneyPanel::Kind::BookOpen);ck(s->panel().library.open&&s->panel().library.sheet==-1&&s->panel().library.selected==2,"114 first unread selected by real panel");arm113(*s);
 Scene113::Keys k;k.tool=k.save=k.right=true;tick113(*s,k);ck(Ar88::encode(s->controller().journey())==unchanged&&disk88(root/"journey.vyjourney")==original,"114 library modal consumes movement/tools/F5 without world or disk step");tick113(*s);
 // Navigate from page2 back to first page, then select the first unread using pointer geometry.
 while(s->panel().library.selected!=2){Scene113::Keys nav;nav.down=true;tap114(*s,nav);}
 k={};k.enter=true;out=tap114(*s,k);ck(out.result.pageRead&&s->panel().library.sheet==2&&s->controller().view().dirty,"114 keyboard read committed then sheet opens, dirty only for unread");auto read=Ar88::encode(s->controller().journey());
 k={};k.save=true;tick113(*s,k);tick113(*s);ck(disk88(root/"journey.vyjourney")==original&&Ar88::encode(s->controller().journey())==read,"114 no manual save falls through sheet");
 s->focus(false);k={};k.right=k.tool=true;tick113(*s,k);ck(Ar88::encode(s->controller().journey())==read,"114 library focus loss freezes all state");s->focus(true);tick113(*s,k);ck(s->panel().releaseRequired,"114 held library input fenced after focus gain");tick113(*s);arm113(*s);
 k={};k.pause=true;tap114(*s,k);ck(s->panel().library.open&&s->panel().library.sheet==-1&&!s->controller().view().paused,"114 Escape sheet returns index, not game pause");
 Scene113::Frame f;f.stamp=s->panel().stamp;f.dt=.05;f.mouse.present=f.mouse.left=true;f.mouse.x=70*expedition::JourneyBook::scale;f.mouse.y=32+45*expedition::JourneyBook::scale;out=s->tick(f);ck(out.result.code==Code88::Refused&&s->panel().library.sheet==-1&&Ar88::encode(s->controller().journey())==read,"114 pointer unknown page reveals nothing and preserves live");arm113(*s);
 // Original item2 third row, same actual hit geometry after unknown0 selection.
 f.stamp=s->panel().stamp;f.mouse.y=32+(45+2*18)*expedition::JourneyBook::scale;out=s->tick(f);ck(out.result.pageRead&&out.result.code==Code88::NoEffect&&s->panel().library.sheet==2,"114 already-read known page opens with no dirty resource edit");
 k={};k.pause=true;tap114(*s,k);tap114(*s,k);ck(!s->panel().library.open,"114 two back edges close sheet/index");auto stale=C88::resume(root.string());
 for(auto fault:{C88::Fault::BeforeTemp,C88::Fault::MidWrite,C88::Fault::BeforeRename}){out=activate114(*s,expedition::JourneyPanel::Kind::Checkpoint,fault);ck(out.kind==Scene113::Kind::Failure&&disk88(root/"journey.vyjourney")==original&&Ar88::encode(s->controller().journey())==read,"114 read-state IO failure preserves old disk/new complete live");}
 out=activate114(*s,expedition::JourneyPanel::Kind::Checkpoint);ck(out.result.durable&&disk88(root/"journey.vyjourney")==read,"114 read state published by actual repository retry");bad([&]{stale->checkpoint();});s.reset();s=Scene113::resume(root.string());ck(!s->panel().library.open&&!book::contains(s->controller().journey().surface().book().data.unread,2),"114 separate controller reload persists reading, no modal restore/log replay");s.reset();stale.reset();fs::remove_all(root);
}

#ifndef VY114_NO_MAIN
int main(int argc,char**argv){try{bool small=argc>1&&std::string(argv[1])=="--small";oracle114();model114(small);scene114(fs::absolute("qa/book114-scene-"+std::to_string(getpid())));std::cout<<"JOURNEY_BOOK114_CPU_PASS checks="<<checks<<" pointerBits="<<sizeof(void*)*8<<" CURRENT_INITIAL_RETURNED_LIBRARY=1\n";return 0;}catch(const std::exception&e){alloc103::track=false;std::cerr<<"JOURNEY_BOOK114_FAIL "<<e.what()<<'\n';return 1;}}
#endif

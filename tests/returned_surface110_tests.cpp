//110 Complete returned ground owner + current resource bridge + joint archive.
// Reuse the existing real allocator fault harness and physical purchase fixtures.
#include "../qa/return106-support.cpp"
#include "../src/journey_repository.hpp"
static std::string env110(const J88&j){return web::narrow(Ar88::payload(j).get(u"state").get(u"environment").string);}
static void current110(const J88&j){
 auto v=j.returning().surface();const auto&r=j.returning().resources().state();
 ck(v.evaStock().slots==r.eva.slots&&v.evaStock().stockEpoch==r.eva.stockEpoch&&v.holdStock().slots==r.cargo.slots&&v.holdStock().stockEpoch==r.cargo.stockEpoch,"110 all current bags and epochs reconciled");
 ck(v.vital().health==r.health&&v.passenger().fuel==r.jetFuel&&v.shield().value==r.shield&&v.shield().delay==r.shieldRechargeDelay,"110 exact current suit fields reconciled");
 if(auto&t=j.returning().resources().tool()){auto&u=v.tool();ck(u.fire==t->fire()&&u.waitRelease==t->waitRelease()&&u.heat==t->heat()&&u.lock==t->lock()&&u.delay==t->delay()&&u.angle==t->angle()&&u.flash==t->flash(),"110 current exact runtime tool, not combat/unit reinterpretation");}
 const auto&a=v.access();const auto&f=j.returning().trajectory().ship();const auto&p=v.passenger();const auto&e=j.returning().trajectory().passenger();
 ck(a.x==f.x&&a.y==f.y&&a.fuel==f.fuel&&a.phase==f.phase&&p.x==e.x&&p.y==e.y&&p.fuel==e.fuel,"110 physical frame and ground candidate published jointly");
 v.vital().validate(j.capabilities());recovery::requirePair(v.recovery(),v.vital(),&v.evaStock(),j.capabilities());
}
static void round110(std::unique_ptr<J88>&j){auto b=Ar88::encode(*j);ck(b.rfind("VY-JOURNEY-4\n",0)==0,"110 full environment archive selected only after ground activation");auto next=Ar88::decode(b);ck(Ar88::encode(*next)==b,"110 canonical joint archive roundtrip");current110(*next);j.swap(next);}
static void ground110(J88&j){surface::TickInput i;i.dt=.05;for(int n=0;n<180&&!j.returning().surface().access().free();++n)j.stepSurface(i);ck(j.returning().surface().access().free(),"110 physical ramp reaches actual free EVA");}
static std::string wire110(const catalog::J&j,int header=4){auto b=web::stringify(j);return "VY-JOURNEY-"+std::to_string(header)+"\n"+std::to_string(b.size())+"\n"+std::to_string(::crc32(0,reinterpret_cast<const Bytef*>(b.data()),uInt(b.size())))+"\n"+b;}
static void reject110(std::unique_ptr<J88>&live,const catalog::J&j){auto before=Ar88::encode(*live);bad([&]{Ar88::replace(live,wire110(j));});ck(Ar88::encode(*live)==before,"110 malformed but CRC-valid candidate preserves complete old owner");}
static std::string isolated110(const surface::State&s){auto m=s.capture(true,1);m.inventory=Inventory{};m.cargoHold=Inventory{32};m.combat->unit={};m.combat->shield={};m.returns->second.health=s.rescue.phase==1?0:100;ship::Passenger p;p.putOnSurface(s.world,s.surfaceShipX);p.fuel=100;ship::Access a;a.x=s.surfaceShipX;a.y=ship::floor(s.world,a.x);m.access=ship::AccessState::capture(a,p);int n[5]{};return serializePrototype(s.world,p,n,&m);}
static surface::State reference110(const J88&j){auto s=surface::State::open(env110(j));auto v=j.returning().surface();s.player=v.passenger();s.access=v.access();s.inventory=v.evaStock();s.cargoHold=v.holdStock();s.vital=v.vital();s.encounter.unit=v.tool();s.encounter.shield=v.shield();s.fieldBook=v.book();return s;}
static BiomeMix climate110(surface::State&s,double x){Strata st;st.p=&s.world;constexpr int ids[]={BIO_TEMPLATE,BIO_DESERT,BIO_TUNDRA,BIO_VOLCANIC,BIO_CRYSTAL,BIO_BARREN,BIO_PRAIRIE,BIO_HOT_WASTE,BIO_ICE_WASTE,BIO_REGOLITH};for(auto b:s.vegetation->nativeBiomes)st.biomes.push_back(ids[int(b)]);return weather::fromVisual(st.mixAt(x));}
static void oracle110(J88&j,int count){
 auto s=reference110(j); // same saved-boundary reset contract, not fabricated current resources
 // Start both candidates at precisely the same load boundary.
 auto reload=Ar88::decode(Ar88::encode(j));auto&x=*reload;
 for(int n=0;n<count;++n){surface::TickInput i;i.dt=.05;i.drive=n<16?.65:n<30?-.65:0;i.jump=n==18;i.thrust=n>25&&n<29?.5:0;i.toolHeld=n%12<8;i.pointer=true;i.toolX=s.player.x+12;i.toolY=s.player.y-2;i.aim.view={s.cameraX,s.cameraY,480,270};i.aim.x=240;i.aim.y=140;
  auto a=surface::advance(s,i,[&](double p){return climate110(s,p);},x.capabilities());struct Quiet {void play(const char*,double){}}quiet;s.fieldBook.step(s.inventory,s.cargoHold,i.dt,false,quiet);auto b=x.stepSurface(i);
  ck(a.tool.excavated.has_value()==b.tool.excavated.has_value()&&a.vitals.sealed==b.vitals.sealed&&a.recovering==b.recovering,"110 exact complete tick effects/order");
  auto v=x.returning().surface();ck(v.world().tiles==s.world.tiles&&v.world().iceCaps==s.world.iceCaps&&v.evaStock().slots==s.inventory.slots&&v.holdStock().slots==s.cargoHold.slots&&v.passenger().x==s.player.x&&v.passenger().y==s.player.y,"110 shared full App tick produces same current terrain/resource/physics");
  ck(v.weather().t==s.weather.t&&v.weather().random.a==s.weather.random.a&&v.weather().wind==s.weather.wind,"110 no frozen/second weather or procedural climate reconstruction");current110(x);
 }
 // Full Native persistent environmental contract, every supported system, not a
 // selected tile/position assertion. Save-time transient resets are deliberate.
 ck(env110(x)==isolated110(s),"110 full persistent environment equals independently advanced complete State");
}
template<class Operation>static void oom110(const std::string&raw,Operation op,const char*name){
 auto dry=Ar88::decode(raw);alloc103::count=0;alloc103::track=true;op(*dry);alloc103::track=false;long total=alloc103::count;auto expected=Ar88::encode(*dry);ck(total>0,"110 fault test real allocations");
 std::set<long>points;for(long n=0;n<std::min(8L,total);++n)points.insert(n);for(long n=std::max(0L,total-8);n<total;++n)points.insert(n);for(long k=1;k<=12;++k)points.insert(total*k/13);int rejected=0;
 for(auto n:points){auto probe=Ar88::decode(raw);auto before=Ar88::encode(*probe);auto time=probe->returning().surface().weather().t;alloc103::count=0;alloc103::fail=n;alloc103::track=true;bool failed=false;try{op(*probe);}catch(const std::exception&){failed=true;}alloc103::track=false;alloc103::fail=-1;
  if(failed){++rejected;ck(Ar88::encode(*probe)==before&&probe->returning().surface().weather().t==time,"110 OOM leaves complete environment/resources/frame/history unchanged");}
  else ck(Ar88::encode(*probe)==expected,"110 absorbed optional OOM yields full successful state only");current110(*probe);
 }
 ck(rejected>0,"110 actual allocation failures rejected");std::cout<<"OOM110 "<<name<<" sites="<<total<<" sampled="<<points.size()<<" rejected="<<rejected<<'\n';
}
int main(int argc,char**argv){try{
 bool small=argc>1&&std::string(argv[1])=="--small";
 auto j=returnedSuit98();ck(j->returning().cabinReady()&&!j->returning().surfaceActive(),"110 paid real trip lands before activation");
 ck(!j->context(),"110 old UI context stays fenced, no untested scene controls");auto before=Ar88::encode(*j);surface::TickInput i;i.dt=.05;bad([&]{j->stepSurface(i);});ck(Ar88::encode(*j)==before,"110 cannot tick ground before legitimate activation");
 ck(j->systems(true)&&!j->surfaceContext(),"110 modal blocks model context");j->systems(false);
 ck(j->surfaceContext(),"110 actual cabin starts disembark");current110(*j);round110(j);ground110(*j);current110(*j);round110(j);
 auto origin=j->returning().surface().anchor();auto edited=j->returning().surface().world().tiles;auto stock=j->evaStock().slots;
 oracle110(*j,small?8:48);
 // Deliberate malformed resolved inputs never mutate ANY owner.
 before=Ar88::encode(*j);for(int n=0;n<5;++n){auto badInput=i;if(n==0)badInput.dt=0;if(n==1)badInput.drive=2;if(n==2)badInput.aim.x=std::numeric_limits<double>::quiet_NaN();if(n==3)badInput.weatherParticles=-1;if(n==4)badInput.width=0;bad([&]{j->stepSurface(badInput);});ck(Ar88::encode(*j)==before,"110 invalid tick rejected before candidate publication");}
 // Real excavation: point under/adjacent feet and hold through the physical tool.
 if(j->returning().surface().tool().fire)ck(j->toggleSurfaceTool(),"110 actual switch from initial fire to drill");
 int excavated=0;for(int n=0;n<160;++n){auto v=j->returning().surface();i.toolHeld=true;i.pointer=true;i.toolX=v.passenger().x+10;i.toolY=v.passenger().y+5;auto out=j->stepSurface(i);excavated+=bool(out.tool.excavated);if(excavated)break;}
 ck(excavated>0&&j->returning().surface().world().tiles!=edited&&j->evaStock().slots!=stock,"110 real mining changes retained terrain AND current settled backpack");current110(*j);round110(j);
 ck(j->toggleSurfaceTool(),"110 owned mode toggle");i.toolHeld=false;i.fireHeld=false;j->stepSurface(i);i.fireHeld=true;for(int n=0;n<4;++n)j->stepSurface(i);current110(*j);ck(j->returning().surface().tool().heat>0,"110 actual owned combat tool fire consumes current heat");round110(j);
 // CRC-valid schema/identity/resource attacks, not just one broken checksum.
 auto payload=Ar88::payload(*j);{auto p=payload;catalog::put(p,"version",catalog::json(3));reject110(j,p);}
 {auto p=payload;auto state=p.get(u"state");catalog::put(state,"elapsed",catalog::json(0));catalog::put(p,"state",state);reject110(j,p);}
 {auto p=payload;auto state=p.get(u"state");catalog::put(state,"environment",catalog::json("not Native"));catalog::put(p,"state",state);reject110(j,p);}
 {auto p=payload;auto raw=env110(*j);auto s=surface::State::open(raw);s.inventory.add(2,1);auto m=s.capture(true,1);int bag[5]{};for(int k=0;k<5;++k)bag[k]=s.inventory.count(bagItemIds[k]);raw=serializePrototype(s.world,s.player,bag,&m);auto state=p.get(u"state");catalog::put(state,"environment",catalog::json(raw));catalog::put(p,"state",state);reject110(j,p);}
 if(!small){auto raw=Ar88::encode(*j);oom110(raw,[](J88&x){surface::TickInput z;z.dt=.05;z.thrust=.4;x.stepSurface(z);},"complete-tick");oom110(raw,[](J88&x){ck(x.toggleSurfaceTool(),"110 OOM owned toggle");},"tool-and-receipt");}
 // Return to the actual landing ship with resolved normal movement, board and
 // take the mined terrain through a SECOND real station visit and return.
 ck(j->toggleSurfaceTool(),"110 back to drill");i={};i.dt=.05;for(int n=0;n<180;++n){auto v=j->returning().surface();double d=wrapDelta(v.passenger().x,j->returning().trajectory().ship().x,v.world().width());if(j->surfaceContext())break;i.drive=d<0?-1:1;i.thrust=0;i.jump=n%18==0;j->stepSurface(i);}
 i={};i.dt=.05;for(int n=0;n<300&&!j->returning().cabinReady();++n)j->stepSurface(i);ck(j->returning().cabinReady(),"110 actual approach/boarding returns to closed cabin");current110(*j);
 std::cout<<"TRACE110 cabin-ready phase="<<j->returning().surface().access().phase<<std::endl;auto full=env110(*j);auto mined=j->returning().surface().world().tiles;round110(j);std::cout<<"TRACE110 cabin-roundtrip"<<std::endl;ck(j->systems(true),"110 active cabin permits existing systems");before=Ar88::encode(*j);auto t=j->returning().surface().clock();j->stepSurface(i);j->stepFlight(.05);ck(j->returning().surface().clock()==t&&Ar88::encode(*j)==before,"110 modal suspends complete surface and existing flight exactly once");j->systems(false);
 std::cout<<"TRACE110 IO-start"<<std::endl;auto root=fs::absolute(fs::path("qa/surface110-io-"+std::to_string(getpid())));ck(fs::create_directory(root),"110 unique IO directory");expedition::JourneyRepository repo(root.string());auto written=repo.save(*j);ck(written.durable,"110 create joint actual repository");auto disk=disk88(root/"journey.vyjourney");auto loaded=repo.load();{auto c=C88::resume(root.string());arm88(*c);auto b=Ar88::encode(c->journey());ck(c->frame({c->view().generation,.05,1,-1,true,true}).code==Code88::Refused&&Ar88::encode(c->journey())==b&&!c->view().dirty,"110 imported ground archive cannot bypass old controller/UI fence");}j->stepSurface(i);auto live=Ar88::encode(*j);
 for(auto f:{expedition::JourneyRepository::Fault::BeforeTemp,expedition::JourneyRepository::Fault::MidWrite,expedition::JourneyRepository::Fault::BeforeRename}){bad([&]{repo.save(*j,loaded.token,f);});ck(disk88(root/"journey.vyjourney")==disk&&Ar88::encode(*j)==live,"110 IO failure keeps old complete disk/new complete live owner");}
 auto saved=repo.save(*j,loaded.token);ck(saved.durable,"110 retry joint save durable");auto resumed=repo.load();ck(Ar88::encode(*resumed.session)==live,"110 actual repository resume full ground owner");bad([&]{repo.save(*j,loaded.token);});ck(disk88(root/"journey.vyjourney")==live,"110 stale writer cannot overwrite joint environment");fs::remove_all(root);
 std::cout<<"TRACE110 IO-done"<<std::endl;
 if(!small){
  auto hazard=Ar88::decode(Ar88::encode(*j));ck(hazard->surfaceContext(),"110 hazard fixture exits real cabin");ground110(*hazard);surface::TickInput h;h.dt=.1;h.thrust=1;
  for(int n=0;n<400&&hazard->returning().surface().passenger().fuel>0&&!hazard->returning().surface().recovery().phase;++n)hazard->stepSurface(h);
  h.thrust=0;for(int n=0;n<700&&!hazard->returning().surface().recovery().phase;++n)hazard->stepSurface(h);
  ck(hazard->returning().surface().recovery().phase==1&&hazard->evaStock().used()==0,"110 actual fatal fall seals CURRENT backpack only");auto sealed=hazard->returning().surface().recovery().rows;round110(hazard);
  for(int n=0;n<30&&hazard->returning().surface().recovery().phase==1;++n)hazard->stepSurface(h);ck(hazard->returning().surface().recovery().phase==2&&hazard->returning().surface().vital().health==120,"110 shared real recovery restores CURRENT paid max health");round110(hazard);
  for(int n=0;n<20&&hazard->returning().surface().recovery().phase;++n)hazard->stepSurface(h);ck(!hazard->returning().surface().recovery().phase&&!hazard->evaStock().used()&&hazard->returning().surface().recovery().rows.size()==sealed.size(),"110 no sealed stock revival or duplicated recovery row");current110(*hazard);round110(hazard);
 }
 std::cout<<"TRACE110 rescue-done"<<std::endl;
 for(int n=0;n<100&&j->returning().trajectory().ship().fuel<100;++n)j->stepFlight(.05);ck(j->primary(),"110 actual relaunch after mining");for(int n=0;n<6000&&!j->orbit();++n)j->stepFlight(.025,0,-1);ck(bool(j->orbit()),"110 physical orbit after ground session");auto system=catalog::makeSystem(j->orbit()->systemSeed);j->beginTransit(system.yard->id);round110(j);j->stepTransit(1);j->stepTransit(1);round110(j);ck(j->acceptArrival(),"110 repeat arrival with evolved environment");
 ck(j->station().visitNumber()==2&&j->station().retainedSurfaceHistory().world().tiles==mined,"110 station retains excavation, not original surface");auto stationBytes=Ar88::encode(*j);j=Ar88::decode(stationBytes);Adapter88 a{*j};capture(a);release(a);ck(j->acceptDeparture()&&j->beginReturn(),"110 second actual departure/return");ck(j->returning().surface().world().tiles==mined&&j->returning().surface().anchor()==origin,"110 second return same mined terrain and unchanged geological anchor");current110(*j);
 if(!small){
  for(int v=25;v<=29;++v){auto native=fromNative103(v);land93(*native);ck(native->surfaceContext(),"110 Native25to29 whole environment activation");ground110(*native);round110(native);oracle110(*native,8);current110(*native);std::cout<<"NATIVE110 "<<v<<" full-environment=PASS"<<std::endl;}
  auto paid=load93();land93(*paid);ck(paid->surfaceContext(),"110 spent current fixture disembarks");ground110(*paid);ck(paid->evaStock().count(2)==7,"110 cannot mine/spend historical67 as current7");round110(paid);current110(*paid);
 }
 std::cout<<"RETURNED_SURFACE110_CPU_PASS checks="<<checks<<" pointerBits="<<sizeof(void*)*8<<" COMPLETE_TICK=1 CURRENT_RESOURCES=1 JOINT_NATIVE_ENVIRONMENT=1 REPEATED_TRIP=1 UI_EVA=0\n";return 0;
}catch(const std::exception&e){alloc103::track=false;alloc103::fail=-1;std::cerr<<"RETURNED_SURFACE110_FAIL "<<e.what()<<'\n';return 1;}}

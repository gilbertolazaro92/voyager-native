//113 Opt-in FULL initial surface, real physical first visit, current-resource return.
#define main model110_regression113
#include "returned_surface110_tests.cpp"
#undef main
#include "../src/journey_scene.hpp"
using Scene113=expedition::JourneyScene;
static std::unique_ptr<J88>initial113(){auto j=J88::open(lab89());ck(j->activateInitialSurface(),"113 explicit initial full owner activation");return j;}
static void round113(std::unique_ptr<J88>&j){auto bytes=Ar88::encode(*j);ck(bytes.rfind("VY-JOURNEY-5\n",0)==0,"113 complete initial v5 selected");auto next=Ar88::decode(bytes);ck(Ar88::encode(*next)==bytes,"113 complete initial canonical roundtrip");j.swap(next);}
static std::string snapshot113(const surface::State&s){auto m=s.capture(true,1);ship::Passenger p;p.putOnSurface(s.world,s.surfaceShipX);p.fuel=s.player.fuel;ship::Access a;a.x=s.surfaceShipX;a.y=ship::floor(s.world,a.x);m.access=ship::AccessState::capture(a,p);int bag[5]{};for(int k=0;k<5;++k)bag[k]=s.inventory.count(bagItemIds[k]);return serializePrototype(s.world,p,bag,&m);}
static std::string native113(const J88&j){return web::narrow(Ar88::payload(j).get(u"state").get(u"nativeSurface").string);}
template<class Fn>static void oom113(const std::string&raw,Fn op,const char*name){
 auto dry=Ar88::decode(raw);alloc103::count=0;alloc103::track=true;op(*dry);alloc103::track=false;long total=alloc103::count;auto expected=Ar88::encode(*dry);ck(total>0,"113 real allocating operation");std::set<long>points;
 for(long n=0;n<std::min(5L,total);++n)points.insert(n);for(long n=std::max(0L,total-5);n<total;++n)points.insert(n);for(long k=1;k<7;++k)points.insert(total*k/7);int rejected=0;
 for(auto n:points){auto x=Ar88::decode(raw);auto before=Ar88::encode(*x);alloc103::count=0;alloc103::fail=n;alloc103::track=true;bool failed=false;try{op(*x);}catch(const std::exception&){failed=true;}alloc103::track=false;alloc103::fail=-1;
  if(failed){++rejected;ck(Ar88::encode(*x)==before,"113 OOM preserves entire initial state/frame/stock/phase");}else ck(Ar88::encode(*x)==expected,"113 absorbed optional allocation gives entire success only");
 }ck(rejected>0,"113 actual failures rejected");std::cout<<"OOM113 "<<name<<" sites="<<total<<" sampled="<<points.size()<<" rejected="<<rejected<<'\n';
}
static void board113(J88&j){surface::TickInput i;i.dt=.05;
 for(int n=0;n<400&&!j.flight().ship().seated();++n){auto v=j.surface();if(v.access().canBoard(v.world(),v.passenger())){j.surfaceContext();i.drive=0;}else{double d=wrapDelta(v.passenger().x,v.access().x,v.world().width());i.drive=d<0?-1:1;}i.jump=n%20==0;j.stepSurface(i);}
 ck(j.flight().ship().seated(),"113 actual approach/boarding reaches initial cabin");
}
static void orbit113(J88&j){ck(j.primary(),"113 initial real ignition");for(int n=0;n<2500&&!j.orbit();++n)j.stepFlight(.025,0,-1);ck(bool(j.orbit()),"113 actual linked orbit, not consultative atlas");}
static auto tick113(Scene113&s,Scene113::Keys k={}){Scene113::Frame f;f.stamp=s.panel().stamp;f.dt=.05;f.keys=k;return s.tick(f);}
static void arm113(Scene113&s){for(int n=0;n<6&&s.panel().releaseRequired;++n)tick113(s);ck(!s.panel().releaseRequired,"113 scene neutral arms");}
static void oracle113(J88&j,int count){
 auto state=surface::State::open(native113(j));auto v=j.surface();state.access=v.access();state.player=v.passenger();state.inventory=v.evaStock();state.cargoHold=v.holdStock();state.encounter.unit=v.tool();state.encounter.shield=v.shield();state.vital=v.vital();state.fieldBook=v.book();
 auto re=Ar88::decode(Ar88::encode(j));for(int n=0;n<count;++n){surface::TickInput i;i.dt=.05;i.drive=n<8?.7:-.7;i.jump=n==9;i.thrust=n>12&&n<15?.5:0;i.toolHeld=n%5<3;i.pointer=true;i.toolX=state.player.x+12;i.toolY=state.player.y+5;i.aim.view={state.cameraX,state.cameraY,480,270};
  auto a=surface::advance(state,i,[&](double x){return climate110(state,x);});struct Quiet{void play(const char*,double){}}quiet;state.fieldBook.step(state.inventory,state.cargoHold,i.dt,false,quiet);auto b=re->stepSurface(i);auto live=re->surface();
  ck(a.tool.excavated.has_value()==b.tool.excavated.has_value()&&a.vitals.sealed==b.vitals.sealed,"113 exact shared tick effects/order");ck(live.world().tiles==state.world.tiles&&live.passenger().x==state.player.x&&live.passenger().y==state.player.y&&live.evaStock().slots==state.inventory.slots,"113 independently advanced complete state matches current terrain/physics/stock");
  ck(live.weather().t==state.weather.t&&live.weather().random.a==state.weather.random.a,"113 full weather tick not partial EVA");
 }ck(native113(*re)==snapshot113(state),"113 ALL Native persistent fields exactly match shared complete reference");
}
static void recovery113(bool small){
 auto j=initial113();surface::TickInput h;h.dt=.1;h.thrust=1;for(int n=0;n<420&&j->surface().passenger().fuel>0&&!j->surface().recovery().phase;++n)j->stepSurface(h);
 h.thrust=0;for(int n=0;n<750&&!j->surface().recovery().phase;++n)j->stepSurface(h);
 ck(j->surface().recovery().phase==1&&!j->evaStock().used(),"113 initial real fatal fall seals current bag");round113(j);
 for(int n=0;n<60&&j->surface().recovery().phase;++n)j->stepSurface(h);ck(!j->surface().recovery().phase&&j->surface().vital().health==100,"113 initial full rescue uses BASE suit max, no paid suit grant");round113(j);
 auto row=j->surface().recovery().rows.front();h.dt=.05;for(int n=0;n<450&&!j->recoveryReason(true,row.id).empty();++n){auto v=j->surface();double dx=wrapDelta(v.passenger().x,row.anchor->x,v.world().width());h.drive=std::abs(dx)>6?(dx<0?-1:1):0;h.jump=n%22==0;j->stepSurface(h);}
 ck(j->recoveryReason(true,row.id).empty(),"113 initial actual approach to sealed anchor");auto raw=Ar88::encode(*j);
 if(!small)oom113(raw,[&](J88&x){ck(x.recoveryChange(true,row.id).changed,"113 OOM initial collect");},"initial-collect");
 ck(j->recoveryChange(true,row.id).changed&&j->evaStock().slots==row.load&&j->surface().recovery().rows.empty(),"113 initial collect restores exact favorites only once");auto done=Ar88::encode(*j);ck(!j->recoveryChange(true,row.id).changed&&Ar88::encode(*j)==done,"113 initial replay cannot revive stock");round113(j);
}
#ifndef VY113_NO_MAIN
int main(int argc,char**argv){try{
 bool small=argc>1&&std::string(argv[1])=="--small";
 auto legacy=J88::open(lab89());auto old=Ar88::encode(*legacy);ck(legacy->activateInitialSurface(),"113 activation from valid Native");ck(legacy->flight().surfaceActive(),"113 live state active");bad([&]{legacy->resetFlight();});ck(!legacy->activateInitialSurface(),"113 cannot reinitialize and restore stock");auto j=initial113();round113(j);oracle113(*j,small?8:32);
 auto frozen=Ar88::encode(*j);surface::TickInput i;i.dt=.05;for(int n=0;n<4;++n){auto wrong=i;if(n==0)wrong.dt=0;if(n==1)wrong.drive=2;if(n==2)wrong.toolX=NAN;if(n==3)wrong.weatherParticles=-1;bad([&]{j->stepSurface(wrong);});ck(Ar88::encode(*j)==frozen,"113 invalid resolved tick leaves complete owner untouched");}
 if(!small){oom113(old,[](J88&x){ck(x.activateInitialSurface(),"113 OOM activation");},"activation");oom113(frozen,[](J88&x){surface::TickInput i;i.dt=.05;i.drive=.7;x.stepSurface(i);},"complete-tick");}
 if(j->surface().tool().fire)ck(j->toggleSurfaceTool(),"113 actual switch to drill");auto tiles=j->surface().world().tiles;auto original=j->surface().world().original;auto stock=j->evaStock().slots;bool mined=false;
 for(int n=0;n<180&&!mined;++n){auto v=j->surface();i.toolHeld=true;i.pointer=true;i.toolX=v.passenger().x+10;i.toolY=v.passenger().y+5;mined=bool(j->stepSurface(i).tool.excavated);}
 ck(mined&&j->surface().world().tiles!=tiles&&j->evaStock().slots!=stock,"113 actual mining changes current initial world and bag");round113(j);tiles=j->surface().world().tiles;
 recovery113(small);
 for(int v=24;v<=29;++v){auto nativeBytes=doorstep(native(v));auto oldRecord=parsePrototype(nativeBytes);auto other=J88::open(nativeBytes);ck(other->activateInitialSurface(),"113 all supported Native24to29 activate");auto iolite=bool(other->surface().iolite()),meadow=bool(other->surface().meadow()),probes=bool(other->surface().probes());round113(other);surface::TickInput z;z.dt=.05;other->stepSurface(z);round113(other);ck(bool(other->surface().iolite())==iolite&&bool(other->surface().meadow())==meadow&&bool(other->surface().probes())==probes,"113 presence/absence never reseeded on old edited Native");}
 {auto owner=expedition::SurfaceFlight::open(lab89());auto cp=owner->checkpoint();ck(owner->activateSurface()&&!owner->restore(cp),"113 frame-only checkpoint cannot roll back activated environment");bad([&]{owner->reset();});}
 auto raw=Ar88::encode(*j);{auto p=Ar88::payload(*j);catalog::put(p,"version",catalog::json(4));auto before=Ar88::encode(*j);bad([&]{Ar88::replace(j,wire110(p));});ck(Ar88::encode(*j)==before,"113 return4 disguise rejected");}
 {auto p=Ar88::payload(*j),s=p.get(u"state");catalog::put(s,"nativeSurface",catalog::json("corrupt"));catalog::put(p,"state",s);auto before=Ar88::encode(*j);bad([&]{Ar88::replace(j,wire110(p,5));});ck(Ar88::encode(*j)==before,"113 CRCvalid corrupt Native cannot replace current world");}
 for(int mode=0;mode<3;++mode){auto p=Ar88::payload(*j),state=p.get(u"state"),frame=state.get(u"frame"),passenger=frame.get(u"passenger");
  if(mode==0)catalog::put(passenger,"fuel",catalog::json(99));
  if(mode==1)catalog::put(passenger,"vx",catalog::json(10001));
  if(mode==2)catalog::put(p,"phase",catalog::json("station"));
  catalog::put(frame,"passenger",passenger);catalog::put(state,"frame",frame);catalog::put(p,"state",state);auto before=Ar88::encode(*j);bad([&]{Ar88::replace(j,wire110(p,5));});ck(Ar88::encode(*j)==before,"113 bounded frame/Native fuel/phase attacks preserve whole initial state");
 }
 // IO with actual scene/controller activation and mining from the persisted owner.
 auto root=fs::absolute("qa/initial113-io-"+std::to_string(getpid()));ck(fs::create_directory(root),"113 exclusive IO profile");put88(root/"journey.vyjourney",old);auto scene=Scene113::resume(root.string());arm113(*scene);auto panel=scene->panel();bool activated=false;
 for(size_t k=0;k<panel.buttons.size();++k)if(panel.buttons[k].action==A88::ActivateInitialSurface){ck(panel.buttons[k].enabled,"113 scene explicit activation offered");auto out=scene->activate(panel.stamp,k);activated=out.result.code==Code88::Applied;break;}ck(activated&&scene->controller().journey().surfaceActive()&&scene->panel().releaseRequired,"113 PC activation fences input with actual full owner");arm113(*scene);Scene113::Keys keys;keys.right=true;for(int n=0;n<5;++n)tick113(*scene,keys);tick113(*scene);auto live=Ar88::encode(scene->controller().journey());auto stale=C88::resume(root.string());
 for(auto f:{C88::Fault::BeforeTemp,C88::Fault::MidWrite,C88::Fault::BeforeRename}){arm113(*scene);auto p=scene->panel();auto out=scene->activate(p.stamp,0,f);ck(out.kind==Scene113::Kind::Failure,"113 scene reports failed checkpoint");ck(disk88(root/"journey.vyjourney")==old&&Ar88::encode(scene->controller().journey())==live,"113 IO failure keeps old Native-mode disk/full current live");}
 arm113(*scene);ck(scene->activate(scene->panel().stamp,0).result.durable,"113 retry complete save");ck(Ar88::encode(C88::resume(root.string())->journey())==live,"113 repository exact current initial resume");bad([&]{stale->checkpoint();});ck(disk88(root/"journey.vyjourney")==live,"113 stale writer cannot overwrite newly published initial5");stale.reset();scene.reset();fs::remove_all(root);
 // Actual mining->first flight->transit cancel/load->paid service->return.
 board113(*j);auto cabin=j->evaStock().slots;ck(j->cargoChange(Op88::Send,0,1).changed,"113 actual initial cabin current bag deposit");round113(j);orbit113(*j);round113(j);
 auto destination=catalog::makeSystem(j->orbit()->systemSeed).yard->id;auto orbital=Ar88::encode(*j);auto resources=j->evaStock().slots;
 if(!small)oom113(orbital,[&](J88&x){x.beginTransit(destination);},"first-current-transit");
 j->beginTransit(destination);round113(j);ck(j->cancelTransit()&&j->surfaceActive()&&j->surface().world().tiles==tiles&&j->evaStock().slots==resources,"113 cancellation retains complete current surface and resources");round113(j);
 j->beginTransit(destination);j->stepTransit(1);j->stepTransit(1);round113(j);ck(j->acceptArrival(),"113 first physical arrival accepts complete current history");
 ck(j->station().retainedSurfaceHistory().world().tiles==tiles&&j->station().retainedSurfaceHistory().world().original==original&&j->evaStock().slots==resources,"113 first Session uses current mined stock/edited environment, not original import");
 Adapter88 a{*j};capture(a);enter(a,"A-01");ck(j->exchange(true)&&j->recycle("scrap")==20,"113 actual original service spends mined-trip current stock");a.close();release(a);ck(j->acceptDeparture()&&j->beginReturn(),"113 actual settled first departure/return");land93(*j);ck(j->returning().surface().world().tiles==tiles&&j->evaStock().count(3)==0,"113 edited initial terrain AND spent stock survive first return");
 ck(j->surfaceContext(),"113 returned current EVA still works");ground110(*j);current110(*j);round110(j);
 std::cout<<"INITIAL_GROUND113_CPU_PASS checks="<<checks<<" pointerBits="<<sizeof(void*)*8<<" FULL_INITIAL_TICK_MINE_FIRST_TRIP_CANCEL_SESSION_RETURN_IO=1\n";return 0;
}catch(const std::exception&e){alloc103::track=false;alloc103::fail=-1;std::cerr<<"INITIAL_GROUND113_FAIL "<<e.what()<<'\n';return 1;}}
#endif

//075 tests remain UNCOMPILED. Helpers extracted verbatim in076.
#include "station75_support.hpp"
static_assert(!std::is_copy_constructible<Owner>::value,"single owner");
static_assert(std::is_same<decltype(std::declval<Owner&>().session()),const yard::Session&>::value,"no mutable session escape");
static_assert(std::is_same<decltype(std::declval<Owner&>().retainedSurfaceHistory()),const Flight&>::value,"historical origin is immutable");
int main(){try{
 std::unique_ptr<Transit>missing;ck(!Owner::accept(missing),"missing transit has no receiver");
 // Common072 acceptance: empty/occupied/early/duplicate must preserve both owners.
 std::unique_ptr<yard::Session>empty;
 std::unique_ptr<const yard::Session::Departure>received;
 ck(!yard::DepartureCommit::into(empty,received),"missing session rejected");
 auto standalone=std::make_unique<yard::Session>(0,supply::State{});
 auto before=yard::SessionArchive::encode(*standalone);
 ck(!yard::DepartureCommit::into(standalone,received)&&yard::SessionArchive::encode(*standalone)==before,"early shared commit has no effect");
 standalone->step(.016,0,true,false);standalone->step(3.4,0,false,false);
 standalone->step(.016,0,true,false);standalone->step(2.8,0,false,false);
 ck(yard::DepartureCommit::into(standalone,received)&&standalone->settled(),"shared staged receiver");
 before=yard::SessionArchive::encode(*standalone);
 ck(!yard::DepartureCommit::into(standalone,received)&&yard::SessionArchive::encode(*standalone)==before,"shared duplicate rejected");
 auto other=std::make_unique<yard::Session>(0,supply::State{});
 before=yard::SessionArchive::encode(*other);
 ck(!yard::DepartureCommit::into(other,received)&&yard::SessionArchive::encode(*other)==before,"occupied receiver never overwritten");
 int tours=0,revisits=0;
 for(int version=25;version<=29;++version){
  auto raw=doorstep(native(version));auto f=Flight::open(raw);ascend(*f);
  const auto*world=&f->world();auto tiles=f->world().tiles;
  auto seed=f->orbit()->systemSeed;auto system=catalog::makeSystem(seed);
  auto t=Transit::depart(f,system.yard->id);auto*transit=t.get();
  ck(!Owner::accept(t)&&t.get()==transit&&t->travelling(),"travelling transit not adopted");
  t->step(.8);t->step(.9);before=yard::SessionArchive::encode(t->yard());
  ck(!Owner::accept(t)&&yard::SessionArchive::encode(t->yard())==before,"arrival is not completed physical departure");
  auto oldCheckpoint=t->yard().checkpoint();
  {
   Arrival a{*t};capture(a);enter(a,"A-01");
   ck(t->yard().exchange(true)&&t->yard().recycle("scrap")==64&&t->yard().recycle("iron")==1,"earned65CR");
   ck(t->yard().exchange(false)&&t->yard().vendKit().empty(),"N01 purchase");enter(a,"B-01");
   for(auto id:workshop::BRANCHES)ck(t->yard().upgrade(id).empty(),"upgrade");
   ck(t->yard().environment(true),"environment page");
   for(auto id:workshop::CHANNELS)ck(t->yard().liner(id).empty(),"liner");
   enter(a,catalog::recyclerRoom(visit(a).def()));ck(t->yard().mill(catalog::json(4)).error.empty(),"mill once");
   enter(a,"M-01");ck(t->yard().buyCore().empty(),"core component purchase");release(a);
  }
  auto expectedState=state(t->yard()),expectedTool=::tool(t->yard());
  auto fuel=t->yard().yard().visit().fuel;auto seen=t->yard().yard().visit().seen;
  auto owner=Owner::accept(t);
  ck(owner&&!t&&owner->holding()&&owner->session().settled(),"actual074 owner consumed once");
  ck(!Owner::accept(t)&&!owner->acceptDeparture(),"no repeated acceptance");
  ck(owner->systemSeed()==seed&&owner->body()==system.yard->id,"receiver remains at station, not historical planet");
  ck(owner->resources().fuel()==fuel&&state(owner->session())==expectedState&&::tool(owner->session())==expectedTool,"full current extended resources, not historic surface stocks");
  bad([&]{owner->recycle();});bad([&]{owner->step(.1,0,true,false);});
  for(int repeat=0;repeat<3;++repeat){
   auto currentState=state(owner->session()),currentTool=::tool(owner->session());
   ck(owner->dockAgain()&&!owner->holding()&&!owner->dockAgain(),"single active repeat visit");
   ck(owner->visitNumber()==uint64_t(repeat+2),"monotonic visit count");
   ck(state(owner->session())==currentState&&::tool(owner->session())==currentTool,"no tool renormalization, gifts, CR/item/mill/core loss");
   ck(owner->session().tool()->cap()==10&&owner->session().tool()->heat()==8&&owner->session().tool()->lock()==1.75,"live upgraded locked heat not inflated tocap");
   ck(owner->session().yard().visit().seen==seen,"visited rooms retained");
   auto payload=yard::SessionArchive::payload(owner->session());
   ck(payload.get(u"origin").get(u"visit").get(u"clock").number==0,"archive071 origin clock invariant");
   ck(web::stringify(payload.get(u"origin").get(u"state"))==currentState,"origin of repeat visit is current resources");
   bad([&]{owner->resources();});
   before=yard::SessionArchive::encode(owner->session());
   ck(!owner->acceptDeparture()&&yard::SessionArchive::encode(owner->session())==before,"repeat hold cannot skip capture/release");
   yard::Session foreign(seed,supply::State{});ck(!foreign.restore(oldCheckpoint),"no previous lineage reset");
   for(double dt:{0.,-1.,std::numeric_limits<double>::quiet_NaN()})bad([&]{owner->step(dt,0,false,false);});
   ck(yard::SessionArchive::encode(owner->session())==before,"invalid ticks preserve active owner");
   capture(*owner);release(*owner);
   ck(owner->acceptDeparture()&&owner->holding()&&!owner->acceptDeparture(),"repeat departure accepted once");
   ck(state(owner->session())==currentState&&::tool(owner->session())==currentTool&&owner->resources().fuel()==fuel,"repeat cycle preserves current resource balance");
   ++revisits;
  }
  ck(&owner->retainedSurfaceHistory().world()==world&&world->tiles==tiles&&owner->retainedSurfaceHistory().retainedSurface()==raw,"same edited allocation and exact historical bytes through all visits");
  ++tours;
 }
 std::cout<<"STATION75_CPU_PASS tours="<<tours<<" revisits="<<revisits<<" checks="<<checks<<" pointerBits="<<sizeof(void*)*8<<" NO_APP_OR_EXPEDITION_DISK=1\n";
}catch(const std::exception&e){std::cerr<<"STATION75_FAIL "<<e.what()<<'\n';return 1;}}

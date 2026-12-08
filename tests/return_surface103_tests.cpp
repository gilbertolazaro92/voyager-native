// Allocation failures target real transaction allocations, not production fault hooks.
#include <cstdlib>
#include <new>
#include <cstddef>
namespace alloc103 {inline long fail=-1,count=0;inline bool track=false;}
void*operator new(std::size_t n){if(alloc103::track){long i=alloc103::count++;if(i==alloc103::fail)throw std::bad_alloc();}if(auto p=std::malloc(n?n:1))return p;throw std::bad_alloc();}
void*operator new[](std::size_t n){return ::operator new(n);}
void operator delete(void*p)noexcept{std::free(p);}void operator delete[](void*p)noexcept{std::free(p);}
void operator delete(void*p,std::size_t)noexcept{std::free(p);}void operator delete[](void*p,std::size_t)noexcept{std::free(p);}
#if defined(__SANITIZE_ADDRESS__)
// ASan intercepts the library's nothrow new separately. Pair those optional
// buffers with malloc too; do NOT suppress alloc-dealloc-mismatch diagnostics.
// Optional nothrow buffers are not failure-injected: stable_sort may fall back.
void*operator new(std::size_t n,const std::nothrow_t&)noexcept{return std::malloc(n?n:1);}
void*operator new[](std::size_t n,const std::nothrow_t&)noexcept{return std::malloc(n?n:1);}
void operator delete(void*p,const std::nothrow_t&)noexcept{std::free(p);}
void operator delete[](void*p,const std::nothrow_t&)noexcept{std::free(p);}
#endif

#define main return96_regression103
#include "return96_tests.cpp"
#undef main
#include "suit98_current_support.hpp"
#include <type_traits>
static void surface103(const J88&j){
 const auto&r=j.returning();auto s=r.surface();const auto&v=r.resources().state();auto caps=r.capabilities();
 ck(s.evaStock().slots==v.eva.slots&&s.holdStock().slots==v.cargo.slots,"103 State bags exactly current settled resources, not historical stock");
 ck(&j.evaStock()==&s.evaStock()&&&j.holdStock()==&s.holdStock(),"103 Journey resource consumers actually read adopted State");
 ck(s.vital().health==v.health&&s.shield().value==v.shield&&s.shield().delay==v.shieldRechargeDelay&&s.passenger().fuel==v.jetFuel,"103 vitals and jet from CURRENT complete equipment owner");
 ck(s.capabilities().levels()==caps.levels(),"103 same actual current ranks in surface view");
 const auto&a=s.access();const auto&b=r.trajectory().ship();const auto&p=s.passenger();const auto&e=r.trajectory().passenger();
 ck(a.x==b.x&&a.y==b.y&&a.phase==b.phase&&a.fuel==b.fuel&&a.clock==b.clock&&a.hatch==b.hatch&&a.ramp==b.ramp&&a.pilot==b.pilot,"103 surface access follows live physical cabin after every publication/load");
 ck(p.x==e.x&&p.y==e.y&&p.t==e.t&&p.vx==e.vx&&p.vy==e.vy&&p.fuel==e.fuel,"103 surface passenger is current physical frame");
 if(auto&t=r.resources().tool()){
  const auto&u=s.tool();ck(u.fire==t->fire()&&u.waitRelease==t->waitRelease()&&u.heat==t->heat()&&u.lock==t->lock()&&u.delay==t->delay()&&u.angle==t->angle()&&u.flash==t->flash(),"103 exact tool bridge, no fit/heat normalization or injected ammo");u.validate(caps);
 }
 ck(s.anchor()==r.trajectory().habitat().anchorX&&s.crust()==r.trajectory().habitat().crust,"103 procedural berth and virgin crust are retained, not moved to current landing longitude");
 ck(s.world().tiles==r.trajectory().world().tiles&&s.world().original==r.trajectory().world().original&&s.world().iceCaps==r.trajectory().world().iceCaps,"103 edited terrain adopted without fieldLayout replay");
 ck(&s.vegetation().nativeTrees!=&r.trajectory().habitat().trees,"103 independent CPU flora, no borrowed renderer or historic container");
 ck(s.vegetation().nativeTrees.size()==r.trajectory().habitat().trees.size()&&s.vegetation().nativePlants.size()==r.trajectory().habitat().plants.size(),"103 complete retained vegetation adopted");
 s.vital().validate(caps);s.shield().validate(caps);
 static_assert(std::is_same_v<decltype(s.world()),const World&>);
 static_assert(std::is_same_v<decltype(s.evaStock()),const Inventory&>);
}
static std::string environment103(const J88&j){auto s=j.returning().surface();std::ostringstream o;o<<std::setprecision(17)<<s.anchor()<<' ';for(auto k:s.world().tiles)o<<int(k)<<',';for(auto k:s.crust())o<<k<<',';water::write(o,s.water());water::write(o,s.lava());for(const auto&t:s.vegetation().nativeTrees)o<<t.x<<','<<t.y<<','<<t.cut<<','<<t.planted<<','<<t.phase<<','<<t.time<<';';for(const auto&p:s.vegetation().nativePlants)o<<p.x<<','<<p.y<<','<<p.cut<<';';return o.str();}
static void reload103(std::unique_ptr<J88>&j){auto b=Ar88::encode(*j);auto e=environment103(*j);auto next=Ar88::decode(b);surface103(*next);ck(Ar88::encode(*next)==b&&environment103(*next)==e,"103 Journey1to3 contract reconstructs adopted current surface exactly, no second serialized stock");j.swap(next);}
static std::unique_ptr<J88>fromNative103(int v){
 auto j=J88::open(doorstep(native(v)));ck(j->context(),"103 board real Native");for(int n=0;n<1000&&!j->flight().ship().seated();++n)j->stepFlight(.025);ck(j->primary(),"103 ignite real Native");for(int n=0;n<3000&&!j->orbit();++n)j->stepFlight(.025,0,-1);ck(bool(j->orbit()),"103 physical catalog orbit");auto system=catalog::makeSystem(j->orbit()->systemSeed);j->beginTransit(system.yard->id);j->stepTransit(1);j->stepTransit(1);ck(j->acceptArrival(),"103 legitimate arrived station");Adapter88 a{*j};capture(a);release(a);ck(j->acceptDeparture()&&j->beginReturn(),"103 real departure accepts current materialization");return j;
}
template<class Prep,class Change>static void failure103(const std::string&raw,Prep prepare,Change change){
 auto dry=Ar88::decode(raw);prepare(*dry);alloc103::count=0;alloc103::track=true;bool applied=false;
 try{applied=change(*dry);}catch(...){alloc103::track=false;throw;}alloc103::track=false;long total=alloc103::count;ck(applied&&total>0,"103 allocation test real successful change");surface103(*dry);
 std::set<long>points{0,1,2,total-1,total-2,total-3};for(int k=1;k<8;++k)points.insert(total*k/8);
 for(long n:points){if(n<0||n>=total)continue;auto j=Ar88::decode(raw);prepare(*j);auto before=Ar88::encode(*j),env=environment103(*j),modal=j->modal();alloc103::count=0;alloc103::fail=n;alloc103::track=true;bool hit=false;try{(void)change(*j);}catch(const std::exception&){hit=true;}alloc103::track=false;alloc103::fail=-1;
  ck(hit,"103 sampled allocator failure hit before publication");ck(Ar88::encode(*j)==before&&environment103(*j)==env&&j->modal()==modal,"103 allocation failure preserves geometry, State, bags, receipt, core and modal together");surface103(*j);
 }
}
int main(int argc,char**argv){try{
 bool small=argc>1&&std::string(argv[1])=="--small";
 ck(return96_regression103(argc,argv)==0,"103 complete immediate current reactor/cargo/IO regression");
 for(int v=25;v<=29;++v){auto j=fromNative103(v);surface103(*j);auto environment=environment103(*j);j->stepFlight(1);j->stepFlight(1);ck(j->primary(),"103 land from actual orbit");for(int n=0;n<4000&&!j->returning().cargoReady();++n){j->stepFlight(.025);if(n%211==0)surface103(*j);}surface103(*j);ck(j->returning().cargoReady()&&environment103(*j)==environment,"103 flight and landing do not simulate historical ecology or hazards");reload103(j);}
 auto paid=returnedSuit98();surface103(*paid);ck(paid->returning().surface().capabilities().maxJet()==120,"103 adopted current paid suit not base Native profile");reload103(paid);
 auto j=purchasedReturn96();land93(*j);surface103(*j);auto raw=Ar88::encode(*j);auto env=environment103(*j);
 failure103(raw,[](J88&){},[](J88&j){return j.cargoChange(Op88::FavoriteEva,coreSlot89(j)).changed;});
 failure103(raw,[](J88&){},[](J88&j){return j.cargoChange(Op88::Withdraw,31,64).changed;});
 failure103(raw,[](J88&){},[](J88&j){return j.reactorChange(true,coreSlot89(j)).changed;});
 ck(j->reactorChange(true,coreSlot89(*j)).changed,"103 real install for charging allocation test");surface103(*j);raw=Ar88::encode(*j);
 failure103(raw,[](J88&j){ck(j.systems(true),"103 prepare actual charge card");},[](J88&j){return j.reactorChange(false).changed;});
 ck(j->systems(true)&&j->reactorChange(false).n==60,"103 full joint recharge");surface103(*j);conserved96(*j);ck(environment103(*j)==env,"103 all current resource operations preserve complete environment");reload103(j);
 auto before=Ar88::encode(*j);for(double dt:{0.,-1.,1.01,std::numeric_limits<double>::infinity(),std::numeric_limits<double>::quiet_NaN()}){bad([&]{j->stepFlight(dt);});ck(Ar88::encode(*j)==before,"103 invalid physical frame cannot publish half a projection");surface103(*j);}
 // Current paid fixture has 7 protected ore, while retained Native owns67.
 auto spent=load93();land93(*spent);surface103(*spent);ck(spent->returning().surface().evaStock().count(2)==7&&spent->returning().trajectory().evaStock().count(2)==67,"103 current State explicitly differs from frozen stock");ck(spent->cargoChange(Op88::FavoriteEva,3).changed&&spent->systems(true)&&spent->reactorChange(false).n==7,"103 only current ore can be spent");surface103(*spent);reload103(spent);ck(spent->evaStock().count(2)==0,"103 no historical resurrection after reload");
 if(!small){j->systems(false);for(int n=0;n<500&&j->returning().trajectory().ship().fuel<100;++n)j->stepFlight(.025);ck(j->primary(),"103 relaunch current materialization");for(int n=0;n<6000&&!j->orbit();++n)j->stepFlight(.025,1,-1);surface103(*j);reload103(j);auto sys=catalog::makeSystem(j->orbit()->systemSeed);j->beginTransit(sys.yard->id);j->stepTransit(.5);surface103(*j);reload103(j);ck(j->cancelTransit(),"103 cancel repeat passage keeps current adopted State");surface103(*j);j->beginTransit(sys.yard->id);j->stepTransit(1);j->stepTransit(1);surface103(*j);reload103(j);ck(j->acceptArrival(),"103 actual repeat arrival consumes same resources, not history");Adapter88 a{*j};capture(a);release(a);ck(j->acceptDeparture()&&j->beginReturn(),"103 second real return adoption");surface103(*j);ck(j->returning().resources().state().core.charge==60&&j->evaStock().count(1)==0,"103 repeated station circuit cannot undo returned payment");}
 std::cout<<"RETURN_SURFACE103_CPU_PASS checks="<<checks<<" pointerBits="<<sizeof(void*)*8<<" STATE_CURRENT_RECEIPT_POSE_JOINT=1 NO_FREE_EVA=1 NO_NEW_FORMAT=1\n";return 0;
}catch(const std::exception&e){alloc103::track=false;std::cerr<<"RETURN_SURFACE103_FAIL "<<e.what()<<'\n';return 1;}}

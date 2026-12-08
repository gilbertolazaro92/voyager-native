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

#include "return96_support.hpp"
#include "suit98_current_support.hpp"
#include <chrono>
static void trace109(const J88&j,const char*label){auto b=Ar88::encode(j);if(const char*d=std::getenv("VY109_TRACE_DIR")){std::ofstream o(std::filesystem::path(d)/(std::string(label)+".vyjourney"),std::ios::binary);o<<b;ck(bool(o),"109 trace output");}std::cout<<"TRACE109 "<<label<<" bytes="<<b.size()<<" crc="<<::crc32(0,reinterpret_cast<const Bytef*>(b.data()),uInt(b.size()))<<'\n';}
static std::unique_ptr<J88>arrival109(){auto j=J88::open(lab89());ck(j->context(),"109 board");for(int n=0;n<1000&&!j->flight().ship().seated();++n)j->stepFlight(.025);ck(j->primary(),"109 launch");for(int n=0;n<2000&&!j->orbit();++n)j->stepFlight(.025,0,-1);ck(bool(j->orbit()),"109 orbit");auto sys=catalog::makeSystem(j->orbit()->systemSeed);j->beginTransit(sys.yard->id);j->stepTransit(1);j->stepTransit(1);return j;}
// Sample first/last8 and16 interior real allocations per PRIVATE transition. Same valid source
// loaded afresh per injection; serializing occurs with the injector OFF. No product hook.
template<class Op>static void atomic109(J88&j,Op operation,const char*name){
 auto before=Ar88::encode(j);auto dry=Ar88::decode(before);alloc103::count=0;alloc103::fail=-1;alloc103::track=true;
 bool success=false;try{success=operation(*dry);}catch(...){alloc103::track=false;throw;}alloc103::track=false;long total=alloc103::count;
 ck(success&&total>0,"109 complete dry staged transition");
 std::set<long>points;for(long n=0;n<std::min(8L,total);++n){points.insert(n);points.insert(total-1-n);}for(long n=1;n<17;++n)points.insert(total*n/17);
 int failures=0,absorbed=0;
 auto expected=Ar88::encode(*dry);
 for(long n:points){auto probe=Ar88::decode(before);alloc103::count=0;alloc103::fail=n;alloc103::track=true;bool failed=false,applied=false;
  try{applied=operation(*probe);}catch(const std::exception&){failed=true;}catch(...){alloc103::track=false;throw;}
  alloc103::track=false;
  if(failed){++failures;ck(Ar88::encode(*probe)==before,"109 throwing allocation path leaves complete original owner unchanged");}
  else{++absorbed;ck(applied&&Ar88::encode(*probe)==expected,"109 optional/internal absorbed allocation failure yields complete valid candidate, never mixed state");}
 }
 ck(failures>0,"109 real throwing preparation failures exercised");
 alloc103::fail=-1;ck(operation(j),"109 commit after all sampled failures");
 ck(Ar88::encode(j)==Ar88::encode(*dry),"109 fault-free retry exactly equals independently staged candidate");
 std::cout<<"OOM109 "<<name<<" sites="<<total<<" sampled="<<points.size()<<" rejected="<<failures<<" absorbed="<<absorbed<<'\n';
}
int main(int argc,char**argv){try{
 bool trace=argc>1&&std::string(argv[1])=="--trace";
 auto t=std::chrono::steady_clock::now();
 auto j=arrival109();trace109(*j,"arrival-ready");
 auto raw=j->transit().retainedOrigin().retainedSurface();const World*world=&j->transit().retainedOrigin().world();
 if(trace)ck(j->acceptArrival(),"109 arrival");else atomic109(*j,[](J88&x){return x.acceptArrival();},"arrival");
 trace109(*j,"station");
#ifdef EXPECT_SHARED109
 ck(&j->station().retainedSurfaceHistory().world()==world,"109 arrival shares validated immutable edited terrain, no regeneration");
#endif
 Adapter88 a{*j};capture(a);enter(a,"A-01");ck(j->exchange(true)&&j->recycle("scrap")==20,"109 earn credits");a.close();enter(a,"B-01");
 for(auto id:workshop::BRANCHES)ck(j->upgrade(id).empty(),"109 real paid full six-module profile");a.close();release(a);ck(j->acceptDeparture(),"109 actual departure");trace109(*j,"held-paid");
 auto paid=j->station().resources().state().eva.slots;world=&j->station().retainedSurfaceHistory().world();
 if(trace)ck(j->beginReturn(),"109 return");else atomic109(*j,[](J88&x){return x.beginReturn();},"return");
#ifdef EXPECT_SHARED109
 ck(&j->returning().trajectory().world()==world,"109 return trajectory shares only immutable history");
 ck(&j->returning().surface().world()!=world,"109 complete mutable surface does not alias frozen terrain");
 ck(&j->returning().surface().water()!=&j->returning().trajectory().retainedSystems().water,"109 water queues are independently owned");
 ck(&j->returning().surface().vegetation().nativeTrees!=&j->returning().trajectory().habitat().trees,"109 flora never aliases history");
#endif
 ck(j->returning().trajectory().retainedSurface()==raw&&j->evaStock().slots==paid,"109 private staging retains actual paid stock separately from history");trace109(*j,"return-transit");
 // Compare ALL Native-persistent environmental systems against independent full
 // loader on Native24..29 below; current receipt/physical pose checked separately.
 auto baseline=surface::State::open(raw);auto view=j->returning().surface();
 ck(view.world().tiles==baseline.world.tiles&&view.world().original==baseline.world.original&&view.world().iceCaps==baseline.world.iceCaps,"109 exact full edited/natural/ice materialization");
 ck(view.crust()==baseline.crust&&view.anchor()==baseline.surfaceShipX,"109 original geological anchor and crust, no landing re-anchor");
 ck(view.vital().health==j->returning().resources().state().health&&view.passenger().fuel==j->returning().resources().state().jetFuel&&view.tool().heat==j->returning().resources().tool()->heat(),"109 current extended vitals/tool remain authoritative");
 land93(*j);trace109(*j,"landed");ck(!j->context(),"109 no partial EVA exposed without complete environmental archive");
 auto bytes=Ar88::encode(*j);auto reload=Ar88::decode(bytes);ck(Ar88::encode(*reload)==bytes,"109 existing Journey2 decoder strict and exact");
 ck(j->cargoChange(Op88::FavoriteEva,3).changed,"109 current cabin favorite");trace109(*j,"cargo");
 for(int n=0;n<500&&j->returning().trajectory().ship().fuel<100;++n)j->stepFlight(.025);
 ck(j->primary(),"109 relaunch");for(int n=0;n<6000&&!j->orbit();++n)j->stepFlight(.025,0,-1);ck(bool(j->orbit()),"109 repeat orbit");
 auto sys=catalog::makeSystem(j->orbit()->systemSeed);j->beginTransit(sys.yard->id);j->stepTransit(1);j->stepTransit(1);trace109(*j,"repeat-ready");world=&j->returning().trajectory().world();
 if(trace)ck(j->acceptArrival(),"109 revisit");else atomic109(*j,[](J88&x){return x.acceptArrival();},"revisit");
#ifdef EXPECT_SHARED109
 ck(&j->station().retainedSurfaceHistory().world()==world,"109 repeat station shares immutable history only");
#endif
 trace109(*j,"repeat-station");ck(j->station().visitNumber()==2&&j->evaStock().slots[3].favorite==false,"109 actual repeat visit keeps current favorite and visit serial");
 capture(a);release(a);ck(j->acceptDeparture()&&j->beginReturn(),"109 second paid return");trace109(*j,"second-return");
 auto elapsed=std::chrono::duration<double>(std::chrono::steady_clock::now()-t).count();
 std::cout<<"OWNER_STAGING109_CPU_PASS checks="<<checks<<" pointerBits="<<sizeof(void*)*8<<" seconds="<<elapsed<<" NO_NEW_FORMAT=1 NO_FREE_EVA=1\n";return 0;
}catch(const std::exception&e){alloc103::track=false;std::cerr<<"OWNER_STAGING109_FAIL "<<e.what()<<'\n';return 1;}}

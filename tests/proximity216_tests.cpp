#include "../src/cultivation.hpp"
#include "../src/ship_surface.hpp"
#include "reference216-cultivation.hpp"
#include "reference216-ship.hpp"
#include <iostream>
#include <chrono>
#include <sstream>
#include <cstdlib>
#include <new>
namespace heap216 { bool track=false;long fail=-1;size_t calls=0; }
void*operator new(size_t n){if(heap216::track){++heap216::calls;if(heap216::fail==0){heap216::fail=-1;throw std::bad_alloc();}if(heap216::fail>0)--heap216::fail;}if(auto p=std::malloc(n?n:1))return p;throw std::bad_alloc();}
void operator delete(void*p)noexcept{std::free(p);}void operator delete(void*p,size_t)noexcept{std::free(p);}
void*operator new[](size_t n){return ::operator new(n);}void operator delete[](void*p)noexcept{std::free(p);}void operator delete[](void*p,size_t)noexcept{std::free(p);}
using namespace vy;
size_t checks216=0;
void ck216(bool b,const char*s){++checks216;if(!b)throw std::runtime_error(s);}
uint32_t random216=216;
uint32_t rnd216(){random216^=random216<<13;random216^=random216>>17;random216^=random216<<5;return random216;}
bool same216(const generation::Tree&a,const generation::Tree&b){return a.x==b.x&&a.y==b.y&&a.blocks==b.blocks&&a.height==b.height&&a.width==b.width&&a.kind==b.kind&&a.variant==b.variant&&a.time==b.time&&a.cut==b.cut&&a.phase==b.phase&&a.planted==b.planted;}
bool same216(const std::vector<generation::Tree>&a,const std::vector<generation::Tree>&b){if(a.size()!=b.size())return false;for(size_t i=0;i<a.size();++i)if(!same216(a[i],b[i]))return false;return true;}
std::vector<generation::Tree> trees216(int n,int width){std::vector<generation::Tree>v;for(int i=0;i<n;++i){generation::Tree t;t.x=int(rnd216()%uint32_t(width+100))-50;t.kind="roble";t.cut=i%7==0;t.phase=i%3;t.y=320;t.blocks=4;t.height=64;t.width=40;t.variant=.25;v.push_back(t);}return v;}
World world216(int cols){World w;w.cols=cols;w.rows=64;w.seed=216;w.surface.assign(cols,320);w.tiles.assign(size_t(cols)*64,1);w.original=w.tiles;w.spawnX=128;return w;}
void mask216(){
 for(int cols:{1,2,15,32,64,65,257,2048,65536,FloraColumns216::maxColumns})for(int n:{0,1,31,32,79,777}){
  auto trees=trees216(n,cols*16);if(n>4){trees[0].x=-1;trees[0].cut=0;trees[1].x=-16;trees[2].x=cols*16;trees[3].x=0;trees[3].cut=1;trees[4].x=INT32_MAX;}
  for(auto rule:{FloraColumns216::Rule::Plant,FloraColumns216::Rule::Berth}){
   FloraColumns216 m(cols,trees,rule);ck216(m.ready(),"216 ephemeral occupancy ready even for empty staged garden");ck216(m.bytes()<=(size_t(FloraColumns216::maxColumns)+63)/64*8,"216 mask memory bound");
   for(int i=0;i<160;++i){int col=i<4?i-1:int(rnd216()%uint32_t(cols+1));bool expected=false;
    for(auto&t:trees)if(!t.cut&&(rule==FloraColumns216::Rule::Plant?int(t.x/TILE):int(std::floor(t.x/16.)))==col)expected=true;
    if(m.ready())ck216(m.contains(col)==(col>=0&&col<cols&&expected),"216 independent occupancy oracle including nonwrapped external coords");
   }
   if(m.ready()){heap216::calls=0;heap216::track=true;for(int i=0;i<500;++i){m.mark(i%cols);if(!m.contains(i%cols))std::abort();}heap216::track=false;ck216(heap216::calls==0,"216 queries/mark no heap");}
  }
 }
 auto trees=trees216(64,4096);
 for(int col:{-1,0,FloraColumns216::maxColumns+1}){FloraColumns216 m(col,trees,FloraColumns216::Rule::Berth);ck216(!m.ready()&&m.bytes()==0,"216 out-of-budget safe fallback");}
 heap216::track=true;heap216::fail=0;FloraColumns216 m(256,trees,FloraColumns216::Rule::Plant);heap216::track=false;heap216::fail=-1;ck216(!m.ready()&&m.bytes()==0,"216 optional allocation failure no mask publication");
 std::cout<<"MASK216 independent_modes=2 onebit_per_column=1 maxBytes=131072\n";
}
void berth216(){size_t pairs=0;
 for(int cols:{1,16,65,256,2048})for(int count:{0,1,31,32,200}){
  auto w=world216(cols);auto trees=trees216(count,cols*16);
  for(int c=0;c<cols;++c)w.surface[c]=320+16*((c/9)%3);
  ship::Reservations r;reference216ship::Reservations oldr;
  for(int k=0;k<6;++k){if(k==1){r.ruins.push_back({13,true});oldr.ruins.push_back({13,true});}if(k==2){r.habitation=77;oldr.habitation=77;}if(k==3){for(auto&t:trees)t.cut^=1;}if(k==4){std::reverse(trees.begin(),trees.end());if(!trees.empty())trees[0].x=-1;}if(k==5){r.beacon=ship::Beacon{cols*8.,61};oldr.beacon=reference216ship::Beacon{cols*8.,61};}
   double near=k==0?-33.125:k==1?cols*16.-.125:k==2?1e8:double(int(rnd216()%100000)-50000)/3.;auto before=trees;
   double expected=reference216ship::berth(w,trees,near,oldr);double got=ship::berth(w,trees,near,r);
   ck216(std::memcmp(&expected,&got,sizeof(double))==0,"216 berth literal215 exact bits/ties/reservations/seams");ck216(same216(trees,before),"216 berth read-only");
   if(count>0){heap216::track=true;heap216::fail=0;double fallback=ship::berth(w,trees,near,r);heap216::track=false;heap216::fail=-1;ck216(fallback==expected,"216 berth OOM full scan exact");}
   ++pairs;
  }
 }
 std::cout<<"BERTH216 literal215_pairs="<<pairs<<" OOM_exact=1\n";
}
void garden216(){size_t pairs=0;
 for(int count:{0,1,31,32,300})for(int planted:{0,1,2,17,100}){
  auto w=world216(2048);generation::Planet p;p.world=w;p.biomes.assign(w.cols,generation::Template);p.sterile=false;
  auto trees=trees216(count,w.cols*16);for(size_t i=0;i<trees.size();++i){trees[i].x=int(i)*32+8;trees[i].cut=i%11==0;}
  cultivation::Garden g;reference216cultivation::Garden oldg;
  for(int i=0;i<planted;++i){int col=1000+i;g.push_back({col,i%2?"abeto":"roble",i%3,i%3==2?0.:.25});oldg.push_back({col,i%2?"abeto":"roble",i%3,i%3==2?0.:.25});}
  auto a=trees,b=trees;cultivation::install(g,w,p,a);reference216cultivation::install(oldg,w,p,b);ck216(same216(a,b),"216 staged garden exact215 complete geometry/order/clocks");
  auto copy=g;auto captured=cultivation::capture(a);ck216(captured.size()==g.size(),"216 loaded garden capture count");
  if(!g.empty()){
   for(int fault=0;fault<5;++fault){auto bad=g;switch(fault){case 0:bad.push_back(bad[0]);break;case 1:bad.back().column=-1;break;case 2:bad.back().kind="invalid";break;case 3:bad.back().phase=3;break;case 4:bad.back().time=INFINITY;break;}
    auto next=trees;bool failed=false;try{cultivation::install(bad,w,p,next);}catch(const std::exception&){failed=true;}ck216(failed&&same216(next,trees),"216 invalid garden strong preservation");
   }
   auto occupied=trees;generation::Tree t;t.x=g[0].column*16+8;occupied.push_back(t);auto before=occupied;bool failed=false;try{cultivation::install(g,w,p,occupied);}catch(const std::exception&){failed=true;}ck216(failed&&same216(occupied,before),"216 occupied garden full rollback");
  }
  // Inject each mandatory or optional allocation: success is exact; failure
  // before publication leaves input unchanged, including mask after next-copy.
  if(count==32&&planted==17){int failures=0,successes=0;
   for(int position=0;position<70;++position){auto next=trees;heap216::track=true;heap216::fail=position;bool failed=false;try{cultivation::install(g,w,p,next);}catch(const std::bad_alloc&){failed=true;}heap216::track=false;heap216::fail=-1;if(position==int(g.size())+1)ck216(!failed,"216 garden mask allocation specifically falls back successfully");if(failed){++failures;ck216(same216(next,trees),"216 allocation failure preserves original garden");}else{++successes;ck216(same216(next,b),"216 optional mask OOM fallback complete garden exact");}}
   ck216(failures>10&&successes>0,"216 allocation positions include validation/copy/mask/append");std::cout<<"GARDEN216 injected_positions=70 failures="<<failures<<" successes="<<successes<<'\n';
  }
  ++pairs;
 }
 // Original direct planting path still consumes one seed and compacts cut
 // planted history only after successful staged append; no retained index.
 auto w=world216(256);std::vector<generation::Biome> bio(256,generation::Template);auto ts=trees216(40,4096);for(auto&t:ts)t.x=8;ts[0].planted=1;ts[0].cut=1;
 Inventory a,b;a.slots[3]={11,3,true};b=a;auto x=ts,y=ts;
 bool yes=cultivation::plant(w,bio,false,x,a,22,3);bool oldyes=reference216cultivation::plant(w,bio,false,y,b,22,3);ck216(yes&&yes==oldyes&&a==b&&same216(x,y),"216 live planting seed/compaction exact215");
 auto unchanged=x;auto bag=a;ck216(!cultivation::plant(w,bio,false,x,a,22,3)&&same216(x,unchanged)&&a==bag,"216 occupied live planting no seed loss");
 auto changed=ts;changed[0].x=22*16+8;changed[0].planted=0;changed[0].cut=0;ck216(!cultivation::candidate(w,bio,false,changed,22),"216 equal-size replacement reads live coords/cuts");
 std::cout<<"GARDEN216 literal215_pairs="<<pairs<<" live_plant_seed_compaction=1\n";
}
void generated216(){size_t pairs=0;
 for(const char*type:{"garden","desert","frozen","barren","normal"})for(uint32_t seed:{1u,27u,216u}){
  generation::Options options;options.seed=seed;options.type=type;generation::Planet p(options);
  for(int k=0;k<4;++k){auto trees=p.trees;auto expected=reference216ship::berth(p.world,trees,p.world.spawnX+k*577.25);auto got=ship::berth(p.world,trees,p.world.spawnX+k*577.25);ck216(expected==got,"216 generated planet native215 berth exact");
   for(auto&t:trees)if(k==1)t.cut^=1;else if(k==2)t.x+=17;else if(k==3)t.phase=0;
   if(k==3)std::reverse(trees.begin(),trees.end());
   ck216(ship::berth(p.world,trees,-33.25)==reference216ship::berth(p.world,trees,-33.25),"216 edited/reordered same-size generated trees rebuild ephemeral mask");++pairs;
  }
 }
 World huge;huge.cols=FloraColumns216::maxColumns+1;huge.rows=64;huge.surface.assign(huge.cols,320);auto trees=trees216(32,32768);
 ck216(ship::berth(huge,trees,300.25)==reference216ship::berth(huge,trees,300.25),"216 over-budget berth exact allocation-free mask fallback");
 std::cout<<"GENERATED216 planet_types=5 seeds=3 default_and_mutated_pairs="<<pairs<<" over_budget_exact=1\n";
}
volatile double benchSink216=0;
void bench216(){auto w=world216(8192);auto trees=trees216(6000,w.cols*16);generation::Planet p;p.world=w;p.biomes.assign(w.cols,generation::Template);p.sterile=false;for(size_t i=0;i<trees.size();++i)trees[i].x=int(i%3000)*16+8;
 cultivation::Garden g;reference216cultivation::Garden oldg;for(int i=0;i<1500;++i){g.push_back({4000+i,"roble",2,0});oldg.push_back({4000+i,"roble",2,0});}
 auto time=[](auto f){auto start=std::chrono::steady_clock::now();f();return std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-start).count();};
 for(int k=0;k<5;++k){double a=0,b=0,c=0,d=0;auto oldBerth=[&]{for(int i=0;i<100;++i)benchSink216=reference216ship::berth(w,trees,3.25+i*17.);};auto newBerth=[&]{for(int i=0;i<100;++i)benchSink216=ship::berth(w,trees,3.25+i*17.);};auto oldGarden=[&]{for(int i=0;i<8;++i){auto t=trees;reference216cultivation::install(oldg,w,p,t);benchSink216=t.size();}};auto newGarden=[&]{for(int i=0;i<8;++i){auto t=trees;cultivation::install(g,w,p,t);benchSink216=t.size();}};
  if(k%2){b=time(newBerth);a=time(oldBerth);d=time(newGarden);c=time(oldGarden);}else{a=time(oldBerth);b=time(newBerth);c=time(oldGarden);d=time(newGarden);}std::cout<<"BENCH216 pair="<<k<<" berth215_ms="<<a<<" berth216_ms="<<b<<" garden215_ms="<<c<<" garden216_ms="<<d<<" includes_build_and_validation=1 physical_fps=0\n";
 }
}
int main(int argc,char**argv){try{mask216();berth216();garden216();generated216();if(argc>1&&std::string(argv[1])=="bench")bench216();std::cout<<"PROXIMITY216_CPU_PASS checks="<<checks216<<" bits="<<sizeof(void*)*8<<'\n';return 0;}catch(const std::exception&e){heap216::track=false;heap216::fail=-1;std::cerr<<"PROXIMITY216_CPU_FAIL "<<e.what()<<'\n';return 1;}}

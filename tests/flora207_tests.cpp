#include "../src/journey_visual.hpp"
#include "../src/vegetation_tool.hpp"
#include "../src/cultivation.hpp"
#include "reference-ecology207.hpp"
#include "reference-tool207.hpp"
#include "reference-visual207.hpp"
#include <iostream>
#include <chrono>
#include <new>
#include <cstdlib>
namespace heap207{bool track=false;int64_t fail=-1;size_t count=0;}
void*operator new(std::size_t n){if(heap207::track){++heap207::count;if(heap207::fail==0)throw std::bad_alloc();if(heap207::fail>0)--heap207::fail;}if(auto p=std::malloc(n?n:1))return p;throw std::bad_alloc();}
void operator delete(void*p)noexcept{std::free(p);}void operator delete(void*p,std::size_t)noexcept{std::free(p);}
void*operator new[](std::size_t n){return ::operator new(n);}void operator delete[](void*p)noexcept{::operator delete(p);}void operator delete[](void*p,std::size_t)noexcept{::operator delete(p);}
void*operator new(std::size_t n,const std::nothrow_t&)noexcept{try{return ::operator new(n);}catch(...){return nullptr;}}void operator delete(void*p,const std::nothrow_t&)noexcept{::operator delete(p);}
void*operator new[](std::size_t n,const std::nothrow_t&)noexcept{try{return ::operator new[](n);}catch(...){return nullptr;}}void operator delete[](void*p,const std::nothrow_t&)noexcept{::operator delete[](p);}
using namespace vy;using namespace vy::expedition;
size_t checks207=0;static void ck207(bool b,const char*s){++checks207;if(!b)throw std::runtime_error(s);}template<class F>static void bad207(F f){bool bad=false;try{f();}catch(const std::exception&){bad=true;}ck207(bad,"207 rejects malformed geometry");}
static uint32_t rng207=207;static uint32_t random207(){rng207^=rng207<<13;rng207^=rng207>>17;rng207^=rng207<<5;return rng207;}
static std::vector<generation::Tree>trees207(int n,int width){std::vector<generation::Tree>v;for(int i=0;i<n;++i){generation::Tree t;t.x=int(random207()%width);t.y=400+int(random207()%100);t.height=48;t.width=24;t.blocks=3;t.kind="seco";t.variant=.25;t.cut=i%9==0;t.phase=i%3;v.push_back(t);}return v;}
static std::vector<generation::Plant>plants207(int n,int width){std::vector<generation::Plant>v;for(int i=0;i<n;++i){generation::Plant p;p.x=int(random207()%width);p.y=400+int(random207()%100);p.kind=i%3==0?"cristalillo":i%3==1?"hongo":"hueso";p.drop=i%4==0?"":i%2==0?"fiber":"crystal";p.variant=.25;p.cut=i%9==0;v.push_back(p);}return v;}
static void index207(){FloraSpatialIndex index;
 for(int width:{16,256,272,512,1024,32768,65536}){auto trees=trees207(777,width);
  for(int pass=0;pass<120;++pass){double left=pass%13==0?-1e12:pass%11==0?1e12:double(int(random207()%200000)-100000)/3.;double span=pass%7==0?double(width*2):pass%5==0?0:double(random207()%2000);auto got=index.candidates(trees,width,left,span);ck207(std::is_sorted(got.begin(),got.end())&&std::adjacent_find(got.begin(),got.end())==got.end(),"207 candidates sorted unique");for(size_t i=0;i<trees.size();++i){double d=wrap(wrap(trees[i].x,double(width))-wrap(left,double(width)),double(width));if(d<=span)ck207(std::binary_search(got.begin(),got.end(),i),"207 never omits inclusive circular hit");}auto s=index.stats();ck207(index.candidates(trees,width,left,span)==got&&index.stats().builds==s.builds&&index.stats().hits==s.hits+1,"207 identical query cached");
   if(pass%10==0){trees[pass].x+=77;auto before=index.stats();index.candidates(trees,width,left,span);ck207(index.stats().builds==before.builds+1,"207 in-place equal-size coordinates trigger rebuild");}
   if(pass%11==0){auto before=index.stats();trees[0].cut^=1;trees[1].y+=10;trees[2].phase=(trees[2].phase+1)%3;index.candidates(trees,width,left,span);ck207(index.stats().builds==before.builds,"207 cut y growth not stale or unnecessary rebuild");}
  }
  auto moved=trees;auto before=index.stats();index.candidates(moved,width,0,0);ck207(index.stats().builds==before.builds,"207 equal content relocation safe");moved.push_back(moved[0]);index.candidates(moved,width,0,0);ck207(index.stats().builds==before.builds+1,"207 external append invalidates");moved.erase(moved.begin());index.candidates(moved,width,0,0);ck207(index.stats().builds==before.builds+2,"207 erase invalidates");
 }
 auto trees=trees207(777,32768);for(double bad:{0.,15.,-1.,double(INFINITY),double(NAN),1e12+1.})bad207([&]{index.candidates(trees,bad,0,1);});for(double bad:{double(INFINITY),double(NAN),1e12+1.})bad207([&]{index.candidates(trees,32768,bad,1);});bad207([&]{index.candidates(trees,32768,0,-1);});
 // Fail every possible allocation position in a staged rebuild; recover old key.
 int fails=0;auto changed=trees;changed[0].x++;
 for(int allocation=0;allocation<20;++allocation){FloraSpatialIndex c;auto expected=c.candidates(trees,32768,100,200);heap207::track=true;heap207::fail=allocation;bool failed=false;try{c.candidates(changed,16384,100,200);}catch(const std::bad_alloc&){failed=true;}heap207::track=false;heap207::fail=-1;if(!failed)break;++fails;ck207(c.candidates(trees,32768,100,200)==expected,"207 OOM recovery preserves previous query results");}
 ck207(fails>=5,"207 all staged vectors covered by fault injection");index.candidates(trees,32768,100,200);heap207::count=0;heap207::track=true;heap207::fail=0;for(int k=0;k<1000;++k)index.candidates(trees,32768,100,200);heap207::track=false;heap207::fail=-1;ck207(heap207::count==0,"207 hot queries no heap");
 std::cout<<"INDEX207 OOM_positions="<<fails<<" bytes_per_entity_derived=12+candidate8 max_buckets=65536\n";
}
struct Digest207{uint64_t hash=1469598103934665603ull,count=0;void value(double v){uint64_t b;std::memcpy(&b,&v,8);hash^=b;hash*=1099511628211ull;}void operator()(double x,double y,double w,double h,uint32_t c){value(x);value(y);value(w);value(h);value(c);++count;}bool operator==(const Digest207&o)const{return count==o.count&&hash==o.hash;}};
static void render207(){World w;w.cols=2048;w.rows=256;w.surface.assign(2048,500);auto trees=trees207(400,32768);auto plants=plants207(400,32768);std::vector<bool>forest(trees.size(),false);JourneyVisual current;ReferenceVisual207 prior;size_t frames=0;
 for(int width:{256,512,1024,32768}){trees=trees207(400,width);plants=plants207(400,width);forest.assign(trees.size(),false);w.cols=width/16;w.surface.assign(w.cols,500);for(auto&t:trees)t.x%=width;for(auto&p:plants)p.x%=width;
 for(int k=0;k<18;++k){if(k==3){trees[0].cut^=1;plants[0].cut^=1;}if(k==5){trees[1].x=width-1;plants[1].x=0;}if(k==7){std::reverse(trees.begin(),trees.end());}if(k==9){trees.push_back(trees[0]);forest.push_back(false);plants.push_back(plants[0]);}if(k==11){trees.erase(trees.begin());forest.erase(forest.begin());plants.erase(plants.begin());}if(k==13){trees[3].phase=0;trees[4].y=1200;forest[3]=true;}
  JourneyVisual::Camera cam{double(k*width/17)-40,double(300+(k%4)*200),double(width)};ReferenceVisual207::Camera oldcam{cam.x,cam.y,cam.width};Digest207 a,b;prior.habitatImage(w,trees,plants,forest,oldcam,[&](double x,double y,double ww,double hh,uint32_t c){a(x,y,ww,hh,c);},k*.15,.4);current.habitatImage(w,trees,plants,forest,cam,[&](double x,double y,double ww,double hh,uint32_t c){b(x,y,ww,hh,c);},k*.15,.4);ck207(a==b,"207 vegetation command digest/count exact206 including seam, growth, swaps, cut, reorder");++frames;
 }
 }
 std::cout<<"RENDER207 command_frames="<<frames<<" exact206=1\n";
}
static bool target207(const std::optional<ecology::Target>&a,const std::optional<reference207ecology::Target>&b){return bool(a)==bool(b)&&(!a||(a->tree==b->tree&&a->index==b->index&&a->x==b->x&&a->y==b->y));}
static void harvest207(){World w;w.cols=2048;w.rows=256;auto trees=trees207(600,32768);auto plants=plants207(600,32768);std::vector<bool>forest(trees.size(),false);ecology::Tool tool;reference207ecology::Tool prior;botany::Library lib,oldlib;
 for(int pass=0;pass<2000;++pass){if(pass%137==0){trees[pass%trees.size()].x=int(random207()%32768);plants[pass%plants.size()].x=int(random207()%32768);}if(pass%29==0){trees[0].cut^=1;plants[0].cut^=1;}double x=pass%2?trees[pass%trees.size()].x:plants[pass%plants.size()].x,y=pass%2?trees[pass%trees.size()].y-10:plants[pass%plants.size()].y-4;if(pass%17==0)x+=32768;if(pass%19==0)x-=65536;ck207(target207(tool.point(w,trees,plants,forest,lib,x,y),prior.point(w,trees,plants,forest,oldlib,x,y)),"207 Tool reverse-order hit result exact206");}
 // Duplicate overlap must retain LAST-native hit (do not substitute Web nearest ties).
 trees[598]=trees[599];trees[598].cut=trees[599].cut=0;trees[599].phase=trees[598].phase=2;trees[599].kind=trees[598].kind="seco";auto hit=tool.point(w,trees,plants,forest,lib,trees[599].x,trees[599].y-10);ck207(hit&&hit->tree&&hit->index==599,"207 overlapping selection preserves reverse native order");
 FloraSpatialIndex ti,pi;for(int pass=0;pass<60;++pass){auto a=trees,b=trees;auto p=plants,q=plants;Inventory bag,oldbag;if(pass%2)for(auto&s:bag.slots)s={7,64,true};oldbag=bag;int tx=a[pass].x/16,ty=a[pass].y/16;auto old=reference207ecology::undermine(w,b,q,oldbag,tx,ty);auto now=ecology::undermine(w,a,p,bag,tx,ty,&ti,&pi);ck207(old.changed==now.changed&&old.wood==now.wood&&old.fiber==now.fiber&&old.crystal==now.crystal&&bag.slots==oldbag.slots,"207 undermine loot/limited bag original exact");for(size_t i=0;i<a.size();++i)ck207(a[i].cut==b[i].cut&&p[i].cut==q[i].cut,"207 undermine all removal flags exact206");}
 // Native seed planting remains the original staged operation; index must recover after compaction.
 auto dead=trees[0];dead.cut=1;dead.planted=1;trees.push_back(dead);forest.push_back(false);tool.point(w,trees,plants,forest,lib,0,400);trees.erase(trees.end()-1);forest.pop_back();trees[0].x=8;trees[0].cut=0;ck207(target207(tool.point(w,trees,plants,forest,lib,8,trees[0].y-10),prior.point(w,trees,plants,forest,oldlib,8,trees[0].y-10)),"207 append remove replant and same-column revival");
 // Both index queries must finish before undermine can award loot or cut anything.
 int oom=0;for(int fail=0;fail<32;++fail){auto a=trees;auto p=plants;Inventory bag;auto slots=bag.slots;FloraSpatialIndex ai,pi;heap207::track=true;heap207::fail=fail;bool failed=false;try{ecology::undermine(w,a,p,bag,a[1].x/16,a[1].y/16,&ai,&pi);}catch(const std::bad_alloc&){failed=true;}heap207::track=false;heap207::fail=-1;if(!failed)break;++oom;ck207(bag.slots==slots,"207 OOM undermine no partial inventory");for(size_t i=0;i<a.size();++i)ck207(a[i].cut==trees[i].cut&&p[i].cut==plants[i].cut,"207 OOM undermine no partial cuts");}ck207(oom>=10,"207 OOM across both staged index queries");
 // Actual native staged planting compacts dead planted records, then appends a seedling.
 w.surface.assign(w.cols,512);w.tiles.assign(size_t(w.cols)*w.rows,1);std::vector<generation::Biome> biomes(w.cols,generation::Template);for(auto&t:trees)t.x=160+int(random207()%(32768-160));trees[0].planted=1;trees[0].cut=1;Inventory seed;seed.slots[0]={11,2,false};auto count=trees.size();ck207(cultivation::plant(w,biomes,false,trees,seed,0,0),"207 real planting succeeds after dead-tree compaction");forest.assign(trees.size(),false);ck207(trees.size()==count&&trees.back().x==8&&seed.count(11)==1,"207 replant compaction and exactly one seed consumed");ck207(target207(tool.point(w,trees,plants,forest,lib,8,trees.back().y-2),prior.point(w,trees,plants,forest,oldlib,8,trees.back().y-2)),"207 actual replant index preserves pixel hit");
 std::cout<<"HARVEST207 differential_points=2000 undermine_cases=60 ties_and_replant=PASS\n";
}
static volatile double sink207=0;
static void bench207(){auto trees=trees207(6000,32768);FloraSpatialIndex index;index.candidates(trees,32768,100,1714);std::array<std::array<double,5>,3>times{};
 auto measure=[&](int mode){auto t=std::chrono::steady_clock::now();uint64_t n=0;for(int j=0;j<3000;++j){double cx=100+(mode==2?j%100:0);if(mode==0){for(auto&t:trees){double base=wrap(t.x,32768.);double x=base+std::floor((cx-base-520)/32768.)*32768.;for(;x<=cx+674+520;x+=32768.)if(x>=cx-520)n+=size_t(t.x);}}else for(size_t i:index.candidates(trees,32768,cx-520,1714))n+=size_t(trees[i].x);}sink207=n;return std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-t).count();};
 for(int k=0;k<5;++k)for(int j=0;j<3;++j){int mode=k%2?2-j:j;times[mode][k]=measure(mode);}for(int j=0;j<3;++j){std::sort(times[j].begin(),times[j].end());std::cout<<"FLORA207_CPU_BENCH mode="<<j<<" calls=3000 entities=6000 median_ms="<<times[j][2]<<" old_over_new="<<times[0][2]/times[j][2]<<'\n';}auto s=index.stats();std::cout<<"FLORA207_CANDIDATES selected="<<s.candidates<<" total="<<s.total<<" builds="<<s.builds<<" hits="<<s.hits<<'\n';
}
int main(int argc,char**){try{index207();render207();harvest207();if(argc>1)bench207();std::cout<<"FLORA207_CPU_PASS checks="<<checks207<<" bits="<<sizeof(void*)*8<<'\n';return 0;}catch(const std::exception&e){heap207::track=false;heap207::fail=-1;std::cerr<<"FLORA207_CPU_FAIL "<<e.what()<<'\n';return 1;}}

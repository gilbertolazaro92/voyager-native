//228 aves55 §P01 continuación — consumidores: near()/perchValid()/landingFor()/cruiseFloor() e install().
// Auditoría diferencial contra referencias brute-force independientes del pipeline de producción
// (sólo near() se reutiliza para enumerar candidatos, ya validado exhaustivamente en S1).
#include "../src/sail.hpp"
#include "../src/cultivation.hpp"
#include <iostream>
#include <cmath>
#include <numeric>
#include <limits>
#include <optional>
#include <stdexcept>
#include <vector>
#include <array>
using namespace vy;using namespace vy::sail;using prairie::ground;
static long checks228=0;
static void ck228(bool b,const char*s){++checks228;if(!b)throw std::runtime_error(s);}
static uint32_t rng228=228;
static uint32_t next228(){rng228^=rng228<<13;rng228^=rng228>>17;rng228^=rng228<<5;return rng228;}
static double frac228(){return double(next228()>>8)*(1.0/16777216.0);}
static World world228(int cols=64){
 World w;w.seed=2197;w.cols=cols;w.rows=80;w.tiles.assign(size_t(cols)*80,1);w.original=w.tiles;w.surface.assign(cols,512);return w;
}
static std::vector<generation::Tree> trees228(const World&w,size_t n){
 static const char*kinds[]={"roble","abeto","seco"};
 std::vector<generation::Tree>v;
 for(size_t i=0;i<n;++i){
  generation::Tree t;t.x=int(next228()%uint32_t(w.width()));t.y=512;t.kind=kinds[next228()%3];
  t.height=60+int(next228()%160);t.width=int(t.height*.62);t.blocks=4;t.variant=frac228();
  int q=int(next228()%100);t.phase=q<75?2:q<90?1:0;t.cut=next228()%19==0?1:0;t.planted=0;t.time=0;
  v.push_back(t);
 }
 return v;
}
static std::vector<generation::Biome> biomesSingle(size_t n){return std::vector<generation::Biome>(n,generation::Template);}
struct Setup228{ World w; std::vector<generation::Biome>biomes; std::vector<generation::Tree>trees; };
static Setup228 setup228(int cols){
 Setup228 s;s.w=world228(cols);s.biomes=biomesSingle(size_t(s.w.cols));s.trees=trees228(s.w,8+next228()%10);return s;
}
int main(){try{
 // ---------- S1: near() — multiplicidad envuelta + ausencia absoluta de candidatos espurios ----------
 for(int cols:{16,32,64}) for(int range:{8,140,500}){
  World w=world228(cols);auto trees=trees228(w,40);
  const double x=wrap(frac228()*w.width()+3.25,w.width());
  Habitat h;botany::Library lib;
  const int col0=int(std::floor(wrap(x,w.width())/TILE)),r=int(std::ceil(range/TILE));
  std::vector<int>expected(trees.size(),0);
  for(size_t i=0;i<trees.size();++i){const auto&t=trees[i];if(t.cut||t.phase!=2||ground(w,t.x)!=t.y)continue;
   const int tc=wrapi(int(std::floor(double(t.x)/TILE)),w.cols);
   for(int j=-r;j<=r;++j)if(wrapi(col0+j,w.cols)==tc)++expected[i];
  }
  std::vector<int>got(trees.size(),0);int visited=0;
  h.near(w,trees,x,range,[&](size_t i,const auto&t){++got[i];++visited;ck228(!t.cut&&t.phase==2&&ground(w,t.x)==t.y,"s1 near never emits an ineligible tree");});
  for(size_t i=0;i<trees.size();++i)if(got[i]!=expected[i])throw std::runtime_error("near multiplicity diverges from brute force");
  ck228(visited==std::accumulate(expected.begin(),expected.end(),0),"s1 near counts match brute force exactly");
 }
 // ---------- S2: perchValid() — reglas exactas + puntos de copa satisfacen el contrato ----------
 {Setup228 s=setup228(64);Habitat h;botany::Library lib;
  for(size_t i=0;i<s.trees.size();++i){
   const auto&t=s.trees[i];const auto&c=h.crown(s.w,s.biomes,s.trees,i,lib);
   for(int j=0;j<c.count;++j){
    const auto&q=c.points[j];
    prairie::Site site;site.x=t.x;site.y=t.y;site.seed=1;
    const bool valid=perchValid(s.w,s.biomes,s.trees,site,q);
    ck228(valid==(!t.cut&&t.phase==2&&ground(s.w,t.x)==t.y),"s2 crown point validity equals the tree rule");
    ck228(q.y<t.y,"s2 crown points sit above the trunk base");
    ck228(q.tree==int(i)&&q.world,"s2 crown points reference their own tree");
   }
  }
  // sentinels
  prairie::Site site;site.x=s.w.surface[0];site.y=512;site.seed=1;
  Perch sentinel;sentinel.tree=-2;sentinel.world=false;sentinel.x=3;sentinel.y=511;
  ck228(!perchValid(s.w,s.biomes,s.trees,site,sentinel),"s2 -2 sentinel never valid");
  Perch oob=sentinel;oob.tree=int(s.trees.size())+7;
  ck228(!perchValid(s.w,s.biomes,s.trees,site,oob),"s2 out-of-range tree index never valid");
  Perch world;world.tree=-1;world.world=true;world.x=13.25;world.y=ground(s.w,13.25);
  ck228(perchValid(s.w,s.biomes,s.trees,site,world),"s2 flat ground perch valid");
  world.y+=17.;
  ck228(!perchValid(s.w,s.biomes,s.trees,site,world),"s2 elevated ground perch rejected");
 }
 // ---------- S3: landingFor() — diferencial contra referencia independiente ----------
 struct CaseOut{int found=0,absent=0;};CaseOut tally227;
 auto refLanding=[&](const World&w,const std::vector<generation::Biome>&biomes,const std::vector<generation::Tree>&trees,
                     botany::Library&lib,Habitat&habitat,const Bird&b,const std::array<Bird*,8>&all,size_t allCount,
                     const Base&s,bool wet,const std::optional<Eye>&e,const std::optional<Perch>&old)->std::optional<Perch>{
  std::optional<Perch> best;double score=-std::numeric_limits<double>::infinity();
  auto evaluate=[&](const Perch&q){
   const double dx=wrapDelta(b.x,q.x,w.width()),d=std::hypot(dx,q.y-b.y);
   if(d>202||!clearOfBase(w,s,q.x))return;
   if(old&&distance(w,old->x,old->y,q.x,q.y)<27)return;
   if(e&&distance(w,e->x,e->y,q.x,q.y)<49)return;
   for(size_t i=0;i<allCount;++i)if(all[i]!=&b&&all[i]->perch&&distance(w,all[i]->perch->x,all[i]->perch->y,q.x,q.y)<24)return;
   const double v=(q.tree>=0?320.:0.)-d+.16*b.course*dx;
   if(v>score){score=v;best=q;best->world=true;}
  };
  habitat.near(w,trees,b.x,150,[&](size_t i,const auto&){
   const auto&c=habitat.crown(w,biomes,trees,i,lib);
   for(int j=0;j<c.count;++j)evaluate(c.points[j]);
  });
  if(best||!wet)return best;
  for(int j=-9;j<=9;++j){double x=wrap((std::floor(b.x/TILE)+j+.5)*TILE,w.width()),y=ground(w,x);
   if(ground(w,x-5)==y&&ground(w,x+5)==y&&w.at(int(std::floor(x/TILE)),int(std::floor((y+.1)/TILE))))evaluate(Perch{x,y,0,-1,true});}
  return best;
 };
 const int iterations=180;
 for(int it=0;it<iterations;++it){
  Setup228 s=setup228(64);Habitat h;botany::Library lib;
  Bird b;b.x=wrap(frac228()*s.w.width()+8,s.w.width());b.y=400.+frac228()*40.;b.course=(next228()&1)?1:-1;b.side=b.course;
  std::array<Bird*,8>all{};size_t allCount=0;all[allCount++]=&b;
  Bird other;if(next228()%2==0){other.perch=Perch{wrap(b.x+double(int(next228()%160)-80),s.w.width()),512,0,-1,true};all[allCount++]=&other;}
  Base base;base.shipX=wrap(b.x+double(int(next228()%260)-130),s.w.width());base.landed=(next228()&1)!=0;base.habX=(next228()%3!=0)?std::optional<double>(wrap(b.x+double(int(next228()%200)-100),s.w.width())):std::nullopt;
  std::optional<Eye>e;if(next228()%2==0){Eye eye;eye.x=wrap(b.x+double(int(next228()%140)-70),s.w.width());eye.y=512;e=eye;}
  std::optional<Perch>old;if(next228()%3==0){Perch o;o.x=wrap(b.x+double(int(next228()%120)-60),s.w.width());o.y=512;o.tree=-1;o.world=true;old=o;}
  const bool wet=(next228()&1)!=0;
  auto got=landingFor(s.w,s.biomes,s.trees,h,lib,b,all,allCount,base,wet,e,old);
  auto ref=refLanding(s.w,s.biomes,s.trees,lib,h,b,all,allCount,base,wet,e,old);
  if(bool(got)!=bool(ref)){std::cerr<<"case "<<it<<"presence mismatch got="<<bool(got)<<" ref="<<bool(ref)<<"\n";throw std::runtime_error("s3 presence diverges");}
  if(got&&ref&&(got->x!=ref->x||got->y!=ref->y||got->tree!=ref->tree||got->world!=ref->world)){
   std::cerr<<"case "<<it<<"coords mismatch\n";throw std::runtime_error("s3 ranking diverges from reference");}
  if(got)++tally227.found;else ++tally227.absent;
 }
 ck228(tally227.found>0&&tally227.absent>0,"s3 fixture exercised both branches");
 // ---------- S4: cruiseFloor() — diferencial y cota geométrica ----------
 auto refCruise=[&](const World&w,const std::vector<generation::Tree>&trees,const Bird&b,const Base&s){
  double high=std::numeric_limits<double>::infinity();
  for(int d:{-12,0,18,36,55})high=std::min(high,ground(w,b.x+d*b.course)-48);
  Habitat h;
  h.near(w,trees,b.x+b.course*25,49,[&](size_t,const auto&t){high=std::min(high,t.y-t.height*(t.kind=="roble"?1.52:1.18)-11);});
  if(!clearOfBase(w,s,b.x))high=std::min(high,ground(w,b.x)-102);
  return high;
 };
 for(int it=0;it<120;++it){
  Setup228 s=setup228(64);Habitat h;
  Bird b;b.x=wrap(frac228()*s.w.width()+4,s.w.width());b.y=400.+frac228()*40.;b.course=(next228()&1)?1:-1;b.side=b.course;
  Base base;base.shipX=wrap(b.x+double(int(next228()%180)-90),s.w.width());base.landed=(next228()&1)!=0;base.habX=(next228()%4==0)?std::optional<double>(wrap(b.x+30,s.w.width())):std::nullopt;
  const double got=cruiseFloor(s.w,s.trees,h,b,base);
  const double ref=refCruise(s.w,s.trees,b,base);
  if(got!=ref)throw std::runtime_error("s4 cruiseFloor diverges from reference");
  ck228(got<=ground(s.w,b.x)-48+1e-9,"s4 cruise floor respects the bird position sample");
 }
 // ---------- S5: cultivation::install() — restauración dedicada ----------
 {Setup228 s=setup228(64);
  generation::Planet planet;planet.world=s.w;planet.biomes=s.biomes;planet.sterile=false;
  const size_t before=s.trees.size();
  Habitat h;h.bind(s.w,s.trees);
  cultivation::Garden g;g.push_back({8,"seco",1,3.});g.push_back({20,"seco",0,0.});g.push_back({40,"seco",2,0.});
  cultivation::install(g,s.w,planet,s.trees);
  ck228(s.trees.size()==before+3,"s5 install appends exactly the garden size");
  ck228(s.trees[before].planted==1&&s.trees[before].phase==1&&s.trees[before].time==3.&&s.trees[before].kind=="seco","s5 first entry restored with phase/time");
  ck228(s.trees[before].x==8*TILE+TILE/2,"s5 restored tree at restored column");
  ck228(s.trees[before+2].phase==2&&s.trees[before+2].time==0.,"s5 mature entry restored as phase 2 with time 0");
  h.bind(s.w,s.trees);
  bool anyReady=false;for(const auto&c:h.crowns)if(c.ready)anyReady=true;
  ck228(!anyReady,"s5 rebind after install invalidates the crown cache");
  ck228(h.count==s.trees.size(),"s5 rebind updates the tree count");
  bool sawMature=false,sawSeedling=false;
  h.near(s.w,s.trees,wrap(40*TILE+8,s.w.width()),64,[&](size_t i,const auto&){
   if(i==before+0||i==before+1)sawSeedling=true;
   if(i==before+2)sawMature=true;});
  ck228(sawMature,"s5 near() finds the installed phase-2 tree");
  ck228(!sawSeedling,"s5 near() hides installed phase-1 seedlings until mature (phase==2 required)");
  // capture roundtrip (capture() == planted && !cut; install() sobre vector vacío restaura exacto)
  auto g2=cultivation::capture(s.trees);
  ck228(g2.size()==3,"s5 capture finds the three installed planted trees");
  {std::vector<generation::Tree>cleanTrees;
   generation::Planet planet3=planet;planet3.world=s.w;
   cultivation::install(g2,s.w,planet3,cleanTrees);
   ck228(cleanTrees.size()==g2.size(),"s5 capture/install roundtrip restores every entry");
   for(size_t k=0;k<g2.size();++k){const auto&t=cleanTrees[k];
    ck228(t.x==g2[k].column*TILE+TILE/2&&t.phase==g2[k].phase&&std::abs(t.time-g2[k].time)<1e-12&&t.planted==1,"s5 roundtrip entry matches column/phase/time");}
  }
  // doble instalación rechazada con estado intacto
  const size_t sizeBeforeReject=s.trees.size();
  bool threw=false;try{cultivation::install(g,s.w,planet,s.trees);}catch(const std::exception&){threw=true;}
  ck228(threw&&s.trees.size()==sizeBeforeReject,"s5 double install rejected without mutation");
  // jardín con columna ocupada rechazada
  Setup228 s2=setup228(64);
  generation::Tree live=s2.trees.front();live.x=8*TILE+TILE/2;live.cut=0;live.planted=0;s2.trees[0]=live;
  const size_t sizeBeforeOccupied=s2.trees.size();
  threw=false;
  try{cultivation::install(g,s2.w,planet,s2.trees);}catch(const std::exception&){threw=true;}
  ck228(threw&&s2.trees.size()==sizeBeforeOccupied,"s5 occupied column rejected without mutation");
  // planeta estéril rechazado
  Setup228 s3=setup228(64);generation::Planet sterilePlanet=planet;sterilePlanet.sterile=true;
  const size_t sizeBeforeSterile=s3.trees.size();
  threw=false;
  try{cultivation::install(g,s3.w,sterilePlanet,s3.trees);}catch(const std::exception&){threw=true;}
  ck228(threw&&s3.trees.size()==sizeBeforeSterile,"s5 sterile planet rejected without mutation");
 }
 std::cout<<"SAIL228_CPU_PASS checks="<<checks228<<"\n";return 0;}
 catch(const std::exception&e){std::cerr<<"SAIL228_FAIL "<<e.what()<<"\n";return 1;}
}

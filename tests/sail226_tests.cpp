//226 aves55 §P01: audit of Habitat::bind/crown against cultivated-garden mutation.
// Two real defects found in the audit, both covered here:
//  A) bind() keyed only on (trees.size(), p.cols): cultivation::plant()/install()
//     compact dead planted trees and swap in a freshly copied vector, so the SAME
//     size can hide shifted indices - crown cache and column buckets then
//     reattribute perch geometry of one tree to another.
//  B) crown() marked ready=true BEFORE computing; an exception mid-compute left
//     a "ready" crown with stale/uninitialised perch points.
#include "../src/sail.hpp"
#include "../src/cultivation.hpp"
#include <iostream>
#include <stdexcept>
#include <cmath>
using namespace vy;
static long checks226=0;
static void ck226(bool b,const char*s){++checks226;if(!b)throw std::runtime_error(s);}
static generation::Tree t226(double x,const char*kind,double h,int planted=0,int cut=0){
  generation::Tree t;t.x=int(x);t.y=512;t.kind=kind;t.height=int(h);t.width=int(h*.62);
  t.blocks=4;t.variant=.5;t.time=0;t.phase=2;t.cut=cut;t.planted=planted;return t;
}
static World world226(){
  World w;w.seed=7;w.cols=64;w.rows=80;w.tiles.assign(64*80,1);w.original=w.tiles;
  w.surface.assign(64,512);return w;
}
static std::vector<generation::Tree> trees226(){
  std::vector<generation::Tree> v;
  for(int i=0;i<16;++i)v.push_back(t226(24*i+8,"roble",96+(i%3)*24));
  v[4]=t226(120,"roble",200);   // tall, earlier index (same x as v[5])
  v[5]=t226(120,"abeto",60);    // short, shifted only by compaction
  v.insert(v.begin()+8,t226(136,"abeto",72,1,1)); // dead planted tree mid-vector
  return v;                     // 17 trees; plant() erases idx 8, pushes new idx 16
}
int main(){try{
 World w=world226();
 std::vector<generation::Biome> biomes(64,generation::Template);
 // --- A1: no-op bind preserves the crown cache -------------------------------
 {sail::Habitat h;auto trees=trees226();botany::Library lib;
  h.bind(w,trees);
  const auto&c0=h.crown(w,biomes,trees,4,lib);
  ck226(c0.ready&&c0.count>0,"crown computes on first query");
  double px=c0.points[0].x;
  h.bind(w,trees); // identical vector: cache must survive
  const auto&c1=h.crown(w,biomes,trees,4,lib);
  ck226(c1.ready&&c1.points[0].x==px,"no-op bind preserves crown cache");
 }
 // --- A2: real cultivation::plant() compaction forces a true rebind ----------
 {sail::Habitat h;auto trees=trees226();botany::Library lib;
  h.bind(w,trees);
  const auto&pre=h.crown(w,biomes,trees,9,lib);
  ck226(pre.ready,"crown cached pre-plant");
  Inventory bag;bag.slots[0]={11,2,false};
  ck226(cultivation::plant(w,biomes,false,trees,bag,8,0),"real plant() erases the dead planted tree and pushes the new one");
  ck226(trees.size()==17,"vector keeps the same size after compaction+push");
  ck226(trees[8].x==200&&trees[16].x==136,"dead tree compacted away; new tree pushed at the end");
  h.bind(w,trees);
  bool anyReady=false;for(const auto&c:h.crowns)if(c.ready)anyReady=true;
  ck226(!anyReady,"bind() after cultivation swap invalidates every cached crown");
  std::vector<int> seen(64,0);
  for(int b=0;b<w.cols;++b)for(size_t i:h.cols[size_t(b)]){
    ++seen[b];ck226(i<trees.size(),"bucket index in range");
    ck226(wrapi(int(std::floor(double(trees[i].x)/TILE)),w.cols)==wrapi(b,w.cols),"column bucket matches post-plant positions");
  }
  // Every current x lands in its bucket.
  for(size_t i=0;i<trees.size();++i)ck226(seen[wrapi(int(std::floor(double(trees[i].x)/TILE)),w.cols)]>0,"every tree is reachable from its bucket");
  // Crown geometry for every tree equals a never-used habitat built on the post-plant state.
  sail::Habitat fresh;fresh.bind(w,trees);botany::Library freshLib;
  for(size_t i=0;i<trees.size();++i){
    if(trees[i].cut||trees[i].phase!=2)continue;
    const auto&a=h.crown(w,biomes,trees,i,lib);
    const auto&b=fresh.crown(w,biomes,trees,i,freshLib);
    ck226(a.count==b.count,"crown point count identical after live rebind");
    for(int j=0;j<a.count;++j)ck226(a.points[j].x==b.points[j].x&&a.points[j].y==b.points[j].y&&a.points[j].tree==b.points[j].tree,"crown perch identical after live rebind");
  }
 }
 // --- B: crown() failure leaves ready=false and stays retryable --------------
 {World w2=world226();sail::Habitat h2;auto bad=trees226();bad[3].height=9999; // rejected by Library::get()
  h2.bind(w2,bad);
  botany::Library lib2;
  bool threw=false;try{h2.crown(w2,biomes,bad,3,lib2);}catch(const std::exception&){threw=true;}
  ck226(threw,"invalid art input throws");
  ck226(!h2.crowns.at(3).ready,"failed crown computation is not marked ready");
  bool threwAgain=false;try{h2.crown(w2,biomes,bad,3,lib2);}catch(const std::exception&){threwAgain=true;}
  ck226(threwAgain,"next query retries the computation instead of serving stale points");
 }
 // --- C: reset() drops the fingerprint and columns ---------------------------
 {sail::Habitat h;auto trees=trees226();h.bind(w,trees);
  h.reset();
  ck226(h.count==SIZE_MAX&&h.base_==nullptr&&h.cols.empty()&&h.crowns.empty(),"reset clears columns, crowns and the buffer fingerprint");
  h.bind(w,trees);
  ck226(h.count==trees.size()&&h.base_==trees.data(),"rebind after reset rebuilds state");
 }
 std::cout<<"SAIL226_CPU_PASS checks="<<checks226<<"\n";return 0;}catch(const std::exception&e){std::cerr<<"SAIL226_FAIL "<<e.what()<<"\n";return 1;}
}

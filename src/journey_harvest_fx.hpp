#pragma once
#include "journey_scene.hpp"
#include "visual_data.hpp"
#include "startup_canvas.hpp"
namespace vy::expedition {
//129 Presentation ONLY: successful tool facts, local PRNG, fixed queues, no World
// pointers, stock edits, terrain scanning, saved flags, resources or replay log.
struct JourneyHarvestFX {
 static constexpr double BLOCK_SECONDS=.36,TREE_SECONDS=.48;
 static constexpr size_t LIMIT=24;
 struct Palette {std::array<RGB,4>colors{};size_t n=3;};
 static Palette palette(int tile,const char*accent=nullptr){
  const auto&base=materialColors[tile>0&&tile<17?tile:3];Palette p;p.colors={base[1],base[3],base[5],{}};
  if(accent){auto c=startup::rgb(accent);bool duplicate=false;for(size_t i=0;i<p.n;++i)duplicate|=p.colors[i].r==c.r&&p.colors[i].g==c.g&&p.colors[i].b==c.b;if(!duplicate)p.colors[p.n++]=c;}return p;
 }
 struct Part {double vx=0,vy=0;int size=1;RGB color{};};
 struct Burst {double x=0,y=0,age=0;std::array<Part,8>parts;};
 struct Fall {generation::Tree tree;bool forest=false;int direction=1;double age=0;};
 struct Section {double left,top,width,height,alpha,dx,dy,angle,sourceY;};
 static std::array<Section,2>sections(const Fall&f){
  double t=clamp(f.age/TREE_SECONDS,0.,1.);static constexpr double phases[]={.26,.62,1};double phase=f.tree.phase>=0&&f.tree.phase<3?phases[f.tree.phase]:1;
  double h=std::max(4,jr(f.tree.height*phase)),w=std::max(3,jr(f.tree.width*phase)),reach=std::max({24.,w*1.5,h*.7}),seam=-h*.42;
  return {{{-reach,seam,reach*2,h+reach,1-t*.3,f.direction*3*t,0,f.direction*.08*t,0},{-reach,-h-reach,reach*2,h+reach+seam,1-t*.58,0,seam,f.direction*t*t*1.05,-seam}}};
 }
 static Burst make(double x,double y,const Palette&p,int tx,int ty){
  uint32_t seed=(uint32_t(tx)+17u)*0x45d9f3bu^((uint32_t(ty)+31u)*0x119de1f3u);Rng random(seed);Palette chosen=p;if(!chosen.n){chosen.n=1;chosen.colors[0]={169,160,144};}if(chosen.n>4)throw std::runtime_error("Invalid fragment palette");Burst out;out.x=x;out.y=y;
  for(size_t i=0;i<8;++i){double angle=random.next()*6.283185307179586,speed=18+random.next()*48;out.parts[i]={std::cos(angle)*speed,std::sin(angle)*speed-12,i<3?2:1+(random.next()<.28),chosen.colors[size_t(std::floor(random.next()*chosen.n))]};}return out;
 }
 std::array<Burst,LIMIT>bursts{};std::array<Fall,LIMIT>falls{};size_t blockCount=0,treeCount=0;
 uint64_t blocksStarted=0,treesStarted=0,dropped=0;uint64_t observedGeneration=0,observedSequence=0;
 void clear(){blockCount=treeCount=0;observedGeneration=observedSequence=0;}
 void block(const drill::Target&t){
  auto item=minedItem(t.tile);const char*accent=Inventory::item(item)?items::catalog[item].color:nullptr;
  if(blockCount==LIMIT){std::move(bursts.begin()+1,bursts.end(),bursts.begin());--blockCount;++dropped;}
  bursts[blockCount++]=make(t.x*TILE+TILE/2.,t.y*TILE+TILE/2.,palette(t.tile,accent),t.x,t.y);++blocksStarted;
 }
 void tree(const generation::Tree&t,bool forest,int direction){
  if(treeCount==LIMIT){std::move(falls.begin()+1,falls.end(),falls.begin());--treeCount;++dropped;}
  falls[treeCount++]={t,forest,direction<0?-1:1,0};++treesStarted;
 }
 void stepBlocks(double dt){size_t n=0;for(size_t i=0;i<blockCount;++i){bursts[i].age+=dt;if(bursts[i].age<BLOCK_SECONDS)bursts[n++]=bursts[i];}blockCount=n;}
 void stepTrees(double dt){size_t n=0;for(size_t i=0;i<treeCount;++i){falls[i].age+=dt;if(falls[i].age<TREE_SECONDS){if(n!=i)falls[n]=std::move(falls[i]);++n;}}treeCount=n;}
 void observe(const JourneyScene&scene,const JourneyScene::Outcome&o){
  if(o.result.code==JourneyController::Code::Reloaded||o.kind==JourneyScene::Kind::Failure){clear();return;}
  const auto&j=scene.controller().journey();if(!j.surfaceActive()||(j.phase()!=Journey::Phase::Flight&&j.phase()!=Journey::Phase::Return)){clear();return;}
  const auto&g=o.result.ground;if(!g.tick||o.kind!=JourneyScene::Kind::Model||o.result.code!=JourneyController::Code::Applied)return;
  auto stamp=scene.panel().stamp;if(g.generation!=stamp.generation)return;
  if(g.generation==observedGeneration&&g.sequence<=observedSequence)return;
  observedGeneration=g.generation;observedSequence=g.sequence;
  stepTrees(g.elapsed);
  if(g.brokenTile)block(*g.brokenTile);
  if(g.cutTree){auto v=j.surface();const auto&plants=v.vegetation();if(*g.cutTree<plants.nativeTrees.size()&&plants.nativeTrees[*g.cutTree].cut)tree(plants.nativeTrees[*g.cutTree],*g.cutTree<plants.forestTrees.size()&&plants.forestTrees[*g.cutTree],v.passenger().facing);}
  //133 Only confirmed pre/post-cut removals from this excavation, never a
  // scan of saved cut history or an inference from wood counters.
  if(g.brokenTile)for(size_t k=0;k<std::min(g.uprooted.count,g.uprooted.removals.size());++k){const auto&r=g.uprooted.removals[k];if(!r.tree)continue;auto v=j.surface();const auto&plants=v.vegetation();if(r.index<plants.nativeTrees.size()&&plants.nativeTrees[r.index].cut)tree(plants.nativeTrees[r.index],r.index<plants.forestTrees.size()&&plants.forestTrees[r.index],v.passenger().facing);}
  stepBlocks(g.elapsed);
 }
 template<class Rect>void drawBlocks(double cx,double cy,double width,Rect rect)const{
  for(size_t i=0;i<blockCount;++i){const auto&b=bursts[i];double t=b.age,alpha=std::max(0.,1-t/BLOCK_SECONDS);for(const auto&p:b.parts){
   double x=jr(wrapDelta(cx,b.x+p.vx*t,width)),y=jr(b.y+p.vy*t+46*t*t-cy);
   rect(x,y,p.size,p.size,uint32_t(p.color.r)<<24|uint32_t(p.color.g)<<16|uint32_t(p.color.b)<<8|uint32_t(jr(alpha*255)));
  }}
 }
};
} // namespace vy::expedition

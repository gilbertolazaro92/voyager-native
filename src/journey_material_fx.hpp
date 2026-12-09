#pragma once
#include "journey_harvest_fx.hpp"
namespace vy::expedition {
//130 Read-only screen-space feedback of CONFIRMED block/plant removal, never
// inventory authority. Original137 still emits a plant flyer when bag is full.
struct JourneyMaterialFX {
 static constexpr double DURATION=.42;
 static constexpr size_t LIMIT=24;
 struct Flyer {double x0=0,y0=0,age=0,leap=22;uint32_t color=0;};
 struct Point {double x=0,y=0;int size=0;};
 std::array<Flyer,LIMIT>flyers{};size_t count=0;uint64_t started=0,dropped=0,arrived=0,generation=0,sequence=0;
 Rng random{0x130f17u}; // Private visual-only stream, not the world's ecological RNG.
 static Flyer make(double x0,double y0,uint32_t color,double unit){return {x0,y0,0,22+unit*10,color};}
 static Point point(const Flyer&f,double x1,double y1){double u=std::min(1.,f.age/DURATION),k=u*u*(3-2*u);return {double(jr(f.x0+(x1-f.x0)*k)),double(jr(f.y0+(y1-f.y0)*k-std::sin(u*3.141592653589793)*f.leap)),std::max(2,jr(5-3*u))};}
 void clear(){count=0;generation=sequence=0;}
 void emit(double x0,double y0,int item){
  if(!Inventory::item(item))return;
  if(count==LIMIT){std::move(flyers.begin()+1,flyers.end(),flyers.begin());--count;++dropped;}
  auto c=startup::rgb(items::catalog[item].color);flyers[count++]=make(x0,y0,uint32_t(c.r)<<24|uint32_t(c.g)<<16|uint32_t(c.b)<<8|255,random.next());++started;
 }
 size_t step(double dt){size_t n=0,completed=0;for(size_t i=0;i<count;++i){flyers[i].age+=dt;if(flyers[i].age<DURATION)flyers[n++]=flyers[i];else ++completed;}count=n;arrived+=completed;return completed;}
 size_t observe(const JourneyScene&scene,const JourneyScene::Outcome&o){
  if(o.result.code==JourneyController::Code::Reloaded||o.kind==JourneyScene::Kind::Failure){clear();return 0;}
  const auto&j=scene.controller().journey();if(!j.surfaceActive()||(j.phase()!=Journey::Phase::Flight&&j.phase()!=Journey::Phase::Return)){clear();return 0;}
  const auto&g=o.result.ground;if(!g.tick||o.kind!=JourneyScene::Kind::Model||o.result.code!=JourneyController::Code::Applied)return 0;
  if(g.generation!=scene.controller().view().generation||(g.generation==generation&&g.sequence<=sequence))return 0;
  generation=g.generation;sequence=g.sequence;
  auto v=j.surface();auto camera=GroundView::from(v);
  auto at=[&](int x,int y,int item){auto p=camera.point(x*TILE+TILE/2.,y*TILE+TILE/2.);emit(p.first,p.second,item);};
  if(g.brokenTile)at(g.brokenTile->x,g.brokenTile->y,minedItem(g.brokenTile->tile));
  if(g.plantRemoved)at(g.plantRemoved->x,g.plantRemoved->y,g.plantRemoved->item);
  if(g.brokenTile)for(size_t k=0;k<std::min(g.uprooted.count,g.uprooted.removals.size());++k){const auto&r=g.uprooted.removals[k];at(r.x,r.y,r.item);}
  return step(g.elapsed); // Original updateFlyers runs after removal, including the birth frame.
 }
 // Destination supplied each draw; the stored origin never follows camera.
 // Retargeting is pure, unlike original renderFlyers' redundant x1/y1 writes.
 template<class Rect>void draw(double x1,double y1,Rect rect)const{
  for(size_t i=0;i<count;++i){const auto&f=flyers[i];auto p=point(f,x1,y1);rect(p.x+1,p.y+1,p.size,p.size,0x00000059);rect(p.x,p.y,p.size,p.size,f.color);rect(p.x,p.y,p.size,1,0xffffff73);}
 }
};
} // namespace vy::expedition

#pragma once
#include "native_background.hpp"
#include "flora_spatial_index.hpp"
namespace vy {
//213 App's native sky is variable-height and has no Host space tint. Cache ONLY
// opaque gradient colors; star positions/alpha and callback geometry remain live.
class ClassicSkyRows {
 std::array<RGB,512>colors_{};BiomeMix mix_{};int height_=0;double light_=0;bool ready_=false;
 uint64_t builds_=0,hits_=0,bypasses_=0;
 public:
 struct Stats{uint64_t builds,hits,bypasses;};Stats stats()const{return {builds_,hits_,bypasses_};}
 template<class Sink>void draw(int vw,int vh,const atmosphere::Field&atmosphere,int stars,Sink sink,double cameraY,BiomeMix m,Daylight day){
  if(vh<1||vh>2048){++bypasses_;background::sky(vw,vh,atmosphere,stars,sink,cameraY,m,day);return;}
  if(!ready_||height_!=vh||mix_.a!=m.a||mix_.b!=m.b||mix_.t!=m.t||light_!=day.light){
   std::array<RGB,512>next{};
   for(int y=0;y<vh;y+=4){double alt=std::max(0.,vh/2.-(y+2));RGB c=skyAt(alt,m.a);if(m.t>=.02)c=colorMix(c,skyAt(alt,m.b),m.t);if(day.light<1)c=colorMix(c,{10,16,48},(1-day.light)*.88);next[size_t(y)/4]=c;}
   // Publish before any fallible/external sink: never repeat partially emitted commands.
   colors_=next;height_=vh;mix_=m;light_=day.light;ready_=true;++builds_;
  }else ++hits_;
  for(int y=0;y<vh;y+=4)sink(0,y,vw,4,colors_[size_t(y)/4],1.);
  atmosphere.starRects(vw,vh,cameraY,stars,day.stars,sink);
 }
};
//213 Exact App212 traversal, NOT Host wrappedCopies or a Web nearest rule.
// Candidate indices stay sorted; live data supplies cut, species, growth, y, wind.
class ClassicFloraView {
 FloraSpatialIndex trees_,plants_;
 public:
 struct Stats{FloraSpatialIndex::Stats trees,plants;};Stats stats()const{return {trees_.stats(),plants_.stats()};}
 template<class Trees,class Plants,class TreeSink,class PlantSink>void draw(const Trees&trees,const Plants&plants,double width,double cameraX,int vw,TreeSink treeSink,PlantSink plantSink){
  const auto*tc=trees_.tryCandidates(trees,width,cameraX-100,vw+200.);
  for(size_t k=0;k<(tc?tc->size():trees.size());++k){size_t i=tc?(*tc)[k]:k;const auto&t=trees[i];if(t.cut)continue;double sx=wrapDelta(cameraX,t.x,width);if(sx< -100||sx>vw+100)continue;treeSink(i,t,sx);}
  const auto*pc=plants_.tryCandidates(plants,width,cameraX-24,vw+48.);
  for(size_t k=0;k<(pc?pc->size():plants.size());++k){size_t i=pc?(*pc)[k]:k;const auto&p=plants[i];if(p.cut)continue;double sx=wrapDelta(cameraX,p.x,width);if(sx< -24||sx>vw+24)continue;plantSink(i,p,sx);}
 }
};
}

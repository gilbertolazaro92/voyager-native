#pragma once
#include "ground_surface_view.hpp"
namespace vy::expedition {
//133 PRIVATE presentation facts across ONE real owner tick. Pre-cut bits are
// captured before advancing; allocation failures cannot follow a successful
// simulation edit. No saved state, resource writes, World pointers or RNG.
class JourneyUprootFeedback {
 std::vector<uint8_t>trees_,plants_;bool ready_=false;
 public:
 static constexpr size_t LIMIT=24,MAX_FLORA=1000000;
 struct Removal {bool tree=false;size_t index=0;int x=0,y=0,item=-1;};
 struct Batch {std::array<Removal,LIMIT>removals{};size_t count=0;uint64_t dropped=0;
  void push(Removal r)noexcept{if(count==LIMIT){std::move(removals.begin()+1,removals.end(),removals.begin());--count;++dropped;}removals[count++]=r;}
 };
 void clear()noexcept{ready_=false;}
 void capture(const surface::Vegetation&v){
  ready_=false;if(v.nativeTrees.size()>MAX_FLORA||v.nativePlants.size()>MAX_FLORA)throw std::runtime_error("Invalid uproot flora bounds");
  trees_.resize(v.nativeTrees.size());plants_.resize(v.nativePlants.size());
  for(size_t k=0;k<trees_.size();++k)trees_[k]=v.nativeTrees[k].cut?1:0;
  for(size_t k=0;k<plants_.size();++k)plants_[k]=v.nativePlants[k].cut?1:0;
  ready_=true;
 }
 Batch finish(const World&w,const surface::Vegetation&v,const std::optional<drill::Target>&excavated)const noexcept{
  Batch out;if(!ready_||!excavated||w.cols<1)return out;
  auto q=*excavated;int tx=wrapi(q.x,w.cols);
  auto support=[&](double x,double y){return int(std::floor(x/TILE))==tx&&int(std::floor(y/TILE))==q.y;};
  for(size_t k=0;k<std::min(trees_.size(),v.nativeTrees.size());++k){const auto&t=v.nativeTrees[k];if(!trees_[k]&&t.cut&&support(t.x,t.y))out.push({true,k,q.x,q.y-1,8});}
  for(size_t k=0;k<std::min(plants_.size(),v.nativePlants.size());++k){const auto&p=v.nativePlants[k];if(!plants_[k]&&p.cut&&support(p.x,p.y))out.push({false,k,q.x,q.y-1,p.drop=="fiber"?9:p.drop=="crystal"?10:-1});}
  return out;
 }
};
} // namespace vy::expedition

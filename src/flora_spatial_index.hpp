#pragma once
#include "world_generation.hpp"
#include <numeric>
#include <new>
namespace vy {
//207 Derived circular x-index shared by presentation and read-only selection.
// Values, NOT model addresses/revisions: equal-sized external edits are detected.
// Cut/growth/species/y/forest are deliberately NOT cached; final filters read live data.
class FloraSpatialIndex {
 std::vector<int> x_;
 std::vector<size_t> offsets_,items_,selected_;
 double width_=0,left_=0,span_=0;size_t buckets_=0;
 bool ready_=false,queryReady_=false;
 uint64_t builds_=0,hits_=0,queries_=0,fallbacks_=0;
 bool fallback_=false;size_t fallbackTotal_=0;
 size_t bucket(double x)const{return std::min(buckets_-1,size_t(wrap(x,width_)/width_*buckets_));}
 public:
 struct Stats {uint64_t builds,hits,queries;size_t candidates,total,buckets;uint64_t fallbacks;};
 Stats stats()const{return {builds_,hits_,queries_,fallback_?fallbackTotal_:selected_.size(),fallback_?fallbackTotal_:x_.size(),buckets_,fallbacks_};}
 //209 Return nullptr to request the exact unindexed traversal. Only query/build
 // allocations are caught, NEVER sink exceptions after output/gameplay starts.
 template<class Entities>const std::vector<size_t>*tryCandidates(const Entities&entities,double width,double left,double span){
  try{const auto&result=candidates(entities,width,left,span);fallback_=false;return &result;}
  catch(const std::bad_alloc&){fallback_=true;fallbackTotal_=entities.size();++fallbacks_;return nullptr;}
 }
 template<class Entities>void sync(const Entities&entities,double width){
  if(!std::isfinite(width)||width<16||width>1e12||entities.size()>1000000)throw std::runtime_error("Invalid flora index geometry");
  bool same=ready_&&width_==width&&x_.size()==entities.size();
  if(same)for(size_t i=0;i<x_.size();++i)if(x_[i]!=entities[i].x){same=false;break;}
  if(same){++hits_;return;}
  // Staged rebuild: allocation failure leaves the prior index/key usable.
  size_t count=size_t(std::min(65536.,std::max(1.,std::ceil(width/128))));
  std::vector<int>coords;coords.reserve(entities.size());
  std::vector<size_t>offsets(count+1,0),items(entities.size());
  auto at=[&](double x){return std::min(count-1,size_t(wrap(x,width)/width*count));};
  for(const auto&e:entities){coords.push_back(e.x);++offsets[at(e.x)+1];}
  for(size_t b=1;b<offsets.size();++b)offsets[b]+=offsets[b-1];
  auto next=offsets;
  for(size_t i=0;i<coords.size();++i)items[next[at(coords[i])]++]=i;
  x_.swap(coords);offsets_.swap(offsets);items_.swap(items);selected_.clear();width_=width;buckets_=count;ready_=true;queryReady_=false;++builds_;
 }
 template<class Entities>const std::vector<size_t>& candidates(const Entities&entities,double width,double left,double span){
  if(!std::isfinite(left)||std::abs(left)>1e12||!std::isfinite(span)||span<0||span>2e12)throw std::runtime_error("Invalid flora index query");
  sync(entities,width);++queries_;left=wrap(left,width);
  if(queryReady_&&left_==left&&span_==span)return selected_;
  queryReady_=false;selected_.clear();
  if(span>=width||x_.size()<32){selected_.resize(x_.size());std::iota(selected_.begin(),selected_.end(),size_t(0));}
  else{
   // Inclusive endpoints and whole buckets intentionally allow false positives.
   // Guard one neighbour at each end against floating-point boundary rounding;
   // never omit a candidate accepted by the original visibility/hit test.
   auto first=int64_t(bucket(left))-1;
   auto last=int64_t(std::floor((left+span)/width*buckets_))+1;
   size_t n=size_t(std::min<int64_t>(int64_t(buckets_),last-first+1));
   for(size_t k=0;k<n;++k){size_t b=size_t((first+int64_t(k)+int64_t(buckets_))%int64_t(buckets_));selected_.insert(selected_.end(),items_.begin()+offsets_[b],items_.begin()+offsets_[b+1]);}
   std::sort(selected_.begin(),selected_.end()); // original collection order, not bucket order
  }
  left_=left;span_=span;queryReady_=true;return selected_;
 }
};
} // namespace vy

#pragma once
#include "world_generation.hpp"
#include <cstring>
#include "native_background.hpp"
namespace vy::expedition {
//206 Derived presentation only. Bounded value keys; no World/vector addresses,
// model revision, global state or GL handles. No allocation on valid calls.
class JourneyBiomeContext {
 static constexpr size_t LIMIT=2048;
 std::array<generation::Biome,LIMIT> biomes_{};
 int cols_=0;double focus_=0;BiomeMix value_{};bool ready_=false;
 uint64_t builds_=0,hits_=0;
 static void valid(const World&w,const std::vector<generation::Biome>&b,double focus){
  if(w.cols<16||w.cols>int(LIMIT)||b.size()!=size_t(w.cols)||!std::isfinite(focus)||std::abs(focus)>1e12)throw std::runtime_error("Invalid background biomes");
 }
 static void validIds(const std::vector<generation::Biome>&biomes){
  for(auto b:biomes)if(int(b)<0||int(b)>=10)throw std::runtime_error("Invalid background biome ID");
 }
  static BiomeMix calculate(const World&w,const std::vector<generation::Biome>&biomes,double x){
  constexpr uint8_t ids[]={BIO_TEMPLATE,BIO_DESERT,BIO_TUNDRA,BIO_VOLCANIC,BIO_CRYSTAL,BIO_BARREN,BIO_PRAIRIE,BIO_HOT_WASTE,BIO_ICE_WASTE,BIO_REGOLITH};
  // 1.8.4 (commit 97433c2f, "Optimiza texto, biomas y consultas de flora"):
  // selección de los dos máximos en una pasada O(n), como Strata::mixAt; sin
  // ordenación completa. Los empates conservan la primera inserción, como
  // hacía el insertion sort por peso desc. Misma fórmula y misma semántica.
  std::array<std::pair<int,double>,10>weights{};size_t count=0;double width=w.width(),R=8*16.;
  for(int i=int(std::floor((x-R)/16));i<=int(std::floor((x+R)/16));++i){
   int c=wrapi(i,w.cols);double d=std::abs((c+.5)*16-x);if(d>width/2)d=width-d;if(d>=R)continue;
   int b=ids[int(biomes[c])];size_t j=0;while(j<count&&weights[j].first!=b)++j;
   if(j==count)weights[count++]={b,1-d/R};else weights[j].second+=1-d/R;
  }
  size_t iFirst=size_t(-1),iSecond=size_t(-1);
  for(size_t i=0;i<count;++i){
   if(iFirst==size_t(-1)||weights[i].second>weights[iFirst].second){iSecond=iFirst;iFirst=i;}
   else if(iSecond==size_t(-1)||weights[i].second>weights[iSecond].second)iSecond=i;
  }
  int a=iFirst==size_t(-1)?ids[int(biomes[0])]:weights[iFirst].first,
      b=iSecond==size_t(-1)?a:weights[iSecond].first;
  double t=iSecond==size_t(-1)?0.:clamp(weights[iSecond].second/(weights[iFirst].second+weights[iSecond].second),0.,.5);
  return {a,b,t};
 }
 public:
 struct Stats {uint64_t builds,hits;};
 Stats stats()const{return {builds_,hits_};}
 static BiomeMix sample(const World&w,const std::vector<generation::Biome>&biomes,double focus){
  valid(w,biomes,focus);validIds(biomes);return calculate(w,biomes,wrap(focus,w.width()));
 }
 BiomeMix get(const World&w,const std::vector<generation::Biome>&biomes,double focus){
  valid(w,biomes,focus);double x=wrap(focus,w.width());
  // Comparing VALUES detects equal-sized in-place mutations and allocator reuse.
  bool same=ready_&&cols_==w.cols&&std::memcmp(biomes.data(),biomes_.data(),biomes.size()*sizeof(generation::Biome))==0;
  if(same&&focus_==x){++hits_;return value_;}
  if(!same)validIds(biomes); // identical cached values were fully validated before
  auto next=calculate(w,biomes,x);
  if(!same)std::copy(biomes.begin(),biomes.end(),biomes_.begin());
  cols_=w.cols;focus_=x;value_=next;ready_=true;++builds_;return value_;
 }
};
class JourneySkyRows {
 // Logical world viewport is fixed674x445; viewport/window resizing must not
 // quantize either the blend weight or daylight. Last row remains height4.
 std::array<uint32_t,112> colors_{};
 BiomeMix mix_{};double light_=0,space_=0;bool ready_=false;
 uint64_t builds_=0,hits_=0;
 public:
 struct Stats {uint64_t builds,hits;};
 Stats stats()const{return {builds_,hits_};}
 template<class Rect>void draw(BiomeMix m,double light,double space,Rect rect){
  if(m.a<0||m.a>=BIOME_COUNT||m.b<0||m.b>=BIOME_COUNT||!std::isfinite(m.t)||m.t<0||m.t>1||!std::isfinite(light)||light<0||light>1||!std::isfinite(space)||space<0||space>1)throw std::runtime_error("Invalid cached sky state");
  if(!ready_||mix_.a!=m.a||mix_.b!=m.b||mix_.t!=m.t||light_!=light||space_!=space){
   std::array<uint32_t,112>next{};
   for(int y=0;y<445;y+=4){
    double alt=std::max(0.,445/2.-(y+2));RGB c=skyAt(alt,m.a);
    if(m.t>=.02)c=colorMix(c,skyAt(alt,m.b),m.t);
    if(light<1)c=colorMix(c,{10,16,48},(1-light)*.88);
    c=colorMix(c,{5,9,20},space);
    next[size_t(y)/4]=uint32_t(c.r)<<24|uint32_t(c.g)<<16|uint32_t(c.b)<<8|255;
   }
   colors_=next;mix_=m;light_=light;space_=space;ready_=true;++builds_;
  }else ++hits_;
  // Publish cache before calling an external sink: exceptions cannot leave it partial.
  for(size_t i=0;i<colors_.size();++i)rect(0,int(i)*4,674,4,colors_[i]);
 }
};
} // namespace vy::expedition

#pragma once
#include "journey.hpp"
#include "journey_music.hpp"
namespace vy::expedition::music134 {
inline bool naturalCaveAt(const World&w,const std::vector<float>&crust,int tx,int ty){
 if(w.cols<=0)return false;int x=wrapi(tx,w.cols);if(ty<0||ty>=w.rows-4||crust.size()!=size_t(w.cols))return false;
 double depth=ty-std::floor(crust[x]/TILE);if(depth<=3)return false;
 double a=noise2(x*.075,ty*.11,double(w.seed)+4242),b=noise2(x*.031,ty*.043,double(w.seed)+8888);
 double density=clamp(a*.62+b*.55-.52,0.,1.);return density>.06+(1-clamp(depth/40,0.,1.))*.05;
}
inline bool inNaturalCave(const World&w,const std::vector<float>&crust,const ship::Passenger&e){
 int tx=int(std::floor(wrap(e.x,w.width())/TILE)),ty=int(std::floor((e.y-e.h*.55)/TILE));
 for(int dy=-1;dy<=1;++dy)for(int dx=-1;dx<=1;++dx)if(!w.at(tx+dx,ty+dy)&&naturalCaveAt(w,crust,tx+dx,ty+dy))return true;return false;
}
// Same insertion order and stable tie ordering as Planet.biomeBlendAt, but fixed
// ten-slot scratch instead of copying World/biome vectors at every audio sync.
inline Theme dominant(const World&w,const std::vector<generation::Biome>&biomes,double px){
 if(w.cols<16||biomes.size()!=size_t(w.cols)||!std::isfinite(px)||std::abs(px)>1e12)return None;
 std::array<double,10>weight{};std::array<int,10>order{};int count=0;double x=wrap(px,w.width()),radius=8*TILE;
 for(int i=int(std::floor((x-radius)/TILE));i<=int(std::floor((x+radius)/TILE));++i){int c=wrapi(i,w.cols);double d=std::abs((c+.5)*TILE-x);if(d>w.width()/2)d=w.width()-d;if(d>=radius)continue;int b=int(biomes[c]);if(b<0||b>=10)return None;if(weight[b]==0)order[count++]=b;weight[b]+=1-d/radius;}
 for(int i=1;i<count;++i){int b=order[i],k=i;while(k>0&&weight[order[k-1]]<weight[b]){order[k]=order[k-1];--k;}order[k]=b;}
 if(!count)return Theme(int(biomes[0]));double t=count>1?weight[order[1]]/(weight[order[0]]+weight[order[1]]):0;return Theme(order[count>1&&t>=.25?1:0]);
}
inline Theme themeAt(const World&w,const std::vector<float>&crust,const std::vector<generation::Biome>&biomes,const ship::Passenger&e,bool free,bool orbit){
 if(!free||orbit||w.cols<16||w.rows<16||crust.size()!=size_t(w.cols)||!std::isfinite(e.x)||!std::isfinite(e.y)||!std::isfinite(e.h)||e.h<=0||e.h>256||std::abs(e.x)>1e12||std::abs(e.y)>w.height()+1000000)return None;
 double x=wrap(e.x,w.width()),chest=e.y-e.h*.55;bool cave=!w.at(int(std::floor(x/TILE)),int(std::floor(chest/TILE)))&&chest>=crust[wrapi(int(std::floor(x/TILE)),w.cols)]+2;
 if(cave)return inNaturalCave(w,crust,e)?Cave:None;
 return std::max(0.,e.y-w.surfaceAt(e.x))<=14?dominant(w,biomes,e.x):None;
}
struct Selection {Theme theme=None;uint32_t seed=1;};
inline Selection observe(const Journey&j){
 if(j.phase()!=Journey::Phase::Flight&&j.phase()!=Journey::Phase::Return)return {};
 if(j.phase()==Journey::Phase::Return&&!j.returning().arrived())return {};
 const auto&f=j.phase()==Journey::Phase::Flight?j.flight():j.returning().trajectory();
 const auto&s=f.ship();if(!s.free()||s.inOrbit)return {};
 if(j.surfaceActive()){const auto v=j.surface();return {themeAt(v.world(),v.crust(),v.vegetation().nativeBiomes,v.passenger(),s.free(),s.inOrbit),v.world().seed};}
 return {themeAt(f.world(),f.habitat().crust,f.habitat().biomes,f.passenger(),s.free(),s.inOrbit),f.world().seed};
}
} // namespace vy::expedition::music134

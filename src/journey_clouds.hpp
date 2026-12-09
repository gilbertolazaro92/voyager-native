#pragma once
#include "journey_visual.hpp"
#include "weather.hpp"
#include "journey_cloud_data.hpp"
namespace vy::expedition {
//132 PRIVATE read-only presentation. Independent seeded descriptors, never a
// simulation weather owner. Logical viewport674x445 remains stable on resize.
struct JourneyClouds {
 struct Weather {weather::Kind kind=weather::Rain;double intensity=0,wind=0;bool atmosphere=true,moon=false;};
 struct State {double coverage,opacity,scale,yOffset,speed,direction;};
 static State state(const Weather&w){
  struct Profile{double extra,opacity,gain,scale,y;};
  constexpr Profile p[]={{.35,.76,.20,1.,0},{.22,.58,.18,.92,.065},{.35,.72,.20,.98,.025},{.20,.52,.17,.88,.075},{.18,.58,.16,.90,.02},{.22,.56,.17,.90,.07}};
  auto q=p[int(w.kind)>=0&&int(w.kind)<6?int(w.kind):0];double i=std::isfinite(w.intensity)?clamp(w.intensity,0.,1.):0,wind=std::isfinite(w.wind)?w.wind:0;
  return {clamp(.65+q.extra*i,0.,1.),q.opacity+q.gain*i,.75*q.scale,q.y,.45+.85*clamp(std::abs(wind)/38,0.,1.)+i*.35,wind<0?-1.:1.};
 }
 struct Cloud {int layer,w,h;double x,y,par,vel,opacity,weight;bool flip;};
 struct Command {int x,y,w,h;double alpha;bool flip;};
 using Palette=std::array<uint32_t,3>;
 static Palette palette(BiomeMix mix){
  if(mix.a<0||mix.a>=BIOME_COUNT||mix.b<0||mix.b>=BIOME_COUNT||!std::isfinite(mix.t)||mix.t<0||mix.t>1)throw std::runtime_error("Invalid cloud palette");
  Palette p{};for(int j=0;j<3;++j){auto c=paletteMix(cloudColors,mix,j);p[j]=uint32_t(c.r)<<16|uint32_t(c.g)<<8|c.b;}return p;
 }
 static Raster original(){
  Raster r(cloud132_data::width,cloud132_data::height);uLongf n=r.data.size();if(uncompress(r.data.data(),&n,cloud132_data::rgbaZ,sizeof(cloud132_data::rgbaZ))!=Z_OK||n!=r.data.size())throw std::runtime_error("Invalid embedded cloud sprite");return r;
 }
 static Raster tinted(Palette p){
  auto r=original();for(int y=0;y<r.h;++y)for(int x=0;x<r.w;++x){size_t k=(size_t(y)*r.w+x)*4;if(!r.data[k+3])continue;auto mix=[&](uint32_t c,double a){for(int j=0;j<3;++j)r.data[k+j]=uint8_t(jr(r.data[k+j]+(int((c>>(16-j*8))&255)-r.data[k+j])*a));};mix(p[0],.16);if(y<int(std::ceil(r.h*.24)))mix(p[1],.14);if(y>=int(std::floor(r.h*.64)))mix(p[2],.18);}return r;
 }
 bool ready=false;uint32_t seed=0;uint64_t builds=0,commands=0;std::array<Cloud,18>clouds{};
 void prepare(uint32_t s){
  if(ready&&seed==s)return;Rng rng(s^0x9e3779b9u);std::array<Cloud,18>next;size_t k=0;
  for(int layer=0;layer<3;++layer)for(int j=0;j<4+layer*2;++j){Cloud c{};c.layer=layer;double a=rng.next(),b=rng.next();c.w=jr((42+a*54+layer*(28+b*24))*(674./320)*.75);double aspect=.34+rng.next()*.16;c.x=rng.next()*(674+c.w+100);c.y=12+rng.next()*std::max(18.,445*.34);c.h=std::max(18,jr(c.w*aspect));c.par=.035+layer*.075;c.vel=(.48+rng.next()*.62)*(1+layer*.72);c.flip=rng.next()<.5;c.opacity=.46+rng.next()*.28;c.weight=rng.next();next[k++]=c;}
  clouds=next;seed=s;ready=true;++builds;
 }
 template<class Draw>void draw(uint32_t terrainSeed,double camX,double time,double fade,const Weather&w,int layers,bool wind,Draw emit){
  for(double v:{camX,time,fade})if(!std::isfinite(v)||std::abs(v)>1e12)throw std::runtime_error("Invalid cloud viewport");
  if(time<0||layers<0||layers>3||fade<0||fade>1)throw std::runtime_error("Invalid cloud layer state");
  if(fade<=.02||w.moon||!w.atmosphere||!layers)return;prepare(terrainSeed);auto q=state(w);
  for(const auto&c:clouds){if(c.layer>=layers)break;double visibility=clamp((q.coverage-c.weight+.12)/.24,0.,1.);if(visibility<=.01)continue;
   int width=std::max(1,jr(c.w*q.scale)),height=std::max(1,jr(c.h*q.scale));double span=674+width+40,drift=wind?time*c.vel*q.speed*q.direction:0;
   Command cmd{jr(wrap(c.x+drift-camX*c.par,span)-width-20),jr(c.y+445*q.yOffset),width,height,(.32+c.layer*.22)*fade*q.opacity*c.opacity*visibility,c.flip};emit(cmd);++commands;
  }
 }
};
} // namespace vy::expedition

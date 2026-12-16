//217 Fase1/EM250(§4.2): oráculo byte a byte del camino del traje EVA de Journey.
// Compara la implementación vigente contra el kernel previo (HEAD+namespace
// renombrado) en QA217. No mide FPS ni hardware físico.
#include "../src/journey_suit_art.hpp"
#include "reference217-suit.hpp"
#include <chrono>
#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <cmath>
#include <limits>
namespace R217 = vy::reference217expedition;
using namespace vy;
size_t checks217=0;
void ck217(bool ok,const char*why){++checks217;if(!ok)throw std::runtime_error(why);}

struct Scene217{
 World w;water::Flow water,lava;
 Scene217(){w.seed=217;w.cols=w.rows=64;w.tiles.assign(4096,0);w.surface.assign(64,704);
  for(int y=44;y<64;++y)for(int x=0;x<64;++x)w.tiles[y*64+x]=1;w.original=w.tiles;
  water=water::Flow(w);lava=water::Flow(w);lava.lava=true;
  for(int y=39;y<44;++y)for(int x=0;x<64;++x)(x<20?water:lava).put(y*64+x,y==39?8:16);}
};
static bool sameBody(const expedition::JourneySuitArt::Body&a,const R217::JourneySuitArt::Body&b){
 return a.image.w==b.image.w&&a.image.h==b.image.h&&a.image.data==b.image.data&&a.left==b.left&&a.top==b.top;
}
static eva::Pose pose217(double t,double ph){
 eva::Pose p;p.time=t;p.phase=ph;p.walk=.4;p.air=.2;p.fly=.15;p.thrust=.5;p.crouch=.1;p.rise=.3;p.direction=-1;p.lamp=1;p.tool=.4;p.stroke=1.3;p.swim=true;return p;
}
static void directed217(){
 Scene217 s;tool::Frame fr=tool::frame(30,1),fr2=tool::frame(215,2,3);
 for(double scale:{.616,.8,1.})for(int dir:{-1,1}){
  eva::Pose pose=pose217(1.75,2.4);pose.direction=dir;pose.swim=false;
  scorch::Marks marks;marks.p[3]=1.2;marks.p[9]=.4;
  for(int combo=0;combo<4;++combo){
   const water::Flow*wet=(combo&1)?&s.water:nullptr;const water::Flow*hot=(combo&2)?&s.lava:nullptr;
   auto a=expedition::JourneySuitArt::body(pose,marks,337.2,300.8,scale,wet,hot,-13.4,7.9);
   auto b=R217::JourneySuitArt::body(pose,marks,337.2,300.8,scale,wet,hot,-13.4,7.9);
   ck217(sameBody(a,b),"217 directed body byte-exact");
   auto ha=expedition::JourneySuitArt::hand(fr,pose,337.2,300.8,scale,wet,hot,-13.4,7.9);
   auto hb=R217::JourneySuitArt::hand(fr,pose,337.2,300.8,scale,wet,hot,-13.4,7.9);
   ck217(ha.data==hb.data&&ha.w==hb.w&&ha.h==hb.h,"217 directed hand byte-exact");
   auto ha2=expedition::JourneySuitArt::hand(fr2,pose,201.6,255.1,scale,wet,hot,58.2,-31.7);
   auto hb2=R217::JourneySuitArt::hand(fr2,pose,201.6,255.1,scale,wet,hot,58.2,-31.7);
   ck217(ha2.data==hb2.data,"217 directed second frame byte-exact");
  }
 }
 // Nadando: joints distintos por rumbo y fase.
 for(int dir:{-1,1}){eva::Pose pose=pose217(3.3,.4);pose.direction=dir;
  auto a=expedition::JourneySuitArt::body(pose,scorch::Marks{},330.9,298.2,1.,&s.water,&s.lava,5.1,-2.3);
  auto b=R217::JourneySuitArt::body(pose,scorch::Marks{},330.9,298.2,1.,&s.water,&s.lava,5.1,-2.3);
  ck217(sameBody(a,b),"217 swim directed byte-exact");}
 // Costuras: columnas negativas (cx negativo) y más allá del ancho; filas fuera del mundo.
 for(double cx:{-800.,800.})for(double cy:{-800.,0.,800.}){
  eva::Pose pose=pose217(.9,1.1);pose.direction=1;pose.swim=false;
  auto a=expedition::JourneySuitArt::body(pose,scorch::Marks{},337.2,300.8,1.,&s.water,&s.lava,cx,cy);
  auto b=R217::JourneySuitArt::body(pose,scorch::Marks{},337.2,300.8,1.,&s.water,&s.lava,cx,cy);
  ck217(sameBody(a,b),"217 seam/off-world byte-exact");}
 // Helada total: el agua helada no tiñe, el kernel lo confirma con el mismo resultado.
 {
  Scene217 f;for(int y=39;y<44;++y)for(int x=0;x<64;++x)f.water.frost.locked.insert(y*64+x);
  eva::Pose pose=pose217(.2,.6);pose.direction=1;pose.swim=false;
  auto a=expedition::JourneySuitArt::body(pose,scorch::Marks{},337.2,300.8,1.,&f.water,nullptr,0.,0.);
  auto b=R217::JourneySuitArt::body(pose,scorch::Marks{},337.2,300.8,1.,&f.water,nullptr,0.,0.);
  ck217(sameBody(a,b),"217 frost-locked water byte-exact");}
 // Contador: un body y un hand incrementan sus propios contadores.
 {
  expedition::JourneySuitArt::Stats st;
  eva::Pose pose=pose217(2.,.9);scorch::Marks marks;
  expedition::JourneySuitArt::body(pose,marks,337.2,300.8,.8,&s.water,&s.lava,1.,2.,&st);
  expedition::JourneySuitArt::hand(fr,pose,337.2,300.8,.8,&s.water,&s.lava,1.,2.,&st);
  ck217(st.scaledCalls==1&&st.handBuilds==1,"217 counters scaled/hand counted once");
  ck217(st.tintPixels>0,"217 counter tint pixels observed");
  ck217(st.windowCells>0&&st.windowCells<=size_t(16)*16,"217 counter window bounded");
 }
}
static uint32_t rnd217=217;
static uint32_t next217(){rnd217^=rnd217<<13;rnd217^=rnd217>>17;rnd217^=rnd217<<5;return rnd217;}
static double frand217(){return (next217()&0xffffff)/16777215.;}
static void fuzz217(){
 const double scales[3]={.616,.8,1.};
 for(int iter=0;iter<1500;++iter){
  World w;w.seed=12345;w.cols=w.rows=64;w.tiles.assign(4096,0);w.surface.assign(64,704);w.original=w.tiles;
  water::Flow wet(w),hot(w);hot.lava=true;
  for(int i=0;i<(next217()%90);++i){int k=int(next217()%4096);if(next217()%3)wet.put(k,1+int(next217()%16));if(next217()%3==0)hot.put(k,1+int(next217()%16));}
  for(int i=0;i<(next217()%10);++i){int k=int(next217()%4096);if(wet.at(k))wet.frost.locked.insert(k);}
  eva::Pose pose;pose.time=frand217()*20.;pose.phase=frand217()*6.3;pose.walk=frand217();pose.air=frand217();pose.fly=frand217();pose.thrust=frand217();pose.crouch=frand217();pose.rise=frand217()*2-1;pose.direction=next217()%2?-1:1;pose.lamp=int(next217()%3)-1;pose.tool=frand217()<.4?-1:frand217();pose.stroke=frand217()*6.3;pose.swim=next217()%4==0;
  scorch::Marks marks;const double soot=scorch::SOOT;for(int i=0;i<14;++i)if(next217()%5==0)marks.p[i]=frand217()*soot;
  double scale=scales[next217()%3],x=300+frand217()*40-20,y=290+frand217()*20-10,cx=frand217()*120-60,cy=frand217()*60-30;
  int combo=iter&3;const water::Flow*wetP=(combo&1)?&wet:nullptr;const water::Flow*hotP=(combo&2)?&hot:nullptr;
  auto a=expedition::JourneySuitArt::body(pose,marks,x,y,scale,wetP,hotP,cx,cy);
  auto b=R217::JourneySuitArt::body(pose,marks,x,y,scale,wetP,hotP,cx,cy);
  ck217(a.image.data==b.image.data&&a.left==b.left&&a.top==b.top,"217 fuzz body byte-exact");
  tool::Frame fr=tool::frame(int(next217()%360),int(next217()%4),int(next217()%3)-1);
  auto ha=expedition::JourneySuitArt::hand(fr,pose,x,y,scale,wetP,hotP,cx,cy);
  auto hb=R217::JourneySuitArt::hand(fr,pose,x,y,scale,wetP,hotP,cx,cy);
  ck217(ha.data==hb.data&&ha.w==hb.w&&ha.h==hb.h,"217 fuzz hand byte-exact");
 }
}
static double benchOne(bool reference,int iters,uint64_t&sink){
 Scene217 s;eva::Pose pose=pose217(1.5,1.2);scorch::Marks marks;marks.p[5]=1.;
 auto t0=std::chrono::steady_clock::now();
 for(int i=0;i<iters;++i){
  if(reference){auto b=R217::JourneySuitArt::body(pose,marks,337.2,300.8,1.,&s.water,&s.lava,0.,0.);sink+=b.image.data.size()?b.image.data[size_t(i)*2654435761u%b.image.data.size()]:0;sink+=uint64_t(b.left+1000);}
  else{auto b=expedition::JourneySuitArt::body(pose,marks,337.2,300.8,1.,&s.water,&s.lava,0.,0.);sink+=b.image.data.size()?b.image.data[size_t(i)*2654435761u%b.image.data.size()]:0;sink+=uint64_t(b.left+1000);}
 }
 return std::chrono::duration<double,std::micro>(std::chrono::steady_clock::now()-t0).count()/iters;
}
static void bench217(){
 // Local x86-64 CPU only; no EM250, no GPU, no FPS. Median of 5 rounds x 240 iterations.
 for(int round=0;round<5;++round){
  uint64_t sink=0,sinkRef=0;
  double a=benchOne(false,240,sink),b=benchOne(true,240,sinkRef);
  std::cout<<"BENCH217 round="<<round<<" optimized_us_per_body="<<a<<" reference_us_per_body="<<b<<" checksum="<<(sink+sinkRef)<<'\n';
 }
 std::cout<<"BENCH217_LOCAL_X86_64 CPU_ONLY NO_EM250 NO_FPS\n";
}
int main(int argc,char**argv){
 try{
  directed217();fuzz217();
  std::cout<<"SUIT217_CPU_PASS checks="<<checks217<<" BYTE_EXACT_VS_PRE217_KERNEL=1\n";
  if(argc>1&&std::string(argv[1])=="bench")bench217();
  return 0;
 }catch(const std::exception&e){std::cerr<<"SUIT217_CPU_FAIL "<<e.what()<<'\n';return 1;}
}

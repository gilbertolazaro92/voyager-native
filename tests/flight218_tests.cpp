//218 Fase1/§4.3+§6.1: claves fijas y eliminación de la copia 320x320 con tilt==0.
// Oráculo byte a byte contra HEAD (0c21bde, 0.217.0) con namespaces renombrados en QA218.
#include "../src/journey_visual.hpp"
#include "reference218-flight.hpp"
#include "reference218-visual.hpp"
#include <chrono>
#include <iostream>
#include <string>
#include <cmath>
using namespace vy;
namespace R218f=vy::ship::reference218flight_art;
namespace R218v=vy::expedition::reference218expedition;
size_t checks218=0;
static double mix218(double a,double b,double t){return a+(b-a)*t;}
void ck218(bool ok,const char*why){++checks218;if(!ok)throw std::runtime_error(why);}

static ship::flight_art::Pose pose218(double t){
 ship::flight_art::Pose p;p.time=t;p.gear=.85;p.compression=.6;p.engine=.55;p.left=.12;p.right=.7;p.altitude=32;p.vx=3;p.rcs=.1;p.tilt=0;p.ramp=0;p.legL=2.5;p.legR=4.5;p.anchorL=0;p.anchorR=1.5;p.cabin={t,.4,.2,false,false,true};
 for(int i=0;i<=12;++i){double f=i/12.;p.points[i]={mix218(-38.,-96.,f),mix218(-24.,14.,std::sin(f*3.14159265))};}
 p.deck=true;return p;
}
static R218f::Pose toRef218(const ship::flight_art::Pose&p){
 R218f::Pose q;q.time=p.time;q.gear=p.gear;q.compression=p.compression;q.engine=p.engine;q.left=p.left;q.right=p.right;q.altitude=p.altitude;q.vx=p.vx;q.rcs=p.rcs;q.tilt=p.tilt;q.ramp=p.ramp;q.legL=p.legL;q.legR=p.legR;q.anchorL=p.anchorL;q.anchorR=p.anchorR;q.deck=p.deck;q.points=p.points;q.cabin=p.cabin;return q;
}
static void renderPair(const ship::flight_art::Pose&p){
 ship::CabinCompositor a,b;
 ship::flight_art::ArtStats st{};
 Raster got=ship::flight_art::render(p,a,&st);
 Raster want=R218f::render(toRef218(p),b);
 ck218(got.w==want.w&&got.h==want.h&&got.data==want.data,"218 render byte-exact");
 if(p.tilt)ck218(st.rotations==1&&st.tiltZeroMoves==0,"218 rotations counted for tilt");
 else ck218(st.rotations==0&&st.tiltZeroMoves==1,"218 tilt zero move counted");
 ck218(st.renders==1,"218 render counted");
}
static void directed218(){
 for(double tilt:{0.,0.03,-0.07,0.19,-0.19}){auto p=pose218(2.25);p.tilt=tilt;renderPair(p);}
 {auto p=pose218(0.);p.deck=false;renderPair(p);}
 {auto p=pose218(7.5);p.gear=0;p.engine=0;p.left=0;p.right=0;p.rcs=0;p.tilt=0;renderPair(p);} // estacionaria: motores apagados
 {auto p=pose218(.5);p.gear=1;p.compression=2.5;p.ramp=1;renderPair(p);}                     // rampa y compresión con tren
 // rotate() directo: el kernel copia; la versión nueva mueve solo con tilt==0.
 {Raster src(320,320);for(size_t i=0;i<src.data.size();i+=4)src.data[i]=uint8_t(i*2654435761u>>13),src.data[i+1]=uint8_t(i>>4),src.data[i+2]=uint8_t(i*40503u>>9),src.data[i+3]=uint8_t(i%3?255:0);
  for(double tilt:{0.,.06,-.12}){
   Raster got=ship::flight_art::rotate(Raster(src),tilt,140,128);
   Raster want=R218f::rotate(src,tilt,140,128);
   ck218(got.data==want.data,"218 rotate byte-exact");}}
 // Claves fijas: misma secuencia => igual; un valor distinto => distinto; overflow nunca igual.
 {expedition::JourneyVisual::FixedKey a,b;for(double v:{-95.,1.,2.5,-3.,4.}){a.push(v);b.push(v);}ck218(a.same(b),"218 fixed key equal sequence");b.push(7.);ck218(!a.same(b),"218 fixed key different length");expedition::JourneyVisual::FixedKey c,d;for(int i=0;i<expedition::JourneyVisual::FixedKey::Max;++i){c.push(1.);d.push(1.);}c.push(2.);d.push(3.);ck218(!c.same(d),"218 fixed key overflow never equal");}
}
static uint32_t rnd218=218;
static uint32_t next218(){rnd218^=rnd218<<13;rnd218^=rnd218>>17;rnd218^=rnd218<<5;return rnd218;}
static double frand218(){return (next218()&0xffffff)/16777215.;}
static void fuzz218(){
 for(int iter=0;iter<400;++iter){
  auto p=pose218(frand218()*12.);
  p.gear=frand218();p.compression=frand218()*8-4;p.engine=frand218();p.left=frand218();p.right=frand218();p.altitude=frand218()*200;p.vx=frand218()*40-20;p.rcs=frand218()*2-1;p.tilt=frand218()*.4-.2;p.ramp=frand218();p.legL=frand218()*16;p.legR=frand218()*16;p.anchorL=frand218()*8;p.anchorR=frand218()*8;
  p.cabin.time=p.time;p.cabin.hatch=frand218();p.cabin.pilot=frand218();p.deck=(iter&1)==0;
  if(p.deck)for(int i=0;i<=12;++i){p.points[i][0]=mix218(-38.,-96.,i/12.)+frand218()-.5;p.points[i][1]=frand218()*24-12;}
  renderPair(p);
 }
}
static void keys218(){
 World w;w.seed=217;w.cols=64;w.rows=64;w.tiles.assign(4096,0);w.surface.assign(64,704);w.original=w.tiles;
 expedition::JourneyVisual vis;
 R218v::JourneyVisual ref;
 auto drive=[&](auto&v){
  auto p=pose218(1.); // estática: motores por debajo de umbrales
  p.left=.01;p.right=.02;p.rcs=.01;p.engine=.2;p.tilt=0;p.deck=false;
  v.articulatedImage(p);v.articulatedImage(p);
  auto moving=p;moving.time=2.;moving.engine=.9;v.articulatedImage(moving);v.articulatedImage(moving);v.articulatedImage(moving);
  eva::Pose e;e.time=3.;e.phase=1.2;e.walk=.5;e.direction=-1;v.evaImage(e);v.evaImage(e);
  auto e2=e;e2.time=3.01;v.evaImage(e2);
  auto g=ship::pose(w,10*16.);v.shipImage(g,ship::CabinPose{1.,.5,.5,false,false,true},0.,false);v.shipImage(g,ship::CabinPose{1.,.5,.5,false,false,true},0.,false);
  auto g2=g;g2.legL=3.5;v.shipImage(g2,ship::CabinPose{1.,.5,.5,false,false,true},0.,false);
 };
 drive(vis);drive(ref);
 ck218(vis.articulatedBuilds==2&&vis.articulatedHits==3,"218 articulated key hits/misses deterministic");
 ck218(vis.evaBuilds==2&&vis.evaHits==1,"218 eva key hits/misses deterministic");
 ck218(vis.shipImageBuilds==2&&vis.shipImageHits==1,"218 shipImage key hits/misses deterministic");
 ck218(vis.vessel.pixels.data==ref.vessel.pixels.data&&vis.actor.pixels.data==ref.actor.pixels.data,"218 vessel/actor rasters byte-exact vs reference visual");
 ck218(vis.vessel.revisions==ref.vessel.revisions&&vis.actor.revisions==ref.actor.revisions,"218 span revisions match reference");
 ck218(vis.artStats.renders==2,"218 renders counted across both articulated builds");
}
static double benchOne(bool reference,int iters,uint64_t&sink){
 auto pose=pose218(1.5);pose.tilt=0;pose.deck=false;
 ship::CabinCompositor cabin;auto t0=std::chrono::steady_clock::now();
 for(int i=0;i<iters;++i){
  Raster r=reference?R218f::render(toRef218(pose),cabin):ship::flight_art::render(pose,cabin);
  sink+=r.data.size()?r.data[size_t(i)*2654435761u%r.data.size()]:0;
 }
 return std::chrono::duration<double,std::micro>(std::chrono::steady_clock::now()-t0).count()/iters;
}
static void bench218(){
 for(int round=0;round<5;++round){uint64_t sink=0,sinkRef=0;double a=benchOne(false,80,sink),b=benchOne(true,80,sinkRef);
  std::cout<<"BENCH218 round="<<round<<" optimized_us_per_render_tilt0="<<a<<" reference_us_per_render_tilt0="<<b<<" checksum="<<(sink+sinkRef)<<'\n';}
 std::cout<<"BENCH218_LOCAL_X86_64 CPU_ONLY NO_EM250 NO_FPS\n";
}
int main(int argc,char**argv){
 try{
  directed218();fuzz218();keys218();
  std::cout<<"SUIT218_CPU_PASS checks="<<checks218<<" BYTE_EXACT_VS_PRE218_KERNEL=1\n";
  if(argc>1&&std::string(argv[1])=="bench")bench218();
  return 0;
 }catch(const std::exception&e){std::cerr<<"SUIT218_CPU_FAIL "<<e.what()<<'\n';return 1;}
}

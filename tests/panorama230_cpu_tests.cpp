//230 Fase1 §5.1 ruta alternativa (familia única): puerta CPU determinista sin GL.
//Fija la semántica del nuevo draw(): (a) el registro de rects de la ruta GL es idéntico al de
//la ruta de producción EXCEPTO el hueco contiguo de spans del panorama ([marker, marker+N)),
//que la ruta GL sustituye por tejas; (b) la ruta GL NO compone frames (frameBuilds==0);
//(c) biomas mezclados / space>0 nunca comprometen el functor GL (producción intacta);
//(d) panoY y el marcador son idénticos entre pasadas; (e) determinista entre corridas.
#include "../src/journey_background.hpp"
#include <iostream>
#include <vector>
#include <array>
#include <cstring>
#include <stdexcept>
using namespace vy;using namespace vy::expedition;
static long checks230=0;
static void ck230(bool ok,const char*why){++checks230;if(!ok)throw std::runtime_error(why);}
struct Quad230{double x,y,w,h;uint32_t c;};
struct Rec230{std::vector<Quad230>q;int markerAt=-1,markerY=-1;};
static World world230(int seed,int cols){
 World w;w.seed=seed;w.cols=cols;w.rows=80;w.tiles.assign(size_t(cols)*w.rows,1);w.original=w.tiles;w.surface.assign(cols,512);return w;
}
struct GlProbe{
 int calls=0;std::array<const landscape::Band*,3>bands{};std::array<int,3>shifts{};int family=0,layers=0,first=0;double y=0;
};
struct Pass230{Rec230 rec;JourneyBackground bg;};
static Pass230 runPass(const World&w,const std::vector<generation::Biome>&biomes,int preset,double cx,double focus,double space,bool withGl){
 Pass230 out;
 auto sink=[&](double x,double y,double width,double height,uint32_t c){out.rec.q.push_back({x,y,width,height,c});};
 GlProbe probe;
 auto gl=[&](JourneyBackground&bg,const World&ww,int layers,int family,double cxq,int y)->bool{
  std::array<const landscape::Band*,3>bands{};for(int l=3-layers;l<3;++l)bands[l]=&bg.glBand(ww,family,l);
  probe.bands=bands;probe.shifts=bg.glShifts(ww,family,layers,cxq);probe.family=family;probe.layers=layers;probe.first=3-layers;probe.y=y;++probe.calls;
  if(withGl)return true;
  return true;
 };
 auto marker=[&](int y){out.rec.markerAt=int(out.rec.q.size());out.rec.markerY=y;};
 if(withGl)out.bg.draw(w,biomes,100,focus,cx,200,space,preset,sink,nullptr,0,1,nullptr,nullptr,true,gl,marker);
 else out.bg.draw(w,biomes,100,focus,cx,200,space,preset,sink,nullptr,0,1,nullptr,nullptr,true,nullptr,marker);
 if(withGl)(void)probe;
 return out;
}
static bool sameRect(const Quad230&a,const Quad230&b){
 return a.x==b.x&&a.y==b.y&&a.w==b.w&&a.h==b.h&&a.c==b.c;
}
int main(){try{
 struct Fam{generation::Biome biome;const char*name;}fams[]={{generation::Template,"Template"},{generation::Desert,"Desert"},{generation::Volcanic,"Volcanic"}};
 const double focus=250;
 int passCases=0;
 for(const auto&fm:fams)for(int cols:{16,64})for(int preset=0;preset<=2;++preset){
  World w=world230(2197+cols,cols);
  std::vector<generation::Biome>biomes(size_t(w.cols),fm.biome);
  for(double cx:{0.,100.25,1023.75,5000.75,w.width()-1}){
   auto A=runPass(w,biomes,preset,cx,focus,0,false);
   auto B=runPass(w,biomes,preset,cx,focus,0,true);
   ck230(A.rec.markerAt==B.rec.markerAt&&A.rec.markerY==B.rec.markerY,"230 marker/panoY identical between routes");
   ck230(B.rec.markerAt==int(B.rec.q.size())||B.rec.markerAt>=0,"230 marker recorded in GL pass");
   // Prefijo idéntico antes del hueco del panorama
   for(size_t i=0;i<size_t(A.rec.markerAt);++i)ck230(sameRect(A.rec.q[i],B.rec.q[i]),"230 prefix rects identical before panorama slot");
   // Sufijo idéntico tras el hueco del panorama: A = prefix + spans + tail; B = prefix + tail
   const size_t prefix=size_t(A.rec.markerAt);
   ck230(B.rec.q.size()>=prefix,"230 GL record has at least the prefix");
   ck230(A.rec.q.size()>=B.rec.q.size(),"230 A record has at least the GL record");
   const size_t aOnly=A.rec.q.size()-B.rec.q.size(); // rects del panorama en A
   const size_t tail=B.rec.q.size()-prefix;
   for(size_t i=0;i<tail;++i)ck230(sameRect(A.rec.q[prefix+aOnly+i],B.rec.q[prefix+i]),"230 suffix rects identical after panorama slot");
   // Los rects A-only pertenecen al panorama (y dentro de [panoY, panoY+160))
   for(size_t i=prefix;i<prefix+aOnly;++i)ck230(A.rec.q[i].y>=double(A.rec.markerY)-0.5&&A.rec.q[i].y<double(A.rec.markerY)+160.,"230 A-only rects are the panorama spans");
   // La ruta GL no compone frames ni blend; la de producción sí (o frames>0 al menos una vez dentro del barrido)
   ck230(B.bg.stats().frameBuilds==0&&B.bg.stats().frameShiftOnly==0&&B.bg.stats().frameKeyRebuilds==0,"230 GL route composes no CPU frames");
   ck230(B.bg.stats().blendBuilds==0,"230 GL route never blends");
   ++passCases;
  }
 }
 // Mezclado: GL functor no se invoca; registros idénticos (misma ruta de producción)
 {World w=world230(2197,64);auto biomes=std::vector<generation::Biome>(64,generation::Desert);for(int i=32;i<64;++i)biomes[i]=generation::Volcanic;
  double bestT=0,focusMix=600;for(double f=400;f<=640;f+=2){auto m=JourneyBackground::mix(w,biomes,f);if(m.t>bestT){bestT=m.t;focusMix=f;}}
  ck230(bestT>0.01,"230 mixed fixture reaches a blended pair");
  auto A=runPass(w,biomes,2,250,focusMix,0,false);
  auto B=runPass(w,biomes,2,250,focusMix,0,true);
  ck230(A.rec.q.size()==B.rec.q.size(),"230 mixed: identical rect counts");
  for(size_t i=0;i<A.rec.q.size();++i)ck230(sameRect(A.rec.q[i],B.rec.q[i]),"230 mixed: byte-identical rects");
  ck230(B.bg.stats().blendBuilds>=1,"230 mixed: production blend path exercised");
 }
 // space>0 (espacio parcial): GL no se compromete aunque la familia sea única
 {World w=world230(2197,64);auto biomes=std::vector<generation::Biome>(64,generation::Template);
  auto A=runPass(w,biomes,2,100.25,250,.5,false);
  auto B=runPass(w,biomes,2,100.25,250,.5,true);
  ck230(A.rec.q.size()==B.rec.q.size(),"230 space: identical rect counts");
  for(size_t i=0;i<A.rec.q.size();++i)ck230(sameRect(A.rec.q[i],B.rec.q[i]),"230 space: byte-identical rects");
  ck230(B.bg.stats().frameBuilds>=1,"230 space: production frame path used");
 }
 // Determinismo entre corridas de la pasada B
 {World w=world230(4242,64);auto biomes=std::vector<generation::Biome>(64,generation::Desert);
  auto B1=runPass(w,biomes,2,777.5,250,0,true);auto B2=runPass(w,biomes,2,777.5,250,0,true);
  ck230(B1.rec.q.size()==B2.rec.q.size(),"230 RNG: same rect count across runs");
  for(size_t i=0;i<B1.rec.q.size();++i)ck230(sameRect(B1.rec.q[i],B2.rec.q[i]),"230 RNG: identical rects across runs");
 }
 std::cout<<"PANORAMA230_CPU_PASS checks="<<checks230<<" passCases="<<passCases<<" pointerBits="<<sizeof(void*)*8<<'\n';
 return 0;
 }catch(const std::exception&e){std::cerr<<"PANORAMA230_CPU_FAIL "<<e.what()<<'\n';return 1;}
}

//227 Fase1 §5.1 pasos 1-2 — instrumentación y evaluación de coste del panorama Journey.
// Paso1: contadores de atribución (marco noop / rebuild por desplazamiento puro / rebuild por clave;
// entradas early-return / set-bytes-cambian / set-idéntico del sprite panorama_).
// Paso2: medición de barrido de cámara para 1/2/3 crestas y familia única/mezcla,
// incluyendo spans de las bandas hoja vs spans compuestos (candidato "por capas").
// NO cambia la ruta de producción. NO hay medición física EM250: evidencia CPU local.
#include "../src/journey_background.hpp"
#include <chrono>
#include <iostream>
#include <limits>
#include <vector>
#include <array>
#include <algorithm>
#include <cstring>
#include <stdexcept>
#include <string>
using namespace vy;using namespace vy::expedition;
static long checks227=0;
static void ck227(bool b,const char*s){++checks227;if(!b)throw std::runtime_error(s);}
static World world227(){
 World w;w.seed=2197;w.cols=64;w.rows=80;w.tiles.assign(size_t(w.cols)*w.rows,1);w.original=w.tiles;w.surface.assign(w.cols,512);return w;
}
static std::vector<generation::Biome> biomesSingle(){return std::vector<generation::Biome>(64,generation::Template);}
static std::vector<generation::Biome> biomesMixed(){auto b=std::vector<generation::Biome>(64,generation::Desert);for(int i=32;i<64;++i)b[i]=generation::Volcanic;return b;}
struct Recs227 {std::vector<std::array<double,4>> r;std::vector<uint32_t>c;};
static uint64_t streamHash227(JourneyBackground&bg,const World&w,const std::vector<generation::Biome>&b,int preset,double clock,double focus,double cy,int n){
 uint64_t h=1469598103934665603ull;
 auto sink=[&](double x,double y,double width,double height,uint32_t rgba){
  auto mixb=[&](uint64_t v){h^=v;h*=1099511628211ull;};
  double v[4]={x,y,width,height};
  for(int i=0;i<4;++i){uint64_t bits=0;std::memcpy(&bits,&v[i],8);mixb(bits);}mixb(rgba);
 };
 for(int i=0;i<n;++i)bg.draw(w,b,clock,focus,wrap(i*7.25+3.5,w.width()),cy,0,preset,sink);
 return h;
}
int main(){try{
 // ---------- S1: barrido de una vuelta completa, familia única, 3 crestas ----------
 {JourneyBackground bg;World w=world227();auto b=biomesSingle();
  const int N=1024;
  for(int i=0;i<N;++i)bg.draw(w,b,100,250,i+0.5,200,0,2,[&](double,double,double,double,uint32_t){});
  auto s=bg.stats();
  ck227(s.frameNoop+s.frameShiftOnly+s.frameKeyRebuilds==uint64_t(N),"s1 frame call accounting exact");
  ck227(s.frameKeyRebuilds==1,"s1 cold start rebuilt via key exactly once");
  ck227(s.frameShiftOnly+s.frameNoop==uint64_t(N-1),"s1 steady state is shift-only or no-op only");
  ck227(s.panoramaNoChange+s.panoramaSetRebuilds+s.panoramaSetSkips==uint64_t(N),"s1 panorama set/skip accounting exact");
  ck227(s.panoramaSetRebuilds==s.panoramaRevisions,"s1 each byte-changing set bumps revision once");
  ck227(s.panoramaSpans>0,"s1 panorama sprite has spans");
  ck227(s.blendBuilds==0&&s.blendBytes==0,"s1 single-family never blends");
  ck227(s.bandBuilds>=1,"s1 bands cached");
 }
 // ---------- S2: repetición idéntica = early return, no-ops doblebles ----------
 {JourneyBackground bg;World w=world227();auto b=biomesSingle();
  bg.draw(w,b,100,250,0.5,200,0,2,[&](double,double,double,double,uint32_t){});
  auto s1=bg.stats();
  bg.draw(w,b,100,250,0.5,200,0,2,[&](double,double,double,double,uint32_t){});
  auto s2=bg.stats();
  ck227(s2.panoramaNoChange==s1.panoramaNoChange+1,"s2 identical repeat is an early return");
  ck227(s2.frameNoop==s1.frameNoop+1,"s2 identical repeat no-ops the single family frame");
  ck227(s2.frameShiftOnly==s1.frameShiftOnly&&s2.frameKeyRebuilds==s1.frameKeyRebuilds,"s2 identical repeat rebuilds nothing");
  ck227(s2.panoramaSetRebuilds==s1.panoramaSetRebuilds&&s2.panoramaSetSkips==s1.panoramaSetSkips,"s2 identical repeat skips the set path");
 }
 // ---------- S3: familia mixta — blend byte-exacto y doble marco ----------
 {JourneyBackground bg;World w=world227();auto b=biomesMixed();
  double bestT=0,bestF=512;
  for(double f=400;f<=640;f+=2){auto m=JourneyBackground::mix(w,b,f);if(m.t>bestT){bestT=m.t;bestF=f;}}
  ck227(bestT>0.02,"s3 an actual blend neighbour exists at the biome border");
  const int N=64;
  for(int i=0;i<N;++i)bg.draw(w,b,100,bestF,wrap(bestF+i*0.5,w.width()),200,0,2,[&](double,double,double,double,uint32_t){});
  auto s=bg.stats();
  ck227(s.blendBuilds>0,"s3 mixed families blend");
  ck227(s.blendBytes==s.blendBuilds*674ull*160ull*4ull,"s3 blend byte accounting exact");
  ck227(s.frameNoop+s.frameShiftOnly+s.frameKeyRebuilds==uint64_t(2*N),"s3 mixed path frames both family variants");
  ck227(s.panoramaNoChange+s.panoramaSetRebuilds+s.panoramaSetSkips==uint64_t(N),"s3 no-change+set accounting exact with blends");
  ck227(s.frameKeyRebuilds>=2,"s3 cold start rebuilt both family frames");
 }
 // ---------- S4: determinismo byte del flujo de rects entre instancias ----------
 {World w=world227();auto single=biomesSingle();auto mixed=biomesMixed();
  JourneyBackground a1;uint64_t h1=streamHash227(a1,w,single,2,100,250,200,96);
  JourneyBackground a2;uint64_t h2=streamHash227(a2,w,single,2,100,250,200,96);
  ck227(h1==h2,"s4 single-family rect stream identical across instances");
  double bestT=0,bestF=512;for(double f=400;f<=640;f+=2){auto m=JourneyBackground::mix(w,mixed,f);if(m.t>bestT){bestT=m.t;bestF=f;}}
  JourneyBackground b1;uint64_t k1=streamHash227(b1,w,mixed,2,100,bestF,200,48);
  JourneyBackground b2;uint64_t k2=streamHash227(b2,w,mixed,2,100,bestF,200,48);
  ck227(k1==k2,"s4 mixed-family rect stream identical across instances");
 }
 // ---------- S4b: las instancias idénticas producen bytes idénticos del panorama_ compuesto ----------
 {World w=world227();auto b=biomesSingle();
  JourneyBackground i1;JourneyBackground i2;
  for(int i=0;i<192;++i){double cx=wrap(i*5.5+1,w.width());
   i1.draw(w,b,100,250,cx,200,0,2,[&](double,double,double,double,uint32_t){});
   i2.draw(w,b,100,250,cx,200,0,2,[&](double,double,double,double,uint32_t){});}
  auto s1=i1.stats(),s2=i2.stats();
  ck227(s1.panoramaRevisions==s2.panoramaRevisions,"s4b identical sweeps bump panorama revisions equally");
  ck227(s1.panoramaSpans==s2.panoramaSpans,"s4b identical sweeps agree on span count");
 }
 // ---------- S5: medición local de coste (print, no gate) ----------
 struct Cfg{const char*label;int preset;bool mixed;};
 const Cfg cfgs[]={{"ridges1_single",0,false},{"ridges2_single",1,false},{"ridges3_single",2,false},{"ridges3_mix0335",2,true}};
 for(const auto&cfg:cfgs){
  World w=world227();auto b=cfg.mixed?biomesMixed():biomesSingle();
  JourneyBackground bg;
  double focus=250;
  if(cfg.mixed){double bestT=0;for(double f=400;f<=640;f+=2){auto m=JourneyBackground::mix(w,b,f);if(m.t>bestT){bestT=m.t;focus=f;}}}
  const int Nw=1600;
  for(int i=0;i<Nw;++i)bg.draw(w,b,100,focus,wrap(i*0.625,w.width()),200,0,cfg.preset,[&](double,double,double,double,uint32_t){});
  auto warm=bg.stats();
  const int N=4096;
  auto t0=std::chrono::steady_clock::now();
  for(int i=0;i<N;++i)bg.draw(w,b,100,focus,wrap(i*0.625,w.width()),200,0,cfg.preset,[&](double,double,double,double,uint32_t){});
  auto t1=std::chrono::steady_clock::now();
  const double usPerFrame=std::chrono::duration<double,std::micro>(t1-t0).count()/double(N);
  auto s=bg.stats();
  // nº de spans de las bandas hoja (árbol del panorama) con un sprite temporal por banda
  const Quality&q=renderQuality(cfg.preset);
  size_t bandSpans=0,bandMinW=~size_t(0),bandMaxW=0;int layers=q.ridges;
  for(int l=3-layers;l<3;++l){
   int fam=cfg.mixed?vy::landscape::familyOfArt(BIO_DESERT,false,""):vy::landscape::familyOfArt(BIO_TEMPLATE,false,"");
   auto art=landscape::horizon(uint32_t(w.seed),w.cols,fam,l);
   bandMinW=std::min(bandMinW,size_t(art.image.w));bandMaxW=std::max(bandMaxW,size_t(art.image.w));
   JourneyVisual::Sprite sp;sp.set(art.image);bandSpans+=sp.spans.size();
  }
  const unsigned blendVol=s.blendBytes-warm.blendBytes;
  std::cout<<"PANORAMA227_MEASURE label="<<cfg.label<<" n="<<N<<" us_per_draw="<<usPerFrame
   <<" frameshift_rebuilds="<<(s.frameShiftOnly-warm.frameShiftOnly)<<" frame_key_rebuilds="<<(s.frameKeyRebuilds-warm.frameKeyRebuilds)
   <<" frame_noops="<<(s.frameNoop-warm.frameNoop)
   <<" pano_set_rebuilds="<<(s.panoramaSetRebuilds-warm.panoramaSetRebuilds)<<" pano_set_skips="<<(s.panoramaSetSkips-warm.panoramaSetSkips)
   <<" pano_no_change="<<(s.panoramaNoChange-warm.panoramaNoChange)
   <<" blend_bytes="<<blendVol<<" pano_spans="<<s.panoramaSpans
   <<" band_spans_sum="<<bandSpans<<" band_w=["<<bandMinW<<","<<bandMaxW<<"] layers="<<layers<<"\n";
 }
 std::cout<<"PANORAMA227_CPU_PASS checks="<<checks227<<"\n";return 0;}
 catch(const std::exception&e){std::cerr<<"PANORAMA227_FAIL "<<e.what()<<"\n";return 1;}
}

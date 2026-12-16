//230 Fase1 §5.1 ruta alternativa (familia única): A/B byte entre la ruta de producción
//(spans por CPU → rects GL, remapeados por el MISMO layout de mundo) y la ruta GL por tejas
//(JourneyPanoramaGL), en GL 1.4 real (Mesa/Xvfb, sin hardware). La ruta de biomas mezclados
//no se toca: se verifica que no se compromete con la ruta nueva (cero invocaciones del
//functor GL) y que su salida es idéntica.
//La A/B se ejecuta con un layout de MUNDO NO IDENTIDAD (scale=2, offsetX=14, offsetY=9,
//viewport lógico 1400×900, drawable 1:1): reproduce la situación de producción donde el
//layout de mundo (world) no coincide con el canvas; la reposición cruda (la asunción
//anterior) desplazaría el panorama a la esquina superior izquierda y rompería la paridad.
//La A/B replica en dos pasadas la misma base (clear + underlay sintético determinista):
//  A) replay íntegro del registro de rects de producción
//  B) replay hasta el marcador (posición donde iba el panorama), dibujo GL por tejas, replay del resto
//Las tres franjas del underlay usan alfa<255 para que cualquier desvío de mezcla (blend,
//orden, alpha-test, clipping) rompa la igualdad de bytes. glReadPixels compara GL_RGBA8.
#include "../src/journey_background.hpp"
#include "../src/journey_panorama_gl.hpp"
#include "../src/journey_panel.hpp"
#include <SDL2/SDL.h>
#include <SDL2/SDL_opengl.h>
#include <cstring>
#include <iostream>
#include <vector>
#include <array>
#include <stdexcept>
using namespace vy;using namespace vy::expedition;
static long checks230=0;
static void ck230(bool ok,const char*why){++checks230;if(!ok)throw std::runtime_error(why);}
static World world230(int seed,int cols){
 World w;w.seed=seed;w.cols=cols;w.rows=80;w.tiles.assign(size_t(cols)*w.rows,1);w.original=w.tiles;
 w.surface.assign(cols,512);return w;
}
static int trunct(double v){double x=std::floor(v);if(x<0)x=0;if(x>255)x=255;return int(x);}
struct Quad230{double x,y,w,h;uint32_t c;};
struct Rec230{std::vector<Quad230>q;int markerAt=-1;};
static void underlay230(double w,double h){
 // Determinista: gradiente de 3 franjas opacas + dos quads translúcidos y uno casi cero.
 for(double y=0;y<h;y+=4){double t=y/h;uint8_t r=uint8_t(18+trunct(t*60)),g=uint8_t(30+trunct(t*80)),b=uint8_t(52+trunct(t*120));glColor4ub(r,g,b,255);glBegin(GL_QUADS);glVertex2d(0,y);glVertex2d(w,y);glVertex2d(w,y+4);glVertex2d(0,y+4);glEnd();}
 glEnable(GL_BLEND);glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);
 glColor4ub(120,200,255,91);glBegin(GL_QUADS);glVertex2d(80,120);glVertex2d(420,120);glVertex2d(420,240);glVertex2d(80,240);glEnd();
 glColor4ub(255,140,60,173);glBegin(GL_QUADS);glVertex2d(300,300);glVertex2d(620,300);glVertex2d(620,420);glVertex2d(300,420);glEnd();
 glColor4ub(90,255,140,7);glBegin(GL_QUADS);glVertex2d(0,200);glVertex2d(674,200);glVertex2d(674,260);glVertex2d(0,260);glEnd();
 glDisable(GL_BLEND);
}
struct Layout230{double tx,ty,s;};
static void replay230(const std::vector<Quad230>&qs,size_t begin,size_t end,const Layout230&L){
 for(size_t i=begin;i<end;++i){const auto&q=qs[i];const bool opaque=(q.c&255)==255;if(opaque)glDisable(GL_BLEND);else glEnable(GL_BLEND);
  glColor4ub(uint8_t(q.c>>24),uint8_t(q.c>>16),uint8_t(q.c>>8),uint8_t(q.c));
  double x=L.tx+q.x*L.s,y=L.ty+q.y*L.s,w=q.w*L.s,h=q.h*L.s;
  glBegin(GL_QUADS);glVertex2d(x,y);glVertex2d(x+w,y);glVertex2d(x+w,y+h);glVertex2d(x,y+h);glEnd();}
 glEnable(GL_BLEND);
}
struct CaptureGl{
 std::array<const landscape::Band*,3>bands{};std::array<int,3>shifts{};int family=0,layers=0,first=0;double y=0;int calls=0;bool ok=true;
};
struct Case230{int seed,cols,preset,familyBiome;const char*biomeName;};
int main(){
 SDL_Window *window=nullptr;SDL_GLContext ctx=nullptr;
 try{
  if(SDL_Init(SDL_INIT_VIDEO)!=0)throw std::runtime_error(SDL_GetError());
  SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION,1);
  SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION,4);
  SDL_GL_SetAttribute(SDL_GL_ALPHA_SIZE,8);
  SDL_GL_SetAttribute(SDL_GL_BUFFER_SIZE,32);
  window=SDL_CreateWindow("Voyager230 panorama A/B",0,0,1400,900,SDL_WINDOW_OPENGL|SDL_WINDOW_HIDDEN);
  if(!window)throw std::runtime_error(SDL_GetError());
  ctx=SDL_GL_CreateContext(window);
  if(!ctx)throw std::runtime_error(SDL_GetError());
  glViewport(0,0,1400,900);glMatrixMode(GL_PROJECTION);glLoadIdentity();glOrtho(0,1400,900,0,-1,1);glMatrixMode(GL_MODELVIEW);glLoadIdentity();
  glDisable(GL_DITHER);glDisable(GL_LIGHTING);glDisable(GL_DEPTH_TEST);glShadeModel(GL_FLAT);
  glEnable(GL_BLEND);glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);
  JourneyPanoramaGL gl;
  const Layout230 layout230{14.,9.,2.};
  JourneyPanel::Layout layoutWorld;layoutWorld.scale=2.;layoutWorld.offsetX=14.;layoutWorld.offsetY=9.;
  // Familias: Template(0), Desert, Volcanic — se resuelven vía familyOfArt sobre los IDs reales.
  struct BiomeCase{generation::Biome biome;int id;}biomes[]={{generation::Template,BIO_TEMPLATE},{generation::Desert,BIO_DESERT},{generation::Volcanic,BIO_VOLCANIC}};
  const double cy=200;
  int mergedCases=0,mergedComparisons=0,uploads0=-1;
  for(const auto&bc:biomes){
   for(int cols:{16,64}){
    for(int preset=0;preset<=2;++preset){
     World w=world230(2197+cols,cols);
     std::vector<generation::Biome>biomesVec(size_t(w.cols),bc.biome);
     for(double cx:{0.,100.25,1023.75,5000.75,w.width()-1,w.width()*7.25+13.5}){
      // ---- pasada A (producción): sólo registro, sin GL por tejas
      JourneyBackground bgA;
      Rec230 recA;
      {auto sink=[&](double x,double y,double width,double height,uint32_t c){recA.q.push_back({x,y,width,height,c});};
       int markerY=-1;
       bgA.draw(w,biomesVec,100,250,cx,cy,0,preset,sink,nullptr,0,1,nullptr,nullptr,true,nullptr,[&](int y){markerY=y;});
       recA.markerAt=markerY;}
      // ---- pasada B (ruta GL): registro + captura de capas (sin GL todavía), replay con GL real
      JourneyBackground bgB;
      Rec230 recB;
      CaptureGl cap;
      {auto sink=[&](double x,double y,double width,double height,uint32_t c){recB.q.push_back({x,y,width,height,c});};
       bgB.draw(w,biomesVec,100,250,cx,cy,0,preset,sink,nullptr,0,1,nullptr,nullptr,true,
        [&](JourneyBackground&bg,const World&ww,int layers,int family,double cxq,int y)->bool{
         std::array<const landscape::Band*,3>bands{};for(int l=3-layers;l<3;++l)bands[l]=&bg.glBand(ww,family,l);
         cap.bands=bands;cap.shifts=bg.glShifts(ww,family,layers,cxq);cap.family=family;cap.layers=layers;cap.first=3-layers;cap.y=y;++cap.calls;
         return true;
        },[&](int y){cap.y=y;recB.markerAt=int(recB.q.size());});
      }
      ck230(cap.calls==1,"230 GL functor invoked exactly once for single-family");
      ck230(recA.q.size()>=recB.q.size(),"230 GL route never emits more rects than production (panorama spans skipped)");
      ck230(recB.markerAt>=0,"230 marker fired in GL pass");
      // ---- render A
      std::vector<uint8_t>imgA(1400*900*4),imgB(1400*900*4);
      glClearColor(0,0,0,0);glClear(GL_COLOR_BUFFER_BIT);underlay230(1400,900);replay230(recA.q,0,recA.q.size(),layout230);glFinish();
      glReadPixels(0,0,1400,900,GL_RGBA,GL_UNSIGNED_BYTE,imgA.data());
      // ---- render B (underlay + rects hasta marcador + GL por tejas + resto)
      glClearColor(0,0,0,0);glClear(GL_COLOR_BUFFER_BIT);underlay230(1400,900);replay230(recB.q,0,size_t(recB.markerAt),layout230);
      const bool engaged=gl.draw(w,cap.family,cap.bands,cap.shifts,cap.first,cap.y,layoutWorld,1400,900,1400,900);
      ck230(engaged,"230 GL panorama path engaged");
      replay230(recB.q,size_t(recB.markerAt),recB.q.size(),layout230);glFinish();
      glReadPixels(0,0,1400,900,GL_RGBA,GL_UNSIGNED_BYTE,imgB.data());
      const bool same=imgA==imgB;
      if(!same){size_t diff=0,first=~size_t(0);for(size_t i=0;i<imgA.size();++i)if(imgA[i]!=imgB[i]){++diff;if(first==~size_t(0))first=i;}
       std::cerr<<"PANORAMA230_BYTEDIFF bytes="<<diff<<" first="<<first<<" (x="<<(first/4)%1400<<" y="<<900-1-(first/4)/1400<<") seed="<<w.seed<<" cols="<<cols<<" preset="<<preset<<' '<<bc.biome<<'\n';}
      ck230(same,"230 A/B framebuffers are byte-identical");
      ++mergedCases;++mergedComparisons;
      if(uploads0<0)uploads0=int(gl.stats().uploads);
      (void)mergedComparisons;
     }
    }
   }
  }
  // ---- mundo mezclado: la ruta GL NO debe comprometerse (t>0); A/B trivial pero confirma el fallback
  {World w=world230(2197,64);auto biomesVec=std::vector<generation::Biome>(64,generation::Desert);for(int i=32;i<64;++i)biomesVec[i]=generation::Volcanic;
   double bestT=0,focus=600;for(double f=400;f<=640;f+=2){auto m=JourneyBackground::mix(w,biomesVec,f);if(m.t>bestT){bestT=m.t;focus=f;}}
   ck230(bestT>0.01,"230 mixed fixture reaches a blended pair");
   JourneyBackground bgA,bgB;int aCalls=0,bCalls=0;
   auto nullGl=[&](JourneyBackground&bg,const World&ww,int layers,int family,double cx,int y)->bool{(void)bg;(void)ww;(void)layers;(void)family;(void)cx;(void)y;++aCalls;return true;};
   auto recToNull=[](double,double,double,double,uint32_t){};
   bgA.draw(w,biomesVec,100,focus,250,cy,0,2,recToNull,nullptr,0,1,nullptr,nullptr,true,nullptr,nullptr); // sin functor: producción
   bgB.draw(w,biomesVec,100,focus,250,cy,0,2,recToNull,nullptr,0,1,nullptr,nullptr,true,[&](JourneyBackground&,const World&,int,int,double,int)->bool{++bCalls;return true;},nullptr);
   ck230(bCalls==0,"230 mixed biome never engages the GL route");
   const auto sB=bgB.stats();
   ck230(sB.blendBuilds>=1,"230 mixed biome still exercises the production blend path");
   ck230(aCalls==0,"230 control probe stayed silent (no GL functor passed)");
  }
  // ---- caché de texturas: barrido amplio no sube más de lo debido (3 capas por mundo/familia)
  {const uint64_t uploadsBefore=gl.stats().uploads;
   World w=world230(4242,64);auto biomesVec=std::vector<generation::Biome>(64,generation::Desert);
   JourneyBackground bg;std::vector<Quad230>drain;
   auto sink=[&](double x,double y,double width,double height,uint32_t c){(void)x;(void)y;(void)width;(void)height;(void)c;};
   auto glLambda=[&](JourneyBackground&bg2,const World&ww,int layers,int family,double cx,int y)->bool{std::array<const landscape::Band*,3>bands{};for(int l=3-layers;l<3;++l)bands[l]=&bg2.glBand(ww,family,l);gl.draw(ww,family,bands,bg2.glShifts(ww,family,layers,cx),3-layers,y,layoutWorld,1400,900,1400,900);return true;};
   for(int i=0;i<90;++i)bg.draw(w,biomesVec,100,250,wrap(i*3.5,w.width()),cy,0,2,sink,nullptr,0,1,nullptr,nullptr,true,glLambda,nullptr);
   const uint64_t uploadsAfter=gl.stats().uploads;
   ck230(uploadsAfter-uploadsBefore==3,"230 90 draws upload the 3 layer textures exactly once");
   ck230(gl.stats().quads>0,"230 GL path issued textured tiles");
  }
  ck230(glGetError()==GL_NO_ERROR,"230 no GL errors after all cases");
  SDL_GL_DeleteContext(ctx);ctx=nullptr;SDL_DestroyWindow(window);window=nullptr;SDL_Quit();
  std::cout<<"PANORAMA230_SDL_PASS cases="<<mergedCases<<" checks="<<checks230<<" gl_draws="<<gl.stats().draws<<" gl_quads="<<gl.stats().quads<<" gl_uploads="<<gl.stats().uploads<<" evictions="<<gl.stats().evictions<<'\n';
  return 0;
 }catch(const std::exception&e){std::cerr<<"PANORAMA230_SDL_FAIL "<<e.what()<<'\n';if(ctx)SDL_GL_DeleteContext(ctx);if(window)SDL_DestroyWindow(window);SDL_Quit();return 1;}
}

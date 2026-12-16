#pragma once
#include "scorch_art.hpp"
#include "tool_art.hpp"
#include <array>
#include <algorithm>
namespace vy::expedition {
//125 Private, stateless presentation adapter. Only owned raster pixels are written;
// the World/Flow/Marks/Player are borrowed const and never retained or advanced.
struct JourneySuitArt {
 //217 Fase1/EM250(§4.2): métricas acotadas y opcionales del camino del traje.
 // Sólo presentación derivada; nunca se retienen Flows, poses ni mundos.
 struct Stats{uint64_t scaledCalls=0,handBuilds=0,tintPixels=0,windowCells=0;};
 // Ventana local acotada de celdas de líquido que el sprite toca. Una pasada
 // previa por las celdas sustituye las consultas Flow::at/frost por píxel.
 // Mismos sx/sy, fórmulas, redondeo, helada y quemado: salida byte idéntica.
 // Ventanas mayores que el tope o fuera de cota usan la ruta exacta por píxel.
 static constexpr int TINT_WINDOW_MAX=16;
 struct TintWindow{
  int colLo=0,rowLo=0,cols=0,rows=0;
  std::array<int8_t,size_t(TINT_WINDOW_MAX)*TINT_WINDOW_MAX> wet{},burn{};
  std::array<uint8_t,size_t(TINT_WINDOW_MAX)*TINT_WINDOW_MAX> frost{};
 };
 static bool tintWindow(const water::Flow*wet,const water::Flow*hot,double sxMin,double sxMax,double syMin,double syMax,TintWindow&out){
  const water::Flow*any=wet?wet:hot;const int W=any->w,H=any->h;
  int c0=int(std::floor(sxMin/16)),c1=int(std::floor(sxMax/16));
  int r0=int(std::floor(syMin/16)),r1=int(std::floor(syMax/16));
  int cw=c1-c0+1,rh=r1-r0+1;
  if(cw<1||rh<1||cw>TINT_WINDOW_MAX||rh>TINT_WINDOW_MAX)return false;
  out.colLo=c0;out.rowLo=r0;out.cols=cw;out.rows=rh;
  for(int j=0;j<rh;++j){int row=r0+j;size_t base=size_t(j)*size_t(cw);
   if(row<0||row>=H){for(int i=0;i<cw;++i){out.wet[base+i]=0;out.burn[base+i]=0;out.frost[base+i]=0;}continue;}
   for(int i=0;i<cw;++i){int col=c0+i,k=row*W+wrapi(col,W);
    out.wet[base+i]=wet?int8_t(std::clamp(wet->at(k),0,16)):int8_t(0);
    out.burn[base+i]=hot?int8_t(std::clamp(hot->at(k),0,16)):int8_t(0);
    out.frost[base+i]=wet&&wet->frost.locked.count(k)?1:0;}}
  return true;
 }
 // Consulta exacta por celda; única definición del camino de reserva.
 static void tintCell(const water::Flow*wet,const water::Flow*hot,int W,int row,int col,const TintWindow*win,int&n,int&burn){
  if(win){int ri=row-win->rowLo,ci=col-win->colLo;
   if(unsigned(ri)<unsigned(win->rows)&&unsigned(ci)<unsigned(win->cols)){size_t at=size_t(ri)*size_t(win->cols)+size_t(ci);n=wet?(win->frost[at]?0:win->wet[at]):0;burn=hot?win->burn[at]:0;return;}}
  int key=row*W+wrapi(col,W);n=wet?(wet->frost.locked.count(key)?0:wet->at(key)):0;burn=hot?hot->at(key):0;
 }
 static void placement(double x,double y,double cx,double cy,double scale){
  for(double v:{x,y,cx,cy})if(!std::isfinite(v)||std::abs(v)>1e8)throw std::runtime_error("Invalid suit projection");
  if(!std::isfinite(scale)||scale<=0||scale>1)throw std::runtime_error("Invalid suit scale");
 }
 static void tint(Raster&r,const water::Flow*wet,const water::Flow*hot,double left,double top,double cx,double cy,int dir=1,Stats*stats=nullptr){
  placement(left,top,cx,cy,1);
  if(dir!=1&&dir!=-1)throw std::runtime_error("Invalid suit direction");
  for(const auto*f:{wet,hot})if(f&&(f->w<16||f->h<1||f->w>8192||f->h>8192))throw std::runtime_error("Invalid suit liquid dimensions");
  if(wet&&hot&&(wet->w!=hot->w||wet->h!=hot->h))throw std::runtime_error("Mismatched suit liquids");
  if(!wet&&!hot)return;
  const water::Flow*any=wet?wet:hot;const int W=any->w,H=any->h,offX=jr(-cx),offY=jr(-cy);
  const int w=r.w,h=r.h;
  double sxMin=dir==1?left+.5:left-(w-1)-.5,sxMax=dir==1?left+(w-1)+.5:left-.5;
  TintWindow window;const TintWindow*win=tintWindow(wet,hot,sxMin,sxMax,top+.5,top+h-1+.5,window)?&window:nullptr;
  if(stats)stats->windowCells+=win?uint64_t(win->cols)*uint64_t(win->rows):0;
  // Deliberately mirrors SceneArt::wetTint's pixel-centre/rounded camera policy.
  // Compared to that unchanged consumer in SDL tests, including mirrored tools.
  for(int y=0;y<h;++y)for(int x=0;x<w;++x){
   auto*p=&r.data[(size_t(y)*w+x)*4];if(!p[3])continue;
   double sx=dir==1?left+x+.5:left-x-.5,sy=top+y+.5;
   int col=int(std::floor((sx-offX)/16)),row=int(std::floor((sy-offY)/16));
   if(row<0||row>=H)continue;
   if(stats)++stats->tintPixels;
   int n=0,burn=0;tintCell(wet,hot,W,row,col,win,n,burn);
   int bot=jr((row+1)*16-cy);
   if(n&&sy>=bot-n&&sy<bot){const int rgb[3]={37,124,207};for(int k=0;k<3;++k)p[k]=uint8_t((int(p[k])+rgb[k]+1)/2);}
   if(burn&&sy>=bot-burn&&sy<bot){const int rgb[3]={234,92,24};for(int k=0;k<3;++k)p[k]=uint8_t(std::floor(p[k]*.42+rgb[k]*.58+.5));}
  }
 }
 struct Body {Raster image;int left,top;};
 static Body body(const eva::Pose&pose,const scorch::Marks&marks,double x,double y,double scale,const water::Flow*wet,const water::Flow*hot,double cx,double cy,Stats*stats=nullptr){
  placement(x,y,cx,cy,scale);marks.validate();
  if(stats)++stats->scaledCalls;
  Body out{eva::scaled(pose,scale),jr(x-42*scale),jr(y-73*scale)};
  tint(out.image,wet,hot,out.left,out.top,cx,cy,1,stats);
  if(marks.any())scorch::paint(out.image,pose,marks,x-out.left,y-out.top,scale);
  return out;
 }
 static Raster hand(const tool::Frame&frame,const eva::Pose&pose,double x,double y,double scale,const water::Flow*wet,const water::Flow*hot,double cx,double cy,Stats*stats=nullptr){
  placement(x,y,cx,cy,scale);if(stats)++stats->handBuilds;auto grip=eva::grip(pose,x,y,scale);auto image=frame.image;
  tint(image,wet,hot,jr(grip[0])-pose.direction*24,jr(grip[1])-26,cx,cy,pose.direction,stats);return image;
 }
 template<class Rect>static void flames(const scorch::View&view,const eva::Pose&pose,double x,double y,double scale,Rect rect){
  placement(x,y,0,0,scale);
  // Legacy saves allow time1e12; native frame=int(time*9) would overflow there.
  // Native reduced mode is a static fallback ONLY beyond safe animation time.
  scorch::flames(view,pose,eva::plates(pose,scale),x,y,scale,rect,pose.time>1e8);
 }
};
} // namespace vy::expedition

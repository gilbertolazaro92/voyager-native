#pragma once
#include "scorch_art.hpp"
#include "tool_art.hpp"
namespace vy::reference217expedition {
//125 Private, stateless presentation adapter. Only owned raster pixels are written;
// the World/Flow/Marks/Player are borrowed const and never retained or advanced.
struct JourneySuitArt {
 static void placement(double x,double y,double cx,double cy,double scale){
  for(double v:{x,y,cx,cy})if(!std::isfinite(v)||std::abs(v)>1e8)throw std::runtime_error("Invalid suit projection");
  if(!std::isfinite(scale)||scale<=0||scale>1)throw std::runtime_error("Invalid suit scale");
 }
 static void tint(Raster&r,const water::Flow*wet,const water::Flow*hot,double left,double top,double cx,double cy,int dir=1){
  placement(left,top,cx,cy,1);
  if(dir!=1&&dir!=-1)throw std::runtime_error("Invalid suit direction");
  for(const auto*f:{wet,hot})if(f&&(f->w<16||f->h<1||f->w>8192||f->h>8192))throw std::runtime_error("Invalid suit liquid dimensions");
  if(wet&&hot&&(wet->w!=hot->w||wet->h!=hot->h))throw std::runtime_error("Mismatched suit liquids");
  if(!wet&&!hot)return;
  // Deliberately mirrors SceneArt::wetTint's pixel-centre/rounded camera policy.
  // Compared to that unchanged consumer in SDL tests, including mirrored tools.
  for(int y=0;y<r.h;++y)for(int x=0;x<r.w;++x){
   auto*p=&r.data[(size_t(y)*r.w+x)*4];if(!p[3])continue;
   double sx=dir==1?left+x+.5:left-x-.5,sy=top+y+.5;
   int col=int(std::floor((sx-jr(-cx))/16)),row=int(std::floor((sy-jr(-cy))/16));
   if(row<0||row>=(wet?wet->h:hot->h))continue;
   int key=row*(wet?wet->w:hot->w)+wrapi(col,wet?wet->w:hot->w),bot=jr((row+1)*16-cy);
   int n=wet?(wet->frost.locked.count(key)?0:wet->at(key)):0,burn=hot?hot->at(key):0;
   if(n&&sy>=bot-n&&sy<bot){const int rgb[3]={37,124,207};for(int k=0;k<3;++k)p[k]=uint8_t((int(p[k])+rgb[k]+1)/2);}
   if(burn&&sy>=bot-burn&&sy<bot){const int rgb[3]={234,92,24};for(int k=0;k<3;++k)p[k]=uint8_t(std::floor(p[k]*.42+rgb[k]*.58+.5));}
  }
 }
 struct Body {Raster image;int left,top;};
 static Body body(const eva::Pose&pose,const scorch::Marks&marks,double x,double y,double scale,const water::Flow*wet,const water::Flow*hot,double cx,double cy){
  placement(x,y,cx,cy,scale);marks.validate();
  Body out{eva::scaled(pose,scale),jr(x-42*scale),jr(y-73*scale)};
  tint(out.image,wet,hot,out.left,out.top,cx,cy);
  if(marks.any())scorch::paint(out.image,pose,marks,x-out.left,y-out.top,scale);
  return out;
 }
 static Raster hand(const tool::Frame&frame,const eva::Pose&pose,double x,double y,double scale,const water::Flow*wet,const water::Flow*hot,double cx,double cy){
  placement(x,y,cx,cy,scale);auto grip=eva::grip(pose,x,y,scale);auto image=frame.image;
  tint(image,wet,hot,jr(grip[0])-pose.direction*24,jr(grip[1])-26,cx,cy,pose.direction);return image;
 }
 template<class Rect>static void flames(const scorch::View&view,const eva::Pose&pose,double x,double y,double scale,Rect rect){
  placement(x,y,0,0,scale);
  // Legacy saves allow time1e12; native frame=int(time*9) would overflow there.
  // Native reduced mode is a static fallback ONLY beyond safe animation time.
  scorch::flames(view,pose,eva::plates(pose,scale),x,y,scale,rect,pose.time>1e8);
 }
};
} // namespace vy::expedition

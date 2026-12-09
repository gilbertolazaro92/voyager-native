#pragma once
#include "journey_station_art.hpp"
#include <SDL2/SDL_opengl.h>
namespace vy::expedition {
//138 Context-local, bounded one-station cache. POT textures work on GL1.4/GMA950.
class JourneyStationGL {
 GLuint sky_=0,hull_=0;bool ready_=false;uint32_t seed_=0;std::array<int,6>shape_{};uint64_t builds_=0,uploads_=0,draws_=0;
 static void upload(GLuint&id,const Raster&r,int w,int h){
  if(!id)glGenTextures(1,&id);glBindTexture(GL_TEXTURE_2D,id);glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_NEAREST);glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,GL_NEAREST);glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_S,GL_CLAMP_TO_EDGE);glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_T,GL_CLAMP_TO_EDGE);
  glTexImage2D(GL_TEXTURE_2D,0,GL_RGBA,w,h,0,GL_RGBA,GL_UNSIGNED_BYTE,nullptr);glTexSubImage2D(GL_TEXTURE_2D,0,0,0,r.w,r.h,GL_RGBA,GL_UNSIGNED_BYTE,r.data.data());if(!id||glGetError()!=GL_NO_ERROR)throw std::runtime_error("Station texture upload failed");
 }
 void image(GLuint id,int iw,int ih,int tw,int th,double x,double y,double w,double h,double alpha,const JourneyPanel::Layout&l){
  glEnable(GL_TEXTURE_2D);glBindTexture(GL_TEXTURE_2D,id);glColor4ub(255,255,255,uint8_t(jr(clamp(alpha,0.,1.)*255)));double u=double(iw)/tw,v=double(ih)/th;double a=l.offsetX+x*l.scale,b=l.offsetY+y*l.scale,aa=a+w*l.scale,bb=b+h*l.scale;
  glBegin(GL_QUADS);glTexCoord2d(0,0);glVertex2d(a,b);glTexCoord2d(u,0);glVertex2d(aa,b);glTexCoord2d(u,v);glVertex2d(aa,bb);glTexCoord2d(0,v);glVertex2d(a,bb);glEnd();glBindTexture(GL_TEXTURE_2D,0);glDisable(GL_TEXTURE_2D);++draws_;
 }
public:
 JourneyStationGL()=default;JourneyStationGL(const JourneyStationGL&)=delete;JourneyStationGL&operator=(const JourneyStationGL&)=delete;
 ~JourneyStationGL(){if(sky_)glDeleteTextures(1,&sky_);if(hull_)glDeleteTextures(1,&hull_);}
 struct Stats{uint64_t builds,uploads,draws;GLuint sky,hull;uint32_t seed;};Stats stats()const{return {builds_,uploads_,draws_,sky_,hull_,seed_};}
 void ensure(const catalog::Station&d){
  if(d.fortress||d.id!="S0")throw std::runtime_error("Station exterior not ported");if(ready_&&d.seed==seed_&&d.hull==shape_)return;
  ready_=false;auto sky=station138::sky(d);auto hull=station138::hull(d);upload(sky_,sky,1024,512);upload(hull_,hull.image,512,256);glBindTexture(GL_TEXTURE_2D,0);glDisable(GL_TEXTURE_2D);seed_=d.seed;shape_=d.hull;ready_=true;++builds_;uploads_+=2;
 }
 void sky(const JourneyPanel::Layout&l,double a=1){image(sky_,674,445,1024,512,0,0,674,445,a,l);}
 void hull(const JourneyPanel::Layout&l,const station138::Pose&p){image(hull_,280,150,512,256,jr(p.x),jr(p.top),jr(280*p.k),jr(150*p.k),1,l);}
};
} // namespace vy::expedition

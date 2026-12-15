#pragma once
#include "journey_terrain.hpp"
#include "texture_quad_batch.hpp"
#include <SDL2/SDL_opengl.h>
namespace vy::expedition {
//122 Fixed-function GL1.4 atlas, owned only by the live host/context. No shaders/FBOs.
class JourneyTerrainGL {
 JourneyTerrain cache_;GLuint texture_=0;std::array<uint64_t,JourneyTerrain::PAGE_LIMIT>revisions_{};
 uint64_t uploads_=0,draws_=0,quads_=0;TextureQuadBatch batch_;
 void flush(){
  if(!batch_.size)return;
  glPushClientAttrib(GL_CLIENT_VERTEX_ARRAY_BIT);
  glDisableClientState(GL_COLOR_ARRAY);glDisableClientState(GL_NORMAL_ARRAY);glDisableClientState(GL_INDEX_ARRAY);glDisableClientState(GL_EDGE_FLAG_ARRAY);
  glClientActiveTexture(GL_TEXTURE1);glDisableClientState(GL_TEXTURE_COORD_ARRAY);
  glClientActiveTexture(GL_TEXTURE0);glEnableClientState(GL_VERTEX_ARRAY);glEnableClientState(GL_TEXTURE_COORD_ARRAY);
  const auto&v=batch_.vertices;glVertexPointer(2,GL_DOUBLE,sizeof(TextureQuadBatch::Vertex),&v[0].x);glTexCoordPointer(2,GL_DOUBLE,sizeof(TextureQuadBatch::Vertex),&v[0].u);
  glDrawArrays(GL_QUADS,0,GLsizei(batch_.size));++draws_;quads_+=batch_.size/4;
  glPopClientAttrib();
  // Match the last immediate-mode texcoord, including after an atlas upload.
  const auto&last=v[batch_.size-1];glTexCoord2d(last.u,last.v);batch_.clear();
 }
 void init(){
  if(texture_)return;GLuint next=0;glGenTextures(1,&next);
  glBindTexture(GL_TEXTURE_2D,next);glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_NEAREST);glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,GL_NEAREST);glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_S,GL_CLAMP_TO_EDGE);glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_T,GL_CLAMP_TO_EDGE);
  glTexImage2D(GL_TEXTURE_2D,0,GL_RGBA,1024,512,0,GL_RGBA,GL_UNSIGNED_BYTE,nullptr);
  if(!next||glGetError()!=GL_NO_ERROR){if(next)glDeleteTextures(1,&next);throw std::runtime_error("Cannot allocate native terrain atlas");}texture_=next;
 }
 public:
 JourneyTerrainGL()=default;JourneyTerrainGL(const JourneyTerrainGL&)=delete;JourneyTerrainGL&operator=(const JourneyTerrainGL&)=delete;
 ~JourneyTerrainGL(){if(texture_)glDeleteTextures(1,&texture_);}
 struct Stats {GLuint texture;uint64_t uploads,draws,quads;};Stats stats()const{return {texture_,uploads_,draws_,quads_};}
 JourneyTerrain::Stats cacheStats()const{return cache_.stats();}
 void draw(const World&w,const std::vector<float>&crust,const std::vector<generation::Biome>&biomes,double cx,double cy,int quality,double offsetX,double offsetY,double scale,const Quality*profile=nullptr){
  if(!std::isfinite(offsetX)||!std::isfinite(offsetY)||!std::isfinite(scale)||scale<=0||scale>16)throw std::runtime_error("Invalid terrain viewport");
  GLint oldShade=0,oldEnv=0;glGetIntegerv(GL_SHADE_MODEL,&oldShade);glGetTexEnviv(GL_TEXTURE_ENV,GL_TEXTURE_ENV_MODE,&oldEnv);
  struct Restore {TextureQuadBatch&batch;GLint shade,env;~Restore(){batch.clear();glShadeModel(shade);glTexEnvi(GL_TEXTURE_ENV,GL_TEXTURE_ENV_MODE,env);glDisable(GL_TEXTURE_2D);glBindTexture(GL_TEXTURE_2D,0);}}restore{batch_,oldShade,oldEnv};
  batch_.clear();glShadeModel(GL_FLAT);
  // The terrain tint is constant white: replace is EXACTLY modulate by one.
  // Preserve non-modulate modes if an independent caller intentionally uses one.
  if(oldEnv==GL_MODULATE)glTexEnvi(GL_TEXTURE_ENV,GL_TEXTURE_ENV_MODE,GL_REPLACE);
  init();glBindTexture(GL_TEXTURE_2D,texture_);glEnable(GL_TEXTURE_2D);glColor4ub(255,255,255,255);
  cache_.draw(w,crust,biomes,cx,cy,quality,[&](int slot,uint64_t revision,const Raster&image,int sx,int sy,int width,int height,int dx,int dy){
   int ax=(slot%16)*64,ay=(slot/16)*64;
   if(revisions_[slot]!=revision){flush();glTexSubImage2D(GL_TEXTURE_2D,0,ax,ay,image.w,image.h,GL_RGBA,GL_UNSIGNED_BYTE,image.data.data());if(glGetError()!=GL_NO_ERROR)throw std::runtime_error("Cannot upload native terrain page");revisions_[slot]=revision;++uploads_;}
   double u=(ax+sx)/1024.,v=(ay+sy)/512.,uu=(ax+sx+width)/1024.,vv=(ay+sy+height)/512.;double x=offsetX+dx*scale,y=offsetY+dy*scale,xx=x+width*scale,yy=y+height*scale;
   batch_.quad(x,y,xx,yy,u,v,uu,vv,[&](){flush();});
  },profile);
  flush();
 }
};
} // namespace vy::expedition

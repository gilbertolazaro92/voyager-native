#pragma once
#include "journey_clouds.hpp"
#include "render_quality.hpp"
#include <SDL2/SDL_opengl.h>
namespace vy::expedition {
//132 GL1.4/POT256x128, at most12 palettes/18quads per frame. Caller ends
// glBegin. Owns no simulation pointers and dies before its SDL GL context.
class JourneyCloudsGL {
 struct Entry{JourneyClouds::Palette palette;GLuint id=0;};
 std::vector<Entry>cache_;JourneyClouds field_;uint64_t uploads_=0,quads_=0;JourneyClouds::Weather lastWeather_{};uint32_t lastSeed_=0;double lastAltitude_=0;
 GLuint texture(JourneyClouds::Palette p){
  for(const auto&e:cache_)if(e.palette==p)return e.id;
  auto raw=JourneyClouds::tinted(p);Raster padded(256,128);for(int y=0;y<raw.h;++y)std::copy_n(raw.data.data()+size_t(y)*raw.w*4,size_t(raw.w)*4,padded.data.data()+size_t(y)*256*4);
  cache_.reserve(12);GLuint id=0;glGenTextures(1,&id);if(!id)throw std::runtime_error("Cannot allocate cloud texture");
  glBindTexture(GL_TEXTURE_2D,id);glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_NEAREST);glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,GL_NEAREST);glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_S,GL_CLAMP_TO_EDGE);glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_T,GL_CLAMP_TO_EDGE);glPixelStorei(GL_UNPACK_ALIGNMENT,1);glPixelStorei(GL_UNPACK_ROW_LENGTH,0);glPixelStorei(GL_UNPACK_SKIP_ROWS,0);glPixelStorei(GL_UNPACK_SKIP_PIXELS,0);
  glTexImage2D(GL_TEXTURE_2D,0,GL_RGBA,256,128,0,GL_RGBA,GL_UNSIGNED_BYTE,padded.data.data());if(glGetError()!=GL_NO_ERROR){glDeleteTextures(1,&id);throw std::runtime_error("Cannot upload cloud texture");}
  if(cache_.size()>=12){glDeleteTextures(1,&cache_.front().id);cache_.erase(cache_.begin());}cache_.push_back({p,id});++uploads_;return id;
 }
 public:
 JourneyCloudsGL()=default;JourneyCloudsGL(const JourneyCloudsGL&)=delete;JourneyCloudsGL&operator=(const JourneyCloudsGL&)=delete;
 ~JourneyCloudsGL(){for(const auto&e:cache_)glDeleteTextures(1,&e.id);}
 struct Stats{uint64_t builds,commands,uploads,quads;size_t textures;JourneyClouds::Weather weather;uint32_t seed;double altitude;};
 Stats stats()const{return {field_.builds,field_.commands,uploads_,quads_,cache_.size(),lastWeather_,lastSeed_,lastAltitude_};}
 std::vector<GLuint>textureIds()const{std::vector<GLuint>r;for(const auto&e:cache_)r.push_back(e.id);return r;}
 void draw(uint32_t seed,BiomeMix mix,double cx,double time,double altitude,double space,const JourneyClouds::Weather&weather,int quality,const JourneyPanel::Layout&layout,int width,int height,int dw,int dh,const Quality*profile=nullptr){
  if(quality<0||quality>5||!std::isfinite(altitude)||!std::isfinite(space)||space<0||space>1)throw std::runtime_error("Invalid cloud GL view");
  const auto&q=renderQuality(quality,profile);
  lastWeather_=weather;lastSeed_=seed;lastAltitude_=altitude;
  double fade=clamp(1-altitude/1400,0.,1.);if(space>=1||fade<=.02||weather.moon||!weather.atmosphere||!q.clouds)return;
  std::array<JourneyClouds::Command,18>commands{};size_t count=0;field_.draw(seed,cx,time,fade,weather,q.clouds,q.wind,[&](auto c){commands.at(count++)=c;});if(!count)return;
  glPushAttrib(GL_ENABLE_BIT|GL_COLOR_BUFFER_BIT|GL_TEXTURE_BIT|GL_CURRENT_BIT|GL_SCISSOR_BIT);glPushClientAttrib(GL_CLIENT_PIXEL_STORE_BIT);GLint mode=0;glGetIntegerv(GL_MATRIX_MODE,&mode);glMatrixMode(GL_MODELVIEW);glPushMatrix();
  struct Restore{GLint mode;~Restore(){glMatrixMode(GL_MODELVIEW);glPopMatrix();glPopClientAttrib();glPopAttrib();glMatrixMode(mode);}}restore{mode};
  double sx=double(dw)/width,sy=double(dh)/height;int l=int(std::ceil(layout.offsetX*sx-.5)),r=int(std::ceil((layout.offsetX+674*layout.scale)*sx-.5)),t=int(std::ceil(layout.offsetY*sy-.5)),b=int(std::ceil((layout.offsetY+445*layout.scale)*sy-.5));
  glEnable(GL_SCISSOR_TEST);glScissor(l,dh-b,std::max(0,r-l),std::max(0,b-t));glTranslated(layout.offsetX,layout.offsetY,0);glScaled(layout.scale,layout.scale,1);
  glDisable(GL_DEPTH_TEST);glEnable(GL_TEXTURE_2D);glEnable(GL_BLEND);glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);glTexEnvi(GL_TEXTURE_ENV,GL_TEXTURE_ENV_MODE,GL_MODULATE);glBindTexture(GL_TEXTURE_2D,texture(JourneyClouds::palette(mix)));
  glBegin(GL_QUADS);for(size_t i=0;i<count;++i){const auto&c=commands[i];glColor4d(1,1,1,c.alpha*(1-space));// Tiny source-texel bias resolves exact nearest half-sample ties deterministically, including reflection.
  constexpr double eps=1./4096;double u=c.flip?(160-eps)/256:eps/256,v=c.flip?-eps/256:(160+eps)/256;glTexCoord2d(u,eps/128);glVertex2d(c.x,c.y);glTexCoord2d(v,eps/128);glVertex2d(c.x+c.w,c.y);glTexCoord2d(v,(68+eps)/128);glVertex2d(c.x+c.w,c.y+c.h);glTexCoord2d(u,(68+eps)/128);glVertex2d(c.x,c.y+c.h);++quads_;}glEnd();
 }
};
} // namespace vy::expedition

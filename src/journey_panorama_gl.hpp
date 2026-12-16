#pragma once
//230 Fase1 §5.1 ruta alternativa para familia única: las bandas del panorama
//Journey se suben como texturas GL 1.4 (una por (semilla,columnas,familia,capa),
//misma caché acotada de 6 entradas que las bandas CPU) y se dibujan como tejas con
//desplazamiento parallax, SIN recomponer la imagen 674×160 en CPU ni reconstruir spans.
//La ruta de biomas mezclados (mezcla con peso t>0) sigue intacta por el camino de spans.
//Identidad byte con la ruta de producción —ambas pasan por el mismo pipeline GL con
//glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA):
// - GL_NEAREST en min/mag y teselación 1:1 (sin filtrado ni mipmaps; NPOT con GL_CLAMP_TO_EDGE);
// - texel=floor(u*w): los vértices son enteros y las tejas cubren piso(u*w) correcto;
// - GL_REPLACE (sin modulación de color) y GL_UNPACK_ALIGNMENT=1;
// - alfa==0: la mezcla deja dst intacto (0·src + 1·dst), equivalente exacto al salto
//   de spans alfa==0 de la ruta de producción (los spans alfa==0 nunca se dibujan);
// - vértices recortados a [0,674): la ruta de spans nunca escribe fuera de la ventana.
//El "underlay" (cielo, estrellas, sol, nubes) permanece byte-idéntico: esta ruta sólo
//sustituye el dibujo de las bandas. Sin medición física EM250: evidencia por CI GL.
#include <SDL2/SDL_opengl.h>
#include <array>
#include <cstdint>
#include <map>
#include <tuple>
#include "landscape.hpp"
namespace vy::expedition {
class JourneyPanoramaGL {
 using Key=std::tuple<uint32_t,int,int,int>; // seed, columnas, familia, capa
 struct Texture {GLuint id=0;uint64_t age=0;int w=0;};
 std::map<Key,Texture>textures_;
 uint64_t age_=0,uploads_=0,evictions_=0,bytes_=0,quads_=0,draws_=0;
 static constexpr size_t LIMIT=6; // igual que la caché CPU de bandas
 static void tile(double x0,double x1,double y,double u0,double u1){
  glBegin(GL_QUADS);
  glTexCoord2d(u0,0);glVertex2d(x0,y);
  glTexCoord2d(u1,0);glVertex2d(x1,y);
  glTexCoord2d(u1,1);glVertex2d(x1,y+160);
  glTexCoord2d(u0,1);glVertex2d(x0,y+160);
  glEnd();
 }
 GLuint texture(const landscape::Band&b,const Key&key){
  auto it=textures_.find(key);
  if(it!=textures_.end()){it->second.age=++age_;return it->second.id;}
  GLuint id=0;glGenTextures(1,&id);
  if(!id)throw std::runtime_error("Cannot allocate panorama texture");
  glBindTexture(GL_TEXTURE_2D,id);
  glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_NEAREST);
  glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,GL_NEAREST);
  glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_S,GL_CLAMP_TO_EDGE);
  glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_T,GL_CLAMP_TO_EDGE);
  glPixelStorei(GL_UNPACK_ALIGNMENT,1);glPixelStorei(GL_UNPACK_ROW_LENGTH,0);glPixelStorei(GL_UNPACK_SKIP_ROWS,0);glPixelStorei(GL_UNPACK_SKIP_PIXELS,0);
  glTexImage2D(GL_TEXTURE_2D,0,GL_RGBA,b.image.w,160,0,GL_RGBA,GL_UNSIGNED_BYTE,b.image.data.data());
  if(glGetError()!=GL_NO_ERROR){glDeleteTextures(1,&id);throw std::runtime_error("Cannot upload panorama texture");}
  if(textures_.size()>=LIMIT){auto old=textures_.begin();for(auto q=textures_.begin();q!=textures_.end();++q)if(q->second.age<old->second.age)old=q;glDeleteTextures(1,&old->second.id);textures_.erase(old);++evictions_;}
  textures_[key]={id,++age_,b.image.w};++uploads_;bytes_+=uint64_t(size_t(b.image.w)*160*4);
  return textures_[key].id;
 }
 public:
 struct Stats {uint64_t uploads,evictions,bytes,quads,draws;size_t textures;};
 Stats stats()const{return {uploads_,evictions_,bytes_,quads_,draws_,textures_.size()};}
 JourneyPanoramaGL()=default;JourneyPanoramaGL(const JourneyPanoramaGL&)=delete;JourneyPanoramaGL&operator=(const JourneyPanoramaGL&)=delete;
 ~JourneyPanoramaGL(){if(!textures_.empty()){GLuint all[LIMIT];size_t n=0;for(auto&kv:textures_)all[n++]=kv.second.id;glDeleteTextures(GLsizei(n),all);textures_.clear();}}
 // Dibuja las capas [firstLayer,3) en orden (baja → alta). bands[l] debe ser válido
 // para l ∈ [firstLayer,3); shifts[l] ∈ [0, bands[l]->image.w). Devuelve true si dibujó.
 bool draw(const World&w,int family,const std::array<const landscape::Band*,3>&bands,const std::array<int,3>&shifts,int firstLayer,double y){
  if(firstLayer<0||firstLayer>2)return false;
  bool engaged=false;
  glPushAttrib(GL_ENABLE_BIT|GL_TEXTURE_BIT|GL_COLOR_BUFFER_BIT|GL_CURRENT_BIT);
  glShadeModel(GL_FLAT);
  glColor4ub(255,255,255,255);
  glEnable(GL_TEXTURE_2D);
  glTexEnvi(GL_TEXTURE_ENV,GL_TEXTURE_ENV_MODE,GL_REPLACE);
  for(int l=firstLayer;l<3;++l){
   const auto&b=*bands[l];const Key key{uint32_t(w.seed),w.cols,family,l};
   const GLuint id=texture(b,key);glBindTexture(GL_TEXTURE_2D,id);
   const double bw=double(b.image.w),shift=double(shifts[l]);
   for(double xk=-shift;xk<674.;xk+=bw){
    const double x0=xk<0.?0.:xk,x1=xk+bw>674.?674.:xk+bw;
    if(x1<=x0)continue;
    const double u0=(x0-xk)/bw,u1=(x1-xk)/bw;
    tile(x0,x1,y,u0,u1);++quads_;
   }
   engaged=true;
  }
  glBindTexture(GL_TEXTURE_2D,0);
  glDisable(GL_TEXTURE_2D);
  glPopAttrib();
  if(engaged)++draws_;
  return engaged;
 }
};
} // namespace vy::expedition

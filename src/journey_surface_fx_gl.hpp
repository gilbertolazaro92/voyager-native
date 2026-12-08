#pragma once
#include "journey_surface_fx.hpp"
#include <SDL2/SDL_opengl.h>
namespace vy::expedition {
//124 Host-private POT atlas; same native raster/draw stream as SceneArt.
// Caller ends glBegin first. Texture lifetime ends BEFORE the SDL context.
class JourneySurfaceFXGL {
 std::array<GLuint,2>ids_{};uint64_t uploads_=0,tiles_=0,halos_=0;
 void init(){
  if(ids_[0])return;
  auto atlas=vy::lava::atlas(),halo=vy::lava::glow();
  glGenTextures(2,ids_.data());
  if(!ids_[0]||!ids_[1]){glDeleteTextures(2,ids_.data());ids_={};throw std::runtime_error("Cannot allocate surfaceFX textures");}
  for(int i=0;i<2;++i){
   glBindTexture(GL_TEXTURE_2D,ids_[i]);
   glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_NEAREST);glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,GL_NEAREST);
   glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_S,GL_CLAMP_TO_EDGE);glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_T,GL_CLAMP_TO_EDGE);
   const auto&r=i?halo:atlas;int h=i?64:256;
   glTexImage2D(GL_TEXTURE_2D,0,GL_RGBA,r.w,h,0,GL_RGBA,GL_UNSIGNED_BYTE,nullptr);
   glTexSubImage2D(GL_TEXTURE_2D,0,0,0,r.w,r.h,GL_RGBA,GL_UNSIGNED_BYTE,r.data.data());
   if(glGetError()!=GL_NO_ERROR){glDeleteTextures(2,ids_.data());ids_={};throw std::runtime_error("Cannot upload surfaceFX atlas");}
  }
  uploads_+=2;
 }
 static void quad(int sx,int sy,int sw,int sh,int x,int y,int w,int h,double tw,double th){
  glTexCoord2d(sx/tw,sy/th);glVertex2d(x,y);glTexCoord2d((sx+sw)/tw,sy/th);glVertex2d(x+w,y);
  glTexCoord2d((sx+sw)/tw,(sy+sh)/th);glVertex2d(x+w,y+h);glTexCoord2d(sx/tw,(sy+sh)/th);glVertex2d(x,y+h);
 }
 public:
 JourneySurfaceFXGL()=default;JourneySurfaceFXGL(const JourneySurfaceFXGL&)=delete;JourneySurfaceFXGL&operator=(const JourneySurfaceFXGL&)=delete;
 ~JourneySurfaceFXGL(){glDeleteTextures(2,ids_.data());}
 struct Stats{uint64_t uploads,tiles,halos;std::array<GLuint,2>textures;};
 Stats stats()const{return {uploads_,tiles_,halos_,ids_};}
 void draw(const water::Flow&f,double cx,double cy,double clock,double space,bool glow,const JourneyPanel::Layout&layout,int width,int height,int dw,int dh){
  JourneySurfaceFX::viewport(cx,cy,clock);if(!JourneySurfaceFX::flow(f)||f.cells.empty())return;
  if(!std::isfinite(space)||space<0||space>1)throw std::runtime_error("Invalid surfaceFX space blend");
  glPushAttrib(GL_ENABLE_BIT|GL_COLOR_BUFFER_BIT|GL_TEXTURE_BIT|GL_CURRENT_BIT|GL_SCISSOR_BIT);
  glMatrixMode(GL_MODELVIEW);glPushMatrix();
  struct Restore{~Restore(){glMatrixMode(GL_MODELVIEW);glPopMatrix();glPopAttrib();}}restore;
  double sx=double(dw)/width,sy=double(dh)/height;
  int l=int(std::ceil(layout.offsetX*sx)),r=int(std::floor((layout.offsetX+674*layout.scale)*sx));
  int t=int(std::ceil(layout.offsetY*sy)),b=int(std::floor((layout.offsetY+445*layout.scale)*sy));
  glEnable(GL_SCISSOR_TEST);glScissor(l,dh-b,std::max(0,r-l),std::max(0,b-t));
  glTranslated(layout.offsetX,layout.offsetY,0);glScaled(layout.scale,layout.scale,1);
  init();glEnable(GL_TEXTURE_2D);glEnable(GL_BLEND);glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);glTexEnvi(GL_TEXTURE_ENV,GL_TEXTURE_ENV_MODE,GL_MODULATE);
  glBindTexture(GL_TEXTURE_2D,ids_[glow?1:0]);glColor4f(1,1,1,1);glBegin(GL_QUADS);
  if(glow)JourneySurfaceFX::glow(f,cx,cy,clock,space,[&](int x,int y,double a){glColor4d(1,1,1,a);quad(0,0,64,64,x,y,64,64,64,64);++halos_;});
  else JourneySurfaceFX::lava(f,cx,cy,clock,[&](int sx,int sy,int sw,int sh,int x,int y,int w,int h){quad(sx,sy,sw,sh,x,y,w,h,128,256);++tiles_;});
  glEnd();
 }
};
} // namespace vy::expedition

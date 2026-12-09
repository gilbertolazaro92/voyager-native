#pragma once
#include "journey_deck_art.hpp"
#include "journey_panel.hpp"
#include <SDL2/SDL_opengl.h>
namespace vy::expedition {
//139 One current room, one POT texture; descriptors/windows by value, no owner pointers.
class JourneyDeckGL {
 GLuint texture_=0;std::string key_,room_;std::vector<deck139::Window>windows_;int width_=0;uint64_t builds_=0,uploads_=0;deck139::Camera camera_{};
public:
 JourneyDeckGL()=default;JourneyDeckGL(const JourneyDeckGL&)=delete;JourneyDeckGL&operator=(const JourneyDeckGL&)=delete;
 ~JourneyDeckGL(){if(texture_)glDeleteTextures(1,&texture_);}
 struct Stats{GLuint texture;uint64_t builds,uploads;std::string room;double cam,floor,scale;size_t windows;};Stats stats()const{return {texture_,builds_,uploads_,room_,camera_.cam,camera_.floor,camera_.scale,windows_.size()};}
 void ensure(const catalog::Station&d,const catalog::Node&n){
  if(d.fortress||d.id!="S0")throw std::runtime_error("Deck not ported");std::string key=std::to_string(d.seed)+"/"+n.id+"/"+n.type+"/"+n.code+"/"+std::to_string(n.width)+"/"+std::to_string(n.height)+"/"+std::to_string(n.skin)+"/"+std::to_string(n.rib)+"/"+std::to_string(n.windowSeed)+"/"+std::to_string(d.hull[4]);for(auto&a:n.doors)key+="/"+a.to+":"+std::to_string(a.x);
  if(key==key_)return;auto sheet=deck139::sheet(d,n);if(!texture_)glGenTextures(1,&texture_);glBindTexture(GL_TEXTURE_2D,texture_);glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_NEAREST);glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,GL_NEAREST);glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_S,GL_CLAMP_TO_EDGE);glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_T,GL_CLAMP_TO_EDGE);glTexImage2D(GL_TEXTURE_2D,0,GL_RGBA,1024,256,0,GL_RGBA,GL_UNSIGNED_BYTE,nullptr);glTexSubImage2D(GL_TEXTURE_2D,0,0,0,sheet.image.w,222,GL_RGBA,GL_UNSIGNED_BYTE,sheet.image.data.data());glBindTexture(GL_TEXTURE_2D,0);glDisable(GL_TEXTURE_2D);if(!texture_||glGetError()!=GL_NO_ERROR)throw std::runtime_error("Deck texture failed");width_=sheet.image.w;windows_=std::move(sheet.windows);key_=std::move(key);room_=n.id;++builds_;++uploads_;
 }
 void draw(const JourneyPanel::Layout&l,const deck139::Camera&c,double alpha){
  camera_=c;double x=c.x(-16),y=c.y(-161),w=width_*c.scale,h=222*c.scale,left=std::max(0.,x),right=std::min(674.,x+w),top=std::max(0.,y),bottom=std::min(445.,y+h);if(left>=right||top>=bottom)return;
  double u=(left-x)/c.scale/1024,v=(top-y)/c.scale/256,uu=(right-x)/c.scale/1024,vv=(bottom-y)/c.scale/256;left=l.offsetX+left*l.scale;right=l.offsetX+right*l.scale;top=l.offsetY+top*l.scale;bottom=l.offsetY+bottom*l.scale;
  glEnable(GL_TEXTURE_2D);glBindTexture(GL_TEXTURE_2D,texture_);glColor4ub(255,255,255,uint8_t(jr(clamp(alpha,0.,1.)*255)));glBegin(GL_QUADS);glTexCoord2d(u,v);glVertex2d(left,top);glTexCoord2d(uu,v);glVertex2d(right,top);glTexCoord2d(uu,vv);glVertex2d(right,bottom);glTexCoord2d(u,vv);glVertex2d(left,bottom);glEnd();glBindTexture(GL_TEXTURE_2D,0);glDisable(GL_TEXTURE_2D);
 }
 template<class Rect>void architecture(const yard::Visit&v,const deck139::Camera&cam,Rect rect){
  auto&n=v.cell();if(n.type=="dock")return;rect(0,0,674,445,0x13212bff);double top=jr((cam.floor-n.height-23)*cam.scale),bottom=jr((cam.floor+36)*cam.scale);
  auto emit=[&](const deck139::Command&q){rect(q[0],q[1],q[2],q[3],uint32_t(q[5])<<24|uint32_t(q[6])<<16|uint32_t(q[7])<<8|uint32_t(jr(q[8]*255)));};deck139::Canvas c(1,1,emit,false,0);
  for(double x=-57-std::fmod(jr(cam.cam*.7),54);x<682;x+=54){deck139::beam(c,x,top,x+29,0,"#1e3039",4);deck139::beam(c,x,bottom,x+31,445,"#1a2a33",3);}rect(0,top-1,674,2,0x293b42ff);rect(0,top+3,674,1,0x3a4d51ff);rect(0,bottom+2,674,3,0x20313aff);
 }
 template<class Rect>void dynamic(const yard::Visit&v,const deck139::Camera&cam,Rect rect){
  auto emit=[&](const deck139::Command&q){rect(cam.x(q[0]),cam.y(q[1]),q[2]*cam.scale,q[3]*cam.scale,uint32_t(q[5])<<24|uint32_t(q[6])<<16|uint32_t(q[7])<<8|uint32_t(jr(q[8]*255)));};deck139::Canvas c(1,1,emit,false,0);auto&n=v.cell();
  for(int x=17,i=0;x<n.width-8;x+=36,++i){bool active=std::sin(v.clock*2.4-i*.47+n.lamp)>.55;deck139::R(c,x,-1,8,3,deck139::K.deep);deck139::R(c,x+1,-1,6,1,active?deck139::K.hot:deck139::K.cu);}
  if(v.walk())for(auto&d:n.doors)deck139::openSeal(c,n,d,clamp((51-std::abs(v.eva.x-d.x))/37,0.,1.));
 }
 template<class Rect>void dust(const yard::Visit&v,const deck139::Camera&cam,Rect rect){for(auto&win:windows_)for(int j=0;j<3;++j){double dr=std::fmod(j*17+v.clock*3.1,161-win.y-win.h-9),xx=win.x+win.w*(.12+.29*j)+dr;rect(cam.x(jr(xx)),cam.y(jr(win.y+win.h-161+dr)),cam.scale,cam.scale,0xffdc9e8f);}}
};
} // namespace vy::expedition

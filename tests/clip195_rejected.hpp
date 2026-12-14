// REJECTED optimization: QA reproducer only. NEVER include from src/.
#pragma once
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <optional>
namespace vy::expedition {
// Pixel rectangles use bottom-left GL coordinates. No GL or gameplay state.
struct ScreenClip {
 struct Rect {int x=0,y=0,w=0,h=0;};
 static Rect intersect(Rect a,Rect b){
  const int64_t x=std::max(a.x,b.x),y=std::max(a.y,b.y);
  const int64_t r=std::min(int64_t(a.x)+std::max(0,a.w),int64_t(b.x)+std::max(0,b.w));
  const int64_t t=std::min(int64_t(a.y)+std::max(0,a.h),int64_t(b.y)+std::max(0,b.h));
  return {int(x),int(y),int(std::max(int64_t(0),r-x)),int(std::max(int64_t(0),t-y))};
 }
 // REJECTED195: integral edges are NOT sufficient for identical rasterization.
 // Kept only to reproduce the rejected hypothesis, never included by runtime.
 static std::optional<Rect> integral(double l,double t,double r,double b,int ww,int wh,int dw,int dh){
  if(ww<=0||wh<=0||dw<=0||dh<=0||!std::isfinite(l)||!std::isfinite(t)||!std::isfinite(r)||!std::isfinite(b)||l<0||t<0||r<l||b<t||r>ww||b>wh)return {};
  const double x=l*dw/ww,xx=r*dw/ww,y=t*dh/wh,yy=b*dh/wh;
  for(double n:{x,xx,y,yy})if(!std::isfinite(n)||std::abs(n-std::round(n))>1e-8)return {};
  const int left=int(std::round(x)),right=int(std::round(xx)),top=int(std::round(y)),bottom=int(std::round(yy));
  return Rect{left,dh-bottom,right-left,bottom-top};
 }
};
} // namespace vy::expedition
#ifndef CLIP195_CPU_ONLY
#include <SDL2/SDL_opengl.h>
namespace vy::expedition {
// Snapshot ONCE per child pass, especially when drawing sibling tree sections.
struct JourneyScissorGL {
 bool enabled=false;ScreenClip::Rect box;
 static JourneyScissorGL current(){GLint r[4];glGetIntegerv(GL_SCISSOR_BOX,r);return {bool(glIsEnabled(GL_SCISSOR_TEST)),{r[0],r[1],r[2],r[3]}};}
 void apply(int x,int y,int w,int h)const{auto r=ScreenClip::Rect{x,y,w,h};if(enabled)r=ScreenClip::intersect(box,r);glEnable(GL_SCISSOR_TEST);glScissor(r.x,r.y,r.w,r.h);}
 void restore()const{glScissor(box.x,box.y,box.w,box.h);if(enabled)glEnable(GL_SCISSOR_TEST);else glDisable(GL_SCISSOR_TEST);}
 static void nested(int x,int y,int w,int h){current().apply(x,y,w,h);}
};
class JourneyWorldClipGL {
 JourneyScissorGL previous_;
 bool screen_=false,active_=true;
public:
 JourneyWorldClipGL(double left,double top,double right,double bottom,int ww,int wh,int dw,int dh):previous_(JourneyScissorGL::current()){
  auto pixels=ScreenClip::integral(left,top,right,bottom,ww,wh,dw,dh);screen_=bool(pixels);
  const GLdouble planes[4][4]={{1,0,0,-left},{-1,0,0,right},{0,1,0,-top},{0,-1,0,bottom}};
  for(int n=0;n<4;++n){glClipPlane(GL_CLIP_PLANE0+n,planes[n]);if(screen_)glDisable(GL_CLIP_PLANE0+n);else glEnable(GL_CLIP_PLANE0+n);}
  if(pixels)previous_.apply(pixels->x,pixels->y,pixels->w,pixels->h);
 }
 JourneyWorldClipGL(const JourneyWorldClipGL&)=delete;JourneyWorldClipGL&operator=(const JourneyWorldClipGL&)=delete;
 bool screen()const{return screen_;}
 void finish(){if(!active_)return;for(int n=0;n<4;++n)glDisable(GL_CLIP_PLANE0+n);previous_.restore();active_=false;}
 ~JourneyWorldClipGL(){finish();}
};
} // namespace vy::expedition

#endif // !CLIP195_CPU_ONLY

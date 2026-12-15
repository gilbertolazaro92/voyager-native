#pragma once
#include "journey_render_policy.hpp"
#include <SDL2/SDL.h>
#include <SDL2/SDL_opengl.h>
namespace vy::expedition {
class JourneyWorldTargetGL {
 PFNGLGENFRAMEBUFFERSEXTPROC gen_=nullptr;PFNGLDELETEFRAMEBUFFERSEXTPROC del_=nullptr;PFNGLBINDFRAMEBUFFEREXTPROC bind_=nullptr;PFNGLCHECKFRAMEBUFFERSTATUSEXTPROC check_=nullptr;PFNGLFRAMEBUFFERTEXTURE2DEXTPROC attach_=nullptr;
 GLuint texture_=0,frame_=0;int tw_=0,th_=0,maxTexture_=0;bool checked_=false,supported_=false,active_=false;
 GLint previous_=0;int failedW_=0,failedH_=0;uint64_t builds_=0,failures_=0,composites_=0;
 JourneyRenderInfo info_{};
 bool support(){
  if(checked_)return supported_;checked_=true;const auto*extensions=reinterpret_cast<const char*>(glGetString(GL_EXTENSIONS));
  bool found=false;if(extensions){const char*at=extensions;while((at=std::strstr(at,"GL_EXT_framebuffer_object"))){if((at==extensions||at[-1]==' ')&&(at[25]==' '||at[25]==0)){found=true;break;}++at;}}
  if(!found)return false;
  gen_=reinterpret_cast<PFNGLGENFRAMEBUFFERSEXTPROC>(SDL_GL_GetProcAddress("glGenFramebuffersEXT"));del_=reinterpret_cast<PFNGLDELETEFRAMEBUFFERSEXTPROC>(SDL_GL_GetProcAddress("glDeleteFramebuffersEXT"));bind_=reinterpret_cast<PFNGLBINDFRAMEBUFFEREXTPROC>(SDL_GL_GetProcAddress("glBindFramebufferEXT"));check_=reinterpret_cast<PFNGLCHECKFRAMEBUFFERSTATUSEXTPROC>(SDL_GL_GetProcAddress("glCheckFramebufferStatusEXT"));attach_=reinterpret_cast<PFNGLFRAMEBUFFERTEXTURE2DEXTPROC>(SDL_GL_GetProcAddress("glFramebufferTexture2DEXT"));
  supported_=gen_&&del_&&bind_&&check_&&attach_;if(supported_)glGetIntegerv(GL_MAX_TEXTURE_SIZE,&maxTexture_);return supported_;
 }
 void release(){if(frame_&&del_)del_(1,&frame_);if(texture_)glDeleteTextures(1,&texture_);frame_=texture_=0;tw_=th_=0;}
 void abort()noexcept{if(active_&&bind_){bind_(GL_FRAMEBUFFER_EXT,GLuint(previous_));active_=false;}}
 public:
 // Explicit fault injection for the resource harness only; never a preference/env flag.
 enum class Fault{None,Unsupported,Allocate,Incomplete};
 struct Stats{uint64_t builds,failures,composites;GLuint texture,frame;bool active;};
 JourneyWorldTargetGL()=default;JourneyWorldTargetGL(const JourneyWorldTargetGL&)=delete;JourneyWorldTargetGL&operator=(const JourneyWorldTargetGL&)=delete;
 ~JourneyWorldTargetGL(){abort();release();}
 Stats stats()const{return {builds_,failures_,composites_,texture_,frame_,active_};}const JourneyRenderInfo&info()const{return info_;}
 void retry(){failedW_=failedH_=0;checked_=supported_=false;}
 class Pass {
  JourneyWorldTargetGL*owner_;int dw_,dh_;
  public:Pass(JourneyWorldTargetGL&o,int w,int h):owner_(&o),dw_(w),dh_(h){}Pass(const Pass&)=delete;Pass&operator=(const Pass&)=delete;
  ~Pass(){if(owner_)owner_->abort();}
  void finish(){if(owner_){owner_->finish(dw_,dh_);owner_=nullptr;}}
 };
 Pass begin(int dw,int dh,int percent,Fault fault=Fault::None){
  if(active_)throw std::runtime_error("Nested world raster pass");
  if(dw<1||dh<1||dw>16384||dh>16384||!JourneyRenderSettings::validPercent(percent))throw std::runtime_error("Invalid world target");
  info_={dw,dh,dw,dh,percent,100,JourneyRenderInfo::Direct};
  if(percent==100){release();return Pass(*this,dw,dh);}
  if(fault==Fault::Unsupported||!support()){info_.mode=JourneyRenderInfo::Unsupported;return Pass(*this,dw,dh);}
  const auto plan=JourneyRenderPlan::make(dw,dh,percent,maxTexture_);
  if(!plan.usable){info_.mode=JourneyRenderInfo::Unavailable;return Pass(*this,dw,dh);}
  if(failedW_==plan.tw&&failedH_==plan.th){info_.mode=JourneyRenderInfo::Resources;return Pass(*this,dw,dh);}
  if(!frame_||tw_!=plan.tw||th_!=plan.th){
   if(glGetError()!=GL_NO_ERROR)throw std::runtime_error("OpenGL error before world target allocation");
   GLint oldFrame=0,oldTexture=0;glGetIntegerv(GL_FRAMEBUFFER_BINDING_EXT,&oldFrame);glGetIntegerv(GL_TEXTURE_BINDING_2D,&oldTexture);GLuint texture=0,frame=0;bool ok=false;
   if(fault!=Fault::Allocate){glGenTextures(1,&texture);gen_(1,&frame);
    if(texture&&frame){glBindTexture(GL_TEXTURE_2D,texture);glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_NEAREST);glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,GL_NEAREST);glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_S,GL_CLAMP_TO_EDGE);glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_T,GL_CLAMP_TO_EDGE);
     glTexImage2D(GL_TEXTURE_2D,0,GL_RGBA,plan.tw,plan.th,0,GL_RGBA,GL_UNSIGNED_BYTE,nullptr);bind_(GL_FRAMEBUFFER_EXT,frame);attach_(GL_FRAMEBUFFER_EXT,GL_COLOR_ATTACHMENT0_EXT,GL_TEXTURE_2D,texture,0);
     ok=check_(GL_FRAMEBUFFER_EXT)==GL_FRAMEBUFFER_COMPLETE_EXT&&fault!=Fault::Incomplete;
    }
   }
   // Only errors from this allocation block are consumed. Never replay world drawing.
   if(glGetError()!=GL_NO_ERROR)ok=false;
   bind_(GL_FRAMEBUFFER_EXT,GLuint(oldFrame));glBindTexture(GL_TEXTURE_2D,GLuint(oldTexture));
   if(!ok){if(frame)del_(1,&frame);if(texture)glDeleteTextures(1,&texture);failedW_=plan.tw;failedH_=plan.th;++failures_;info_.mode=JourneyRenderInfo::Resources;return Pass(*this,dw,dh);}
   release();texture_=texture;frame_=frame;tw_=plan.tw;th_=plan.th;++builds_;
  }
  glGetIntegerv(GL_FRAMEBUFFER_BINDING_EXT,&previous_);bind_(GL_FRAMEBUFFER_EXT,frame_);active_=true;
  info_.width=plan.width;info_.height=plan.height;info_.effectivePercent=int(std::round(100.*plan.width/dw));info_.mode=plan.limited?JourneyRenderInfo::Limited:JourneyRenderInfo::Scaled;
  return Pass(*this,dw,dh);
 }
 private:
 void finish(int dw,int dh){
  if(!active_)return;abort();
  glPushAttrib(GL_ENABLE_BIT|GL_COLOR_BUFFER_BIT|GL_TEXTURE_BIT|GL_CURRENT_BIT|GL_VIEWPORT_BIT|GL_SCISSOR_BIT|GL_TRANSFORM_BIT);
  GLint mode;glGetIntegerv(GL_MATRIX_MODE,&mode);glMatrixMode(GL_PROJECTION);glPushMatrix();glLoadIdentity();glMatrixMode(GL_MODELVIEW);glPushMatrix();glLoadIdentity();glViewport(0,0,dw,dh);
  glDisable(GL_DEPTH_TEST);glDisable(GL_BLEND);glDisable(GL_SCISSOR_TEST);for(int n=0;n<6;++n)glDisable(GL_CLIP_PLANE0+n);glEnable(GL_TEXTURE_2D);glBindTexture(GL_TEXTURE_2D,texture_);glTexEnvi(GL_TEXTURE_ENV,GL_TEXTURE_ENV_MODE,GL_MODULATE);glColor4f(1,1,1,1);
  double u=double(info_.width)/tw_,v=double(info_.height)/th_;
  glBegin(GL_QUADS);glTexCoord2d(0,0);glVertex2d(-1,-1);glTexCoord2d(u,0);glVertex2d(1,-1);glTexCoord2d(u,v);glVertex2d(1,1);glTexCoord2d(0,v);glVertex2d(-1,1);glEnd();++composites_;
  glPopMatrix();glMatrixMode(GL_PROJECTION);glPopMatrix();glMatrixMode(mode);glPopAttrib();
 }
};
}

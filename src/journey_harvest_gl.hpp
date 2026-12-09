#pragma once
#include "journey_harvest_fx.hpp"
#include "journey_visual.hpp"
#include <SDL2/SDL_opengl.h>
namespace vy::expedition {
//129 The CURRENT native whole-tree raster and roots, split by original137
// section clips/transforms. No replacement sprite, new texture, FBO or shader.
struct JourneyHarvestGL {
 uint64_t sectionsDrawn=0,windSectionsDrawn=0;double canopyTime=0,canopyWind=0;
 void draw(const JourneyHarvestFX&fx,JourneyVisual&visual,const World&w,const JourneyVisual::Camera&camera,const JourneyPanel::Layout&layout,int width,int height,int drawableW,int drawableH,double time=0,double wind=0){
  canopyTime=time;canopyWind=wind;
  if(!fx.treeCount)return;
  glPushAttrib(GL_ENABLE_BIT|GL_COLOR_BUFFER_BIT|GL_TEXTURE_BIT|GL_CURRENT_BIT|GL_SCISSOR_BIT);
  GLint previousMode=0;glGetIntegerv(GL_MATRIX_MODE,&previousMode);glMatrixMode(GL_MODELVIEW);glPushMatrix();
  struct Restore {GLint mode;~Restore(){glMatrixMode(GL_MODELVIEW);glPopMatrix();glPopAttrib();glMatrixMode(mode);}}restore{previousMode};
  glDisable(GL_TEXTURE_2D);glEnable(GL_BLEND);glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);glEnable(GL_SCISSOR_TEST);
  double sx=double(drawableW)/width,sy=double(drawableH)/height;
  for(size_t i=0;i<fx.treeCount;++i){const auto&f=fx.falls[i];bool windy=JourneyVisual::breeze(f.tree,time,wind);auto&image=visual.treeImage(f.tree,f.forest,windy);auto sections=JourneyHarvestFX::sections(f);
   JourneyVisual::wrappedCopies(camera.x-337,w.width(),f.tree.x,520,[&](double x){double bx=jr(x),by=jr(f.tree.y-camera.y);
    for(const auto&section:sections){double l=std::max(0.,bx+section.left),r=std::min(674.,bx+section.left+section.width),t=std::max(0.,by+section.top),b=std::min(445.,by+section.top+section.height);if(l>=r||t>=b)continue;
     int left=int(std::ceil((layout.offsetX+l*layout.scale)*sx-.5)),right=int(std::ceil((layout.offsetX+r*layout.scale)*sx-.5));
     int top=int(std::ceil((layout.offsetY+t*layout.scale)*sy-.5)),bottom=int(std::ceil((layout.offsetY+b*layout.scale)*sy-.5));
     glScissor(left,drawableH-bottom,std::max(0,right-left),std::max(0,bottom-top));
     glPushMatrix();glTranslated(layout.offsetX,layout.offsetY,0);glScaled(layout.scale,layout.scale,1);glTranslated(bx+section.dx,by+section.dy,0);glRotated(section.angle*180/3.141592653589793,0,0,1);glTranslated(0,section.sourceY,0);
     auto rect=[&](double px,double py,double ww,double hh,uint32_t c){glColor4ub(c>>24,(c>>16)&255,(c>>8)&255,uint8_t(jr((c&255)*section.alpha)));glVertex2d(px,py);glVertex2d(px+ww,py);glVertex2d(px+ww,py+hh);glVertex2d(px,py+hh);};
     glBegin(GL_QUADS);
     if(botany::canopyKind(f.tree.kind))botany::roots(w,f.tree,[&](int u,int v,RGB c){rect(u,v,1,1,uint32_t(c.r)<<24|uint32_t(c.g)<<16|uint32_t(c.b)<<8|255);});
     image.sprite.draw(rect,-image.ax,-image.ay,1);glEnd();glPopMatrix();++sectionsDrawn;if(windy)++windSectionsDrawn;
    }
   });
  }
 }
};
} // namespace vy::expedition

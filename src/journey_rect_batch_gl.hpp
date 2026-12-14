#pragma once
#include "rect_batch.hpp"
#include <SDL2/SDL_opengl.h>
namespace vy::expedition {
// Legacy client arrays (GL1.1), not VBO/FBO/shaders. Host owns context/lifetime.
class JourneyRectBatchGL {
 RectBatch data_;
 double left_=0,top_=0,right_=0,bottom_=0;
 bool opaque_=false,colorPending_=false;
 uint32_t lastColor_=0;
 void finishColor(){if(colorPending_){glColor4ub(lastColor_>>24,(lastColor_>>16)&255,(lastColor_>>8)&255,lastColor_&255);colorPending_=false;}}
public:
 uint64_t draws=0,quads=0;
 void bounds(double l,double t,double r,double b){left_=l;top_=t;right_=r;bottom_=b;}
 void begin(){} // Existing pass boundaries are kept, but no per-vertex GL calls.
 void rect(double l,double t,double r,double b,uint32_t c){
  const bool opaque=(c&255)==255;
  if(!data_.vertices.empty()&&opaque_!=opaque)end();
  opaque_=opaque;lastColor_=c;colorPending_=true;
  l=std::max(l,left_);t=std::max(t,top_);r=std::min(r,right_);b=std::min(b,bottom_);
  data_.rect(l,t,r,b,c,[&](){end();});
  colorPending_=true;
 }
 void end(){
  auto &v=data_.vertices;if(v.empty()){finishColor();return;}
  glPushAttrib(GL_ENABLE_BIT|GL_CURRENT_BIT|GL_LIGHTING_BIT);
  // Every quad has one constant color; no per-fragment interpolation needed.
  glShadeModel(GL_FLAT);
  if(opaque_)glDisable(GL_BLEND);
  glPushClientAttrib(GL_CLIENT_VERTEX_ARRAY_BIT);
  // These quads are already clipped to the exact axis-aligned UI bounds.
  // Keep the planes for raw world passes, but do not ask the driver to clip
  // thousands of individual bitmap spans (notably costly on legacy hardware).
  for(int n=0;n<4;++n)glDisable(GL_CLIP_PLANE0+n);
  glDisable(GL_TEXTURE_2D);
  glClientActiveTexture(GL_TEXTURE1);glDisableClientState(GL_TEXTURE_COORD_ARRAY);
  glClientActiveTexture(GL_TEXTURE0);glDisableClientState(GL_TEXTURE_COORD_ARRAY);
  glDisableClientState(GL_NORMAL_ARRAY);glDisableClientState(GL_INDEX_ARRAY);glDisableClientState(GL_EDGE_FLAG_ARRAY);
  glEnableClientState(GL_VERTEX_ARRAY);glEnableClientState(GL_COLOR_ARRAY);
  glVertexPointer(2,GL_DOUBLE,sizeof(RectBatch::Vertex),&v[0].x);
  glColorPointer(4,GL_UNSIGNED_BYTE,sizeof(RectBatch::Vertex),v[0].color.data());
  glDrawArrays(GL_QUADS,0,GLsizei(v.size()));
  ++draws;quads+=v.size()/4;
  glPopClientAttrib();glPopAttrib();
  // glDrawArrays may leave current color unspecified; match the old last rect.
  v.clear();finishColor();
 }
};
} // namespace vy::expedition

#pragma once
#include <array>
#include <cstddef>
namespace vy::expedition {
// CPU-only, fixed storage: retain the exact old XY/UV and submission order.
struct TextureQuadBatch {
 struct Vertex {double x,y,u,v;};
 static constexpr size_t QUADS=128,VERTICES=QUADS*4;
 std::array<Vertex,VERTICES> vertices{};size_t size=0;
 template<class Flush>void quad(double x,double y,double xx,double yy,double u,double v,double uu,double vv,Flush flush){
  if(size==VERTICES)flush();
  vertices[size++]={x,y,u,v};vertices[size++]={xx,y,uu,v};
  vertices[size++]={xx,yy,uu,vv};vertices[size++]={x,yy,u,vv};
 }
 void clear(){size=0;}
};
} // namespace vy::expedition

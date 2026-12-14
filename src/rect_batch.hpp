#pragma once
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <vector>
namespace vy::expedition {
// Presentation-only geometry. No sorting: transparent layers retain their order.
struct RectBatch {
 struct Vertex {double x,y;std::array<uint8_t,4> color;};
 static constexpr size_t QUADS=4096,VERTICES=QUADS*4;
 std::vector<Vertex> vertices;
 RectBatch(){vertices.reserve(VERTICES);}
 template<class Flush>void rect(double l,double t,double r,double b,uint32_t color,Flush flush){
  if(!(l<r&&t<b))return;
  if(vertices.size()==VERTICES)flush();
  const std::array<uint8_t,4> c{{uint8_t(color>>24),uint8_t(color>>16),uint8_t(color>>8),uint8_t(color)}};
  vertices.push_back({l,t,c});vertices.push_back({r,t,c});vertices.push_back({r,b,c});vertices.push_back({l,b,c});
 }
};
} // namespace vy::expedition

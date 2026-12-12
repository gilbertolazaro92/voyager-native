#pragma once
#include <cstdint>
namespace vy::presentation {
// Physical drawable viewport, independent of the chosen internal raster.
// Scale continuously: a maximized netbook window must not wait for another
// integer multiple of480x270. Only aspect-ratio bars remain; never crop/stretch.
struct Viewport { int x=0,y=0,w=0,h=0; };
inline Viewport fit(int dw,int dh) {
  if(dw<=0||dh<=0)return {};
  int w=dw,h=dh;
  if(int64_t(dw)*270<=int64_t(dh)*480)
    h=int(int64_t(dw)*270/480);
  else
    w=int(int64_t(dh)*480/270);
  return {(dw-w)/2,(dh-h)/2,w,h};
}
} // namespace vy::presentation

#pragma once
#include "atmosphere.hpp"
#include "quality.hpp"
namespace vy::background {
//121 Exact shared native App sky/sun/cloud commands; RGB+alpha sink, no GL/model owner.
struct Ink {RGB rgb;double alpha;};
inline Ink color(RGB c,double a=1){return {c,a};}
template<class Sink>struct Adapter {Sink&sink;void rect(double x,double y,double w,double h,Ink c){sink(x,y,w,h,c.rgb,c.alpha);}};
  template<class Sink> inline void sky(int vw,int vh,const atmosphere::Field&atmosphere,int currentStars,Sink sink,double cameraY,BiomeMix m,Daylight day) {
    Adapter<Sink> ink{sink};
    for (int y = 0; y < vh; y += 4) {
      double alt = std::max(0., vh / 2. - (y + 2));
      RGB base = skyAt(alt, m.a);
      if (m.t >= .02)
        base = colorMix(base, skyAt(alt, m.b), m.t);
      if (day.light < 1)
        base = colorMix(base, {10, 16, 48}, (1 - day.light) * .88);
      ink.rect(0, y, vw, 4, color(base));
    }
    atmosphere.starRects(vw, vh, cameraY, currentStars, day.stars,
                         [&](int x, int y, int w, int h, RGB c, double alpha) {
                           ink.rect(x, y, w, h, color(c, alpha));
                         });
  }

  template<class Sink> inline void sun(int vw,int vh,Sink sink,double cameraX,BiomeMix m,double hour,const Quality&q) {
    Adapter<Sink> ink{sink};
    double h = wrap(hour, 24.);
    bool day = h >= 5.5 && h <= 18.5;
    double t = day ? (h - 6) / 12 : (wrap(h + 12, 24.) - 6) / 12,
           arc = std::sin(clamp(t, 0., 1.) * 3.141592653589793);
    int x = jr(wrap(vw * (.10 + .80 * clamp(t, 0., 1.)) - cameraX * .015, double(vw))),
        y = jr(vh * .46 - arc * (vh * .30));
    if (arc < .02)
      return;
    int r = 7;
    auto disk = [&](int rr, RGB c, double alpha) {
      for (int dy = -rr; dy <= rr; dy++) {
        int hw = jr(std::sqrt(std::max(0, rr * rr - dy * dy)));
        if (hw > 0)
          ink.rect(x - hw, y + dy, hw * 2, 1, color(c, alpha));
      }
    };
    if (!day) {
      for (int dy = -r; dy <= r; dy++) {
        int hw = jr(std::sqrt(std::max(0, r * r - dy * dy)));
        if (hw > 0)
          ink.rect(x - hw, y + dy, hw * 2, 1,
                   color(dy < -r * .4   ? RGB{255, 255, 255}
                         : dy > r * .35 ? RGB{195, 204, 222}
                                        : RGB{238, 243, 255}));
      }
      ink.rect(x - 3, y - 2, 2, 2, color({185, 194, 214}));
      ink.rect(x + 1, y + 1, 3, 2, color({185, 194, 214}));
      ink.rect(x - 1, y + 3, 2, 1, color({185, 194, 214}));
      return;
    }
    RGB body = paletteMix(sunColors, m, 0), core = paletteMix(sunColors, m, 1),
        halo = paletteMix(sunColors, m, 2);
    if (q.sunHalo) {
      disk(r + 7, halo, .10);
      disk(r + 4, halo, .16);
    }
    for (int dy = -r; dy <= r; dy++) {
      int hw = jr(std::sqrt(std::max(0, r * r - dy * dy)));
      if (hw > 0)
        ink.rect(x - hw, y + dy, hw * 2, 1,
                 color(dy < -r * .45  ? core
                       : dy > r * .35 ? halo
                                      : body));
    }
    if (q.sunHalo) {
      auto co = color(halo);
      ink.rect(x - 1, y - r - 4, 2, 3, co);
      ink.rect(x - 1, y + r + 2, 2, 3, co);
      ink.rect(x - r - 4, y - 1, 3, 2, co);
      ink.rect(x + r + 2, y - 1, 3, 2, co);
    }
  }
  template<class Sink> inline void clouds(int vw,const atmosphere::Field&atmosphere,Sink sink,double cameraX,double time,BiomeMix m,const Quality&q) {
    Adapter<Sink> ink{sink};
    atmosphere.cloudRects(vw, cameraX, time, m, q.clouds, q.wind, 1,
                          [&](int x, int y, int w, int h, RGB c, double alpha) {
                            ink.rect(x, y, w, h, color(c, alpha));
                          });
  }

} // namespace vy::background

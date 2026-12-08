#pragma once
#include "eva_art.hpp"
namespace vy::tool {
using Point = eva::Point;
struct Frame {
  Raster image;
  Point tip;
  int degrees = 0, phase = 0;
};
inline Frame frame(int deg, int phase, int band = -1) {
  eva::Ink c(1);
  c.canvas = startup::Canvas(54, 52);
  c.x = 0;
  c.y = 0;
  double a = deg * eva::PI / 180, cs = std::cos(a), sn = std::sin(a);
  auto xy = [&](double x, double y) -> Point { return {24 + cs * x - sn * y, 26 + sn * x + cs * y}; };
  auto poly = [&](const char *col, std::initializer_list<Point> pts) {
    // Same integer scanline rasterizer as SpriteEVA.poly, after rotating vertices.
    std::vector<Point> q;
    double lo = 1e5, hi = -1e5;
    for (auto p : pts) {
      auto z = xy(p[0], p[1]);
      q.push_back(z);
      lo = std::min(lo, z[1]);
      hi = std::max(hi, z[1]);
    }
    for (int y = int(std::ceil(lo - .5)); y < hi - .5; ++y) {
      std::vector<double> xs;
      double sy = y + .5;
      for (size_t i = 0, j = q.size() - 1; i < q.size(); j = i++) {
        auto a = q[j], b = q[i];
        if ((a[1] > sy) != (b[1] > sy))
          xs.push_back(a[0] + ((sy - a[1]) * (b[0] - a[0])) / (b[1] - a[1]));
      }
      std::sort(xs.begin(), xs.end());
      for (size_t i = 0; i + 1 < xs.size(); i += 2) {
        int l = int(std::ceil(xs[i] - .5)), r = int(std::ceil(xs[i + 1] - .5));
        if (r > l)
          c.rect(l, y, r - l, 1, col);
      }
    }
  };
  auto line = [&](const char *col, Point u, Point v) {
    auto p = xy(u[0], u[1]), q = xy(v[0], v[1]);
    eva::line(c, p[0], p[1], q[0], q[1], col);
  };
  auto dot = [&](const char *col, double x, double y) {
    auto p = xy(x, y);
    eva::pixel(c, p[0], p[1], 1, 1, col);
  };
  constexpr const char *ink = "#23303c", *dark = "#374957", *steel = "#586e78", *mid = "#809295",
                       *shade = "#a7b2aa", *ivory = "#d6d6bc", *sun = "#f8eac4",
                       *orange = "#ce7546", *rust = "#925540", *warm = "#f0aa68", *mint = "#a5e6cf";
  poly(ink, {{-2, -2}, {3, -1}, {1, 3}, {-1, 6}, {-5, 5}, {-5, 3}});
  poly(steel, {{-2, 0}, {1, 0}, {-1, 4}, {-4, 4}});
  line(dark, {-3, 3}, {-1, 3});
  dot(shade, -4, 4);
  if(band<0){
  poly(ink,
       {{8, -4}, {12, -5}, {15, -4}, {17, -3}, {20.8, -2.1}, {20, -1}, {15, 0}, {12, 1}, {9, 1}});
  poly(mid, {{10, -3.7}, {14, -3.8}, {18.6, -2}, {15, -.7}, {10, .3}});
  line(shade, {12, -3}, {18, -2});
  line(sun, {18, -2}, {20, -2});
  for (int i = 0; i < 3; ++i) {
    double x = 12 + i * 2.15 + (phase % 2) * .65;
    if (x < 18) {
      line(dark, {x, -1}, {x + 1.05, -3});
      dot(shade, x + 1.5, -2.7);
    }
  }
  }else{
    poly(ink, {{7,-5},{12,-6},{14.7,-4},{14.7,.5},{12,1.5},{8,1.5}});
    poly(mid, {{9,-5},{12,-5},{13,-4},{13,0},{9,.4}});
    line(shade,{10,-4},{12,-4});line(dark,{13,-4},{13,-.8});dot(band==8?rust:"#ffd582",13,-2);
    for(int x:{0,4,8}){double h=band==8?4.3:band==5?2.6:1.25;
      poly(ink,{{x-1.,-4.5},{x-1.4,-6.2-h},{x+.4,-6.5-h},{x+1.8,-5}});
      line(band==8?warm:steel,{x-.6,-5.7-h},{x+.5,-5.4});}
  }
  poly(ink, {{-5.3, -4.3},
             {-3, -6.5},
             {4.1, -6.8},
             {8.5, -5.6},
             {11, -4.3},
             {11, 0},
             {8.5, 2.3},
             {2.7, 2.8},
             {-1.4, 1.3},
             {-4.5, 1},
             {-5.4, -1}});
  poly(steel, {{-4.2, -4},
               {-2.5, -5.5},
               {4, -5.8},
               {9.8, -4},
               {9.8, -.1},
               {8, 1.4},
               {2.5, 1.6},
               {-3.7, -.2}});
  poly(ivory, {{-4.4, -3.8},
               {-2.5, -5.6},
               {4, -5.9},
               {8, -4.7},
               {8.8, -2.8},
               {5, -1},
               {1, -.3},
               {-3.9, -.8}});
  line(sun, {-2.2, -5.2}, {3.5, -5.4});
  poly(orange, {{1, -5.6}, {3.3, -5.6}, {2.3, -.9}, {.2, -.35}});
  dot(warm, 1.8, -5.5);
  dot(rust, 1, -.8);
  poly(mid, {{5, -1}, {8.8, -3.1}, {9.5, -1}, {7.8, .9}, {4, .9}});
  line(dark, {9.1, -4}, {9.1, 0});
  line(mid, {10, -3.8}, {10, -1});
  line(dark, {-4, -2.2}, {-2, -2.2});
  dot(band<0?mint:band==8?rust:"#ffd582", -3.5, -2.5);
  dot(shade, 5.5, -3.8);
  dot(ink, 5.5, .4);
  auto tip = xy(band<0?20:14, -2);
  return {std::move(c.canvas.r), {tip[0], tip[1]}, deg, band<0?phase:100+band};
}
inline Raster quarry(bool near, double progress, int tx, int ty) {
  eva::Ink c(1);
  c.canvas = startup::Canvas(16, 16);
  c.x = c.y = 0;
  const char *tone = near ? "#d9ead3" : "#93a1ac";
  constexpr int corners[][4] = {{0, 0, 1, 1}, {15, 0, -1, 1}, {0, 15, 1, -1}, {15, 15, -1, -1}};
  for (auto &q : corners) {
    int a = q[0], b = q[1], k = q[2], j = q[3];
    eva::line(c, a, b + j, a + k * 3, b + j, "#465952");
    eva::line(c, a + k, b, a + k, b + j * 3, "#465952");
    eva::line(c, a, b, a + k * 3, b, tone);
    eva::line(c, a, b, a, b + j * 3, tone);
  }
  if (near && progress > .08) {
    int flip = ((tx ^ ty) & 1) ? -1 : 1;
    constexpr int segs[][4] = {{0, 8, 2, 7},     {2, 7, 1, 5}, {1, 5, 4, 3}, {0, 8, -2, 11},
                               {-2, 11, -5, 12}, {1, 7, 5, 9}, {5, 9, 6, 11}};
    for (int i = 0; i < std::min(7, int(std::ceil(progress * 7))); ++i) {
      auto &q = segs[i];
      eva::line(c, 7 + q[0] * flip, q[1], 7 + q[2] * flip, q[3], "#354345");
      if (i == 1 || i == 3)
        eva::pixel(c, 7 + q[2] * flip + 1, q[3], 1, 1, "#c4b691");
    }
  }
  return std::move(c.canvas.r);
}
inline int degrees(double swing) {
  return jr((-.62 + jr(5 * clamp(swing, 0., 1.)) * 1.22 / 5) * 180 / eva::PI);
}
inline const Frame &get(double swing, double time) {
  // Finite six mining angles x four rotor phases; independent of facing and long clocks.
  static std::map<std::pair<int, int>, Frame> cache;
  int d = degrees(swing), p = swing > .05 ? int(std::fmod(std::floor(time * 14), 4) + 4) % 4 : 0;
  auto key = std::make_pair(d, p);
  auto it = cache.find(key);
  if (it == cache.end())
    it = cache.emplace(key, frame(d, p)).first;
  return it->second;
}
inline const Frame &weapon(double angle,double heat){
  static std::map<std::pair<int,int>,Frame> cache;
  int d=2*jr(clamp(angle*180/eva::PI,-90.,90.)/2),b=heat>=8?8:heat>=5?5:0;
  auto key=std::make_pair(d,b);auto it=cache.find(key);if(it==cache.end())it=cache.emplace(key,frame(d,0,b)).first;return it->second;
}
inline Point tip(const Frame &f, Point grip, int facing) {
  return {jr(grip[0]) + facing * (f.tip[0] - 24), jr(grip[1]) + f.tip[1] - 26};
}
} // namespace vy::tool

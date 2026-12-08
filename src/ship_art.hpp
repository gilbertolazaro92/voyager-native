#pragma once
#include "ship_body_data.hpp"
#include "ship_surface.hpp"
#include "startup_canvas.hpp"
#include <zlib.h>
namespace vy::ship {
struct Colors {
  const char *ink = "#202735", *deep = "#2c3949", *dark = "#405363", *steel = "#637985",
             *mid = "#8e9e9f", *ivory = "#dcdac5", *sun = "#f9ecd0", *copper = "#cb7047",
             *flame = "#f5a467", *amber = "#ffd592";
};
inline constexpr Colors K{};
struct Ink {
  startup::Canvas canvas;
  double x, y, scale;
  Ink(int w, int h, double x, double y, double scale = 1)
      : canvas(w, h), x(x), y(y), scale(scale) {}
  void rect(double dx, double dy, double w, double h, const char *c) {
    canvas.rect(x + dx * scale, y + dy * scale, w * scale, h * scale, startup::rgb(c));
  }
};
inline void R(Ink &c, double x, double y, double w, double h, const char *col) {
  c.rect(jr(x), jr(y), w, h, col);
}
inline void L(Ink &c, double ax, double ay, double bx, double by, const char *col, int n = 1) {
  int x = jr(ax), y = jr(ay), xx = jr(bx), yy = jr(by), dx = std::abs(xx - x), sx = x < xx ? 1 : -1,
      dy = -std::abs(yy - y), sy = y < yy ? 1 : -1, err = dx + dy;
  for (;;) {
    c.rect(x, y, n, n, col);
    if (x == xx && y == yy)
      break;
    int e = 2 * err;
    if (e >= dy) {
      err += dy;
      x += sx;
    }
    if (e <= dx) {
      err += dx;
      y += sy;
    }
  }
}
inline void P(Ink &c, std::initializer_list<Point> pts, const char *col) {
  double lo = INFINITY, hi = -INFINITY;
  for (auto &p : pts) {
    lo = std::min(lo, p[1]);
    hi = std::max(hi, p[1]);
  }
  std::vector<double> xs;
  xs.reserve(pts.size());
  for (int y = int(std::ceil(lo - .5)); y < hi - .5; y++) {
    xs.clear();
    auto v = pts.begin();
    for (size_t i = 0, j = pts.size() - 1; i < pts.size(); j = i++) {
      auto a = v[j], b = v[i];
      if ((a[1] > y + .5) != (b[1] > y + .5))
        xs.push_back(a[0] + ((y + .5 - a[1]) * (b[0] - a[0])) / (b[1] - a[1]));
    }
    std::sort(xs.begin(), xs.end());
    for (size_t i = 0; i + 1 < xs.size(); i += 2) {
      int l = int(std::ceil(xs[i] - .5)), r = int(std::ceil(xs[i + 1] - .5));
      if (r > l)
        c.rect(l, y, r - l, 1, col);
    }
  }
}
inline void O(Ink &c, double x, double y, double rx, double ry, const char *col) {
  for (int k = -int(std::floor(ry)); k <= ry; k++) {
    int s = jr(rx * std::sqrt(std::max(0., 1 - k * k / (ry * ry))));
    c.rect(jr(x) - s, jr(y) + k, 2 * s + 1, 1, col);
  }
}
inline void joint(Ink &c, double x, double y, int r) {
  O(c, x, y, r, r, K.ink);
  O(c, x, y, r - 1, std::max(1, r - 1), K.mid);
  R(c, x - 1, y - 1, 2, 1, K.sun);
  R(c, x, y, 1, 1, K.deep);
}
inline void bar(Ink &c, Point a, Point b, double w, const char *col) {
  double dx = b[0] - a[0], dy = b[1] - a[1], len = std::hypot(dx, dy);
  if (!len)
    len = 1;
  double nx = -dy * w / len, ny = dx * w / len;
  P(c,
    {{a[0] + nx, a[1] + ny},
     {b[0] + nx, b[1] + ny},
     {b[0] - nx, b[1] - ny},
     {a[0] - nx, a[1] - ny}},
    col);
}
// Fixed ground branch of original leg: gear1/compression0, no diagnostic rig.
inline void leg(Ink &c, int side, bool far, double extra) {
  double rev = side < 0 ? -1 : 1, base = (side < 0 ? -23 : 59) + (far ? 6 : 0), z = far ? -4 : 0;
  Point hip{base, (side < 0 ? -23. : -29.) + z}, knee{base + rev * 10, -14 + z + extra * .3},
      foot{base + rev * 25, -1 + z + extra};
  Point anchor{base - rev * 11, -27 + z},
      piston{mix(knee[0], foot[0], .45), mix(knee[1], foot[1], .45)};
  bar(c, anchor, piston, 2.1, K.ink);
  bar(c, anchor, piston, 1, far ? K.steel : K.sun);
  bar(c, hip, knee, 3.7, K.ink);
  bar(c, hip, knee, 2.3, far ? K.steel : K.mid);
  bar(c, knee, foot, 2.8, K.dark);
  bar(c, knee, foot, 1.45, far ? K.mid : K.ivory);
  bar(c, knee, {mix(knee[0], foot[0], .52), mix(knee[1], foot[1], .52)}, 2.1,
      far ? K.steel : K.copper);
  joint(c, hip[0], hip[1], 3);
  joint(c, knee[0], knee[1], 2);
  double x = foot[0], y = foot[1];
  P(c,
    {{x - 9, y - 1},
     {x - 3, y - 3},
     {x + 3, y - 3},
     {x + 10, y - 1},
     {x + 9, y + 1},
     {x - 9, y + 1}},
    K.ink);
  L(c, x - 6, y - 1, x + 6, y - 1, far ? K.mid : K.sun);
  R(c, x - 2, y - 3, 4, 2, K.steel);
}
// Original ramp at fully deployed r1: k1, exact terrain deck, no folded animation yet.
inline void ramp(Ink &c, const Deck &pts) {
  for (size_t i = 1; i < pts.size(); i++) {
    auto p = pts[i - 1], q = pts[i];
    P(c, {p, q, {q[0] - 1, q[1] + 3}, {p[0] - 1, p[1] + 4}}, K.ink);
    bar(c, p, q, 1.6, K.mid);
    L(c, p[0], p[1] - 1, q[0], q[1] - 1, K.sun);
    int steps = std::max(1, jr(std::hypot(q[0] - p[0], q[1] - p[1]) / 5));
    for (int j = 1; j < steps; j++) {
      double v = j / double(steps);
      R(c, mix(p[0], q[0], v), mix(p[1], q[1], v), 3, 1, j % 3 == 0 ? K.flame : K.dark);
    }
  }
  auto p0 = Point{-38, -24}, p1 = pts[6];
  joint(c, p1[0], p1[1], 2);
  double ht = 9;
  for (auto q : {p0, p1})
    L(c, q[0] + 3, q[1] - 2, q[0] + 3, q[1] - ht - 1, K.steel);
  L(c, p0[0] + 3, p0[1] - ht - 1, p1[0] + 3, p1[1] - ht - 1, K.flame);
  L(c, p0[0] + 3, p0[1] - ht - 2, p1[0] + 3, p1[1] - ht - 2, K.amber);
}
// Fully parameterized original ramp for access diagnostics; normal game still renders deployed.
inline std::vector<Point> rampPoints(double r, const Deck *deck) {
  double a = mix(-1.49, .396, smooth(r / .82)), b = mix(1.55, .396, smooth((r - .18) / .82));
  Point p0{-38, -24}, p1{p0[0] - std::cos(a) * 30, p0[1] + std::sin(a) * 30},
      p2{p1[0] - std::cos(b) * 32, p1[1] + std::sin(b) * 32};
  double k = smooth((r - .58) / .42);
  std::vector<Point> pts;
  if (deck && k > 0) {
    for (size_t i = 0; i < deck->size(); i++) {
      double t = i / double(deck->size() - 1) * 2;
      auto base = t <= 1 ? p0 : p1, tip = t <= 1 ? p1 : p2;
      double u = t <= 1 ? t : t - 1;
      pts.push_back({mix(mix(base[0], tip[0], u), (*deck)[i][0], k),
                     mix(mix(base[1], tip[1], u), (*deck)[i][1], k)});
    }
  } else
    pts = {p0, p1, p2};
  return pts;
}
inline void articulatedRamp(Ink &c, double r, const Deck *deck) {
  if (r < .015)
    return;
  auto pts = rampPoints(r, deck);
  for (size_t i = 1; i < pts.size(); i++) {
    auto p = pts[i - 1], q = pts[i];
    P(c, {p, q, {q[0] - 1, q[1] + 3}, {p[0] - 1, p[1] + 4}}, K.ink);
    bar(c, p, q, 1.6, K.mid);
    L(c, p[0], p[1] - 1, q[0], q[1] - 1, K.sun);
    int steps = std::max(1, jr(std::hypot(q[0] - p[0], q[1] - p[1]) / 5));
    for (int j = 1; j < steps; j++) {
      double v = j / double(steps);
      R(c, mix(p[0], q[0], v), mix(p[1], q[1], v), 3, 1, j % 3 == 0 ? K.flame : K.dark);
    }
  }
  Point p0{-38, -24}, p1 = pts[pts.size() / 2];
  joint(c, p1[0], p1[1], 2);
  if (r > .52) {
    double ht = 9 * smooth((r - .52) / .48);
    for (auto q : {p0, p1})
      L(c, q[0] + 3, q[1] - 2, q[0] + 3, q[1] - ht - 1, K.steel);
    L(c, p0[0] + 3, p0[1] - ht - 1, p1[0] + 3, p1[1] - ht - 1, K.flame);
    L(c, p0[0] + 3, p0[1] - ht - 2, p1[0] + 3, p1[1] - ht - 2, K.amber);
  }
}
inline const Raster &body(bool blink) {
  static const auto images = []() {
    std::array<Raster, 2> v{{Raster(258, 177), Raster(258, 177)}};
    for (int i = 0; i < 2; i++) {
      uLongf n = v[i].data.size();
      const auto *data = i ? data::body1 : data::body0;
      size_t size = i ? sizeof(data::body1) : sizeof(data::body0);
      if (uncompress(v[i].data.data(), &n, data, size) != Z_OK || n != v[i].data.size())
        throw std::runtime_error("Invalid compiled Alondra hull");
    }
    return v;
  }();
  return images[blink];
}
inline Raster render(const GroundPose &p, bool blink, int w = 320, int h = 640, double x = 140,
                     double y = 120, double scale = 1, bool showRamp = true,
                     const Raster *bodyFrame = nullptr, double rampPosition = 1) {
  Ink frame(258, 177, 126, 119);
  leg(frame, -1, true, p.legL);
  leg(frame, 1, true, p.legR);
  frame.canvas.image(bodyFrame ? *bodyFrame : body(blink), 0, 0);
  Ink c(w, h, x, y, scale);
  // Original drawImage(frame,-126,-119), nearest; body buffer clips rear legs, not front
  // supports/ramp.
  for (int yy = 0; yy < h; yy++)
    for (int xx = 0; xx < w; xx++) {
      double sx = (xx + .5 - x) / scale + 126, sy = (yy + .5 - y) / scale + 119;
      if (sx < 0 || sy < 0 || sx >= 258 || sy >= 177)
        continue;
      int ix = std::max(0, int(std::floor(sx - 1e-10))),
          iy = std::max(0, int(std::floor(sy - 1e-10)));
      auto k = (iy * 258 + ix) * 4;
      RGB col{frame.canvas.r.data[k], frame.canvas.r.data[k + 1], frame.canvas.r.data[k + 2]};
      c.canvas.pixel(xx, yy, col, frame.canvas.r.data[k + 3] / 255.);
    }
  for (auto a : {std::array<double, 3>{-48, p.legL, p.anchorL},
                 std::array<double, 3>{84, p.legR, p.anchorR}}) {
    auto cx = a[0], extra = a[1], cable = a[2];
    if (cable > 1) {
      double low = extra + cable;
      R(c, cx, extra, 1, std::ceil(cable), K.steel);
      R(c, cx - 2, extra, 5, 2, K.dark);
      R(c, cx - 4, low - 2, 9, 2, K.ink);
      R(c, cx - 2, low - 3, 5, 2, K.copper);
    }
  }
  leg(c, -1, false, p.legL);
  leg(c, 1, false, p.legR);
  if (showRamp) {
    if (bodyFrame)
      articulatedRamp(c, rampPosition, &p.deck);
    else
      ramp(c, p.deck);
  }
  return std::move(c.canvas.r);
}
} // namespace vy::ship

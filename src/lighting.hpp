#pragma once
#include "core.hpp"
#include "scenery.hpp"
#include <array>
#include <limits>
namespace vy::lighting {
using Point = std::array<double, 2>;
constexpr double PI = 3.141592653589793, REACH = 154, TILT = .11, SPREAD = .54, FLOOD = 80;
enum class Area { None, Cave, SurfaceNight };
inline bool nightSurface(double hour) {
  return std::isfinite(hour) && cycle(hour).light < .45;
}
inline Area area(const World &w, const std::vector<float> &crust, const Actor &a, bool free,
                 double hour) {
  if (!free || w.cols <= 0 || w.rows <= 0 || crust.size() != size_t(w.cols))
    return Area::None;
  double chest = a.y - a.h * .55;
  int col = wrapi(int(std::floor(a.x / TILE)), w.cols);
  if (w.at(int(std::floor(a.x / TILE)), int(std::floor(chest / TILE))))
    return Area::None;
  if (chest >= crust[col] + 2)
    return Area::Cave;
  return nightSurface(hour) ? Area::SurfaceNight : Area::None;
}
// Original exact grid traversal, including both side neighbours at a shared corner.
inline double wallRange(const World *p, double x, double y, double dx, double dy, double limit) {
  if (!p)
    return limit;
  int i = int(std::floor(x / TILE)), j = int(std::floor(y / TILE));
  if (p->at(i, j))
    return 0;
  int sx = (dx > 0) - (dx < 0), sy = (dy > 0) - (dy < 0);
  double inf = std::numeric_limits<double>::infinity();
  double stepX = sx ? TILE / std::abs(dx) : inf, stepY = sy ? TILE / std::abs(dy) : inf;
  double a = sx ? ((i + (sx > 0 ? 1 : 0)) * TILE - x) / dx : inf,
         b = sy ? ((j + (sy > 0 ? 1 : 0)) * TILE - y) / dy : inf;
  while (std::min(a, b) < limit) {
    double t = std::min(a, b);
    if (std::abs(a - b) < 1e-8) {
      if (p->at(i + sx, j) || p->at(i, j + sy))
        return std::max(0., t);
      i += sx;
      j += sy;
      a += stepX;
      b += stepY;
    } else if (a < b) {
      i += sx;
      a += stepX;
    } else {
      j += sy;
      b += stepY;
    }
    if (p->at(i, j))
      return std::max(0., t);
  }
  return limit;
}
inline double penumbra(double d, double angle) {
  double u = d / REACH, v = std::abs(angle - TILT) / SPREAD;
  if (u >= 1 || v >= 1)
    return 0;
  double a = 1 - v * v, f = 1 - u * u;
  return a * a * (.58 + .42 * a) * (f * f * (.8 + .2 * f));
}
inline double catchesLight(const World *p, Point o, int dir, double x, double y) {
  double dx = x - o[0], dy = y - o[1], d = std::hypot(dx, dy),
         k = penumbra(d, std::atan2(dy, dir * dx));
  return d >= 2 && k > 0 && wallRange(p, o[0], o[1], dx / d, dy / d, d) >= d - .005 ? k : 0;
}
struct Aperture {
  std::vector<double> angles;
  std::vector<Point> points;
  Aperture() {
    angles.reserve(2048);
    points.reserve(2048);
  }
  void build(const World *p, Point o, int dir, double lo, double hi, double r, double skin = .85) {
    angles.clear();
    points.clear();
    bool full = hi - lo > 6.28;
    int steps = full ? 40 : 28;
    for (int i = 0; i <= steps; ++i)
      angles.push_back(lo + (hi - lo) * i / steps);
    if (p)
      for (int j = int(std::ceil((o[1] - r) / TILE)); j <= (o[1] + r) / TILE; ++j)
        for (int i = int(std::ceil((o[0] - r) / TILE)); i <= (o[0] + r) / TILE; ++i) {
          double dx = (i * TILE - o[0]) * dir, dy = j * TILE - o[1];
          if (dx * dx + dy * dy >= r * r)
            continue;
          double a = std::atan2(dy, dx);
          if (full && a < lo)
            a += 2 * PI;
          if (a <= lo || a >= hi)
            continue;
          bool k = p->at(i, j) != 0;
          if (k == (p->at(i - 1, j) != 0) && k == (p->at(i, j - 1) != 0) &&
              k == (p->at(i - 1, j - 1) != 0))
            continue;
          angles.push_back(std::max(lo, a - .0001));
          angles.push_back(a);
          angles.push_back(std::min(hi, a + .0001));
        }
    std::sort(angles.begin(), angles.end());
    for (double a : angles) {
      double dx = std::cos(a) * dir, dy = std::sin(a), d = wallRange(p, o[0], o[1], dx, dy, r),
             q = d == 0 ? 0 : std::min(r, d + skin);
      points.push_back({o[0] + dx * q, o[1] + dy * q});
    }
  }
};
inline double floodInk(double dx, double dy) {
  double d = std::hypot(dx, dy);
  if (d >= FLOOD)
    return 0;
  double a = std::atan2(dy, dx);
  constexpr double lo = -.24, hi = 2.38, ax = .97;
  if (a < lo || a > hi)
    return 0;
  double b = clamp((a < ax ? (a - lo) / (ax - lo) : (hi - a) / (hi - ax)) * 2.45, 0., 1.),
         edge = clamp((1 - d / FLOOD) * 3.2, 0., 1.);
  return b * b * (3 - 2 * b) * edge * edge * (3 - 2 * edge) * (1 - .47 * d / FLOOD);
}
struct Mount {
  int dir;
  Point pin, joint, eye;
};
inline Mount lampMount(double x, double y, int dir, double travel, double compression = 0,
                       double tilt = 0, double engine = 0, double clock = 0) {
  double f = clamp(travel, 0., 1.), u = f * f * (3 - 2 * f), ca = std::cos(tilt),
         sa = std::sin(tilt);
  double body = std::floor(compression * 4 + .5) +
                (engine > .74 ? std::floor(.57 * std::sin(clock * 29) + .5) : 0),
         ax = dir > 0 ? 99 : -99, ay = dir > 0 ? -41 : -49;
  auto pt = [&](double a, double b) -> Point {
    b += body + 53;
    return {x + (a * ca - b * sa) * MODEL_SCALE, y + (-53 + a * sa + b * ca) * MODEL_SCALE};
  };
  return {dir, pt(ax, ay), pt(ax + dir * (2 + 5 * u), ay + 1 + 3 * u),
          pt(ax + dir * (3 + 10 * u), ay + 1 + 8 * u)};
}
struct Rig {
  bool initialized = false, want = false, quiet = true;
  double travel = 0;
  void reset(bool target) {
    initialized = true;
    want = target;
    travel = target ? 1 : 0;
    quiet = true;
  }
  template <class Sound>
  void step(bool target, double dt, bool live, double dx, double dy, bool free, Sound &sound,
            bool reduce = false) {
    if (!initialized) {
      reset(target);
      quiet = !live;
      return;
    }
    if (!live) {
      quiet = true;
      return;
    }
    if (want != target) {
      want = target;
      double dist = free ? std::hypot(dx, dy) : 0;
      if (!quiet && dist < 330)
        sound.play(want ? "lampDeploy" : "lampFold", .49 * (1 - dist / 330),
                   clamp(free ? dx / 200 : 0., -.8, .8));
    }
    quiet = false;
    travel =
        reduce ? (want ? 1 : 0) : clamp(travel + (want ? 1 : -1) * std::max(0., dt) * 2.6, 0., 1.);
  }
};
// Original small fixed lens/flood masks. No full-screen lightmap or per-frame pixel loop.
inline Raster lensMask() {
  Raster r(154, 308);
  for (int y = 0; y < 308; ++y)
    for (int x = 0; x < 154; ++x) {
      double X = x + .5, Y = y - 154 + .5, d = std::hypot(X, Y), k = penumbra(d, std::atan2(Y, X));
      if (!k)
        continue;
      double t = d / REACH;
      auto i = (size_t(y) * 154 + x) * 4;
      r.data[i] = uint8_t(jr(255 - 27 * t));
      r.data[i + 1] = uint8_t(jr(218 - 52 * t));
      r.data[i + 2] = uint8_t(jr(152 - 48 * t));
      r.data[i + 3] = uint8_t(std::floor(158 * k + .5));
    }
  return r;
}
inline Raster floodMask() {
  Raster r(160, 160);
  for (int y = 0; y < 160; ++y)
    for (int x = 0; x < 160; ++x) {
      double u = floodInk(x + .5 - 80, y + .5 - 80);
      if (!u)
        continue;
      auto i = (size_t(y) * 160 + x) * 4;
      r.data[i] = 249;
      r.data[i + 1] = uint8_t(183 + std::floor(38 * u + .5));
      r.data[i + 2] = uint8_t(111 + std::floor(65 * u + .5));
      r.data[i + 3] = uint8_t(std::floor(157 * u + .5));
    }
  return r;
}
inline Raster bootMask() {
  Raster r(62, 62); // native rasterization of original three-stop radial gradient
  for (int y = 0; y < 62; ++y)
    for (int x = 0; x < 62; ++x) {
      double u = std::hypot(x + .5 - 31, y + .5 - 31) / 31;
      if (u >= 1)
        continue;
      double t = u < .44 ? u / .44 : (u - .44) / .56;
      std::array<double, 4> a = u < .44 ? std::array<double, 4>{255, 215, 142, .37}
                                        : std::array<double, 4>{242, 179, 99, .19},
                            b = u < .44 ? std::array<double, 4>{242, 179, 99, .19}
                                        : std::array<double, 4>{179, 126, 76, 0};
      auto i = (size_t(y) * 62 + x) * 4;
      for (int c = 0; c < 3; ++c)
        r.data[i + c] = uint8_t(std::floor(a[c] + (b[c] - a[c]) * t + .5));
      r.data[i + 3] = uint8_t(std::floor((a[3] + (b[3] - a[3]) * t) * 255 + .5));
    }
  return r;
}
struct Button {
  int x = 139, y = 52, w = 40, h = 23;
  bool contains(double a, double b) const {
    return a >= x && a < x + w && b >= y && b < y + h;
  }
};
template <class Rect, class Text>
inline void button(Button r, bool on, bool hot, Rect rect, Text text) {
  auto block = [&](double x, double y, double w, double h, const char *c) {
    rect(jr(x), jr(y), jr(w), jr(h), c);
  };
  auto cut = [&](int x, int y, int w, int h, const char *c) {
    block(x + 2, y, w - 4, h, c);
    block(x, y + 2, 2, h - 4, c);
    block(x + w - 2, y + 2, 2, h - 4, c);
    block(x + 1, y + 1, 1, h - 2, c);
    block(x + w - 2, y + 1, 1, h - 2, c);
  };
  cut(r.x, r.y, r.w, r.h, "#122128");
  cut(r.x + 1, r.y + 1, r.w - 2, r.h - 2, on ? "#493e2d" : hot ? "#33484e" : "#293c43");
  block(r.x + 3, r.y + 1, r.w - 6, 1, on ? "#efc981" : "#95a39a");
  block(r.x + 3, r.y + r.h - 2, r.w - 6, 1, "#15272e");
  int x = r.x + 4, y = r.y + 5;
  block(x, y + 5, 4, 3, "#5c706e");
  block(x + 2, y + 3, 8, 7, "#192b2e");
  block(x + 3, y + 3, 5, 2, "#d6d6bc");
  block(x + 3, y + 5, 3, 3, "#586e78");
  block(x + 7, y + 2, 4, 9, on ? "#f0aa68" : "#95a39a");
  block(x + 9, y + 3, 2, 7, on ? "#fff0b8" : "#40544e");
  if (on) {
    block(x + 12, y + 2, 2, 2, "#f0aa68");
    block(x + 14, y + 1, 2, 1, "#f8eac4");
    block(x + 13, y + 6, 4, 1, "#f8eac4");
    block(x + 12, y + 9, 2, 2, "#f0aa68");
    block(x + 14, y + 11, 2, 1, "#f8eac4");
  } else
    block(x + 12, y + 6, 3, 1, "#95a39a");
  text("T", r.x + r.w - 4, r.y + 7, on ? "#f8eac4" : "#f7ecd1");
  block(r.x + 4, r.y + r.h - 5, r.w - 8, 2, "#15272e");
  block(r.x + 4, r.y + r.h - 5, on ? r.w - 8 : 3, 2, on ? "#ffd891" : "#95a39a");
}
} // namespace vy::lighting

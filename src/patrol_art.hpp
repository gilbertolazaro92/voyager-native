#pragma once
#include "combat_art.hpp"
namespace vy::combat {
// Original wheel_art primitives, integer procedural raster. No textures/FBO/shader.
inline startup::Canvas wheelImage(const Robot &a, double ux, double uy) {
  eva::Ink c(a.facing);
  c.canvas = startup::Canvas(64, 64);
  c.x = c.y = 32;
  const char *ink = "#15212a", *dark = "#293b43", *steel = "#677575", *rim = "#a5aca0",
             *ivory = "#e4d8b9", *sun = "#fff1bf", *rust = "#834734", *orange = "#e18c52";
  auto O = [&](double x, double y, double rx, double ry, const char *k) {
    eva::oval(c, x, y, rx, ry, k);
  };
  auto L = [&](double x, double y, double xx, double yy, const char *k, int n = 1) {
    eva::line(c, x, y, xx, yy, k, n);
  };
  auto R = [&](double x, double y, double w, double h, const char *k) {
    eva::pixel(c, x, y, w, h, k);
  };
  auto P = [&](std::initializer_list<eva::Point> pts, const char *k) { eva::poly(c, pts, k); };
  O(0, 8, 10, 9, ink);
  O(0, 8, 8, 7, steel);
  O(0, 8, 6, 6, dark);
  for (int k = 0; k < 8; k++) {
    double q = k * PI / 4 + a.spin * a.facing, cs = std::cos(q), sn = std::sin(q);
    L(6 * cs, 8 + 5 * sn, 8 * cs, 8 + 7 * sn, k % 3 ? rim : orange);
  }
  O(0, 8, 3, 3, rust);
  O(0, 8, 2, 1.5, sun);
  P({{-9, -4}, {-5, -6}, {2, 7}, {1, 10}, {-2, 10}, {-6, 3}}, ink);
  L(-7, -4, 0, 7, orange, 3);
  L(-7, -4, -2, 4, ivory);
  P({{-14, -12}, {-10, -17}, {4, -17}, {10, -13}, {11, -6}, {7, -2}, {-8, -2}, {-14, -6}}, ink);
  P({{-12, -11}, {-8, -15}, {3, -15}, {7, -12}, {6, -8}, {-8, -6}, {-12, -7}}, ivory);
  P({{-8, -14}, {-4, -15}, {0, -8}, {-4, -7}}, orange);
  R(-12, -7, 18, 3, steel);
  R(-15, -12, 4, 4, rust);
  R(-14, -13, 3, 2, orange);
  for (int j : {-9, -6, -3})
    R(j, -5, 2, 1, ink);
  O(4, -10, 5, 5, ink);
  O(4, -10, 3, 3, steel);
  O(4, -10, 1.5, 1.5, sun);
  R(-7, -20, 2, 4, steel);
  R(-8, -21, 4, 2, a.state == 1 ? sun : "#d678b2");
  // The optic is drawn after restoring the reflection, just as in the original.
  c.dir = 1;
  double px = 4 * a.facing, py = -10, tx = px + 14 * ux, ty = py + 14 * uy;
  L(px, py, tx, ty, ink, 6);
  L(px, py - 1, tx, ty - 1, rim, 3);
  for (int i = 6; i <= 10; i += 3)
    L(px + i * ux - uy, py + i * uy + ux, px + i * ux + 2 * uy, py + i * uy - 2 * ux, dark);
  O(tx, ty, 2, 2, ink);
  R(tx, ty, 2, 1, a.state == 1 ? sun : "#fb6868");
  if (a.blink > 0) {
    R(-9, -24, 18, 2, dark);
    R(-9, -24, std::ceil(18 * a.hp / 30.), 1, sun);
  }
  return std::move(c.canvas);
}
template <class Rect>
void drawPatrol(const Field &f, const World &w, double cx, double cy, double vw, double vh,
                Rect rect) {
  if (!f.enabled || !f.patrolEnabled)
    return;
  auto r = [&](double x, double y, double ww, double hh, const char *c) {
    rect(jr(x), jr(y), ww, hh, startup::rgb(c), 1.);
  };
  auto line = [&](double x, double y, double xx, double yy, const char *col, int n = 1) {
    int ax = jr(x), ay = jr(y), bx = jr(xx), by = jr(yy), dx = std::abs(bx - ax),
        sx = ax < bx ? 1 : -1, dy = -std::abs(by - ay), sy = ay < by ? 1 : -1, err = dx + dy;
    for (;;) {
      r(ax, ay, n, n, col);
      if (ax == bx && ay == by)
        break;
      int e = err * 2;
      if (e >= dy) {
        err += dy;
        ax += sx;
      }
      if (e <= dx) {
        err += dx;
        ay += sy;
      }
    }
  };
  for (const auto &unit : f.robots) {
    if (!unit.hp)
      continue;
    Robot a = unit;
    double x = jr(wrapDelta(cx, a.x, w.width())), y = jr(a.y - cy),
           margin = a.wheel && (a.state == 1 || a.beam > 0) ? 235 : 40;
    if (x < -margin || x > vw + margin || y < -margin || y > vh + margin)
      continue;
    if (!a.wheel) {
      rgba(probeRGBA.data() + a.state * 43 * 35 * 4, 43, 35, x + 18 * a.facing, y - 17, -a.facing,
           rect);
      if (a.state == 1) {
        r(x - 3, y - 27, 7, 10, "#1b2732");
        r(x, y - 26, 2, 5, "#ffaf60");
        r(x, y - 19, 2, 1, "#ffeeae");
      }
      if (a.blink) {
        r(x - 8, y - 19, 16, 2, "#1b2732");
        r(x - 8, y - 19, std::ceil(16 * a.hp / 30.), 1, "#ffe3a9");
      }
      continue;
    }
    if (a.state == 1)
      a.updateAim(w);
    bool signedAim = a.state == 1 || a.beam > 0;
    double ux = signedAim ? a.ux : a.facing, uy = signedAim ? a.uy : 0, ox = x + 4 * a.facing,
           oy = y - 10;
    if (a.state == 1) {
      double time = 1 - a.wind;
      for (int n = 17; n < a.line; n += 10) {
        double d = std::min(4., a.line - n);
        line(ox + n * ux, oy + n * uy, ox + (n + d) * ux, oy + (n + d) * uy,
             time > .65 ? "#ffc779" : "#c59471");
      }
      r(x - 10, y - 31, 20, 4, "#19272d");
      r(x - 9, y - 30, std::max(1., std::ceil(18 * time)), 2, "#ffbd72");
    }
    if (a.beam > 0) {
      line(ox, oy, ox + ux * a.line, oy + uy * a.line, "#b24d66", 5);
      line(ox, oy, ox + ux * a.line, oy + uy * a.line, "#ffe4ab", 2);
    }
    auto image = wheelImage(a, ux, uy);
    rgba(image.r.data.data(), 64, 64, x - 32, y - 32, 1, rect);
  }
}
} // namespace vy::combat

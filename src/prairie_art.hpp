#pragma once
#include "prairie.hpp"
// Original tripod() from prairie_art.js1.6.7. Integer polygon spans and Bresenham lines
// are sent straight to a caller's rect batch; no per-frame sprite raster or GL upload.
namespace vy::prairie {
using Point = std::array<double, 2>;
struct Palette {
  const char *ink = "#333f3b", *leg = "#685b49", *bark = "#936d4e", *coat = "#be8b58",
             *sun = "#dea971", *cream = "#f0d9a1", *belly = "#d7ba83", *sage = "#79957a",
             *leaf = "#a2b497", *shade = "#4b665e", *eye = "#293a38";
};
inline constexpr Palette C{};
template <class Emit> struct Pen {
  Emit emit;
  double x, y, k;
  int dir;
  void rect(double u, double v, double w, double h, const char *c) {
    double xx = x + dir * u, ww = dir * w;
    if (ww < 0) {
      xx += ww;
      ww = -ww;
    }
    emit(xx, y + v, ww, h, c);
  }
  void poly(std::initializer_list<Point> input, const char *c, double dy = 0) {
    polygon(input.begin(), input.size(), c, dy);
  }
  void polygon(const Point *input, size_t size, const char *c, double dy = 0) {
    std::array<Point, 32> pts{};
    if (size > pts.size() || size < 3)
      throw std::runtime_error("Invalid prairie polygon");
    double lo = 1e5, hi = -1e5;
    size_t n = 0;
    for (size_t i = 0; i < size; ++i) {
      const auto &p = input[i];
      Point q{double(jr(p[0] * k)), double(jr((p[1] + dy) * k))};
      pts[n++] = q;
      lo = std::min(lo, q[1]);
      hi = std::max(hi, q[1]);
    }
    std::array<double, 32> xs{};
    for (int yy = int(std::ceil(lo - .5)); yy < hi - .5; ++yy) {
      size_t count = 0;
      double sy = yy + .5;
      for (size_t i = 0, j = size - 1; i < size; j = i++) {
        auto a = pts[j], b = pts[i];
        if ((a[1] > sy) != (b[1] > sy))
          xs[count++] = a[0] + ((sy - a[1]) * (b[0] - a[0])) / (b[1] - a[1]);
      }
      std::sort(xs.begin(), xs.begin() + count);
      for (size_t i = 0; i + 1 < count; i += 2) {
        int l = int(std::ceil(xs[i] - .5)), r = int(std::ceil(xs[i + 1] - .5));
        if (r > l)
          rect(l, yy, r - l, 1, c);
      }
    }
  }
  void line(double x0, double y0, double x1, double y1, const char *c, double b = 1) {
    int ax = jr(x0 * k), ay = jr(y0 * k), bx = jr(x1 * k), by = jr(y1 * k), dx = std::abs(bx - ax),
        sx = ax < bx ? 1 : -1, dy = -std::abs(by - ay), sy = ay < by ? 1 : -1, err = dx + dy,
        n = std::max(1, jr(b * k));
    for (;;) {
      rect(ax, ay, n, n, c);
      if (ax == bx && ay == by)
        break;
      int e = 2 * err;
      if (e >= dy) {
        err += dy;
        ax += sx;
      }
      if (e <= dx) {
        err += dx;
        ay += sy;
      }
    }
  }
  void dot(double x, double y, double w, double h, const char *c) {
    rect(jr(x * k), jr(y * k), std::max(1, jr(w * k)), std::max(1, jr(h * k)), c);
  }
};
template <class Emit> void tripod(const World &p, const Animal &a, double x, double y, Emit emit) {
  if (a.hidden)
    return;
  double k = a.young ? .64 : 1,
         front = std::min(ground(p, a.x + a.dir * 16 * k), ground(p, a.x + a.dir * 27 * k)),
         up = std::max(a.lift, clamp((a.y - front) / (25 * k), 0., 1.)), phase = a.gait,
         walk = a.walk, bob = jr(std::cos(phase * 2) * walk * .7), belly = -19 + bob;
  Pen<Emit> pen{emit, x, y, k, a.dir};
  auto leg = [&](double hip, double knee, double toe, double phase0, bool back) {
    double stride = std::sin(phase + phase0) * 2.4 * walk, fx = toe + stride,
           floor = (ground(p, a.x + a.dir * hoof(a, toe, phase0)) - a.y) / k,
           step = std::max(0., std::cos(phase + phase0)) * walk * 1.6, sole = floor - step,
           kneeY = std::min(-9 + bob, sole - 3);
    const char *far = back ? C.leg : C.bark;
    pen.poly({{hip - 2, belly},
              {hip + 3, belly - 1},
              {knee + 2 + stride * .5, kneeY},
              {fx + 1, sole - 2},
              {fx + 3, sole - 1},
              {fx + 2, sole},
              {fx - 2, sole},
              {knee - 1 + stride * .5, kneeY + 1}},
             C.ink);
    pen.line(hip, belly + 1, knee + stride * .5, kneeY, far, 2);
    pen.line(knee + stride * .5, kneeY, fx, sole - 3, far);
    pen.dot(fx, sole - 3, 2, 1, back ? C.bark : C.belly);
  };
  leg(0, 3, 1, 2.1, true);
  leg(-7, -12, -11, 0, false);
  leg(6, 10, 12, 4.2, false);
  auto sh = [&](std::initializer_list<Point> pts, const char *c) { pen.poly(pts, c, bob); };
  sh({{-9, -21}, {-15, -22}, {-20, -26}, {-22, -27}, {-21, -23}, {-15, -19}, {-9, -19}}, C.ink);
  sh({{-12, -21}, {-17, -23}, {-20, -25}, {-18, -22}, {-13, -20}}, C.sage);
  sh({{-13, -22},
      {-11, -26},
      {-7, -28},
      {-3, -28},
      {1, -27},
      {6, -28},
      {10, -26},
      {12, -22},
      {10, -18},
      {7, -16},
      {2, -15},
      {-4, -16},
      {-8, -15},
      {-12, -18}},
     C.ink);
  sh({{-12, -22},
      {-10, -25},
      {-6, -27},
      {-2, -27},
      {2, -26},
      {6, -27},
      {10, -24},
      {10, -21},
      {7, -18},
      {1, -16},
      {-4, -17},
      {-8, -16},
      {-11, -19}},
     C.coat);
  sh({{-11, -23},
      {-8, -25},
      {-4, -26},
      {1, -25},
      {5, -26},
      {8, -24},
      {4, -23},
      {-3, -23},
      {-8, -21}},
     C.sun);
  sh({{-10, -19},
      {-7, -20},
      {-2, -18},
      {5, -20},
      {10, -22},
      {9, -19},
      {5, -17},
      {0, -16},
      {-7, -17}},
     C.belly);
  sh({{5, -24}, {9, -25}, {11, -22}, {8, -18}, {6, -17}, {5, -20}}, C.bark);
  for (int j = 0; j < (a.young ? 2 : 3); ++j) {
    double sx = -8 + j * 5, tx = sx - 5 + j, ty = -32 - j * 1.4 - up * 1.7;
    sh({{sx + 3, -25},
        {sx - 1, -26},
        {tx, ty},
        {tx - 1, ty - 2},
        {tx + 3, ty - 1},
        {sx + 2, -30},
        {sx + 4, -27}},
       C.shade);
    sh({{sx + 1, -27}, {tx + 1, ty}, {tx + 3, ty + 1}, {sx + 2, -30}, {sx + 3, -28}},
       j == 1 ? C.leaf : C.sage);
    pen.dot(sx - 1, -29 + bob, 1, 2, C.leaf);
  }
  if (a.young) {
    for (auto q : {Point{-7, -23}, Point{-2, -24}, Point{3, -23}})
      pen.dot(q[0], q[1] + bob, 2, 2, C.cream);
  } else {
    for (auto q : {Point{-7, -24}, Point{-3, -25}})
      pen.dot(q[0], q[1] + bob, 2, 1, C.belly);
  }
  double bite = a.bite, feed = a.feed, lip = ground(p, a.x + a.dir * jr(26 * k)), hx = 19 - up * 4,
         hy = std::min(-6 - up * 25 + bob + feed * (3.2 + bite), (lip - a.y) / k - 2),
         bx = 12 + (1 - up) * 2, by = -21 - up * 5 + bob;
  pen.poly({{5, -26 + bob},
            {9, -27 + bob},
            {bx + 2, by - 2},
            {hx + 2, hy - 3},
            {hx + 1, hy + 2},
            {hx - 2, hy + 1},
            {bx - 2, by + 3},
            {7, -18 + bob}},
           C.ink);
  pen.poly({{7, -25 + bob},
            {9, -25 + bob},
            {bx + 1, by - 1},
            {hx + 1, hy - 2},
            {hx, hy + 1},
            {bx - 1, by + 2},
            {8, -20 + bob}},
           C.coat);
  pen.line(bx + 1, by - 1, hx, hy - 2, C.sun, 2);
  pen.poly({{hx - 3, hy - 5},
            {hx, hy - 6},
            {hx + 4, hy - 5},
            {hx + 6, hy - 3},
            {hx + 10, hy - 2},
            {hx + 9, hy + 1},
            {hx + 5, hy + 2},
            {hx + 2, hy + 2},
            {hx - 2, hy},
            {hx - 4, hy - 2}},
           C.ink);
  pen.poly({{hx - 3, hy - 3},
            {hx, hy - 5},
            {hx + 4, hy - 4},
            {hx + 5, hy - 2},
            {hx + 8, hy - 1},
            {hx + 7, hy},
            {hx + 3, hy + 1},
            {hx, hy},
            {hx - 2, hy - 1}},
           C.sun);
  pen.line(hx + 1, hy - 1, hx + 6, hy, C.cream);
  pen.dot(hx + 3, hy - 4, 2, 2, C.eye);
  pen.dot(hx + 8, hy - 2, 2, 2, C.leg);
  double ear = a.task == "mirar" ? 3 : 0;
  pen.poly({{hx, hy - 4},
            {hx - 3, hy - 4},
            {hx - 6 + ear, hy - 9 - ear},
            {hx - 2, hy - 8},
            {hx + 1, hy - 6}},
           C.shade);
  pen.line(hx - 4 + ear, hy - 8 - ear, hx - 2, hy - 6, C.leaf);
  if (feed > .35) {
    double drop = bite > .5 ? 1 : 0;
    pen.line(hx + 3, hy + 1 + drop, hx + 8, hy + 1 + drop, C.leg);
    pen.line(hx + 4, hy + 1 + drop, hx + 6, hy + 1 + drop, C.belly);
    if (bite > .56) {
      pen.line(hx + 8, hy, hx + 12, hy - 3, C.shade);
      pen.dot(hx + 11, hy - 4, 2, 2, C.leaf);
    }
  }
}
template <class Emit>
int draw(const Life &life, const World &w, double cx, double cy, double width, double height,
         Emit emit) {
  int n = 0;
  for (const auto &g : life.groups)
    if (g.active)
      for (const auto &a : g.herd) {
        double x = jr(wrapDelta(cx, a.x, w.width())), y = jr(a.y - cy);
        if (x >= -36 && x < width + 36 && y >= -20 && y < height + 48 && !a.hidden) {
          tripod(w, a, x, y, emit);
          ++n;
        }
      }
  return n;
}
} // namespace vy::prairie

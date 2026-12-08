#pragma once
#include "landscape.hpp"
#include <tuple>
namespace vy::botany {
using landscape::Ink;
using landscape::Point;
inline constexpr const char *pine[] = {"#293f3c", "#364e44", "#4e6955", "#6c8064", "#89967b"};
inline constexpr const char *bark[] = {"#423e36", "#69523c", "#987753", "#b39165"};
inline constexpr const char *cactus[] = {"#344f45", "#50674e", "#71875d", "#95a470", "#bab780"};
inline bool canopyKind(const std::string &k) {
  return k == "roble" || k == "abeto" || k == "cactus";
}
inline void line(Ink &c, double x0, double y0, double x1, double y1, const char *color, int n = 1) {
  int x = jr(x0), y = jr(y0), xx = jr(x1), yy = jr(y1);
  int dx = std::abs(xx - x), sx = x < xx ? 1 : -1, dy = -std::abs(yy - y), sy = y < yy ? 1 : -1,
      err = dx + dy;
  RGB col = Ink::rgb(color);
  for (;;) {
    c.image.rect(x, y, n, n, col);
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
inline void path(Ink &c, const std::vector<Point> &pts, const char *color, int width = 1) {
  for (size_t i = 1; i < pts.size(); i++)
    line(c, pts[i - 1][0], pts[i - 1][1], pts[i][0], pts[i][1], color, width);
}
inline void sourceOver(Raster &dst, const Raster &src) {
  if (dst.w != src.w || dst.h != src.h)
    throw std::runtime_error("Tree layer dimensions");
  for (size_t i = 0; i < src.data.size(); i += 4) {
    if (src.data[i + 3] == 255)
      std::copy_n(src.data.data() + i, 4, dst.data.data() + i);
    else if (src.data[i + 3]) {
      double a = src.data[i + 3] / 255., b = dst.data[i + 3] / 255., out = a + b * (1 - a);
      for (int k = 0; k < 3; k++)
        dst.data[i + k] = uint8_t(jr((src.data[i + k] * a + dst.data[i + k] * b * (1 - a)) / out));
      dst.data[i + 3] = uint8_t(jr(out * 255));
    }
  }
}
inline Raster oak(double variantValue, bool forest) {
  int variant = clamp(int(std::floor((variantValue ? variantValue : .5) * 4)), 0, 3);
  Ink c(124, 83);
  constexpr double ox = 60, oy = 80;
  int S = 913 + variant * 191 + int(forest) * 37;
  constexpr const char *wood[] = {"#343b36", "#4b493a", "#655640", "#81684b", "#9e7e53", "#b59364"};
  auto bough = [&](const std::vector<std::array<double, 3>> &data, bool far) {
    std::vector<std::array<double, 3>> pts;
    std::vector<Point> ns;
    for (auto p : data)
      pts.push_back({ox + p[0], oy - p[1], p[2]});
    for (size_t i = 0; i < pts.size(); i++) {
      auto b = pts[i ? i - 1 : 0], e = pts[std::min(pts.size() - 1, i + 1)];
      double dx = e[0] - b[0], dy = e[1] - b[1], d = std::hypot(dx, dy);
      if (!d)
        d = 1;
      ns.push_back({dy / d, -dx / d});
    }
    auto at = [&](size_t i, double k) -> Point {
      return {pts[i][0] + ns[i][0] * pts[i][2] * k, pts[i][1] + ns[i][1] * pts[i][2] * k};
    };
    auto strip = [&](double x1, double x2, const char *col) {
      std::vector<Point> ps;
      for (size_t i = 0; i < pts.size(); i++)
        ps.push_back(at(i, x1));
      for (size_t i = pts.size(); i--;)
        ps.push_back(at(i, x2));
      c.poly(ps, col);
    };
    strip(-.56, .56, wood[far ? 1 : 0]);
    strip(-.29, .41, wood[far ? 2 : 3]);
    strip(.18, .38, wood[far ? 3 : 4]);
    if (!far && pts[0][2] >= 7)
      for (size_t i = 0; i < pts.size() - 2; i += 2) {
        auto a = at(i, .36), b = at(i + 1, .36);
        c.line(a[0], a[1], b[0], b[1], wood[5]);
      }
  };
  for (auto &d : std::vector<std::vector<std::array<double, 3>>>{
           {{1, 22, 5}, {-1, 37, 4}, {-13, 46, 3}, {-16, 55, 1}},
           {{5, 27, 4}, {12, 38, 3}, {23, 48, 2}, {26, 55, 1}},
           {{-12, 28, 4}, {-19, 37, 2}, {-30, 46, 1}},
           {{8, 31, 4}, {4, 44, 3}, {9, 55, 2}, {16, 60, 1}},
           {{10, 26, 3}, {16, 28, 2}, {20, 38, 1}}})
    bough(d, true);
  for (auto &d : std::vector<std::vector<std::array<double, 3>>>{
           {{1, 0, 12}, {2, 8, 9}, {0, 18, 8}, {-3, 24, 8}, {-1, 31, 5}, {1, 37, 3}},
           {{-2, 21, 7}, {-8, 28, 6}, {-17, 32, 5}, {-22, 35, 3}, {-27, 44, 2}, {-34, 48, 1}},
           {{-17, 31, 3}, {-24, 30, 3}, {-33, 35, 2}, {-43, 38, 1}},
           {{0, 17, 7}, {5, 23, 6}, {11, 27, 5}, {17, 36, 4}, {26, 40, 3}, {30, 49, 1}},
           {{12, 29, 4}, {21, 31, 3}, {27, 35, 3}, {36, 35, 2}, {42, 41, 1}},
           {{-4, 25, 5}, {-4, 33, 3}, {-9, 38, 2}, {-14, 43, 1}},
           {{-1, 27, 5}, {5, 38, 4}, {4, 45, 3}, {-1, 51, 2}, {2, 59, 1}}})
    bough(d, false);
  auto points = [&](std::vector<Point> ps) {
    for (auto &p : ps) {
      p[0] += ox;
      p[1] = oy - p[1];
    }
    return ps;
  };
  c.poly(points({{-12, 1},
                 {-6, 3},
                 {-3, 10},
                 {2, 14},
                 {5, 7},
                 {8, 3},
                 {12, 1},
                 {16, 0},
                 {5, 0},
                 {2, 2},
                 {-2, 0},
                 {-14, 0}}),
         wood[1]);
  c.poly(points({{-11, 1}, {-6, 3}, {-3, 10}, {-2, 6}, {-3, 2}}), wood[4]);
  c.poly(points({{1, 2}, {4, 6}, {3, 14}, {5, 11}, {6, 5}, {10, 1}, {7, 1}}), wood[3]);
  path(c, points({{0, 3}, {-1, 9}, {0, 14}, {-2, 17}}), wood[2]);
  path(c, points({{-3, 18}, {-5, 21}, {-6, 24}}), wood[5]);
  path(c, points({{5, 6}, {4, 10}, {4, 14}}), wood[1]);
  path(c, points({{5, 22}, {7, 24}, {9, 24}}), wood[1]);
  for (auto &p : std::vector<std::vector<Point>>{{{-24, 32}, {-28, 39}, {-29, 44}},
                                                 {{-32, 35}, {-37, 39}, {-39, 44}},
                                                 {{6, 39}, {11, 46}, {12, 54}},
                                                 {{27, 35}, {32, 40}, {34, 47}},
                                                 {{16, 35}, {15, 39}, {18, 46}}})
    path(c, points(p), wood[2]);
  constexpr double groups[][5] = {
      {-39, 42, 14, 7, -.5}, {-31, 49, 16, 9, -.2},  {-19, 53, 18, 12, -.35}, {-7, 58, 16, 12, .14},
      {9, 61, 15, 11, .08},  {22, 54, 18, 10, -.17}, {33, 45, 17, 10, -.36},  {42, 39, 10, 6, -.6},
      {-43, 37, 9, 6, -.6},  {-28, 39, 13, 7, -.38}, {-17, 47, 14, 8, .08},   {0, 53, 14, 9, .16},
      {17, 47, 12, 8, -.23}, {30, 42, 12, 7, -.08},  {-31, 47, 13, 7, .12},   {-3, 59, 16, 9, .3}};
  static const RGB leaves[] = {Ink::rgb("#293d39"), Ink::rgb("#344b3f"), Ink::rgb("#445a42"),
                               Ink::rgb("#566b46"), Ink::rgb("#697c49"), Ink::rgb("#80914e"),
                               Ink::rgb("#99a45a"), Ink::rgb("#aeb269"), Ink::rgb("#c2be80")};
  ArtRng r(S);
  Raster draw(124, 83);
  auto &dt = draw.data;
  for (int idx = 0; idx < 16; idx++) {
    auto g = groups[idx];
    double gx = g[0] + (r.next() - .5) * 4, gz = g[1] + (r.next() - .5) * 3, rx = g[2], ry = g[3],
           lit = g[4], cx = ox + gx, cy = oy - gz;
    int seed = S + idx * 47;
    for (int yy = std::max(0, int(std::floor(cy - ry - 6))); yy <= std::min(82., cy + ry + 5); yy++)
      for (int xx = std::max(0, int(std::floor(cx - rx - 6))); xx <= std::min(123., cx + rx + 5);
           xx++) {
        double dx = (xx - cx) / rx, dy = (yy - cy) / ry,
               coarse = artNoise(xx / 6.4, yy / 4.9, seed),
               fine = artNoise(xx / 2.8, yy / 2., seed + 52),
               wiggle = .46 * (coarse - .48) + .24 * (fine - .5),
               dd = (dx + .1 * dy) * (dx + .1 * dy) + dy * dy;
        if (dd > 1 + wiggle * 2.3)
          continue;
        double nz = std::sqrt(std::max(0., 1 - dd)),
               g2 = artNoise((xx + yy * .3) / 5.4, yy / 4.3, seed + 22),
               g3 = artNoise(xx / 3.3, (yy - xx * .22) / 2.6, S + 155),
               nw = artNoise(xx / 13.4, yy / 8.1, seed + 33);
        double light = -.31 * dx - .42 * dy + .31 * nz + .22 * (nw - .55) + .44 * (g2 - .48) +
                       .26 * (g3 - .55) + lit * .47;
        if (g2 < .29 && g3 < .55)
          light -= .13;
        int q = clamp(int(std::floor(2.85 + light * 4.8)), 0, 7);
        if (dd > .84 && dy > .2 && coarse < .68)
          q = std::max(0, q - 1);
        if (g3 > .81 && g2 > .62 && light > .54)
          q = std::min(8, q + 1);
        auto co = leaves[q];
        size_t i = (size_t(yy) * 124 + xx) * 4;
        dt[i] = co.r;
        dt[i + 1] = co.g;
        dt[i + 2] = co.b;
        dt[i + 3] = 255;
      }
  }
  for (int h = 0; h < 115; h++) {
    int x = int(std::floor(r.next() * 110)) + 5, y = int(std::floor(r.next() * 43)) + 5;
    size_t i = (y * 124 + x) * 4;
    if (dt[i + 3] != 255 || dt[i] < 111 || dt[i] > 173 || dt[i + 124 * 2 * 4 + 3] != 255)
      continue;
    int wide = r.next() > .36 ? 2 : 3;
    auto co = leaves[dt[i] > 140 ? 7 : 6];
    for (int t = 0; t < wide; t++) {
      size_t ii = i + t * 4 - (t == wide - 1 && wide == 3 ? 124 * 4 : 0);
      if (dt[ii + 3] == 255) {
        dt[ii] = co.r;
        dt[ii + 1] = co.g;
        dt[ii + 2] = co.b;
      }
    }
  }
  // The source dt used by the original hit checks remains the pre-clear leaf sheet.
  const auto raw = dt;
  for (int j = 0; j < 72; j++) {
    int x = int(std::floor(r.next() * 112)) + 4, y = int(std::floor(r.next() * 45)) + 4;
    auto at = [&](int u, int v) { return raw[(v * 124 + u) * 4 + 3] == 255; };
    if (!at(x, y))
      continue;
    if (!at(x, y + 2) && r.next() > .48) {
      for (int yy = y; yy < y + 2; yy++)
        for (int xx = x; xx < x + 2; xx++)
          std::fill_n(dt.data() + (yy * 124 + xx) * 4, 4, 0);
      if (r.next() > .62)
        for (int xx = x - 1; xx < x + 1; xx++)
          std::fill_n(dt.data() + (y * 124 + xx) * 4, 4, 0);
    } else if (!at(x + 2, y) && r.next() > .52)
      draw.rect(x + 1, y + 1, 1, 1, Ink::rgb("#596c48"));
  }
  sourceOver(c.image, draw);
  return std::move(c.image);
}
inline void conifer(Ink &c, int w, int h, ArtRng &r, bool young) {
  int x = w >> 1, foot = h - 2, top = 3;
  double lean = (r.next() - .5) * 5;
  auto tr = [&](double y) { return x + (lean * (foot - y)) / (foot - top); };
  c.poly({{double(x - 4), double(foot)},
          {double(x - 2), double(foot - 11)},
          {double(x - 1), double(top + 6)},
          {x + lean, double(top)},
          {double(x + 2), double(foot - 10)},
          {double(x + 5), double(foot)}},
         bark[0]);
  c.line(x - 1, foot - 1, x, foot - 17, bark[2]);
  int count = young ? 5 : 9;
  for (int j = 0; j < count; j++) {
    double f = double(j) / (count - 1), y = jr(foot - 11 - f * (h - 18)),
           reach = w * .48 * (1 - .86 * f), o = tr(y), v = 1 - f;
    for (int dir : {-1, 1}) {
      double len = reach * (.76 + .24 * r.next()), dy = (4 + 8 * v) * (.7 + r.next() * .4),
             end = o + dir * len;
      std::vector<Point> pts = {{o - dir * 2, y - 5},
                                {o + dir * len * .28, y - 3},
                                {o + dir * len * .57, y + dy * .36},
                                {end - dir * 2, y + dy * .57},
                                {end, y + dy * .43},
                                {end - dir * 1, y + dy * .82},
                                {end - dir * 4, y + dy},
                                {o + dir * len * .47, y + dy * .76},
                                {o + dir * len * .35, y + dy},
                                {o + dir * 2, y + 3},
                                {o, y + 5}};
      c.poly(pts, pine[0]);
      std::vector<Point> second(pts.begin(), pts.begin() + 5);
      for (auto p : std::vector<Point>{{end - dir * 4, y + dy * .73},
                                       {o + dir * len * .57, y + dy * .54},
                                       {o + dir * len * .46, y + dy * .67},
                                       {o, y + 1}})
        second.push_back(p);
      c.poly(second, dir < 0 ? pine[3] : pine[2]);
      if (j % 3 != 1 || dir < 0) {
        double sx = o + dir * len * (.15 + r.next() * .14), stride = len * (.27 + r.next() * .24),
               ey = y + dy * .34;
        c.poly({{sx, y - 3},
                {sx + dir * stride * .38, y - 3.5},
                {sx + dir * stride * .75, ey - 1},
                {sx + dir * stride, ey},
                {sx + dir * stride * .68, ey + 1.5},
                {sx, y - 1}},
               "#b7c8c4");
        c.line(sx, y - 3, sx + dir * stride * .43, y - 2, "#e1e6da");
      }
      if (len > 6)
        c.pixel(end - dir * 2, y + dy, 2, 1, pine[1]);
    }
  }
  c.line(tr(top), top, tr(top) + 1, top + 6, pine[2]);
  c.pixel(tr(top) - 1, top + 2, 2, 2, "#d5dbcf");
}
inline void succulent(Ink &c, int w, int h, ArtRng &r, bool young) {
  int x = w >> 1, y = h - 2, bw = young ? 4 : 6;
  auto body = [&](double xx, double base, double top, double rad) {
    c.poly({{xx - rad + 1, base},
            {xx - rad, top + 3},
            {xx - rad + 2, top},
            {xx + 1, top - 2},
            {xx + rad - 1, top + 1},
            {xx + rad, top + 4},
            {xx + rad - 1, base}},
           cactus[0]);
    c.poly({{xx - rad + 1, base},
            {xx - rad + 1, top + 4},
            {xx - 1, top},
            {xx + 2, top + 1},
            {xx + rad - 2, top + 5},
            {xx + rad - 2, base}},
           cactus[2]);
    c.line(xx - rad + 2, base - 2, xx - rad + 2, top + 4, cactus[3]);
    if (rad > 4)
      c.line(xx + 2, base - 2, xx + 2, top + 3, cactus[1]);
    for (double z = top + 5; z < base - 2; z += 5 + int(std::floor(r.next() * 4))) {
      double px = xx - rad + 1 + std::floor(r.next() * rad);
      double pw = 1 + r.next() * .5;
      c.pixel(px, z, pw, 1, cactus[4]);
    }
  };
  for (int i = 0; i < (young ? 1 : 2); i++) {
    int dir = i ? 1 : -1;
    double xx = x + dir * (w * .29 + r.next() * 2), base = y - h * (.28 + i * .1),
           top = base - h * (.19 + .13 * r.next());
    c.poly({{double(x), base},
            {xx - dir * 2, base - 2},
            {xx - dir * 3, base - 5},
            {xx + dir * 3, base - 5},
            {xx + dir * 3, base},
            {xx, base + 3},
            {double(x), base + 6}},
           cactus[1]);
    body(xx, base - 1, top, young ? 2 : 4);
  }
  body(x, y, 3 + r.next() * 2, bw);
  if (!young && r.next() > .66) {
    c.oval(x - 2, 4, 3, 2, "#a76555");
    c.pixel(x - 2, 2, 2, 1, "#deb88a");
  }
}
inline void sapling(Ink &c, int v) {
  ArtRng q(11903 + v * 43);
  double x = 18, y = 38;
  std::vector<Point> ps = {{x, y}, {x - 1, y - 10}, {x + 2, y - 21}, {x + 1, y - 30}};
  path(c, ps, bark[1], 2);
  path(c, {ps.begin() + 1, ps.end()}, bark[3]);
  for (int i = 0; i < 6; i++) {
    int s = i % 2 == 0 ? -1 : 1;
    double yy = y - 6 - i * 4, dx = (11 + q.next() * 3) * (1 - i * .1) * s;
    c.line(x, yy, x + dx * .65, yy - 4, bark[2]);
    landscape::leaf(c, x + dx * .45, yy - 2, dx * .8, -4 - q.next() * 4, 2.6, pine[2],
                    i % 3 ? "#8d9a54" : "#a2ac65");
    if (i % 2)
      landscape::leaf(c, x + dx * .54, yy - 3, dx * .28, -7, 2, pine[2], "#829555");
  }
}
inline void tiny(Ink &c, const std::string &kind) {
  int x = 8, y = 13;
  if (kind == "cactus") {
    c.oval(x, y - 4, 3, 4, cactus[1]);
    c.oval(x - 1, y - 5, 2, 3, cactus[3]);
    c.oval(x + 3, y - 7, 2, 2, cactus[2]);
    c.pixel(x - 1, y - 7, 1, 1, cactus[4]);
  } else if (kind == "abeto") {
    c.line(x, y, x, y - 10, bark[1]);
    for (int i = 0; i < 3; i++) {
      int k = 3 - i, j = y - 3 - i * 3;
      c.line(x, j, x - k, j + 2, pine[2]);
      c.line(x, j, x + k, j + 2, pine[3]);
    }
    c.pixel(x, y - 10, 1, 1, "#a0ac8b");
  } else {
    c.line(x, y, x - 1, y - 7, bark[2]);
    landscape::leaf(c, x - 1, y - 6, -5, -3, 1.8, "#597047", "#99aa65");
    landscape::leaf(c, x - 1, y - 6, 5, -5, 2, "#5c754c", "#a5b26d");
  }
}
struct Spec {
  Raster image, wind;
  int ax = 0, ay = 0;
};
struct Shape {
  const Spec *spec = nullptr;
  int w = 0, h = 0, ax = 0, ay = 0;
};
struct TreeImage {
  Raster image;
  int ax = 0, ay = 0;
};
inline Raster breeze(const Raster &img) {
  Raster out = img;
  for (auto uv : {Point{.28, .37}, Point{.68, .3}}) {
    int xx = int(std::floor(uv[0] * img.w)), yy = int(std::floor(uv[1] * img.h)),
        sw = std::min(8, img.w - xx - 1);
    for (int y = yy; y < std::min(img.h, yy + 4); y++)
      for (int x = xx; x < xx + sw; x++) {
        size_t a = (size_t(y) * img.w + x) * 4, b = a + 4;
        double alpha = img.data[a + 3] / 255.;
        if (!out.data[b + 3] || !alpha)
          continue;
        for (int k = 0; k < 3; k++)
          out.data[b + k] = uint8_t(jr(img.data[a + k] * alpha + out.data[b + k] * (1 - alpha)));
      }
  }
  return out;
}
struct Library {
  // Finite original key space: three canopy species x3 stages x4 variants + forest oak x3x4.
  std::map<std::tuple<std::string, int, int, bool>, Spec> cache;
  const Spec &get(const generation::Tree &t, bool forest) {
    if (!canopyKind(t.kind) || t.phase < 0 || t.phase > 2 || !std::isfinite(t.variant) ||
        t.variant < 0 || t.variant >= 1 || t.height < 1 || t.height > 512)
      throw std::runtime_error("Unsupported tree art input");
    forest = forest && t.kind == "roble";
    int v = clamp(int(std::floor(t.variant * 4)), 0, 3);
    auto key = std::make_tuple(t.kind, t.phase, v, forest);
    auto it = cache.find(key);
    if (it != cache.end())
      return it->second;
    Spec s;
    if (t.phase == 0) {
      Ink c(17, 15);
      tiny(c, t.kind);
      s.image = std::move(c.image);
      s.ax = 8;
      s.ay = 13;
    } else if (t.kind == "roble" && t.phase == 2) {
      s.image = oak(t.variant, forest);
      s.ax = 60;
      s.ay = 80;
      if (v == 0 || v == 3) {
        Raster shifted(s.image.w, s.image.h);
        for (int y = 0; y < s.image.h; y++) {
          double f = double(s.image.h - y) / s.image.h;
          int shift = jr((v == 0 ? 1 : -1) * 5 * f * f);
          for (int x = 0; x < s.image.w; x++)
            if (x + shift >= 0 && x + shift < s.image.w)
              std::copy_n(s.image.data.data() + (size_t(y) * s.image.w + x) * 4, 4,
                          shifted.data.data() + (size_t(y) * s.image.w + x + shift) * 4);
        }
        s.image = std::move(shifted);
      }
    } else {
      bool young = t.phase == 1;
      int w = t.kind == "abeto"    ? (young ? 28 : 57)
              : t.kind == "cactus" ? (young ? 22 : 37)
                                   : 37,
          h = t.kind == "abeto"    ? (young ? 41 : 92)
              : t.kind == "cactus" ? (young ? 25 : 62)
                                   : 40;
      Ink c(w, h);
      s.ax = w >> 1;
      s.ay = h - 2;
      ArtRng r(17623 + v * 739);
      if (t.kind == "abeto")
        conifer(c, w, h, r, young);
      else if (t.kind == "cactus")
        succulent(c, w, h, r, young);
      else
        sapling(c, v);
      s.image = std::move(c.image);
    }
    if (t.kind != "cactus" && t.phase != 0)
      s.wind = breeze(s.image);
    return cache.emplace(key, std::move(s)).first->second;
  }
  Shape shape(const generation::Tree &t, bool forest) {
    forest = forest && t.kind == "roble";
    const auto &m = get(t, forest);
    double scale = clamp(double(t.height) / (t.kind == "abeto"   ? 80
                                             : t.kind == "roble" ? 64
                                                                 : 48),
                         .79, 1.23);
    int W, H;
    if (t.phase != 2) {
      H = jr(m.image.h * (t.phase == 0 ? .82 : .94) * scale);
      W = jr(double(m.image.w) * H / m.image.h);
    } else if (t.kind == "roble") {
      H = jr(clamp(t.height * (forest ? 1.55 : 1.26), 53., 115.));
      W = jr(H * (forest ? 1.49 : 1.63));
    } else {
      H = jr(t.height * (t.kind == "abeto" ? 1.16 : 1.04));
      W = jr((double(m.image.w) / m.image.h) * H);
    }
    return {&m, W, H, jr(double(W) * m.ax / m.image.w), jr(double(H) * m.ay / m.image.h)};
  }
  void clear() {
    cache.clear();
  }
};
inline bool botanicalHit(const Shape &s, double dx, double dy) {
  if (!s.spec || s.w <= 0 || s.h <= 0 || !std::isfinite(dx) || !std::isfinite(dy))
    return false;
  const auto &r = s.spec->image;
  double u = std::floor(((dx + s.ax) * r.w) / s.w), v = std::floor(((dy + s.ay) * r.h) / s.h);
  return u >= 0 && v >= 0 && u < r.w && v < r.h &&
         r.data[(size_t(v) * r.w + size_t(u)) * 4 + 3] > 48;
}
inline bool sway(const generation::Tree &t, double time, double wind) {
  return std::abs(wind) > 7 && std::fmod(std::floor(time * 2 + t.variant * 9), 4) == 1;
}
// Original Canvas nearest-neighbour sampling resolves an exact texel boundary downward.
// Integer centre coordinates avoid CPU/Skia floating-point tie differences.
inline int nearest(int pixel, int source, int dest) {
  return int(((int64_t(pixel) * 2 + 1) * source - 1) / (int64_t(dest) * 2));
}
inline TreeImage canopy(Library &lib, const generation::Tree &t, bool forest, bool windy = false) {
  auto s = lib.shape(t, forest);
  const Raster &src = windy && s.spec->wind.w ? s.spec->wind : s.spec->image;
  Raster out(s.w, s.h);
  for (int y = 0; y < s.h; y++)
    for (int x = 0; x < s.w; x++) {
      int u = nearest(x, src.w, s.w), v = nearest(y, src.h, s.h);
      std::copy_n(src.data.data() + (size_t(v) * src.w + u) * 4, 4,
                  out.data.data() + (size_t(y) * s.w + x) * 4);
    }
  return {std::move(out), s.ax, s.ay};
}
inline TreeImage fallback(const generation::Tree &t) {
  if ((t.kind != "muerto" && t.kind != "cristal" && t.kind != "seco") || t.phase < 0 ||
      t.phase > 2 || t.height < 1 || t.height > 512 || t.width < 1 || t.width > 512)
    throw std::runtime_error("Unsupported fallback tree");
  constexpr double stages[] = {.26, .62, 1};
  int high = std::max(4, jr(t.height * stages[t.phase])),
      wide = std::max(3, jr(t.width * stages[t.phase]));
  Ink c(wide + 12, high + 8);
  double x = (wide + 12) / 2, base = high + 4;
  auto rect = [&](const char *col, double xx, double y, double w, double h) {
    if (w > 0 && h > 0)
      c.image.rect(jr(xx), jr(y), jr(w), jr(h), Ink::rgb(col));
  };
  if (t.kind == "muerto") {
    int w = std::max(2, jr(wide * .2));
    rect("#574a44", x - w / 2., base - high, w, high);
    rect("#7b6a60", x - w / 2., base - high, 1, high);
    for (int i = 0; i < 3; i++) {
      double y = base - jr(high * (.45 + i * .18));
      int side = i % 2 == 0 ? -1 : 1, len = jr(wide * (.34 - i * .07));
      rect("#574a44", x + (side < 0 ? -len : 0), y, len, 2);
      rect("#332b28", x + (side < 0 ? -len : len - 2), y - 2, 2, 3);
    }
  } else if (t.kind == "cristal") {
    for (auto p : {Point{-.34, .62}, Point{0, 1}, Point{.3, .74}}) {
      double ax = x + wide * p[0];
      int ah = jr(high * p[1]), aw = std::max(2, jr(wide * .26));
      for (int i = 0; i < ah; i++) {
        double f = double(i) / ah;
        int hw = std::max(1, jr((aw / 2.) * (1 - f * .85)));
        rect(i > ah * .75 ? "#4a2f78" : "#7a4fb0", ax - hw, base - ah + i, hw * 2, 1);
      }
      rect("#c39bff", ax, base - ah + jr(ah * .2), 1, jr(ah * .5));
    }
    rect("#e6d6ff", x - 1, base - high - 1, 2, 2);
  } else {
    int w = std::max(2, jr(wide * .22));
    rect("#7a6a4a", x - w / 2., base - high, w, high);
    for (int i = 0; i < 4; i++) {
      double y = base - jr(high * (.5 + i * .12));
      int side = i % 2 == 0 ? -1 : 1, len = jr(wide * .3);
      rect("#4a4030", x + (side < 0 ? -len : 0), y, len, 1);
    }
    rect("#9a8a63", x - jr(wide * .2), base - high, jr(wide * .4), 1);
  }
  return {std::move(c.image), int(x), int(base)};
}
// Root geometry is sampled against current mutable tiles rather than cached with the crown.
template <class Pixel>
inline void roots(const World &world, const generation::Tree &t, Pixel pixel) {
  static const std::vector<std::vector<std::array<int, 2>>> pattern = {
      {{0, 0}, {-3, 6}, {-7, 10}, {-12, 12}, {-16, 18}, {-22, 20}},
      {{1, 1}, {3, 8}, {9, 10}, {11, 14}, {16, 14}, {23, 19}},
      {{-6, 9}, {-7, 16}, {-5, 19}, {-8, 23}},
      {{9, 11}, {7, 16}, {11, 23}, {11, 29}},
      {{1, 4}, {0, 14}, {-2, 20}, {0, 26}}};
  int count = t.phase == 0 ? 1 : t.phase == 1 ? 2 : 5;
  double scale = t.phase == 0 ? .23 : t.phase == 1 ? .5 : 1;
  auto tile = [&](int u, int v) {
    return world.at(int(std::floor((t.x + u) / 16.)), int(std::floor((t.y + v) / 16.)));
  };
  for (int k = 0; k < count; k++)
    for (size_t j = 1; j < pattern[k].size(); j++) {
      auto a = pattern[k][j - 1], b = pattern[k][j];
      int n = std::max(std::abs(b[0] - a[0]), std::abs(b[1] - a[1]));
      for (int i = 0; i <= n; i++) {
        int u = jr((a[0] + ((b[0] - a[0]) * double(i)) / n) * scale),
            v = jr((a[1] + ((b[1] - a[1]) * double(i)) / n) * scale), id = tile(u, v);
        if (id == 1 || id == 2 || id == 4) {
          pixel(u, v, k % 2 ? RGB{107, 87, 68} : RGB{85, 76, 61});
          if (j < 3 && k < 2 && tile(u, v - 1) == id)
            pixel(u, v - 1, RGB{158, 130, 93});
        }
      }
    }
}
} // namespace vy::botany

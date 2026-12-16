#pragma once
#include "scorch.hpp"
#include "scorch_data.hpp"
#include <limits>
namespace vy::scorch {
struct View {
  const World &w;
  const water::Flow &water;
  const water::Flow &lava;
  const Player &a;
  bool in = false, aboard = false;
};
template <class Stamp, class Rect>
void platesArt(const eva::Pose &o, const Rig &rig, const Marks &marks, double x, double y,
               double scale, Stamp stamp, Rect rect, bool reduced = false) {
  double t = reduced ? 0 : o.time;
  int dir = o.direction == -1 ? -1 : 1;
  for (int i = 0; i < 14; ++i) {
    double v = marks.p[i];
    if (!v)
      continue;
    auto q = rig[i];
    stamp((i % 4) * 19, 0, 19, 19, jr(x + q.x - q.rx), jr(y + q.y - q.ry),
          std::max(2, jr(q.rx * 2)), std::max(2, jr(q.ry * 2)), std::min(1., v / SOOT));
  }
  for (int i = 0; i < 14; ++i) {
    double ember = 1 - (SOOT - marks.p[i]) / SEAM;
    if (ember <= 0 || i == 2 || i == 3 || i == 7 || i == 8 || i == 13)
      continue;
    auto q = rig[i];
    int w = std::max(2, jr((i < 2     ? 7.7
                            : i == 12 ? 5.8
                            : i == 6  ? 3.4
                                      : 4.7) *
                           scale)),
        ox = jr(x + q.x), oy = jr(y + q.y), left = -int(std::floor(w * .5)), right = left + w - 1;
    double alpha = ember * (.91 + .08 * std::sin(t * 2.7 + i * .47));
    auto dot = [&](int u, int v, const char *c, int height = 1) {
      rect(ox + dir * u, oy + v + (o.swim ? jr(u * .39) : 0), 1, height, c, alpha);
    };
    for (int u = left; u <= right; ++u) {
      int row = (i == 4 || i == 5) && u > 1 ? 0 : -1;
      dot(u, row, "#ae3c23", 2);
      dot(u, row, u >= right - 1 ? "#ffe59f" : "#ff8c36");
    }
    dot(right, 0, "#f45c2e");
    if (i < 2)
      dot(right + 1, 0, "#ffb464");
  }
}
template <class Rect>
void flames(const View &v, const eva::Pose &o, const Rig &rig, double x, double y, double scale,
            Rect rect, bool reduced = false, FlamesProbe *probe = nullptr) {
  if (probe)
    ++probe->flamesCalls;
  auto rr = roots(v.w, v.water, v.lava, v.a, rig, v.in, v.aboard, probe);
  if (rr.empty())
    return;
  int frame = reduced ? 0 : int(std::floor(o.time * 9));
  //222 §5.3: la fila py es constante dentro de la exploración; los elementos
  // row/below son invariantes y las celdas de 16 px se reutilizan mientras el
  // recorrido permanezca dentro de una. Misma aritmética y comparaciones exactas
  // que air() (solid -> sky -> lava/agua), solo que sin recalcular por píxel.
  auto run = [&](int px, int py, int width, const char *c) {
    int start = -1;
    const double wy = v.a.y + py + .5 - y;
    const int row = int(std::floor(wy / 16));
    const double below = row < 0 ? 0. : (row + 1) * 16 - wy;
    int cacheCol = std::numeric_limits<int>::min(), cacheLava = 0, cacheWater = 0;
    bool cacheSolid = false;
    auto cellAir = [&](double wx) {
      if (probe)
        ++probe->airEvals;
      int col = wrapi(int(std::floor(wx / 16)), v.w.cols);
      if (col != cacheCol) {
        if (probe)
          ++probe->cellMisses;
        cacheSolid = v.w.at(col, row) != 0;
        cacheLava = v.lava.at(row * v.w.cols + col);
        cacheWater = v.water.at(row * v.w.cols + col);
        cacheCol = col;
      }
      return !cacheSolid && (row < 0 || (cacheLava < below && cacheWater < below));
    };
    for (int i = 0; i <= width; ++i) {
      bool ok = i < width && cellAir(v.a.x + px + i + .5 - x);
      if (ok && start < 0)
        start = i;
      else if (!ok && start >= 0) {
        rect(px + start, py, i - start, 1, c, 1.);
        start = -1;
      }
    }
  };
  double fork = rr[0][1] == rr[1][1] ? std::max(0., 1 - std::abs(rr[1][0] - rr[0][0]) / 5) : 0;
  for (int i = 1; i >= 0; --i) {
    auto p = rr[i];
    int bx = jr(x + p[0] - v.a.x), by = jr(y + p[1] - v.a.y) - 1, side = i ? 1 : -1,
        f = frame + 7 * i,
        h = std::max(3, jr((i ? 9 : 6) * scale * (.87 + .13 * std::sin(f * .67))));
    for (int j = 0; j < h; ++j) {
      double u = double(j) / h;
      int spread = jr((1 - u) * 2.35 * scale),
          cx = bx +
               jr(side * (u * (1.1 + .6 * std::sin(f * .46 + u * 4)) + fork * std::sqrt(u) * 3.2));
      run(cx - spread, by - j, 2 * spread + 1, u < .7 ? "#cf4926" : "#f46c31");
      if (j < h * .77)
        run(cx - std::max(0, spread - 1), by - j, std::max(1, 2 * spread - 1), "#ff973f");
      if (j < h * .45)
        run(cx, by - j, 1, "#ffe090");
    }
  }
}
inline void blend(Raster &r, int x, int y, RGB color, double alpha) {
  if (x < 0 || y < 0 || x >= r.w || y >= r.h)
    return;
  auto *p = &r.data[(y * r.w + x) * 4];
  if (!p[3])
    return;
  int c[3] = {color.r, color.g, color.b};
  for (int k = 0; k < 3; ++k)
    p[k] = uint8_t(clamp(jr(p[k] * (1 - alpha) + c[k] * alpha), 0, 255));
}
// Only the owned EVA sprite is touched. Tool and framebuffer are never sampled or scorched.
inline void paint(Raster &r, const eva::Pose &o, const Marks &marks, double localX, double localY,
                  double scale) {
  auto rig = eva::plates(o, scale);
  platesArt(
      o, rig, marks, localX, localY, scale,
      [&](int sx, int sy, int sw, int sh, int dx, int dy, int dw, int dh, double alpha) {
        for (int y = std::max(0, dy); y < std::min(r.h, dy + dh); ++y)
          for (int x = std::max(0, dx); x < std::min(r.w, dx + dw); ++x) {
            int u = sx + ((2 * (x - dx) + 1) * sw - 1) / (2 * dw),
                v = sy + ((2 * (y - dy) + 1) * sh - 1) / (2 * dh);
            auto *p = &soot[(v * 76 + u) * 4];
            blend(r, x, y, {p[0], p[1], p[2]}, alpha * p[3] / 255.);
          }
      },
      [&](int x, int y, int w, int h, const char *c, double alpha) {
        auto color = startup::rgb(c);
        for (int yy = std::max(0, y); yy < std::min(r.h, y + h); ++yy)
          for (int xx = std::max(0, x); xx < std::min(r.w, x + w); ++xx)
            blend(r, xx, yy, color, alpha);
      });
}
} // namespace vy::scorch

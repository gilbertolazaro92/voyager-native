#pragma once
#include "combat.hpp"
#include "eva_art.hpp"
#include "pack_ui.hpp"
#include "probe_data.hpp"
namespace vy::combat {
// Fixed original RGBA sprite row runs; no GPU texture allocation, screen buffer or shader.
// Rect receives world-view coordinates and literal RGB+alpha; this function is pure.
template <class Rect>
void rgba(const unsigned char *data, int w, int h, double x, double y, int face, Rect r) {
  for (int j = 0; j < h; j++)
    for (int i = 0; i < w;) {
      auto p = data + 4 * (j * w + i);
      int end = i + 1;
      while (end < w && std::equal(p, p + 4, data + 4 * (j * w + end)))
        ++end;
      if (p[3])
        r(face > 0 ? x + i : x - end, y + j, end - i, 1, RGB{p[0], p[1], p[2]}, p[3] / 255.);
      i = end;
    }
}
template <class Rect>
void draw(const Field &f, const World &w, double cx, double cy, double time, Rect rect,
          int pass = 0) {
  if (!f.enabled)
    return;
  auto r = [&](double x, double y, double ww, double hh, const char *c) {
    rect(jr(x), jr(y), ww, hh, startup::rgb(c), 1.);
  };
  auto poly = [&](std::initializer_list<eva::Point> pts, const char *c) {
    double lo = 1e9, hi = -1e9;
    for (auto &p : pts) {
      lo = std::min(lo, p[1]);
      hi = std::max(hi, p[1]);
    }
    for (int y = int(std::ceil(lo - .5)); y < hi - .5; y++) {
      std::vector<double> xs;
      auto p = pts.begin();
      for (size_t i = 0, j = pts.size() - 1; i < pts.size(); j = i++)
        if ((p[j][1] > y + .5) != (p[i][1] > y + .5))
          xs.push_back(p[j][0] + ((y + .5 - p[j][1]) * (p[i][0] - p[j][0])) / (p[i][1] - p[j][1]));
      std::sort(xs.begin(), xs.end());
      for (size_t i = 0; i + 1 < xs.size(); i += 2) {
        int l = int(std::ceil(xs[i] - .5)), rr = int(std::ceil(xs[i + 1] - .5));
        if (rr > l)
          r(l, y, rr - l, 1, c);
      }
    }
  };
  auto line = [&](double ax, double ay, double bx, double by, const char *c, int width = 1) {
    int x = jr(ax), y = jr(ay), xx = jr(bx), yy = jr(by), dx = std::abs(xx - x),
        sx = x < xx ? 1 : -1, dy = -std::abs(yy - y), sy = y < yy ? 1 : -1, err = dx + dy;
    for (;;) {
      r(x, y, width, width, c);
      if (x == xx && y == yy)
        break;
      int e = err * 2;
      if (e >= dy) {
        err += dy;
        x += sx;
      }
      if (e <= dx) {
        err += dx;
        y += sy;
      }
    }
  };
  if (f.post && pass != 2) {
    const auto &a = *f.post;
    double bx = jr(wrapDelta(cx, a.base, w.width())), by = jr(w.surfaceAt(a.base) - cy),
           x = jr(wrapDelta(cx, a.x, w.width())), y = jr(a.y - cy);
    bool dead=a.sleeping||a.state==2;
    if (!dead) {
      double sy = jr(w.surfaceAt(a.x) - cy) - 1;
      for (int j = -1; j <= 1; j++) {
        int hw = jr(11 * std::sqrt(1 - j * j / 2.25));
        rect(x - hw, sy + j, hw * 2 + 1, 1, startup::rgb("#374957"), .25);
      }
    }
    poly({{bx - 8, by},
          {bx - 6, by - 3},
          {bx - 2, by - 4},
          {bx + 2, by - 4},
          {bx + 6, by - 2},
          {bx + 8, by}},
         "#586e78");
    r(bx - 3, by - 12, 5, 10, "#23303c");
    r(bx - 2, by - 11, 2, 8, "#809295");
    r(bx - 4, by - 14, 8, 4, "#374957");
    r(bx - 3, by - 13, 5, 1, "#c9b997");
    r(bx + 1, by - 12, 2, 1, "#bca0c0");
    r(bx - 6, by - 2, 12, 1, "#a7b2aa");
    if (dead)
      rgba(probeRGBA.data() + 2 * 43 * 35 * 4, 43, 35, bx - 18, by - 42, 1, rect);
    else {
      rgba(probeRGBA.data() + a.state * 43 * 35 * 4, 43, 35, x + 18 * a.facing, y - 17, -a.facing,
           rect);
      if (a.state == 1) {
        r(x - 3, y - 25, 7, 9, "#23303c");
        r(x, y - 24, 1, 4, "#efb4cf");
        r(x, y - 19, 1, 1, "#f8eac4");
      }
      if (a.blink > 0) {
        r(x - 6, y - 19, 12, 2, "#23303c");
        r(x - 6, y - 19, std::ceil(12 * a.hp / 30.), 1, "#f8eac4");
      }
    }
  }
  if (pass != 2)
    for (auto &q : f.loot) {
      double x = jr(wrapDelta(cx, q.x, w.width())),
             y = jr(q.y - cy + std::sin(time * 3 + q.x) * 1.4) - 1;
      if (q.kind == "scrap") {
        r(x - 6, y - 1, 13, 4, "#243039");
        r(x - 4, y - 4, 6, 8, "#243039");
        r(x - 2, y - 5, 2, 3, "#ded7b8");
        r(x - 5, y - 2, 7, 5, "#aba98d");
        r(x - 2, y - 1, 3, 2, "#33444b");
        line(x, y + 3, x + 4, y - 3, "#d58b53", 2);
        r(x + 4, y - 4, 3, 2, "#ffe5aa");
        r(x - 5, y + 2, 2, 1, "#746957");
      } else if (q.kind == "heart") {
        poly({{x - 7, y - 3},
              {x - 4, y - 6},
              {x, y - 4},
              {x + 3, y - 6},
              {x + 7, y - 3},
              {x + 6, y + 1},
              {x, y + 6},
              {x - 6, y + 1}},
             "#4b3036");
        poly({{x - 5, y - 3},
              {x - 3, y - 4},
              {x, y - 2},
              {x + 3, y - 4},
              {x + 5, y - 3},
              {x + 4, y},
              {x, y + 4},
              {x - 4, y}},
             "#ea786b");
        r(x - 4, y - 3, 2, 1, "#ffe4b8");
      } else {
        int id = -1;
        for (int i = 0; i < int(std::size(items::catalog)); i++)
          if (q.kind == items::catalog[i].id)
            id = i;
        auto icon = startup::PackUI::icon(id);
        rgba(icon.data.data(), icon.w, icon.h, x - 6, y - 4, 1, rect);
      }
    }
  if (pass == 1)
    return;
  for (auto &b : f.bolts) {
    double x = jr(wrapDelta(cx, b.x, w.width())), y = jr(b.y - cy);
    if (b.pulse) {
      poly({{x - 4, y}, {x, y - 3}, {x + 4, y}, {x, y + 3}}, "#23303c");
      poly({{x - 3, y}, {x, y - 2}, {x + 3, y}, {x, y + 2}}, "#efb4cf");
      r(x, y, 1, 1, "#f8eac4");
    } else {
      double a = std::atan2(b.vy, b.vx), vx = std::cos(a), vy = std::sin(a);
      auto at = [&](double d, double n) -> eva::Point {
        return {x + vx * d - vy * n, y + vy * d + vx * n};
      };
      poly({at(-5, 0), at(-2, -2), at(2, -2), at(4, 0), at(1, 2), at(-2, 2)}, "#23303c");
      poly({at(-3, 0), at(0, -1), at(2, -1), at(3, 0), at(1, 1), at(-2, 1)}, "#f0aa68");
      auto p = at(-1, 0), q = at(2, 0);
      line(p[0], p[1], q[0], q[1], "#fff0b0");
    }
  }
  for (auto &b : f.bursts) {
    double x = wrapDelta(cx, b.x, w.width()), y = b.y - cy, u = b.t / .43;
    for (int j = 0; j < 9; j++) {
      double a = j * 2.39996, rr = 3 + u * (13 + (j % 4) * 3), dx = std::cos(a) * rr,
             dy = std::sin(a) * rr + u * u * 8;
      r(x + dx - 1, y + dy - 1, 3, 2, u < .45 ? "#ffb657" : "#ab795e");
      if (u < .6)
        r(x + dx, y + dy, 1, 1, "#fff2c0");
    }
    if (u < .55) {
      int n = std::max(1, jr(6 * (1 - u / .55)));
      r(x - n, y - 2, n * 2 + 1, 5, "#ff8351");
      r(x - 2, y - n, 5, n * 2 + 1, "#ffe198");
    }
  }
  for (auto &h : f.sparks) {
    double x = jr(wrapDelta(cx, h.x, w.width())), y = jr(h.y - cy),
           rr = jr(2 + 4 * (1 - h.life / .14));
    for (auto p : {eva::Point{-1, -1}, {1, -1}, {-1, 1}, {1, 1}})
      line(x + p[0] * rr, y + p[1] * rr, x + p[0] * (rr + 1), y + p[1] * (rr + 1),
           h.pulse ? "#efb4cf" : "#ffd582");
    if (h.life > .07)
      r(x - 1, y - 1, 3, 2, "#fff0b0");
  }
}
template <class Rect> void muzzle(double x, double y, double angle, int facing, Rect rect) {
  eva::Ink c(1);
  c.canvas = startup::Canvas(32, 32);
  c.x = c.y = 12;
  double vx = facing * std::cos(angle), vy = std::sin(angle);
  auto at = [&](double d, double p) -> eva::Point {
    return {x - jr(x) + vx * d - vy * p, y - jr(y) + vy * d + vx * p};
  };
  eva::poly(c, {at(1, 0), at(3, -1.8), at(5, -.3), at(7, 0), at(3, 1.4)}, "#f0aa68");
  auto a = at(1, 0), b = at(4, 0);
  eva::line(c, a[0], a[1], b[0], b[1], "#fff0b0");
  rgba(c.canvas.r.data.data(), 32, 32, jr(x) - 12, jr(y) - 12, 1, rect);
}
} // namespace vy::combat

#pragma once
#include "scenery.hpp"
namespace vy::atmosphere {
// 1.6.7 render.js buildStars/buildClouds. Generated once per renderer identity;
// resize changes drawing bounds, not the initial random layout.
struct Star {
  int x = 0, y = 0;
  RGB color{};
  int size = 1;
};
struct Cloud {
  int layer = 0, count = 0;
  double x = 0, y = 0, w = 0, par = 0, vel = 0;
  struct Dome {
    double dx = 0, dy = 0, r = 0;
  };
  std::array<Dome, 3> domes{};
};
struct Field {
  std::vector<Star> nearStars, farStars;
  std::vector<Cloud> clouds;
  uint32_t seed = 0;
  int initialWidth = 0, initialHeight = 0;
  static std::vector<Star> buildStars(int w, int h, int count, uint32_t seed) {
    Rng rng(seed ^ 0x51ed270bu);
    std::vector<Star> out;
    out.reserve(size_t(count));
    for (int i = 0; i < count; ++i) {
      Star s;
      s.x = int(std::floor(rng.next() * w));
      s.y = int(std::floor(rng.next() * h));
      // The second color roll is short-circuited in JavaScript.
      s.color = rng.next() < .16  ? RGB{255, 255, 255}
                : rng.next() < .5 ? RGB{207, 214, 255}
                                  : RGB{123, 131, 176};
      s.size = rng.next() < .12 ? 2 : 1;
      out.push_back(s);
    }
    return out;
  }
  void generate(uint32_t value, int w = 480, int h = 270) {
    if (w < 1 || h < 1 || w > 8192 || h > 8192)
      throw std::runtime_error("Invalid initial atmosphere dimensions");
    seed = value;
    initialWidth = w;
    initialHeight = h;
    nearStars = buildStars(std::max(w, 1600), std::max(h, 900), 150, seed);
    // JS seed+7 is converted to uint32 by XOR; addition must wrap at that point.
    farStars = buildStars(std::max(w, 1600), std::max(h, 900), 90, seed + 7u);
    clouds.clear();
    clouds.reserve(18);
    Rng rng(seed ^ 0x9e3779b9u);
    for (int layer = 0; layer < 3; ++layer)
      for (int i = 0; i < 4 + layer * 2; ++i) {
        Cloud c;
        c.layer = layer;
        c.count = 2 + int(std::floor(rng.next() * 2));
        double dx = 0;
        for (int k = 0; k < c.count; ++k) {
          double radius = 3 + rng.next() * (3 + layer * 2.5);
          c.domes[size_t(k)] = {dx, -double(jr(rng.next() * 2)), radius};
          dx += radius * (.75 + rng.next() * .5);
        }
        c.w = jr(dx + c.domes[size_t(c.count - 1)].r);
        c.x = rng.next() * (w + 120);
        c.y = 10 + rng.next() * std::max(20., h * .32);
        c.par = .04 + layer * .06;
        c.vel = (.5 + rng.next() * .8) * (1 + layer * .6);
        clouds.push_back(c);
      }
  }
  void clear() {
    nearStars.clear();
    farStars.clear();
    clouds.clear();
    seed = 0;
    initialWidth = initialHeight = 0;
  }
  template <class Sink>
  void starRects(int width, int height, double cameraY, int starCount, double alpha,
                 Sink sink) const {
    (void)width; // X is intentionally not wrapped, as in the original renderer.
    if (alpha <= .01)
      return;
    for (int far = 1; far >= 0; --far) {
      const auto &list = far ? farStars : nearStars;
      int count = std::min(int(list.size()), jr(starCount * (far ? .6 : 1)));
      for (int i = 0; i < count; ++i) {
        const auto &s = list[size_t(i)];
        int y = jr(wrap(s.y - cameraY * (far ? .02 : .05), double(height)));
        sink(s.x, y, s.size, s.size, s.color, alpha * (far ? .55 : 1));
      }
    }
  }
  template <class Sink>
  void cloudRects(int width, double cameraX, double time, BiomeMix mix, int layers, bool wind,
                  double fade, Sink sink) const {
    if (fade <= .02 || layers <= 0)
      return;
    for (const auto &c : clouds) {
      if (c.layer >= layers)
        continue;
      double span = width + c.w + 40, drift = wind ? time * c.vel : 0;
      int x = jr(wrap(c.x + drift - cameraX * c.par, span) - c.w - 20), y = jr(c.y);
      double top = 1e9, bottom = -1e9;
      for (int k = 0; k < c.count; ++k) {
        const auto &d = c.domes[size_t(k)];
        top = std::min(top, y + d.dy - d.r);
        bottom = std::max(bottom, y + d.dy);
      }
      for (int yy = jr(top); yy <= jr(bottom); ++yy) {
        double left = 1e9, right = -1e9;
        bool light = false;
        for (int k = 0; k < c.count; ++k) {
          const auto &d = c.domes[size_t(k)];
          double dy = yy - (y + d.dy);
          if (dy > 0 || dy < -d.r)
            continue;
          double half = std::sqrt(std::max(0., d.r * d.r - dy * dy));
          left = std::min(left, x + d.dx - half);
          right = std::max(right, x + d.dx + half);
          if (dy <= -d.r + 1)
            light = true;
        }
        if (right < left)
          continue;
        RGB col = paletteMix(cloudColors, mix, light ? 1 : yy >= jr(bottom) - 1 ? 2 : 0);
        sink(jr(left), yy, std::max(1, jr(right - left)), 1, col, (.34 + c.layer * .22) * fade);
      }
    }
  }
};
} // namespace vy::atmosphere

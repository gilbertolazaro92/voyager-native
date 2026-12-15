#pragma once
#include "scenery.hpp"
namespace vy::weather {
enum Kind { Rain, Sand, Snow, Ash, Crystal, Dust };
struct Climate {
  Kind kind;
  RGB color, veil;
  double alpha;
  std::array<double, 2> calm, storm;
};
inline constexpr Climate climates[] = {
    {Rain, {191, 228, 245}, {96, 132, 170}, .14, {70, 170}, {25, 60}},
    {Sand, {226, 201, 138}, {150, 130, 90}, .20, {50, 130}, {20, 45}},
    {Snow, {242, 248, 255}, {200, 214, 236}, .16, {35, 90}, {40, 95}},
    {Ash, {138, 127, 124}, {70, 52, 48}, .18, {30, 80}, {45, 100}},
    {Crystal, {224, 200, 255}, {90, 74, 150}, .10, {60, 140}, {30, 70}},
    {Dust, {199, 189, 168}, {150, 140, 118}, .12, {45, 110}, {25, 55}}};
inline const Climate &climate(int b) {
  constexpr int map[] = {0, 1, 2, 3, 4, 5, 0, 1, 2, 5};
  return climates[b >= 0 && b < 10 ? map[b] : 0];
}
// Renderer palette IDs and generation biome IDs deliberately have different orders.
inline BiomeMix fromVisual(BiomeMix m) {
  constexpr int map[] = {6, 7, 8, 9, 0, 1, 2, 3, 4, 5};
  auto id = [&](int b) { return b >= 0 && b < 10 ? map[b] : -1; };
  return {id(m.a), id(m.b), m.t};
}
inline Climate blend(BiomeMix m) {
  auto a = climate(m.a);
  if (!(m.t > .02))
    return a;
  const auto &b = climate(m.b);
  double t = clamp(m.t, 0., 1.);
  a.color = colorMix(a.color, b.color, t);
  a.veil = colorMix(a.veil, b.veil, t);
  a.alpha += (b.alpha - a.alpha) * t;
  return a;
}
struct Particle {
  double x = 0, y = 0, vx = 0, vy = 0;
  bool live = false;
  int size = 1, height = 1;
  bool glow = false;
};
struct Field {
  Rng random{1};
  std::array<Particle, 160> particles{};
  double width = 480, height = 270, t = 0, next = 25, intensity = 0, wind = 0, cameraX = 0,
         cameraY = 0;
  bool active = false;
  Kind kind = Rain;
  int count = 80;
  void relocate(Particle &p, bool anywhere) {
    p.y = anywhere ? cameraY + random.next() * height : cameraY - random.next() * 24 - 4;
    switch (kind) {
    case Rain:
      p.vy = 190 + random.next() * 120;
      p.vx = 0;
      p.size = 1;
      p.height = 3 + int(std::floor(random.next() * 3));
      break;
    case Sand:
      p.vy = 10 + random.next() * 26;
      p.vx = 90 + random.next() * 90;
      p.size = p.height = 1;
      break;
    case Snow:
      p.vy = 22 + random.next() * 26;
      p.vx = 0;
      p.size = random.next() < .25 ? 2 : 1;
      p.height = p.size;
      break;
    case Ash:
      if (random.next() < .18) {
        p.vy = -(16 + random.next() * 22);
        p.glow = true;
      } else {
        p.vy = 14 + random.next() * 22;
        p.glow = false;
      }
      p.vx = 0;
      p.size = p.glow ? 1 : random.next() < .3 ? 2 : 1;
      p.height = p.size;
      break;
    case Crystal:
      p.vy = 6 + random.next() * 14;
      p.vx = 0;
      p.size = p.height = 1;
      break;
    default:
      p.vy = 8 + random.next() * 18;
      p.vx = 40 + random.next() * 70;
      p.size = p.height = 1;
      break;
    }
    // Deliberately retain glow when leaving ash, as does original recoloca().
  }
  void reset(const World &w, double viewWidth, double viewHeight) {
    *this = Field{};
    random = Rng(w.seed ^ 0x5bf03635u);
    resize(viewWidth, viewHeight);
    for (auto &p : particles) {
      p.x = random.next() * w.width();
      relocate(p, true);
    }
  }
  void resize(double w, double h) {
    if (!std::isfinite(w) || !std::isfinite(h) || w <= 0 || h <= 0 || w > 4096 || h > 4096)
      throw std::runtime_error("Invalid weather viewport");
    width = w;
    height = h;
  }
  void step(const World &w, double dt, double camX, double camY, BiomeMix mix, int limit = 80) {
    if (!std::isfinite(dt) || dt < 0 || !std::isfinite(camX) || !std::isfinite(camY) || limit < 0 ||
        limit > 10000)
      throw std::runtime_error("Invalid weather step");
    cameraX = camX;
    cameraY = camY;
    auto c = blend(mix);
    kind = c.kind;
    t += dt;
    if (t >= next) {
      t = 0;
      active = !active;
      auto range = active ? c.storm : c.calm;
      next = range[0] + random.next() * (range[1] - range[0]);
    }
    intensity += ((active ? 1 : 0) - intensity) * (1 - std::exp(-.35 * dt));
    wind = std::sin(t * .12) * 26 + std::sin(t * .37) * 12;
    count = limit;
    if (intensity < .02)
      return;
    int n = std::min(160, jr(limit * intensity));
    for (int i = 0; i < n; ++i) {
      auto &p = particles[i];
      p.x += (p.vx + wind + (p.glow ? 6 : 0)) * dt;
      p.y += p.vy * dt;
      if (p.y > camY + height + 8 || p.y < camY - 40 || !p.live) {
        p.live = true;
        p.x = camX + random.next() * width;
        relocate(p, false);
        if (p.vy < 0)
          p.y = camY + height + 4;
      }
      if (p.x < 0)
        p.x += w.width();
      else if (p.x >= w.width())
        p.x -= w.width();
    }
  }
  template <class Sink>
  void draw(const World &w, BiomeMix mix, double camX, double camY, Sink sink, int particleLimit = -1) const {
    if(particleLimit< -1||particleLimit>220)throw std::runtime_error("Invalid weather draw limit");
    if (intensity < .02)
      return;
    auto c = blend(mix);
    int n = std::min(160, jr((count ? count : 80) * intensity));
    if(particleLimit>=0)n=std::min(n,particleLimit);
    auto surface = [&](double x) { return w.surface[int(std::floor(wrap(x, w.width()) / TILE))]; };
    for (double sx = 0; sx < width;) {
      double wx = jr(camX) + sx, span = std::min(16 - wrap(wx, 16.), width - sx),
             end = std::min(height, std::max(0., double(jr(surface(wx) - camY + 2))));
      if (end > 0)
        sink(sx, 0., span, end, c.veil, c.alpha * intensity);
      sx += span;
    }
    for (int i = 0; i < n; ++i) {
      const auto &p = particles[i];
      if (!p.live || p.y + p.height > surface(p.x))
        continue;
      double y = jr(p.y - camY);
      if (y < -8 || y > height + 8)
        continue;
      double x = jr(p.x - camX);
      if (x < -8)
        x += w.width();
      else if (x > width + 8)
        x -= w.width();
      if (x < -8 || x > width + 8)
        continue;
      sink(x, y, double(p.size), double(p.height), p.glow ? RGB{255, 154, 74} : c.color, 1.);
    }
  }
};
} // namespace vy::weather

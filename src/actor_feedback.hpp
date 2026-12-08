#pragma once
#include "core.hpp"
#include <array>
namespace vy::feedback {
// boot_trail.js / actor_fx.js 1.6.7. All state owns values, never World pointers.
struct Ink {
  double life, alpha;
  const char *shadow, *edge;
};
inline Ink ink(int t) {
  if (t == 6 || t == 7)
    return {240, .92, "#425673", "#ecfbff"};
  if (t == 4)
    return {35, .78, "#6b473a", "#e0c493"};
  if (t == 1 || t == 2 || t == 8)
    return {100, .7, "#3f392f", "#b49b69"};
  return {60, .41, "#292d37", "#a6a5a2"};
}
struct Mark {
  int x = 0, row = 0, tile = 0, dir = 1, side = 0;
  double end = 0;
};
using Row = std::array<int, 6>;
using Record = std::vector<Row>;
inline bool supported(const World &p, int x, int row, int tile) {
  return row >= 0 && row < p.rows && tile > 0 && p.at(int(std::floor(x / TILE)), row) == tile &&
         !p.at(int(std::floor(x / TILE)), row - 1);
}
inline void validate(const Record &rows, int cols, int height) {
  if (rows.size() > 160)
    throw std::runtime_error("Too many boot marks");
  for (const auto &m : rows)
    if (m[0] < 0 || m[0] >= cols * 16 || m[1] < 0 || m[1] >= height || m[2] < 1 || m[2] > 15 ||
        (m[3] != -1 && m[3] != 1) || m[4] < 0 || m[4] > 1 || m[5] <= 0 ||
        m[5] > int(ink(m[2]).life * 10))
      throw std::runtime_error("Invalid boot mark");
}
struct Trail {
  std::vector<Mark> marks;
  double clock = 0;
  Trail() {
    marks.reserve(160);
  }
  bool stamp(const World &p, double feetX, double feetY, int dir, int side) {
    int row = int(std::floor(feetY / TILE + .5));
    if (std::abs(row * TILE - feetY) > .09)
      return false;
    for (int offset : {4, 0, -5}) {
      int x = int(wrap(std::floor(feetX + dir * offset + .5), p.width()));
      int tile = p.at(x / 16, row);
      if (!supported(p, x, row, tile))
        continue;
      if (marks.size() == 160)
        marks.erase(marks.begin());
      marks.push_back({x, row, tile, dir < 0 ? -1 : 1, side & 1, clock + ink(tile).life});
      return true;
    }
    return false;
  }
  void step(const World &p, double dt) {
    clock += dt;
    marks.erase(std::remove_if(marks.begin(), marks.end(),
                               [&](const Mark &m) {
                                 return m.end <= clock || !supported(p, m.x, m.row, m.tile);
                               }),
                marks.end());
  }
  Record save() const {
    Record out;
    for (const auto &m : marks)
      out.push_back({m.x, m.row, m.tile, m.dir, m.side,
                     std::min(int(ink(m.tile).life * 10),
                              std::max(1, int(std::ceil((m.end - clock) * 10 - 1e-8))))});
    return out;
  }
  void load(const World &p, const Record &rows) {
    validate(rows, p.cols, p.rows);
    marks.clear();
    clock = 0;
    for (const auto &a : rows)
      if (supported(p, a[0], a[1], a[2]))
        marks.push_back({a[0], a[1], a[2], a[3], a[4], a[5] / 10.});
  }
  template <class Sink>
  void draw(const World &p, double cx, double cy, double w, double h, Sink rect) const {
    for (const auto &m : marks) {
      double px = std::floor(wrapDelta(cx, m.x, p.width()) + .5),
             py = std::floor(m.row * TILE - cy + .5);
      if (px < -6 || px > w + 6 || py < -5 || py > h)
        continue;
      auto k = ink(m.tile);
      bool hard = k.alpha < .5;
      double alpha = k.alpha * clamp((m.end - clock) / k.life * 2.5, 0., 1.);
      double x = px + clamp(m.x % 16, 4, 11) - m.x % 16, y = py + 1 + m.side * 2;
      rect(x - 2, y, hard ? 3 : 5, 1, k.shadow, alpha);
      rect(x + (m.dir < 0 ? 2 : -3), y + 1, 2, 1, k.shadow, alpha);
      if (!hard) {
        rect(x + 3 * m.dir, y - 1, 2, 1, k.shadow, alpha);
        rect(x, y + 1, 2, 1, k.shadow, alpha);
      }
      rect(x - 2, y + 2, hard ? 1 : 3, 1, k.edge, alpha);
      if (!hard)
        rect(x + 3 * m.dir, y, 1, 1, k.edge, alpha);
    }
  }
};
struct Dot {
  double x, y, vx, vy, life, max;
  bool hot;
};
struct FX {
  std::vector<Dot> items;
  Rng random{1};
  double residue = 0;
  FX() {
    items.reserve(96);
  }
  void reset(uint32_t seed) {
    items.clear();
    random = Rng(seed ^ 0x28ac70f1u);
    residue = 0;
  }
  // Original Math.random is intentionally replaced with an isolated cosmetic PRNG.
  void dot(double x, double y, double vx, double vy, bool hot = false) {
    if (items.size() == 96)
      items.erase(items.begin());
    double life = hot ? .2 + random.next() * .25 : .34 + random.next() * .48;
    items.push_back({x, y, vx, vy, life, life, hot});
  }
  void dust(double x, double y, int n, double force) {
    for (int i = 0; i < n; ++i) {
      double px = x + (random.next() - .5) * 7, vx = (random.next() - .5) * force,
             vy = -(4 + random.next() * force * .45);
      dot(px, y - 1, vx, vy);
    }
  }
  void jet(double x, double y, double vx, double power, double dt) {
    residue += dt * power * 34;
    while (residue >= 1) {
      --residue;
      double px = x + (random.next() - .5) * 4, dx = vx * .18 + (random.next() - .5) * 9,
             dy = 26 + random.next() * 27;
      dot(px, y, dx, dy, true);
    }
  }
  void step(const World &p, double dt) {
    for (auto &q : items) {
      q.life -= dt;
      q.x = wrap(q.x + q.vx * dt, p.width());
      q.y += q.vy * dt;
      q.vy += dt * (q.hot ? 8 : 52);
    }
    items.erase(std::remove_if(items.begin(), items.end(),
                               [&](const Dot &q) {
                                 return q.life <= 0 || p.at(int(std::floor(q.x / 16)),
                                                            int(std::floor(q.y / 16))) != 0;
                               }),
                items.end());
  }
  template <class Sink> void draw(const World &p, double cx, double cy, Sink rect) const {
    for (const auto &q : items)
      rect(std::floor(wrapDelta(cx, q.x, p.width()) + .5), std::floor(q.y - cy + .5), q.hot ? 1 : 2,
           1, q.hot ? "#a4ece3" : "#b4a891", std::min(.8, q.life / q.max));
  }
};
} // namespace vy::feedback

#pragma once
#include "drill.hpp"
#include "prairie_art.hpp"
#include "world_generation.hpp"
#include <numeric>
namespace vy::heat {
// Additional geology, never part of the revision1 procedural terrain identity.
// Local initial-world recipe only: no inferred galaxy body or rich-world catalogue.
struct Vein {
  int tx = 0, ty = 0, top = 0, prior = 0, variant = 0;
};
struct Record {
  bool enabled = false;
  std::vector<Vein> veins;
};
inline std::vector<Vein> survey(World &w, const std::vector<int16_t> &top, double berth,
                                int baseWidth, const std::vector<int> &old = {}) {
  Rng rng(w.seed ^ 0x78b4c251u);
  std::vector<int> cols(w.cols);
  std::iota(cols.begin(), cols.end(), 0);
  for (int i = w.cols - 1; i > 0; --i)
    std::swap(cols[i], cols[int(std::floor(rng.next() * (i + 1)))]);
  std::vector<bool> used(w.cols);
  for (int x : old)
    if (x >= 0 && x < w.cols)
      used[x] = true;
  std::vector<Vein> out;
  int quota = w.cols > baseWidth ? int(std::ceil(12. * w.cols / baseWidth)) : 12;
  for (int buried = 0; buried < 2; ++buried)
    for (int gap : {4, 2, 0})
      for (int tx : cols) {
        if (int(out.size()) >= quota * (buried + 1))
          break;
        double x = (tx + .5) * TILE;
        if (used[tx] || std::abs(wrapDelta(x, berth, w.width())) < 165 ||
            std::abs(wrapDelta(x, w.spawnX, w.width())) < 140)
          continue;
        bool close = false;
        for (auto q : out)
          if (std::abs(wrapDelta(q.tx, tx, w.cols)) <= gap) {
            close = true;
            break;
          }
        if (close)
          continue;
        int ty = top.at(tx) + (buried ? 1 + tx % 3 : 0), prior = w.at(tx, ty);
        if (!prior || prior >= 9)
          continue;
        w.tiles.at(size_t(ty) * w.cols + tx) = 15;
        used[tx] = true;
        out.push_back({tx, ty, top[tx], prior, tx % 3});
      }
  return out;
}
inline void validate(const Record &r, const generation::Planet &p, double berth) {
  if (!r.enabled) {
    if (!r.veins.empty())
      throw std::runtime_error("Disabled heat has deposits");
    return;
  }
  if (p.options.type != "scorched")
    throw std::runtime_error("Heat needs local scorched recipe");
  World copy = p.world;
  auto expected = survey(copy, p.heights, berth, p.options.baseWidth);
  if (expected.size() != r.veins.size())
    throw std::runtime_error("Invalid heat count");
  for (size_t i = 0; i < expected.size(); ++i) {
    auto a = expected[i], b = r.veins[i];
    if (a.tx != b.tx || a.ty != b.ty || a.top != b.top || a.prior != b.prior ||
        a.variant != b.variant)
      throw std::runtime_error("Invalid heat deposit");
  }
}
inline void install(World &w, const Record &r) {
  for (auto q : r.veins)
    w.tiles.at(size_t(q.ty) * w.cols + q.tx) = 15;
}
inline std::optional<drill::Target> facet(const World &w, const Record &r, double wx, double wy) {
  for (auto q : r.veins) {
    double x = (q.tx + .5) * TILE, y = q.ty * TILE;
    if (w.at(q.tx, q.ty) == 15 && w.surfaceAt(x) == y &&
        std::abs(wrapDelta(x, wx, w.width())) <= 9 && wy >= y - 17 && wy <= y + 4)
      return drill::Target{q.tx, q.ty, 15};
  }
  return {};
}
template <class Emit> void crystal(int variant, double x, double y, Emit emit) {
  prairie::Pen<Emit> p{emit, x, y, 1, variant == 1 ? -1 : 1};
  p.poly({{-11, 2}, {-8, -4}, {-4, -5}, {5, -4}, {11, 0}, {9, 3}, {-5, 4}}, "#55333d");
  p.poly({{-6, -2}, {-8, -12}, {-4, -16}, {1, -13}, {3, -4}, {-1, 1}}, "#78263e");
  p.poly({{-6, -11}, {-3, -14}, {0, -12}, {1, -4}, {-3, -5}}, "#ed574e");
  p.line(-6, -11, -3, -13, "#ffd19a");
  p.line(-4, -9, -3, -5, "#ff926a");
  p.poly({{0, -2}, {3, -9}, {8, -12}, {10, -9}, {6, -2}, {2, 0}}, "#ac3448");
  p.line(4, -8, 8, -10, "#ffad74");
  p.dot(-8, 0, 3, 1, "#e97c63");
}
template <class Emit>
int draw(const World &w, const Record &r, double cx, double cy, double width, double height,
         Emit emit) {
  int count = 0;
  for (auto q : r.veins) {
    double x = jr(wrapDelta(cx, (q.tx + .5) * TILE, w.width())), y = jr(q.ty * TILE - cy);
    if (x < -13 || x > width + 13 || y < -6 || y > height + 20 || w.at(q.tx, q.ty) != 15 ||
        w.surfaceAt((q.tx + .5) * TILE) != q.ty * TILE)
      continue;
    crystal(q.variant, x, y, emit);
    ++count;
  }
  return count;
}
inline void write(std::ostream &o, const Record &r) {
  o << "HEAT16 " << int(r.enabled) << ' ' << r.veins.size() << '\n';
  for (auto q : r.veins)
    o << q.tx << ' ' << q.ty << ' ' << q.top << ' ' << q.prior << ' ' << q.variant << '\n';
}
inline Record read(std::istream &i) {
  std::string tag;
  int enabled, count;
  if (!(i >> tag >> enabled >> count) || tag != "HEAT16" || enabled < 0 || enabled > 1 ||
      count < 0 || count > 4096)
    throw std::runtime_error("Invalid heat record");
  Record r;
  r.enabled = enabled;
  for (int n = 0; n < count; ++n) {
    Vein q;
    if (!(i >> q.tx >> q.ty >> q.top >> q.prior >> q.variant))
      throw std::runtime_error("Truncated heat");
    r.veins.push_back(q);
  }
  return r;
}
} // namespace vy::heat

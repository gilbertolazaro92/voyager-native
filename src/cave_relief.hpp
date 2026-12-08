#pragma once
#include "lighting.hpp"
#include "world_generation.hpp"
#include <optional>
namespace vy::relief {
constexpr int REACH = 7;
enum Face { Bottom, Top, Left, Right, Back };
enum Skin { Blades, Teeth, Rime, Basalt, Sandfold, Schist };
struct Anchor {
  int x = 0, y = 0, f = 0, k = 0, v = 0, mat = 0;
  bool pair = false;
};
struct Eye {
  double x = 0, y = 0;
  bool lamp = false;
  int dir = 1;
};
inline bool host(int tile) {
  return tile > 0 && tile < 9;
}
inline int skin(generation::Biome b, int f) {
  using namespace generation;
  return b == IceWaste || b == Tundra     ? Rime
         : b == HotWaste || b == Volcanic ? Basalt
         : b == Regolith || b == Barren   ? Schist
         : b == Desert                    ? Sandfold
         : f == Top                       ? Teeth
                                          : Blades;
}
inline bool alive(const World &p, const Anchor &q, int part = 0) {
  if (part && !q.pair)
    return false;
  constexpr int mx[] = {0, 0, -1, 1, 0}, my[] = {1, -1, 0, 0, 0};
  bool side = q.f == Left || q.f == Right;
  int x = q.x + (side ? 0 : part), y = q.y + (side ? part : 0);
  return !p.at(x, y) && (q.f == Back || p.at(x + mx[q.f], y + my[q.f]) == q.mat);
}
inline bool sees(const World &p, const Eye &e, double x, double y) {
  double dx = wrapDelta(e.x, x, p.width()), dy = y - e.y, r = std::hypot(dx, dy);
  return r < (e.lamp ? 211 : 142) &&
         (r < 1 || lighting::wallRange(&p, e.x, e.y, dx / r, dy / r, r) >= r - .01);
}
struct Part {
  Anchor anchor;
  int part = 0;
  double x = 0, y = 0, alpha = 0;
};
struct Field {
  bool enabled = false;
  size_t count = 0;
  std::vector<std::vector<Anchor>> cols;
  // Only the immutable natural map enters this builder. No miner-created tunnel can be seeded.
  void build(const World &p, const std::vector<float> &crust,
             const std::vector<generation::Biome> &biomes, bool allow) {
    enabled = allow;
    count = 0;
    cols.clear();
    if (!allow)
      return;
    int w = p.cols, h = p.rows;
    if (w < 1 || h < 2 || p.original.size() != size_t(w) * h || crust.size() != size_t(w) ||
        biomes.size() != size_t(w))
      throw std::runtime_error("Invalid natural relief source");
    cols.resize(w);
    const auto &raw = p.original;
    std::vector<uint8_t> mask(raw.size());
    std::array<std::vector<int>, 32> trays;
    auto near = [&](int k, int f) {
      return f == Bottom ? k + w
             : f == Top  ? k - w
             : f == Left ? (k % w == 0 ? k + w - 1 : k - 1)
                         : (k % w == w - 1 ? k - w + 1 : k + 1);
    };
    for (int x = 0; x < w; ++x)
      for (int y = std::max(0, int(std::floor(crust[x] / TILE)) + 1); y < h - 1; ++y) {
        int k = y * w + x;
        if (raw[k])
          continue;
        mask[k] = 1;
        bool edge = host(raw[k + w]) || (y > 0 && host(raw[k - w])) || host(raw[near(k, Left)]) ||
                    host(raw[near(k, Right)]);
        // JS bitwise xor produces a signed int32 before entering the source hash2.
        int tray = (edge ? 0 : 16) +
                   std::min(15, int(std::floor(hash2(x, y, int32_t(p.seed ^ 0x67b4ae3u)) * 16)));
        trays[tray].push_back(k);
      }
    // The diamond is bounded by reach7. A vector also safely handles very narrow wrapped worlds.
    std::vector<int> wave;
    wave.reserve(1 + 2 * REACH * (REACH + 1));
    auto add = [&](int k) {
      if (k >= 0 && k < int(mask.size()) && (mask[k] & 5) == 1) {
        mask[k] |= 6;
        wave.push_back(k);
      }
    };
    for (const auto &tray : trays)
      for (int k : tray) {
        if (mask[k] & 2)
          continue;
        int x = k % w, y = k / w,
            val = int(std::floor(hash2(x, y, int32_t(p.seed ^ 0x4519bc7u)) * 65536)), f = Back;
        std::array<int, 4> sides = val & 1 ? std::array<int, 4>{Top, Bottom, Left, Right}
                                           : std::array<int, 4>{Bottom, Top, Right, Left};
        for (int side : sides) {
          int n = near(k, side);
          if (n >= 0 && n < int(raw.size()) && host(raw[n])) {
            f = side;
            break;
          }
        }
        int mat = f == Back ? 0 : raw[near(k, f)],
            ext = f == Left || f == Right ? k + w : near(k, Right);
        bool pair =
            ext < int(mask.size()) && (mask[ext] & 1) && (f == Back || raw[near(ext, f)] == mat);
        cols[x].push_back({x, y, f, skin(biomes[x], f), (val >> 4) & 7, mat, pair});
        ++count;
        wave.clear();
        add(k);
        size_t i = 0;
        for (int d = 0; d < REACH; ++d) {
          size_t end = wave.size();
          if (i == end)
            break;
          for (; i < end; ++i) {
            int u = wave[i];
            add(u - w);
            add(u + w);
            add(near(u, Left));
            add(near(u, Right));
          }
        }
        for (int u : wave)
          mask[u] &= uint8_t(~4);
      }
  }
  template <class Emit>
  int visible(const World &p, const std::optional<Eye> &eye, double cx, double cy, double w,
              double h, Emit emit) const {
    if (!eye || !enabled || cols.size() != size_t(p.cols) || !count)
      return 0;
    const auto &e = *eye;
    double r = e.lamp ? 211 : 142, centre = cx + w / 2,
           ex = centre + wrapDelta(centre, e.x, p.width());
    int first = int(std::floor(std::max(cx, ex - r) / TILE)) - 1,
        last = int(std::floor(std::min(cx + w, ex + r) / TILE));
    double top = std::max(cy, e.y - r) - 2 * TILE, bot = std::min(cy + h, e.y + r);
    int n = 0;
    for (int i = first; i <= last; ++i)
      for (const auto &q : cols[wrapi(i, p.cols)]) {
        if (q.y * TILE < top || q.y * TILE > bot || !alive(p, q))
          continue;
        bool side = q.f == Left || q.f == Right;
        for (int j = 0; j <= (q.pair ? 1 : 0); ++j) {
          if (j && !alive(p, q, j))
            continue;
          double x = i * TILE + (side ? 0 : j * TILE), y = q.y * TILE + (side ? j * TILE : 0),
                 tx = x + (q.f == Left    ? 4
                           : q.f == Right ? 12
                                          : 8),
                 ty = y + (q.f == Bottom ? 12
                           : q.f == Top  ? 4
                                         : 8);
          if (x + TILE <= cx || x >= cx + w || y + TILE <= cy || y >= cy + h || !sees(p, e, tx, ty))
            continue;
          double light = e.lamp ? lighting::catchesLight(&p, {e.x, e.y}, e.dir,
                                                         e.x + wrapDelta(e.x, tx, p.width()), ty)
                                : 0;
          emit(Part{q, j, double(jr(x - cx)), double(jr(y - cy)),
                    std::min(1., (q.f == Back ? .7 : .9) + light * .35)});
          ++n;
        }
      }
    return n;
  }
};
// Three16x16 atlas cells per skin/face/variant: single, pair first, pair second.
inline int atlasSlot(const Anchor &q, int part) {
  return ((q.k * 5 + q.f) * 8 + q.v) * 3 + (q.pair ? 1 + part : 0);
}
} // namespace vy::relief

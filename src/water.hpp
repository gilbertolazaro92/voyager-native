#pragma once
#include "frost.hpp"
#include "world_generation.hpp"
#include <climits>
#include <list>
#include <map>
#include <sstream>
namespace vy::water {
// Insertion-ordered Set: copy reconstructs iterators, move preserves list nodes.
struct Queue {
  std::list<int> order;
  std::map<int, std::list<int>::iterator> index;
  Queue() = default;
  Queue(const Queue &o) {
    for (int k : o.order)
      add(k);
  }
  Queue(Queue &&) = default;
  Queue &operator=(const Queue &o) {
    if (this != &o) {
      Queue q(o);
      *this = std::move(q);
    }
    return *this;
  }
  Queue &operator=(Queue &&) = default;
  void add(int k) {
    if (!index.count(k)) {
      order.push_back(k);
      index.emplace(k, std::prev(order.end()));
    }
  }
  void erase(int k) {
    auto i = index.find(k);
    if (i != index.end()) {
      order.erase(i->second);
      index.erase(i);
    }
  }
  bool empty() const {
    return order.empty();
  }
  size_t size() const {
    return order.size();
  }
};
struct Flow {
  bool enabled = false, lava = false;
  Flow *other = nullptr; // Borrowed only during PairScope; never retained/copied in stored state.
  uint32_t seed = 0;
  int w = 0, h = 0, phase = 0;
  std::map<int, int> cells;
  Queue active, cellOrder;
  Frost frost;
  std::vector<int> rows;
  explicit Flow(const World &p, bool on = true)
      : enabled(on), seed(p.seed), w(p.cols), h(p.rows), rows(h) {}
  Flow() = default;
  int at(int k) const {
    auto i = cells.find(k);
    return i == cells.end() ? 0 : i->second;
  }
  int side(int k, int d) const {
    int x = k % w;
    return d < 0 ? (x ? k - 1 : k + w - 1) : (x == w - 1 ? k - w + 1 : k + 1);
  }
  bool open(const World &p, int k) const {
    return k >= 0 && k < w * h && !p.tiles[k] && !frost.locked.count(k) &&
           !(other && other->cells.count(k));
  }
  int space(const World &p, int k) const {
    return open(p, k) ? 16 - at(k) : 0;
  }
  void put(int k, int n, const World *p = nullptr) {
    bool had = cells.count(k);
    if (n) {
      cells[k] = n;
      if (!had) {
        ++rows[k / w];
        cellOrder.add(k);
      }
    } else if (had) {
      cells.erase(k);
      active.erase(k);
      cellOrder.erase(k);
      --rows[k / w];
    }
    if (p)
      frost.changed(*this, *p, k, n);
  }
  void wake(int k) {
    if (at(k) && !frost.locked.count(k))
      active.add(k);
  }
  void around(int k) {
    wake(k);
    wake(k - w);
    wake(k + w);
    wake(side(k, -1));
    wake(side(k, 1));
  }
  void opened(const World &p, int k) {
    if (cells.empty())
      return;
    around(k);
    for (int row : {k, k - w})
      if (open(p, row))
        for (int d : {-1, 1}) {
          int id = row;
          for (int j = 0; j < std::min(24, w - 1); ++j) {
            id = side(id, d);
            if (!open(p, id))
              break;
            wake(id);
          }
        }
  }
  void wakeFilm(const World &p, int k) {
    if (!open(p, k) || !rows[k / w])
      return;
    for (int d : {-1, 1}) {
      int id = k;
      for (int j = 0; j < std::min(w - 1, 24); ++j) {
        id = side(id, d);
        if (!open(p, id))
          break;
        if (at(id) == 1)
          wake(id);
      }
    }
  }
  void move(const World &p, int a, int b, int n) {
    if (!n || a == b)
      return;
    if (lava)
      n = std::min(n, b == a + w ? 4 : 2);
    put(a, at(a) - n, &p);
    put(b, at(b) + n, &p);
    around(a);
    around(b);
    if (other && !at(a)) {
      int row = a / w;
      bool nearby = false;
      for (int j = std::max(0, row - 1); j <= std::min(h - 1, row + 1); ++j)
        nearby = nearby || other->rows[j];
      if (nearby)
        other->opened(p, a);
    }
    if (b == a + w && !at(a)) {
      wakeFilm(p, a);
      wakeFilm(p, a - w);
    }
  }
  void visit(const World &p, int k) {
    int n = at(k);
    if (!n || frost.locked.count(k))
      return;
    int below = k + w, fall = space(p, below);
    if (fall) {
      move(p, k, below, std::min(n, fall));
      return;
    }
    int dir = (k & 1) ? 1 : -1, a = side(k, dir), b = side(k, -dir), an = open(p, a) ? at(a) : 16,
        bn = open(p, b) ? at(b) : 16;
    if (an < 16 && space(p, a + w)) {
      move(p, k, a, std::min(n, 16 - an));
      return;
    }
    if (bn < 16 && space(p, b + w)) {
      move(p, k, b, std::min(n, 16 - bn));
      return;
    }
    int low = std::min(an, bn);
    if (n - low >= 2) {
      move(p, k, an == low ? a : b, (n - low) >> 1);
      return;
    }
    if (n == 16 && low == 16)
      return;
    int lo = k, hi = k, ln = n, hn = n, drain = -1, best = 25, firstDry = -1;
    for (int d : {dir, -dir}) {
      int id = k, dry = -1;
      for (int j = 1; j <= std::min(24, w - 1); ++j) {
        id = side(id, d);
        if (!open(p, id))
          break;
        int v = at(id);
        if (dry < 0) {
          if (v < ln) {
            ln = v;
            lo = id;
          }
          if (v > hn) {
            hn = v;
            hi = id;
          }
          if (!v)
            dry = id;
        }
        if (space(p, id + w)) {
          if (j < best) {
            best = j;
            drain = id;
            firstDry = dry;
          }
          break;
        }
        if (dry >= 0 && n > 1)
          break;
      }
    }
    if (drain >= 0) {
      int dest = firstDry >= 0 ? firstDry : (space(p, drain) ? drain : drain + w);
      move(p, k, dest, std::min(n, space(p, dest)));
      return;
    }
    if (hn - ln >= 2)
      move(p, hi, lo, (hn - ln) >> 1);
  }
  int tick(const World &p, int cap = 48) {
    cap = clamp(cap, 0, 48);
    std::array<int, 48> batch{};
    int n = 0;
    while (n < cap && !active.empty()) {
      int id = active.order.front();
      batch[n++] = id;
      active.erase(id);
    }
    for (int i = 0; i < n; ++i)
      visit(p, batch[i]);
    return n;
  }
  int step(const World &p, int cap = 48) {
    if (active.empty()) {
      phase = 0;
      return 0;
    }
    if (++phase < (lava ? 24 : 4))
      return 0;
    phase = 0;
    return tick(p, cap);
  }
  int mass() const {
    int n = 0;
    for (auto q : cells)
      n += q.second;
    return n;
  }
  void validate(const World &p) const {
    if (seed != p.seed || w != p.cols || h != p.rows || phase < 0 || phase >= (lava ? 24 : 4) ||
        rows.size() != size_t(h) || (!enabled && (!cells.empty() || !active.empty() || phase)))
      throw std::runtime_error("Invalid water identity/phase");
    std::vector<int> count(h);
    for (auto [k, n] : cells) {
      if (k < 0 || k >= w * h || p.tiles[k] || n < 1 || n > 16)
        throw std::runtime_error("Invalid water cell");
      ++count[k / w];
    }
    if (count != rows)
      throw std::runtime_error("Invalid water row index");
    for (int k : active.order)
      if (!cells.count(k))
        throw std::runtime_error("Invalid water queue");
    if (active.order.size() != active.index.size())
      throw std::runtime_error("Invalid water queue index");
  }
};
#include "frost_logic.hpp"
// A temporary, non-owning link. No pointer survives a simulation operation, copy or planet swap.
struct PairScope {
  Flow &a;
  Flow &b;
  PairScope(Flow &water, Flow &lava) : a(water), b(lava) {
    a.other = &b;
    b.other = &a;
  }
  ~PairScope() {
    a.other = nullptr;
    b.other = nullptr;
  }
  PairScope(const PairScope &) = delete;
  PairScope &operator=(const PairScope &) = delete;
};
inline int stepLiquids(const World &w, Flow &a, Flow &b) {
  PairScope link(a, b);
  int reserve = b.phase + 1 >= 24 ? std::min(24, int(b.active.size())) : 0;
  int visited = a.step(w, 48 - reserve);
  return visited + b.step(w, 48 - visited);
}
inline void openedLiquids(const World &w, Flow &a, Flow &b, int k) {
  PairScope link(a, b);
  a.opened(w, k);
  b.opened(w, k);
}
inline void validateLiquids(const World &w, const Flow &a, const Flow &b) {
  a.validate(w);
  b.validate(w);
  if (a.lava || !b.lava || a.other || b.other || b.frost.enabled || !b.frost.locked.empty() ||
      !b.frost.cols.empty())
    throw std::runtime_error("Invalid liquid kinds/link/frost");
  for (auto [k, n] : b.cells)
    if (a.cells.count(k))
      throw std::runtime_error("Overlapping liquids");
}
// Original warm/cold branches of naturalPools; exclusions are explicit real scene coordinates.
inline Flow pools(const generation::Planet &p, const std::vector<std::pair<double, double>> &zones,
                  double shipX, double doorFoot, bool shores = false, bool cold = false,
                  std::optional<Flow> existing = {}, bool hot = false) {
  auto &w = p.world;
  Flow f = existing ? std::move(*existing) : Flow(w);
  f.lava = hot;
  std::vector<bool> allowed(w.cols, true), used(w.cols);
  for (int x = 0; x < w.cols; ++x) {
    allowed[x] = hot ? p.biomes[x] == generation::HotWaste
                 : cold
                     ? (p.biomes[x] == generation::Tundra || p.biomes[x] == generation::IceWaste)
                     : (p.biomes[x] == generation::Prairie || p.biomes[x] == generation::Template);
    for (auto z : zones)
      if (std::abs(wrapDelta(z.first, (x + .5) * 16, w.width())) <= z.second * 16)
        allowed[x] = false;
  }
  for (auto t : p.trees)
    if (!t.cut)
      allowed[int(t.x / 16)] = false;
  struct Pool {
    int wall, top, n;
    double dist, rank;
  };
  std::vector<Pool> legacy, more;
  int cap = cold && p.options.type == "garden"
                ? 1
                : std::max(1, std::min(3, int(std::ceil(w.cols / 256.)))),
      bonus = std::min(3, std::max(0, (w.cols - p.options.baseWidth) / 96));
  double foot = zones.at(1).first + wrapDelta(shipX, doorFoot, w.width()) - 18;
  for (int wall = 0; wall < w.cols; ++wall)
    for (int top = p.heights[wall]; top < p.heights[(wall + 1) % w.cols]; ++top) {
      int n = 0, tiles = 0, deep = 0;
      double dist = INFINITY;
      for (int j = 1; j <= 41; ++j) {
        int x = (wall + j) % w.cols, d = p.heights[x] - top;
        if (d <= 0)
          break;
        if (d > 6 || !allowed[x] || !w.at(x, top + d)) {
          n = 0;
          break;
        }
        ++n;
        tiles += d;
        deep = std::max(deep, d);
        dist = std::min(dist, std::abs(wrapDelta(foot, (x + .5) * 16, w.width())) / 16);
      }
      if (n < 2 || n > 40)
        continue;
      uint32_t salt = uint32_t(wall + 1) * 2654435761u ^ w.seed;
      Pool q{wall, top, n, dist, double(std::min(tiles, 28) + deep * 2) + (salt % 101) * .016};
      if (n >= 3 && n <= 24 && tiles >= 5 && deep <= 4)
        legacy.push_back(q);
      more.push_back(q);
    }
  int count = 0;
  double nearest = INFINITY;
  auto install = [&](Pool q, bool extra) {
    for (int i = -3; i <= q.n + 4; ++i)
      if (used[wrapi(q.wall + i, w.cols)])
        return false;
    if (extra)
      for (int j = 1; j <= q.n; ++j) {
        int x = wrapi(q.wall + j, w.cols);
        for (int y = q.top; y < p.heights[x]; ++y) {
          if (w.at(x, y))
            return false;
          for (int k : {wrapi(x - 1, w.cols), wrapi(x + 1, w.cols)})
            if (y >= p.heights[k] && !w.at(k, y))
              return false;
        }
      }
    for (int i = 1; i <= q.n; ++i) {
      int x = (q.wall + i) % w.cols;
      used[x] = true;
      for (int y = q.top; y < p.heights[x]; ++y)
        if (!w.at(x, y))
          f.put(y * w.cols + x, 16);
    }
    ++count;
    nearest = std::min(nearest, q.dist);
    return true;
  };
  auto volume = [](Pool a, Pool b) {
    return a.rank != b.rank ? a.rank > b.rank : a.wall != b.wall ? a.wall < b.wall : a.top < b.top;
  };
  std::sort(legacy.begin(), legacy.end(), volume);
  for (auto q : legacy) {
    install(q, false);
    if (count >= cap)
      break;
  }
  if (!shores && !bonus)
    return f;
  int limit = cold && p.options.type == "garden"
                  ? 1 + std::min(1, bonus)
                  : std::min(4, std::max(1, int(std::ceil(w.cols / 200.)))) + bonus;
  if ((bonus || nearest > 48) && count < limit) {
    std::sort(more.begin(), more.end(), [&](Pool a, Pool b) {
      int x = int(std::floor(a.dist / 16)), y = int(std::floor(b.dist / 16));
      return x != y ? x < y : volume(a, b);
    });
    for (auto q : more) {
      install(q, true);
      if (count >= limit || (!bonus && nearest <= 48))
        break;
    }
  }
  return f;
}
inline Medium sample(const World &p, const Flow &f, const Player &a, bool aboard = false) {
  Medium m;
  if (aboard || f.cells.empty())
    return m;
  constexpr double EPS = 1e-7;
  double half = a.w / 2, left = a.x - half, right = a.x + half, boots = a.y;
  int axis = int(std::floor(a.x / 16));
  double floor = std::round(boots / 16) * 16;
  if (a.onGround && std::abs(floor - boots) < .021 && p.at(axis, int(floor / 16)))
    boots = floor;
  double head = boots - a.h, area = 0;
  int ya = std::max(0, int(std::floor(head / 16))),
      yb = std::min(f.h - 1, int(std::floor(boots / 16)));
  for (int col = int(std::floor(left / 16)); col <= int(std::floor((right - EPS) / 16)); ++col) {
    double overlap = std::min(right, (col + 1) * 16.) - std::max(left, col * 16.);
    if (overlap <= 0)
      continue;
    int x = wrapi(col, f.w);
    double edge = boots;
    for (int y = yb; y >= ya; --y) {
      if (!f.rows[y])
        continue;
      int n = f.at(y * f.w + x);
      if (!n || f.frost.locked.count(y * f.w + x))
        continue;
      double bottom = (y + 1) * 16, top = bottom - n, hi = std::min(boots, bottom),
             lo = std::max(head, top);
      if (f.lava && boots >= top && head < bottom)
        m.hot = true;
      if (hi <= lo)
        continue;
      area += overlap * (hi - lo);
      if (col == axis && hi >= edge - EPS && lo < edge)
        edge = lo;
    }
    if (col == axis)
      m.depth = boots - edge;
  }
  m.fill = clamp(area / (a.w * a.h), 0., 1.);
  if (f.lava)
    m.lava = m.fill;
  else
    m.water = m.fill;
  m.deep = m.depth >= 48;
  return m;
}
inline Medium sampleLiquids(const World &p, const Flow &w, const Flow &l, const Player &a,
                            bool aboard = false) {
  auto m = sample(p, w, a, aboard), hot = sample(p, l, a, aboard);
  m.lava = hot.lava;
  m.hot = hot.hot;
  m.depth = std::max(m.depth, hot.depth);
  m.fill = clamp(m.water + m.lava, 0., 1.);
  m.deep = m.depth >= 48;
  return m;
}
template <class Emit>
void draw(const Flow &f, double cx, double cy, double width, double height, double time,
          Emit emit) {
  if (f.cells.empty())
    return;
  int x0 = int(std::floor(cx / 16)), x1 = int(std::ceil((cx + width) / 16)),
      y0 = std::max(0, int(std::floor(cy / 16))),
      y1 = std::min(f.h, int(std::ceil((cy + height) / 16))), phase = int(std::floor(time * 2));
  for (int y = y0; y < y1; ++y) {
    if (!f.rows[y])
      continue;
    int bot = int(std::floor((y + 1) * 16 - cy + .5));
    for (int i = x0; i < x1; ++i) {
      int x = wrapi(i, f.w), k = y * f.w + x, n = f.at(k);
      if (!n || f.frost.locked.count(y * f.w + x))
        continue;
      int px = int(std::floor(i * 16 - cx + .5)), py = bot - n;
      bool covered = n == 16 && f.at(k - f.w) > 0;
      emit(px, py, 16, n, covered ? "#205d77" : "#318b9f", covered ? .73 : .66);
      if (!covered) {
        emit(px, py, 16, 1, "#9dd7d5", 1.);
        if (n > 2)
          emit(px + (x * 7 + phase) % 11, py + 1, 4, 1, "#c5edd9", .78);
      }
      if (n > 6 && (x + y) % 3 == 0)
        emit(px + (x + y) % 8 + 2, bot - 4, 4, 1, "#7ec9cb", .33);
    }
  }
}
inline void write(std::ostream &o, const Flow &f) {
  o << (f.lava ? "LAVA20 " : "WATER17 ") << int(f.enabled) << ' ' << f.seed << ' ' << f.w << ' '
    << f.h << ' ' << f.phase << ' ' << f.mass() << ' ' << f.cells.size() << ' ' << f.active.size()
    << '\n';
  for (auto [k, n] : f.cells)
    o << k << ' ' << n << '\n';
  for (int k : f.active.order)
    o << k << ' ';
  o << '\n';
}
inline Flow read(std::istream &i, const World &p, bool hot = false) {
  std::string tag;
  Flow f(p);
  f.lava = hot;
  int enabled, mass, n, q;
  if (!(i >> tag >> enabled >> f.seed >> f.w >> f.h >> f.phase >> mass >> n >> q) ||
      tag != (hot ? "LAVA20" : "WATER17") || enabled < 0 || enabled > 1 || n < 0 ||
      n > p.cols * p.rows || q < 0 || q > n || mass < 0 || mass > 16 * p.cols * p.rows ||
      f.w != p.cols || f.h != p.rows)
    throw std::runtime_error("Invalid water header");
  f.enabled = enabled;
  int previous = -1;
  for (int j = 0; j < n; ++j) {
    int k, v;
    if (!(i >> k >> v) || k <= previous || k < 0 || k >= p.cols * p.rows || v < 1 || v > 16)
      throw std::runtime_error("Invalid water cells");
    f.put(k, v);
    previous = k;
  }
  for (int j = 0; j < q; ++j) {
    int k;
    if (!(i >> k) || !f.at(k) || f.active.index.count(k))
      throw std::runtime_error("Invalid water queue");
    f.active.add(k);
  }
  if (f.mass() != mass)
    throw std::runtime_error("Invalid water mass");
  f.validate(p);
  return f;
}
} // namespace vy::water

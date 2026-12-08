#pragma once
#include "inventory.hpp"
#include "ship_surface.hpp"
#include "water.hpp"
#include <deque>
namespace vy::recovery {
struct Point {
  double x = 0, y = 0;
  bool operator==(const Point &o) const {
    return x == o.x && y == o.y;
  }
};
struct Vital {
  bool enabled = false;
  double health = 100, grace = 0, fall = 0;
  static int damage(double distance) {
    double tiles = distance / 16;
    return tiles < 7.95 ? 0 : int(std::floor(5 + 2 * std::max(0., tiles - 8) + .5));
  }
  int hit(double distance) {
    int n = damage(distance);
    if (enabled && !grace)
      health = std::max(0., health - n);
    return n;
  }
  void validate(const suit::Capabilities&caps={}) const {
    if (!std::isfinite(health) || health < 0 || health > caps.maxHealth() || !std::isfinite(grace) ||
        grace < 0 || grace > 3 || !std::isfinite(fall) || std::abs(fall) >= 1e7)
      throw std::runtime_error("Invalid EVA vital state for capabilities");
  }
};
struct Row {
  uint64_t id = 0;
  Point fall;
  double depth = 0;
  std::string kind = "surface";
  std::optional<Point> anchor;
  std::vector<ItemStack> load;
};
struct State {
  bool enabled = false;
  uint64_t serial = 0, selected = 0;
  std::vector<Row> rows;
  // 0 live,1 lost,2 sync. Native save explicitly preserves both phases.
  int phase = 0;
  double time = 0;
  std::optional<Row> echo;
  double echoTime = 0, retry = 0;
  void validate(double width, double height) const {
    if (serial >= 9007199254740991ull || rows.size() > 4096 || phase < 0 || phase > 2 ||
        !std::isfinite(time) || time < 0 ||
        time >= (phase == 1   ? 1.3
                 : phase == 2 ? .8
                              : 1) ||
        (!phase && time != 0))
      throw std::runtime_error("Invalid return cycle");
    uint64_t prev = 0;
    bool found = !selected;
    for (const auto &q : rows) {
      Inventory inv;
      inv.slots = q.load;
      auto point = [&](Point p) {
        return std::isfinite(p.x) && std::isfinite(p.y) && p.x >= 0 && p.x < width && p.y >= 0 &&
               p.y <= height;
      };
      if (q.id <= prev || q.id > serial || !point(q.fall) || !std::isfinite(q.depth) ||
          q.depth < 0 || q.depth > height / 16 ||
          !(q.kind == "surface" || q.kind == "air" || q.kind == "cave" || q.kind == "water" ||
            q.kind == "lava") ||
          q.load.size() != 16 || !inv.valid() || !inv.used() || (q.anchor && !point(*q.anchor)))
        throw std::runtime_error("Invalid sealed recovery load");
      prev = q.id;
      found = found || selected == q.id;
    }
    if (!found || (!enabled && (!rows.empty() || serial || selected || phase)))
      throw std::runtime_error("Invalid return selection/absence");
  }
  Row *get(uint64_t id) {
    for (auto &q : rows)
      if (q.id == id)
        return &q;
    return nullptr;
  }
  const Row *get(uint64_t id) const {
    for (auto &q : rows)
      if (q.id == id)
        return &q;
    return nullptr;
  }
};
// Both halves are a single continuation transaction; no active suit without recovery.
inline void requirePair(const State &s, const Vital &v, const Inventory *bag = nullptr, const suit::Capabilities&caps={}) {
  if (s.enabled != v.enabled ||
      (s.phase == 1   ? v.health != 0
       : s.phase == 2 ? v.health != caps.maxHealth()
                      : v.health <= 0) ||
      (s.phase && bag && bag->used()))
    throw std::runtime_error("Incoherent recovery/vital/load transaction");
}
struct Context {
  const World &w;
  const water::Flow &water;
  const std::vector<float> &crust;
  double doorX, doorY, height = 49.6;
  const water::Flow *lava = nullptr;
  double ice(int col) const {
    auto q = w.iceCaps.find(wrapi(col, w.cols));
    return q == w.iceCaps.end() ? INFINITY : q->second.first;
  }
  double depth(Point p) const {
    return std::max(
        0., std::floor((p.y - crust.at(wrapi(int(std::floor(p.x / 16)), w.cols))) / 16 + .5));
  }
  bool safe(Point a, bool arrival = false) const {
    if (!std::isfinite(a.x + a.y) || a.y <= 0 || a.y > w.height())
      return false;
    int row = int(std::floor(a.y / 16 + .5));
    for (int i = int(std::floor((a.x - 8 + .0001) / 16));
         i <= int(std::floor((a.x + 8 - .0001) / 16)); ++i)
      if (!(std::abs(a.y - row * 16) < .001 && w.at(i, row)) && std::abs(ice(i) - a.y) > .001)
        return false;
    if (occupied(w, a.x, a.y, 16, height))
      return false;
    for (int j = std::max(0, int(std::floor((a.y - height) / 16)));
         j <= std::min(w.rows - 1, int(std::floor(a.y / 16))); ++j)
      for (int i = int(std::floor((a.x - 8 + .0001) / 16));
           i <= int(std::floor((a.x + 8 - .0001) / 16)); ++i) {
        int k = j * w.cols + wrapi(i, w.cols);
        int hot = lava ? lava->at(k) : 0;
        if (hot && a.y >= (j + 1) * 16 - hot - .0001)
          return false;
        int n = water.at(k);
        if (n && a.y > (j + 1) * 16 - n + .0001)
          return false;
      }
    return arrival ||
           !(std::abs(wrapDelta(a.x, doorX, w.width())) < 29 && std::abs(a.y - doorY) < 38);
  }
  std::optional<Point> shore(Point from, bool arrival = false) const {
    double score = INFINITY;
    std::optional<Point> best;
    int c = wrapi(int(std::floor(from.x / 16)), w.cols);
    for (int d = 0; d <= int(std::ceil(w.cols / 2.)); ++d) {
      if (std::pow(std::max(0, d - 1) * 16., 2) > score)
        break;
      for (int sign : {-1, 1}) {
        if (!d && sign == 1)
          continue;
        int col = wrapi(c + sign * d, w.cols);
        Point p{(col + .5) * 16, std::min(w.surfaceAt((col + .5) * 16), ice(col))};
        double dd = wrapDelta(from.x, p.x, w.width()),
               k = dd * dd + (from.y - p.y) * (from.y - p.y);
        if (k >= score || !safe(p, arrival))
          continue;
        score = k;
        best = p;
      }
    }
    return best;
  }
  std::optional<Point> anchor(Point from, double fallDepth) const {
    int cy = clamp(int(std::floor(from.y / 16 + .5)), 1, w.rows),
        cx = wrapi(int(std::floor(from.x / 16)), w.cols);
    double lid = ice(cx);
    if (std::abs(lid - from.y) < .04 && safe({from.x, lid}))
      return Point{wrap(from.x, w.width()), lid};
    double orig = std::floor(from.y / 16 + .5) * 16;
    if (std::abs(orig - from.y) < .04 && safe({from.x, orig}))
      return Point{wrap(from.x, w.width()), orig};
    std::vector<uint8_t> seen(size_t(w.cols) * (w.rows + 1));
    std::vector<int> queue;
    size_t head = 0;
    auto add = [&](int x, int y) {
      if (y < 1 || y > w.rows)
        return;
      x = wrapi(x, w.cols);
      int k = y * w.cols + x;
      if (seen[k])
        return;
      seen[k] = 1;
      if (!occupied(w, (x + .5) * 16, y * 16, 16, height))
        queue.push_back(k);
    };
    add(cx, cy);
    if (queue.empty())
      add(cx, clamp(int(std::floor(from.y / 16)), 1, w.rows));
    if (queue.empty())
      add(cx, clamp(int(std::ceil(from.y / 16)), 1, w.rows));
    if (queue.empty() && from.y < 16)
      add(cx, 1);
    bool cave = fallDepth >= 2;
    std::optional<Point> alternate;
    while (head < queue.size()) {
      size_t end = queue.size();
      std::optional<Point> best, other;
      double bd = INFINITY, od = INFINITY;
      while (head < end) {
        int k = queue[head++], x = k % w.cols, y = k / w.cols;
        double iceY = ice(x);
        Point p{(x + .5) * 16, iceY >= y * 16 && iceY < (y + 1) * 16 ? iceY : y * 16.};
        if (safe(p)) {
          double dx = wrapDelta(from.x, p.x, w.width()),
                 d = dx * dx + (from.y - p.y) * (from.y - p.y);
          if ((depth(p) >= 2) == cave) {
            if (d < bd) {
              bd = d;
              best = p;
            }
          } else if (d < od) {
            od = d;
            other = p;
          }
        }
        add(x, y + 1);
        add(x - 1, y);
        add(x + 1, y);
        add(x, y - 1);
      }
      if (best)
        return best;
      if (!alternate && other)
        alternate = other;
    }
    return alternate ? alternate : shore(from);
  }
  bool reachable(const Player &p, const Row &q, bool free) const {
    if (!free || !q.anchor)
      return false;
    auto b = *q.anchor;
    double dx = wrapDelta(p.x, b.x, w.width()), dy = b.y - p.y;
    if (std::abs(dx) > 28 || std::abs(dy) > 27 || std::hypot(dx, dy) > 33 || !safe(b))
      return false;
    for (int i = 1; i <= 8; ++i)
      if (w.at(int(std::floor((p.x + dx * i / 8) / 16)),
               int(std::floor((p.y - 10 + dy * i / 8) / 16))))
        return false;
    return true;
  }
};
struct Plan {
  std::vector<ItemStack> slots;
  int missing = 0;
};
inline Plan plan(const Inventory &bag, const Row &q) {
  Plan p{bag.slots, 0};
  if (!bag.used()) {
    p.slots = q.load;
    return p;
  }
  for (auto a : q.load) {
    if (!a)
      continue;
    int n = a.n;
    for (bool same : {true, false})
      for (auto &b : p.slots) {
        if (!n || !b || b.id != a.id || (b.favorite == a.favorite) != same)
          continue;
        int put = std::min(n, 64 - b.n);
        if (put) {
          b.n += put;
          n -= put;
          if (a.favorite)
            b.favorite = true;
        }
      }
    if (n) {
      auto i = std::find_if(p.slots.begin(), p.slots.end(), [](auto b) { return !b; });
      ItemStack stack{a.id, n, a.favorite};
      if (i == p.slots.end())
        p.slots.push_back(stack);
      else
        *i = stack;
    }
  }
  p.missing = std::max(0, int(p.slots.size()) - 16);
  return p;
}
inline bool seal(State &s, Inventory &bag, const Context &c, const Player &p) {
  if (!s.enabled || s.phase)
    return false;
  if (bag.used()) {
    if (s.serial >= 9007199254740990ull || s.rows.size() >= 4096)
      throw std::runtime_error("Recovery ledger capacity reached; load preserved");
    Point fall{p.x, p.y};
    double d = c.depth(fall);
    Row q{s.serial + 1,
          fall,
          d,
          c.lava && water::sample(c.w, *c.lava, p).hot ? "lava"
          : water::sample(c.w, c.water, p).deep        ? "water"
          : d >= 2                                     ? "cave"
          : !p.onGround                                ? "air"
                                                       : "surface",
          c.anchor(fall, d),
          bag.slots};
    s.rows.push_back(std::move(q));
    s.serial = s.selected = s.rows.back().id;
    std::fill(bag.slots.begin(), bag.slots.end(), ItemStack{});
    ++bag.stockEpoch;
  }
  s.phase = 1;
  s.time = 0;
  s.echo.reset();
  return true;
}
inline int collect(State &s, Inventory &bag, const Context &c, const Player &p, uint64_t id,
                   bool free) {
  auto q = s.get(id);
  if (!q || !c.reachable(p, *q, free))
    return -1;
  auto proposed = plan(bag, *q);
  if (proposed.missing)
    return proposed.missing;
  s.echo = *q;
  s.echoTime = 0;
  bag.slots = std::move(proposed.slots);
  ++bag.stockEpoch;
  s.rows.erase(std::remove_if(s.rows.begin(), s.rows.end(), [&](auto &r) { return r.id == id; }),
               s.rows.end());
  if (s.selected == id)
    s.selected = s.rows.empty() ? 0 : s.rows.back().id;
  return 0;
}
inline void maintain(State &s, const Context &c, double dt) {
  if (s.echo && (s.echoTime += dt) >= .62)
    s.echo.reset();
  s.retry = std::max(0., s.retry - dt);
  bool failed = false;
  for (auto &q : s.rows) {
    if (!q.anchor && s.retry > 0)
      continue;
    if (!q.anchor || !c.safe(*q.anchor)) {
      q.anchor = c.anchor(q.anchor.value_or(q.fall), q.depth);
      failed = failed || !q.anchor;
    }
  }
  if (failed)
    s.retry = .6;
}
inline void write(std::ostream &o, const State &s, const Vital &v) {
  o << "RETURN19 " << s.enabled << ' ' << s.serial << ' ' << s.selected << ' ' << s.rows.size()
    << ' ' << s.phase << ' ' << s.time << '\n';
  o << "VITAL19 " << v.enabled << ' ' << v.health << ' ' << v.grace << ' ' << v.fall << '\n';
  for (auto &q : s.rows) {
    o << q.id << ' ' << q.fall.x << ' ' << q.fall.y << ' ' << q.depth << ' ' << q.kind << ' '
      << bool(q.anchor) << ' ' << q.anchor.value_or(Point{}).x << ' '
      << q.anchor.value_or(Point{}).y << '\n';
    for (auto a : q.load)
      o << a.id << ' ' << a.n << ' ' << a.favorite << '\n';
  }
}
inline std::pair<State, Vital> read(std::istream &i, const World &w) {
  State s;
  Vital v;
  std::string tag;
  int enabled, n, von;
  if (!(i >> tag >> enabled >> s.serial >> s.selected >> n >> s.phase >> s.time) ||
      tag != "RETURN19" || enabled < 0 || enabled > 1 || n < 0 || n > 4096)
    throw std::runtime_error("Invalid recovery header");
  s.enabled = enabled;
  if (!(i >> tag >> von >> v.health >> v.grace >> v.fall) || tag != "VITAL19" || von < 0 || von > 1)
    throw std::runtime_error("Invalid vitality header");
  v.enabled = von;
  v.validate();
  if (v.enabled != s.enabled)
    throw std::runtime_error("Recovery/vitality must be paired");
  for (int j = 0; j < n; ++j) {
    Row q;
    int on;
    Point p;
    if (!(i >> q.id >> q.fall.x >> q.fall.y >> q.depth >> q.kind >> on >> p.x >> p.y) || on < 0 ||
        on > 1 || !std::isfinite(p.x + p.y) || (!on && (p.x || p.y)))
      throw std::runtime_error("Invalid recovery point");
    if (on)
      q.anchor = p;
    for (int k = 0; k < 16; ++k) {
      ItemStack a;
      int fav;
      if (!(i >> a.id >> a.n >> fav) || fav < 0 || fav > 1)
        throw std::runtime_error("Invalid recovery stack");
      a.favorite = fav;
      q.load.push_back(a);
    }
    s.rows.push_back(q);
  }
  s.validate(w.width(), w.height());
  requirePair(s, v);
  return {s, v};
}
} // namespace vy::recovery

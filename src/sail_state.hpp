#pragma once
#include "sail.hpp"
#include <iomanip>
#include <sstream>
namespace vy::sail {
// Planting stores only live planted trees. Remap references when cut planted trees disappear
// from the serialized garden; -2 keeps a removed support invalid until the next physical step.
inline Flock capture(const Flock &flock, const std::vector<generation::Tree> &trees) {
  Flock f = flock;
  std::vector<int> map(trees.size());
  int next = 0;
  for (size_t i = 0; i < trees.size(); ++i)
    map[i] = trees[i].planted && trees[i].cut ? -2 : next++;
  for (auto &g : f.pairs)
    for (auto &b : g.birds)
      for (auto *q : {&b.perch, &b.avoid})
        if (*q && (*q)->tree >= 0) {
          if (size_t((*q)->tree) >= map.size())
            throw std::runtime_error("Bird references missing tree");
          (*q)->tree = map[(*q)->tree];
        }
  return f;
}
inline void write(std::ostream &out, const Flock &f) {
  out << "SAILS14 " << int(f.enabled) << ' ' << f.pairs.size() << '\n';
  auto perch = [&](const std::optional<Perch> &q) {
    out << ' ' << bool(q);
    if (q)
      out << ' ' << q->x << ' ' << q->y << ' ' << q->u << ' ' << q->tree << ' ' << q->world;
  };
  for (const auto &g : f.pairs) {
    out << g.site.tx << '\n';
    for (const auto &b : g.birds) {
      out << b.dir << ' ' << b.course << ' ' << b.u << ' ' << b.x << ' ' << b.y << ' ' << b.fold
          << ' ' << b.clock << ' ' << b.retry << ' ' << b.timer << ' ' << b.up << ' ' << b.airScan
          << ' ' << b.stay << ' ' << std::isfinite(b.high) << ' '
          << (std::isfinite(b.high) ? b.high : 0) << ' ' << b.mode << ' '
          << (b.reason.empty() ? "-" : b.reason);
      perch(b.perch);
      perch(b.avoid);
      out << '\n';
    }
  }
}
inline Flock read(std::istream &in, const generation::Planet &p, const prairie::Life &life,
                  size_t treeCount) {
  auto fail = []() { throw std::runtime_error("Invalid velaria continuation"); };
  auto number = [&](double lo, double hi) {
    double v;
    if (!(in >> v) || !std::isfinite(v) || v < lo || v > hi)
      fail();
    return v;
  };
  auto integer = [&](int lo, int hi) {
    double v = number(lo, hi);
    if (v != std::floor(v))
      fail();
    return int(v);
  };
  auto flag = [&]() { return bool(integer(0, 1)); };
  auto word = [&](std::initializer_list<const char *> valid) {
    std::string v;
    if (!(in >> v))
      fail();
    for (auto s : valid)
      if (v == s)
        return v == "-" ? std::string{} : v;
    fail();
    return std::string{};
  };
  std::string tag;
  if (!(in >> tag) || tag != "SAILS14")
    fail();
  bool enabled = flag();
  int n = integer(0, 4);
  Flock flock;
  if (enabled) {
    if (!life.enabled)
      fail();
    flock.reset(p, life);
  }
  if (size_t(n) != flock.pairs.size())
    fail();
  auto perch = [&]() -> std::optional<Perch> {
    if (!flag())
      return {};
    Perch q;
    q.x = number(0, p.world.width());
    q.y = number(-4096, p.world.height());
    q.u = number(-p.world.width() * .5, p.world.width() * .5);
    q.tree = integer(-2, int(treeCount) - 1);
    q.world = flag();
    if (q.tree == -2 && !q.world)
      fail();
    return q;
  };
  for (auto &g : flock.pairs) {
    if (integer(0, p.world.cols - 1) != g.site.tx)
      fail();
    for (auto &b : g.birds) {
      b.dir = integer(-1, 1);
      if (!b.dir)
        fail();
      b.course = integer(-1, 1);
      if (b.course && b.course != b.side)
        fail();
      b.u = number(-p.world.width() * .5, p.world.width() * .5);
      b.x = number(0, p.world.width());
      b.y = number(-4096, p.world.height());
      b.fold = number(0, 1);
      b.clock = number(0, 1e12);
      b.retry = number(0, 1);
      b.timer = number(-1e12, 100);
      b.up = number(0, 1);
      b.airScan = number(-1, 1);
      b.stay = number(-1, 10);
      bool high = flag();
      double h = number(-4096, p.world.height());
      if (high)
        b.high = h;
      else
        b.high = std::numeric_limits<double>::quiet_NaN();
      b.mode = word({"planeo", "descenso", "posada", "traslado"});
      b.reason = word({"-", "descanso", "lluvia"});
      b.perch = perch();
      b.avoid = perch();
      if (b.course)
        b.id = "V/" + std::to_string(g.site.tx) + (b.side < 0 ? "/a" : "/b");
      if (b.reason.empty() == bool(b.perch))
        fail();
      if ((b.mode == "posada" || b.mode == "descenso") != bool(b.perch))
        fail();
      for (const auto *q : {&b.perch, &b.avoid})
        if (*q && std::abs(wrapDelta(g.site.x, (*q)->x, p.world.width()) - (*q)->u) > 1e-6)
          fail();
      if (b.mode == "posada" && b.perch &&
          distance(p.world, b.x, b.y, b.perch->x, b.perch->y) > 1e-6)
        fail();
      if (!b.course && (b.clock || b.perch || b.avoid))
        fail();
      if (std::abs(wrapDelta(g.site.x, b.x, p.world.width()) - b.u) > 1e-6)
        fail();
    }
  }
  return flock;
}
} // namespace vy::sail

#pragma once
#include "prairie.hpp"
#include "ship_surface.hpp"
#include <iomanip>
#include <sstream>
namespace vy::prairie {
// Native13 continuation of the primary terrestrial branch. Sites are regenerated from the
// immutable planet, never trusted from the file; unsupported historical fauna stays absent.
inline void write(std::ostream &out, const Life &life) {
  if (life.pocketTx && (!life.enabled || life.groups.size() != 1 || !life.groups[0].site.compact ||
                        life.groups[0].site.tx != *life.pocketTx))
    throw std::runtime_error("Invalid compact life marker");
  for (const auto &g : life.groups)
    if (g.site.compact != bool(life.pocketTx))
      throw std::runtime_error("Compact metadata mismatch");
  if (life.pocketTx)
    out << "PRAIRIE24 " << *life.pocketTx << ' ';
  else
    out << "PRAIRIE13 ";
  out << int(life.enabled) << ' ' << life.groups.size() << '\n';
  for (const auto &g : life.groups) {
    out << g.site.tx << ' ' << g.clock << ' ' << g.close << ' ' << g.closed << ' '
        << bool(g.pasture) << '\n';
    if (g.pasture) {
      const auto &h = *g.pasture;
      out << h.rng.a << ' ' << h.wait << ' ' << h.goal << ' ' << h.walking << ' ' << h.deadline
          << ' ' << h.scan << ' ' << h.interest << ' ' << h.fear << ' ' << h.turn << ' '
          << h.recover << ' ' << h.here << ' '
          << (std::isfinite(h.separation) ? h.separation : 1e100) << ' '
          << (std::isfinite(h.oldE) ? h.oldE : -999) << ' ' << h.look << ' ' << h.away << ' '
          << (h.reason.empty() ? "-" : h.reason) << ' ' << bool(h.sentinel);
      if (h.sentinel)
        out << ' ' << h.sentinel->x << ' ' << h.sentinel->d << ' ' << h.sentinel->alarmed;
      out << '\n';
    }
    for (const auto &a : g.herd)
      out << a.u << ' ' << a.x << ' ' << a.y << ' ' << a.dir << ' ' << a.phase << ' ' << a.gait
          << ' ' << a.lift << ' ' << a.walk << ' ' << a.hidden << ' '
          << (a.mode.empty() ? "-" : a.mode) << ' ' << (a.task.empty() ? "-" : a.task) << ' '
          << a.feed << ' ' << a.bite << ' ' << bool(a.jawTime) << ' ' << a.jawTime.value_or(0)
          << '\n';
  }
}
inline Life read(std::istream &in, const generation::Planet &p) {
  auto fail = []() { throw std::runtime_error("Invalid primary prairie continuation"); };
  auto num = [&](double lo, double hi) {
    double v;
    if (!(in >> v) || !std::isfinite(v) || v < lo || v > hi)
      fail();
    return v;
  };
  auto integer = [&](int lo, int hi) {
    double v = num(lo, hi);
    if (v != std::floor(v))
      fail();
    return int(v);
  };
  auto flag = [&]() {
    int v;
    if (!(in >> v) || (v != 0 && v != 1))
      fail();
    return bool(v);
  };
  auto word = [&](std::initializer_list<const char *> valid) {
    std::string s;
    if (!(in >> s))
      fail();
    for (auto v : valid)
      if (s == v)
        return s == "-" ? std::string{} : s;
    fail();
    return std::string{};
  };
  std::string tag;
  if (!(in >> tag) || (tag != "PRAIRIE13" && tag != "PRAIRIE24"))
    fail();
  std::optional<int> pocketTx;
  if (tag == "PRAIRIE24")
    pocketTx = integer(0, p.world.cols - 1);
  bool enabled = flag();
  int n;
  if (!(in >> n) || n < 0 || n > 4)
    fail();
  Life life;
  if (enabled)
    life.reset(p, ship::berth(p.world, p.trees, p.world.spawnX + 6 * TILE));
  if (pocketTx) {
    if (!enabled || !life.groups.empty())
      fail();
    double landing = ship::berth(p.world, p.trees, p.world.spawnX + 6 * TILE);
    life.settle(p, landing, ship::foot(p.world, landing), {}, pocketTx);
    if (life.pocketTx != pocketTx)
      fail();
  }
  if (int(life.groups.size()) != n)
    fail();
  for (auto &g : life.groups) {
    int tx;
    if (!(in >> tx) || tx != g.site.tx)
      fail();
    g.clock = num(0, 1e12);
    g.close = flag();
    g.closed = flag();
    bool has = flag();
    if (has) {
      g.pasture = Pasture{};
      auto &h = *g.pasture;
      uint64_t random;
      if (!(in >> random) || random > UINT32_MAX)
        fail();
      h.rng.a = random;
      h.wait = num(-1, 10);
      h.goal = num(-88, 88);
      h.walking = flag();
      h.deadline = num(-1, 10);
      h.scan = num(-1, 1);
      h.interest = num(0, 2);
      h.fear = num(0, 3);
      h.turn = num(0, 1);
      h.recover = num(0, 2);
      h.here = flag();
      h.separation = num(0, 1e100);
      if (h.separation == 1e100)
        h.separation = std::numeric_limits<double>::infinity();
      h.oldE = num(-999, p.world.width());
      if (h.oldE < 0 && h.oldE != -999)
        fail();
      if (h.oldE == -999)
        h.oldE = std::numeric_limits<double>::quiet_NaN();
      h.look = num(-p.world.width(), p.world.width());
      h.away = integer(-1, 1);
      if (h.away != 1 && h.away != -1)
        fail();
      h.reason = word({"-", "jet", "disparo", "centinela"});
      if (flag()) {
        Sentinel s;
        s.x = num(0, p.world.width());
        s.d = num(0, 174);
        s.alarmed = flag();
        h.sentinel = s;
      }
    }
    for (auto &a : g.herd) {
      a.u = num(-88, 88);
      a.x = num(0, p.world.width());
      a.y = num(0, p.world.height());
      a.dir = integer(-1, 1);
      if (a.dir != -1 && a.dir != 1)
        fail();
      a.phase = num(0, TAU);
      a.gait = num(0, 1e12);
      a.lift = num(0, 1);
      a.walk = num(0, 1);
      a.hidden = flag();
      a.mode = word({"pasto", "alerta", "huida", "resguardo", "atento", "corro"});
      a.task = word({"-", "mirar", "retirada", "vigilar", "cobijo", "andar", "comer", "reposo"});
      a.feed = num(0, 1);
      a.bite = num(0, 1);
      bool jaw = flag();
      double time = num(0, 1e12);
      if (jaw)
        a.jawTime = time;
      if (std::abs(wrapDelta(wrap(g.site.x + a.u, p.world.width()), a.x, p.world.width())) > 1e-6)
        fail();
    }
  }
  return life;
}
} // namespace vy::prairie

#pragma once
#include "strata.hpp"
#include "world_generation.hpp"
#include <climits>
#include <optional>
#include <set>
namespace vy::prairie {
constexpr double PI = 3.141592653589793, TAU = 2 * PI;
inline double ground(const World &w, double x) {
  return w.surface[wrapi(int(std::floor(x / TILE)), w.cols)];
}
inline double approach(double x, double goal, double rate, double dt) {
  return x + (goal - x) * (1 - std::exp(-rate * dt));
}
struct Site {
  bool compact = false;
  int tx = 0;
  double x = 0, y = 0, rank = 0;
  uint32_t seed = 0;
  std::array<double, 13> ground{};
};
inline std::vector<Site> sites(const generation::Planet &p, double landing) {
  const auto &w = p.world;
  std::vector<Site> candidates, chosen;
  if (p.options.type != "garden" || p.sterile)
    return chosen;
  Rng rng(w.seed ^ 0x496ac13du);
  for (int tx = 0; tx < w.cols; ++tx) {
    double x = (tx + .5) * TILE, noise = rng.next();
    if (p.biomes[tx] != generation::Prairie ||
        std::abs(wrapDelta(w.spawnX, x, w.width())) < 15 * TILE ||
        std::abs(wrapDelta(landing, x, w.width())) < 17 * TILE)
      continue;
    Site s;
    s.tx = tx;
    s.x = x;
    s.y = ground(w, x);
    s.seed = w.seed ^ (uint32_t(tx + 1) * 0x487c029bu);
    int green = 0, steps = 0;
    bool ok = true;
    for (int j = -6; j <= 6; ++j) {
      int k = wrapi(tx + j, w.cols), h = p.heights[k], tile = w.at(k, h);
      s.ground[j + 6] = h * TILE;
      if (p.biomes[k] != generation::Prairie || tile == 6 || tile == 7 ||
          (j > -6 && std::abs(h * TILE - s.ground[j + 5]) > TILE)) {
        ok = false;
        break;
      }
      if (tile == 1 || tile == 2)
        ++green;
      if (j > -6 && s.ground[j + 5] != h * TILE)
        steps += std::abs(j) < 4 ? 2 : 1;
    }
    auto mm = std::minmax_element(s.ground.begin(), s.ground.end());
    if (!ok || green < 5 || *mm.second - *mm.first > 3 * TILE)
      continue;
    double bonus = 0;
    for (const auto &t : p.trees) {
      double d = std::abs(wrapDelta(x, t.x, w.width()));
      if (d < 28) {
        bonus -= 2;
        break;
      }
      if (t.kind == "roble" && d < 95)
        bonus = 1.4;
    }
    s.rank = noise * 5 + bonus - steps * .55;
    candidates.push_back(s);
  }
  std::sort(candidates.begin(), candidates.end(), [](const Site &a, const Site &b) {
    return a.rank != b.rank ? a.rank > b.rank : a.tx < b.tx;
  });
  int added = std::max(0, p.options.width - p.options.baseWidth),
      limit = 2 + std::min(2, std::min(3, added / 96));
  for (const auto &s : candidates) {
    bool apart = true;
    for (const auto &q : chosen)
      if (std::abs(wrapDelta(q.x, s.x, w.width())) < 40 * TILE)
        apart = false;
    if (apart)
      chosen.push_back(s);
    if (int(chosen.size()) == limit)
      break;
  }
  return chosen;
}
inline std::optional<double> floor(const World &p, const std::vector<generation::Biome> &biomes,
                                   const Site &s, double u, double pad = 0) {
  if (std::abs(u) + pad > (s.compact ? 3.5 * TILE - .01 : 88))
    return {};
  double top = std::numeric_limits<double>::infinity(), bottom = -top;
  for (double d : {-pad, 0., pad}) {
    double x = s.x + u + d;
    int i = int(std::floor((u + d + TILE / 2) / TILE)) + 6,
        col = wrapi(int(std::floor(x / TILE)), p.cols);
    double h = ground(p, x);
    if (i < 0 || i >= 13 || biomes[col] != generation::Prairie ||
        std::abs(h - s.ground[i]) > TILE || !p.at(col, int(std::floor((h + .1) / TILE))))
      return {};
    top = std::min(top, h);
    bottom = std::max(bottom, h);
  }
  return bottom - top <= TILE ? std::optional<double>(top) : std::nullopt;
}
// Original pocketMeadow: seven dry central columns, immutable placement metadata.
// Saved coordinate is validated in place; loading never surveys a replacement or reads water.
inline std::optional<Site> pocket(const generation::Planet &p, double landing, double door,
                                  const std::vector<std::pair<double, double>> &reserved = {},
                                  const std::set<int> &wet = {}, std::optional<int> saved = {}) {
  const auto &w = p.world;
  if (p.options.type != "garden" || p.sterile ||
      std::find(p.biomes.begin(), p.biomes.end(), generation::Prairie) == p.biomes.end() ||
      (saved && (*saved < 0 || *saved >= w.cols)))
    return {};
  auto gap = [&](double a, double b) { return std::abs(wrapDelta(a, b, w.width())); };
  std::optional<Site> best;
  for (int tx = saved.value_or(0); tx < (saved ? *saved + 1 : w.cols); ++tx) {
    Site s;
    s.compact = true;
    s.tx = tx;
    s.x = (tx + .5) * TILE;
    s.y = ground(w, s.x);
    s.seed = w.seed ^ (uint32_t(tx + 1) * 0x487c029bu);
    if (p.biomes[tx] != generation::Prairie || gap(w.spawnX, s.x) < 15 * TILE ||
        gap(landing, s.x) < 17 * TILE)
      continue;
    bool blocked = false;
    for (auto [x, r] : reserved)
      if (gap(x, s.x) < r)
        blocked = true;
    if (blocked)
      continue;
    int green = 0, last = -1, lo = INT_MAX, hi = INT_MIN;
    bool ok = true;
    for (int j = -6; j <= 6; ++j) {
      int k = wrapi(tx + j, w.cols), h = p.heights[k], tile = w.at(k, h);
      s.ground[j + 6] = h * TILE;
      if (std::abs(j) > 3)
        continue;
      if (p.biomes[k] != generation::Prairie || !tile || tile == 6 || tile == 7 ||
          (!saved && wet.count(k)) || (last >= 0 && std::abs(h - last) > 1)) {
        ok = false;
        break;
      }
      if (tile == 1 || tile == 2)
        ++green;
      lo = std::min(lo, h);
      hi = std::max(hi, h);
      last = h;
    }
    if (!ok || green < 4 || hi - lo > 3)
      continue;
    if (!floor(w, p.biomes, s, -38, 15) || !floor(w, p.biomes, s, 0, 9) ||
        !floor(w, p.biomes, s, 38, 15))
      continue;
    Rng rng(s.seed);
    s.rank = green * 2 + rng.next() * 2 - gap(door - 18, s.x) / (6 * TILE);
    if (!best || s.rank > best->rank)
      best = s;
  }
  return best;
}
struct Animal {
  int side = 0, dir = 1;
  bool young = false, hidden = false;
  double u = 0, x = 0, y = 0, phase = 0, gait = 0, lift = 0, walk = 0, feed = 0, bite = 0;
  std::optional<double> jawTime;
  std::string mode = "pasto", task;
};
struct Patrol {
  double x = 0, y = 0, hp = 0, beam = 0;
  std::string state, id;
};
struct Sentinel {
  double x = 0, d = 0;
  bool alarmed = false;
};
struct Pasture {
  Rng rng{1};
  double wait = 1.75, goal = 0, deadline = 0, scan = 0, interest = 0, fear = 0, turn = 0,
         recover = 0, separation = std::numeric_limits<double>::infinity(),
         oldE = std::numeric_limits<double>::quiet_NaN(), look = 0;
  bool walking = false, here = false;
  int away = 1;
  std::string reason;
  std::optional<Sentinel> sentinel;
};
struct Group {
  Site site;
  std::array<Animal, 3> herd;
  double clock = 0;
  bool active = false, close = false, closed = false;
  std::optional<Pasture> pasture;
};
struct Eye {
  double x = 0, y = 0;
};
struct Weather {
  bool rain = false;
  double wet = 0;
};
inline Group groupAt(const World &p, const Site &s) {
  Group g;
  g.site = s;
  Rng r(s.seed);
  int i = 0;
  for (int side : {-1, 1, 0}) {
    auto &a = g.herd[i];
    a.side = side;
    a.young = i == 2;
    a.u = side * 38;
    a.x = wrap(s.x + a.u, p.width());
    a.y = ground(p, s.x + a.u);
    a.dir = side ? side : 1;
    a.phase = r.next() * TAU;
    a.gait = r.next() * TAU;
    ++i;
  }
  // Source constructor consumes two bird phases before its group clock. Birds are not ported here.
  r.next();
  r.next();
  g.clock = r.next() * TAU;
  return g;
}
inline int hoof(const Animal &a, double toe, double phase) {
  return jr((a.young ? .64 : 1) * (toe + std::sin(a.gait + phase) * 2.4 * a.walk));
}
inline double stance(const World &p, const Animal &a) {
  std::array<double, 3> y{};
  int i = 0;
  for (auto toe : std::array<std::array<double, 2>, 3>{{{-11, 0}, {1, 2.1}, {12, 4.2}}})
    y[i++] = ground(p, a.x + a.dir * hoof(a, toe[0], toe[1]));
  return std::min((y[0] + y[1] + y[2]) / 3,
                  *std::min_element(y.begin(), y.end()) + (a.young ? 7 : 11));
}
// Combat firstWall has exact ties and an inclusive segment endpoint. Do not replace with lamp DDA.
inline double firstWall(const World &p, double x, double y, double dx, double dy) {
  int tx = int(std::floor(x / TILE)), ty = int(std::floor(y / TILE));
  if (p.at(tx, ty))
    return 0;
  int sx = (dx > 0) - (dx < 0), sy = (dy > 0) - (dy < 0);
  double inf = std::numeric_limits<double>::infinity(), ax = sx ? TILE / std::abs(dx) : inf,
         ay = sy ? TILE / std::abs(dy) : inf,
         nx = sx ? ((tx + (sx > 0 ? 1 : 0)) * TILE - x) / dx : inf,
         ny = sy ? ((ty + (sy > 0 ? 1 : 0)) * TILE - y) / dy : inf;
  while (std::min(nx, ny) <= 1) {
    double t = std::min(nx, ny);
    if (nx == ny) {
      if (p.at(tx + sx, ty) || p.at(tx, ty + sy))
        return std::max(0., t);
      tx += sx;
      ty += sy;
      nx += ax;
      ny += ay;
    } else if (nx < ny) {
      tx += sx;
      nx += ax;
    } else {
      ty += sy;
      ny += ay;
    }
    if (p.at(tx, ty))
      return std::max(0., t);
  }
  return inf;
}
inline bool visible(const World &p, const Animal &a, double x, double y) {
  double ay = a.y - (a.young ? 14 : 26);
  return std::isinf(firstWall(p, a.x, ay, wrapDelta(a.x, x, p.width()), y - ay));
}
inline double reachable(const World &p, const std::vector<generation::Biome> &b, const Group &g,
                        double u, double goal, double pad) {
  auto y = floor(p, b, g.site, u, pad);
  if (!y)
    return u;
  double at = u;
  int n = int(std::ceil(std::abs(goal - u) / 4));
  for (int i = 1; i <= n; ++i) {
    double next = u + (goal - u) * i / n;
    auto ny = floor(p, b, g.site, next, pad);
    if (!ny || std::abs(*ny - *y) > TILE)
      break;
    at = next;
    y = ny;
  }
  return at;
}
inline double walk(const World &p, const std::vector<generation::Biome> &b, Group &g, Animal &a,
                   double goal, double speed, double dt) {
  double pad = a.young ? 9 : 15;
  auto y = floor(p, b, g.site, a.u, pad);
  if (!y) {
    for (double d : {2., -2., 4., -4., 6., -6.})
      if (auto ny = floor(p, b, g.site, a.u + d, pad)) {
        a.u += d;
        y = ny;
        break;
      }
    if (!y) {
      a.hidden = true;
      a.walk = 0;
      return 0;
    }
  }
  a.hidden = false;
  double d = clamp(goal - a.u, -speed * dt, speed * dt),
         next = reachable(p, b, g, a.u, a.u + d, pad), moved = next - a.u;
  a.u = next;
  a.x = wrap(g.site.x + next, p.width());
  a.gait += std::abs(moved) * .27;
  a.walk = approach(a.walk, std::abs(moved) > .009 ? 1 : 0, 11, dt);
  if (std::abs(moved) > .004)
    a.dir = (moved > 0) - (moved < 0);
  return moved;
}
inline bool grazing(const World &p, const Group &g, double u) {
  double x = g.site.x + u, h = ground(p, x);
  int tile = p.at(int(std::floor(x / TILE)), int(std::floor((h + .1) / TILE)));
  return tile == 1 || tile == 2;
}
inline void selectPatch(const World &p, const std::vector<generation::Biome> &b,
                        const std::vector<generation::Plant> &plants, Group &g, Pasture &h) {
  const auto &calf = g.herd[2];
  struct Choice {
    double u, score;
  };
  std::vector<Choice> choices;
  for (double u = -39; u <= 39; u += 6) {
    if (std::abs(u - calf.u) < 23 || !grazing(p, g, u) ||
        std::abs(reachable(p, b, g, calf.u, u, 9) - u) > 1)
      continue;
    double grass = 0;
    for (const auto &pl : plants)
      if (pl.kind == "hierba" && !pl.cut &&
          std::abs(wrapDelta(g.site.x + u, pl.x, p.width())) < 22) {
        grass = 1;
        break;
      }
    choices.push_back(
        {u, h.rng.next() * .68 + grass * .25 + std::min(66., std::abs(u - calf.u)) * .009});
  }
  std::stable_sort(choices.begin(), choices.end(),
                   [](const Choice &a, const Choice &b) { return a.score > b.score; });
  if (choices.empty()) {
    h.wait = 2.5;
    h.walking = false;
    return;
  }
  h.goal = choices.front().u;
  h.walking = true;
  h.deadline = 6.5;
}
inline void routine(const World &p, const std::vector<generation::Biome> &b,
                    const std::vector<generation::Plant> &plants, Group &g, Pasture &h, double dt) {
  if (h.walking) {
    h.deadline -= dt;
    if (std::abs(g.herd[2].u - h.goal) < 1.3 || h.deadline <= 0) {
      h.walking = false;
      h.goal = g.herd[2].u;
      h.wait = 3.2 + 2.7 * h.rng.next();
    }
  } else if ((h.wait -= dt) <= 0)
    selectPatch(p, b, plants, g, h);
}
inline std::optional<Sentinel> seenPatrol(const World &p, const Group &g,
                                          const std::vector<Patrol> &robots) {
  std::optional<Sentinel> best;
  double bestD = std::numeric_limits<double>::infinity();
  for (const auto &m : robots) {
    if (!m.hp || m.state == "inactiva")
      continue;
    for (const auto &a : g.herd) {
      if (a.hidden)
        continue;
      double d = std::hypot(wrapDelta(a.x, m.x, p.width()), a.y - 19 - m.y);
      if (d > 173 || d >= bestD || !visible(p, a, m.x, m.y))
        continue;
      bestD = d;
      best = Sentinel{m.x, d, m.state == "aviso" || m.beam > 0};
    }
  }
  return best;
}
inline void senses(const World &p, Group &g, Pasture &h, const std::optional<Eye> &e, double power,
                   bool gun, const std::vector<Patrol> &robots, double dt) {
  auto &calf = g.herd[2];
  double dist = e ? std::hypot(wrapDelta(calf.x, e->x, p.width()), calf.y - 13 - e->y)
                  : std::numeric_limits<double>::infinity();
  bool line = e && dist < 141 && visible(p, calf, e->x, e->y);
  g.close = line && dist < (g.close ? 72 : 54);
  bool here = line && dist < 91, approaching = here && std::isfinite(h.oldE) &&
                                               std::abs(wrapDelta(h.oldE, e->x, p.width())) > .18 &&
                                               dist < h.separation - .12;
  if (here && (!h.here || approaching))
    h.interest = 1.15;
  else
    h.interest = std::max(0., h.interest - dt);
  h.here = here;
  h.oldE = e ? e->x : std::numeric_limits<double>::quiet_NaN();
  h.separation = dist;
  if ((h.scan -= dt) <= 0) {
    h.sentinel = seenPatrol(p, g, robots);
    h.scan = .11;
  }
  double origin = 0;
  std::string reason;
  bool jet = power > .04;
  if (e && (gun || jet)) {
    for (const auto &a : g.herd)
      if (!a.hidden &&
          std::hypot(wrapDelta(a.x, e->x, p.width()), a.y - 16 - e->y) < (gun ? 162 : 106) &&
          visible(p, a, e->x, e->y)) {
        origin = e->x;
        reason = gun ? "disparo" : "jet";
        break;
      }
  }
  if (reason.empty() && h.sentinel && (h.sentinel->d < 101 || h.sentinel->alarmed)) {
    origin = h.sentinel->x;
    reason = "centinela";
  }
  if (!reason.empty()) {
    if (h.fear <= 0) {
      h.turn = .34;
      double d = wrapDelta(calf.x, origin, p.width());
      h.away = -(int(d > 0) - int(d < 0));
      if (!h.away)
        h.away = 1;
    }
    h.look = wrapDelta(g.site.x, origin, p.width());
    h.fear = 2.65;
    h.reason = reason;
    h.recover = 1.1;
  } else if (h.fear > 0)
    h.fear = std::max(0., h.fear - dt);
  else {
    h.recover = std::max(0., h.recover - dt);
    h.reason.clear();
  }
  h.turn = std::max(0., h.turn - dt);
}
inline void muzzle(const World &p, Animal &a, bool feed, double dt) {
  a.jawTime = a.jawTime.value_or(a.phase) + dt * (feed ? 4.8 : 1.2);
  a.feed = approach(a.feed, feed ? 1 : 0, 7, dt);
  a.bite = a.feed * (.5 + .5 * std::sin(*a.jawTime * 2.1));
  double head;
  if (feed) {
    double swallow = std::pow(std::max(0., std::sin(*a.jawTime * .48)), 9);
    head = .018 + .045 * a.bite + .22 * swallow;
  } else if (a.task == "mirar")
    head = .98;
  else if (a.task == "retirada")
    head = .79;
  else if (a.mode == "corro")
    head = a.young ? .28 : .63;
  else
    head = .5;
  a.lift = approach(a.lift, head, feed ? 4.8 : 7, dt);
  a.y = stance(p, a);
}
inline void herdStep(const World &p, const std::vector<generation::Biome> &b,
                     const std::vector<generation::Plant> &plants, Group &g, Weather w,
                     const std::optional<Eye> &e, double power, bool gun,
                     const std::vector<Patrol> &robots, double dt) {
  if (!g.pasture) {
    g.pasture = Pasture{};
    g.pasture->rng = Rng(g.site.seed ^ 0x3219b8u);
  }
  auto &h = *g.pasture;
  auto &calf = g.herd[2];
  senses(p, g, h, e, power, gun, robots, dt);
  if (w.rain && w.wet >= .02)
    g.closed = true;
  else if (!w.rain && w.wet < .14)
    g.closed = false;
  int evaSide = 1;
  if (e) {
    double d = wrapDelta(calf.x, e->x, p.width());
    evaSide = (d > 0) - (d < 0);
    if (!evaSide)
      evaSide = 1;
  }
  bool fear = h.fear > 0, observing = h.sentinel || h.interest > 0 || h.recover > 0;
  if (!fear && !g.close && !g.closed && !observing)
    routine(p, b, plants, g, h, dt);
  for (int i : {2, 0, 1}) {
    auto &a = g.herd[i];
    double goal = a.u, speed = 18;
    int face = 0, side = a.side;
    bool guard = g.close && !a.young && side == evaSide;
    a.task = "mirar";
    if (fear) {
      a.mode = h.turn > 0 ? "alerta" : "huida";
      if (h.turn > 0)
        face = (h.look - a.u > 0) - (h.look - a.u < 0);
      else {
        goal = a.young ? h.away * 46 : calf.u + side * 19;
        speed = a.young ? 33 : 42;
        a.task = "retirada";
        if (a.young)
          for (const auto &q : g.herd)
            if (!q.young && !q.hidden && std::abs(q.u - a.u) > 55) {
              goal = a.u;
              break;
            }
      }
    } else if (guard) {
      a.mode = "resguardo";
      goal = calf.u + side * clamp(std::abs(wrapDelta(calf.x, e->x, p.width())) * .5, 9., 20.);
      face = evaSide;
      speed = 25;
    } else if (g.close || g.closed) {
      a.mode = g.close ? "atento" : "corro";
      goal = a.young ? (g.closed ? 0 : calf.u) : calf.u + side * 21;
      speed = 23;
      if (!g.close)
        a.task = "cobijo";
      if (!a.young)
        face = g.close ? evaSide : side;
    } else if (observing) {
      a.mode = "atento";
      if (h.sentinel) {
        double d = wrapDelta(a.x, h.sentinel->x, p.width());
        face = (d > 0) - (d < 0);
      } else
        face = h.interest > 0 ? evaSide : 0;
    } else {
      a.mode = "pasto";
      a.task = "andar";
      goal = a.young ? (h.walking ? h.goal : calf.u) : clamp(calf.u + side * 34, -70., 70.);
      speed = a.young ? 16.5 : 21;
      if (a.young)
        for (const auto &q : g.herd)
          if (!q.young && !q.hidden && std::abs(q.u - a.u) > 54) {
            goal = a.u;
            break;
          }
    }
    if (a.task == "mirar" && std::abs(goal - a.u) > .9 && guard)
      a.task = "vigilar";
    double moved = walk(p, b, g, a, goal, speed, dt);
    if (fear && !h.turn && std::abs(moved) < .005 && a.walk < .14) {
      face = (h.look - a.u > 0) - (h.look - a.u < 0);
      a.task = "mirar";
    }
    if (face)
      a.dir = face;
    if (a.hidden)
      continue;
    bool feed = a.mode == "pasto" && std::abs(moved) < .03 && a.walk < .17 && grazing(p, g, a.u);
    if (feed)
      a.task = "comer";
    else if (a.mode == "pasto" && std::abs(moved) < .03)
      a.task = "reposo";
    muzzle(p, a, feed, dt);
  }
}
struct Life {
  bool enabled = false;
  std::optional<int> pocketTx;
  std::vector<Group> groups;
  void settle(const generation::Planet &p, double landing, double door,
              const std::set<int> &wet = {}, std::optional<int> saved = {}) {
    if (!enabled || !groups.empty())
      return;
    if (auto s = pocket(p, landing, door, {}, wet, saved)) {
      groups.push_back(groupAt(p.world, *s));
      pocketTx = s->tx;
    }
  }
  void reset(const generation::Planet &p, double landing) {
    enabled = true;
    groups.clear();
    pocketTx.reset();
    for (const auto &s : sites(p, landing))
      groups.push_back(groupAt(p.world, s));
  }
  void step(const World &p, const std::vector<generation::Biome> &b,
            const std::vector<generation::Plant> &plants, double dt, double focusX, double focusY,
            double vw, double vh, double shipX, bool shipLanded, const std::optional<Eye> &e,
            Weather w, double power, bool gun = false, const std::vector<Patrol> &robots = {}) {
    for (auto &g : groups) {
      auto dx = [&](double x) { return std::abs(wrapDelta(g.site.x, x, p.width())); };
      g.active = !(shipLanded && dx(shipX) < 198) && dx(focusX) < vw * .5 + 170 &&
                 std::abs(focusY - g.site.y) < vh * .6 + 140;
      if (g.active) {
        g.clock += dt;
        herdStep(p, b, plants, g, w, e, power, gun, robots, dt);
      }
    }
  }
};
} // namespace vy::prairie

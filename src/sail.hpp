#pragma once
#include "prairie.hpp"
#include "tree_art.hpp"
namespace vy::sail {
using prairie::Eye;
using prairie::ground;
struct Perch {
  double x = 0, y = 0, u = 0;
  int tree = -1;
  bool world = true;
};
struct Bird {
  int side = 1, dir = 1, course = 0;
  double u = 0, x = 0, y = 0, phase = 0, fold = 0, rest = 0, clock = 0, retry = 0, timer = 0,
         up = 0, airScan = 0, stay = 0;
  double high = std::numeric_limits<double>::quiet_NaN();
  std::optional<Perch> perch, avoid;
  std::string mode = "planeo", reason, id;
};
struct Pair {
  prairie::Site site;
  std::array<Bird, 2> birds;
};
struct Weather {
  bool soon = false, rain = false;
  double wet = 0;
};
struct Base {
  double shipX = 0;
  bool landed = true;
  std::optional<double> habX;
};
inline double distance(const World &p, double ax, double ay, double bx, double by) {
  return std::hypot(wrapDelta(ax, bx, p.width()), ay - by);
}
inline bool clearOfBase(const World &p, const Base &s, double x) {
  return !(s.habX && std::abs(wrapDelta(x, *s.habX, p.width())) < 91) &&
         !(s.landed && std::abs(wrapDelta(x, s.shipX, p.width())) < 113);
}
// Per-tree botanical crowns and column buckets; rebuilt only on installation/list growth.
// Tree indices stay stable across cuts and planting. No retained pointers into growable vectors.
struct Habitat {
  std::vector<std::vector<size_t>> cols;
  struct Crown {
    bool ready = false;
    int count = 0;
    std::array<Perch, 3> points;
  };
  std::vector<Crown> crowns;
  size_t count = SIZE_MAX;
  //226 aves55 §P01: plant()/install() compact planes mediante swap() sobre un buffer
  // RECIEN COPIADO; tras el swap el vector externo conserva su tamaño cuando se
  // compacta un plantado muerto y se mete uno nuevo. El tamaño por sí solo no
  // delata la reordenación (índices desplazados): se conserva el puntero de datos
  // del buffer como huella determinista (una copia fresca nunca comparte buffer con
  // el vector vivo del mundo). Cambios en sitio (grow/cut) no disparan rebuild.
  const generation::Tree *base_ = nullptr;
  void reset() {
    cols.clear();
    crowns.clear();
    count = SIZE_MAX;
    base_ = nullptr;
  }
  void bind(const World &p, const std::vector<generation::Tree> &trees) {
    const generation::Tree *base = trees.data();
    if (count == trees.size() && cols.size() == size_t(p.cols) && base_ == base)
      return;
    cols.assign(p.cols, {});
    // La reordenación puede dejar el MISMO tamaño con árboles en otros índices:
    // el huella de buffer cambia y las copas cacheadas ya no describen estos índices.
    crowns.clear();
    crowns.resize(trees.size());
    count = trees.size();
    base_ = base;
    for (size_t i = 0; i < trees.size(); ++i)
      cols[wrapi(int(std::floor(double(trees[i].x) / TILE)), p.cols)].push_back(i);
  }
  template <class Fn>
  void near(const World &p, const std::vector<generation::Tree> &trees, double x, double range,
            Fn fn) {
    bind(p, trees);
    int col = int(std::floor(wrap(x, p.width()) / TILE)), r = int(std::ceil(range / TILE));
    for (int j = -r; j <= r; ++j)
      for (auto i : cols[wrapi(col + j, p.cols)]) {
        const auto &t = trees[i];
        if (!t.cut && t.phase == 2 && ground(p, t.x) == t.y)
          fn(i, t);
      }
  }
  const Crown &crown(const World &p, const std::vector<generation::Biome> &biomes,
                     const std::vector<generation::Tree> &trees, size_t i,
                     botany::Library &library) {
    bind(p, trees);
    auto &result = crowns.at(i);
    if (result.ready)
      return result;
    //226 aves55 §P01: calcular en local y publicar al final; una excepción deja
    // ready=false y el intento queda repetible (antes marcaba ready antes de calcular).
    Crown next;
    const auto &t = trees.at(i);
    botany::Shape s;
    if (botany::canopyKind(t.kind))
      s = library.shape(t, biomes[wrapi(t.x / TILE, p.cols)] == generation::Template);
    else {
      // Source plantShape uses the generic sapling mask even for a non-canopy tree. This
      // affects bird contacts only; do not change the already-ported visible fallback art.
      auto copy = t;
      copy.kind = "roble";
      copy.phase = 1;
      const auto &m = library.get(copy, false);
      int h = jr(t.height * 1.04), w = jr(double(m.image.w) / m.image.h * h);
      s = {&m, w, h, jr(double(w) * m.ax / m.image.w), jr(double(h) * m.ay / m.image.h)};
    }
    for (double frac : {-.21, 0., .21}) {
      int dx = jr(s.w * frac);
      bool prev = false;
      for (int dy = -s.ay; dy < -s.h * .3; ++dy) {
        bool contact = botany::botanicalHit(s, dx, dy) && botany::botanicalHit(s, dx + 1, dy);
        if (contact && prev) {
          next.points[next.count++] = {wrap(t.x + dx, p.width()), double(t.y + dy - 1), 0,
                                       int(i), true};
          break;
        }
        prev = contact;
      }
    }
    next.ready = true;
    result = next;
    return result;
  }
};
inline bool perchValid(const World &p, const std::vector<generation::Biome> &biomes,
                       const std::vector<generation::Tree> &trees, const prairie::Site &site,
                       const Perch &q) {
  if (q.tree == -2)
    return false;
  if (q.tree >= 0) {
    if (size_t(q.tree) >= trees.size())
      return false;
    const auto &t = trees[q.tree];
    return !t.cut && t.phase == 2 && ground(p, t.x) == t.y;
  }
  if (q.world)
    return ground(p, q.x) == q.y && ground(p, q.x - 5) == q.y && ground(p, q.x + 5) == q.y &&
           p.at(int(std::floor(q.x / TILE)), int(std::floor((q.y + .1) / TILE)));
  return prairie::floor(p, biomes, site, q.u, 2) == std::optional<double>(q.y) &&
         ground(p, q.x - 2) == ground(p, q.x + 2);
}
inline std::optional<Perch> landingFor(const World &p, const std::vector<generation::Biome> &biomes,
                                       const std::vector<generation::Tree> &trees, Habitat &habitat,
                                       botany::Library &library, const Bird &b,
                                       const std::array<Bird *, 8> &all, size_t allCount,
                                       const Base &s, bool wet, const std::optional<Eye> &e,
                                       const std::optional<Perch> &old) {
  std::optional<Perch> best;
  double score = -std::numeric_limits<double>::infinity();
  auto evaluate = [&](const Perch &q) {
    double dx = wrapDelta(b.x, q.x, p.width()), d = std::hypot(dx, q.y - b.y);
    if (d > 202 || !clearOfBase(p, s, q.x) || (old && distance(p, old->x, old->y, q.x, q.y) < 27) ||
        (e && distance(p, e->x, e->y, q.x, q.y) < 49))
      return;
    for (size_t i = 0; i < allCount; ++i)
      if (all[i] != &b && all[i]->perch &&
          distance(p, all[i]->perch->x, all[i]->perch->y, q.x, q.y) < 24)
        return;
    double v = (q.tree >= 0 ? 320 : 0) - d + .16 * b.course * dx;
    if (v > score) {
      score = v;
      best = q;
      best->world = true;
    }
  };
  habitat.near(p, trees, b.x, 150, [&](size_t i, const auto &) {
    const auto &c = habitat.crown(p, biomes, trees, i, library);
    for (int j = 0; j < c.count; ++j)
      evaluate(c.points[j]);
  });
  if (best || !wet)
    return best;
  for (int j = -9; j <= 9; ++j) {
    double x = wrap((std::floor(b.x / TILE) + j + .5) * TILE, p.width()), y = ground(p, x);
    if (ground(p, x - 5) == y && ground(p, x + 5) == y &&
        p.at(int(std::floor(x / TILE)), int(std::floor((y + .1) / TILE))))
      evaluate(Perch{x, y, 0, -1, true});
  }
  return best;
}
inline double cruiseFloor(const World &p, const std::vector<generation::Tree> &trees,
                          Habitat &habitat, const Bird &b, const Base &s) {
  double high = std::numeric_limits<double>::infinity();
  for (int d : {-12, 0, 18, 36, 55})
    high = std::min(high, ground(p, b.x + d * b.course) - 48);
  habitat.near(p, trees, b.x + b.course * 25, 49, [&](size_t, const auto &t) {
    high = std::min(high, t.y - t.height * (t.kind == "roble" ? 1.52 : 1.18) - 11);
  });
  if (!clearOfBase(p, s, b.x))
    high = std::min(high, ground(p, b.x) - 102);
  return high;
}
inline void move(const World &p, Bird &b, double dx, double y, double max, double dt) {
  double dy = y - b.y, mag = std::hypot(dx, dy), k = mag ? std::min(1., max * dt / mag) : 0,
         x = wrap(b.x + dx * k, p.width()), ceiling = ground(p, x);
  if (ceiling + 1 < b.y && std::abs(dx) > .1) {
    b.y -= max * dt;
    return;
  }
  b.x = x;
  b.y = std::min(ceiling, b.y + dy * k);
  if (std::abs(dx) > .8)
    b.dir = (dx > 0) - (dx < 0);
}
inline void release(Bird &b, const Perch &old) {
  b.perch.reset();
  b.reason.clear();
  b.avoid = old;
  b.up = .56;
  b.mode = "traslado";
  b.retry = .58;
  b.timer = 7.5 + 1.5 * b.phase;
}
inline void step(const World &p, const std::vector<generation::Biome> &biomes,
                 const std::vector<generation::Tree> &trees, Habitat &habitat,
                 botany::Library &library, Pair &g, Bird &b, const std::array<Bird *, 8> &all,
                 size_t allCount, Weather w, const std::optional<Eye> &e, const Base &s,
                 double dt) {
  if (!b.course) {
    b.course = b.side;
    b.id = "V/" + std::to_string(g.site.tx) + (b.side < 0 ? "/a" : "/b");
    b.timer = (b.side < 0 ? 6 : 14) + b.phase * .8;
    b.up = 0;
    b.airScan = 0;
    b.retry = 0;
  }
  b.clock += dt;
  b.retry = std::max(0., b.retry - dt);
  b.timer -= dt;
  b.up = std::max(0., b.up - dt);
  auto bio = biomes[wrapi(int(std::floor(b.x / TILE)), p.cols)];
  bool rain = (bio == generation::Prairie || bio == generation::Template) &&
              (w.soon || w.rain || w.wet > (b.side < 0 ? .23 : .12));
  if (b.perch &&
      (!perchValid(p, biomes, trees, g.site, *b.perch) || !clearOfBase(p, s, b.perch->x) ||
       (e && b.mode == "posada" && distance(p, e->x, e->y, b.x, b.y - 5) < 43))) {
    auto old = *b.perch;
    release(b, old);
  }
  if (b.perch && rain)
    b.reason = "lluvia";
  if (b.perch && !rain && b.reason == "lluvia") {
    b.perch.reset();
    b.reason.clear();
    b.timer = 8 + b.phase;
    b.mode = "planeo";
    b.avoid.reset();
  }
  if (b.perch && b.reason == "descanso" && b.mode == "posada" && (b.stay -= dt) <= 0) {
    auto old = *b.perch;
    release(b, old);
  }
  bool anotherRest = false;
  for (const auto &q : g.birds)
    if (&q != &b && q.reason == "descanso")
      anotherRest = true;
  bool wantsRest = b.timer <= 0 && !anotherRest;
  if (!b.perch && !b.up && !b.retry && (rain || wantsRest)) {
    auto q = landingFor(p, biomes, trees, habitat, library, b, all, allCount, s, rain, e, b.avoid);
    b.retry = q && q->tree >= 0 ? 1 : .95;
    if (q) {
      q->u = wrapDelta(g.site.x, q->x, p.width());
      b.perch = q;
      b.reason = rain ? "lluvia" : "descanso";
      b.stay = 2.8 + .28 * b.phase;
    } else if (!rain)
      b.timer = 1.8;
    b.avoid.reset();
  }
  double fold = 0;
  if (b.perch) {
    const auto &q = *b.perch;
    double dx = wrapDelta(b.x, q.x, p.width()), d = std::hypot(dx, b.y - q.y);
    if (d < 1) {
      b.x = q.x;
      b.y = q.y;
      b.mode = "posada";
      fold = 1;
      if (q.tree >= 0 && size_t(q.tree) < trees.size()) {
        double v = wrapDelta(trees[q.tree].x, q.x, p.width());
        int sign = (v > 0) - (v < 0);
        b.dir = sign ? sign : b.course;
      } else
        b.dir = b.course;
    } else {
      b.mode = "descenso";
      move(p, b, dx, q.y, 72, dt);
      fold = .6 * clamp(1 - d / 20, 0., 1.);
    }
  } else {
    b.airScan -= dt;
    if (b.airScan <= 0 || !std::isfinite(b.high)) {
      b.high = cruiseFloor(p, trees, habitat, b, s);
      b.airScan = .19;
    }
    if (b.up) {
      b.mode = "traslado";
      move(p, b, b.course * 5, b.y - 18, 53, dt);
    } else {
      b.mode = "planeo";
      double dx = b.course * (39 + 3 * std::sin(b.clock * .54 + b.phase));
      move(p, b, dx, b.high - 8 - 6 * std::cos(b.clock * .69 + b.phase),
           std::hypot(dx, clamp(b.high - 9 - b.y, -65., 58.)), dt);
    }
  }
  b.u = wrapDelta(g.site.x, b.x, p.width());
  b.fold += clamp(fold - b.fold, -4.8 * dt, 2.9 * dt);
}
inline Pair pairAt(const World &w, const std::vector<generation::Tree> &trees,
                   const prairie::Site &site) {
  Pair pair;
  pair.site = site;
  double high = *std::min_element(site.ground.begin(), site.ground.end()) - 47;
  for (const auto &t : trees)
    if (t.kind == "roble" && !t.cut && std::abs(wrapDelta(site.x, t.x, w.width())) < 94)
      high = std::min(high, t.y - t.height * 1.13 - 2);
  Rng rng(site.seed);
  for (int i = 0; i < 6; ++i)
    rng.next();
  int i = 0;
  for (int side : {-1, 1}) {
    auto &b = pair.birds[i++];
    b.side = b.dir = side;
    b.u = side * 38;
    b.x = wrap(site.x + b.u, w.width());
    b.y = high - (side < 0 ? 0 : 13);
    b.phase = rng.next() * prairie::TAU;
  }
  return pair;
}
struct Flock {
  bool enabled = false;
  std::vector<Pair> pairs;
  void reset(const generation::Planet &p, const prairie::Life &life) {
    enabled = true;
    pairs.clear();
    if (!life.enabled)
      return;
    for (const auto &g : life.groups)
      pairs.push_back(pairAt(p.world, p.trees, g.site));
  }
  void step(const World &p, const std::vector<generation::Biome> &biomes,
            const std::vector<generation::Tree> &trees, Habitat &habitat, botany::Library &library,
            Weather w, const std::optional<Eye> &e, const Base &s, double dt) {
    if (!enabled)
      return;
    std::array<Bird *, 8> all{};
    size_t n = 0;
    for (auto &g : pairs)
      for (auto &b : g.birds)
        all[n++] = &b;
    for (auto &g : pairs)
      for (auto &b : g.birds)
        sail::step(p, biomes, trees, habitat, library, g, b, all, n, w, e, s, dt);
  }
};
} // namespace vy::sail

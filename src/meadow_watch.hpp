#pragma once
#include "catalog_risk.hpp"
#include "combat.hpp"
#include "prairie.hpp"
#include "ship_surface.hpp"
namespace vy::watch {
// Original1.6.7 meadow_watch. Staged native core: deliberately not wired into App or saves.
// A local garden is not evidence of catalogue danger1. No generated ground or random draws.
struct Home { double x = 0, foot = 0; };
struct Plan {
  std::string id;
  bool wheel = false;
  double base = 0, floor = 0, phase = 0;
  int siteTx = 0;
};
inline bool eligible(const catalog::Body &body) {
  return body.kind == "planeta" && body.type == "garden" && body.danger == 1 &&
         hash2(body.seed, 41, 0x73c891ab) >= .42;
}
inline std::optional<Plan> plan(const catalog::Body &body, const generation::Planet &p,
                               Home home, const std::vector<prairie::Site> &sites) {
  if (!eligible(body))
    return {};
  const auto &w = p.world;
  for (const auto &site : sites) {
    int side = hash2(site.tx, 3, body.seed) > .5 ? 1 : -1;
    for (int span : {9, 8, 10, 7})
      for (int sign : {side, -side}) {
        double x = wrap(site.x + sign * span * TILE, w.width()), y = w.surfaceAt(x);
        int towards = -sign;
        if (p.biomes[wrapi(int(std::floor(x / TILE)), w.cols)] != generation::Prairie ||
            std::abs(wrapDelta(home.foot, x, w.width())) < 18 * TILE ||
            std::abs(wrapDelta(w.spawnX, x, w.width())) < 15 * TILE)
          continue;
        bool wheel = hash2(site.tx, 5, body.seed) < .5;
        for (int d : {0, 1, 2, 3})
          if (w.surfaceAt(x + d * towards * TILE) != y ||
              !combat::boxClear(w, x + d * towards * TILE, y - 17, 12, 17))
            wheel = false;
        double height = wheel ? 24 : 48;
        if (!combat::boxClear(w, x, y - height, 14, 10) ||
            combat::firstWall(w, x, y - height, wrapDelta(x, site.x, w.width()),
                              site.y - 26 - (y - height)) != combat::INF)
          continue;
        return Plan{std::string(wheel ? "R" : "D") + "/pradera/" + std::to_string(site.tx),
                    wheel, x, y, sign > 0 ? combat::PI : 0, site.tx};
      }
  }
  return {};
}
inline Home home(const generation::Planet &p) {
  double x = ship::berth(p.world, p.trees, p.world.spawnX + 6 * TILE);
  return {x, ship::foot(p.world, x)};
}
inline std::optional<Plan> plan(const catalog::Body &body, const generation::Planet &p) {
  auto h = home(p);
  return plan(body, p, h, prairie::sites(p, h.x));
}
// Return a normal combat actor, not a special AI. The owner must append once and supply
// coherent roster/save validation before this can become a playable encounter.
inline combat::Robot instantiate(const Plan &p) {
  return combat::Robot(combat::Site{p.base, p.floor, p.phase, false}, p.id, p.wheel);
}
enum class Reading { None, Possible, Yes };
// A scoped equivalent of the original WeakMap entry. Bound to a copied body; no global
// cache, dangling pointer or cross-body reuse. A computed absence is cached too.
class Survey {
  catalog::Body body;
  bool surveyed = false;
  std::optional<Plan> result;
public:
  explicit Survey(catalog::Body b) : body(std::move(b)) {}
  Reading reading(const std::optional<std::vector<std::string>> &savedUnits = {}) const {
    if (!eligible(body))
      return Reading::None;
    if (savedUnits) {
      for (const auto &id : *savedUnits)
        if (id.find("/pradera/") != std::string::npos)
          return Reading::Yes;
      return Reading::None;
    }
    return surveyed ? (result ? Reading::Yes : Reading::None) : Reading::Possible;
  }
  const std::optional<Plan> &inspect(const generation::Planet &p, Home h,
                                    const std::vector<prairie::Site> &sites) {
    if (!surveyed) {
      result = plan(body, p, h, sites);
      surveyed = true;
    }
    return result;
  }
  const std::optional<Plan> &inspect(const generation::Planet &p) {
    auto h = home(p);
    return inspect(p, h, prairie::sites(p, h.x));
  }
};
} // namespace vy::watch

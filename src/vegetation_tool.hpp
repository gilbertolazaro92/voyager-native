#pragma once
#include "drill.hpp"
#include "ecology.hpp"
#include "tree_art.hpp"
namespace vy::ecology {
struct Target {
  bool tree = false;
  size_t index = 0;
  int x = 0, y = 0;
};
struct Tool {
  FloraSpatialIndex treeIndex207,plantIndex207;
  std::optional<Target> target, ray, completed;
  bool stopped = false, firing = false;
  double progress = 0;
  std::map<size_t, Raster> herbs;
  void reset() {
    target.reset();
    ray.reset();
    completed.reset();
    stopped = firing = false;
    progress = 0;
  }
  void destroy() {
    reset();
    herbs.clear();
  }
  std::optional<Target> point(const World &w, const std::vector<generation::Tree> &trees,
                              const std::vector<generation::Plant> &plants,
                              const std::vector<bool> &forest, botany::Library &library, double x,
                              double y) {
    if (!std::isfinite(x) || !std::isfinite(y))
      return {};
    auto make = [&](bool tree, size_t i, double xx, double yy) {
      return Target{tree, i, int(std::floor(wrap(xx, w.width()) / TILE)),
                    int(std::floor(yy / TILE))};
    };
    const auto* treeCandidates=treeIndex207.tryCandidates(trees,w.width(),x-100,200);
    for (size_t k = treeCandidates?treeCandidates->size():trees.size(); k-- > 0;) {
      size_t i=treeCandidates?(*treeCandidates)[k]:k;
      const auto &t = trees[i];
      double dx = wrapDelta(t.x, x, w.width()), dy = y - t.y;
      if (t.cut || std::abs(dx) > 100 || dy < -125 || dy > 2)
        continue;
      if (botany::canopyKind(t.kind)) {
        if (botany::botanicalHit(library.shape(t, forest.at(i)), dx, dy))
          return make(true, i, t.x, t.y);
      } else {
        double k = t.phase == 0 ? .26 : t.phase == 1 ? .62 : 1;
        if (std::abs(dx) <= std::max(3, jr(t.width * k)) * .5 + 2 &&
            dy >= -std::max(4, jr(t.height * k)))
          return make(true, i, t.x, t.y);
      }
    }
    const auto* plantCandidates=plantIndex207.tryCandidates(plants,w.width(),x-12,24);
    for (size_t k = plantCandidates?plantCandidates->size():plants.size(); k-- > 0;) {
      size_t i=plantCandidates?(*plantCandidates)[k]:k;
      const auto &p = plants[i];
      double dx = wrapDelta(p.x, x, w.width()), dy = y - p.y;
      if (p.cut || p.drop.empty() || std::abs(dx) > 12 || dy < -16 || dy > 2)
        continue;
      if (p.kind == "hierba" || p.kind == "matorral" || p.kind == "liquen") {
        auto it = herbs.find(i);
        if (it == herbs.end()) {
          if (herbs.size() >= 32)
            herbs.clear();
          it = herbs.emplace(i, landscape::plant(p)).first;
        }
        int u = int(std::floor(dx + 11)), v = int(std::floor(dy + 15));
        if (u >= 0 && u < 23 && v >= 0 && v < 17 && it->second.data[(v * 23 + u) * 4 + 3] > 48)
          return make(false, i, p.x, p.y);
      } else {
        double h = p.kind == "hongo" ? 8 : p.kind == "cristalillo" ? 11 : p.kind == "hueso" ? 5 : 0;
        if (h && std::abs(dx) <= 4 && dy >= -(h * (.6 + (p.variant ? p.variant : .5) * .6) + 2))
          return make(false, i, p.x, p.y);
      }
    }
    return {};
  }
  //276 plantInReach (vegetation.js 1.8.4): nearest uncut drop plant within
  //range; ties keep the LAST candidate (d <= best), range edge inclusive.
  std::optional<Target> plantInReach(const std::vector<generation::Plant> &plants, double width,
                                     double px, double range = 20) {
    if (!std::isfinite(width) || width <= 0 || !std::isfinite(px) || !std::isfinite(range) || range < 0)
      return {};
    const auto *candidates = plantIndex207.tryCandidates(plants, width, px - range, 2 * range);
    std::optional<Target> best;
    double bestD = range;
    for (size_t k = 0; k < (candidates ? candidates->size() : plants.size()); ++k) {
      size_t i = candidates ? (*candidates)[k] : k;
      const auto &p = plants[i];
      if (p.cut || p.drop.empty())
        continue;
      double d = std::abs(wrapDelta(px, p.x, width));
      if (d <= bestD) {
        bestD = d;
        best = Target{false, i, int(std::floor(wrap(p.x, width) / TILE)), int(std::floor(p.y / TILE))};
      }
    }
    return best;
  }
  //276 treeNear (world.js 1.8.4) behind treeInReach: nearest standing tree;
  //ties keep the LOWEST original index (strict <, then index < bestIndex).
  std::optional<Target> treeInReach(const std::vector<generation::Tree> &trees, double width,
                                    double px, double range = 22) {
    if (!std::isfinite(width) || width <= 0 || !std::isfinite(px) || !std::isfinite(range) || range < 0)
      return {};
    const auto *candidates = treeIndex207.tryCandidates(trees, width, px - range, 2 * range);
    std::optional<Target> best;
    double bestD = range;
    size_t bestIndex = SIZE_MAX;
    for (size_t k = 0; k < (candidates ? candidates->size() : trees.size()); ++k) {
      size_t i = candidates ? (*candidates)[k] : k;
      const auto &t = trees[i];
      if (t.cut)
        continue;
      double d = std::abs(wrapDelta(px, t.x, width));
      if (d < bestD || (best && d == bestD && i < bestIndex)) {
        bestD = d;
        bestIndex = i;
        best = Target{true, i, int(std::floor(wrap(t.x, width) / TILE)), int(std::floor(t.y / TILE))};
      }
    }
    return best;
  }
  // Returns true when vegetation owns this gesture; terrain cannot chain into it.
  bool step(const World &w, const std::vector<generation::Tree> &trees,
            const std::vector<generation::Plant> &plants, const std::vector<bool> &forest,
            botany::Library &library, Player &p, double dt, bool held, bool pointer, double x,
            double y, double drive, bool eligible, double &swing) {
    completed.reset();
    firing = false;
    if (!held)
      reset();
    if (held && stopped) {
      ray.reset();
      return true;
    }
    std::optional<Target> goal = held ? target : std::optional<Target>{};
    if (goal) {
      bool cut = goal->tree ? trees.at(goal->index).cut : plants.at(goal->index).cut;
      if (cut || !inMiningRange(w, p.x, p.y, goal->x, goal->y, p.facing)) {
        stopped = true;
        progress = 0;
        ray.reset();
        return true;
      }
    } else if (eligible && pointer && !drill::point(w, x, y))
      goal = point(w, trees, plants, forest, library, x, y);
    ray = goal;
    if (!goal)
      return false;
    bool fire = held && inMiningRange(w, p.x, p.y, goal->x, goal->y, p.facing);
    if (!fire) {
      progress = 0;
      return true;
    }
    target = goal;
    firing = true;
    double dx = wrapDelta(p.x, (goal->x + .5) * TILE, w.width());
    if (std::abs(dx) > 4 && std::abs(drive) < .15)
      p.facing = dx > 0 ? 1 : -1;
    double duration = goal->tree ? .3 : plants[goal->index].drop == "fiber" ? .18 : .5;
    progress += dt / duration;
    swing = std::min(1., swing + dt * 5);
    if (progress >= 1) {
      completed = goal;
      target.reset();
      progress = 0;
      stopped = true;
    }
    return true;
  }
};
} // namespace vy::ecology

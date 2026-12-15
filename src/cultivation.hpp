#pragma once
#include "ecology.hpp"
#include "flora_columns.hpp"
#include <set>
namespace vy::cultivation {
// Original world.js plantar/updateTrees. No habitat/vestige reservations exist in
// the native surface yet; no ship-distance or onGround restriction is invented.
struct Planted {
  int column = 0;
  std::string kind;
  int phase = 0;
  double time = 0;
};
using Garden = std::vector<Planted>;
inline bool species(const std::string &s) {
  return s == "roble" || s == "abeto" || s == "cactus" || s == "muerto" || s == "cristal" ||
         s == "seco";
}
inline void validate(const Garden &g, int cols) {
  if (g.size() > size_t(cols))
    throw std::runtime_error("Too many planted trees");
  std::set<int> columns;
  for (const auto &t : g)
    if (t.column < 0 || t.column >= cols || !columns.insert(t.column).second || !species(t.kind) ||
        t.phase < 0 || t.phase > 2 || !std::isfinite(t.time) || t.time < 0 ||
        t.time >= (t.phase == 0   ? 14
                   : t.phase == 1 ? 34
                                  : 1) ||
        (t.phase == 2 && t.time != 0))
      throw std::runtime_error("Invalid planted tree continuation");
}
namespace detail216 {
inline std::optional<generation::Tree>
candidate(const World &w, const std::vector<generation::Biome> &biomes, bool sterile,
          const std::vector<generation::Tree> &trees, int tx, const std::string &kind,
          const FloraColumns216 *occupied) {
  if (sterile)
    return {};
  int x = wrapi(tx, w.cols), b = int(biomes.at(x));
  if (b < 0 || b > int(generation::Prairie))
    return {};
  const auto &r = generation::treeRules[b];
  int y = int(w.surface[x] / TILE), soil = w.at(x, y);
  if (std::find(r.soil.begin(), r.soil.end(), soil) == r.soil.end())
    return {};
  if(occupied&&occupied->ready()) {
    if(occupied->contains(x))return {};
  } else {
    for (const auto &t : trees)
      if (!t.cut && int(t.x / TILE) == x)
        return {};
  }
  Rng rng(w.seed ^ (uint32_t(x) * 2654435761u));
  generation::Tree t;
  t.x = x * TILE + TILE / 2;
  t.y = int(w.surface[x]);
  t.kind = kind.empty() ? r.kind : kind;
  t.blocks = r.blocks;
  t.height = generation::round(r.blocks * TILE * (.85 + rng.next() * .3));
  t.width = generation::round(t.height * (std::string(r.kind) == "cactus" ? .42 : .62));
  t.variant = rng.next();
  t.phase = 0;
  t.planted = 1;
  return t;
}
} // namespace detail216
inline std::optional<generation::Tree>
candidate(const World &w, const std::vector<generation::Biome> &biomes, bool sterile,
          const std::vector<generation::Tree> &trees, int tx, const std::string &kind = "") {
  return detail216::candidate(w,biomes,sterile,trees,tx,kind,nullptr);
}
inline bool plant(const World &w, const std::vector<generation::Biome> &biomes, bool sterile,
                  std::vector<generation::Tree> &trees, Inventory &bag, int column, int slot,
                  bool free = true) {
  if (!free || !bag.index(slot) || !bag.slots[slot] || bag.slots[slot].id != 11)
    return false;
  auto t = candidate(w, biomes, sterile, trees, column);
  if (!t)
    return false;
  // Bound retained history by live specimens. Called only from a released-tool
  // inventory action; callers invalidate indexed art/selection caches on success.
  auto next = trees;
  next.erase(
      std::remove_if(next.begin(), next.end(), [](const auto &t) { return t.planted && t.cut; }),
      next.end());
  next.push_back(*t); // Allocate before consuming the seed.
  if (!bag.removeAt(slot, 11, 1))
    return false;
  trees.swap(next);
  return true;
}
inline std::vector<size_t> grow(std::vector<generation::Tree> &trees, double dt) {
  if (!std::isfinite(dt) || dt < 0)
    throw std::runtime_error("Invalid growth timestep");
  std::vector<size_t> changed;
  for (size_t i = 0; i < trees.size(); ++i) {
    auto &t = trees[i];
    if (t.phase >= 2 || t.cut)
      continue;
    t.time += dt;
    if (t.time >= (t.phase == 0 ? 14 : 34)) {
      ++t.phase;
      t.time = 0;
      changed.push_back(i);
    }
  }
  return changed;
}
inline Garden capture(const std::vector<generation::Tree> &trees) {
  Garden g;
  for (const auto &t : trees)
    if (t.planted && !t.cut)
      g.push_back({int(t.x / TILE), t.kind, t.phase, t.time});
  return g;
}
inline void install(const Garden &g, const World &w, const generation::Planet &p,
                    std::vector<generation::Tree> &trees) {
  validate(g, w.cols);
  auto next = trees;
  for (const auto &t : next)
    if (t.planted)
      throw std::runtime_error("Garden already installed");
  FloraColumns216 occupied(g.size()<2?0:w.cols,next,FloraColumns216::Rule::Plant);
  for (const auto &q : g) {
    auto t = detail216::candidate(w, p.biomes, p.sterile, next, q.column, q.kind, &occupied);
    if (!t)
      throw std::runtime_error("Planted tree has invalid soil/overlaps live tree");
    t->phase = q.phase;
    t->time = q.time;
    next.push_back(*t);
    occupied.mark(q.column);
  }
  trees.swap(next);
}
inline void validate(const Garden &g, const World &w, const generation::Planet &p,
                     const ecology::State &flora) {
  auto ts = p.trees;
  auto ps = p.plants;
  ecology::install(flora, ts, ps);
  install(g, w, p, ts);
}
} // namespace vy::cultivation

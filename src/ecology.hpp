#pragma once
#include "inventory.hpp"
#include "world_generation.hpp"
#include "flora_spatial_index.hpp"
namespace vy::ecology {
// Generated vegetation only: no planting, growth, fire, regrowth or travelling ecology.
struct State {
  uint32_t random = 1;
  size_t trees = 0, plants = 0;
  std::vector<size_t> cutTrees, cutPlants;
};
inline void validate(const State &s) {
  if (s.trees > 1000000 || s.plants > 1000000)
    throw std::runtime_error("Invalid native flora counts");
  auto list = [](const auto &v, size_t total) {
    if (v.size() > total)
      throw std::runtime_error("Invalid native flora cuts");
    for (size_t i = 0; i < v.size(); ++i)
      if (v[i] >= total || (i && v[i] <= v[i - 1]))
        throw std::runtime_error("Invalid/duplicate/unsorted native flora index");
  };
  list(s.cutTrees, s.trees);
  list(s.cutPlants, s.plants);
}
inline void validate(const State &s, const generation::Planet &p) {
  validate(s);
  if (s.trees != p.trees.size() || s.plants != p.plants.size())
    throw std::runtime_error("Native flora does not match planet identity");
}
inline State capture(const std::vector<generation::Tree> &trees,
                     const std::vector<generation::Plant> &plants, uint32_t random) {
  State s;
  s.random = random;
  s.trees = std::count_if(trees.begin(), trees.end(), [](const auto &t) { return !t.planted; });
  s.plants = plants.size();
  for (size_t i = 0; i < trees.size(); ++i)
    if (!trees[i].planted && trees[i].cut)
      s.cutTrees.push_back(i);
  for (size_t i = 0; i < plants.size(); ++i)
    if (plants[i].cut)
      s.cutPlants.push_back(i);
  return s;
}
inline void install(const State &s, std::vector<generation::Tree> &trees,
                    std::vector<generation::Plant> &plants) {
  validate(s);
  if (s.trees != trees.size() || s.plants != plants.size())
    throw std::runtime_error("Flora installation mismatch");
  for (auto &t : trees)
    t.cut = 0;
  for (auto &p : plants)
    p.cut = 0;
  for (auto i : s.cutTrees)
    trees[i].cut = 1;
  for (auto i : s.cutPlants)
    plants[i].cut = 1;
}
struct Loot {
  bool changed = false;
  int wood = 0, seeds = 0, fiber = 0, crystal = 0;
};
// Exact original harvesting capacity semantics: the object is removed even if
// the bag is full; tree seeds are rolled only when at least one wood unit fits.
inline Loot chop(generation::Tree &t, Inventory &bag, bool grounded, Rng &random) {
  if (t.cut || !grounded)
    return {};
  Loot out;
  out.changed = true;
  if (bag.room(8) > 0) {
    int wood = t.kind == "cactus" || t.kind == "seco" || t.kind == "muerto" ? 1 : 2;
    out.wood = bag.add(8, wood);
    int seeds = random.next() < .65 ? 1 + (t.blocks >= 5) : 0;
    out.seeds = bag.add(11, seeds);
  }
  t.cut = 1;
  return out;
}
inline Loot collect(generation::Plant &p, Inventory &bag) {
  if (p.cut || p.drop.empty())
    return {};
  Loot out;
  out.changed = true;
  if (p.drop == "fiber")
    out.fiber = bag.add(9, 1);
  else if (p.drop == "crystal")
    out.crystal = bag.add(10, 1);
  p.cut = 1;
  return out;
}
inline Loot undermine(const World &w, std::vector<generation::Tree> &trees,
                      std::vector<generation::Plant> &plants, Inventory &bag, int tx, int ty,
                      FloraSpatialIndex*treeIndex=nullptr,FloraSpatialIndex*plantIndex=nullptr) {
  Loot out;
  tx = wrapi(tx, w.cols);
  if(treeIndex&&treeIndex==plantIndex)throw std::runtime_error("Flora indices must be distinct");
  // Complete both fallible queries before changing vegetation or inventory.
  const auto*treeCandidates=treeIndex?treeIndex->tryCandidates(trees,w.width(),tx*TILE,TILE):nullptr;
  const auto*plantCandidates=plantIndex?plantIndex->tryCandidates(plants,w.width(),tx*TILE,TILE):nullptr;
  auto tree=[&](size_t i){auto&t=trees[i];
    if (!t.cut && int(std::floor(t.x / TILE)) == tx && int(std::floor(t.y / TILE)) == ty) {
      t.cut = 1;
      out.changed = true;
      out.wood += bag.add(8, 2);
    }
  };
  if(treeCandidates)for(size_t i:*treeCandidates)tree(i);
  else for(size_t i=0;i<trees.size();++i)tree(i);
  auto plant=[&](size_t i){auto&p=plants[i];
    if (!p.cut && int(std::floor(p.x / TILE)) == tx && int(std::floor(p.y / TILE)) == ty) {
      auto n = collect(p, bag);
      if (p.drop.empty())
        p.cut = 1;
      out.changed = true;
      out.fiber += n.fiber;
      out.crystal += n.crystal;
    }
  };
  if(plantCandidates)for(size_t i:*plantCandidates)plant(i);
  else for(size_t i=0;i<plants.size();++i)plant(i);
  return out;
}
} // namespace vy::ecology

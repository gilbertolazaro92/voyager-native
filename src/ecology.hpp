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
  // 1.8.2 · changed=false también cuando la operación se rechazó por bolsa
  // llena (antes changed=true con botín cero y el objeto igualmente retirado).
  bool blocked = false;
};
inline int dropItem(const std::string &drop) {
  return drop == "fiber" ? 9 : drop == "crystal" ? 10 : -1;
}
// 1.8.2 · floraPlan: la flora que perdería su apoyo al excavar la celda y el
// botín que soltaría (árboles siempre 2 de madera; plantas sólo las que
// sueltan algo). Los índices de árbol/planta siempre se consultan antes de
// cualquier mutación, como en la versión original.
struct FloraPlan {
  int x = 0, y = 0;              // celda (x envuelto)
  std::vector<size_t> trees, plants; // índices de árbol/planta a retirar
  std::vector<Drop> drops;       // botín conjunto de la celda
};
inline FloraPlan floraPlan(const World &w, std::vector<generation::Tree> &trees,
                           std::vector<generation::Plant> &plants, int tx, int ty,
                           FloraSpatialIndex *treeIndex = nullptr,
                           FloraSpatialIndex *plantIndex = nullptr) {
  if (treeIndex && plantIndex == treeIndex)
    throw std::runtime_error("Flora indices must be distinct");
  tx = wrapi(tx, w.cols);
  FloraPlan plan;
  plan.x = tx;
  plan.y = ty;
  // Complete both fallible queries before changing vegetation or inventory.
  const auto *treeCandidates =
      treeIndex ? treeIndex->tryCandidates(trees, w.width(), tx * TILE, TILE) : nullptr;
  const auto *plantCandidates =
      plantIndex ? plantIndex->tryCandidates(plants, w.width(), tx * TILE, TILE) : nullptr;
  auto tree = [&](size_t i) {
    auto &t = trees[i];
    if (!t.cut && int(std::floor(t.x / TILE)) == tx && int(std::floor(t.y / TILE)) == ty) {
      plan.trees.push_back(i);
      plan.drops.push_back({8, 2});
    }
  };
  if (treeCandidates)
    for (size_t i : *treeCandidates)
      tree(i);
  else
    for (size_t i = 0; i < trees.size(); ++i)
      tree(i);
  auto plant = [&](size_t i) {
    auto &p = plants[i];
    if (!p.cut && int(std::floor(p.x / TILE)) == tx && int(std::floor(p.y / TILE)) == ty) {
      plan.plants.push_back(i);
      int id = dropItem(p.drop);
      if (id >= 0)
        plan.drops.push_back({id, 1});
    }
  };
  if (plantCandidates)
    for (size_t i : *plantCandidates)
      plant(i);
  else
    for (size_t i = 0; i < plants.size(); ++i)
      plant(i);
  return plan;
}
// Efectos de una flora cuyo botín ya ha sido entregado (applyFloraPlan).
inline Loot applyFloraPlan(const FloraPlan &plan, std::vector<generation::Tree> &trees,
                           std::vector<generation::Plant> &plants) {
  Loot out;
  for (size_t i : plan.trees) {
    auto &t = trees[i];
    if (t.cut)
      continue;
    t.cut = 1;
    out.changed = true;
    out.wood += 2;
  }
  for (size_t i : plan.plants) {
    auto &p = plants[i];
    if (p.cut)
      continue;
    p.cut = 1;
    out.changed = true;
    int id = dropItem(p.drop);
    if (id == 9)
      out.fiber += 1;
    else if (id == 10)
      out.crystal += 1;
  }
  return out;
}
// 1.8.2 · La tala es irreversible: la madera y las semillas deben caber
// juntas. Con el saco lleno no se corta nada ni se consumen semillas.
inline Loot chop(generation::Tree &t, Inventory &bag, bool grounded, Rng &random) {
  if (t.cut || !grounded)
    return {};
  int wood = t.kind == "cactus" || t.kind == "seco" || t.kind == "muerto" ? 1 : 2;
  // No consumas el azar de las semillas si ni siquiera cabe la madera.
  if (bag.room(8) < wood) {
    Loot out;
    out.blocked = true;
    return out;
  }
  int seeds = random.next() < .65 ? 1 + (t.blocks >= 5) : 0;
  std::vector<Drop> drops{{8, wood}};
  if (seeds)
    drops.push_back({11, seeds});
  if (!bag.addAll(drops)) {
    Loot out;
    out.blocked = true;
    return out;
  }
  Loot out;
  out.changed = true;
  out.wood = wood;
  out.seeds = seeds;
  t.cut = 1;
  return out;
}
// 1.8.2 recogerPlanta · la mata sólo se retira si su botín cabe entero.
inline Loot collect(generation::Plant &p, Inventory &bag) {
  if (p.cut || p.drop.empty())
    return {};
  int id = dropItem(p.drop);
  if (id < 0)
    return {};
  if (!bag.addAll({{id, 1}})) {
    Loot out;
    out.blocked = true;
    return out;
  }
  Loot out;
  out.changed = true;
  if (id == 9)
    out.fiber = 1;
  else
    out.crystal = 1;
  p.cut = 1;
  return out;
}
// 1.8.2 · derribarSinSuelo: toda la celda se reserva como un único lote
// (floraPlan) antes de tocar nada; si no cabe, no se retira ningún apoyo.
// Con `prepared`/`dropsReserved` el lote (incluido el del tile) ya fue
// reservado por el llamador y añadidas sus unidades; sólo falta retirar.
inline Loot undermine(const World &w, std::vector<generation::Tree> &trees,
                      std::vector<generation::Plant> &plants, Inventory &bag, int tx, int ty,
                      FloraSpatialIndex*treeIndex=nullptr,FloraSpatialIndex*plantIndex=nullptr,
                      const FloraPlan*prepared=nullptr,bool dropsReserved=false) {
  FloraPlan owned;
  if (!prepared) {
    owned = floraPlan(w, trees, plants, tx, ty, treeIndex, plantIndex);
    prepared = &owned;
  } else if (treeIndex || plantIndex)
    throw std::runtime_error("Prepared flora plan needs no indices");
  if (!dropsReserved && !bag.addAll(prepared->drops)) {
    Loot out;
    out.blocked = true;
    return out;
  }
  return applyFloraPlan(*prepared, trees, plants);
}
} // namespace vy::ecology

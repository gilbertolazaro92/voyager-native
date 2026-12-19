// Ronda-253 · 1.8.2 «botín/excavación atómicos»: canAddAll/addAll (inventory.js
// 1.8.2), tala y minería transaccionales (troceo, fauna y terreno o nada).
// Self-contained: no unversioned reference fixtures; pins the 1.8.2 contract,
// NOT the pre-1.8.2 "remove even if full" semantics (see changelog 1.8.2).
#include "../src/harvest.hpp"
#include "../src/ecology.hpp"
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>
using namespace vy;
using namespace vy::ecology;
static int checks = 0;
static void check(bool ok, const std::string &s) {
  ++checks;
  if (!ok)
    throw std::runtime_error(s);
}
static World flatWorld() {
  World w;
  w.cols = 16;
  w.rows = 16;
  w.tiles.assign(size_t(w.cols) * w.rows, 3);
  w.original = w.tiles;
  w.surface.resize(16);
  for (int x = 0; x < 16; ++x)
    w.refresh(x);
  return w;
}
static Inventory fullBag() {
  Inventory v;
  for (auto &s : v.slots)
    s = {6, 64, false};
  return v;
}
static generation::Tree treeAt(double x, double y, const char *kind = "roble", int blocks = 5) {
  generation::Tree t;
  t.x = x;
  t.y = y;
  t.kind = kind;
  t.blocks = blocks;
  t.height = 48;
  t.width = 24;
  return t;
}
static generation::Plant plantAt(double x, double y, const char *drop) {
  generation::Plant p;
  p.x = x;
  p.y = y;
  p.kind = drop[0] ? drop : "hongo";
  p.drop = drop;
  return p;
}
int main() {
  try {
    { // 1 · canAddAll never double-promises a single free slot.
      Inventory v;
      for (auto &s : v.slots)
        s = {6, 64, false};
      v.slots[15] = {}; // one shared empty slot
      check(v.canAddAll({{8, 60}}) && v.canAddAll({{11, 60}}),
            "each material fits the empty slot alone");
      check(v.canAddAll({{8, 60}, {8, 4}}),
            "same-item drops share the free slot, 60+4 fits exactly");
      check(!v.canAddAll({{8, 60}, {11, 60}}),
            "two materials cannot both fit the same empty slot (1.8.2)");
      auto epoch = v.stockEpoch;
      check(!v.addAll({{8, 60}, {11, 60}}) && v.stockEpoch == epoch && v.slots[15].n == 0,
            "refused addAll changes nothing, epoch untouched");
      v.slots[14] = {}; // a second free slot
      check(v.canAddAll({{8, 60}, {11, 60}}), "joint lot fits with two dedicated slots");
      check(v.addAll({{8, 60}, {11, 60}}) && v.count(8) == 60 && v.count(11) == 60,
            "joint lot delivered exactly when it really fits");
    }
    { // 2 · addAll is all-or-nothing even with partial per-item room.
      Inventory v;
      v.slots[0] = {8, 63, false}; // room for 1 wood
      v.slots[1] = {11, 64, false}; // seeds full
      for (int i = 2; i < 16; ++i)
        v.slots[size_t(i)] = {6, 64, false};
      auto before = v.slots;
      auto epoch = v.stockEpoch;
      check(!v.addAll({{8, 2}, {11, 1}}), "joint wood+seeds lot refused when seeds lack room");
      check(v.slots == before && v.stockEpoch == epoch, "refusal leaves the bag byte identical");
      check(v.addAll({{8, 1}}) && v.count(8) == 64, "exact joint fit is delivered");
    }
    { // 3 · protect honours favorites; plain adds may still consume them.
      Inventory v;
      v.slots[0] = {8, 63, true}; // favorite stack
      for (int i = 1; i < 16; ++i)
        v.slots[size_t(i)] = {6, 64, false};
      check(v.canAddAll({{8, 1}}, false), "plain add may fill favorite room");
      check(!v.canAddAll({{8, 1}}, true), "protected canAddAll keeps favorites untouchable");
      check(!v.addAll({{8, 1}}, true), "protected addAll refuses atomically");
      check(v.slots[0].n == 63, "protected refusal never touches the favorite stack");
    }
    { // 4 · mineToInventory reserves tile + flora flora together or not at all.
      World w = flatWorld();
      Inventory v = fullBag();
      v.slots[15] = {}; // room for the tile yield only
      std::vector<generation::Tree> trees(1, treeAt(4, 4));
      std::vector<generation::Plant> plants(1, plantAt(4, 4, "fiber"));
      auto plan = floraPlan(w, trees, plants, 0, 0);
      check(plan.trees.size() == 1 && plan.plants.size() == 1 && plan.drops.size() == 2 &&
                plan.drops[0].id == 8 && plan.drops[0].n == 2 && plan.drops[1].id == 9 &&
                plan.drops[1].n == 1,
            "floraPlan reports tree and plant drops in order");
      drill::Target q{0, 0, 3};
      auto before = v.slots;
      int tile = mineToInventory(w, v, q, 1, plan.drops);
      check(tile == 0 && !trees[0].cut && w.at(0, 0) == 3,
            "combined lot refuses: no terrain edit, no cut");
      check(v.slots == before, "combined refusal leaves the bag byte identical");
      v = fullBag();
      v.slots[15] = {};
      v.slots[14] = {};
      v.slots[13] = {}; // room for tile + wood + fiber
      tile = mineToInventory(w, v, q, 1, plan.drops);
      check(tile == 3 && w.at(0, 0) == 0 && v.count(7) == 1 && v.count(8) == 2 && v.count(9) == 1,
            "combined lot delivered exactly when it fits");
    }
    { // 5 · integration mirror of the 1.8.2 miner path: floraPlan → reservation → mine → apply.
      World w = flatWorld();
      Inventory v = fullBag();
      v.slots[15] = {};
      v.slots[14] = {};
      v.slots[13] = {}; // room for tile + wood + fiber
      std::vector<generation::Tree> trees(1, treeAt(4, 4));
      std::vector<generation::Plant> plants(1, plantAt(4, 4, "fiber"));
      plants.push_back(plantAt(5, 4, "")); // silent removal, never a drop
      drill::Target q{0, 0, 3};
      auto plan = floraPlan(w, trees, plants, 0, 0);
      int tile = mineToInventory(w, v, q, 1, plan.drops);
      check(tile == 3, "combined reservation commits the block");
      auto loot = undermine(w, trees, plants, v, 0, 0, nullptr, nullptr, &plan, /*dropsReserved=*/true);
      check(trees[0].cut && plants[0].cut && plants[1].cut, "applyFloraPlan removes the whole cell");
      check(loot.changed && loot.wood == 2 && loot.fiber == 1, "applyFloraPlan reports exact loot");
      check(v.count(8) == 2 && v.count(9) == 1, "drops delivered exactly once (no double count)");
      check(v.count(7) == 1, "tile loot delivered exactly once");
    }
    { // 6 · standalone undermine refusal (no prepared reservation) is atomic.
      World w = flatWorld();
      Inventory v = fullBag();
      std::vector<generation::Tree> trees(1, treeAt(4, 4));
      std::vector<generation::Plant> plants(1, plantAt(4, 4, "fiber"));
      auto loot = undermine(w, trees, plants, v, 0, 0);
      check(!loot.changed && loot.blocked && !trees[0].cut && !plants[0].cut,
            "full bag: support cell survives whole, nothing removed");
      check(v.total() == 1024, "refusal adds nothing");
    }
    { // 7 · chop: wood-only check happens before the seed roll.
      Inventory v = fullBag();
      generation::Tree t = treeAt(4, 4, "roble", 5);
      Rng random(77);
      auto state = random.a;
      auto loot = chop(t, v, true, random);
      check(!loot.changed && loot.blocked && !t.cut && random.a == state,
            "full bag refuses the cut, RNG untouched");
      v.slots[0] = {8, 63, false}; // one room
      generation::Tree two = treeAt(8, 4, "roble", 5);
      state = random.a;
      loot = chop(two, v, true, random);
      check(!loot.changed && loot.blocked && !two.cut && random.a == state,
            "two-wood tree with one wood room is refused before the roll");
      generation::Tree cactus = treeAt(12, 4, "cactus", 2);
      Rng probe = random;
      double roll = probe.next();
      state = random.a;
      loot = chop(cactus, v, true, random);
      if (roll < .65)
        check(!loot.changed && loot.blocked && !cactus.cut,
              "seed lot of the cactus does not fit: whole cut refused");
      else
        check(loot.changed && cactus.cut && loot.wood == 1 && v.count(8) == 64,
              "seedless cactus cut delivers atomically");
    }
    { // 8 · collect: plant refuses to be cut when its drop does not fit.
      Inventory v = fullBag();
      generation::Plant fiber = plantAt(4, 4, "fiber");
      auto loot = collect(fiber, v);
      check(!loot.changed && loot.blocked && !fiber.cut, "full bag refuses the collection");
      v = fullBag();
      v.slots[3] = {};
      loot = collect(fiber, v);
      check(loot.changed && fiber.cut && loot.fiber == 1 && v.count(9) == 1,
            "plant picked atomically when one slot frees up");
    }
    { // 9 · mineToInventory still refuses mismatched tiles without side effects.
      World w = flatWorld();
      Inventory v = fullBag();
      v.slots[15] = {};
      drill::Target q{0, 0, 99}; // ghost tile, never in the world
      check(mineToInventory(w, v, q, 1) == 0 && w.at(0, 0) == 3,
            "ghost target rejected without terrain edit");
    }
    std::cout << "PASS " << checks << " 1.8.2 atomic loot/mining checks\n";
    return 0;
  } catch (const std::exception &e) {
    std::cerr << "FAIL inventory253: " << e.what() << '\n';
    return 1;
  }
}

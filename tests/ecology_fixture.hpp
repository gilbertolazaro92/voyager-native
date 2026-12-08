#pragma once
#include "../src/save_repository.hpp"
#include "../src/vegetation_tool.hpp"
struct EcologyFixture {
  vy::generation::Planet planet;
  vy::SaveMeta meta;
  vy::ship::Passenger player;
  int bag[5]{};
  double aimX = 0, aimY = 0;
  bool tree = true;
  size_t index = 0;
  explicit EcologyFixture(const std::string &kind) {
    using namespace vy;
    auto trees = planet.trees;
    auto plants = planet.plants;
    auto &w = planet.world;
    tree = kind != "plant";
    if (trees.empty() || plants.empty())
      throw std::runtime_error("fixture flora missing");
    for (auto &t : trees)
      t.cut = 1;
    for (auto &p : plants)
      p.cut = 1;
    double x, y;
    if (tree) {
      index = trees.size() / 2;
      trees[index].cut = 0;
      x = trees[index].x;
      y = trees[index].y;
    } else {
      while (index < plants.size() && plants[index].drop.empty())
        ++index;
      if (index == plants.size())
        throw std::runtime_error("fixture plant missing");
      plants[index].cut = 0;
      x = plants[index].x;
      y = plants[index].y;
    }
    player.putOnSurface(w, x);
    meta.identity = identify(planet);
    meta.inventory = Inventory{};
    meta.cargoHold = Inventory(32);
    if (kind == "full")
      meta.inventory->add(7, 1024);
    ship::Access access;
    access.x = ship::berth(w, planet.trees, w.spawnX + 6 * TILE);
    access.y = ship::floor(w, access.x);
    meta.surfaceShipX = access.x;
    meta.access = ship::AccessState::capture(access, player);
    meta.flora = ecology::capture(trees, plants, 0x25ec0109u);
    meta.timestamp = 123456;
    meta.cameraX = player.x - 240;
    meta.cameraY = player.y - 182;
    bool found = false;
    ecology::Tool tool;
    botany::Library lib;
    std::vector<bool> forest;
    for (const auto &t : trees)
      forest.push_back(planet.biomes[wrapi(t.x / 16, w.cols)] == generation::Template);
    for (int dy = -2; dy >= -45 && !found; --dy)
      for (int dx = -15; dx <= 15 && !found; ++dx) {
        double wx = wrap(x + dx + .25, w.width()), wy = y + dy + .25;
        if (drill::point(w, wx, wy))
          continue;
        auto q = tool.point(w, trees, plants, forest, lib, wx, wy);
        if (q && q->tree == tree && q->index == index &&
            inMiningRange(w, player.x, player.y, q->x, q->y)) {
          aimX = wx;
          aimY = wy;
          found = true;
        }
      }
    if (!found)
      throw std::runtime_error("fixture hit missing");
    if (kind == "support") {
      aimX = (std::floor(x / TILE) + .5) * TILE;
      aimY = (std::floor(y / TILE) + .5) * TILE;
    }
    for (int i = 0; i < 5; i++)
      bag[i] = meta.inventory->count(bagItemIds[i]);
  }
  std::string raw() const {
    return vy::serializePrototype(planet.world, player, bag, &meta);
  }
};

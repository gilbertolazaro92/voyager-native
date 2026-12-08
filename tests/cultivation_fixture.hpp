#pragma once
#include "../src/save_repository.hpp"
struct CultivationFixture {
  vy::generation::Planet planet;
  vy::SaveMeta meta;
  vy::ship::Passenger player;
  int bag[5]{};
  int column = -1;
  CultivationFixture() {
    using namespace vy;
    auto &w = planet.world;
    ship::Access a;
    a.x = ship::berth(w, planet.trees, w.spawnX + 6 * TILE);
    a.y = ship::floor(w, a.x);
    for (int x = 0; x < w.cols; ++x)
      if (std::abs(wrapDelta(a.x, (x + .5) * TILE, w.width())) > 180 &&
          cultivation::candidate(w, planet.biomes, planet.sterile, planet.trees, x)) {
        column = x;
        break;
      }
    if (column < 0)
      throw std::runtime_error("No planting fixture site");
    player.putOnSurface(w, (column + .5) * TILE);
    meta.identity = identify(planet);
    meta.inventory = Inventory{};
    meta.inventory->slots[3] = {11, 3, true};
    meta.cargoHold = Inventory(32);
    meta.surfaceShipX = a.x;
    meta.access = ship::AccessState::capture(a, player);
    meta.flora = ecology::capture(planet.trees, planet.plants, 0x26ec0109u);
    meta.garden = cultivation::Garden{};
    meta.timestamp = 123456;
    meta.cameraX = player.x - 240;
    meta.cameraY = player.y - 182;
  }
  std::string raw() const {
    return vy::serializePrototype(planet.world, player, bag, &meta);
  }
};

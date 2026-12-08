#pragma once
#include "../src/cave_relief.hpp"
#include "cultivation_fixture.hpp"
struct ReliefFixture : CultivationFixture {
  vy::relief::Field field;
  ReliefFixture() {
    using namespace vy;
    auto &w = planet.world;
    field.build(w, w.surface, planet.biomes, true);
    int best = 0;
    double bx = 0, by = 0;
    for (int x = 0; x < w.cols; ++x)
      for (int y = int(w.surface[x] / TILE) + 4; y < w.rows - 1; ++y) {
        double px = (x + .5) * TILE, py = y * TILE;
        if (!w.at(x, y) || occupied(w, px, py, player.w, player.h))
          continue;
        relief::Eye eye{px, py - player.h * .67, true, 1};
        int count = field.visible(w, eye, px - 240, py - 182, 480, 270, [](const auto &) {});
        if (count > best) {
          best = count;
          bx = px;
          by = py;
        }
      }
    if (best < 2)
      throw std::runtime_error("No supported natural relief fixture");
    player.x = bx;
    player.y = by;
    player.vx = player.vy = 0;
    player.onGround = true;
    player.fallStartY = by;
    meta.access = ship::AccessState::capture(meta.access->access, player);
    meta.cameraX = bx - 240;
    meta.cameraY = by - 182;
    meta.trail = feedback::Record{};
    meta.relief = true;
  }
};

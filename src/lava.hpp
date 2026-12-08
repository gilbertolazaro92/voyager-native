#pragma once
#include "water.hpp"
namespace vy::lava {
// Original Player.heatStep mechanical subset. Scorch memories are visual, not damage over time.
struct Contact {
  bool in = false;
  template <class Vital> bool step(Vital &v, const Medium &m, double dt, bool aboard = false) {
    bool hot = !aboard && m.hot, entry = hot && !in;
    in = hot;
    if (v.enabled && hot && !v.grace)
      v.health = std::max(0., v.health - (entry ? 1 : 0) - (1.5 + 2.5 * m.lava) * dt);
    return entry;
  }
};
} // namespace vy::lava

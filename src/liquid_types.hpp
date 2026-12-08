#pragma once
#include <algorithm>
namespace vy {
// Read-only sample of the real water volume intersecting the suit. No lava in039.
struct Medium {
  double fill = 0, depth = 0;
  bool deep = false;
  double water = 0, lava = 0;
  bool hot = false;
  double viscous() const {
    return lava > 0 ? std::min(1., 8 * lava) * lava / fill : 0;
  }
};
} // namespace vy

#pragma once
#include "foley_data.hpp"
namespace vy::foley {
inline const std::vector<Spec> bookSpecs = {
    {"logEntry",
     7,
     {{0.036, 815, 802.775, 0.16, 0, 0.002, 0, 0, 0, 2},
      {0.12, 582, 776, 0.24, 0.048, 0.009, 0, 0, 0, 1}}},
    {"pageTurn",
     7,
     {{0.075, 0, 0, 0.3, 0, 0.005, 1180, 3850, 0, 0},
      {0.035, 513, 505.305, 0.12, 0.065, 0.002, 0, 0, 0, 2}}},
};
}

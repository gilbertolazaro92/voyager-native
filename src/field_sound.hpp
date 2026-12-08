#pragma once
#include "weather.hpp"
namespace vy::sound {
struct Kit {
  double interval, level;
  std::array<const char *, 3> ids;
};
inline constexpr Kit kits[] = {{.26, .23, {"rainBeads", "rainSplash", "rainPair"}},
                               {.34, .19, {"sandSkips", "sandScatter", "sandTap"}},
                               {.65, .12, {"snowFold", "snowTouch", "snowPair"}},
                               {.48, .15, {"ashFlake", "ashSplit", "ashTick"}},
                               {.52, .15, {"icePearl", "iceGlints", "iceChip"}},
                               {.60, .12, {"dustTouch", "dustBrush", "dustSkip"}}};
inline const char *bootCue(int t) {
  return t == 6 || t == 7                       ? "bootSnow"
         : t == 4                               ? "bootSand"
         : t == 0 || t == 1 || t == 2 || t == 8 ? "bootSoil"
                                                : "bootRock";
}
struct Field {
  uint32_t windSeed = 1;
  Rng drops{1};
  int kind = -1, lastDrop = -1;
  double nextWind = 0, nextDrop = 0;
  double windNumber() {
    windSeed = windSeed * 1664525u + 1013904223u;
    return double(windSeed) / 4294967296.;
  }
  void reset(uint32_t seed) {
    windSeed = seed ^ 0x47b9123u;
    nextWind = 3.8 + 1.7 * windNumber();
    drops = Rng(seed ^ 0x1d847ba3u);
    kind = lastDrop = -1;
    nextDrop = 0;
  }
  template <class Bus>
  void step(double dt, double sky, double wind, double front, double amount, int weatherKind,
            Bus &bus) {
    if (sky >= .02) {
      nextWind -= dt;
      if (nextWind <= 0) {
        double v = windNumber(), side = windNumber(), colour = windNumber();
        nextWind = (6.3 + 4.6 * v) * (1 - .34 * front);
        bus.play("windPass", sky * (.025 + .012 * clamp(wind, 0., 1.) + .019 * front),
                 .3 * (side - .5), .93 + .15 * colour);
      }
    }
    int k = sky >= .02 && amount >= .025 && weatherKind >= 0 && weatherKind < 6 ? weatherKind : -1;
    if (k != kind) {
      if (kind >= 0)
        bus.stopPrecipitation();
      kind = k;
      lastDrop = -1;
      nextDrop = k >= 0 ? .08 + .19 * drops.next() : 0;
    }
    if (k < 0)
      return;
    nextDrop -= dt;
    if (nextDrop > 0)
      return;
    const auto &kit = kits[k];
    nextDrop = kit.interval * (.50 + 1.32 * drops.next()) / (.24 + .76 * amount);
    lastDrop = lastDrop < 0 ? int(std::floor(3 * drops.next()))
                            : (lastDrop + 1 + int(std::floor(2 * drops.next()))) % 3;
    double amp = sky * amount * kit.level * (.66 + .34 * drops.next()),
           pan = .78 * (drops.next() - .5), pitch = .84 + .31 * drops.next();
    bus.play(kit.ids[lastDrop], amp, pan, pitch);
  }
};
} // namespace vy::sound

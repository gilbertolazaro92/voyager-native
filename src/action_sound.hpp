#pragma once
#include "sail.hpp"
#include "ship_access.hpp"
namespace vy::sound {
inline const char *mineralCue(int tile, const std::string &item) {
  return tile == 14 || item == "iolite"                           ? "mineIolite"
         : tile == 13 || item == "crystal" || (item == "termoxita" || item == "vesperita") ? "mineCrystal"
         : tile == 6 || tile == 7                                 ? "mineIce"
         : tile == 10 || tile == 11 || tile == 12                 ? "mineOre"
         : item == "dirt"                                         ? "mineSoil"
                                                                  : "mineStone";
}
struct Listener {
  double x = 0, y = 0, h = 0;
};
template <class Bus>
void near(Bus &bus, const World &w, Listener ear, const char *id, double x, double y,
          double level = 1, double reach = 220, double pitch = 1) {
  double dx = wrapDelta(ear.x, x, w.width()), dy = y - (ear.y - ear.h * .45),
         d = std::hypot(dx, dy);
  if (d < reach)
    bus.play(id, level * std::pow(1 - d / reach, 1.25), clamp(dx / (reach * .72), -.88, .88),
             pitch);
}
// Original WeakMap observation, bounded by the native4territories/3hoof+2bird population.
// Reset on load, closed soundscape, absent territory, cabin or inactive ground group.
struct Wildlife {
  struct Memory {
    int tx = -1;
    std::array<std::optional<int64_t>, 3> hoof{};
    std::array<std::string, 2> bird{};
  };
  std::array<Memory, 4> previous{};
  void reset() {
    previous = {};
  }
  template <class Bus>
  void step(const World &w, const prairie::Life &life, const sail::Flock &flock, bool free,
            bool usable, Listener ear, Bus &bus) {
    if (!usable) {
      reset();
      return;
    }
    for (size_t n = 0; n < previous.size(); ++n) {
      auto &m = previous[n];
      if (n >= life.groups.size() || !free) {
        m = Memory{};
        continue;
      }
      const auto &g = life.groups[n];
      if (m.tx != g.site.tx) {
        m = Memory{};
        m.tx = g.site.tx;
      }
      for (size_t k = 0; k < 3; ++k) {
        const auto &a = g.herd[k];
        if (!g.active) {
          m.hoof[k].reset();
          continue;
        }
        int64_t step = int64_t(std::floor(a.gait * 3 / prairie::TAU));
        auto old = m.hoof[k];
        m.hoof[k] = step;
        if (old && *old != step && !a.hidden && a.walk > .15)
          near(bus, w, ear, "hoof", a.x, a.y, a.young ? .53 : .72, 135, a.young ? 1.22 : .91);
      }
      if (n >= flock.pairs.size() || flock.pairs[n].site.tx != g.site.tx) {
        m.bird = {};
        continue;
      }
      for (size_t k = 0; k < 2; ++k) {
        const auto &a = flock.pairs[n].birds[k];
        auto old = m.bird[k];
        m.bird[k] = a.mode;
        if (!old.empty() && old != a.mode && (old == "posada" || a.mode == "posada"))
          near(bus, w, ear, a.mode == "posada" ? "wingsRest" : "wingsUp", a.x, a.y, .9, 185);
      }
    }
  }
};
struct ToolSounds {
  double clock = 0;
  Rng noise{0x33a0d109};
  uint64_t admitted = 0;
  void reset(uint32_t seed) {
    clock = 0;
    noise = Rng(seed ^ 0x33a0d109u);
    admitted = 0;
  }
  template <class Bus> void step(bool firing, double dt, Bus &bus) {
    if (!firing)
      return;
    clock += dt;
    if (clock > .11) {
      clock = 0;
      double hz = 620 + noise.next() * 220;
      if (bus.tone(hz, .03, false, .05, false, 6))
        ++admitted;
    }
  }
};
struct AccessSounds {
  bool valid = false;
  std::string phase;
  int64_t step = 0;
  double ramp = 0, hatch = 0;
  void reset() {
    valid = false;
    phase.clear();
  }
  template <class Bus> void update(const ship::Access &a, const Player &p, Bus &bus) {
    int64_t now = int64_t(std::floor(p.phase / prairie::PI));
    if (valid) {
      if (a.phase != phase) {
        if (a.phase == "closing")
          bus.play("rampMove");
        if (a.phase == "opening")
          bus.play("hatchOpen");
      }
      if (a.phase == "opening" && ramp < .07 && a.ramp >= .07)
        bus.play("rampMove", .76, 0, 1.08);
      if (a.phase == "closing" && hatch > .02 && a.hatch <= .02)
        bus.play("hatchSeal");
      if (now != step && phase == a.phase && (a.phase == "boarding" || a.phase == "disembark"))
        bus.play("bootMetal", .71, now & 1 ? .085 : -.085);
    }
    valid = true;
    phase = a.phase;
    step = now;
    ramp = a.ramp;
    hatch = a.hatch;
  }
};
} // namespace vy::sound

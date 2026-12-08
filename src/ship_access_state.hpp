#pragma once
#include "ship_access.hpp"
namespace vy::ship {
// Native v8 ground-access continuation. No flight, orbital mooring or cargo permissions.
struct AccessState {
  Access access;
  double evaScale = 1, fallStartY = 0;
  static AccessState capture(const Access &s, const Passenger &p) {
    return {s, p.evaScale, p.fallStartY};
  }
  Passenger passenger(const Player &base) const {
    Passenger p;
    static_cast<Player &>(p) = base;
    p.evaScale = evaScale;
    p.fallStartY = fallStartY;
    return p;
  }
};
inline void validateAccessState(const AccessState &v, double width, double height, double anchor) {
  const auto &s = v.access;
  for (double n : {s.x, s.y, s.clock, s.elapsed, s.fuel, s.ramp, s.hatch, s.pilot, s.stuck,
                   s.lastDelta, v.evaScale, v.fallStartY})
    if (!std::isfinite(n))
      throw std::runtime_error("Non-finite ground access");
  if (!accessPhase(s.phase) || s.mooredWreck || s.x != anchor || s.x < 0 || s.x >= width ||
      s.y < 0 || s.y > height || s.clock < 0 || s.clock > 1e12 || s.elapsed < 0 ||
      s.elapsed > 1e12 || s.fuel < 0 || s.fuel > 100 || s.stuck < 0 || s.stuck > 1e12 ||
      std::abs(s.lastDelta) > width / 2 + 1e-7 || v.evaScale < .77 || v.evaScale > 1 ||
      std::abs(v.fallStartY) > 1e9)
    throw std::runtime_error("Invalid ground access state");
  double ramp = 1, hatch = 1, pilot = 0, scale = 1;
  if (s.phase == "boarding" || s.phase == "disembark") {
    double duration = s.phase == "boarding" ? 1.62 : 1.61;
    if (s.elapsed >= duration)
      throw std::runtime_error("Expired ground access phase");
    double f = smooth(s.elapsed / duration);
    if (s.phase == "boarding")
      f = 1 - f;
    scale = mix(.77, 1, smooth(f));
  } else if (s.phase == "closing") {
    if (s.elapsed >= 1.37)
      throw std::runtime_error("Expired closing phase");
    ramp = 1 - smooth(s.elapsed / .92);
    hatch = 1 - smooth((s.elapsed - .21) / .91);
    pilot = smooth((s.elapsed - 1.04) / .33);
    scale = .77;
  } else if (s.phase == "opening") {
    if (s.elapsed >= 1.31)
      throw std::runtime_error("Expired opening phase");
    pilot = 1 - smooth(s.elapsed / .29);
    hatch = smooth((s.elapsed - .15) / .74);
    ramp = smooth((s.elapsed - .32) / .97);
    scale = .77;
  } else if (s.seated()) {
    ramp = hatch = 0;
    pilot = 1;
    scale = .77;
  } else if (s.phase == "approach" && (s.elapsed > 9 || s.stuck > 3.5))
    throw std::runtime_error("Expired approach phase");
  for (auto pair : {std::pair<double, double>{s.ramp, ramp},
                    {s.hatch, hatch},
                    {s.pilot, pilot},
                    {v.evaScale, scale}})
    if (std::abs(pair.first - pair.second) > 1e-9)
      throw std::runtime_error("Incoherent ground access pose");
}
inline void validateAccessPlacement(const AccessState &v, const World &w, const Player &base,
                                    double anchor) {
  validateAccessState(v, w.width(), w.height(), anchor);
  const auto &s = v.access;
  auto near = [](double a, double b) { return std::abs(a - b) <= 1e-7; };
  if (!near(s.y, floor(w, s.x)))
    throw std::runtime_error("Ground access support changed");
  if (s.free() || s.phase == "approach") {
    if (occupied(w, base.x, base.y, base.w, base.h))
      throw std::runtime_error("Ground access EVA inside terrain");
    return;
  }
  Passenger expected;
  if (s.aboard()) {
    expected.x = s.x;
    expected.y = s.y - 24 * MODEL_SCALE;
  } else if (s.phase == "boarding" && s.elapsed == 0) {
    expected = v.passenger(base);
    expected.putOnSurface(w, foot(w, s.x));
  } else
    s.rampWalk(w, expected, s.elapsed / (s.phase == "boarding" ? 1.62 : 1.61),
               s.phase == "disembark", 1);
  if (!near(wrapDelta(expected.x, base.x, w.width()), 0) || !near(expected.y, base.y))
    throw std::runtime_error("Ground access EVA off trajectory");
}
} // namespace vy::ship

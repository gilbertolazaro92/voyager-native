#pragma once
#include "ship_surface.hpp"
namespace vy::ship {
// Individual ground access model. Flight and cabin cargo withdrawal remain unavailable.
struct Passenger : Player {
  double evaScale = 1, fallStartY = 0;
  void putOnSurface(const World &w, double at) {
    x = wrap(at, w.width());
    y = actorSurface(w,x - this->w / 2, x + this->w / 2);
    vx = vy = 0;
    fallStartY = y;
    onGround = true;
    prep = buffer = power = land = 0;
    stroke=0;swimCarry=swimGuard=false;iceApex.reset();
    evaScale = 1;
  }
};
inline bool accessPhase(const std::string &s) {
  return s == "outside" || s == "approach" || s == "boarding" || s == "closing" || s == "ready" ||
         s == "landed" || s == "opening" || s == "disembark";
}
struct Access {
  double x = 0, y = 0, clock = 0, elapsed = 0, fuel = 100, ramp = 1, hatch = 1, pilot = 0,
         stuck = 0, lastDelta = 0;
  bool mooredWreck = false;
  std::string phase = "outside";
  bool free() const {
    return phase == "outside";
  }
  bool seated() const {
    return phase == "ready" || phase == "landed";
  }
  bool visibleEVA() const {
    return free() || phase == "approach" || phase == "boarding" || phase == "disembark";
  }
  bool aboard() const {
    return !mooredWreck && !visibleEVA();
  }
  void enter(const std::string &p) {
    phase = p;
    elapsed = 0;
  }
  bool canBoard(const World &w, const Passenger &p) const {
    return free() && p.onGround &&
           std::abs(wrapDelta(x, p.x, w.width())) < (110 + 111) * MODEL_SCALE * .5 + 43 &&
           std::abs(p.y - w.span(p.x - p.w / 2, p.x + p.w / 2)) < 2 &&
           (std::abs(p.y - floor(w, x)) < 112 ||
            std::abs(wrapDelta(foot(w, x), p.x, w.width())) < 30);
  }
  bool board(const World &w, Passenger &p) {
    if (!canBoard(w, p))
      return false;
    enter("approach");
    stuck = 0;
    p.buffer = p.prep = p.power = 0;
    return true;
  }
  bool cancel() {
    if (phase != "approach")
      return false;
    enter("outside");
    return true;
  }
  bool exit() {
    if (!seated())
      return false;
    enter("opening");
    return true;
  } // Ground subset: altitude/engine0, gear1 always.
  bool context(const World &w, Passenger &p) {
    if (free())
      return board(w, p);
    if (phase == "approach")
      return cancel();
    return exit();
  }
  void rampWalk(const World &w, Passenger &p, double u, bool out, double dt) const {
    double f = out ? smooth(u) : 1 - smooth(u);
    auto pts = ship::deck(w, x, y);
    double z = f * (pts.size() - 1);
    int i = std::min(int(pts.size()) - 2, int(std::floor(z)));
    auto a = pts[i], b = pts[i + 1];
    double lx = mix(a[0], b[0], z - i), ly = mix(a[1], b[1], z - i),
           nx = wrap(x + lx * MODEL_SCALE, w.width()), dy = y + ly * MODEL_SCALE - p.y,
           dx = wrapDelta(p.x, nx, w.width());
    p.x = nx;
    p.y = y + ly * MODEL_SCALE;
    p.vx = dx / dt;
    p.vy = dy / dt;
    p.facing = out ? -1 : 1;
    p.phase += (std::abs(dx) * 3.141592653589793 * 2) / (24 * MODEL_SCALE);
    p.walk = clamp(std::abs(p.vx) / (23 * MODEL_SCALE), 0., 1.);
    p.air = p.fly = p.power = 0;
    p.onGround = false;
    p.evaScale = mix(.77, 1, smooth(f));
    p.crouch = .43 * smooth((.36 - f) / .36);
    p.fallStartY = p.y;
  }
  void step(const World &w, Passenger &p, double dt, Medium medium={}, IceBreak breakIce={}, const suit::Capabilities&caps={}) {
    if (!std::isfinite(dt) || dt <= 0 || dt > 1 || !accessPhase(phase))
      throw std::runtime_error("Invalid dry access step");
    clock += dt;
    p.t += dt;
    elapsed += dt;
    y = floor(w, x);
    const auto m = phase;
    double duration = m == "boarding"    ? 1.62
                      : m == "closing"   ? 1.37
                      : m == "opening"   ? 1.31
                      : m == "disembark" ? 1.61
                                         : 1;
    double u = clamp(elapsed / duration, 0., 1.);
    if (m == "approach") {
      double d = wrapDelta(p.x, foot(w, x), w.width()),
             speed = std::min(65 * MODEL_SCALE, std::sqrt(2 * 153 * MODEL_SCALE * std::abs(d)));
      if (std::abs(d) < .68 && p.onGround) {
        p.putOnSurface(w, foot(w, x));
        enter("boarding");
      } else {
        stuck = std::abs(d - lastDelta) < .003 ? stuck + dt : 0;
        lastDelta = d;
        // Scene calls Player.service once before Ship.update; native step includes that clock
        // advance.
        double serviced = p.t;
        p.step(w, dt, d > 0 ? 1 : d < 0 ? -1 : 0, stuck > .18 && p.onGround, 0, speed,medium,{},p.fallStartY,breakIce,caps);
        p.t = serviced;
        if (p.onGround)
          p.fallStartY = p.y;
        if (d * wrapDelta(p.x, foot(w, x), w.width()) < 0) {
          p.x = foot(w, x);
          p.vx = 0;
        }
        if (elapsed > 9 || stuck > 3.5)
          cancel();
      }
    } else if (m == "boarding" || m == "disembark") {
      rampWalk(w, p, u, m == "disembark", dt);
      if (u >= 1) {
        p.vx = p.vy = 0;
        if (m == "boarding")
          enter("closing");
        else {
          p.putOnSurface(w, foot(w, x));
          p.crouch = p.walk = p.air = p.fly = 0;
          enter("outside");
        }
      }
    } else if (m == "closing") {
      ramp = 1 - smooth(elapsed / .92);
      hatch = 1 - smooth((elapsed - .21) / .91);
      pilot = smooth((elapsed - 1.04) / .33);
      if (u >= 1) {
        hatch = ramp = 0;
        pilot = 1;
        enter("ready");
      }
    } else if (m == "opening") {
      pilot = 1 - smooth(elapsed / .29);
      hatch = smooth((elapsed - .15) / .74);
      ramp = smooth((elapsed - .32) / .97);
      if (u >= 1) {
        hatch = ramp = 1;
        pilot = 0;
        enter("disembark");
        rampWalk(w, p, 0, true, dt);
        p.vx = p.vy = 0;
      }
    }
    fuel = std::min(100., fuel + 20 * dt);
    if (aboard()) {
      p.x = x;
      p.y = y - 24 * MODEL_SCALE;
      p.vx = p.vy = p.power = 0;
      p.fallStartY = p.y;
    }
  }
};
} // namespace vy::ship

#pragma once
// Original1.6.7 field_combat/robot_response/salvage/Player mechanical subset:
// one local danger2 probe, no roster, fortress, fauna damage or multiplayer.
#include "recovery.hpp"
#include "world_generation.hpp"
#include <iomanip>
#include <set>
namespace vy::combat {
inline constexpr double EPS = 1e-8, INF = std::numeric_limits<double>::infinity(),
                        PI = 3.14159265358979323846;
inline int sign(double x) {
  return (x > 0) - (x < 0);
}
struct Unit {
  bool fire = false, waitRelease = true;
  double heat = 0, lock = 0, delay = 0, angle = 0, flash = 0;
  void interrupt() {
    waitRelease = true;
    flash = 0;
  }
  void toggle() {
    fire = !fire;
    interrupt();
  }
  double appearance(const suit::Capabilities&caps={}) const {
    return lock > 0 ? 8 : std::min(7.99, heat*8/caps.shots());
  }
  int bars(const suit::Capabilities&caps={}) const {
    return std::max(
        0, std::min(lock > 0 ? caps.shots() : caps.shots()-1, int(std::ceil((lock > 0 ? caps.shots() * lock / 2 : heat) - EPS))));
  }
  bool step(double dt, bool held, const suit::Capabilities&caps={}) {
    flash = std::max(0., flash - dt);
    delay = std::max(0., delay - dt);
    if (lock > 0) {
      lock = std::max(0., lock - dt);
      if (lock > EPS)
        return false;
      lock = heat = 0;
    }
    if (!held || !fire) {
      heat = std::max(0., heat - dt * 3.2);
      return false;
    }
    if (waitRelease || delay > EPS)
      return false;
    flash = .065;
    delay = .18;
    heat = std::min(double(caps.shots()), heat + 1);
    if (heat >= caps.shots() - EPS) {
      heat = caps.shots();
      lock = 2;
    }
    return true;
  }
  void validate(const suit::Capabilities&caps={}) const {
    if (!std::isfinite(heat + lock + delay) || heat < 0 || heat > caps.shots() || lock < 0 || lock > 2 ||
        delay < 0 || delay > .18 || (lock > 0 ? (heat < 8 || std::fmod(heat,2)!=0) : heat == caps.shots()))
      throw std::runtime_error("Invalid weapon heat");
  }
};
struct Shield {
  double value = 100, delay = 0;
  void service(double dt, const suit::Capabilities&caps={}) {
    if (delay > 0)
      delay = std::max(0., delay - dt);
    else
      value = std::min(double(caps.maxShield()), value + dt * 25);
  }
  template <class Vital> double hit(Vital &v, double n, bool aboard) {
    if (n <= 0 || aboard || v.grace > 0 || !v.enabled)
      return 0;
    delay = 4;
    double sh = std::min(value, n);
    value -= sh;
    v.health = std::max(0., v.health - (n - sh));
    return n;
  }
  void validate(const suit::Capabilities&caps={}) const {
    if (!std::isfinite(value + delay) || value < 0 || value > caps.maxShield() || delay < 0 || delay > 4)
      throw std::runtime_error("Invalid shield for capabilities");
  }
};
inline double firstWall(const World &p, double x, double y, double dx, double dy) {
  int tx = int(std::floor(x / 16)), ty = int(std::floor(y / 16));
  if (p.at(tx, ty))
    return 0;
  int sx = sign(dx), sy = sign(dy);
  double ax = sx ? 16 / std::abs(dx) : INF, ay = sy ? 16 / std::abs(dy) : INF;
  double nx = sx ? ((tx + (sx > 0)) * 16 - x) / dx : INF,
         ny = sy ? ((ty + (sy > 0)) * 16 - y) / dy : INF;
  while (std::min(nx, ny) <= 1) {
    double t = std::min(nx, ny);
    if (nx == ny) {
      if (p.at(tx + sx, ty) || p.at(tx, ty + sy))
        return std::max(0., t);
      tx += sx;
      ty += sy;
      nx += ax;
      ny += ay;
    } else if (nx < ny) {
      tx += sx;
      nx += ax;
    } else {
      ty += sy;
      ny += ay;
    }
    if (p.at(tx, ty))
      return std::max(0., t);
  }
  return INF;
}
inline double bodyHit(const World &p, double x, double y, double dx, double dy, double cx,
                      double cy, double rx, double ry) {
  double xx = wrapDelta(cx, x, p.width()) / rx, yy = (y - cy) / ry, vx = dx / rx, vy = dy / ry,
         c = xx * xx + yy * yy - 1;
  if (c <= 0)
    return 0;
  double a = vx * vx + vy * vy, b = xx * vx + yy * vy, d = b * b - a * c;
  if (a <= EPS || b >= 0 || d < 0)
    return INF;
  double t = (-b - std::sqrt(d)) / a;
  return t >= 0 && t <= 1 ? t : INF;
}
struct Bolt {
  double x, y, vx, vy, life;
  bool pulse;
  int owner = -1; // -1 probe, nonnegative stable roster index; transient only
};
struct Spark {
  double x, y, life = .14;
  bool pulse = false;
};
struct Burst {
  double x, y, t = 0;
};
struct Loot {
  std::string kind;
  int n = 0;
  double x = 0, y = 0, vy = 0;
  std::string owner = "puesto";
};
struct Post {
  double base = 0, phase = 0, clock = 0, u = 0, x = 0, y = 0, hunt = 0, blink = 0, delay = 1.15,
         wind = 0, aimX = 0, aimY = 0;
  int hp = 30, facing = -1, state = 0; // 0 patrol,1 warning,2 inactive
  bool paid = false, sleeping = false; // Native29 static policy; legacy constructors remain awake.
  bool inside(const World &w, const Player &e) const {
    return !sleeping && std::abs(wrapDelta(base, e.x, w.width())) <= 224 &&
           std::abs(e.y - w.surfaceAt(e.x)) < 118;
  }
  bool atPost(const World &w, const Player &e, bool free) const {
    return !sleeping && state == 2 && free && e.onGround &&
           std::hypot(wrapDelta(base, e.x, w.width()), w.surfaceAt(base) - e.y) <= 27;
  }
  void reset(const World &w) {
    if(sleeping)return;
    hp = 30;
    hunt = 0;
    state = 0;
    delay = 2;
    u = 0;
    x = base;
    y = w.surfaceAt(base) - 34;
    wind = blink = 0;
  }
  bool hit() {
    if (sleeping || state == 2)
      return false;
    hp = std::max(0, hp - 3);
    blink = .42;
    if (hp)
      return false;
    state = 2;
    wind = 0;
    return true;
  }
};
inline std::optional<Post> place(const generation::Planet &p, double ramp) {
  const auto &w = p.world;
  auto type = p.options.type;
  if (type != "scorched" && type != "frozen")
    return {};
  Rng rng(w.seed ^ 0x534f4e44u);
  int s = rng.next() < .5 ? -1 : 1;
  double far = std::min(w.cols * .42, 59 + rng.next() * 17),
         target = wrap(ramp + s * far * 16, w.width()), score = INF, best = -1;
  for (int i = 0; i < w.cols; i++) {
    double x = (i + .5) * 16;
    if (std::abs(wrapDelta(ramp, x, w.width())) < 704 ||
        std::abs(wrapDelta(w.spawnX, x, w.width())) < 560 ||
        p.biomes[i] != (type == "frozen" ? generation::IceWaste : generation::HotWaste))
      continue;
    double grade = 0;
    for (int n = -3; n <= 3; n++)
      grade += std::abs(w.surface[wrapi(i + n, w.cols)] - w.surface[i]) / 16;
    double cost = std::abs(wrapDelta(target, x, w.width())) / 16 * .48 + grade;
    if (cost < score) {
      score = cost;
      best = x;
    }
  }
  if (best < 0)
    return {};
  Post a;
  a.base = a.x = best;
  a.phase = rng.next() * 2 * PI;
  a.y = w.surfaceAt(best) - 49;
  return a;
}
inline bool clear(const World &w, double x, double y) {
  for (double dx : {-12., 0., 12.})
    for (double dy : {-8., 0., 7.98})
      if (w.at(int(std::floor(wrap(x + dx, w.width()) / 16)), int(std::floor((y + dy) / 16))))
        return false;
  return true;
}
inline double barrel(double a) {
  return 2 * std::floor(a * 90 / PI + .5) * PI / 180;
}
inline double assist(double raw, int face, double x, double y, const Post &a, const World &w,
                     bool visible) {
  if (a.sleeping || a.hp <= 0 || a.state == 2 || !visible)
    return raw;
  double dx = wrapDelta(x, a.x, w.width()), forward = face * dx, dy = a.y - y,
         d = dx * dx + dy * dy;
  if (!(forward > 0 && d > 0 && d <= 208 * 208))
    return raw;
  double gap = std::atan2(dy, forward) - raw, err = std::abs(gap), deg = PI / 180;
  if (err >= 12 * deg || firstWall(w, x, y, dx, dy) != INF)
    return raw;
  double edge = std::min(1., (12 * deg - err) / (4 * deg));
  return raw + sign(gap) * std::min(6 * deg, err * .78) * edge;
}
#include "patrol_logic.hpp"
struct Field {
  bool enabled = false;
  Unit unit;
  Shield shield;
  std::optional<Post> post;
  bool patrolEnabled = false;
  std::vector<Robot> robots;
  std::vector<Bolt> bolts;
  std::vector<Spark> sparks;
  std::vector<Burst> bursts;
  std::vector<Loot> loot;
  // Transient observer events, not saved; rendering never advances these.
  int shots = 0, warnings = 0, pulses = 0, walls = 0, hits = 0, kills = 0, pickups = 0;
  //241 Aditivo (audio): recogidas por clase para el soundscape (no se persisten).
  int pickupsHeart = 0, pickupsItem = 0;
  int patrolWarnings = 0, dronePulses = 0, wheelPulses = 0;
  double suitHit = 0;
  void clear() {
    bolts.clear();
    sparks.clear();
    bursts.clear();
  }
  void interrupt() {
    unit.interrupt();
  }
  void add(const World &w, double x, double y, double vx, double vy, bool pulse = false,
           double life = 1.16, int owner = -1) {
    if (std::isfinite(x + y + vx + vy + life) && life > 0 && bolts.size() < 24)
      bolts.push_back({wrap(x, w.width()), y, vx, vy, life, pulse, owner});
  }
  void spark(const World &w, double x, double y, bool pulse) {
    if (sparks.size() >= 18)
      sparks.erase(sparks.begin());
    sparks.push_back({wrap(x, w.width()), y, .14, pulse});
  }
  void shoot(const World &w, double hx, double hy, double tx, double ty, int facing, double angle) {
    double dx = wrapDelta(hx, tx, w.width()), dy = ty - hy, c = firstWall(w, hx, hy, dx, dy);
    shots++;
    if (c <= 1) {
      spark(w, hx + dx * c, hy + dy * c, false);
      walls++;
      return;
    }
    add(w, tx, ty, 308 * std::cos(angle) * facing, 308 * std::sin(angle));
  }
  template <class Actor> void drop(const World &w, Actor &a, const std::string &id = "puesto") {
    if (a.paid)
      return;
    a.paid = true;
    uint32_t key = w.seed ^ 0x85ebca6bu;
    for (char c : id)
      key = (key ^ uint32_t(c)) * 16777619u;
    Rng r(key);
    int scrap = 1 + int(std::floor(3 * r.next()));
    bool heart = r.next() < .25;
    for (auto q : std::vector<std::tuple<std::string, int, int>>{{"scrap", scrap, -5},
                                                                 {"heart", heart ? 1 : 0, 8},
                                                                 {"iron", 1, -12},
                                                                 {"copper", 1, 12}}) {
      if (!std::get<1>(q))
        continue;
      double xx = wrap(a.x + std::get<2>(q), w.width()),
             x = w.at(int(std::floor(xx / 16)), int(std::floor(a.y / 16))) ? a.x : xx;
      loot.push_back({std::get<0>(q), std::get<1>(q), x, a.y, -20, id});
    }
  }
  template <class Vital>
  void step(const World &w, const Player &e, Vital &v, Inventory &inv, double dt, bool free,
            PatrolView view = {}, double ramp = INF) {
    suitHit = 0;
    if (!enabled)
      return;
    bool safe = patrolEnabled && rampShelter(w, ramp, e.x, e.y);
    if (post && !post->sleeping && post->state != 2) {
      auto &a = *post;
      if (!free || safe) {
        a.wind = 0;
        a.state = 0;
        a.delay = std::max(.7, a.delay);
      } else
        updatePost(w, e, dt);
    }
    for (size_t i = 0; i < robots.size(); ++i) {
      auto &a = robots[i];
      if (a.state == 2)
        continue;
      if (!free || safe || rampShelter(w, ramp, a.x, a.y))
        a.calm(dt);
      else
        a.update(w, e, v, dt, *this, int(i), view, ramp);
    }
    if (!free) {
      clear();
      return;
    }
    for (auto &b : bursts)
      b.t += dt;
    bursts.erase(std::remove_if(bursts.begin(), bursts.end(), [](auto &b) { return b.t >= .43; }),
                 bursts.end());
    for (auto &b : sparks)
      b.life -= dt;
    sparks.erase(
        std::remove_if(sparks.begin(), sparks.end(), [](auto &b) { return b.life <= EPS; }),
        sparks.end());
    for (int i = int(bolts.size()) - 1; i >= 0; i--) {
      auto &b = bolts[i];
      bool ownerActive = b.owner < 0 ? (post && !post->sleeping && post->state != 2 && post->inside(w, e))
                                     : (b.owner < int(robots.size()) &&
                                        robots[b.owner].state != 2 && robots[b.owner].inside(w, e));
      if (b.pulse && (safe || !ownerActive)) {
        bolts.erase(bolts.begin() + i);
        continue;
      }
      double span = std::min(dt, b.life), dx = b.vx * span, dy = b.vy * span,
             wall = firstWall(w, b.x, b.y, dx, dy), actor = INF;
      int target = -2;
      if (b.pulse)
        actor = bodyHit(w, b.x, b.y, dx, dy, e.x, e.y - e.h * .5, e.w * .52, e.h * .5);
      else {
        if (post && !post->sleeping && post->state != 2) {
          actor = bodyHit(w, b.x, b.y, dx, dy, post->x, post->y, 13, 8);
          target = -1;
        }
        for (size_t j = 0; j < robots.size(); ++j) {
          auto &a = robots[j];
          if (a.state == 2)
            continue;
          double hit = bodyHit(w, b.x, b.y, dx, dy, a.x, a.y, a.rx, a.ry);
          if (hit < actor) {
            actor = hit;
            target = int(j);
          }
        }
      }
      double t = std::min(wall, actor);
      if (t <= 1) {
        spark(w, b.x + dx * t, b.y + dy * t, b.pulse);
        if (actor < wall) {
          if (b.pulse)
            suitHit += shield.hit(v, 18, false);
          else {
            bool dead = target < 0 ? post->hit() : robots[target].hit();
            double xx = target < 0 ? post->x : robots[target].x,
                   yy = target < 0 ? post->y : robots[target].y;
            if (dead) {
              bursts.push_back({xx, yy, 0});
              if (bursts.size() > 24)
                bursts.erase(bursts.begin());
              if (target < 0)
                drop(w, *post);
              else
                drop(w, robots[target], robots[target].id);
              kills++;
            } else {
              if (target < 0)
                post->hunt = 5;
              else
                robots[target].hunt = 5;
              hits++;
            }
          }
        } else
          walls++;
        bolts.erase(bolts.begin() + i);
        continue;
      }
      b.x = wrap(b.x + dx, w.width());
      b.y += dy;
      b.life -= span;
      if (b.life <= EPS)
        bolts.erase(bolts.begin() + i);
    }
    for (int i = int(loot.size()) - 1; i >= 0; i--) {
      auto &q = loot[i];
      q.vy = std::min(108., q.vy + 230 * dt);
      double off = q.vy < 0 ? -3 : 4, dy = q.vy * dt, t = firstWall(w, q.x, q.y + off, 0, dy);
      if (t <= 1) {
        q.y += dy * t - sign(dy) * .002;
        q.vy = 0;
      } else
        q.y += dy;
      if (v.health <= 0)
        continue;
      double dx = wrapDelta(q.x, e.x, w.width()),
             yy = std::max(e.y - e.h + 4, std::min(e.y - 4, q.y)) - q.y;
      if (std::abs(dx) > e.w * .5 + 7 || std::abs(yy) > 8 || firstWall(w, q.x, q.y, dx, yy) != INF)
        continue;
      if (q.kind == "heart") {
        if (v.health >= 100)
          continue;
        v.health += std::min(25., 100 - v.health);
        q.n = 0;
      } else {
        int id = -1;
        for (int j = 0; j < int(std::size(items::catalog)); j++)
          if (q.kind == items::catalog[j].id) {
            id = j;
            break;
          }
        int got = inv.add(id, q.n, true);
        if (!got)
          continue;
        q.n -= got;
      }
      pickups++;
      if (q.kind == "heart") ++pickupsHeart; else ++pickupsItem;
      if (!q.n)
        loot.erase(loot.begin() + i);
    }
  }
  void updatePost(const World &w, const Player &e, double dt) {
    auto &a = *post;
    if(a.sleeping)return;
    double from = wrapDelta(a.base, e.x, w.width());
    if (!a.hunt && std::abs(from) > 484) {
      a.state = 0;
      a.wind = 0;
      a.delay = std::max(.8, a.delay);
      return;
    }
    bool in = a.inside(w, e);
    int side = from >= a.u ? -1 : 1;
    a.clock += dt;
    double phase = a.phase + a.clock,
           dest = in ? clamp(from + side * (71 + 13 * std::sin(phase * .8)), -194., 194.)
                     : std::sin(phase * .51) * 72;
    if (a.hunt > 0) {
      a.hunt = std::max(0., a.hunt - dt);
      double dx = wrapDelta(a.x, e.x, w.width());
      int dir = sign(dx);
      if (dir)
        a.facing = dir;
      double delta = dir * std::min(std::max(0., std::abs(dx) - 24), dt * 66),
             x = wrap(a.x + delta, w.width());
      if (combat::clear(w, x, a.y))
        a.x = x;
      double y = a.y + clamp(e.y - e.h * .54 - a.y, -34 * dt, 34 * dt);
      if (combat::clear(w, a.x, y))
        a.y = y;
      a.u = wrapDelta(a.base, a.x, w.width());
    } else {
      a.u += clamp(dest - a.u, -49 * dt, 49 * dt);
      a.x = wrap(a.base + a.u, w.width());
      double ground = std::min({w.surfaceAt(a.x - 14), w.surfaceAt(a.x), w.surfaceAt(a.x + 14)}),
             alt =
                 ground - (in ? 47 : 39) - 14 * std::sin(phase * 1.83) - 6 * std::sin(phase * .63);
      a.y = std::min(ground - 19, a.y + clamp(alt - a.y, -62 * dt, 62 * dt));
    }
    a.blink = std::max(0., a.blink - dt);
    a.delay = std::max(0., a.delay - dt);
    double dx = wrapDelta(a.x, e.x, w.width()), dy = e.y - e.h * .53 - a.y;
    int face = in ? sign(dx) : sign(dest - a.u);
    if (face)
      a.facing = face;
    if (!in) {
      a.state = 0;
      a.wind = 0;
      a.delay = std::max(.72, a.delay);
      return;
    }
    if (a.state == 1) {
      a.wind -= dt;
      if (a.wind <= EPS) {
        double ex = wrap(a.x + a.facing * 4, w.width()), ey = a.y + 1,
               xx = wrapDelta(ex, a.aimX, w.width()), yy = a.aimY - ey, n = std::hypot(xx, yy);
        if (!n)
          n = 1;
        add(w, ex, ey, xx / n * 119, yy / n * 119, true, 1.8);
        a.state = 0;
        a.delay = 1.4;
        pulses++;
      }
      return;
    }
    if (a.delay <= EPS && std::hypot(dx, dy) < 194 && firstWall(w, a.x, a.y, dx, dy) == INF) {
      a.state = 1;
      a.wind = .83;
      a.aimX = e.x;
      a.aimY = e.y - e.h * .53;
      warnings++;
    }
  }
  void validate(const World &w, bool recovery, int rosterLimit=8, const suit::Capabilities&caps={}) const {
    if(rosterLimit!=8&&rosterLimit!=40&&rosterLimit!=41)throw std::runtime_error("Unsupported patrol capacity");
    unit.validate(caps);
    shield.validate(caps);
    if (enabled && !recovery)
      throw std::runtime_error("Combat requires recovery");
    if (!enabled && (post || !loot.empty() || unit.fire || unit.heat || unit.lock || unit.delay ||
                     shield.value != caps.maxShield() || shield.delay))
      throw std::runtime_error("Combat absence mismatch");
    if (post) {
      auto &a = *post;
      if(a.sleeping&&(a.state!=0||a.hp!=30||a.paid||a.clock||a.u||a.x!=a.base||a.hunt||a.blink||a.delay!=1.15||a.wind||a.aimX||a.aimY||a.facing!=-1))throw std::runtime_error("Sleeping probe changed state");
      auto finite = [](double v) { return std::isfinite(v) && std::abs(v) < 1e9; };
      for (double n : {a.base, a.phase, a.clock, a.u, a.x, a.y, a.hunt, a.blink, a.delay, a.wind,
                       a.aimX, a.aimY})
        if (!finite(n))
          throw std::runtime_error("Nonfinite probe");
      if (a.base < 0 || a.base >= w.width() || a.x < 0 || a.x >= w.width() || a.y < 0 ||
          a.y >= w.height() || a.clock < 0 || a.hunt < 0 || a.hunt > 5 || a.blink < 0 ||
          a.blink > .42 || a.delay < 0 || a.delay > 2 || a.wind < -.1 || a.wind > .83 || a.hp < 0 ||
          a.hp > 30 || a.hp % 3 || a.state < 0 || a.state > 2 || ((a.hp == 0) != (a.state == 2)) ||
          (a.state == 2 && !a.paid) || std::abs(a.facing) != 1 ||
          std::abs(wrapDelta(wrap(a.base + a.u, w.width()), a.x, w.width())) > 1e-6)
        throw std::runtime_error("Invalid probe state");
    }
    if (loot.size() > (patrolEnabled ? size_t(4*(rosterLimit+1)) : size_t(4)))
      throw std::runtime_error("Invalid salvage ownership");
    if ((!patrolEnabled && !robots.empty()) || (patrolEnabled && !enabled) || robots.size() > size_t(rosterLimit))
      throw std::runtime_error("Invalid patrol presence");
    std::set<std::string> ids;
    for (auto &a : robots) {
      if (!ids.insert(a.id).second || a.id.size() > 32 || a.id.empty())
        throw std::runtime_error("Invalid patrol identity");
      for (double n : {a.base, a.floor, a.phase, a.x, a.y, a.y0, a.clock, a.delay, a.wind, a.blink,
                       a.hunt, a.aimX, a.aimY, a.spin, a.beam, a.ux, a.uy, a.line})
        if (!std::isfinite(n) || std::abs(n) > 1e12)
          throw std::runtime_error("Nonfinite patrol");
      if (a.x < 0 || a.x >= w.width() || a.base < 0 || a.base >= w.width() || a.floor < 0 ||
          a.floor > w.height() || a.y < 0 || a.y >= w.height() || a.phase < 0 ||
          a.phase >= 2 * PI || a.clock < 0 || a.delay < 0 || a.delay > 1.65 || a.wind < -.1 ||
          a.wind > 1 || a.blink < 0 || a.blink > .4 || a.hunt < 0 || a.hunt > 5 || a.hp < 0 ||
          a.hp > 30 || a.hp % 3 || a.state < 0 || a.state > 2 || (a.hp == 0) != (a.state == 2) ||
          a.paid != (a.hp == 0) || std::abs(a.facing) != 1 || a.beam < 0 || a.beam > .16 ||
          a.line < 0 || a.line > 228 || std::abs(a.ux) > 1.00000001 ||
          std::abs(a.uy) > 1.00000001 || a.rx != (a.wheel ? 12 : 13) || a.ry != (a.wheel ? 17 : 8))
        throw std::runtime_error("Invalid patrol state");
    }
    for (auto &q : loot) {
      bool owned = q.owner == "puesto" ? (post && post->paid) : false;
      for (auto &a : robots)
        if (q.owner == a.id && a.paid)
          owned = true;
      if (!owned)
        throw std::runtime_error("Invalid salvage ownership");
    }
    std::set<std::string> keys;
    for (auto &q : loot)
      if (!keys.insert(q.owner + ":" + q.kind).second ||
          !(q.kind == "scrap" || q.kind == "heart" || q.kind == "iron" || q.kind == "copper") ||
          q.n < 1 || q.n > (q.kind == "scrap" ? 3 : 1) || !std::isfinite(q.x + q.y + q.vy) ||
          q.x < 0 || q.x >= w.width() || q.y < 0 || q.y >= w.height() || q.vy < -24 || q.vy > 108)
        throw std::runtime_error("Invalid salvage");
  }
};
inline double aimTargets(double raw, int face, double x, double y, const Field &f, const World &w,
                         const PatrolView &view, double ramp = INF) {
  if (rampShelter(w, ramp, x, y))
    return raw;
  double best = 0, error = INF, distance = INF;
  bool found = false;
  auto target = [&](const auto &a) {
    if (!(a.hp > 0) || a.state == 2)
      return;
    double dx = wrapDelta(x, a.x, w.width()), forward = face * dx, dy = a.y - y,
           d = dx * dx + dy * dy;
    if (!(forward > 0 && d > 0 && d <= 208 * 208))
      return;
    double gap = std::atan2(dy, forward) - raw, err = std::abs(gap),
           sx = wrapDelta(view.x, a.x, w.width()), sy = a.y - view.y;
    if (err >= 12 * PI / 180 || err > error + 1e-9 ||
        (std::abs(err - error) < 1e-9 && d >= distance) || sx < 0 || sx >= view.w || sy < 0 ||
        sy >= view.h || rampShelter(w, ramp, a.x, a.y) || firstWall(w, x, y, dx, dy) != INF)
      return;
    best = gap;
    error = err;
    distance = d;
    found = true;
  };
  if (f.post && !f.post->sleeping)
    target(*f.post);
  for (auto &a : f.robots)
    target(a);
  if (!found)
    return raw;
  double edge = std::min(1., (12 * PI / 180 - error) / (4 * PI / 180));
  return raw + sign(best) * std::min(6 * PI / 180, error * .78) * edge;
}
inline void write(std::ostream &o, const Field &f) {
  o << std::setprecision(17) << "COMBAT22 " << f.enabled << ' ' << f.unit.fire << ' ' << f.unit.heat
    << ' ' << f.unit.lock << ' ' << f.unit.delay << ' ' << f.shield.value << ' ' << f.shield.delay
    << ' ' << bool(f.post) << '\n';
  if (f.post) {
    auto &a = *f.post;
    o << "PROBE22 " << a.base << ' ' << a.phase << ' ' << a.clock << ' ' << a.u << ' ' << a.x << ' '
      << a.y << ' ' << a.hunt << ' ' << a.blink << ' ' << a.delay << ' ' << a.wind << ' ' << a.aimX
      << ' ' << a.aimY << ' ' << a.hp << ' ' << a.facing << ' ' << a.state << ' ' << a.paid << '\n';
  }
  int postLoot = 0;
  for (auto &q : f.loot)
    if (q.owner == "puesto")
      postLoot++;
  o << "SALVAGE22 " << postLoot << '\n';
  for (auto &q : f.loot)
    if (q.owner == "puesto")
      o << q.kind << ' ' << q.n << ' ' << q.x << ' ' << q.y << ' ' << q.vy << '\n';
}
inline Field read(std::istream &in, const World &w, bool recovery) {
  Field f;
  std::string tag;
  int en, fire, post;
  if (!(in >> tag >> en >> fire >> f.unit.heat >> f.unit.lock >> f.unit.delay >> f.shield.value >>
        f.shield.delay >> post) ||
      tag != "COMBAT22" || en < 0 || en > 1 || fire < 0 || fire > 1 || post < 0 || post > 1)
    throw std::runtime_error("Invalid combat record");
  f.enabled = en;
  f.unit.fire = fire;
  if (post) {
    f.post = Post{};
    auto &a = *f.post;
    int paid;
    if (!(in >> tag >> a.base >> a.phase >> a.clock >> a.u >> a.x >> a.y >> a.hunt >> a.blink >>
          a.delay >> a.wind >> a.aimX >> a.aimY >> a.hp >> a.facing >> a.state >> paid) ||
        tag != "PROBE22" || paid < 0 || paid > 1)
      throw std::runtime_error("Invalid probe record");
    a.paid = paid;
  }
  int n;
  if (!(in >> tag >> n) || tag != "SALVAGE22" || n < 0 || n > 4)
    throw std::runtime_error("Invalid salvage count");
  for (int i = 0; i < n; i++) {
    Loot q;
    if (!(in >> q.kind >> q.n >> q.x >> q.y >> q.vy))
      throw std::runtime_error("Invalid salvage row");
    f.loot.push_back(q);
  }
  f.validate(w, recovery);
  return f;
}
inline void writePatrol(std::ostream &o, const Field &f) {
  o << "PATROL23 " << f.patrolEnabled << ' ' << f.robots.size() << '\n';
  for (auto &a : f.robots)
    o << a.id << ' ' << a.wheel << ' ' << a.cave << ' ' << a.paid << ' ' << a.base << ' ' << a.floor
      << ' ' << a.phase << ' ' << a.x << ' ' << a.y << ' ' << a.y0 << ' ' << a.clock << ' '
      << a.delay << ' ' << a.wind << ' ' << a.blink << ' ' << a.hunt << ' ' << a.aimX << ' '
      << a.aimY << ' ' << a.spin << ' ' << a.beam << ' ' << a.ux << ' ' << a.uy << ' ' << a.line
      << ' ' << a.hp << ' ' << a.state << ' ' << a.facing << '\n';
  size_t n = 0;
  for (auto &q : f.loot)
    if (q.owner != "puesto")
      n++;
  o << "PATROL_LOOT23 " << n << '\n';
  for (auto &q : f.loot)
    if (q.owner != "puesto")
      o << q.owner << ' ' << q.kind << ' ' << q.n << ' ' << q.x << ' ' << q.y << ' ' << q.vy
        << '\n';
}
inline void readPatrol(std::istream &in, Field &f, const World &w, bool recovery, int rosterLimit=8) {
  if(rosterLimit!=8&&rosterLimit!=40&&rosterLimit!=41)throw std::runtime_error("Unsupported patrol capacity");
  std::string tag;
  int en, n;
  if (!(in >> tag >> en >> n) || tag != "PATROL23" || en < 0 || en > 1 || n < 0 || n > rosterLimit)
    throw std::runtime_error("Invalid patrol header");
  f.patrolEnabled = en;
  for (int i = 0; i < n; i++) {
    Robot a;
    int wh, ca, pa;
    if (!(in >> a.id >> wh >> ca >> pa >> a.base >> a.floor >> a.phase >> a.x >> a.y >> a.y0 >>
          a.clock >> a.delay >> a.wind >> a.blink >> a.hunt >> a.aimX >> a.aimY >> a.spin >>
          a.beam >> a.ux >> a.uy >> a.line >> a.hp >> a.state >> a.facing) ||
        wh < 0 || wh > 1 || ca < 0 || ca > 1 || pa < 0 || pa > 1)
      throw std::runtime_error("Invalid patrol row");
    a.wheel = wh;
    a.cave = ca;
    a.paid = pa;
    a.rx = wh ? 12 : 13;
    a.ry = wh ? 17 : 8;
    f.robots.push_back(a);
  }
  if (!(in >> tag >> n) || tag != "PATROL_LOOT23" || n < 0 || n > 4*rosterLimit)
    throw std::runtime_error("Invalid patrol loot count");
  for (int i = 0; i < n; i++) {
    Loot q;
    if (!(in >> q.owner >> q.kind >> q.n >> q.x >> q.y >> q.vy) || q.owner == "puesto")
      throw std::runtime_error("Invalid patrol loot");
    f.loot.push_back(q);
  }
  f.validate(w, recovery,rosterLimit);
}
} // namespace vy::combat

#pragma once
#include "liquid_types.hpp"
#include "eva_capabilities.hpp"
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <map>
#include <functional>
#include <optional>
#include <stdexcept>
#include <string>
#include <vector>

namespace vy {
constexpr double TILE = 16, MODEL_SCALE = .8, STEP = 1. / 60;
template <class T> T clamp(T v, T lo, T hi) {
  return std::max(lo, std::min(v, hi));
}
inline double wrap(double v, double size) {
  return std::fmod(std::fmod(v, size) + size, size);
}
inline int wrapi(int v, int size) {
  return (v % size + size) % size;
}
inline double wrapDelta(double a, double b, double size) {
  double d = wrap(b - a, size);
  return d > size / 2 ? d - size : d;
}
// JavaScript ToUint32 after its double-precision arithmetic, including large seeds.
inline uint32_t uint32js(double d) {
  double n = std::fmod(std::trunc(d), 4294967296.);
  return uint32_t(n < 0 ? n + 4294967296. : n);
}
struct Rng {
  uint32_t a;
  explicit Rng(uint32_t seed) : a(seed ? seed : 1) {}
  double next() {
    a += 0x6d2b79f5u;
    uint32_t t = a;
    t = (t ^ (t >> 15)) * (t | 1u);
    t ^= t + ((t ^ (t >> 7)) * (t | 61u));
    return double(t ^ (t >> 14)) / 4294967296.;
  }
};
inline double hash2(double x, double y, double seed) {
  uint32_t h = uint32js((x * 374761393. + y * 668265263.) + seed * 2246822519.);
  h ^= h >> 13;
  h *= 1274126177u;
  return double(h ^ (h >> 16)) / 4294967296.;
}
inline double fade(double t) {
  return t * t * (3 - 2 * t);
}
inline double noise2(double x, double y, double s) {
  double xi = std::floor(x), yi = std::floor(y), xf = fade(x - xi), yf = fade(y - yi);
  double a = hash2(xi, yi, s), b = hash2(xi + 1, yi, s), c = hash2(xi, yi + 1, s),
         d = hash2(xi + 1, yi + 1, s);
  return (a * (1 - xf) + b * xf) * (1 - yf) + (c * (1 - xf) + d * xf) * yf;
}
inline uint32_t readU32(std::istream &in) {
  unsigned char b[4];
  if (!in.read((char *)b, 4))
    throw std::runtime_error("Truncated data");
  return uint32_t(b[0]) | (uint32_t(b[1]) << 8) | (uint32_t(b[2]) << 16) | (uint32_t(b[3]) << 24);
}
inline double readDouble(std::istream &in) {
  uint64_t bits = readU32(in);
  bits |= uint64_t(readU32(in)) << 32;
  double d;
  std::memcpy(&d, &bits, 8);
  return d;
}
inline float readFloat(std::istream &in) {
  uint32_t bits = readU32(in);
  float f;
  std::memcpy(&f, &bits, 4);
  return f;
}
struct World {
  uint32_t seed = 0;
  int cols = 0, rows = 0;
  double spawnX = 0, spawnY = 0;
  std::vector<uint8_t> tiles, original;
  std::vector<float> surface;
  // Derived EVA-only collision view. Never affects tileAt, terrain identity or ship supports.
  std::map<int,std::pair<double,double>> iceCaps;
  bool iceTracking=false;
  double width() const {
    return cols * TILE;
  }
  double height() const {
    return rows * TILE;
  }
  void load(const std::string &file) {
    std::ifstream in(file, std::ios::binary);
    char magic[4];
    if (!in.read(magic, 4) || std::memcmp(magic, "VYW1", 4))
      throw std::runtime_error("Invalid world fixture: " + file);
    seed = readU32(in);
    cols = int(readU32(in));
    rows = int(readU32(in));
    spawnX = readDouble(in);
    spawnY = readDouble(in);
    if (cols < 16 || cols > 8192 || rows < 16 || rows > 8192 || !std::isfinite(spawnX) ||
        !std::isfinite(spawnY))
      throw std::runtime_error("Invalid world dimensions");
    tiles.resize(size_t(cols) * rows);
    if (!in.read((char *)tiles.data(), tiles.size()))
      throw std::runtime_error("Truncated tiles");
    original = tiles;
    surface.resize(cols);
    for (auto &v : surface) {
      v = readFloat(in);
      if (!std::isfinite(v) || v < 0 || v > height())
        throw std::runtime_error("Invalid surface");
    }
  }
  uint8_t at(int tx, int ty) const {
    if (ty < 0)
      return 0;
    if (ty >= rows)
      return 9;
    return tiles[size_t(ty) * cols + wrapi(tx, cols)];
  }
  void refresh(int x) {
    int y = 0;
    while (y < rows && at(x, y) == 0)
      ++y;
    surface[wrapi(x, cols)] = float(y * TILE);
  }
  int mine(int tx, int ty) {
    if (ty < 0 || ty >= rows)
      return 0;
    int x = wrapi(tx, cols), idx = ty * cols + x, t = tiles[idx];
    if (!t || t == 9)
      return 0;
    tiles[idx] = 0;
    refresh(x);
    return t;
  }
  double surfaceAt(double x) const {
    return surface[wrapi(int(std::floor(x / TILE)), cols)];
  }
  double span(double l, double r) const {
    double y = height();
    for (int x = int(std::floor(l / TILE)); x <= int(std::floor((r - .00001) / TILE)); x++)
      y = std::min(y, surfaceAt((x + .5) * TILE));
    return y;
  }
};
inline double actorSurface(const World&p,double left,double right){double y=p.span(left,right);for(int i=int(std::floor(left/TILE));i<=int(std::floor((right-.00001)/TILE));++i){auto q=p.iceCaps.find(wrapi(i,p.cols));if(q!=p.iceCaps.end())y=std::min(y,q->second.first);}return y;}
using IceBreak=std::function<bool(double,double,double,double)>;
// actor_terrain.js: rock and derived fractional lake-ice lids.
inline bool occupied(const World &p, double x, double boots, double w, double h) {
  constexpr double E = .00001;
  int l = int(std::floor((x - w / 2 + E) / TILE)), r = int(std::floor((x + w / 2 - E) / TILE));
  int a = int(std::floor((boots - h + E) / TILE)), b = int(std::floor((boots - E) / TILE));
  for (int j = a; j <= b; j++)
    for (int i = l; i <= r; i++)
      if (p.at(i, j))
        return true;
  for(int i=l;i<=r;++i){auto q=p.iceCaps.find(wrapi(i,p.cols));if(q!=p.iceCaps.end()&&boots>q->second.first+E&&boots-h<q->second.second-E)return true;}
  return false;
}
inline double sweep(const World &p, double x, double y, double dx, double dy, double w, double h) {
  if (!occupied(p, x + dx, y + dy, w, h))
    return 1;
  double lo = 0, hi = 1;
  for (int i = 0; i < 15; i++) {
    double f = (lo + hi) / 2;
    if (occupied(p, x + dx * f, y + dy * f, w, h))
      hi = f;
    else
      lo = f;
  }
  return lo;
}
struct Actor {
  double x = 0, y = 0, w = 16, h = 49.6, vx = 0, vy = 0;
  bool onGround = true;
};
inline void moveSuit(const World &p, Actor &a, double dt, bool bankStep=false) {
  int n = std::max(1, int(std::ceil(std::max(std::abs(a.vx), std::abs(a.vy)) * dt / 4)));
  bool grounded = a.onGround;
  for (int i = 0; i < n; i++) {
    double dx = a.vx * dt / n, dy = a.vy * dt / n;
    if (dx) {
      double q = sweep(p, a.x, a.y, dx, 0, a.w, a.h);
      if(q<1 && bankStep){
        double lip=std::floor((a.y-.00001)/TILE)*TILE;
        if(a.y-lip<=TILE+.00001 && !occupied(p,a.x,lip,a.w,a.h) && !occupied(p,a.x+dx,lip,a.w,a.h) && occupied(p,a.x+dx,lip+.02,a.w,a.h)){a.y=lip;q=1;}
      }
      if (q < 1 && grounded && a.vy >= 0 && !occupied(p, a.x, a.y - TILE, a.w, a.h) &&
          !occupied(p, a.x + dx, a.y - TILE, a.w, a.h)) {
        if (occupied(p, a.x + dx, a.y - TILE + .2, a.w, a.h)) {
          a.y -= TILE;
          q = 1;
        }
      }
      a.x = wrap(a.x + dx * q, p.width());
      if (q < 1)
        a.vx = 0;
    }
    if (dy) {
      double f = sweep(p, a.x, a.y, 0, dy, a.w, a.h);
      a.y += dy * f;
      if (f < 1)
        a.vy = 0;
    }
    grounded = a.vy >= 0 && occupied(p, a.x, a.y + .02, a.w, a.h);
  }
  a.onGround = grounded;
}
struct Player : Actor {
  // Ephemeral stride events, consumed by feedback/audio, never serialized.
  struct Events {
    bool jump = false, land = false, foot = false, boot = false, iceBreak=false;
    int side = 0;
    bool fallReset=false;double fallY=0;
  } events;
  double fuel = 100, phase = 0, t = 0, prep = 0, buffer = 0, power = 0;
  double walk = 0, air = 0, fly = 0, crouch = 0, land = 0, impact = 0;
  int facing = 1;
  bool jetLatch = false, swimCarry=false, swimGuard=false;
  double stroke=0;
  std::optional<double> iceApex;
  void spawn(const World &p) {
    events = {};
    x = wrap(p.spawnX - 150, p.width());
    y = p.span(x - w / 2, x + w / 2);
    vx = vy = 0;
    fuel = 100;
    prep = buffer = power = phase = t = walk = air = fly = crouch = land = impact = 0;
    facing = 1;
    jetLatch = false;swimCarry=swimGuard=false;stroke=0;iceApex.reset();
    onGround = true;
  }
  // Original stride, with098 immutable derived capacities; default preserves base codecs.
  void step(const World &p, double dt, double drive, bool jump, double thrust,
            std::optional<double> assistedSpeed = std::nullopt, Medium medium={}, std::optional<double> swimAxis=std::nullopt, std::optional<double> fallOrigin={}, IceBreak breakIce={}, const suit::Capabilities&caps={}) {
    events = {};
    constexpr double S = .8, RATE = 1.6, PACE = 35.2 * S * RATE, G = 1.62 * 32 * S * RATE * RATE,
                     ENGINE = 144 * S * RATE * RATE;
    double u = clamp((p.cols - 320.) / (p.cols < 320 ? 192. : 384.), -1., 1.), accel = 1 + .3 * u,
           paceFactor = 1 + .2 * u;
    bool wet=medium.fill>0;double axis=swimAxis.value_or(-thrust);
    swimCarry=wet&&(medium.deep||(swimCarry&&!onGround));
    if(axis>=-.01)swimGuard=false;
    if(swimCarry){swimGuard=axis<-.01;thrust=0;jump=false;prep=buffer=0;}else if(swimGuard)thrust=0;
    bool grounded = onGround;
    double oldX = x;
    t += dt;
    land = std::max(0., land - dt);
    buffer = jump ? .18 : std::max(0., buffer - dt);
    if (std::abs(drive) > .06)
      facing = drive > 0 ? 1 : -1;
    double grip = (grounded ? 106 : drive ? 56 : 22) * S * RATE * RATE * dt;
    if (!thrust)
      jetLatch = false;
    power = thrust && !jetLatch && fuel > 0 ? std::min(thrust, fuel / (17 * dt)) : 0;
    vx += clamp(drive * assistedSpeed.value_or(PACE * paceFactor * (power ? caps.flightFactor() : grounded ? caps.walkFactor() : 1)) * (wet ? (1-.12*std::min(1.,6*medium.fill)-.38*medium.fill)*(1-.68*medium.viscous()) : 1) - vx, -grip, grip);
    if (power > 0) {
      fuel = std::max(0., fuel - power * 17 * dt);
      if (fuel < 1e-7) {
        fuel = 0;
        jetLatch = true;
      }
      prep = 0;
    }
    if (grounded && prep <= 0 && buffer > 0 && !power) {
      prep = .166;
      buffer = 0;
    }
    double anticipation = 0;
    if (prep > 0) {
      anticipation = std::sin((1 - prep / .166) * 3.141592653589793 * .78);
      prep = std::max(0., prep - dt);
      if (!prep && grounded) {
        vy = -76 * S * RATE;
        events.jump = true;
      }
    }
    double net = G * accel - power * ENGINE;
    if(swimCarry){
      double target=(axis<0?axis*27:axis>0?axis*31:10)*(1-.69*medium.viscous());
      vy+=(target-vy)*(1-std::exp(-9*dt));
      if(axis<0&&medium.depth>0&&vy<0)vy=std::max(vy,-std::max(0.,medium.depth-.75*TILE)/dt);
    }else{
    vy = clamp(vy + (net * (power && net < 0 ? caps.flightFactor() : 1) - vy * (power * .65 + .012) * RATE) * dt, -(power ? 54 * caps.flightFactor() : 90) * S * RATE,
               125 * S * RATE);
    if(wet)vy*=std::exp(-(4*medium.fill+14*medium.lava)*dt);
    }
    bool track=p.iceTracking;auto apex=iceApex;
    if(track){if(grounded){double plane=std::round(y);apex=std::abs(y-plane)<=.021?plane:y;}else if(!apex)apex=std::min(y,fallOrigin.value_or(y));}
    events.fallReset=swimCarry||vy<=0||power>0;events.fallY=y;
    double impactVy = vy;
    moveSuit(p, *this, dt,swimCarry&&medium.depth>0&&medium.depth<TILE&&axis<0);
    if(track){if(impactVy<=0)apex=y;
      if(!grounded&&onGround&&impactVy>0&&apex&&breakIce&&breakIce(x,y,w,*apex)){events.iceBreak=true;onGround=occupied(p,x,y+.02,w,h);if(!onGround)vy=impactVy;}
      iceApex=onGround?std::nullopt:apex;
    }else iceApex.reset();
    if (onGround) {
      if (!grounded && impactVy > 4) {
        events.land = true;
        land = .25;
        impact = clamp(impactVy / (74 * S * RATE), .15, 1.);
      }
      if (!power)
        fuel = std::min(double(caps.maxJet()), fuel + 55 * dt);
    }
    int previousFoot = int(std::floor(phase / 3.141592653589793));
    phase += std::abs(wrapDelta(oldX, x, p.width())) * 3.141592653589793 * 2 / (26.45 * S);
    events.foot = !wet && onGround && previousFoot != int(std::floor(phase / 3.141592653589793));
    events.boot = events.foot && grounded && !power;
    events.side = previousFoot;
    auto approach = [dt](double current, double target, double rate) {
      return current + (target - current) * (1 - std::exp(-rate * dt));
    };
    walk = approach(walk, onGround ? clamp(std::abs(vx) / (PACE * paceFactor), 0., 1.) : 0, 12);
    air = approach(air, onGround ? 0 : 1, 12);
    fly = approach(fly, !onGround && power ? 1 : 0, 7);
    crouch = approach(
        crouch,
        std::max(anticipation, land ? std::sin((1 - land / .25) * 3.141592653589793) * impact : 0),
        24);
    if(medium.deep)stroke=std::fmod(stroke+(3.1+2.1*std::max(std::abs(drive),std::abs(axis)))*(1-.48*medium.viscous())*dt,6.283185307179586);
    else if(!swimCarry)stroke=0;
    if (fuel <= 0)
      power = 0;
  }
};
inline int dropGroup(int tile) {
  if (tile <= 0 || tile == 9 || tile > 16)
    return -1;
  if (tile == 16)return 5;
  if (tile == 13)
    return 2;
  if (tile == 14)
    return 3;
  if (tile == 15)
    return 4;
  if (tile == 3 || tile == 5 || tile == 7 || (tile >= 10 && tile <= 12))
    return 1;
  return 0;
}
inline double miningTime(int tile, bool chained = false, double multiplier = 1) {
  int g = dropGroup(tile);
  double base = g == 0 ? .22 : g == 1 ? .34 : g == 2 ? .5 : g == 3 ? .67 : g==5 ? .82 : .73;
  return (2 * base + (chained ? .5 : 0)) / (std::isfinite(multiplier)?std::max(1.,multiplier):1.);
}
// Original1.6.11 shared reach: circular radius plus facing-aware head corridor.
// facing0 intentionally accepts either side (original remote/unknown orientation default).
inline bool inMiningRange(const World &p, double px, double py, int tx, int ty, int facing=0) {
  double dx = tx - int(std::floor(wrap(px, p.width()) / TILE));
  if (dx > p.cols / 2.) dx -= p.cols;
  else if (dx < -p.cols / 2.) dx += p.cols;
  double dy=ty-std::floor(py/TILE);
  if(dy>2)return false;
  if(std::hypot(dx,dy)<=3.35)return true;
  double levels=std::floor((py-30)/TILE)-ty+1;
  return levels>=1&&levels<=3&&std::abs(dx)<=std::min(levels,2.)&&
         (dx==0||!facing||(dx>0)==(facing>0));
}
} // namespace vy

#include "../src/state.hpp"
#include <iostream>
#include <zlib.h>
using namespace vy;
namespace {
int checks = 0;
void check(bool b, const char *s) {
  ++checks;
  if (!b)
    throw std::runtime_error(s);
}
std::string unzip(const char *p) {
  gzFile f = gzopen(p, "rb");
  if (!f)
    throw std::runtime_error(p);
  std::string s;
  char b[8192];
  int n;
  while ((n = gzread(f, b, sizeof b)) > 0)
    s.append(b, n);
  gzclose(f);
  return s;
}
water::Flow readState(std::istream &i, const World &w) {
  water::Flow f(w);
  int n, q;
  i >> f.phase >> n >> q;
  for (int j = 0; j < n; ++j) {
    int k, v;
    i >> k >> v;
    f.put(k, v);
  }
  for (int j = 0; j < q; ++j) {
    int k;
    i >> k;
    f.active.add(k);
  }
  check(bool(i), "oracle state stream");
  f.validate(w);
  return f;
}
void same(const water::Flow &a, const water::Flow &b) {
  check(a.phase == b.phase, "phase");
  check(a.cells == b.cells, "cells");
  check(a.active.order == b.active.order, "insertion queue");
  check(a.rows == b.rows, "rows");
}
std::vector<double> motion(const Player &a) {
  return {a.x,
          a.y,
          a.vx,
          a.vy,
          a.fuel,
          a.phase,
          a.t,
          a.prep,
          a.buffer,
          a.power,
          a.walk,
          a.air,
          a.fly,
          a.crouch,
          a.land,
          a.impact,
          double(a.facing),
          double(a.jetLatch),
          double(a.onGround),
          a.stroke,
          double(a.swimCarry),
          double(a.swimGuard)};
}
void initial(std::istream &i, Player &a) {
  i >> a.x >> a.y >> a.vx >> a.vy >> a.fuel >> a.phase >> a.t >> a.prep >> a.buffer >> a.power >>
      a.walk >> a.air >> a.fly >> a.crouch >> a.land >> a.impact >> a.facing >> a.jetLatch >>
      a.onGround >> a.stroke >> a.swimCarry >> a.swimGuard;
}
} // namespace
namespace {
generation::Planet fixture(int sc) {
  generation::Planet p;
  auto &w = p.world;
  w.seed = 12345;
  w.cols = w.rows = 64;
  w.spawnX = 400;
  w.spawnY = 704;
  w.tiles.assign(4096, 0);
  p.biomes.clear();
  w.surface.assign(64, 704);
  p.heights.assign(64, 44);
  for (int x = 0; x < 64; ++x)
    p.biomes.push_back(sc == 5 && x % 3 == 0 ? generation::Prairie : generation::Tundra);
  for (int y = 44; y < 64; ++y)
    for (int x = 0; x < 64; ++x)
      w.tiles[y * 64 + x] = y == 63 ? 9 : 1;
  w.original = w.tiles;
  return p;
}
water::Flow init(generation::Planet &p, int sc) {
  water::Flow f(p.world);
  for (int x = 0; x < 64; ++x)
    for (int y = 40; y < 44; ++y)
      f.put(y * 64 + x, y == 40 ? (sc == 1 ? 1 : sc == 2 ? 7 : 16) : 16);
  if (sc == 4)
    f.wake(40 * 64 + 30);
  f.frost.attach(f, p, sc >= 3);
  f.frost.sync(f, p.world);
  return f;
}
void state(std::istream &i, const water::Flow &f) {
  World ew;
  ew.seed = f.seed;
  ew.cols = f.w;
  ew.rows = f.h;
  ew.tiles.assign(f.w * f.h, 0);
  auto expected = readState(i, ew);
  same(f, expected);
  int n, k;
  i >> n;
  std::set<int> locks;
  for (int j = 0; j < n; ++j) {
    i >> k;
    locks.insert(k);
  }
  check(locks == f.frost.locked, "original locks");
  i >> n;
  std::list<std::pair<int, int64_t>> wait;
  for (int j = 0; j < n; ++j) {
    int x, t;
    i >> x >> t;
    wait.push_back({x, t});
  }
  auto actual = f.frost.wait;
  for (auto &v : actual)
    v.second = std::max<int64_t>(0, v.second - f.frost.clock);
  check(actual == wait, "original wait order and duration");
  int flash;
  i >> flash;
  check(bool(f.frost.flash) == bool(flash), "original flash");
  if (flash) {
    double x, y;
    int t;
    i >> x >> y >> t;
    check(f.frost.flash->x == x && f.frost.flash->y == y && f.frost.flash->t == t, "flash values");
  }
  check(bool(i), "frost oracle stream");
}
} // namespace
int main() {
  try {
    int steps = 0, worlds = 0, motions = 0, arts = 0;
    std::string tag;
    std::istringstream flows(unzip("reference/frost-1.6.7/flow.txt.gz"));
    while (flows >> tag) {
      int sc;
      flows >> sc;
      auto p = fixture(sc);
      auto &w = p.world;
      auto f = init(p, sc);
      state(flows, f);
      int mass = f.mass();
      for (int j = 0; j < 600; ++j) {
        int op, k, aboard, visits, n;
        double x, boots, width, origin, ax, ay;
        flows >> op >> k >> x >> boots >> width >> origin >> ax >> ay >> aboard >> visits >> n;
        if (op == 1) {
          w.tiles[k] = 0;
          w.refresh(k % 64);
          f.frost.terrain(f, w, k % 64, k / 64);
          f.opened(w, k);
        }
        if (op == 2)
          f.frost.breakUnder(f, w, x, boots, width, origin);
        check(f.step(w) == visits, "original flow visits");
        Player a;
        a.x = ax;
        a.y = ay;
        check(f.frost.step(f, w, &a, aboard) == n, "original freeze budget");
        f.frost.sync(f, w);
        state(flows, f);
        f.validate(w);
        f.frost.validate(f, w, p);
        check(f.mass() == mass, "mass across freezing/mining/fracture");
        ++steps;
        if (j % 53 == 0) {
          auto copy = f;
          auto world = w;
          copy.step(world);
          copy.frost.step(copy, world, &a, aboard);
          auto clone = f;
          clone.step(world);
          clone.frost.step(clone, world, &a, aboard);
          check(copy.cells == clone.cells && copy.frost.wait == clone.frost.wait &&
                    copy.frost.locked == clone.frost.locked,
                "copy safe independent queues");
          std::stringstream encoded;
          water::write(encoded, f);
          water::writeFrost(encoded, f);
          auto restored = water::read(encoded, w);
          water::readFrost(encoded, restored, w, p);
          restored.step(w);
          restored.frost.step(restored, w, &a, aboard);
          auto normalize = [](const water::Frost &s) {
            auto q = s.wait;
            for (auto &v : q)
              v.second = std::max<int64_t>(0, v.second - s.clock);
            return q;
          };
          check(restored.cells == clone.cells && restored.active.order == clone.active.order &&
                    restored.frost.locked == clone.frost.locked &&
                    normalize(restored.frost) == normalize(clone.frost),
                "frost save exact next step with relative waits");
        }
      }
    }
    std::ifstream pools("reference/frost-1.6.7/pools.txt");
    while (pools >> tag) {
      generation::Options o;
      o.type = tag;
      int shores;
      double ship, foot;
      pools >> o.seed >> o.width >> o.baseWidth >> shores >> ship >> foot;
      generation::Planet p(o);
      auto before = p.world.tiles;
      std::vector<std::pair<double, double>> zones = {{p.world.spawnX, 14}, {ship, 14}};
      std::optional<water::Flow> warm;
      if (o.type == "garden")
        warm = water::pools(p, zones, ship, foot, shores);
      auto f = water::pools(p, zones, ship, foot, shores, true, warm);
      f.frost.attach(f, p, false);
      state(pools, f);
      check(p.world.tiles == before, "cold pools don't carve");
      f.frost.validate(f, p.world, p);
      ++worlds;
    }
    std::istringstream stream(unzip("reference/frost-1.6.7/motion.txt.gz"));
    while (stream >> tag) {
      int sc;
      stream >> sc;
      auto p = fixture(sc);
      auto &w = p.world;
      auto f = init(p, sc < 3 ? sc : 0);
      Player a;
      initial(stream, a);
      double fall = a.y;
      state(stream, f);
      for (int j = 0; j < 450; ++j) {
        double dt, drive, thrust, axis, fill, depth;
        int jump, deep;
        stream >> dt >> drive >> jump >> thrust >> axis >> fill >> depth >> deep;
        auto m = water::sample(w, f, a);
        check(std::abs(m.fill - fill) < 1e-10 && std::abs(m.depth - depth) < 1e-9 &&
                  m.deep == bool(deep),
              "original medium excludes lids");
        a.step(w, dt, drive, jump, thrust, {}, m, axis, fall,
               [&](double x, double y, double width, double apex) {
                 bool broke = f.frost.breakUnder(f, w, x, y, width, apex);
                 if (broke)
                   f.frost.sync(f, w);
                 return broke;
               });
        if (a.onGround || a.vy <= 0 || a.power > 0)
          fall = a.y;
        int col = 0;
        for (double actual : motion(a)) {
          double expected;
          stream >> expected;
          if (std::abs(actual - expected) > 2e-7) {
            std::cerr << "scenario=" << sc << " frame=" << j << " col=" << col
                      << " got=" << std::setprecision(17) << actual << " expected=" << expected
                      << '\n';
            check(false, "original frost stride");
          }
          ++col;
          check(true, "stride value");
        }
        int has;
        double apex;
        stream >> has >> apex;
        check(bool(a.iceApex) == bool(has) && (!has || std::abs(*a.iceApex - apex) < 2e-7),
              "ice apex continuation");
        f.step(w);
        f.frost.step(f, w, &a, false);
        f.frost.sync(f, w);
        state(stream, f);
        ++motions;
      }
    }
    std::ifstream art("reference/frost-1.6.7/art.txt");
    int sc;
    double cx;
    while (art >> sc >> cx) {
      auto p = fixture(sc);
      auto f = init(p, sc);
      if (sc == 2)
        f.frost.breakUnder(f, p.world, 400, 647, 16, 500);
      int count;
      art >> count;
      int seen = 0;
      water::drawFrost(f, cx, 610, 480, 270, [&](int x, int y, int w, int h, const char *c) {
        int ex, ey, ew, eh;
        std::string ec;
        art >> ex >> ey >> ew >> eh >> ec;
        check(x == ex && y == ey && w == ew && h == eh && c == ec,
              "original ice drawing rect and palette");
        ++seen;
      });
      check(count == seen, "draw count");
      ++arts;
    }
    // Strict >5 tiles, fractional lids, seam and no lateral propagation.
    for (double origin : {560., 559.999}) {
      auto p = fixture(0);
      auto f = init(p, 0);
      int mass = f.mass();
      check(f.frost.breakUnder(f, p.world, 0, 640, 16, origin) == (origin < 560),
            "exact five tile threshold");
      check(f.mass() == mass, "fracture no mass loss");
      if (origin < 560)
        check(!f.frost.locked.count(40 * 64) && !f.frost.locked.count(40 * 64 + 63) &&
                  f.frost.locked.count(40 * 64 + 1),
              "boots only at seam");
    }
    std::cout << "FROST40_PASS checks=" << checks << " flow=" << steps << " pool_worlds=" << worlds
              << " motion=" << motions << " art=" << arts << '\n';
  } catch (const std::exception &e) {
    std::cerr << "FROST40_FAIL checks=" << checks << " " << e.what() << '\n';
    return 1;
  }
}

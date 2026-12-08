#include "../src/eva_art.hpp"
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
int main() {
  try {
    std::istringstream flows(unzip("reference/water-1.6.7/flow.txt.gz"));
    std::string tag;
    int flowSteps = 0, poolWorlds = 0, motionSteps = 0;
    while (flows >> tag) {
      int scenario, steps;
      flows >> scenario >> steps;
      World w;
      w.load("reference/water-1.6.7/flow" + std::to_string(scenario) + ".bin");
      auto f = readState(flows, w);
      int mass = f.mass();
      for (int j = 0; j < steps; ++j) {
        int k, n;
        flows >> k >> n;
        if (k >= 0) {
          w.tiles[k] = 0;
          f.opened(w, k);
        }
        int visits = f.step(w, std::array<int, 4>{48, 24, 0, 1}[scenario % 4]);
        check(visits == n, "visit budget");
        auto expect = readState(flows, w);
        same(f, expect);
        check(f.mass() == mass, "finite mass");
        if (j % 37 == 0) {
          std::stringstream s;
          water::write(s, f);
          auto copy = water::read(s, w);
          same(copy, f);
          auto moved = std::move(copy);
          auto cloned = moved;
          cloned.step(w);
          moved.step(w);
          same(cloned, moved);
        }
        ++flowSteps;
      }
    }
    std::ifstream pools("reference/water-1.6.7/pools.txt");
    check(bool(pools), "pools oracle");
    int seedsWithWater = 0;
    while (pools >> tag) {
      generation::Options o;
      int shores, exclusion;
      double ship, foot;
      pools >> o.seed >> o.width >> o.baseWidth >> shores >> exclusion >> ship >> foot;
      o.type = "garden";
      generation::Planet p(o);
      auto before = p.world.tiles;
      std::vector<std::pair<double, double>> zones{{p.world.spawnX, 14}, {ship, 14}};
      if (exclusion)
        zones.push_back({8, 9});
      auto f = water::pools(p, zones, ship, foot, shores);
      auto expected = readState(pools, p.world);
      same(f, expected);
      check(before == p.world.tiles, "pools never carve");
      check(f.active.empty() && !f.phase, "natural rest");
      seedsWithWater += !f.cells.empty();
      ++poolWorlds;
    }
    std::istringstream motions(unzip("reference/water-1.6.7/motion.txt.gz"));
    while (motions >> tag) {
      int scenario, steps;
      motions >> scenario >> steps;
      World w;
      w.load("reference/water-1.6.7/motion" + std::to_string(scenario) + ".bin");
      Player a;
      initial(motions, a);
      auto f = readState(motions, w);
      for (int j = 0; j < steps; ++j) {
        double dt, drive, thrust, axis, fill, depth;
        int jump, deep;
        motions >> dt >> drive >> jump >> thrust >> axis >> fill >> depth >> deep;
        auto m = water::sample(w, f, a);
        check(std::abs(m.fill - fill) < 1e-10, "medium fill");
        check(std::abs(m.depth - depth) < 1e-9 && m.deep == bool(deep), "contiguous depth");
        a.step(w, dt, drive, jump, thrust, std::nullopt, m, axis);
        int column = 0;
        for (double actual : motion(a)) {
          double expected;
          motions >> expected;
          if (std::abs(actual - expected) > 2e-7) {
            std::cerr << "scenario=" << scenario << " step=" << j << " col=" << column
                      << " actual=" << std::setprecision(17) << actual << " expected=" << expected
                      << '\n';
            check(false, "original wet stride");
          }
          ++column;
          check(true, "motion value");
        }
        check(bool(motions), "motion stream");
        ++motionSteps;
      }
    }
    std::ifstream joints("reference/water-1.6.7/joints.txt");
    int poses = 0;
    eva::Pose p;
    p.swim = true;
    while (joints >> p.direction >> p.stroke) {
      p.time = p.stroke * 1.5;
      auto g = eva::grip(p), l = eva::lens(p);
      for (double v : {g[0], g[1], l[0], l[1]}) {
        double e;
        joints >> e;
        check(std::abs(v - e) < 1e-10, "original grip lens swim transform");
      }
      auto r = eva::scaled(p, .8);
      check(r.w == 70 && r.h == 80, "bounded swim raster");
      ++poses;
    }
    // Rejection and transaction: no mass/queue/solid/identity coercion.
    World w;
    w.load("reference/water-1.6.7/flow0.bin");
    water::Flow f(w);
    f.put(65, 16);
    f.active.add(65);
    f.phase = 3;
    std::stringstream s;
    water::write(s, f);
    auto valid = s.str();
    for (auto bad : std::vector<std::string>{"WATER17 1 12345 64 64 0 1 1 0\n65 16\n",
                                             "WATER17 1 12345 64 64 0 16 1 2\n65 16\n65 65\n",
                                             "WATER17 1 12345 64 64 4 0 0 0\n",
                                             "WATER17 1 12345 64 64 0 16 1 0\n2816 16\n",
                                             "WATER17 0 12345 64 64 0 16 1 0\n65 16\n"}) {
      bool rejected = false;
      try {
        std::istringstream i(bad);
        water::read(i, w);
      } catch (...) {
        rejected = true;
      }
      check(rejected, "invalid water rejected");
    }
    // Right-seam suit, air gaps and aboard authority do not wake or mutate the volume.
    Player a;
    a.x = 0;
    a.y = 672;
    a.onGround = false;
    water::Flow seam(w);
    for (int y = 39; y < 42; ++y) {
      seam.put(y * 64, 16);
      seam.put(y * 64 + 63, 16);
    }
    check(water::sample(w, seam, a).deep, "wrap sample");
    check(water::sample(w, seam, a, true).fill == 0, "aboard dry");
    check(seam.active.empty(), "sample read only");
    seam.put(40 * 64, 0);
    check(!water::sample(w, seam, a).deep, "air gap not counted");
    check(flowSteps == 6000 && motionSteps == 7200 && poolWorlds == 96 && poses == 56 &&
              seedsWithWater > 0,
          "corpus complete");
    std::cout << "WATER_CPU_PASS checks=" << checks << " flow=" << flowSteps
              << " motion=" << motionSteps << " worlds=" << poolWorlds
              << " pools_present=" << seedsWithWater << " poses=" << poses << '\n';
    return 0;
  } catch (const std::exception &e) {
    std::cerr << "WATER_FAIL " << e.what() << '\n';
    return 1;
  }
}

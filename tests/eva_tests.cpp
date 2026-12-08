#include "../src/eva_art.hpp"
#include "../src/state.hpp"
#include <iostream>
#include <sstream>
#include <zlib.h>
using namespace vy;
int checks = 0;
void check(bool ok, const std::string &label) {
  ++checks;
  if (!ok)
    throw std::runtime_error(label);
}
std::string gzip(const char *file) {
  gzFile f = gzopen(file, "rb");
  check(bool(f), file);
  std::string s;
  char b[32768];
  int n;
  while ((n = gzread(f, b, sizeof b)) > 0)
    s.append(b, n);
  int result = gzclose(f);
  check(n == 0 && result == Z_OK, "gzip integrity");
  return s;
}
std::vector<double> state(const Player &p) {
  return {p.x,
          p.y,
          p.vx,
          p.vy,
          p.fuel,
          p.phase,
          p.t,
          p.prep,
          p.buffer,
          p.power,
          p.walk,
          p.air,
          p.fly,
          p.crouch,
          p.land,
          p.impact,
          double(p.facing),
          double(p.jetLatch),
          double(p.onGround)};
}
void assign(Player &p, const std::vector<double> &s) {
  p.x = s[0];
  p.y = s[1];
  p.vx = s[2];
  p.vy = s[3];
  p.fuel = s[4];
  p.phase = s[5];
  p.t = s[6];
  p.prep = s[7];
  p.buffer = s[8];
  p.power = s[9];
  p.walk = s[10];
  p.air = s[11];
  p.fly = s[12];
  p.crouch = s[13];
  p.land = s[14];
  p.impact = s[15];
  p.facing = int(s[16]);
  p.jetLatch = s[17];
  p.onGround = s[18];
}
int main() {
  try {
    auto rgba = gzip("reference/eva-1.6.7/rgba.gz");
    std::ifstream art("reference/eva-1.6.7/art.txt");
    check(bool(art), "pose oracle");
    eva::Pose pose;
    size_t offset = 0;
    int frames = 0;
    double gx, gy, lx, ly;
    size_t pixels = 0;
    while (art >> pose.time >> pose.phase >> pose.walk >> pose.air >> pose.fly >> pose.thrust >>
           pose.crouch >> pose.rise >> pose.direction >> pose.lamp >> pose.tool >> gx >> gy >> lx >>
           ly) {
      for (auto image : {eva::model(pose), eva::miniature(pose)}) {
        check(offset + image.data.size() <= rgba.size(), "RGBA bounds");
        size_t mismatch = 0;
        for (size_t i = 0; i < image.data.size(); i++) {
          if (image.data[i] != uint8_t(rgba[offset + i]))
            ++mismatch;
        }
        check(!mismatch, "RGBA pose " + std::to_string(frames) + " width" +
                             std::to_string(image.w) + " different bytes " +
                             std::to_string(mismatch));
        offset += image.data.size();
        pixels += size_t(image.w) * image.h;
      }
      auto g = eva::grip(pose, -12.25, 127.625), l = eva::lens(pose, -12.25, 127.625);
      check(std::abs(g[0] - gx) < 1e-12 && std::abs(g[1] - gy) < 1e-12, "grip");
      check(std::abs(l[0] - lx) < 1e-12 && std::abs(l[1] - ly) < 1e-12, "lens");
      ++frames;
    }
    check(frames == 320 && offset == rgba.size(), "art corpus complete");
    std::istringstream motion(gzip("reference/eva-1.6.7/motion.txt.gz"));
    std::string name;
    int mode, n, scenarios = 0, steps = 0;
    double worst = 0;
    while (motion >> name >> mode >> n) {
      World w;
      w.load("reference/eva-1.6.7/" + name + ".bin");
      Player p;
      std::vector<double> initial(19);
      for (auto &v : initial)
        check(bool(motion >> v), "initial field");
      assign(p, initial);
      for (int i = 0; i < n; ++i) {
        double dt, drive, thrust;
        int jump;
        check(bool(motion >> dt >> drive >> jump >> thrust), "input");
        p.step(w, dt, drive, jump, thrust);
        auto got = state(p);
        for (int k = 0; k < 19; ++k) {
          double expected;
          check(bool(motion >> expected), "expected field");
          double error = std::abs(got[k] - expected);
          worst = std::max(worst, error);
          check(error <= 1e-8, name + " mode" + std::to_string(mode) + " step" + std::to_string(i) +
                                   " field" + std::to_string(k) + " err " + std::to_string(error));
        }
        ++steps;
      }
      ++scenarios;
    }
    check(scenarios == 30 && steps == 22000, "motion corpus complete");
    generation::Planet planet;
    Player current;
    current.spawn(planet.world);
    int bag[5]{};
    SaveMeta meta;
    meta.identity = identify(planet);
    meta.timestamp = 12345;
    int snapshots = 0;
    for (int i = 0; i < 600; ++i) {
      current.step(planet.world, STEP, i % 200 < 100 ? 1 : -1, i % 139 == 0,
                   i % 100 < 40 ? .37 : 0);
      if (i % 7)
        continue;
      auto raw = serializePrototype(planet.world, current, bag, &meta);
      auto record = parsePrototype(raw);
      World world = planet.world;
      Player restored;
      applyPrototype(record, world, restored, bag);
      check(state(current) == state(restored), "v4 exact motion snapshot");
      auto continuous = current;
      for (int j = 0; j < 120; ++j) {
        double drive = j % 40 < 20 ? .2 : -.7, thrust = j % 80 < 30 ? .68 : 0;
        continuous.step(planet.world, STEP, drive, j == 35, thrust);
        restored.step(world, STEP, drive, j == 35, thrust);
        check(state(continuous) == state(restored), "resumed path equals uninterrupted motion");
      }
      ++snapshots;
    }
    for (const std::string replacement : {"nan", "inf", "1001", "-1001"}) {
      auto raw = serializePrototype(planet.world, current, bag, &meta);
      auto start = raw.find("EVA4 ") + 5, end = raw.find(' ', start);
      raw.replace(start, end - start, replacement);
      auto c = raw.find("CHECKSUM ");
      raw = raw.substr(0, c);
      raw += "CHECKSUM " + std::to_string(saveChecksum(raw)) + "\n";
      bool rejected = false;
      try {
        parsePrototype(raw);
      } catch (const std::exception &) {
        rejected = true;
      }
      check(rejected, "corrupt motion rejected with valid checksum");
    }
    auto invalid = current;
    invalid.walk = 1.001;
    bool rejected = false;
    try {
      serializePrototype(planet.world, invalid, bag, &meta);
    } catch (const std::exception &) {
      rejected = true;
    }
    check(rejected, "invalid pose cannot be published");
    check(snapshots == 86, "kinematic persistence corpus complete");
    std::cout << "PASS " << checks << " EVA checks; " << sizeof(void *) * 8 << "-bit: " << frames
              << " original procedural poses, " << pixels
              << " exact RGBA pixels incl .8 nearest miniature, grip/lens; " << scenarios
              << " motion scenarios/" << steps << " steps/19 fields, max error " << worst
              << ";86 snapshots/10320 resumed steps exact, invalid-state rejection. Dry base suit "
                 "only; no survival/wet/upgrades/SUA claim.\n";
  } catch (const std::exception &e) {
    std::cerr << "FAIL EVA: " << e.what() << '\n';
    return 1;
  }
}

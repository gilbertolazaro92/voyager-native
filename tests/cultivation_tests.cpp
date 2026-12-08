#include "cultivation_fixture.hpp"
#include <iostream>
#include <zlib.h>
using namespace vy;
int checks = 0;
void check(bool b, const std::string &s) {
  ++checks;
  if (!b)
    throw std::runtime_error(s);
}
std::string unzip(const char *p) {
  auto f = gzopen(p, "rb");
  check(bool(f), "oracle open");
  std::string s;
  char b[32768];
  int n;
  while ((n = gzread(f, b, sizeof b)) > 0)
    s.append(b, n);
  check(n == 0 && gzclose(f) == Z_OK, "oracle gzip");
  return s;
}
std::string resign(std::string s) {
  s.resize(s.rfind("CHECKSUM "));
  return s + "CHECKSUM " + std::to_string(saveChecksum(s)) + "\n";
}
int main(int argc, char **argv) {
  try {
    if (argc == 3 && std::string(argv[1]) == "--fixture") {
      CultivationFixture f;
      atomicWrite(argv[2], f.raw());
      std::cout << f.column << '\n';
      return 0;
    }
    World w;
    w.cols = 32;
    w.rows = 80;
    w.surface.resize(32);
    w.tiles.resize(32 * 80);
    w.original.resize(32 * 80);
    std::istringstream ops(unzip("reference/cultivation-1.6.7/planting.gz"));
    std::string line;
    int count = 0, success = 0;
    while (std::getline(ops, line)) {
      std::istringstream r(line);
      uint32_t seed;
      int b, soil, sterile, occupied, cut, tx, y, yes;
      std::string kind;
      r >> seed >> b >> soil >> sterile >> occupied >> cut >> tx >> y >> kind >> yes;
      w.seed = seed;
      w.surface.assign(32, y * 16);
      w.tiles.assign(32 * 80, soil);
      std::vector<generation::Biome> biomes(32, generation::Biome(b));
      std::vector<generation::Tree> ts;
      if (occupied) {
        generation::Tree t;
        t.x = wrapi(tx, 32) * 16 + 8;
        t.cut = cut;
        ts.push_back(t);
      }
      auto got = cultivation::candidate(w, biomes, sterile, ts, tx, kind == "-" ? "" : kind);
      check(bool(got) == bool(yes), "original planting acceptance " + std::to_string(count));
      if (yes) {
        generation::Tree expected;
        r >> expected.x >> expected.y >> expected.kind >> expected.blocks >> expected.height >>
            expected.width >> expected.variant >> expected.phase >> expected.time >>
            expected.planted >> expected.cut;
        check(bool(r), "oracle fields");
        check(got->x == expected.x && got->y == expected.y && got->kind == expected.kind &&
                  got->blocks == expected.blocks && got->height == expected.height &&
                  got->width == expected.width && got->variant == expected.variant &&
                  got->phase == 0 && got->time == 0 && got->planted == 1 && !got->cut,
              "original deterministic planted geometry");
        ++success;
      }
      ++count;
    }
    check(count == 12000 && success > 100, "planting coverage");
    std::istringstream growth(unzip("reference/cultivation-1.6.7/growth.gz"));
    int ticks = 0;
    while (std::getline(growth, line)) {
      std::istringstream r(line);
      generation::Tree t;
      double dt, time;
      int phase;
      r >> t.phase >> t.cut >> t.time >> dt >> phase >> time;
      std::vector<generation::Tree> ts{t};
      auto changed = cultivation::grow(ts, dt);
      check(ts[0].phase == phase && std::abs(ts[0].time - time) < 1e-12, "original growth state");
      check(changed.empty() == (phase == t.phase), "exact invalidation events");
      ++ticks;
    }
    check(ticks == 18000, "growth coverage");
    CultivationFixture f;
    auto trees = f.planet.trees;
    auto bag = *f.meta.inventory;
    auto &p = f.planet;
    auto orig = bag;
    check(!cultivation::plant(p.world, p.biomes, p.sterile, trees, bag, f.column, 2) && bag == orig,
          "wrong slot no debit");
    check(!cultivation::plant(p.world, p.biomes, p.sterile, trees, bag, f.column, 3, false) &&
              bag == orig,
          "seated/transition no planting");
    check(cultivation::plant(p.world, p.biomes, p.sterile, trees, bag, f.column, 3) &&
              bag.slots[3].n == 2 && bag.slots[3].favorite,
          "selected favorite seed consumes exactly one");
    auto once = bag;
    check(!cultivation::plant(p.world, p.biomes, p.sterile, trees, bag, f.column, 3) && bag == once,
          "occupied site no debit");
    for (int phase = 0; phase < 3; ++phase) {
      trees.back().phase = phase;
      trees.back().time = phase == 2 ? 0 : phase == 1 ? 33.123456789 : 13.123456789;
      auto m = f.meta;
      m.inventory = bag;
      m.flora = ecology::capture(trees, p.plants, 777);
      m.garden = cultivation::capture(trees);
      check(m.flora->trees == p.trees.size(), "v9 generated count excludes planted trees");
      auto raw = serializePrototype(p.world, f.player, f.bag, &m);
      auto record = parsePrototype(raw);
      check(record.version == 10, "v10 schema");
      validatePlayable(record);
      auto world = p.world;
      Player player = f.player;
      SaveMeta loaded;
      int items[5]{};
      applyPrototype(record, world, player, items, &loaded);
      auto ts = p.trees;
      auto ps = p.plants;
      ecology::install(*loaded.flora, ts, ps);
      cultivation::install(*loaded.garden, world, p, ts);
      check(ts.back().phase == trees.back().phase && ts.back().time == trees.back().time &&
                ts.back().variant == trees.back().variant,
            "growth geometry and exact clock survive load");
      check(serializePrototype(world, player, items, &loaded) == raw, "byte-exact v10 roundtrip");
      auto resume = trees;
      cultivation::grow(resume, .2);
      cultivation::grow(ts, .2);
      check(resume.back().time == ts.back().time && resume.back().phase == ts.back().phase,
            "resume grows identically");
      for (int fault = 0; fault < 8; ++fault) {
        auto bad = record;
        switch (fault) {
        case 0:
          bad.meta.garden->push_back(bad.meta.garden->back());
          break;
        case 1:
          bad.meta.garden->back().column = world.cols;
          break;
        case 2:
          bad.meta.garden->back().kind = "invalid";
          break;
        case 3:
          bad.meta.garden->back().phase = 3;
          break;
        case 4:
          bad.meta.garden->back().time = -1;
          break;
        case 5:
          bad.meta.garden->back().time = std::numeric_limits<double>::infinity();
          break;
        case 6:
          bad.meta.garden.reset();
          break;
        case 7:
          bad.meta.flora.reset();
          break;
        }
        bool rejected = false;
        try {
          applyPrototype(bad, world, player, items, &loaded);
        } catch (...) {
          rejected = true;
        }
        check(rejected && world.tiles == p.world.tiles &&
                  loaded.garden->back().time == trees.back().time,
              "failed v10 load preserves active state");
      }
      auto at = raw.find("PLANTED10 "), end = raw.find("META2 ", at);
      for (const std::string bad :
           {"PLANTED10 -1\n", "PLANTED10 99999\n", "PLANTED10 1\n0 roble 0 nan\n",
            "PLANTED10 1\n-1 roble 0 0\n", "PLANTED10 1\n0 roble 0 14\n"}) {
        auto bytes = raw;
        bytes.replace(at, end - at, bad);
        bool rejected = false;
        try {
          validatePlayable(parsePrototype(resign(bytes)));
        } catch (...) {
          rejected = true;
        }
        check(rejected, "malformed/re-signed planted data");
      }
    }
    trees.back().cut = 1;
    auto n = trees.size();
    check(cultivation::capture(trees).empty(), "cut planted tree omitted");
    check(cultivation::plant(p.world, p.biomes, p.sterile, trees, bag, f.column, 3) &&
              trees.size() == n && trees.back().phase == 0,
          "replant compacts cut tombstones, restarts sprout");
    ecology::undermine(p.world, trees, p.plants, bag, f.column, int(trees.back().y / TILE));
    check(cultivation::capture(trees).empty(), "planted support removal cannot resurrect on load");
    auto legacy = f.meta;
    legacy.garden.reset();
    check(parsePrototype(serializePrototype(p.world, f.player, f.bag, &legacy)).version == 9,
          "v9 remains writable/readable");
    std::cout << "PASS " << checks << " cultivation checks " << sizeof(void *) * 8
              << "-bit; original planting=" << count << " accepted=" << success
              << " growth=" << ticks << "; v10 exact timers/rollback/replant.\n";
  } catch (const std::exception &e) {
    std::cerr << "FAIL cultivation: " << e.what() << '\n';
    return 1;
  }
}

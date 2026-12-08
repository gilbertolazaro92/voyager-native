#include "../src/cave_relief.hpp"
#include "relief_fixture.hpp"
#include <iostream>
#include <zlib.h>
using namespace vy;
int checks = 0;
void check(bool b, const std::string &s) {
  ++checks;
  if (!b)
    throw std::runtime_error(s);
}
void near(double a, double b, const std::string &s) {
  check(std::isfinite(a) && std::abs(a - b) < 2e-7,
        s + " got=" + std::to_string(a) + " want=" + std::to_string(b));
}
std::string unzip(const char *path) {
  gzFile f = gzopen(path, "rb");
  check(f, path);
  std::string s;
  char b[32768];
  int n;
  while ((n = gzread(f, b, sizeof b)) > 0)
    s.append(b, n);
  check(n == 0 && gzclose(f) == Z_OK, "gzip complete");
  return s;
}
int main(int argc, char **argv) {
  try {
    if (argc == 3 && std::string(argv[1]) == "--fixture") {
      ReliefFixture f;
      savePrototype(argv[2], f.planet.world, f.player, f.bag, &f.meta);
      std::cout << "RELIEF_FIXTURE x=" << f.player.x << " y=" << f.player.y
                << " anchors=" << f.field.count << "\n";
      return 0;
    }
    std::istringstream in(unzip("reference/relief-1.6.7/trace.gz"));
    char tag;
    int worlds = 0, anchors = 0, queries = 0, parts = 0;
    while (in >> tag) {
      check(tag == 'W', "world tag");
      World w;
      int n;
      in >> w.seed >> w.cols >> w.rows >> n;
      w.tiles.resize(w.cols * w.rows);
      w.surface.resize(w.cols);
      for (auto &t : w.tiles) {
        int v;
        in >> v;
        t = v;
      }
      w.original = w.tiles;
      for (auto &v : w.surface)
        in >> v;
      std::vector<generation::Biome> biomes(w.cols);
      for (auto &b : biomes) {
        int v;
        in >> v;
        b = generation::Biome(v);
      }
      if (worlds < 28) {
        generation::Options o;
        o.seed = w.seed;
        o.width = w.cols;
        o.type = std::array<const char *, 7>{"normal",   "desert", "barren",  "garden",
                                             "scorched", "frozen", "regolith"}[worlds / 4];
        generation::Planet native(o);
        check(native.world.original == w.original && native.world.surface == w.surface &&
                  native.biomes == biomes,
              "independent native planet matches source");
      }
      relief::Field f;
      f.build(w, w.surface, biomes, true);
      check(f.count == size_t(n), "anchor count world=" + std::to_string(worlds));
      std::vector<relief::Anchor> qs;
      for (const auto &col : f.cols)
        for (const auto &q : col)
          qs.push_back(q);
      for (const auto &q : qs) {
        relief::Anchor expected;
        int pair;
        in >> expected.x >> expected.y >> expected.f >> expected.k >> expected.v >> expected.mat >>
            pair;
        check(q.x == expected.x && q.y == expected.y && q.f == expected.f && q.k == expected.k &&
                  q.v == expected.v && q.mat == expected.mat && q.pair == bool(pair),
              "exact original anchor");
        check(!w.at(q.x, q.y), "natural air only");
      }
      anchors += n;
      in >> tag >> n;
      check(tag == 'M', "mining tag");
      for (int i = 0; i < n; ++i) {
        int k;
        in >> k;
        w.tiles[k] = 0;
      }
      for (const auto &q : qs) {
        int a, b;
        in >> a >> b;
        check(relief::alive(w, q) == bool(a) && relief::alive(w, q, 1) == bool(b),
              "live supports and pair halves");
      }
      relief::Field rebuilt;
      rebuilt.build(w, w.surface, biomes, true);
      check(rebuilt.count == f.count, "mining cannot seed more relief");
      while (in >> tag && tag == 'Q') {
        relief::Eye eye;
        int lamp, n;
        double cx, cy, vw, vh;
        in >> lamp >> eye.x >> eye.y >> eye.dir >> cx >> cy >> vw >> vh >> n;
        eye.lamp = lamp;
        std::vector<relief::Part> emitted;
        int got = f.visible(w, eye, cx, cy, vw, vh, [&](const auto &p) { emitted.push_back(p); });
        check(got == n, "visibility count");
        for (int i = 0; i < n; ++i) {
          int slot;
          double x, y, alpha;
          in >> slot >> x >> y >> alpha;
          const auto &p = emitted.at(i);
          check(relief::atlasSlot(p.anchor, p.part) == slot, "original sprite part selection");
          near(p.x, x, "rounded screen x");
          near(p.y, y, "rounded screen y");
          near(p.alpha, alpha, "original lamp-dependent alpha");
        }
        parts += n;
        ++queries;
      }
      check(tag == 'E' && bool(in), "world end");
      ++worlds;
    }
    check(worlds == 34 && anchors == 3624 && queries == 1480 && parts == 11017,
          "complete independent corpus");
    // A player-cut shaft without natural air never receives decoration, even when rebuilt.
    World shaft;
    shaft.cols = 32;
    shaft.rows = 32;
    shaft.tiles.assign(1024, 3);
    shaft.surface.assign(32, 80);
    for (int y = 0; y < 5; ++y)
      for (int x = 0; x < 32; ++x)
        shaft.tiles[y * 32 + x] = 0;
    shaft.original = shaft.tiles;
    for (int y = 5; y < 30; ++y)
      shaft.tiles[y * 32 + 7] = 0;
    relief::Field f;
    std::vector<generation::Biome> biomes(32, generation::Template);
    f.build(shaft, shaft.surface, biomes, true);
    check(f.count == 0, "no decoration in newly dug shaft");
    f.build(shaft, shaft.surface, biomes, false);
    check(!f.enabled && f.cols.empty(), "historical absence has no allocated map");
    // Shared-corner occlusion, wrapped eye coordinates, strict142/211 range, no-through-wall
    // reveal.
    World air = shaft;
    air.tiles.assign(1024, 0);
    relief::Eye eye{8, 168, false, 1};
    check(!relief::sees(air, eye, 150, 168), "strict142 range");
    check(relief::sees(air, eye, 149.999, 168), "inside142 range");
    eye.lamp = true;
    check(!relief::sees(air, eye, 219, 168), "strict211 range");
    check(relief::sees(air, eye, air.width() + 20, 168), "wrapped eye sight");
    air.tiles[10 * 32 + 1] = 3;
    check(!relief::sees(air, eye, 40, 168), "solid wall occludes");
    // Source/save admission: new stamped map and deliberately disabled historical map both persist.
    CultivationFixture fixture;
    fixture.meta.trail = feedback::Record{};
    auto v11 = fixture.raw();
    check(parsePrototype(v11).version == 11 && !parsePrototype(v11).meta.relief,
          "v11 has no retroactive stamp");
    for (bool enabled : {false, true}) {
      fixture.meta.relief = enabled;
      auto raw = fixture.raw();
      auto rec = parsePrototype(raw);
      check(rec.version == 12 && rec.meta.relief.has_value() && *rec.meta.relief == enabled,
            "v12 exact stamp roundtrip");
      auto world = fixture.planet.world;
      Player player = fixture.player;
      int bag[5]{};
      SaveMeta meta;
      applyPrototype(rec, world, player, bag, &meta);
      check(meta.relief == fixture.meta.relief, "transactional application retains opt-out");
      auto bank = decodeBank(encodeBank({{raw, fixture.meta.timestamp, 0}}, true), true);
      check(bank[0].raw == raw, "bank byte-identical v12");
      bool rejected = false;
      try {
        applyPrototype(rec, world, player, bag);
      } catch (...) {
        rejected = true;
      }
      check(rejected, "v12 rejects unaware loader");
    }
    fixture.meta.relief = true;
    const auto raw = fixture.raw();
    auto resign = [](std::string t) {
      t.resize(t.rfind("CHECKSUM "));
      return t + "CHECKSUM " + std::to_string(saveChecksum(t)) + "\n";
    };
    for (const char *bad :
         {"RELIEF12 2 12345 256 234\n", "RELIEF12 1 12346 256 234\n", "RELIEF12 1 12345 257 234\n",
          "RELIEF12 1 12345 256 235\n", "RELIEF12 0 12345 256 234\n", "RELIEF12 -1 0 0 0\n",
          "RELIEF12 1 -1 256 234\n", "RELIEF12 1 4294967296 256 234\n", ""}) {
      auto bytes = raw;
      size_t at = bytes.find("RELIEF12 "), end = bytes.find('\n', at) + 1;
      bytes.replace(at, end - at, bad);
      bool rejected = false;
      try {
        parsePrototype(resign(bytes));
      } catch (...) {
        rejected = true;
      }
      check(rejected, "invalid/rebound/missing stamp rejected with valid checksum");
    }
    auto rec = parsePrototype(raw);
    rec.meta.trail.reset();
    bool reject = false;
    try {
      auto w = fixture.planet.world;
      Player p = fixture.player;
      int b[5]{};
      SaveMeta m;
      applyPrototype(rec, w, p, b, &m);
    } catch (...) {
      reject = true;
    }
    check(reject, "in-memory missing continuation rejected");
    fixture.meta.trail.reset();
    reject = false;
    try {
      fixture.raw();
    } catch (...) {
      reject = true;
    }
    check(reject, "writer refuses stamp without continuation");
    std::cout << "PASS relief CPU checks=" << checks << " worlds=" << worlds
              << " anchors=" << anchors << " queries=" << queries << " visible_parts=" << parts
              << " natural/mining/wrapped/visibility/v12/legacy/bank/corruption bits="
              << 8 * sizeof(void *) << "\n";
    return 0;
  } catch (const std::exception &e) {
    std::cerr << "FAIL relief: " << e.what() << " checks=" << checks << "\n";
    return 1;
  }
}

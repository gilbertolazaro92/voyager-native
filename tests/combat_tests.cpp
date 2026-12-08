#include "../src/combat.hpp"
#include "../src/probe_data.hpp"
#include "../src/tool_art.hpp"
#include <iostream>
#include <zlib.h>
using namespace vy;
static long checks = 0;
static double error = 0;
static void check(bool b, const std::string &s) {
  ++checks;
  if (!b)
    throw std::runtime_error(s);
}
static void near(double a, double b, const std::string &s) {
  if (std::isinf(a) && std::isinf(b))
    return;
  double d = std::abs(a - b);
  error = std::max(error, d);
  check(std::isfinite(d) && d < 2e-8,
        s + " got=" + std::to_string(a) + " expected=" + std::to_string(b));
}
static std::string unzip(const char *p) {
  gzFile f = gzopen(p, "rb");
  check(bool(f), p);
  std::string s;
  char b[16384];
  int n;
  while ((n = gzread(f, b, sizeof b)) > 0)
    s.append(b, n);
  check(n == 0, "gzip read");
  gzclose(f);
  return s;
}
static World fixture(int sc) {
  World w;
  w.seed = 12345 + sc;
  w.cols = 128;
  w.rows = 64;
  w.spawnX = 72;
  w.tiles.assign(128 * 64, 0);
  w.surface.assign(128, 704);
  for (int y = 0; y < 64; y++)
    for (int x = 0; x < 128; x++)
      w.tiles[y * 128 + x] = y >= 44 ? (y >= 64 ? 9 : 1) : (sc == 1 && x == 30 && y >= 36 ? 1 : 0);
  return w;
}
int main() {
  try {
    std::istringstream in(unzip("reference/combat-1.6.7/trace.txt.gz"));
    std::string line;
    combat::Unit u;
    combat::Field f;
    World w;
    Player e;
    recovery::Vital v;
    v.enabled = true;
    Inventory inv;
    int sc = 0, i = 0, rows = 0;
    combat::Shield sh;
    recovery::Vital sv;
    sv.enabled = true;
    sv.health = 100;
    while (std::getline(in, line)) {
      std::istringstream r(line);
      char tag;
      r >> tag;
      ++rows;
      auto val = [&]() {
        std::string t;
        r >> t;
        if (t == "inf")
          return combat::INF;
        if (t == "-inf")
          return -combat::INF;
        return std::stod(t);
      };
      auto n = [&](double a, const std::string &what) {
        near(a, val(), std::string(1, tag) + " row" + std::to_string(rows) + " " + what);
      };
      if (tag == 'U') {
        double dt = val();
        bool toggle = val(), interrupt = val(), held = val();
        if (toggle)
          u.toggle();
        if (interrupt)
          u.interrupt();
        if (!held)
          u.waitRelease = false;
        n(u.step(dt, held), "shot");
        n(u.fire, "mode");
        n(u.heat, "heat");
        n(u.lock, "lock");
        n(u.delay, "delay");
        n(u.flash, "flash");
        n(u.appearance(), "appearance");
        n(u.bars(), "bars");
        n(u.waitRelease, "release");
        u.validate();
      } else if (tag == 'F') {
        sc = int(val());
        w = fixture(sc);
        e = Player{};
        e.w = 16;
        e.h = 49.6;
        f = combat::Field{};
        f.enabled = true;
        combat::Post a;
        a.base = a.x = 520;
        a.y = 655;
        a.phase = 1.7;
        f.post = a;
        v = recovery::Vital{};
        v.enabled = true;
        inv = Inventory{};
        i = 0;
      } else if (tag == 'S') {
        double dt = val();
        e.x = val();
        e.y = val();
        bool free = val();
        v.grace = val();
        if (i % 113 == 0)
          v.health = 100;
        if (i % 7 == 0 && f.post->state != 2)
          f.add(w, f.post->x - 20, f.post->y, 308, 0);
        if (i == 1100)
          f.post->reset(w);
        f.step(w, e, v, inv, dt, free);
        auto &a = *f.post;
        for (double z : {a.base, a.phase, a.clock, a.u, a.x, a.y, a.hunt, a.blink, a.delay, a.wind,
                         a.aimX, a.aimY, double(a.hp), double(a.facing), double(a.state),
                         double(a.paid), v.health, f.shield.value, f.shield.delay})
          n(z, "post/vitals");
        n(f.bolts.size(), "bolts");
        for (auto &b : f.bolts)
          for (double z : {b.x, b.y, b.vx, b.vy, b.life, double(b.pulse)})
            n(z, "bolt");
        n(f.loot.size(), "loot");
        for (auto &q : f.loot) {
          std::string kind;
          r >> kind;
          check(kind == q.kind, "kind");
          for (double z : {double(q.n), q.x, q.y, q.vy})
            n(z, "loot");
        }
        for (auto kind : {"scrap", "iron", "copper"}) {
          int id = -1;
          for (int j = 0; j < int(std::size(items::catalog)); j++)
            if (std::string(kind) == items::catalog[j].id)
              id = j;
          n(inv.count(id), "inventory");
        }
        // every step must independently roundtrip full durable state. Bolts/sparks deliberately
        // transient like original.
        f.validate(w, true);
        std::ostringstream out;
        combat::write(out, f);
        std::istringstream saved(out.str());
        auto copy = combat::read(saved, w, true);
        std::ostringstream out2;
        combat::write(out2, copy);
        check(out.str() == out2.str(), "combat roundtrip");
        ++i;
      } else if (tag == 'H') {
        double dt = val();
        bool aboard = val();
        sv.grace = val();
        double hit = val(), fall = val();
        sh.service(dt);
        sh.hit(sv, hit, aboard);
        if (fall > 0 && !aboard && !sv.grace) {
          sv.health = std::max(0., sv.health - fall);
          sh.delay = std::max(4., sh.delay);
        }
        if (i % 137 == 0) {
        } // H counter below independent of encounter index
        static int hi = 0;
        if (hi % 137 == 0)
          sv.health = 100;
        ++hi;
        n(sv.health, "health");
        n(sh.value, "shield");
        n(sh.delay, "recharge");
        sh.validate();
      } else if (tag == 'G') {
        int sc = int(val());
        auto w = fixture(sc);
        double x = val(), y = val(), dx = val(), dy = val();
        static int gi = 0;
        n(combat::firstWall(w, x, y, dx, dy), "wall");
        n(combat::bodyHit(w, x, y, dx, dy, (gi * 31) % 2048, 660, 13, 8), "ellipse");
        gi++;
      } else if (tag == 'P') {
        int j = int(val());
        double ramp = val();
        generation::Options o;
        o.width = 128;
        generation::Planet p(o);
        p.world = fixture(j);
        p.world.seed = j * 1993;
        for (int k = 0; k < 128; k++)
          p.world.surface[k] = (44 + int(std::floor(2 * std::sin(k * .2)))) * 16;
        p.biomes.assign(128, generation::HotWaste);
        p.options.type = "scorched";
        auto a = combat::place(p, ramp);
        n(a ? a->base : -1, "base");
        n(a ? a->phase : 0, "phase");
        n(a ? a->y : 0, "height");
        combat::Field f;
        f.post = combat::Post{};
        f.post->x = 520;
        f.post->y = 655;
        f.drop(p.world, *f.post);
        int scrap = 0, heart = 0, iron = 0, copper = 0;
        for (auto &q : f.loot) {
          if (q.kind == "scrap")
            scrap = q.n;
          if (q.kind == "heart")
            heart = q.n;
          if (q.kind == "iron")
            iron = q.n;
          if (q.kind == "copper")
            copper = q.n;
        }
        n(scrap, "scrap");
        n(heart, "heart");
        n(iron, "iron");
        n(copper, "copper");
      } else if (tag == 'A') {
        double raw = val();
        int face = int(val());
        double x = val(), y = val();
        combat::Post a;
        a.x = val();
        a.y = val();
        double z = combat::assist(raw, face, x, y, a, fixture(0), true);
        n(z, "assist");
        n(combat::barrel(z), "barrel");
      } else
        throw std::runtime_error("Unknown trace");
      std::string extra;
      check(!(r >> extra), "trace fully consumed " + line.substr(0, 100));
    }
    auto probes = unzip("reference/combat-1.6.7/probes.rgba.gz");
    check(probes.size() == combat::probeRGBA.size(), "probe size");
    for (size_t i = 0; i < probes.size(); i++)
      check(uint8_t(probes[i]) == combat::probeRGBA[i], "probe RGBA");
    auto tools = unzip("reference/combat-1.6.7/tools.rgba.gz");
    size_t off = 0;
    long pixelDiff = 0;
    for (int band : {0, 5, 8})
      for (int d = -90; d <= 90; d += 2) {
        const auto &frame = tool::weapon(d * combat::PI / 180, band);
        for (size_t j = 0; j < frame.image.data.size(); j++) {
          int expected = uint8_t(tools.at(off++)), actual = frame.image.data[j];
          if (expected != actual)
            pixelDiff++;
        }
      }
    check(off == tools.size(), "weapon frame size");
    check(pixelDiff == 0, "weapon RGBA mismatches=" + std::to_string(pixelDiff));
    // Edge contracts not probabilistically guaranteed in the oracle.
    w = fixture(0);
    combat::Field b;
    b.enabled = true;
    b.post = combat::Post{};
    b.post->base = b.post->x = 520;
    b.post->y = 655;
    b.post->state = 2;
    b.post->hp = 0;
    b.post->paid = true;
    for (int i = 0; i < 20; i++)
      b.drop(w, *b.post);
    check(b.loot.empty(), "paid post never duplicates");
    b.unit.fire = true;
    b.unit.waitRelease = false;
    for (int i = 0; i < 8; i++) {
      check(b.unit.step(.18, true), "8 shots");
    }
    check(b.unit.lock == 2 && b.unit.heat == 8, "lock on8");
    check(!b.unit.step(.5, true), "blocked");
    b.unit.interrupt();
    check(!b.unit.step(2, true), "held after interruption");
    for (auto bad : {-1., double(NAN), double(INFINITY)}) {
      auto q = b;
      q.shield.value = bad;
      bool fail = false;
      try {
        q.validate(w, true);
      } catch (...) {
        fail = true;
      }
      check(fail, "reject bad shield");
    }
    check(combat::firstWall(w, 1, 600, 0, 0) == combat::INF, "stationary no wall");
    check(combat::bodyHit(w, 0, 600, 0, 0, 2047, 600, 13, 8) == 0, "cylindrical start inside");
    std::cout << "COMBAT_PASS checks=" << checks << " traceRows=" << rows
              << " maxError=" << std::setprecision(17) << error
              << " probeSprites=3 weaponFrames=273 RGBA_diff=" << pixelDiff << "\n";
  } catch (const std::exception &e) {
    std::cerr << "COMBAT_FAIL " << e.what() << "\n";
    return 1;
  }
}

#include "../src/patrol_art.hpp"
#include <iostream>
#include <zlib.h>
using namespace vy;
static long checks = 0;
static double error = 0;
static std::string where;
static void check(bool b, const std::string &s) {
  ++checks;
  if (!b)
    throw std::runtime_error(where + " " + s);
}
static void near(double a, double b, const std::string &s) {
  double d = std::abs(a - b);
  error = std::max(error, d);
  check(std::isfinite(d) && d < 2e-8,
        s + " got=" + std::to_string(a) + " expected=" + std::to_string(b));
}
static std::string unzip(const char *p) {
  gzFile f = gzopen(p, "rb");
  check(f, p);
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
  w.rows = 80;
  w.spawnX = 72;
  w.surface.assign(128, 704);
  w.tiles.assign(128 * 80, 0);
  for (int y = 0; y < 80; y++)
    for (int x = 0; x < 128; x++)
      w.tiles[y * 128 + x] = (sc % 2 && x == 36 && y >= 34 && y < 44)               ? 1
                             : (sc >= 4 && x >= 32 && x <= 34 && y >= 44 && y < 50) ? 0
                             : y >= 44 && !(y >= 52 && y < 59)                      ? 1
                                                                                    : 0;
  return w;
}
int main() {
  try {
    std::istringstream all(unzip("reference/patrol-1.6.7/trace.txt.gz"));
    std::string row;
    World w;
    Player e;
    recovery::Vital v;
    Inventory inv;
    combat::Field f;
    int sc = 0, step = 0, rows = 0;
    bool wheel = false, cave = false;
    while (std::getline(all, row)) {
      rows++;
      std::istringstream in(row);
      char tag;
      in >> tag;
      where = std::to_string(rows) + "/" + std::to_string(sc) + "/" + std::to_string(step);
      auto value = [&](double got, const char *name) {
        double expected;
        check(bool(in >> expected), std::string("missing ") + name);
        near(got, expected, name);
      };
      if (tag == 'R') {
        int scenario, has, danger, n;
        double ramp;
        in >> scenario >> ramp >> has >> danger >> n;
        auto p = fixture(scenario % 8);
        p.seed = scenario * 1993;
        std::optional<combat::Post> post;
        if (has) {
          post = combat::Post{};
          post->base = 1500;
        }
        auto roster = combat::createRoster(p, danger, ramp, post);
        check(int(roster.size()) == n, "roster count");
        for (auto &a : roster) {
          std::string id;
          int wh, ca;
          in >> id >> wh >> ca;
          check(a.id == id && a.wheel == bool(wh) && a.cave == bool(ca), "roster id/kind/zone");
          value(a.base, "base");
          value(a.floor, "floor");
          value(a.phase, "phase");
          value(a.x, "x");
          value(a.y, "y");
          value(a.y0, "y0");
          value(a.facing, "facing");
        }
      } else if (tag == 'A') {
        int i, face;
        double raw, x, y;
        in >> i >> raw >> face >> x >> y;
        auto world = fixture(i % 8);
        combat::Field aim;
        for (int j = 0; j < 5; j++) {
          combat::Robot a;
          in >> a.hp >> a.x >> a.y;
          aim.robots.push_back(a);
        }
        value(combat::aimTargets(raw, face, x, y, aim, world, {x - 240, y - 135, 480, 270}),
              "multi aim");
      } else if (tag == 'F') {
        in >> sc;
        w = fixture(sc);
        cave = sc % 4 >= 2;
        wheel = sc % 2 == 1;
        f = {};
        f.enabled = f.patrolEnabled = true;
        f.robots.emplace_back(combat::Site{520, cave ? 944. : 704., 1.7, cave}, "test", wheel);
        e = {};
        e.w = 16;
        e.h = 49.6;
        v = {};
        v.enabled = true;
        inv = Inventory();
        step = 0;
      } else if (tag == 'S') {
        double dt, grace;
        int free;
        combat::PatrolView view;
        in >> dt >> e.x >> e.y >> free >> grace >> view.x >> view.y;
        view.w = 480;
        view.h = 270;
        v.grace = grace;
        auto &a = f.robots[0];
        if (step % 113 == 0)
          v.health = 100;
        if (step % 140 == 17 && a.hp)
          f.add(w, a.x - 40, a.y, 308, 0);
        if (step == 500)
          a.hunt = 5;
        if (step == 800 && wheel) {
          a.x = 528;
          a.y = cave ? 910 : 680;
        }
        f.step(w, e, v, inv, dt, free, view, 1800);
        value(a.x, "x");
        value(a.y, "y");
        value(a.clock, "clock");
        value(a.delay, "delay");
        value(a.wind, "wind");
        value(a.blink, "blink");
        value(a.hunt, "hunt");
        value(a.aimX, "aimX");
        value(a.aimY, "aimY");
        value(a.spin, "spin");
        value(a.beam, "beam");
        value(a.ux, "ux");
        value(a.uy, "uy");
        value(a.line, "line");
        value(a.hp, "hp");
        value(a.facing, "facing");
        value(a.state, "state");
        value(v.health, "health");
        value(f.shield.value, "shield");
        value(f.shield.delay, "shieldDelay");
        int n;
        in >> n;
        check(int(f.bolts.size()) == n, "bolts count");
        for (auto &b : f.bolts) {
          value(b.x, "bx");
          value(b.y, "by");
          value(b.vx, "bvx");
          value(b.vy, "bvy");
          value(b.life, "blife");
          value(b.pulse, "pulse");
        }
        in >> n;
        check(int(f.loot.size()) == n, "loot count");
        for (auto &q : f.loot) {
          std::string kind;
          in >> kind;
          check(q.kind == kind, "loot kind");
          value(q.n, "loot n");
          value(q.x, "lx");
          value(q.y, "ly");
          value(q.vy, "lvy");
        }
        for (auto id : {"scrap", "iron", "copper"}) {
          int index = -1;
          for (int i = 0; i < int(std::size(items::catalog)); i++)
            if (std::string(items::catalog[i].id) == id)
              index = i;
          value(inv.count(index), "inventory");
        }
        step++;
      } else
        check(false, "unknown row");
      std::string extra;
      check(!(in >> extra), "unexpected columns");
    }
    auto pixels = unzip("reference/patrol-1.6.7/wheels.rgba.gz");
    check(pixels.size() == 360 * 64 * 64 * 4, "wheel dimensions");
    long diff = 0;
    for (int i = 0; i < 360; i++) {
      where = "wheel/" + std::to_string(i);
      combat::Robot a;
      a.facing = i % 2 ? 1 : -1;
      a.spin = i * .137;
      a.state = i % 3 ? 0 : 1;
      a.blink = i % 5 == 0 ? .4 : 0;
      a.hp = 3 * (i % 11);
      double ang = i * .273;
      auto canvas = combat::wheelImage(a, std::cos(ang), std::sin(ang));
      for (int j = 0; j < 64 * 64 * 4; j++)
        if (canvas.r.data[j] != static_cast<unsigned char>(pixels[i * 64 * 64 * 4 + j]))
          diff++;
    }
    check(diff == 0, "wheel RGBA differences=" + std::to_string(diff));
    // Exact patrol serialization with warning/hunt/dead/loot; reject invalid identity/timers.
    where = "persistence";
    w = fixture(0);
    f = {};
    f.enabled = f.patrolEnabled = true;
    f.robots.emplace_back(combat::Site{520, 704, 1.7, false}, "D/surface/0");
    auto &a = f.robots[0];
    for (int i = 0; i < 10; i++)
      a.hit();
    f.drop(w, a, a.id);
    f.validate(w, true);
    std::ostringstream out;
    combat::write(out, f);
    combat::writePatrol(out, f);
    std::istringstream input(out.str());
    auto loaded = combat::read(input, w, true);
    combat::readPatrol(input, loaded, w, true);
    std::ostringstream out2;
    combat::write(out2, loaded);
    combat::writePatrol(out2, loaded);
    check(out.str() == out2.str(), "exact durable record");
    size_t n = f.loot.size();
    f.drop(w, a, a.id);
    check(f.loot.size() == n, "no second payment");
    auto bad = f;
    bad.robots[0].delay = 2;
    bool rejected = false;
    try {
      bad.validate(w, true);
    } catch (...) {
      rejected = true;
    }
    check(rejected, "reject timers");
    std::cout << "PATROL_PASS checks=" << checks << " rows=" << rows
              << " encounterSteps=12800 rosterWorlds=40 wheelFrames=360 aimCases=2400 maxError="
              << std::setprecision(17) << error << " RGBA_diff=" << diff << "\n";
    return 0;
  } catch (const std::exception &e) {
    std::cerr << "PATROL_FAIL " << e.what() << "\n";
    return 1;
  }
}

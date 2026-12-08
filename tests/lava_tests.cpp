#include "../src/lava_art.hpp"
#include "../src/state.hpp"
#include <iostream>
#include <zlib.h>
using namespace vy;
int checks = 0;
void check(bool b, const char *s) {
  ++checks;
  if (!b)
    throw std::runtime_error(s);
}
std::string unzip(const char *p) {
  gzFile f = gzopen(p, "rb");
  check(bool(f), p);
  std::string s;
  char b[32768];
  int n;
  while ((n = gzread(f, b, sizeof b)) > 0)
    s.append(b, n);
  check(n == 0, "gzip");
  gzclose(f);
  return s;
}
World fixture() {
  World w;
  w.seed = 12345;
  w.cols = w.rows = 64;
  w.surface.assign(64, 704);
  w.tiles.assign(4096, 0);
  for (int y = 44; y < 64; ++y)
    for (int x = 0; x < 64; ++x)
      w.tiles[y * 64 + x] = y == 63 ? 9 : 1;
  w.original = w.tiles;
  return w;
}
water::Flow state(std::istream &i, const World &w, bool hot) {
  water::Flow f(w);
  f.lava = hot;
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
  check(bool(i), "state stream");
  return f;
}
void same(const water::Flow &a, const water::Flow &b) {
  check(a.phase == b.phase, "original phase");
  check(a.cells == b.cells, "original volume cells");
  check(a.rows == b.rows, "original row counts");
  check(a.active.order == b.active.order, "original insertion queue");
}
void liquids(World &, water::Flow &water, water::Flow &hot) {
  hot.lava = true;
  for (int y = 40; y < 44; ++y)
    for (int x = 0; x < 64; ++x) {
      auto *f = x < 24 ? &water : x >= 32 ? &hot : nullptr;
      if (f)
        f->put(y * 64 + x, y == 40 ? 7 : 16);
    }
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
int main() {
  try {
    std::istringstream in(unzip("reference/lava-1.6.7/flow.txt.gz"));
    int total = 0;
    for (int sc = 0; sc < 10; ++sc) {
      std::string tag;
      int n;
      in >> tag >> n;
      check(tag == "F" && n == sc, "flow scenario");
      auto w = fixture();
      auto a = state(in, w, false), b = state(in, w, true);
      int ma = a.mass(), mb = b.mass();
      for (int j = 0; j < 600; ++j) {
        int k, visits;
        in >> k >> visits;
        if (k >= 0) {
          w.tiles[k] = 0;
          water::openedLiquids(w, a, b, k);
        }
        int visited = water::stepLiquids(w, a, b);
        check(visited == visits && visited <= 48, "shared global48 and original visits");
        same(a, state(in, w, false));
        same(b, state(in, w, true));
        water::validateLiquids(w, a, b);
        check(a.mass() == ma && b.mass() == mb, "independent masses conserved");
        check(!a.other && !b.other, "no borrowed peer survives step");
        if (j == 243) {
          std::ostringstream out;
          water::write(out, b);
          std::istringstream record(out.str());
          auto copy = water::read(record, w, true);
          same(copy, b);
          auto ca = a, cb = copy, aa = a, bb = b;
          check(water::stepLiquids(w, ca, cb) == water::stepLiquids(w, aa, bb),
                "saved next budget");
          same(cb, bb);
          same(ca, aa);
        }
        ++total;
      }
    }
    std::ifstream pools("reference/lava-1.6.7/pools.txt");
    int worlds = 0, wet = 0;
    while (true) {
      uint32_t seed;
      int width, base, shore;
      double ship, foot;
      if (!(pools >> seed >> width >> base >> shore >> ship >> foot))
        break;
      generation::Options o;
      o.type = "scorched";
      o.seed = seed;
      o.width = width;
      o.baseWidth = base;
      generation::Planet p(o);
      std::vector<std::pair<double, double>> zones{{p.world.spawnX, 14}, {ship, 14}};
      auto f = water::pools(p, zones, ship, foot, shore, false, std::nullopt, true);
      same(f, state(pools, p.world, true));
      ++worlds;
      wet += !f.cells.empty();
    }
    auto w = fixture();
    water::Flow a(w), b(w);
    liquids(w, a, b);
    recovery::Vital vital;
    vital.enabled = true;
    lava::Contact contact;
    Player p;
    std::istringstream ci(unzip("reference/lava-1.6.7/contact.txt.gz"));
    int contacts = 0;
    while (true) {
      int ground, aboard, reset, hot, deep, entry, inside;
      double grace, dt, water, hotFill, depth, fill, health;
      if (!(ci >> p.x >> p.y >> ground >> aboard >> grace >> dt >> reset >> water >> hotFill >>
            depth >> hot >> fill >> deep >> entry >> inside >> health))
        break;
      p.onGround = ground;
      vital.grace = grace;
      if (reset)
        vital.health = 100;
      auto m = water::sampleLiquids(w, a, b, p, aboard);
      check(std::abs(m.water - water) < 1e-12 && std::abs(m.lava - hotFill) < 1e-12 &&
                std::abs(m.fill - fill) < 1e-12 && m.depth == depth && m.hot == bool(hot) &&
                m.deep == bool(deep),
            "original medium/contact");
      check(contact.step(vital, m, dt, aboard) == bool(entry) && contact.in == bool(inside) &&
                std::abs(vital.health - health) < 1e-10,
            "original thermal health+entry+grace");
      ++contacts;
    }
    std::istringstream mi(unzip("reference/lava-1.6.7/motion.txt.gz"));
    double maxError = 0;
    for (int sc = 0; sc < 6; ++sc) {
      std::string t;
      int n;
      mi >> t >> n;
      check(t == "M" && n == sc, "motion header");
      Player q;
      initial(mi, q);
      double fallStart = q.y;
      for (int j = 0; j < 500; ++j) {
        double dt, drive, thrust, axis;
        bool jump;
        mi >> dt >> drive >> jump >> thrust >> axis;
        auto m = water::sampleLiquids(w, a, b, q);
        q.step(w, dt, drive, jump, thrust, std::nullopt, m, axis, fallStart);
        int index = 0;
        for (double v : motion(q)) {
          double expected;
          mi >> expected;
          maxError = std::max(maxError, std::abs(v - expected));
          if (std::abs(v - expected) >= 1e-8)
            std::cerr << "sc=" << sc << " step=" << j << " key=" << index
                      << " got=" << std::setprecision(17) << v << " expected=" << expected << "\n";
          check(std::abs(v - expected) < 1e-8, "original viscous movement");
          ++index;
        }
      }
    }
    auto image = lava::atlas();
    auto raw = unzip("reference/lava-1.6.7/atlas.rgba.gz");
    check(raw.size() == image.data.size() &&
              std::equal(image.data.begin(), image.data.end(),
                         reinterpret_cast<const uint8_t *>(raw.data())),
          "original atlas pixels");
    std::ifstream ai("reference/lava-1.6.7/art.txt");
    int arts = 0;
    while (true) {
      std::string t;
      double cx, time;
      int n;
      if (!(ai >> t >> cx >> time >> n))
        break;
      std::vector<int> got;
      lava::draw(b, cx, 600, 480, 270, time,
                 [&](int sx, int sy, int sw, int sh, int x, int y, int dw, int dh) {
                   for (int v : {sx, sy, sw, sh, x, y, dw, dh})
                     got.push_back(v);
                 });
      check(got.size() == size_t(n * 8), "original lava draw count");
      for (int v : got) {
        double expected;
        ai >> expected;
        check(v == expected, "original lava source/dest clipping");
      }
      ++arts;
    }
    std::ifstream anchors("reference/lava-1.6.7/anchors.txt");
    recovery::Context c{w, a, w.surface, 400, 704, 49.6, &b};
    int anchorCount = 0;
    while (true) {
      double x, y, depth;
      int safe, found;
      if (!(anchors >> x >> y >> depth >> safe >> found))
        break;
      check(c.safe({x, y}) == bool(safe), "original no-lava safe anchor");
      auto spot = c.anchor({x, y}, depth);
      check(bool(spot) == bool(found), "original thermal anchor search");
      if (found) {
        double ax, ay;
        anchors >> ax >> ay;
        check(spot->x == ax && spot->y == ay, "original thermal anchor location");
      }
      ++anchorCount;
    }
    std::cout << "LAVA PASS checks=" << checks << " flow=" << total << " worlds=" << worlds
              << " wet=" << wet << " contact=" << contacts << " motion=3000 maxError=" << maxError
              << " atlasPixels=18432 art=" << arts << " anchors=" << anchorCount << '\n';
  } catch (const std::exception &e) {
    std::cerr << "LAVA FAIL checks=" << checks << " " << e.what() << '\n';
    return 1;
  }
}

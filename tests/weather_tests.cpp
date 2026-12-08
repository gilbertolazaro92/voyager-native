#include "../src/exposure.hpp"
#include "../src/slots_ui.hpp"
#include "../src/weather.hpp"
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
        s + " native=" + std::to_string(a) + " expected=" + std::to_string(b));
}
std::string unzip(const char *p) {
  auto f = gzopen(p, "rb");
  check(bool(f), "oracle open");
  std::string s;
  char b[32768];
  int n;
  while ((n = gzread(f, b, sizeof b)) > 0)
    s.append(b, n);
  check(n == 0 && gzclose(f) == Z_OK, "gzip");
  return s;
}
int main() {
  try {
    World w;
    weather::Field f;
    int episodes = 0, steps = 0, snapshots = 0, primitives = 0;
    std::istringstream data(unzip("reference/weather-1.6.7/trace.gz"));
    char tag;
    while (data >> tag) {
      if (tag == 'E') {
        uint32_t seed;
        int cols;
        double width, height;
        data >> seed >> cols >> width >> height;
        w.seed = seed;
        w.cols = cols;
        w.rows = 80;
        w.surface.resize(cols);
        w.tiles.assign(cols * 80, 3);
        for (int i = 0; i < cols; i++)
          w.surface[i] = (10 + i % 7) * 16;
        f.reset(w, width, height);
        ++episodes;
        continue;
      }
      check(tag == 'S', "trace tag");
      double dt, x, y, t, rw, rh, clock, next, intensity, wind;
      int a, b, limit, active, kind, pn, rn;
      uint32_t rng;
      data >> dt >> x >> y >> a >> b >> t >> limit >> rw >> rh >> clock >> next >> active >>
          intensity >> wind >> kind >> rng >> pn >> rn;
      if (rw)
        f.resize(rw, rh);
      f.step(w, dt, x, y, {a, b, t}, limit);
      near(f.t, clock, "weather clock");
      near(f.next, next, "storm/calm duration");
      near(f.intensity, intensity, "intensity easing");
      near(f.wind, wind, "wind");
      check(f.active == bool(active) && int(f.kind) == kind && f.count == limit &&
                f.random.a == rng,
            "forecast/type/budget/independent RNG " + std::to_string(steps));
      if (pn) {
        check(pn == 160, "fixed pool");
        ++snapshots;
        for (int i = 0; i < pn; ++i) {
          double px, py, vx, vy;
          int live, size, height, glow;
          data >> px >> py >> vx >> vy >> live >> size >> height >> glow;
          const auto &p = f.particles[i];
          near(p.x, px, "particle x");
          near(p.y, py, "particle y");
          near(p.vx, vx, "particle vx");
          near(p.vy, vy, "particle vy");
          check(p.live == bool(live) && p.size == size && p.height == height &&
                    p.glow == bool(glow),
                "particle discrete state");
        }
      }
      if (pn) {
        struct Rect {
          double x, y, w, h;
          RGB c;
          double alpha;
        };
        std::vector<Rect> got;
        f.draw(w, {a, b, t}, x, y,
               [&](double x, double y, double w, double h, RGB c, double alpha) {
                 got.push_back({x, y, w, h, c, alpha});
               });
        check(int(got.size()) == rn, "original draw count");
        for (int i = 0; i < rn; i++) {
          double px, py, pw, ph, alpha;
          int r, g, b;
          data >> px >> py >> pw >> ph >> r >> g >> b >> alpha;
          const auto &q = got.at(i);
          near(q.x, px, "draw x");
          near(q.y, py, "draw y");
          near(q.w, pw, "draw width");
          near(q.h, ph, "draw height");
          near(q.alpha, alpha, "draw alpha");
          check(q.c.r == r && q.c.g == g && q.c.b == b, "mixed climate color");
          ++primitives;
        }
      }
      check(bool(data), "trace parsed");
      ++steps;
    }
    check(episodes == 12 && steps == 10800, "forecast coverage");
    std::istringstream roofs(unzip("reference/weather-1.6.7/roofs.gz"));
    int roofCount = 0;
    std::string line;
    w.cols = 32;
    w.rows = 80;
    w.surface.resize(32);
    w.tiles.resize(32 * 80);
    while (std::getline(roofs, line)) {
      std::istringstream in(line);
      Player p;
      ship::Access access;
      int aboard, roof;
      std::string exposure;
      in >> p.x >> p.y >> p.w >> p.h >> access.phase >> aboard >> roof >> exposure;
      int rows[32], solid[32];
      for (auto &v : rows)
        in >> v;
      for (auto &v : solid)
        in >> v;
      std::fill(w.tiles.begin(), w.tiles.end(), 0);
      for (int i = 0; i < 32; i++) {
        w.surface[i] = rows[i] * 16;
        w.tiles[rows[i] * 32 + i] = solid[i] ? 3 : 0;
      }
      check(environment::hasRoof(w, p) == bool(roof), "original roof spans/seam/head tolerance");
      check(std::string(environment::key(environment::exposure(w, p, access))) == exposure,
            "original access exposure priority");
      ++roofCount;
    }
    check(roofCount == 12000, "roof cases");
    {
      World cave;
      cave.cols = 16;
      cave.rows = 32;
      cave.surface.assign(16, 160);
      cave.tiles.assign(16 * 32, 0);
      for (int x = 0; x < 16; ++x) {
        cave.tiles[10 * 16 + x] = 3;
        cave.tiles[20 * 16 + x] = 3;
      }
      cave.original = cave.tiles;
      Player eva;
      eva.x = 0;
      eva.w = 16;
      eva.y = 192 + eva.h;
      check(environment::hasRoof(cave, eva), "full-width roof across wrapped seam");
      check(cave.mine(15, 10) != 0 && !environment::hasRoof(cave, eva),
            "mining one side of roof updates exposure immediately");
      eva.x = 8;
      eva.w = 8;
      eva.y = 176 + eva.h - .0209;
      check(environment::hasRoof(cave, eva), "original .021 head tolerance inside");
      eva.y = 176 + eva.h - .0211;
      check(!environment::hasRoof(cave, eva), "head tolerance outside");
    }
    std::istringstream badges(unzip("reference/weather-1.6.7/badges.gz"));
    int badgeCount = 0;
    std::string key;
    while (badges >> key) {
      int es, width, n;
      badges >> es >> width >> n;
      auto cover = key == "covered"  ? environment::Covered
                   : key == "sealed" ? environment::Sealed
                                     : environment::Exposed;
      startup::Canvas native(width, 13), original(width, 13);
      environment::badge(
          cover, es, 0, 0, [&](int x, int y, int w, int h, RGB c) { native.rect(x, y, w, h, c); },
          [&](const char *s, int x, int y, RGB c) {
            char hex[8];
            snprintf(hex, sizeof hex, "#%02x%02x%02x", c.r, c.g, c.b);
            startup::uiText(native, s, x, y, hex);
          });
      for (int i = 0; i < n; i++) {
        int x, y, w, h, r, g, b;
        badges >> x >> y >> w >> h >> r >> g >> b;
        original.rect(x, y, w, h, RGB{uint8_t(r), uint8_t(g), uint8_t(b)});
      }
      check(environment::badgeWidth(cover, es) == width && native.r.data == original.r.data,
            "original bilingual badge RGBA");
      ++badgeCount;
    }
    check(badgeCount == 6, "badge coverage");
    std::cout << "PASS " << checks << " weather/exposure checks " << sizeof(void *) * 8
              << "-bit; original steps=" << steps << " snapshots=" << snapshots
              << " pool160 draw_rects=" << primitives << " roofs=" << roofCount
              << " badgesRGBA=" << badgeCount << "; no damage model.\n";
  } catch (const std::exception &e) {
    std::cerr << "FAIL weather: " << e.what() << '\n';
    return 1;
  }
}

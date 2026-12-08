#include "../src/scorch_art.hpp"
#include <iomanip>
#include <iostream>
#include <zlib.h>
using namespace vy;
size_t checks = 0;
double maxError = 0;
void check(bool ok, const char *why) {
  ++checks;
  if (!ok)
    throw std::runtime_error(why);
}
void near(double got, double expected, const char *why) {
  maxError = std::max(maxError, std::abs(got - expected));
  if (std::abs(got - expected) > 1e-9)
    std::cerr << why << " got=" << std::setprecision(17) << got << " expected=" << expected << '\n';
  check(std::abs(got - expected) < 1e-9, why);
}
std::string unzip(const char *p) {
  gzFile f = gzopen(p, "rb");
  check(bool(f), "gzip exists");
  std::string s;
  char b[32768];
  int n;
  while ((n = gzread(f, b, sizeof b)) > 0)
    s.append(b, n);
  check(n == 0, "gzip read");
  gzclose(f);
  return s;
}
struct Scene {
  World w;
  water::Flow water, lava;
  explicit Scene(int sc) {
    w.seed = 12345;
    w.cols = w.rows = 64;
    w.tiles.assign(4096, 0);
    w.surface.assign(64, 704);
    for (int y = 44; y < 64; ++y)
      for (int x = 0; x < 64; ++x)
        w.tiles[y * 64 + x] = y == 63 ? 9 : 1;
    water = water::Flow(w);
    lava = water::Flow(w);
    lava.lava = true;
    for (int y = 39; y < 44; ++y)
      for (int x = 0; x < 64; ++x) {
        auto *f = x < 20 ? &water : x >= 28 ? &lava : nullptr;
        if (f)
          f->put(y * 64 + x, y == 39 ? 1 + (x + sc) % 16 : 16);
      }
    if (sc == 2 || sc == 3)
      for (int x = 32; x < 43; ++x)
        w.tiles[37 * 64 + x] = 1;
    if (sc == 3)
      for (int y = 34; y < 44; ++y) {
        lava.put(y * 64 + 45, 16);
        water.put(y * 64 + 44, 16);
      }
  }
};
struct Draw {
  char kind;
  std::vector<double> v;
  std::string c;
};
int main() {
  try {
    std::istringstream input(unzip("reference/scorch-1.6.7/trace.txt.gz"));
    int steps = 0, operations = 0, rootCount = 0;
    for (int sc = 0; sc < 4; ++sc) {
      std::string tag;
      int n;
      input >> tag >> n;
      check(tag == "F" && n == sc, "original scenario");
      Scene scene(sc);
      Player a;
      scorch::Marks m;
      for (int i = 0; i < 1800; ++i) {
        bool in, aboard, hasPose;
        double dt, scale;
        eva::Pose o;
        input >> a.x >> a.y >> in >> aboard >> dt >> hasPose >> o.time >> o.phase >> o.walk >>
            o.air >> o.fly >> o.crouch >> o.rise >> o.direction >> scale >> o.tool >> o.swim >>
            o.stroke;
        auto rig = eva::plates(o, scale);
        for (auto q : rig)
          for (double v : {q.x, q.y, q.rx, q.ry}) {
            double e;
            input >> e;
            near(v, e, "original14plate rig");
          }
        scorch::step(m, scene.lava, a, dt, hasPose ? &rig : nullptr, aboard);
        for (double v : m.p) {
          double e;
          input >> e;
          near(v, e, "original scorch timers");
        }
        auto roots = scorch::roots(scene.w, scene.water, scene.lava, a, rig, in, aboard);
        int nr;
        input >> nr;
        check(roots.size() == size_t(nr), "original root count");
        for (auto p : roots)
          for (auto v : p) {
            double e;
            input >> e;
            near(v, e, "original surface root coordinates");
          }
        rootCount += nr;
        std::vector<Draw> draws;
        auto rect = [&](int x, int y, int w, int h, const char *c, double alpha) {
          draws.push_back({'R', {double(x), double(y), double(w), double(h), alpha}, c});
        };
        if (m.any())
          scorch::platesArt(
              o, rig, m, 64, 84, scale,
              [&](int sx, int sy, int sw, int sh, int dx, int dy, int dw, int dh, double alpha) {
                draws.push_back({'I',
                                 {double(sx), double(sy), double(sw), double(sh), double(dx),
                                  double(dy), double(dw), double(dh), alpha},
                                 ""});
              },
              rect);
        scorch::View view{scene.w, scene.water, scene.lava, a, in, aboard};
        scorch::flames(view, o, rig, 64, 84, scale, rect);
        int nd;
        input >> nd;
        check(draws.size() == size_t(nd), "original paint operation count");
        for (auto d : draws) {
          char kind;
          input >> kind;
          check(kind == d.kind, "original paint kind");
          for (size_t k = 0; k < d.v.size(); ++k) {
            if (kind == 'R' && k == 4) {
              std::string color;
              input >> color;
              check(color == d.c, "original paint color");
            }
            double e;
            input >> e;
            near(d.v[k], e, "original paint geometry/alpha");
          }
          ++operations;
        }
        check(bool(input), "original trace not truncated");
        // Sprite alpha stays immutable: soot and hot seams never become a framebuffer stain.
        if (i % 29 == 0) {
          auto image = eva::scaled(o, scale), before = image;
          scorch::paint(image, o, m, 42 * scale, 73 * scale, scale);
          for (size_t j = 3; j < image.data.size(); j += 4)
            check(image.data[j] == before.data[j], "source-atop immutable silhouette alpha");
        }
        if (i % 71 == 0) {
          std::ostringstream out;
          out << std::setprecision(17);
          scorch::write(out, m);
          std::istringstream record(out.str());
          check(scorch::read(record) == m, "exact memory write/read");
        }
        ++steps;
      }
    }
    auto raw = unzip("reference/scorch-1.6.7/soot.rgba.gz");
    check(raw.size() == scorch::soot.size() &&
              std::equal(scorch::soot.begin(), scorch::soot.end(),
                         reinterpret_cast<const unsigned char *>(raw.data())),
          "original stamp RGBA");
    for (auto bad : {-1., 2.40000001, double(INFINITY), std::numeric_limits<double>::quiet_NaN()}) {
      scorch::Marks m;
      m.p[3] = bad;
      bool fail = false;
      try {
        m.validate();
      } catch (...) {
        fail = true;
      }
      check(fail, "invalid visual memory rejected");
    }
    Scene q(0);
    Player a;
    a.x = 600;
    a.y = 704;
    scorch::Marks m;
    m.p.fill(2.4);
    auto saved = m;
    for (int i = 0; i < 288; ++i)
      scorch::step(m, q.lava, a, 1. / 120, nullptr);
    check(!m.any(), "full cooldown leaves no marks");
    m = saved;
    scorch::step(m, q.lava, a, 0, nullptr, true);
    check(!m.any(), "aboard clears without extra heat");
    std::cout << "SCORCH_PASS checks=" << checks << " steps=" << steps << " rootCount=" << rootCount
              << " paintOps=" << operations << " maxError=" << std::setprecision(17) << maxError
              << " sootPixels=1444\n";
    return 0;
  } catch (const std::exception &e) {
    std::cerr << "SCORCH_FAIL checks=" << checks << " " << e.what() << '\n';
    return 1;
  }
}

#include "../src/ship_access.hpp"
#include "../src/ship_art.hpp"
#include <iomanip>
#include <iostream>
#include <set>
#include <sstream>
using namespace vy;
uint64_t checks = 0;
void check(bool b, const std::string &s) {
  ++checks;
  if (!b)
    throw std::runtime_error(s);
}
void close(double a, double b, const std::string &s) {
  check(std::isfinite(a) && std::isfinite(b) &&
            std::abs(a - b) <= 1e-9 * std::max({1., std::abs(a), std::abs(b)}),
        s + " got=" + std::to_string(a) + " want=" + std::to_string(b));
}
std::string unzip(const char *file) {
  gzFile f = gzopen(file, "rb");
  check(bool(f), "open gzip");
  std::string out;
  char b[32768];
  int n;
  while ((n = gzread(f, b, sizeof b)) > 0)
    out.append(b, n);
  check(n == 0 && gzclose(f) == Z_OK, "gzip end");
  return out;
}
World dryTerrain(int kind, int cols, int rows) {
  World w;
  w.seed = 12345;
  w.cols = cols;
  w.rows = rows;
  w.surface.resize(cols);
  w.tiles.resize(cols * rows);
  for (int x = 0; x < cols; x++) {
    int h = kind == 1   ? 45 - (x % 32 >= 16 ? 1 : 0)
            : kind == 2 ? 45 - (x % 32 >= 16 ? 8 : 0)
            : kind == 3 ? 45 + (x % 32 >= 16 ? 8 : 0)
            : kind == 4 ? 45 + x / 4 % 6
                        : 45;
    w.surface[x] = h * 16;
    for (int y = h; y < rows; y++)
      w.tiles[y * cols + x] = y == rows - 1 ? 9 : 1;
  }
  return w;
}
int main() {
  try {
    std::istringstream in(unzip("reference/ship-access-1.6.7/motion.gz"));
    std::string line;
    World w;
    ship::Passenger p;
    ship::Access s;
    int cases = 0, steps = 0, frame = 0;
    double dt = 0;
    std::set<std::string> phases;
    while (std::getline(in, line)) {
      std::istringstream row(line);
      if (line.rfind("CASE ", 0) == 0) {
        std::string tag;
        int cols, rows, kind;
        double x, px, py, fuel;
        row >> tag >> cols >> rows >> kind >> x >> dt >> px >> py >> fuel;
        check(bool(row), "case header");
        w = dryTerrain(kind, cols, rows);
        s = ship::Access{};
        s.x = x;
        s.y = ship::floor(w, x);
        s.fuel = 17;
        p = ship::Passenger{};
        p.putOnSurface(w, px);
        close(p.y, py, "initial y");
        p.fuel = fuel;
        cases++;
        frame = 0;
        continue;
      }
      int cmd, ret;
      row >> cmd >> ret;
      bool got = cmd == 1   ? s.context(w, p)
                 : cmd == 2 ? s.board(w, p)
                 : cmd == 3 ? s.cancel()
                 : cmd == 4 ? s.exit()
                            : false;
      std::string where = "case " + std::to_string(cases) + " frame " + std::to_string(frame) + " ";
      check(got == bool(ret), where + "command");
      s.step(w, p, dt);
      double want;
      int field = 0;
      for (double value :
           {s.x, s.y, s.clock, s.elapsed, s.fuel, s.ramp, s.hatch, s.pilot, s.stuck, s.lastDelta}) {
        row >> want;
        close(value, want, where + "ship" + std::to_string(field++));
      }
      std::string phase;
      row >> phase;
      check(phase == s.phase, where + "phase " + s.phase + " != " + phase);
      phases.insert(phase);
      for (bool value : {s.free(), s.seated(), s.visibleEVA(), s.aboard()}) {
        row >> want;
        check(value == bool(want), where + "permission");
      }
      field = 0;
      for (double value : {p.x,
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
                           double(p.onGround),
                           p.evaScale,
                           p.fallStartY}) {
        row >> want;
        close(value, want, where + "passenger" + std::to_string(field++));
      }
      check(bool(row), where + "row");
      steps++;
      frame++;
    }
    check(cases == 96 && steps == 92160, "corpus size");
    check(phases.size() == 7, "seven exercised phases");
    auto input = std::ifstream("reference/ship-access-1.6.7/ramp.txt");
    auto rgba = gzopen("reference/ship-access-1.6.7/ramp-rgba.gz", "rb");
    check(bool(rgba), "ramp corpus");
    uint64_t diff[2] = {}, pixels[2] = {};
    int alphaMax = 0, compositeMax = 0;
    while (std::getline(input, line)) {
      std::istringstream row(line);
      double r;
      int has;
      ship::Deck d;
      row >> r >> has;
      for (auto &a : d)
        row >> a[0] >> a[1];
      check(bool(row), "art row");
      for (int sc = 0; sc < 2; sc++) {
        ship::Ink ink(256, 256, 140, 120, sc ? .8 : 1);
        ship::articulatedRamp(ink, r, has ? &d : nullptr);
        auto &native = ink.canvas.r.data;
        std::vector<uint8_t> want(native.size());
        check(gzread(rgba, want.data(), want.size()) == int(want.size()), "RGBA row");
        for (size_t j = 0; j < want.size(); j++)
          diff[sc] += want[j] != native[j];
        pixels[sc] += want.size() / 4;
        if (sc)
          for (size_t j = 0; j < want.size(); j += 4) {
            int da = native[j + 3], sa = want[j + 3];
            alphaMax = std::max(alphaMax, std::abs(da - sa));
            for (int bg : {0, 32, 255})
              for (int k = 0; k < 3; k++) {
                int a = jr((native[j + k] * da + bg * (255 - da)) / 255.),
                    b = jr((want[j + k] * sa + bg * (255 - sa)) / 255.);
                compositeMax = std::max(compositeMax, std::abs(a - b));
              }
          }
      }
    }
    check(gzclose(rgba) == Z_OK, "close ramp");
    std::cout << "access cases=" << cases << " steps=" << steps << " RGBA_diff=" << diff[0] << ","
              << diff[1] << " pixels=" << pixels[0] << "," << pixels[1]
              << " mini_alpha=" << alphaMax << " mini_composite=" << compositeMax << "\n";
    check(diff[0] == 0, "scale1 exact ramp");
    check(alphaMax <= 6 && compositeMax <= 5, "mini ramp tolerance");
    for (double bad : {0., -1., double(INFINITY), double(NAN), 1.1}) {
      bool rejected = false;
      try {
        s.step(w, p, bad);
      } catch (...) {
        rejected = true;
      }
      check(rejected, "invalid dt rejected");
    }
    s.phase = "flight";
    bool rejected = false;
    try {
      s.step(w, p, .01);
    } catch (...) {
      rejected = true;
    }
    check(rejected, "flight outside dry model");
    s.phase = "landed";
    check(s.exit() && s.phase == "opening", "landed exit");
    std::cout << "ship-access PASS checks=" << checks << "\n";
  } catch (const std::exception &e) {
    std::cerr << "ship-access FAIL " << e.what() << "\n";
    return 1;
  }
}

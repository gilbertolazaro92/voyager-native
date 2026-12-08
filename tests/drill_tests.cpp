#include "../src/drill.hpp"
#include "../src/tool_art.hpp"
#include <iostream>
#include <sstream>
#include <zlib.h>
using namespace vy;
int checks = 0;
void check(bool ok, const std::string &s) {
  ++checks;
  if (!ok)
    throw std::runtime_error(s);
}
std::string unzip(const char *file) {
  auto f = gzopen(file, "rb");
  check(bool(f), file);
  std::string s;
  char b[32768];
  int n;
  while ((n = gzread(f, b, sizeof b)) > 0)
    s.append(b, n);
  check(n == 0 && gzclose(f) == Z_OK, "gzip");
  return s;
}
World world(int mode) {
  World w;
  w.cols = 32;
  w.surface.resize(32);
  w.rows = 64;
  w.tiles.resize(32 * 64);
  for (int y = 0; y < 64; ++y)
    for (int x = 0; x < 32; ++x) {
      int v = mode == 0   ? (x * 17 + y * 23) % 19
              : mode == 1 ? (y >= 40 ? 1 + (x + y) % 15 : 0)
                          : (y == 39 && x % 8 < 5 ? 3
                             : y >= 44            ? 2
                                                  : 0);
      w.tiles[y * 32 + x] = y == 63 ? 9 : v;
    }
  w.original = w.tiles;
  return w;
}
void target(std::istream &in, const std::optional<drill::Target> &t, const std::string &label,
            bool last = false) {
  int x, y, tile;
  in >> x >> y >> tile;
  check(bool(in), "oracle parse");
  check(t ? x == t->x && y == t->y && (last || tile == t->tile) : x == -999,
        label + " expected " + std::to_string(x) + "," + std::to_string(y) + " got " +
            (t ? std::to_string(t->x) + "," + std::to_string(t->y) : "none"));
}
int main() {
  try {
    std::ifstream art("reference/drill-1.6.7/art.txt");
    auto bytes = unzip("reference/drill-1.6.7/rgba.gz");
    double g, time, tx, ty;
    int deg, phase, n = 0;
    while (art >> g >> time >> deg >> phase >> tx >> ty) {
      auto &f = tool::get(g, time);
      check(f.degrees == deg && f.phase == phase, "tool key");
      check(std::abs(tx - f.tip[0]) < 1e-12 && std::abs(ty - f.tip[1]) < 1e-12, "tool tip");
      for (size_t i = 0; i < f.image.data.size(); ++i)
        check(f.image.data[i] == uint8_t(bytes.at(n * 54 * 52 * 4 + i)),
              "tool RGBA pose " + std::to_string(n) + " byte " + std::to_string(i));
      ++n;
    }
    check(n == 72 && bytes.size() == size_t(n * 54 * 52 * 4), "art corpus");
    std::istringstream choice(unzip("reference/drill-1.6.7/choices.gz"));
    int mode, face, lx, ly, limit, range, choices = 0;
    double px, py, ax, ay;
    while (choice >> mode >> px >> py >> ax >> ay >> face >> lx >> ly >> limit >> range) {
      auto w = world(mode);
      auto avail = [&](int x, int y, int) { return limit != 0 || (x + y) % 3 != 0; };
      check(inMiningRange(w, px, py, lx, ly) == bool(range), "range");
      target(choice, drill::pick(w, px, py, face), "pick " + std::to_string(choices));
      target(choice, drill::point(w, ax, ay), "point");
      target(choice, drill::next(w, px, py, ax, ay, {lx, ly, 0}, avail), "next");
      target(choice, drill::snap(w, px, py, ax, ay, avail), "snap");
      ++choices;
    }
    check(choices == 30000, "choice corpus");
    std::istringstream trace(unzip("reference/drill-1.6.7/trace.gz"));
    int index, held, pointer, available, expectedFace, stopped, oldmode = -1, steps = 0, mined = 0;
    double dt, drive, progress, swing;
    drill::Run run;
    Player p;
    World w;
    while (trace >> mode >> index >> dt >> px >> py >> held >> pointer >> ax >> ay >> drive >>
           available >> expectedFace >> stopped >> progress >> swing) {
      if (oldmode != mode) {
        w = world(mode % 3);
        run.reset();
        p.facing = mode % 2 ? -1 : 1;
        oldmode = mode;
      }
      p.x = px;
      p.y = py;
      auto done = run.step(w, p, dt, held, pointer, ax, ay, drive,
                           [&](int, int, int) { return bool(available); });
      run.finish(dt);
      std::string label = "trace " + std::to_string(mode) + ":" + std::to_string(index);
      check(p.facing == expectedFace, label + " face");
      check(run.stopped == bool(stopped), label + " stopped");
      check(std::abs(run.progress - progress) < 1e-12, label + " progress");
      check(std::abs(run.swing - swing) < 1e-12, label + " swing");
      target(trace, run.target, label + " lock");
      target(trace, run.last, label + " last", true);
      target(trace, run.ray, label + " ray");
      int firing;
      trace >> firing;
      check(run.firing == bool(firing), label + " firing");
      target(trace, done, label + " mined");
      if (done) {
        check(w.mine(done->x, done->y) == done->tile, "mine exact");
        mined++;
      }
      steps++;
    }
    check(steps == 8640 && mined == 48, "trace corpus");
    // Explicit state reset boundary: a held mining action is never silently restored after
    // load/menu.
    run.stopped = true;
    run.swing = 1;
    run.progress = .7;
    run.reset();
    check(!run.target && !run.last && !run.ray && !run.stopped && run.swing == 0 &&
              run.progress == 0,
          "reset");
    std::cout << "PASS " << checks << " drill checks " << sizeof(void *) * 8
              << "-bit; 72 RGBA frames exact; 30000 selections; 8640 original updateTool ticks, 48 "
                 "extractions. Tile-only; not full inventory/SUA.\n";
  } catch (const std::exception &e) {
    std::cerr << "FAIL drill: " << e.what() << '\n';
    return 1;
  }
}

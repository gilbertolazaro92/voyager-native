#include "../src/drill.hpp"
#include "../src/pc_controls.hpp"
#include <iostream>
#include <sstream>
#include <zlib.h>
using namespace vy;
uint64_t checks = 0;
void check(bool b, const std::string &s) {
  ++checks;
  if (!b)
    throw std::runtime_error(s);
}
void near(double a, double b, const char *s) {
  check(std::isfinite(a) && std::abs(a - b) < 2e-9, s);
}
std::string unzip(const char *p) {
  auto f = gzopen(p, "rb");
  check(bool(f), p);
  std::string out;
  char b[32768];
  int n;
  while ((n = gzread(f, b, sizeof b)) > 0)
    out.append(b, n);
  check(n == 0, "gzip complete");
  gzclose(f);
  return out;
}
int main() {
  try {
    pc::Controls c;
    std::istringstream in(unzip("reference/pc-controls-1.6.7/trace.gz"));
    int i, steps = 0;
    while (in >> i) {
      double dt;
      pc::Snapshot p;
      uint32_t bits;
      int barrier, mode, up, down, left, right, facing;
      double move, thrust, x, y, jet;
      int nav, m, lost, edge, cursor;
      in >> dt >> p.device >> bits;
      for (double &a : p.axes)
        in >> a;
      in >> barrier >> mode >> up >> down >> left >> right >> facing >> move >> thrust >> nav >>
          m >> lost >> edge >> cursor >> x >> y >> jet;
      check(bool(in), "oracle record complete");
      for (int b = 0; b < 17; ++b)
        p.buttons[b] = bits & (1 << b);
      if (p.device < 0) {
        p.buttons.fill(false);
        p.axes.fill(0);
      }
      if (mode)
        c.activity(mode == 1 ? pc::Mode::Keys : pc::Mode::Mouse);
      if (barrier) {
        c.raw = p;
        c.requireRelease();
      }
      c.begin(p, dt);
      auto actualThrust = c.thrust(dt, up, down);
      c.aim(dt, facing);
      near(c.moveX(right - left), move, "moveX original");
      near(actualThrust, thrust, "fractional analog jet original");
      check(c.nav == nav, "repeat original .38/.15");
      check(int(c.mode) == m, "activity, not connection, selects mode");
      check(c.lost == bool(lost), "loss of active pad");
      int actual = 0;
      for (int b = 0; b < 17; ++b)
        if (c.edges[b])
          actual |= 1 << b;
      check(actual == edge, "original edge mask");
      check(c.cursor == bool(cursor), "original aim ownership");
      if (c.cursor) {
        if (std::abs(c.cursorX - x) > 2e-9)
          std::cerr << "step=" << i << " native=" << c.cursorX << " js=" << x
                    << " device=" << p.device << "\n";
        near(c.cursorX, x, "original cursorX");
        near(c.cursorY, y, "original cursorY");
      }
      near(c.jetHeld, jet, "original jet wait");
      ++steps;
    }
    check(steps == 12000, "trace count");
    // Invalid raw axes are sanitized before they reach physics/cursor, not cast to integers.
    pc::Snapshot p;
    p.device = 77;
    p.axes = {NAN, INFINITY, -INFINITY, 2};
    c.begin(p, .01);
    for (double a : c.sample.axes)
      check(std::isfinite(a) && a >= -1 && a <= 1, "finite bounded axes");
    // Hold exactly 500ms: no fuel charge until subsequent part of step.
    c = pc::Controls{};
    p = {};
    p.device = 1;
    p.axes[1] = -.8;
    for (int k = 0; k < 30; ++k) {
      c.begin(p, 1. / 60);
      near(c.thrust(1. / 60, false, false), 0, "500ms no early jet");
    }
    c.begin(p, .02);
    near(c.thrust(.02, false, false), .8, "armed analog jet");
    p.axes[1] = -.18;
    c.begin(p, .02);
    near(c.thrust(.02, false, false), 0, "jet release hysteresis");
    p.axes[1] = -.28;
    c.begin(p, .1);
    near(c.thrust(.1, false, false), 0, "jet arm strictly above .28");
    p.buttons[12] = true;
    c.begin(p, .01);
    near(c.thrust(.01, false, false), 1, "Dpad up explicit immediate jet");
    p.buttons[13] = true;
    c.begin(p, .01);
    near(c.thrust(.01, false, false), 0, "up down cancellation");
    // A transition blocks only inputs actually held; a fresh different button remains usable.
    c = pc::Controls{};
    p = {};
    p.device = 1;
    p.buttons[0] = true;
    p.axes[0] = .8;
    c.begin(p, .02);
    c.requireRelease();
    p.buttons[2] = true;
    c.begin(p, .02);
    check(!c.sample.buttons[0] && c.edges[2] && c.sample.axes[0] == 0, "per-control release fence");
    p.buttons[0] = false;
    p.axes[0] = .18;
    c.begin(p, .02);
    p.buttons[0] = true;
    p.axes[0] = .7;
    c.begin(p, .02);
    check(c.edges[0] && c.moveX() == .7, "rearm after real release/neutral");
    // Assisted aim snaps only from air, remains range/capacity constrained, and is opt-in.
    World w;
    w.cols = w.rows = 32;
    w.tiles.assign(1024, 0);
    w.tiles[11 * 32 + 11] = 1;
    Player player;
    player.x = 10.5 * 16;
    player.y = 10.5 * 16;
    drill::Run mouse, pad;
    auto available = [](int, int, int) { return true; };
    mouse.step(w, player, .01, true, true, 10.8 * 16, 10.8 * 16, 0, available);
    pad.step(w, player, .01, true, true, 10.8 * 16, 10.8 * 16, 0, available, true);
    check(!mouse.ray && pad.ray && pad.ray->x == 11 && pad.ray->y == 11,
          "snap opt-in from empty point");
    pad.reset();
    pad.step(
        w, player, .01, true, true, 10.8 * 16, 10.8 * 16, 0, [](int, int, int) { return false; },
        true);
    check(!pad.ray, "snap requires inventory capacity");
    std::cout << "PASS PC controls CPU checks=" << checks << " steps=" << steps
              << " pointerBits=" << sizeof(void *) * 8
              << " original_sampler/move/jet/menu/cursor/edges\n";
  } catch (const std::exception &e) {
    std::cerr << "FAIL PC controls CPU checks=" << checks << ": " << e.what() << '\n';
    return 1;
  }
}

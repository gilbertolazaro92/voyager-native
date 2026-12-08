#pragma once
// PC input subset of standard_pad.js / controls.js. No touch input or game rules.
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
namespace vy::pc {
struct Snapshot {
  int64_t device = -1;
  std::array<bool, 17> buttons{}; // W3C standard positions, NOT SDL enum ordinals.
  std::array<double, 4> axes{};
};
enum class Mode { Keys, Mouse, Pad };
inline int menuAxis(const Snapshot &p) {
  if (p.device < 0)
    return 0;
  double x = p.axes[0] + p.buttons[15] - p.buttons[14],
         y = p.axes[1] + p.buttons[13] - p.buttons[12];
  return std::max(std::abs(x), std::abs(y)) < .55 ? 0
         : std::abs(x) > std::abs(y)              ? (x < 0 ? -1 : 1)
                                                  : (y < 0 ? -2 : 2);
}
struct Controls {
  Snapshot raw, sample;
  std::array<bool, 17> previous{}, blocked{}, edges{}, released{};
  std::array<bool, 4> blockedAxes{};
  std::array<double, 4> previousAxes{};
  Mode mode = Mode::Keys;
  bool ever = false, lost = false;
  int menuDir = 0, nav = 0;
  double repeat = 0, jetHeld = 0;
  int64_t jetSource = -1;
  bool cursor = false;
  double cursorX = 0, cursorY = 5;
  void resetJet() {
    jetHeld = 0;
    jetSource = -1;
  }
  void requireRelease() {
    if (raw.device >= 0) {
      for (int i = 0; i < 17; ++i)
        if (raw.buttons[i])
          blocked[i] = true;
      for (int i = 0; i < 4; ++i)
        if (std::abs(raw.axes[i]) > .18)
          blockedAxes[i] = true;
    }
    sample.buttons.fill(false);
    sample.axes.fill(0);
    edges.fill(false);
    released.fill(false);
    previous.fill(false);
    menuDir = nav = 0;
    repeat = 0;
    resetJet();
    cursor = false;
  }
  void activity(Mode m) {
    mode = m;
  }
  void begin(Snapshot p, double dt) {
    raw = p;
    edges.fill(false);
    released.fill(false);
    lost = sample.device >= 0 && p.device < 0 && mode == Mode::Pad;
    if (p.device < 0) {
      sample = p;
      blocked.fill(false);
      blockedAxes.fill(false);
      previousAxes.fill(0);
      previous.fill(false);
      if (mode == Mode::Pad)
        mode = Mode::Keys;
      resetJet();
      cursor = false;
    } else {
      for (double &v : p.axes)
        v = std::isfinite(v) ? std::clamp(v, -1., 1.) : 0;
      if (p.device != sample.device) {
        blocked.fill(false);
        blockedAxes.fill(false);
        if (ever)
          blocked = p.buttons;
        previousAxes.fill(0);
        previous.fill(false);
        ever = true;
        resetJet();
      }
      for (int i = 0; i < 4; ++i)
        if (blockedAxes[i]) {
          if (std::abs(p.axes[i]) <= .18)
            blockedAxes[i] = false;
          else
            p.axes[i] = 0;
        }
      for (int i = 0; i < 17; ++i)
        if (blocked[i]) {
          if (!p.buttons[i])
            blocked[i] = false;
          else
            p.buttons[i] = false;
        }
      bool active = false;
      for (int i = 0; i < 17; ++i) {
        edges[i] = p.buttons[i] && !previous[i];
        released[i] = !p.buttons[i] && previous[i];
        active = active || edges[i];
      }
      for (int i = 0; i < 4; ++i)
        active =
            active || (std::abs(p.axes[i]) > .23 && std::abs(p.axes[i] - previousAxes[i]) > .045);
      if (active)
        mode = Mode::Pad;
      sample = p;
      previous = p.buttons;
      previousAxes = p.axes;
    }
    int dir = menuAxis(sample);
    nav = 0;
    if (dir != menuDir) {
      nav = dir;
      repeat = .38;
    } else if (dir && (repeat -= dt) <= 0) {
      nav = dir;
      repeat = .15;
    }
    menuDir = dir;
  }
  double moveX(double keyboard = 0) const {
    double x = keyboard;
    if (sample.device >= 0) {
      if (std::abs(sample.axes[0]) > .28)
        x += sample.axes[0];
      x += sample.buttons[15] - sample.buttons[14];
    }
    return std::clamp(x, -1., 1.);
  }
  double thrust(double dt, bool upKey, bool downKey) {
    bool up = upKey || sample.buttons[12], down = downKey || sample.buttons[13];
    if (up || down) {
      resetJet();
      return up && !down ? 1 : 0;
    }
    double amount = -sample.axes[1];
    if (sample.device != jetSource)
      resetJet();
    if (sample.device < 0 || amount <= (jetHeld >= .5 ? .18 : .28)) {
      resetJet();
      return 0;
    }
    jetSource = sample.device;
    double left = .5 - jetHeld;
    jetHeld = left <= dt + 1e-8 ? .5 : jetHeld + dt;
    return dt > left + 1e-8 ? amount * (1 - left / dt) : 0;
  }
  void aim(double dt, int facing) {
    if (mode != Mode::Pad) {
      cursor = false;
      return;
    }
    if (!cursor) {
      cursor = true;
      cursorX = facing * 17;
      cursorY = 5;
    }
    double x = sample.axes[2], y = sample.axes[3], n = std::hypot(x, y);
    if (n > .22) {
      double speed = 76 * dt * (std::min(1., n) - .22) / (.78 * n);
      cursorX = std::clamp(cursorX + x * speed, -62., 62.);
      cursorY = std::clamp(cursorY + y * speed, -80., 57.);
    }
  }
};
} // namespace vy::pc

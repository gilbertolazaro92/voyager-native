#pragma once
// PC mouse subset of the original pack_pointer.js. Gestures never own/debit inventory.
#include <cmath>
#include <cstdint>
#include <optional>
#include <string>
#include <vector>
namespace vy::pack {
struct Point {
  double x = 0, y = 0;
};
struct Target {
  int key = 0;
  double x = 0, y = 0, w = 0, h = 0;
};
struct Layout {
  std::string stamp;
  std::vector<Target> targets;
};
struct Event {
  int key = 0;
  std::optional<int> from;
  std::string stamp;
  Point at;
};
struct Hold {
  int64_t id = 0;
  int key = 0;
  std::optional<int> over;
  std::string stamp;
  Point start, p;
  bool drag = false, moved = false;
};
inline bool slot(int key) {
  return key >= 100 && key < 132;
}
struct Pointer {
  std::optional<Hold> hold;
  void reset() {
    hold.reset();
  }
  static std::optional<int> hit(Point p, const Layout *ui) {
    if (!ui || !std::isfinite(p.x) || !std::isfinite(p.y))
      return {};
    for (const auto &r : ui->targets)
      if (p.x >= r.x && p.y >= r.y && p.x < r.x + r.w && p.y < r.y + r.h)
        return r.key;
    return {};
  }
  void down(int64_t id, Point p, const Layout *ui, int button = 0) {
    if (!ui || button != 0)
      return;
    if (hold) {
      reset();
      return;
    }
    auto key = hit(p, ui);
    if (!key)
      return;
    hold = Hold{id, *key, key, ui->stamp, p, p, false, false};
  }
  void move(int64_t id, Point p, const Layout *ui) {
    if (!hold || hold->id != id)
      return;
    auto &h = *hold;
    h.p = p;
    h.moved = true;
    h.over = hit(p, ui);
    h.drag = h.drag || std::hypot(p.x - h.start.x, p.y - h.start.y) > 4;
  }
  std::optional<Event> up(int64_t id, Point p, const Layout *ui) {
    if (!hold || hold->id != id)
      return {};
    move(id, p, ui);
    auto h = *hold;
    hold.reset();
    if (!ui || ui->stamp != h.stamp || !h.over)
      return {};
    if (h.key == *h.over && !h.drag)
      return Event{h.key, {}, h.stamp, h.start};
    if (h.key != *h.over && slot(h.key) && slot(*h.over))
      return Event{*h.over, h.key, h.stamp, h.start};
    return {};
  }
};
} // namespace vy::pack

#pragma once
#include <algorithm>
#include <cmath>
namespace vy {
// Only the world is zoomed. UI/picker hitboxes stay at 480x270.
struct WorldView {
  double zoom = 1;
  explicit WorldView(int percent = 100) : zoom(std::max(75, std::min(180, percent)) / 100.) {}
  double width() const {
    return 480. / zoom;
  }
  double height() const {
    return 270. / zoom;
  }
  double followY() const {
    return 182. / zoom;
  }
  double worldX(double screenX) const {
    return screenX / zoom;
  }
  double worldY(double screenY) const {
    return screenY / zoom;
  }
};
} // namespace vy

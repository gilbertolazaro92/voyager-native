#pragma once
#include "core.hpp"
#include "ship_access.hpp"
#include "strata.hpp"
namespace vy::environment {
enum Cover { Exposed, Covered, Sealed };
inline const char *key(Cover c) {
  return c == Covered ? "covered" : c == Sealed ? "sealed" : "exposed";
}
inline bool hasRoof(const World &w, const Player &p) {
  int left = int(std::floor((p.x - p.w / 2 + 1e-6) / TILE)),
      right = int(std::floor((p.x + p.w / 2 - 1e-6) / TILE));
  double head = p.y - p.h;
  for (int x = left; x <= right; ++x) {
    int col = wrapi(x, w.cols), row = int(w.surface[col] / TILE);
    if ((row + 1) * TILE <= head + .021 && w.at(col, row))
      continue;
    auto lid=w.iceCaps.find(col);if(lid!=w.iceCaps.end()&&lid->second.second<=head+.021)continue;
    return false;
  }
  return true;
}
inline Cover exposure(const World &w, const Player &p, const ship::Access &s) {
  if (s.phase == "closing" || s.phase == "opening")
    return Covered;
  if (s.aboard())
    return Sealed;
  return hasRoof(w, p) ? Covered : Exposed;
}
inline const char *label(Cover c, bool es) {
  return c == Covered  ? (es ? "A cubierto" : "Sheltered")
         : c == Sealed ? (es ? "Sellado" : "Sealed")
                       : (es ? "Expuesto" : "Exposed");
}
inline int badgeWidth(Cover c, bool es) {
  return 18 + 6 * int(std::strlen(label(c, es)));
}
// Original environment_ink.js orthogonal badge, shape and text; native HUD chooses
// an unoccupied fixed 480x270 UI position, never world-zoom or window coordinates.
template <class Rect, class Text> void badge(Cover c, bool es, int x, int y, Rect rect, Text text) {
  constexpr const char *rows[3][7] = {
      {"  +    ", "  +  + ", "+    + ", "+ +    ", "     + ", "       ", "+++++++"},
      {"+++++++", "+++++++", "+      ", "+      ", "+  ++  ", "+  ++  ", "+++++++"},
      {" +++++ ", "++   ++", "+     +", "+  +  +", "+     +", "++   ++", " +++++ "}};
  constexpr RGB colors[] = {{239, 196, 141}, {157, 219, 210}, {177, 217, 159}};
  int w = badgeWidth(c, es);
  RGB ink = colors[c];
  rect(x + 1, y, w - 2, 13, RGB{23, 41, 49});
  rect(x, y + 1, 1, 11, RGB{23, 41, 49});
  rect(x + w - 1, y + 1, 1, 11, RGB{23, 41, 49});
  rect(x + 1, y + 1, w - 2, 1, RGB{87, 110, 114});
  rect(x + 13, y + 3, 1, 7, RGB{67, 91, 97});
  for (int j = 0; j < 7; ++j)
    for (int i = 0; i < 7; ++i)
      if (rows[c][j][i] == '+')
        rect(x + 3 + i, y + 3 + j, 1, 1, ink);
  text(label(c, es), x + 16, y + 3, ink);
}
} // namespace vy::environment

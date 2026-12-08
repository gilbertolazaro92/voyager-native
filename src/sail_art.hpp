#pragma once
#include "prairie_art.hpp"
#include "sail.hpp"
namespace vy::sail {
template <class Emit> void velaria(const Bird &b, double x, double y, Emit emit) {
  double fold = b.fold, a = std::sin(b.clock * 2.3 + b.phase);
  bool perched = b.mode == "posada";
  double breath = perched ? jr(std::sin(b.clock * 1.8 + b.phase) * .42) : 0;
  prairie::Pen<Emit> pen{emit, x, y + breath, 1, b.dir};
  constexpr const char *teal = "#345860", *wing = "#b9c3a3", *milk = "#eee1b9", *blue = "#547578";
  auto poly = [&](std::initializer_list<prairie::Point> pts, const char *c) { pen.poly(pts, c); };
  auto line = [&](double x, double y, double u, double v, const char *c) {
    pen.line(x, y, u, v, c);
  };
  auto dot = [&](double x, double y, double w, double h, const char *c) { pen.dot(x, y, w, h, c); };
  auto fan = [&](std::initializer_list<prairie::Point> open,
                 std::initializer_list<prairie::Point> shut, const char *c) {
    if (open.size() != shut.size() || open.size() > 32)
      throw std::runtime_error("Invalid velaria fan");
    std::array<prairie::Point, 32> pts{};
    auto q = shut.begin();
    size_t i = 0;
    for (auto p : open) {
      pts[i++] = {p[0] + ((*q)[0] - p[0]) * fold, p[1] + ((*q)[1] - p[1]) * fold};
      ++q;
    }
    pen.polygon(pts.data(), i, c);
  };
  const auto &C = prairie::C;
  poly({{-2, -8},
        {-9, -9},
        {-19, -13 + fold * 4},
        {-17, -10 + fold * 3},
        {-9, -6},
        {-19, -2 - fold},
        {-17, -1 - fold},
        {-8, -4},
        {-2, -5}},
       teal);
  line(-16, -10 + fold * 2, -9, -8, wing);
  line(-15, -3 - fold, -8, -5, milk);
  fan({{0, -7},
       {1, -12},
       {2, -16},
       {8, -20 + a * 3},
       {11, -21 + a * 3},
       {9, -15},
       {6, -10},
       {3, -6}},
      {{0, -7}, {2, -9}, {1, -10}, {-4, -9}, {-10, -6}, {-9, -5}, {-3, -5}, {1, -6}}, teal);
  fan({{2, -9}, {3, -14}, {9, -19 + a * 3}, {7, -14}, {4, -10}},
      {{1, -7}, {1, -9}, {-7, -7}, {-4, -6}, {1, -7}}, wing);
  poly({{-9, -7},
        {-3, -9},
        {3, -10},
        {6, -12},
        {8, -14},
        {11, -14},
        {13, -12},
        {13, -10},
        {17, -9},
        {14, -8},
        {11, -8},
        {8, -7},
        {5, -5},
        {1, -4},
        {-4, -5}},
       C.ink);
  poly({{-7, -7},
        {0, -8},
        {5, -10},
        {8, -13},
        {11, -13},
        {12, -11},
        {11, -9},
        {7, -8},
        {4, -6},
        {1, -5}},
       milk);
  line(6, -9, 11, -11, blue);
  dot(10, -12, 1, 1, C.eye);
  dot(14, -10, 2, 1, teal);
  fan({{5, -8},
       {2, -12},
       {-3, -17},
       {-13, -25 - a * 3},
       {-15, -26 - a * 3},
       {-14, -19 - a * 2},
       {-10, -13},
       {-6, -8},
       {-2, -5}},
      {{6, -8}, {4, -10}, {0, -10}, {-7, -7}, {-14, -4}, {-11, -3}, {-6, -4}, {-2, -5}, {3, -6}},
      teal);
  fan({{3, -8}, {0, -12}, {-5, -17}, {-13, -24 - a * 3}, {-12, -19 - a}, {-8, -13}, {-4, -8}},
      {{4, -8}, {2, -9}, {-2, -9}, {-11, -5}, {-7, -5}, {-3, -6}, {1, -7}}, milk);
  fan({{0, -11}, {-9, -20 - a * 2}, {-7, -15}, {-2, -10}}, {{1, -8}, {-8, -6}, {-4, -7}, {0, -7}},
      wing);
  if (fold > .4 || perched) {
    line(1, -5, 0, -1, C.leg);
    line(5, -5, 4, -1, C.leg);
    line(-1, -1, 2, -1, C.ink);
    line(4, -1, 6, -1, C.ink);
  }
}
template <class Emit>
int draw(const Flock &life, const World &w, double cx, double cy, double width, double height,
         Emit emit) {
  int n = 0;
  for (const auto &g : life.pairs)
    for (const auto &b : g.birds) {
      double x = jr(wrapDelta(cx, b.x, w.width())), y = jr(b.y - cy);
      if (x >= -36 && x < width + 36 && y >= -20 && y < height + 48) {
        velaria(b, x, y, emit);
        ++n;
      }
    }
  return n;
}
} // namespace vy::sail

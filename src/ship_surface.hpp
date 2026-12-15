#pragma once
#include "world_generation.hpp"
#include "flora_columns.hpp"
#include <array>
#include <optional>
#include <set>
namespace vy::ship {
using Point = std::array<double, 2>;
using Deck = std::array<Point, 13>;
inline double smooth(double x) {
  x = clamp(x, 0., 1.);
  return x * x * (3 - 2 * x);
}
inline double mix(double a, double b, double t) {
  return a + (b - a) * t;
}
struct Ruin {
  double x = 0;
  bool lab = false;
};
struct Beacon {
  double x = 0, lead = 0;
};
struct Reservations {
  std::optional<double> habitation;
  std::optional<Beacon> beacon;
  std::vector<Ruin> ruins;
};
inline bool blocked(const World &w, double x, double radius, const Reservations &r) {
  if (r.beacon) {
    auto &q = *r.beacon;
    double center = q.x + q.lead * TILE / 2;
    if (std::abs(wrapDelta(center, x, w.width())) <= std::abs(q.lead) * TILE / 2 + TILE + radius)
      return true;
  }
  if (r.habitation && std::abs(wrapDelta(*r.habitation, x, w.width())) < radius)
    return true;
  for (auto &q : r.ruins)
    if (std::abs(wrapDelta(q.x, x, w.width())) < (q.lab ? radius : 116))
      return true;
  return false;
}
inline double skid(const World &w, double x, int side) {
  double pos = side < 0 ? -48 : 84;
  return w.span(x + (pos - 9) * MODEL_SCALE, x + (pos + 10) * MODEL_SCALE);
}
inline double floor(const World &w, double x) {
  return std::min({skid(w, x, -1), skid(w, x, 1),
                   w.span(x - 111 * MODEL_SCALE, x + 110 * MODEL_SCALE) + 11 * MODEL_SCALE});
}
inline double foot(const World &w, double x) {
  return wrap(x - 96 * MODEL_SCALE, w.width());
}
inline double footY(const World &w, double x) {
  double f = foot(w, x);
  return w.span(f - 8, f + 8);
}
inline Deck deck(const World &w, double x, double y) {
  Deck pts;
  double fY = footY(w, x);
  for (int i = 0; i <= 12; i++) {
    double f = i / 12., lx = mix(-38, -96, f), wx = x + lx * MODEL_SCALE,
           ceiling = w.span(wx - 8, wx + 8);
    pts[i] = {lx, i == 0 ? -24
                  : i == 12
                      ? (fY - y) / MODEL_SCALE
                      : std::min(mix(-24, (fY - y) / MODEL_SCALE, f), (ceiling - y) / MODEL_SCALE)};
  }
  return pts;
}
// Original Ship.berth. Reservations are supported by policy, but native structures are not yet
// spawned.
inline double berth(const World &w, const std::vector<generation::Tree> &trees, double near,
                    const Reservations &r = {}) {
  double best = near, cost = INFINITY;
  FloraColumns216 treeCols(trees.empty()?0:w.cols,trees,FloraColumns216::Rule::Berth);
  auto occupied=[&](int column){
    if(treeCols.ready())return treeCols.contains(column);
    for(const auto&t:trees)
      if(!t.cut&&int(std::floor(t.x/16.))==column)return true;
    return false;
  };
  for (int i = -80; i <= 80; i++) {
    double x = near + i * 16.;
    if (blocked(w, x, 170, r))
      continue;
    double lo = INFINITY, hi = -INFINITY;
    int obstacles = 0;
    for (int j = -7; j <= 6; j++) {
      double wx = x + j * 16., y = w.surfaceAt(wx);
      lo = std::min(lo, y);
      hi = std::max(hi, y);
      if (occupied(wrapi(int(std::floor(wx / 16.)), w.cols)))
        obstacles++;
    }
    double datum = floor(w, x), toe = x - 96 * MODEL_SCALE, entry = w.span(toe - 8, toe + 8),
           legTravel = std::max(skid(w, x, -1), skid(w, x, 1)) - datum;
    double score = legTravel * 3 + std::abs(entry - datum) * 2 + (hi - lo) * .4 +
                   std::abs(i) * .45 + obstacles * 4;
    if (score < cost) {
      cost = score;
      best = x;
    }
  }
  return wrap(best, w.width());
}
struct GroundPose {
  double x = 0, y = 0, legL = 0, legR = 0, anchorL = 0, anchorR = 0;
  Deck deck;
};
inline GroundPose pose(const World &w, double x) {
  GroundPose p;
  p.x = x;
  p.y = floor(w, x);
  double left = std::max(0., (skid(w, x, -1) - p.y) / MODEL_SCALE),
         right = std::max(0., (skid(w, x, 1) - p.y) / MODEL_SCALE);
  p.legL = std::min(16., left);
  p.legR = std::min(16., right);
  p.anchorL = std::max(0., left - 16);
  p.anchorR = std::max(0., right - 16);
  p.deck = deck(w, x, p.y);
  return p;
}
inline bool validX(double x, const World &w) {
  return std::isfinite(x) && x >= 0 && x < w.width();
}
} // namespace vy::ship

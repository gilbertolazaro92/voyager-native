#pragma once
#include "core.hpp"
#include <limits>
#include <optional>
namespace vy::drill {
struct Target {
  int x = 0, y = 0, tile = 0;
};
inline std::optional<Target> point(const World &w, double x, double y) {
  int tx = int(std::floor(wrap(x, w.width()) / 16)), ty = int(std::floor(y / 16));
  if (ty < 0 || ty >= w.rows || dropGroup(w.at(tx, ty)) < 0)
    return {};
  return Target{tx, ty, w.at(tx, ty)};
}
inline std::optional<Target> pick(const World &w, double x, double y, int facing) {
  for (auto q : {std::pair<double, double>{x + facing * 22 * .55, y - 22},
                 {x + facing * 22 * .55, y - 8},
                 {x, y + 6}}) {
    // Original pickTile returns the unwrapped column; tileAt handles cylindrical lookup.
    int tx = int(std::floor(q.first / 16)), ty = int(std::floor(q.second / 16));
    if (ty >= 0 && ty < w.rows && dropGroup(w.at(tx, ty)) >= 0)
      return Target{tx, ty, w.at(tx, ty)};
  }
  int ptx=int(std::floor(wrap(x,w.width())/TILE));
  for(int level=1;level<=3;++level){
    int ty=int(std::floor((y-30-(level-1)*TILE)/TILE));
    if(ty<0||ty>=w.rows)continue;
    for(int step=0;step<=std::min(level,2);++step){
      int tx=wrapi(ptx+facing*step,w.cols);
      if(dropGroup(w.at(tx,ty))>=0)return Target{tx,ty,w.at(tx,ty)};
    }
  }
  return {};
}
template <class Available>
std::optional<Target> best(const World &w, double px, double py, double ax, double ay, int x0,
                           int y0, bool diagonal, double limit, Available available, int facing=0) {
  constexpr int offsets[][2] = {{0, -1},  {-1, 0}, {1, 0},  {0, 1},
                                {-1, -1}, {1, -1}, {-1, 1}, {1, 1}};
  std::optional<Target> goal;
  double score = std::numeric_limits<double>::infinity(), tie = score;
  for (int i = 0; i < (diagonal ? 8 : 4); ++i) {
    int tx = wrapi(x0 + offsets[i][0], w.cols), ty = y0 + offsets[i][1];
    if (ty < 0 || ty >= w.rows || !inMiningRange(w, px, py, tx, ty, facing))
      continue;
    double x = (tx + .5) * 16, y = (ty + .5) * 16, dx = wrapDelta(ax, x, w.width()),
           d = dx * dx + (ay - y) * (ay - y);
    if (d > limit || d > score + 1e-7)
      continue;
    int tile = w.at(tx, ty);
    if (dropGroup(tile) < 0 || !available(tx, ty, tile))
      continue;
    dx = wrapDelta(px, x, w.width());
    double de = dx * dx + (py - y) * (py - y);
    if (goal && std::abs(d - score) < 1e-7 && de >= tie - 1e-7)
      continue;
    goal = Target{tx, ty, tile};
    score = d;
    tie = de;
  }
  return goal;
}
template <class A>
std::optional<Target> next(const World &w, double px, double py, double ax, double ay, Target last,
                           A available, int facing=0) {
  return best(w, px, py, ax, ay, last.x, last.y, false, std::numeric_limits<double>::infinity(),
              available, facing);
}
template <class A>
std::optional<Target> snap(const World &w, double px, double py, double ax, double ay,
                           A available, int facing=0) {
  int tx = int(std::floor(wrap(ax, w.width()) / 16)), ty = int(std::floor(ay / 16));
  if (ty < 0 || ty >= w.rows || w.at(tx, ty) != 0)
    return {};
  return best(w, px, py, ax, ay, tx, ty, true, std::pow(1.22 * 16, 2), available, facing);
}
// Native integration of the tile-only branch of GameScene.updateTool (1.6.11).
// No tree/facet/protected structures, capacity/inventory, touch or firing mode claim.
struct Run {
  std::optional<Target> target, last, ray;
  bool stopped = false, firing = false;
  double progress = 0, swing = 0;
  void clear() {
    target.reset();
    last.reset();
    ray.reset();
    stopped = firing = false;
    progress = 0;
  }
  void finish(double dt) {
    swing = std::max(0., swing - dt * 3.4);
  }
  void reset() {
    clear();
    swing = 0;
  }
  template <class Available>
  std::optional<Target> step(const World &w, Player &p, double dt, bool held, bool pointer,
                             double ax, double ay, double drive, Available available, bool assisted = false,
                             std::optional<Target> facet = {}, double multiplier = 1) {
    firing = false;
    if (!held)
      clear();
    if (held && stopped) {
      ray.reset();
      return {};
    }
    std::optional<Target> goal;
    if (held && target) {
      goal = target;
      if (!inMiningRange(w, p.x, p.y, goal->x, goal->y, p.facing) || w.at(goal->x, goal->y) != goal->tile) {
        stopped = true;
        ray.reset();
        progress = 0;
        return {};
      }
    } else if (held && last) {
      goal = next(w, p.x, p.y, ax, ay, *last, available, p.facing);
      if (!goal) {
        stopped = true;
        ray.reset();
        progress = 0;
        return {};
      }
    } else if (pointer) {
      goal = point(w, ax, ay);
      if(facet && (!goal || (goal->x==facet->x && goal->y==facet->y)))goal=facet;
      // drillPoint(turn=held) turns direct terrain/facets BEFORE checking reach,
      // even while moving. Assisted snap and latched/chained goals do not early-turn.
      if(goal&&held){double dx=wrapDelta(p.x,(goal->x+.5)*TILE,w.width());if(std::abs(dx)>4)p.facing=dx>0?1:-1;}
      if(!goal && assisted)goal=snap(w,p.x,p.y,ax,ay,available,p.facing);
    } else
      goal = facet ? facet : pick(w, p.x, p.y, p.facing);
    ray = goal;
    bool fire = held && goal && inMiningRange(w, p.x, p.y, goal->x, goal->y, p.facing);
    if (!fire) {
      progress = 0;
      return {};
    }
    target = goal;
    firing = true;
    double dx = wrapDelta(p.x, (goal->x + .5) * 16, w.width());
    if (std::abs(dx) > 4 && std::abs(drive) < .15)
      p.facing = dx > 0 ? 1 : -1;
    progress += dt / miningTime(goal->tile, bool(last), multiplier);
    swing = std::min(1., swing + dt * 5);
    if (progress < 1)
      return {};
    auto completed = target;
    target.reset();
    progress = 0;
    if (available(goal->x, goal->y, goal->tile)) {
      last = goal;
      swing = 1;
      return completed;
    }
    stopped = true;
    return {};
  }
};
} // namespace vy::drill

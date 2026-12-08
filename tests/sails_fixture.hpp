#pragma once
#include "../src/sail_art.hpp"
#include "prairie_fixture.hpp"
namespace sailsQA {
using namespace vy::sail;
inline generation::Tree tree(std::istream &in) {
  generation::Tree t;
  in >> t.x >> t.y >> t.kind >> t.height >> t.width >> t.variant >> t.cut >> t.phase;
  return t;
}
inline std::optional<Perch> perch(std::istream &in) {
  int has;
  in >> has;
  if (!has)
    return {};
  Perch q;
  int world;
  in >> q.x >> q.y >> q.u >> q.tree >> world;
  q.world = world;
  return q;
}
inline Bird bird(std::istream &in) {
  Bird b;
  in >> b.side >> b.dir >> b.course >> b.u >> b.x >> b.y >> b.phase >> b.fold >> b.rest >>
      b.clock >> b.retry >> b.timer >> b.up >> b.airScan >> b.stay >> b.high >> b.mode >>
      b.reason >> b.id;
  if (b.high == -999)
    b.high = std::numeric_limits<double>::quiet_NaN();
  if (b.reason == "-")
    b.reason.clear();
  if (b.id == "-")
    b.id.clear();
  b.perch = perch(in);
  b.avoid = perch(in);
  return b;
}
inline void perchEq(const std::optional<Perch> &a, const std::optional<Perch> &b) {
  check(bool(a) == bool(b), "perch presence");
  if (!a)
    return;
  check(a->tree == b->tree && a->world == b->world, "perch tree/world");
  near(a->x, b->x, "perch x");
  near(a->y, b->y, "perch y");
  near(a->u, b->u, "perch u");
}
inline void birdEq(const Bird &a, const Bird &b) {
  check(a.side == b.side && a.dir == b.dir && a.course == b.course && a.mode == b.mode &&
            a.reason == b.reason && a.id == b.id,
        "bird discrete got=" + a.mode + "/" + a.reason + " want=" + b.mode + "/" + b.reason);
  near(a.u, b.u, "u");
  near(a.x, b.x, "x");
  near(a.y, b.y, "y");
  near(a.phase, b.phase, "phase");
  near(a.fold, b.fold, "fold");
  near(a.rest, b.rest, "rest");
  near(a.clock, b.clock, "clock");
  near(a.retry, b.retry, "retry");
  near(a.timer, b.timer, "timer");
  near(a.up, b.up, "up");
  near(a.airScan, b.airScan, "airScan");
  near(a.stay, b.stay, "stay");
  if (std::isnan(b.high))
    check(std::isnan(a.high), "high absent");
  else
    near(a.high, b.high, "high");
  perchEq(a.perch, b.perch);
  perchEq(a.avoid, b.avoid);
}
} // namespace sailsQA

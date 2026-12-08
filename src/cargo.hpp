#pragma once
#include "core.hpp"
#include "inventory.hpp"
#include "ship_access.hpp"
#include <array>
namespace vy::cargo {
struct Context {
  bool inside = false, aboard = false, free = true, yard = false, yardD0 = true;
  std::string phase = "outside";
  double width = 1, foot = 0, footY = 0, x = 0, y = 0;
};
struct Link {
  std::string kind = "far";
  double distance = 0;
  bool hasDistance = false, deposit = false, withdraw = false;
};
inline Link link(const Context &s) {
  if (s.inside)
    return {};
  if (s.aboard && s.phase != "opening" && s.phase != "closing")
    return {"cabin", 0, true, true, true};
  if (!s.free)
    return {"ramp", 0, false, false, false};
  if (s.yard && !s.yardD0)
    return {};
  double dx = s.yard ? s.x - s.foot : wrapDelta(s.foot, s.x, s.width), dy = s.y - s.footY;
  double d = std::hypot(dx, dy) / TILE;
  bool near = d <= 10 + 1e-11;
  return {near ? "near" : "far", d, true, near, false};
}
inline std::array<bool, items::COUNT> materials(const Inventory &v) {
  std::array<bool, items::COUNT> ids{};
  for (auto &a : v.slots)
    if (a)
      ids[a.id] = true;
  return ids;
}
inline std::string reason(const Inventory &eva, const Inventory &hold, const std::string &op,
                          double index, const Link &l) {
  if (op != "send" && op != "withdraw" && op != "match")
    return "unknown";
  if (op == "withdraw" && !l.withdraw)
    return "cabin";
  if (!l.deposit)
    return l.kind == "ramp" ? "ramp" : "far";
  const auto &src = op == "withdraw" ? hold : eva;
  const auto &dst = op == "withdraw" ? eva : hold;
  if (op == "match") {
    auto ids = materials(dst);
    bool found = false;
    for (auto &a : src.slots) {
      if (!a || a.favorite || !ids[a.id])
        continue;
      found = true;
      if (dst.room(a.id, true) > 0)
        return "";
    }
    return found ? "full" : "noMatch";
  }
  if (!src.index(index) || !src.slots[size_t(index)])
    return "empty";
  const auto &a = src.slots[size_t(index)];
  if (a.favorite)
    return "favorite";
  return dst.room(a.id, true) > 0 ? "" : "full";
}
struct Result {
  int n = 0;
  std::string why;
  int asked = 0;
  bool hasAsked = false;
};
inline Result execute(Inventory &eva, Inventory &hold, const Context &s, const std::string &op,
                      double index, double qty) {
  auto why = reason(eva, hold, op, index, link(s));
  if (!why.empty())
    return {0, why, 0, false};
  auto &src = op == "withdraw" ? hold : eva;
  auto &dst = op == "withdraw" ? eva : hold;
  if (op == "match") {
    auto ids = materials(dst);
    int n = 0, asked = 0;
    for (size_t j = 0; j < src.slots.size(); ++j) {
      auto &a = src.slots[j];
      if (a && !a.favorite && ids[a.id]) {
        asked += a.n;
        n += src.transferAt(j, dst, a.n);
      }
    }
    return {n, "", asked, true};
  }
  if (!safeInteger(qty) || qty < 1)
    return {0, "amount", 0, false};
  int asked = int(std::min({double(src.slots[size_t(index)].n), qty, 64.}));
  return {src.transferAt(index, dst, asked), "", asked, true};
}
// Surface relay uses the same geometry authority as the grounded renderer/berth.
inline Context surface(const World &w, double shipX, double playerX, double playerY) {
  Context c;
  c.width = w.width();
  c.foot = ship::foot(w, shipX);
  c.footY = ship::footY(w, shipX);
  c.x = playerX;
  c.y = playerY;
  return c;
}
// Only stable, seated ground access authorizes native cabin operations. Never infer
// permission from distance, a closed hatch, or the broader visual aboard() flag.
inline Context ground(const World &w, const ship::Access &s, const ship::Passenger &p) {
  auto c = surface(w, s.x, p.x, p.y);
  c.free = s.free();
  c.aboard = s.seated() && !s.mooredWreck;
  c.phase = s.phase;
  return c;
}
} // namespace vy::cargo

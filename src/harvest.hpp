#pragma once
#include "drill.hpp"
#include "inventory.hpp"
namespace vy {
inline int tileYield(int tile, const std::string &type) {
  return tile == 16 ? 4 : tile == 15 ? 5 : tile == 14 ? (type == "scorched" || type == "frozen" ? 4 : 2) : 1;
}
// Capacity and tile identity checked before either mutation. Fixed slots add without allocation.
inline int mineToInventory(World &w, Inventory &bag, drill::Target q, int units) {
  int id = minedItem(q.tile);
  if (units < 1 || units > 64 || id < 0 || q.y < 0 || q.y >= w.rows || w.at(q.x, q.y) != q.tile ||
      bag.room(id) < units)
    return 0;
  int tile = w.mine(q.x, q.y);
  if (!tile)
    return 0;
  bag.add(id, units);
  return tile;
}
} // namespace vy

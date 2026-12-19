#pragma once
#include "drill.hpp"
#include "inventory.hpp"
namespace vy {
inline int tileYield(int tile, const std::string &type) {
  return tile == 16 ? 4 : tile == 15 ? 5 : tile == 14 ? (type == "scorched" || type == "frozen" ? 4 : 2) : 1;
}
// 1.8.2 · El premio del bloque y la flora que pierde su apoyo se reservan
// juntos: si el lote completo no cabe, no se rompe nada. `extra` lleva el
// botín de la flora (reservado por el llamador mediante floraPlan).
// Capacity and tile identity checked before either mutation. Fixed slots add without allocation.
inline int mineToInventory(World &w, Inventory &bag, drill::Target q, int units,
                           const std::vector<Drop> &extra = {}) {
  int id = minedItem(q.tile);
  if (units < 1 || units > 64 || id < 0 || q.y < 0 || q.y >= w.rows || w.at(q.x, q.y) != q.tile)
    return 0;
  std::vector<Drop> drops;
  drops.reserve(extra.size() + 1);
  drops.push_back({id, units});
  drops.insert(drops.end(), extra.begin(), extra.end());
  if (!bag.canAddAll(drops))
    return 0;
  int tile = w.mine(q.x, q.y);
  if (!tile)
    return 0;
  bag.addAll(drops);
  return tile;
}
} // namespace vy

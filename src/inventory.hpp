#pragma once
#include "inventory_data.hpp"
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <string>
#include <vector>
namespace vy {
inline bool safeInteger(double n) {
  return std::isfinite(n) && std::abs(n) <= 9007199254740991. && std::floor(n) == n;
}
struct ItemStack {
  int id = -1, n = 0;
  bool favorite = false;
  explicit operator bool() const {
    return id >= 0;
  }
  bool operator==(const ItemStack &o) const {
    return id == o.id && n == o.n && favorite == o.favorite;
  }
};
// 1.8.2 · Una recogida que se entrega entera o no se entrega: id + cantidad.
struct Drop {
  int id = -1, n = 0;
};
class Inventory {
public:
  static constexpr int STACK = 64, SLOTS = 16;
  std::vector<ItemStack> slots;
  uint64_t stockEpoch = 0; // Monotone successful-add observation; no callback or owner pointer.
  explicit Inventory(int size = 16) : slots(size == 8 || size == 32 ? size : 16) {}
  static bool item(int id) {
    return id >= 0 && id < int(std::size(items::catalog));
  }
  bool index(double i) const {
    return safeInteger(i) && i >= 0 && i < double(slots.size());
  }
  bool valid() const {
    if (slots.size() != 8 && slots.size() != 16 && slots.size() != 32)
      return false;
    for (auto &s : slots)
      if (s ? (!item(s.id) || s.n < 1 || s.n > 64) : (s.id != -1 || s.n != 0 || s.favorite))
        return false;
    return true;
  }
  int count(int id) const {
    int n = 0;
    for (auto &s : slots)
      if (s && s.id == id)
        n += s.n;
    return n;
  }
  bool has(int id, double n = 1) const {
    return count(id) >= n;
  }
  int room(int id, bool protect = false) const {
    if (!item(id))
      return 0;
    int n = 0;
    for (auto &s : slots)
      if (!s)
        n += 64;
      else if (s.id == id && !(protect && s.favorite))
        n += 64 - s.n;
    return n;
  }
  int used() const {
    int n = 0;
    for (auto &s : slots)
      if (s && s.n > 0)
        ++n;
    return n;
  }
  int total() const {
    int n = 0;
    for (auto &s : slots)
      if (s)
        n += s.n;
    return n;
  }
  bool full() const {
    return std::all_of(slots.begin(), slots.end(), [](auto &s) { return s && s.n >= 64; });
  }
  int add(int id, double qty = 1, bool protect = false) {
    if (!item(id) || !safeInteger(qty) || qty <= 0)
      return 0;
    double left = qty;
    int accepted = 0;
    for (auto &s : slots) {
      if (left <= 0)
        break;
      if (!s || s.id != id || (protect && s.favorite))
        continue;
      int n = int(std::min(double(64 - s.n), left));
      s.n += n;
      left -= n;
      accepted += n;
    }
    for (auto &s : slots) {
      if (left <= 0)
        break;
      if (s)
        continue;
      int n = int(std::min(64., left));
      s = {id, n, false};
      left -= n;
      accepted += n;
    }
    if (accepted) ++stockEpoch;
    return accepted;
  }
  /** Comprueba una recogida completa sin modificar el saco. La simulación
   *  comparte los huecos entre materiales (canAddAll de 1.8.2): sumar los
   *  room() de cada material por separado podría prometer el mismo hueco
   *  libre dos veces. */
  bool canAddAll(const std::vector<Drop> &drops, bool protect = false) const {
    if (drops.size() > slots.size() * 4 + 1)
      return false; // rechaza lotes absurdos sin simularlos
    for (const auto &d : drops)
      if (!item(d.id) || !safeInteger(double(d.n)) || d.n <= 0)
        return false;
    Inventory copy(int(slots.size()));
    copy.slots = slots; // copia profunda: la simulación nunca toca este saco
    for (const auto &d : drops)
      if (copy.add(d.id, d.n, protect) != d.n)
        return false;
    return true;
  }
  /** Añade una recogida sólo si cabe entera; devuelve false sin tocar el saco. */
  bool addAll(const std::vector<Drop> &drops, bool protect = false) {
    if (!canAddAll(drops, protect))
      return false;
    for (const auto &d : drops)
      add(d.id, d.n, protect);
    return true;
  }
  int move(double from, double to, double qty) {
    if (!index(from) || !index(to) || from == to || !safeInteger(qty) || qty < 1)
      return 0;
    auto &a = slots[size_t(from)];
    auto &b = slots[size_t(to)];
    if (!a)
      return 0;
    int n = int(std::min(qty, double(a.n)));
    if (b && b.id != a.id) {
      if (n != a.n)
        return 0;
      std::swap(a, b);
      return n;
    }
    if (b)
      n = std::min(n, 64 - b.n);
    if (!n)
      return 0;
    if (b)
      b.n += n;
    else
      b = {a.id, n, false};
    if (a.favorite)
      b.favorite = true;
    a.n -= n;
    if (!a.n)
      a = {};
    return n;
  }
  bool removeAt(double i, int id, double n) {
    if (!index(i) || !safeInteger(n) || n < 1)
      return false;
    auto &a = slots[size_t(i)];
    if (!a || a.id != id || a.n < n)
      return false;
    a.n -= int(n);
    if (!a.n)
      a = {};
    return true;
  }
  int transferAt(double i, Inventory &to, double qty) {
    if (!index(i) || !safeInteger(qty) || qty < 1 || &to == this)
      return 0;
    auto &a = slots[size_t(i)];
    if (!a || a.favorite)
      return 0;
    int id = a.id, n = to.add(id, std::min(qty, double(a.n)), true);
    if (n)
      removeAt(i, id, n);
    return n;
  }
  bool favorite(double i) {
    if (!index(i) || !slots[size_t(i)])
      return false;
    auto &s = slots[size_t(i)];
    s.favorite = !s.favorite;
    return s.favorite;
  }
  bool remove(int id, double qty = 1) {
    if (!item(id) || !safeInteger(qty) || qty < 1 || count(id) < qty)
      return false;
    int left = int(qty);
    for (int pass = 0; pass < 2 && left > 0; ++pass)
      for (auto &s : slots) {
        if (left <= 0)
          break;
        if (!s || s.id != id || (pass == 0 && s.n >= 64))
          continue;
        int n = std::min(s.n, left);
        s.n -= n;
        left -= n;
        if (!s.n)
          s = {};
      }
    return true;
  }
  void organize(bool english = false) {
    std::vector<int> open, ids;
    std::array<int, items::COUNT> counts{};
    for (size_t i = 0; i < slots.size(); ++i) {
      auto &s = slots[i];
      if (s.favorite)
        continue;
      open.push_back(int(i));
      if (s)
        counts[s.id] += s.n;
    }
    for (int id = 0; id < items::COUNT; ++id)
      if (counts[id])
        ids.push_back(id);
    std::sort(ids.begin(), ids.end(), [&](int a, int b) {
      auto &x = items::catalog[a];
      auto &y = items::catalog[b];
      if (x.category != y.category)
        return x.category < y.category;
      return std::string(english ? x.en : x.es) < std::string(english ? y.en : y.es);
    });
    size_t j = 0;
    for (int id : ids) {
      int n = counts[id];
      while (n) {
        int q = std::min(n, 64);
        slots[open[j++]] = {id, q, false};
        n -= q;
      }
    }
    while (j < open.size())
      slots[open[j++]] = {};
  }
  bool operator==(const Inventory &o) const {
    return slots == o.slots;
  }
};
inline int minedItem(int tile) {
  return tile == 16 ? 18 : tile == 13                                                            ? 10
         : tile == 14                                                          ? 4
         : tile == 15                                                          ? 2
         : (tile == 3 || tile == 5 || tile == 7 || (tile >= 10 && tile <= 12)) ? 7
         : tile >= 1 && tile <= 8                                              ? 6
                                                                               : -1;
}
inline constexpr int bagItemIds[] = {6, 7, 10, 4,
                                     2}; // Derived projection only, never authoritative inventory.
} // namespace vy

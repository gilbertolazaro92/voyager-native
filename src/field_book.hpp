#pragma once
#include "inventory.hpp"
#include <istream>
#include <optional>
#include <ostream>
#include <stdexcept>
namespace vy::book {
static_assert(items::COUNT<=32,"Field book bitset capacity");
struct Record {
  std::vector<int> known, unread;
};
inline bool contains(const std::vector<int> &v, int id) {
  return std::find(v.begin(), v.end(), id) != v.end();
}
inline Record index(const Record &r) {
  Record b;
  for (int id = 0; id < items::COUNT; ++id) {
    if (contains(r.known, id))
      b.known.push_back(id);
    if (contains(r.known, id) && contains(r.unread, id))
      b.unread.push_back(id);
  }
  return b;
}
inline void validate(const Record &r) {
  for (const auto *v : {&r.known, &r.unread}) {
    if (v->size() > size_t(items::COUNT))
      throw std::runtime_error("Invalid field book size");
    uint32_t bits = 0;
    for (int id : *v) {
      if (!Inventory::item(id) || (bits & (1u << id)))
        throw std::runtime_error("Invalid field book entry");
      bits |= 1u << id;
    }
  }
  for (int id : r.unread)
    if (!contains(r.known, id))
      throw std::runtime_error("Unread page not known");
}
inline std::vector<int> sample(Record &r, const Inventory &a, const Inventory &b, bool read) {
  std::vector<int> found;
  for (const auto *bank : {&a, &b})
    for (const auto &q : bank->slots)
      if (q && q.n > 0 && Inventory::item(q.id) && !contains(r.known, q.id)) {
        r.known.push_back(q.id);
        if (!read)
          r.unread.push_back(q.id);
        found.push_back(q.id);
      }
  return found;
}
struct Message {
  int id = 0, count = 0;
  double time = 4.8;
};
struct Field {
  Record data;
  bool dirty = false, ping = false;
  std::optional<Message> message;
  uint64_t evaEpoch = 0, holdEpoch = 0;
  void bind(const Record &r, const Inventory &a, const Inventory &b) {
    validate(r);
    data = index(r);
    sample(data, a, b, true);
    dirty = ping = false;
    message.reset();
    evaEpoch = a.stockEpoch;
    holdEpoch = b.stockEpoch;
  }
  bool changed(const Inventory &a, const Inventory &b) const {
    return dirty || a.stockEpoch != evaEpoch || b.stockEpoch != holdEpoch;
  }
  Record capture(const Inventory &a, const Inventory &b) const {
    Record r = index(data);
    if (changed(a, b))
      sample(r, a, b, false);
    return r;
  }
  bool read(int id) {
    if (!contains(data.known, id))
      return false;
    auto &v = data.unread;
    v.erase(std::remove(v.begin(), v.end(), id), v.end());
    return true;
  }
  template <class Bus>
  void step(const Inventory &a, const Inventory &b, double dt, bool notificationLive, Bus &bus) {
    if (changed(a, b)) {
      dirty = false;
      evaEpoch = a.stockEpoch;
      holdEpoch = b.stockEpoch;
      auto added = sample(data, a, b, false);
      if (!added.empty()) {
        message = Message{added[0], int(added.size()), 4.8};
        ping = true;
      }
    }
    if (message && notificationLive) {
      if (ping) {
        bus.play("logEntry", .68);
        ping = false;
      }
      message->time -= dt;
      if (message->time <= 0)
        message.reset();
    }
  }
};
inline void write(std::ostream &out, const Record &r) {
  validate(r);
  out << "BOOK15 1 " << r.known.size() << ' ' << r.unread.size() << '\n';
  for (const auto *v : {&r.known, &r.unread}) {
    for (int id : *v)
      out << id << ' ';
    out << '\n';
  }
}
inline Record read(std::istream &in) {
  std::string tag;
  int v, n, u;
  if (!(in >> tag >> v >> n >> u) || tag != "BOOK15" || v != 1 || n < 0 || n > items::COUNT || u < 0 || u > n)
    throw std::runtime_error("Invalid field book record");
  Record r;
  for (auto pair : {std::pair<std::vector<int> *, int>{&r.known, n}, {&r.unread, u}})
    for (int i = 0; i < pair.second; ++i) {
      int id;
      if (!(in >> id))
        throw std::runtime_error("Incomplete field book record");
      pair.first->push_back(id);
    }
  validate(r);
  return r;
}
} // namespace vy::book

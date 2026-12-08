#pragma once
#include "world_generation.hpp"
#include <list>
#include <set>
namespace vy::water {
struct Flow;
struct Frost {
  struct Column {
    std::set<int> keys;
    int top = 0, lid = -1;
  };
  struct Flash {
    double x = 0, y = 0;
    int t = 0;
  };
  bool enabled = false;
  std::vector<bool> cold;
  std::map<int, Column> cols;
  std::list<int> order;
  std::set<int> locked;
  std::list<std::pair<int, int64_t>> wait;
  int64_t clock = 0;
  std::optional<Flash> flash;
  Column *index(const Flow &, int, bool);
  void queue(int);
  bool skyBed(const Flow &, const World &, int) const;
  double topY(const Flow &, int) const;
  bool blocked(const Flow &, const World &, int, int, const Player *, bool) const;
  void close(Flow &, Column &);
  bool unseal(Flow &, const World &, int);
  void changed(Flow &, const World &, int, int);
  void terrain(Flow &, const World &, int, int);
  void attach(Flow &, const generation::Planet &, bool);
  bool breakUnder(Flow &, const World &, double, double, double, double);
  int step(Flow &, const World &, const Player *, bool);
  void sync(const Flow &, World &) const;
  void validate(const Flow &, const World &, const generation::Planet &) const;
};
} // namespace vy::water

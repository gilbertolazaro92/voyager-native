#pragma once
#include "core.hpp"
namespace vy::catalog {
// Policy input only. This is NOT a solar-system generator or a local-planet identity.
// Caller must supply the real catalogue and its original start id before using danger.
struct Body {
  std::string id, kind = "planeta", type = "normal";
  uint32_t seed = 0;
  int danger = 0;
};
inline void assignRisk(std::vector<Body> &bodies, const std::string &start, uint32_t seed) {
  struct Choice { size_t index; double rank; };
  std::vector<Choice> choices;
  Rng rng(seed ^ 0x01dfa3b7u);
  for (size_t i = 0; i < bodies.size(); ++i)
    if (bodies[i].kind == "planeta" && bodies[i].id != start)
      choices.push_back({i, rng.next()});
  for (auto &b : bodies)
    b.danger = 0;
  std::stable_sort(choices.begin(), choices.end(),
                   [](const Choice &a, const Choice &b) { return a.rank < b.rank; });
  if (choices.empty())
    return;
  size_t high = 0;
  for (size_t i = 0; i < choices.size(); ++i)
    if (bodies[choices[i].index].type != "garden") { high = i; break; }
  std::optional<size_t> low;
  for (size_t i = 0; i < choices.size(); ++i)
    if (i != high && bodies[choices[i].index].type == "garden") { low = i; break; }
  if (!low)
    for (size_t i = 0; i < choices.size(); ++i)
      if (i != high) { low = i; break; }
  for (size_t i = 0; i < choices.size(); ++i) {
    auto &b = bodies[choices[i].index];
    b.danger = i == high ? 2 : low && i == *low ? 1 :
               b.type != "garden" ? 2 : choices[i].rank < .25 ? 0 : 1;
  }
}
} // namespace vy::catalog

#pragma once
#include "world_generation.hpp"
namespace vy {
// Native initial-planet identity, not a galaxy/expedition identifier.
// Bump revision if procedural base generation changes; never apply edits to a new base silently.
struct PlanetIdentity {
  int revision = 0;
  generation::Options options;
  uint64_t terrain = 0;
};
inline constexpr const char *planetTypes[] = {"normal",   "garden", "desert",  "barren",
                                              "scorched", "frozen", "regolith"};
inline bool validPlanetType(const std::string &type) {
  for (const char *t : planetTypes)
    if (type == t)
      return true;
  return false;
}
inline int planetTypeIndex(const std::string &type) {
  for (int i = 0; i < 7; ++i)
    if (type == planetTypes[i])
      return i;
  return 0;
}
inline const char *planetTypeLabel(int index, bool es) {
  constexpr const char *labelsEs[] = {"Normal",   "Jardin", "Desierto", "Yermo",
                                      "Abrasado", "Helado", "Regolito"};
  constexpr const char *labelsEn[] = {"Normal",   "Garden", "Desert",  "Barren",
                                      "Scorched", "Frozen", "Regolith"};
  return (es ? labelsEs : labelsEn)[wrapi(index, 7)];
}
inline void validateIdentity(const PlanetIdentity &id) {
  const auto &o = id.options;
  if (id.revision != 1 || o.width < 16 || o.width > 2048 || o.baseWidth < 16 ||
      o.baseWidth > 2048 || o.air < 32 || o.air > 512 || o.ground < 32 || o.ground > 256 ||
      int64_t(o.width) * (o.air + o.ground) > 1000000)
    throw std::runtime_error("Unsupported planet identity / Identidad de planeta no admitida");
  bool valid = validPlanetType(o.type);
  if (!valid)
    throw std::runtime_error("Unsupported planet type");
}
inline PlanetIdentity identify(const generation::Planet &p) {
  PlanetIdentity id;
  id.revision = 1;
  id.options = p.options;
  id.terrain = generation::signature(p.world);
  validateIdentity(id);
  return id;
}
inline generation::Planet regenerate(const PlanetIdentity &id) {
  validateIdentity(id);
  generation::Planet p(id.options);
  if (generation::signature(p.world) != id.terrain)
    throw std::runtime_error("Planet base fingerprint differs / La base del planeta es distinta");
  return p;
}
inline bool parseSeed(const std::string &s, uint32_t &value) {
  if (s.empty() || s.size() > 10)
    return false;
  uint64_t n = 0;
  for (char c : s) {
    if (c < '0' || c > '9')
      return false;
    n = n * 10 + unsigned(c - '0');
  }
  if (n > 4294967295ull)
    return false;
  value = uint32_t(n);
  return true;
}
} // namespace vy

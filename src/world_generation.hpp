#pragma once
#include "core.hpp"
#include "generation_reference.hpp"
#include <array>
namespace vy::generation {
// Initial Planet.generate from 1.6.7, not galaxy expansion or mutable ecology.
inline double noise1(double x, double seed) {
  double i = std::floor(x), f = fade(x - i);
  return hash2(i, 0, seed) * (1 - f) + hash2(i + 1, 0, seed) * f;
}
inline double fbm1(double x, double seed, int octaves = 4, double lacunarity = 2,
                   double gain = .5) {
  double amp = 1, freq = 1, sum = 0, norm = 0;
  for (int i = 0; i < octaves; i++) {
    sum += amp * noise1(x * freq, seed + i * 7919);
    norm += amp;
    amp *= gain;
    freq *= lacunarity;
  }
  return sum / norm;
}
inline double fbm2(double x, double y, double seed, int octaves = 3, double lacunarity = 2,
                   double gain = .5) {
  double amp = 1, freq = 1, sum = 0, norm = 0;
  for (int i = 0; i < octaves; i++) {
    sum += amp * noise2(x * freq, y * freq, seed + i * 6151);
    norm += amp;
    amp *= gain;
    freq *= lacunarity;
  }
  return sum / norm;
}
inline int round(double n) {
  return int(std::floor(n + .5));
}
enum Biome {
  Template,
  Desert,
  Tundra,
  Volcanic,
  Crystal,
  Barren,
  Prairie,
  HotWaste,
  IceWaste,
  Regolith
};
inline constexpr const char *biomeNames[] = {"TEMPLATE",  "DESERT",  "TUNDRA",  "VOLCANIC",
                                             "CRYSTAL",   "BARREN",  "PRAIRIE", "HOT_WASTE",
                                             "ICE_WASTE", "REGOLITH"};
enum Band { Peak, High, Low };
inline constexpr const char *bandNames[] = {"PEAK", "HIGH", "LOW"};
struct Options {
  uint32_t seed = 12345;
  int width = 256, baseWidth = 0, air = 150, ground = 84;
  std::string type = "normal";
};
struct Tree {
  int x = 0, y = 0, blocks = 0, height = 0, width = 0;
  std::string kind;
  double variant = 0, time = 0;
  int cut = 0, phase = 2, planted = 0;
};
struct Plant {
  int x = 0, y = 0;
  std::string kind, drop;
  double variant = 0;
  int cut = 0;
};
struct Rule {
  const char *kind;
  std::array<int, 3> soil;
  double density;
  int blocks;
  const char *drop;
};
inline constexpr Rule treeRules[] = {
    {"roble", {1, 2, -1}, .55, 4, ""},   {"cactus", {4, -1, -1}, .16, 3, ""},
    {"abeto", {1, 2, -1}, .45, 5, ""},   {"muerto", {8, 3, -1}, .10, 3, ""},
    {"cristal", {1, 2, -1}, .22, 4, ""}, {"seco", {3, 4, -1}, .06, 3, ""},
    {"roble", {1, 2, -1}, .07, 4, ""}};
inline constexpr Rule plantRules[] = {
    {"hierba", {1, 2, -1}, .50, 0, "fiber"},        {"matorral", {4, -1, -1}, .16, 0, "fiber"},
    {"liquen", {1, 2, 6}, .28, 0, "fiber"},         {"hongo", {8, 3, -1}, .12, 0, "fiber"},
    {"cristalillo", {1, 2, -1}, .22, 0, "crystal"}, {"hueso", {3, 4, -1}, .07, 0, ""},
    {"hierba", {1, 2, -1}, .70, 0, "fiber"}};
inline std::string randomName(uint32_t seed) {
  constexpr const char *a[] = {"KEP", "ARC", "VEL", "NOX", "TAR", "ZYX",
                               "ORB", "HEL", "CIN", "MIR", "RAD", "UMB"};
  constexpr const char *b[] = {"LER", "TOS", "AXI", "EDA", "ORN",
                               "UMA", "YSS", "EON", "IRA", "OSS"};
  Rng rng(seed ^ 0x9e3779b9u);
  auto n = std::to_string(int(std::floor(rng.next() * 899)) + 100);
  auto first = a[int(std::floor(rng.next() * 12))];
  auto second = b[int(std::floor(rng.next() * 10))];
  return std::string(first) + second + "-" + n;
}
struct Planet {
  Options options;
  World world;
  std::string name;
  int sea = 0, spawnTile = 0;
  bool sterile = false;
  std::vector<int16_t> heights;
  std::vector<Biome> biomes;
  std::vector<Band> bands;
  std::vector<Tree> trees;
  std::vector<Plant> plants;
  int elevation(int x) const {
    return sea - heights[x];
  }
  double noise(int x, int y, int salt) const {
    return noise2(x * .21, y * .21, double(options.seed) + salt);
  }
  Band computeBand(int x) const {
    auto b = biomes[x];
    double line = (b == Template  ? 10
                   : b == Prairie ? 9
                   : b == Tundra  ? 6
                   : b == Crystal ? 8
                                  : INFINITY);
    int elev = elevation(x);
    if (std::isfinite(line)) {
      double near = line - elev;
      if (near <= 3 && noise(x, 7, 71) > clamp(near / 3, 0., 1.) * .85)
        return Peak;
    }
    return elev >= 6 ? High : Low;
  }
  int surfaceTile(Biome b, Band band, int x) const {
    if (b == HotWaste)
      return noise(x, 2, 559) > .68 ? 3 : 4;
    if (b == IceWaste)
      return noise(x, 2, 559) > .78 ? 7 : 6;
    if (b == Regolith)
      return 3;
    if (band == Peak)
      return 6;
    if (band == High && noise(x, heights[x], 61) > .62)
      return 3;
    return b == Desert ? 4 : b == Volcanic ? 8 : b == Barren ? 3 : 1;
  }
  int nearTile(Biome b, Band band) const {
    if (b == HotWaste)
      return 5;
    if (b == IceWaste)
      return 7;
    if (b == Regolith)
      return 3;
    if (band == Peak)
      return b == Tundra ? 7 : 2;
    return b == Desert ? 4 : b == Volcanic ? 8 : b == Barren ? 3 : 2;
  }
  int deepTile(Biome b, int x, int y, Band band) const {
    double n = noise(x, y, 5);
    if (b == IceWaste)
      return n > .70 ? 7 : 3;
    if (b == HotWaste)
      return n > .55 ? 5 : 3;
    if (b == Desert)
      return n > .72 ? 5 : 4;
    if (b == Tundra)
      return n > (band == Peak ? .55 : .82) ? 7 : 3;
    if (b == Volcanic)
      return n > .7 ? 3 : 8;
    return 3;
  }
  Biome pickBiome(double temp, double humid) const {
    if (options.type == "desert")
      return Desert;
    if (options.type == "barren")
      return Barren;
    if (temp > .70 && humid < .45)
      return Desert;
    if (temp < .30)
      return Tundra;
    if (temp > .78)
      return Volcanic;
    if (humid > .72 && temp > .55)
      return Crystal;
    if (humid < .22)
      return Barren;
    return Template;
  }
  void ore(int tile, double chance, double seed, int minDepth, int maxDepth) {
    Rng rng(uint32js(seed));
    int blobs = int(std::floor(options.width * options.ground * chance * .02));
    for (int i = 0; i < blobs; i++) {
      int x = int(std::floor(rng.next() * options.width));
      int y = heights[x] + minDepth + int(std::floor(rng.next() * (maxDepth - minDepth)));
      if (y >= world.rows - 3)
        continue;
      int size = 2 + int(std::floor(rng.next() * 4));
      for (int k = 0; k < size; k++) {
        int ox = wrapi(x + int(std::floor((rng.next() - .5) * 4)), options.width);
        int oy = y + int(std::floor((rng.next() - .5) * 4));
        if (oy < 0 || oy >= world.rows - 3)
          continue;
        auto &t = world.tiles[size_t(oy) * options.width + ox];
        if (t == 3 || t == 5 || t == 8)
          t = uint8_t(tile);
      }
    }
  }
  int flatSpot() const {
    int best = 0;
    double bestScore = INFINITY;
    for (int x = 0; x < options.width; x++) {
      if (bands[x] == Peak)
        continue;
      double score = std::abs(elevation(x)) * .4;
      for (int k = -3; k <= 3; k++)
        score += std::abs(heights[wrapi(x + k, options.width)] - heights[x]);
      if (score < bestScore) {
        bestScore = score;
        best = x;
      }
    }
    return best;
  }
  void vegetation(bool tree) {
    Rng rng(options.seed ^ (tree ? 0x5eed17u : 0x9e1a71u));
    int last = -99;
    for (int x = 0; x < options.width; x++) {
      int b = int(biomes[x]);
      if (b > int(Prairie))
        continue;
      auto &rule = tree ? treeRules[b] : plantRules[b];
      if (rng.next() > rule.density)
        continue;
      if (x - last < (tree ? 3 : 2))
        continue;
      if (std::abs(wrap(double(x - spawnTile) + options.width / 2., double(options.width)) -
                   options.width / 2.) <= (tree ? 5 : 3))
        continue;
      int surface = heights[x];
      int tile = world.at(x, surface);
      if (std::find(rule.soil.begin(), rule.soil.end(), tile) == rule.soil.end())
        continue;
      if (std::abs(heights[wrapi(x - 1, options.width)] - surface) > 1 ||
          std::abs(heights[wrapi(x + 1, options.width)] - surface) > 1)
        continue;
      if (tree) {
        int height = round(rule.blocks * TILE * (.85 + rng.next() * .3));
        Tree t;
        t.x = x * 16 + 8;
        t.y = int(world.surface[x]);
        t.kind = rule.kind;
        t.blocks = rule.blocks;
        t.height = height;
        t.width = round(height * (t.kind == "cactus" ? .42 : .62));
        t.variant = rng.next();
        trees.push_back(t);
      } else {
        Plant p;
        p.x = x * 16 + 8;
        p.y = int(world.surface[x]);
        p.kind = rule.kind;
        p.drop = rule.drop;
        p.variant = rng.next();
        plants.push_back(p);
      }
      last = x;
    }
  }
  explicit Planet(Options o = {}) : options(std::move(o)) {
    // Supported, bounded generation domain for this milestone; not arbitrary JS constructor inputs.
    if (options.baseWidth == 0)
      options.baseWidth = options.width;
    if (options.width < 16 || options.width > 2048 || options.baseWidth < 16 ||
        options.baseWidth > 2048 || options.air < 32 || options.air > 512 || options.ground < 32 ||
        options.ground > 256)
      throw std::runtime_error("Generation dimensions outside supported domain");
    bool known = false;
    for (auto type : {"normal", "desert", "barren", "garden", "scorched", "frozen", "regolith"})
      if (options.type == type)
        known = true;
    if (!known)
      throw std::runtime_error("Unsupported planet type");
    sterile = options.type == "scorched" || options.type == "frozen" || options.type == "regolith";
    name = randomName(options.seed);
    world.seed = options.seed;
    world.cols = options.width;
    world.rows = options.air + options.ground;
    world.tiles.resize(size_t(world.cols) * world.rows);
    world.surface.resize(world.cols);
    heights.resize(world.cols);
    biomes.resize(world.cols);
    bands.resize(world.cols);
    const double seed = options.seed, base = options.air + 8,
                 relief = (sterile || options.type == "barren") ? 8 : 22,
                 scale = 256. / options.baseWidth,
                 radius = 3.1 * (double(options.width) / options.baseWidth),
                 tau = 2 * std::acos(-1.);
    Rng climate(options.seed ^ 0x58ef23a1u);
    double a = tau * climate.next(), b = tau * climate.next(), c = tau * climate.next();
    for (int x = 0; x < options.width; x++) {
      double u = (double(x) / options.width) * std::acos(-1.) * 2;
      double cx = std::cos(u) * radius, cy = std::sin(u) * radius;
      double h = std::pow(fbm2(cx, cy, seed, 5, 2.1, .5), 1.25);
      double ridges = fbm1(x * .06 * scale, seed + 991, 3) * 4;
      int surface = round(base + (h - .5) * 2 * relief + ridges - relief * .15);
      heights[x] = int16_t(clamp(surface, options.air - 20, world.rows - 30));
      if (sterile) {
        biomes[x] = options.type == "scorched" ? HotWaste
                    : options.type == "frozen" ? IceWaste
                                               : Regolith;
        continue;
      }
      if (options.type == "garden") {
        double phase = (x * tau) / options.width,
               heat = std::cos(phase + a) + .14 * std::cos(3 * phase + b),
               wet = std::sin(2 * phase + c);
        biomes[x] = heat < -.48              ? Tundra
                    : heat > .48 + .21 * wet ? Desert
                    : wet > .54              ? Prairie
                                             : Template;
        continue;
      }
      double temp = fbm1(x * .012 * scale + 40, seed + 313, 3),
             humid = fbm1(x * .009 * scale + 90, seed + 727, 3);
      biomes[x] = pickBiome(temp, humid);
    }
    for (int pass = 0; pass < 2; pass++) {
      auto old = heights;
      for (int x = 0; x < options.width; x++)
        heights[x] = int16_t(round(
            (old[wrapi(x - 1, options.width)] + 2 * old[x] + old[wrapi(x + 1, options.width)]) /
            4.));
    }
    for (int pass = 0; pass < 8; pass++)
      for (int x = 0; x < options.width; x++) {
        int next = wrapi(x + 1, options.width), h = heights[x], n = heights[next];
        if (n - h > 2)
          heights[next] = int16_t(h + 2);
        else if (h - n > 2)
          heights[x] = int16_t(n + 2);
      }
    int sum = 0;
    for (int x = 0; x < options.width; x++) {
      world.surface[x] = float(heights[x] * 16);
      sum += heights[x];
    }
    sea = round(double(sum) / options.width);
    for (int x = 0; x < options.width; x++)
      bands[x] = computeBand(x);
    for (int x = 0; x < options.width; x++)
      for (int y = 0; y < world.rows; y++) {
        auto &tile = world.tiles[size_t(y) * options.width + x];
        int surface = heights[x];
        if (y < surface) {
          tile = 0;
          continue;
        }
        if (y >= world.rows - 2) {
          tile = 9;
          continue;
        }
        int depth = y - surface, t;
        if (depth == 0)
          t = surfaceTile(biomes[x], bands[x], x);
        else if (depth < 2 + int(noise(x, y, 17) * 3))
          t = nearTile(biomes[x], bands[x]);
        else
          t = deepTile(biomes[x], x, y, bands[x]);
        if (depth > 3 && y < world.rows - 4) {
          double cave = noise2(x * .075, y * .11, seed + 4242),
                 cave2 = noise2(x * .031, y * .043, seed + 8888);
          double density = clamp((cave * .62 + cave2 * .55) - .52, 0., 1.);
          if (density > .06 + (1 - clamp(depth / 40., 0., 1.)) * .05)
            t = 0;
        }
        tile = uint8_t(t);
      }
    ore(10, .028, seed + 11, 6, 40);
    ore(11, .024, seed + 22, 16, 70);
    ore(12, .011, seed + 33, 40, 96);
    ore(13, .009, seed + 44, 30, 96);
    spawnTile = flatSpot();
    world.spawnX = spawnTile * 16 + 8;
    world.spawnY = world.surface[spawnTile];
    world.original = world.tiles;
    if (!sterile) {
      vegetation(true);
      vegetation(false);
    }
  }
};
// Canonical procedural base signature; runtime identity persists generation options and revision.
inline uint64_t signature(const World &w) {
  uint64_t h = 14695981039346656037ULL;
  auto byte = [&](uint8_t b) {
    h ^= b;
    h *= 1099511628211ULL;
  };
  auto u32 = [&](uint32_t n) {
    for (int i = 0; i < 4; i++)
      byte(uint8_t(n >> (8 * i)));
  };
  auto f64 = [&](double n) {
    uint64_t bits;
    std::memcpy(&bits, &n, 8);
    for (int i = 0; i < 8; i++)
      byte(uint8_t(bits >> (8 * i)));
  };
  for (char c : std::string("VYW1"))
    byte(uint8_t(c));
  u32(w.seed);
  u32(uint32_t(w.cols));
  u32(uint32_t(w.rows));
  f64(w.spawnX);
  f64(w.spawnY);
  for (auto b : w.tiles)
    byte(b);
  for (float f : w.surface) {
    uint32_t bits;
    std::memcpy(&bits, &f, 4);
    u32(bits);
  }
  return h;
}
inline void verifyInitialWorld(const World &w) {
  if (signature(w) != INITIAL_WORLD_FNV1A64)
    throw std::runtime_error("Native generation differs from verified baseline. Saves untouched / "
                             "Generacion distinta; partidas sin modificar");
}
inline World initialWorld() {
  auto w = Planet{}.world;
  verifyInitialWorld(w);
  return w;
}
} // namespace vy::generation

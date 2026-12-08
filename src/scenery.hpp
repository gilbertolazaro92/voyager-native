#pragma once
#include "strata.hpp"
#include <zlib.h>
namespace vy {
struct PackedImage {
  int w, h;
  std::vector<uint8_t> compressed;
};
struct SceneryPack {
  std::vector<PackedImage> entries;
  void load(const std::string &file) {
    std::ifstream in(file, std::ios::binary);
    char m[4];
    if (!in.read(m, 4) || std::memcmp(m, "VYP2", 4))
      throw std::runtime_error("Invalid scenery pack");
    int count = int(readU32(in));
    if (count != int(sizeof(imageDefs) / sizeof(imageDefs[0])))
      throw std::runtime_error("Scenery metadata mismatch");
    entries.clear();
    for (int i = 0; i < count; i++) {
      int w = int(readU32(in)), h = int(readU32(in));
      size_t size = readU32(in);
      if (w != imageDefs[i].w || h != imageDefs[i].h || w < 1 || h < 1 || w > 1024 || h > 1024 ||
          size > 4194304)
        throw std::runtime_error("Bad packed image");
      PackedImage e{w, h, {}};
      e.compressed.resize(size);
      if (!in.read((char *)e.compressed.data(), size))
        throw std::runtime_error("Truncated scenery");
      entries.push_back(std::move(e));
    }
  }
  Raster decode(int id) const {
    if (id < 0 || size_t(id) >= entries.size())
      throw std::runtime_error("Invalid scenery index");
    const auto &e = entries[id];
    Raster r(e.w, e.h);
    uLongf n = r.data.size();
    if (uncompress(r.data.data(), &n, e.compressed.data(), e.compressed.size()) != Z_OK ||
        n != r.data.size())
      throw std::runtime_error("Corrupt packed image");
    return r;
  }
};
inline RGB colorMix(RGB a, RGB b, double t) {
  return {uint8_t(clamp(jr(a.r + (b.r - a.r) * t), 0, 255)),
          uint8_t(clamp(jr(a.g + (b.g - a.g) * t), 0, 255)),
          uint8_t(clamp(jr(a.b + (b.b - a.b) * t), 0, 255))};
}
inline RGB paletteMix(const RGB (&table)[BIOME_COUNT][3], BiomeMix m, int channel) {
  RGB a = table[m.a][channel];
  return m.t < .02 ? a : colorMix(a, table[m.b][channel], m.t);
}
inline RGB skyAt(double alt, int biome) {
  int lo = 0, hi = 5;
  for (int i = 0; i < 5; i++)
    if (alt >= skyAltitudes[i] && alt <= skyAltitudes[i + 1]) {
      lo = i;
      hi = i + 1;
      break;
    }
  if (alt >= skyAltitudes[hi])
    return skyColors[hi][biome];
  return colorMix(skyColors[lo][biome], skyColors[hi][biome],
                  (alt - skyAltitudes[lo]) / std::max(1., skyAltitudes[hi] - skyAltitudes[lo]));
}
struct Daylight {
  double light, alpha, stars;
  RGB tint;
};
inline Daylight cycle(double hour) {
  double h = wrap(hour, 24.);
  auto smooth = [](double t) { return t * t * (3 - 2 * t); };
  if (h < 5)
    return {.05, .5 - .08 * std::min(1., h / 5), 1, {10, 16, 48}};
  if (h < 7.5) {
    double t = smooth((h - 5) / 2.5);
    return {.05 + .95 * t, .42 * (1 - t), 1 - t, {255, 154, 92}};
  }
  if (h < 17)
    return {1, 0, 0, {255, 180, 107}};
  if (h < 19.5) {
    double t = smooth((h - 17) / 2.5);
    return {1 - .9 * t, .30 * t, t * .8, {255, 122, 60}};
  }
  double t = smooth(std::min(1., (h - 19.5) / 2));
  return {.05 + .05 * (1 - t), .30 + .20 * t, .8 + .2 * t, {10, 16, 48}};
}
} // namespace vy

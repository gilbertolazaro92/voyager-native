#include "../src/atmosphere.hpp"
#include "../src/quality.hpp"
#include <filesystem>
#include <iostream>
#include <sstream>
using namespace vy;
int checks = 0;
size_t stars = 0, clouds = 0, rectangles = 0;
void check(bool v, const std::string &label) {
  ++checks;
  if (!v)
    throw std::runtime_error(label);
}
std::istringstream oracle(const char *name, const char *magic) {
  std::ifstream in(std::string("reference/atmosphere-generation/") + name, std::ios::binary);
  check(bool(in), name);
  auto n = readU32(in);
  check(n > 8 && n < 100000000, "oracle bounds");
  std::vector<uint8_t> zip((std::istreambuf_iterator<char>(in)), {}), raw(n);
  uLongf size = n;
  check(uncompress(raw.data(), &size, zip.data(), zip.size()) == Z_OK && size == n,
        "decompress oracle");
  std::istringstream out(std::string(raw.begin(), raw.end()), std::ios::binary);
  char m[4];
  out.read(m, 4);
  check(!std::memcmp(m, magic, 4), "oracle magic");
  return out;
}
uint32_t packed(RGB c) {
  return (uint32_t(c.r) << 16) | (uint32_t(c.g) << 8) | c.b;
}
int main() {
  try {
    auto in = oracle("metadata.bin.z", "VYA1");
    auto cases = readU32(in);
    std::vector<atmosphere::Field> fields;
    for (uint32_t i = 0; i < cases; ++i) {
      auto seed = readU32(in);
      int w = int(readU32(in)), h = int(readU32(in));
      atmosphere::Field f;
      f.generate(seed, w, h);
      check(f.initialWidth == w && f.initialHeight == h && f.seed == seed, "identity");
      for (const auto *list : {&f.nearStars, &f.farStars}) {
        auto count = readU32(in);
        check(list->size() == count, "star count");
        for (auto s : *list) {
          auto x = readU32(in), y = readU32(in), c = readU32(in), b = readU32(in);
          check(s.x == int(x) && s.y == int(y) && packed(s.color) == c && s.size == int(b),
                "star data exact");
          ++stars;
        }
      }
      auto count = readU32(in);
      check(f.clouds.size() == count && count == 18, "cloud count");
      for (const auto &c : f.clouds) {
        int layer = int(readU32(in)), domes = int(readU32(in));
        check(c.layer == layer && c.count == domes, "cloud layer/domes");
        for (double v : {c.x, c.y, c.w, c.par, c.vel})
          check(v == readDouble(in), "cloud data exact double");
        for (int k = 0; k < domes; ++k)
          for (double v : {c.domes[size_t(k)].dx, c.domes[size_t(k)].dy, c.domes[size_t(k)].r})
            check(v == readDouble(in), "dome exact double");
        ++clouds;
      }
      fields.push_back(std::move(f));
    }
    check(in.peek() == EOF, "metadata consumed");
    auto draw = oracle("draw.bin.z", "VYD1");
    auto draws = readU32(draw);
    for (uint32_t i = 0; i < draws; ++i) {
      size_t index = readU32(draw);
      int q = int(readU32(draw)), w = int(readU32(draw)), h = int(readU32(draw)),
          a = int(readU32(draw)), b = int(readU32(draw));
      double x = readDouble(draw), y = readDouble(draw), time = readDouble(draw),
             mix = readDouble(draw), fade = readDouble(draw), alpha = readDouble(draw);
      size_t expected = readU32(draw), seen = 0;
      check(index < fields.size() && q >= 0 && q < 12, "draw bounds");
      const auto &f = fields[index];
      const auto &quality = qualities[q % 6];
      auto sink = [&](int x, int y, int w, int h, RGB c, double alpha) {
        check(seen < expected, "unexpected rect " + std::to_string(i));
        for (int v : {x, y, w, h})
          check(v == readDouble(draw), "rect geometry exact case " + std::to_string(i));
        check(packed(c) == readU32(draw), "rect color exact");
        check(alpha == readDouble(draw), "rect opacity exact");
        ++seen;
        ++rectangles;
      };
      f.starRects(w, h, y, quality.stars, alpha, sink);
      f.cloudRects(w, x, time, {a, b, mix}, quality.clouds, q < 6 && quality.wind, fade, sink);
      check(seen == expected, "missing rect");
    }
    check(draw.peek() == EOF, "draws consumed");
    atmosphere::Field f;
    f.generate(12345);
    check(f.clouds.size() == 18 && f.nearStars.size() == 150 && f.farStars.size() == 90,
          "bounded layout");
    auto old = f.nearStars[0].x;
    f.generate(12345);
    check(f.nearStars[0].x == old, "deterministic regeneration");
    f.clear();
    check(f.nearStars.empty() && f.farStars.empty() && f.clouds.empty() && f.initialWidth == 0,
          "clear old identity");
    for (auto wh : {std::pair<int, int>{0, 270}, {480, 0}, {-1, 270}, {8193, 270}}) {
      bool rejected = false;
      try {
        f.generate(1, wh.first, wh.second);
      } catch (const std::runtime_error &) {
        rejected = true;
      }
      check(rejected, "bad dimensions rejected");
    }
    std::cout << "PASS " << checks << " atmosphere checks, " << sizeof(void *) * 8 << "-bit; "
              << cases << " layouts (44 planet manifest + PRNG/sizing edges), " << stars
              << " stars, " << clouds << " clouds, " << draws << " draws, " << rectangles
              << " exact original fillRect geometry/RGB/alpha commands. No Canvas/driver raster "
                 "identity claim.\n";
  } catch (const std::exception &e) {
    std::cerr << "Atmosphere: " << e.what() << '\n';
    return 1;
  }
}

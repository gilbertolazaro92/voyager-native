#include "../src/strata.hpp"
#include <filesystem>
#include <iostream>
using namespace vy;
int checks = 0;
size_t fieldBytes = 0, pixels = 0, pages = 0, rgbDiff = 0, alphaDiff = 0;
int maxRGB = 0, maxOpaque = 0;
size_t opaque = 0, translucent = 0;
void check(bool b, const std::string &msg) {
  checks++;
  if (!b)
    throw std::runtime_error(msg);
}
std::vector<uint8_t> bytes(const std::string &path) {
  std::ifstream in(path, std::ios::binary);
  check(bool(in), "open " + path);
  return {(std::istreambuf_iterator<char>(in)), {}};
}
int main() {
  try {
    auto inks = terrain::inks();
    check(inks == bytes("reference/terrain-generation/inks.bin"),
          "universal native inks byte equality");
    fieldBytes += inks.size();
    std::ifstream list("reference/generation/manifest.txt");
    check(bool(list), "generation manifest");
    std::string id;
    generation::Options o;
    int planets = 0;
    while (list >> id >> o.seed >> o.width >> o.baseWidth >> o.air >> o.ground >> o.type) {
      generation::Planet planet(o);
      World w = planet.world;
      Strata s;
      s.generate(w, planet);
      std::ifstream in("reference/terrain-generation/" + id + ".bin", std::ios::binary);
      char magic[4];
      in.read(magic, 4);
      check(std::memcmp(magic, "VYF1", 4) == 0 && int(readU32(in)) == w.cols &&
                int(readU32(in)) == w.rows,
            id + " header");
      for (auto ptr : {&s.top, &s.bound})
        for (auto v : *ptr)
          check(int(readU32(in)) == v, id + " profile/bound");
      for (auto ptr : {&s.biomes, &s.folio, &s.wallPalettes}) {
        std::vector<uint8_t> expected(ptr->size());
        in.read((char *)expected.data(), expected.size());
        size_t diff = 0;
        for (size_t k = 0; k < expected.size(); k++)
          diff += expected[k] != (*ptr)[k];
        check(bool(in) && diff == 0, id + " field differences " + std::to_string(diff));
        fieldBytes += expected.size();
      }
      check(in.peek() == EOF, id + " exact field size");
      std::ifstream gold("reference/terrain-generation/" + id + "-pages.bin", std::ios::binary);
      gold.read(magic, 4);
      check(std::memcmp(magic, "VYG2", 4) == 0, id + " pages header");
      int n = int(readU32(gold));
      bool mined = false;
      int surface = planet.heights[0];
      for (int page = 0; page < n; page++) {
        int detail = int(readU32(gold)), cx = int(readU32(gold)), cy = int(readU32(gold)),
            changed = int(readU32(gold)), width = int(readU32(gold)), height = int(readU32(gold));
        std::vector<uint8_t> expected(size_t(width) * height * 4);
        gold.read((char *)expected.data(), expected.size());
        check(bool(gold), id + " page read");
        if (changed && !mined) {
          for (int y = surface; y < std::min(w.rows - 2, surface + 8); y++) {
            w.mine(0, y);
            s.edit(0, y);
          }
          mined = true;
        }
        auto actual = s.bake(cx, cy, detail);
        check(actual.w == width && actual.h == height && actual.data.size() == expected.size(),
              id + " partial page size");
        size_t bad = 0;
        for (size_t k = 0; k < expected.size(); k += 4) {
          pixels++;
          if (actual.data[k + 3] != expected[k + 3]) {
            alphaDiff++;
            bad++;
            continue;
          }
          if (!expected[k + 3])
            continue;
          if (expected[k + 3] == 255)
            opaque++;
          else
            translucent++;
          int tolerance = expected[k + 3] == 255 ? 0 : std::max(2, 255 / int(expected[k + 3]));
          for (int c = 0; c < 3; c++) {
            int diff = std::abs(int(actual.data[k + c]) - expected[k + c]);
            maxRGB = std::max(maxRGB, diff);
            if (expected[k + 3] == 255)
              maxOpaque = std::max(maxOpaque, diff);
            if (diff > tolerance) {
              rgbDiff++;
              bad++;
              break;
            }
          }
        }
        if (bad)
          std::cerr << id << " page " << cx << "," << cy << " detail=" << detail
                    << " mined=" << changed << " bad=" << bad << '\n';
        pages++;
      }
      check(gold.peek() == EOF, id + " page stream complete");
      Strata reset;
      reset.generate(w, planet);
      check(reset.top == s.top && reset.bound == s.bound && reset.open == s.open &&
                reset.folio == s.folio && reset.wallPalettes == s.wallPalettes,
            id + " regenerated art keeps pristine datum and updated air");
      planets++;
    }
    check(planets == 44, "44 planets");
    check(!rgbDiff && !alphaDiff, "raster differences RGB=" + std::to_string(rgbDiff) +
                                      " alpha=" + std::to_string(alphaDiff));
    generation::Planet p;
    Strata native, old;
    auto w = p.world;
    native.generate(w, p);
    old.load(w, "assets/terrain-fields.bin");
    check(native.top == old.top && native.bound == old.bound && native.biomes == old.biomes &&
              native.fields == old.fields && native.folio == old.folio &&
              native.wallPalettes == old.wallPalettes,
          "default art fields identical to 0.8 pack");
    auto wrong = w;
    wrong.seed++;
    bool fail = false;
    try {
      native.generate(wrong, p);
    } catch (...) {
      fail = true;
    }
    check(fail, "mismatched art identity refused");
    check(native.p == &w, "failed identity leaves previous field binding intact");
    wrong = w;
    wrong.original[0] ^= 1;
    fail = false;
    try {
      native.generate(wrong, p);
    } catch (...) {
      fail = true;
    }
    check(fail && native.p == &w, "different pristine terrain refused before rebinding");
    std::cout << "PASS " << checks << " terrain-field checks, " << sizeof(void *) * 8 << "-bit; "
              << planets << " planets, " << fieldBytes << " field bytes equal, " << pages
              << " pages / " << pixels << " pixels; RGB mismatches=" << rgbDiff
              << " alpha mismatches=" << alphaDiff << " opaque pixels=" << opaque
              << " opaque max difference=" << maxOpaque << " translucent pixels=" << translucent
              << " max channel difference (including translucent)=" << maxRGB
              << ". No foliage/horizon/persistence completeness claim.\n";
    return 0;
  } catch (const std::exception &e) {
    std::cerr << "Terrain fields: " << e.what() << '\n';
    return 1;
  }
}

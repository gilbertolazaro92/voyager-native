#include "../src/tree_art.hpp"
#include <iostream>
#include <zlib.h>
using namespace vy;
size_t rootsPages = 0, checks = 0, pixels = 0, opaque = 0, translucent = 0, alphaDiff = 0,
       rgbDiff = 0, maskPixels = 0;
int maxRGB = 0, maxAlpha = 0;
void check(bool b, const std::string &tag) {
  ++checks;
  if (!b)
    throw std::runtime_error(tag);
}
std::vector<uint8_t> blob(std::istream &in, size_t expected) {
  auto len = readU32(in), n = readU32(in);
  check(len == expected && n > 0 && n < 4194304, "compressed dimensions");
  std::vector<uint8_t> zip(n), out(len);
  in.read((char *)zip.data(), n);
  check(bool(in), "oracle read");
  uLongf size = len;
  check(uncompress(out.data(), &size, zip.data(), n) == Z_OK && size == len, "decompress");
  return out;
}
void compare(std::istream &in, const Raster &r, const std::string &tag) {
  int w = readU32(in), h = readU32(in);
  check(w == r.w && h == r.h, tag + " dimensions");
  auto gold = blob(in, size_t(w) * h * 4);
  size_t ad = 0, rd = 0;
  for (size_t k = 0; k < gold.size(); k += 4) {
    pixels++;
    int a = std::abs(int(gold[k + 3]) - r.data[k + 3]);
    maxAlpha = std::max(a, maxAlpha);
    ad += a != 0;
    if (gold[k + 3] == 255)
      opaque++;
    else if (gold[k + 3])
      translucent++;
    if (!gold[k + 3])
      continue;
    for (int j = 0; j < 3; j++) {
      int d = std::abs(int(gold[k + j]) - r.data[k + j]);
      maxRGB = std::max(maxRGB, d);
      rd += d > (tag.find("cactus") != std::string::npos ? 2 : 0);
    }
  }
  alphaDiff += ad;
  rgbDiff += rd;
  if (ad || rd)
    std::cerr << tag << " alpha=" << ad << " rgb=" << rd << " max=" << maxRGB << "\n";
  check(ad == 0 && rd == 0, tag + " RGBA");
}
void art(std::istream &in, botany::Library &lib, const generation::Tree &t, bool forest,
         const std::string &tag) {
  bool canopy = readU32(in);
  check(canopy == botany::canopyKind(t.kind), tag + " kind");
  if (canopy) {
    auto sh = lib.shape(t, forest);
    check(int(readU32(in)) == sh.w && int(readU32(in)) == sh.h && int(readU32(in)) == sh.ax &&
              int(readU32(in)) == sh.ay,
          tag + " shape dimensions and anchors");
    check(int(readU32(in)) == sh.spec->ax && int(readU32(in)) == sh.spec->ay,
          tag + " source anchors");
    compare(in, sh.spec->image, tag + " base");
    bool wind = readU32(in);
    check(wind == bool(sh.spec->wind.w), tag + " wind exists");
    if (wind)
      compare(in, sh.spec->wind, tag + " breeze");
    for (bool windy : {false, true})
      compare(in, botany::canopy(lib, t, forest, windy).image,
              tag + (windy ? " scaled wind" : " scaled still"));
    auto mask = blob(in, size_t(sh.w) * sh.h);
    for (int y = 0; y < sh.h; y++)
      for (int x = 0; x < sh.w; x++) {
        check(bool(mask[size_t(y) * sh.w + x]) ==
                  botany::botanicalHit(sh, x - sh.ax + .25, y - sh.ay + .25),
              tag + " hit mask");
        maskPixels++;
      }
    check(!botany::botanicalHit(sh, -10000, 10000), tag + " out of bounds");
  } else {
    auto image = botany::fallback(t);
    check(int(readU32(in)) == image.ax && int(readU32(in)) == image.ay, tag + " fallback anchors");
    compare(in, image.image, tag + " fallback");
  }
}
int main() {
  try {
    std::ifstream list("reference/generation/manifest.txt");
    check(bool(list), "manifest");
    generation::Options o;
    std::string id;
    int planets = 0, trees = 0, edges = 0;
    while (list >> id >> o.seed >> o.width >> o.baseWidth >> o.air >> o.ground >> o.type) {
      generation::Planet p(o);
      botany::Library lib;
      std::ifstream in("reference/tree-generation/" + id + ".bin", std::ios::binary);
      char m[4];
      in.read(m, 4);
      check(bool(in) && !std::memcmp(m, "VYT1", 4), id + " header");
      check(readU32(in) == p.trees.size(), id + " count");
      for (auto &t : p.trees) {
        bool forest = p.biomes[wrapi(t.x / 16, o.width)] == generation::Template;
        art(in, lib, t, forest, id + " tree" + std::to_string(trees++) + " " + t.kind);
      }
      check(in.peek() == EOF, id + " eof");
      check(lib.cache.size() <= 48, "bounded source library");
      std::ifstream roots("reference/tree-generation/" + id + "-roots.bin", std::ios::binary);
      roots.read(m, 4);
      check(!std::memcmp(m, "VYR1", 4), id + " roots header");
      auto rootCount = readU32(roots);
      World w = p.world;
      unsigned pages = 0;
      for (bool changed : {false, true}) {
        if (changed)
          for (auto &t : p.trees)
            for (int j = 0; j < 2; j++)
              w.mine(t.x / 16, t.y / 16 + j);
        for (auto t : p.trees)
          if (botany::canopyKind(t.kind))
            for (int phase : {0, 1, 2}) {
              t.phase = phase;
              Raster r(64, 36);
              botany::roots(w, t, [&](int x, int y, RGB col) { r.rect(x + 32, y + 2, 1, 1, col); });
              compare(roots, r, id + " roots");
              ++pages;
              ++rootsPages;
            }
      }
      check(pages == rootCount && roots.peek() == EOF, id + " root count/eof");
      planets++;
    }
    std::ifstream in("reference/tree-generation/edges.bin", std::ios::binary);
    char m[4];
    in.read(m, 4);
    check(!std::memcmp(m, "VYB1", 4) && readU32(in) == 972, "edges header");
    for (auto kind : {"roble", "abeto", "cactus", "muerto", "cristal", "seco"})
      for (int phase : {0, 1, 2})
        for (double v : {0., .00001, .249999, .25, .499999, .5, .749999, .75, .999999})
          for (int height : {32, 64, 96})
            for (bool forest : {false, true}) {
              botany::Library lib;
              generation::Tree t;
              t.kind = kind;
              t.phase = phase;
              t.variant = v;
              t.height = height;
              t.width = jr(height * (t.kind == "cactus" ? .42 : .62));
              art(in, lib, t, forest, std::string(kind) + " edge" + std::to_string(edges++));
            }
    check(in.peek() == EOF, "edges eof");
    std::ifstream order("reference/tree-generation/order.bin", std::ios::binary);
    order.read(m, 4);
    check(!std::memcmp(m, "VYO1", 4), "order header");
    for (double first : {0., .00001}) {
      botany::Library lib;
      for (double v : {first, first == 0 ? .00001 : 0.}) {
        generation::Tree t;
        t.kind = "roble";
        t.height = 64;
        t.width = 40;
        t.variant = v;
        art(order, lib, t, false, "zero variant cache order");
      }
    }
    for (int phase : {0, 1, 2}) {
      generation::Tree t;
      t.kind = "roble";
      t.height = 64;
      t.phase = phase;
      t.variant = .1;
      for (double time : {0., .5, 1., 1.5, 2., 20.})
        for (double wind : {-8., -7., 0., 7., 8.})
          check(botany::sway(t, time, wind) ==
                    (std::abs(wind) > 7 && int(std::floor(time * 2 + .9)) % 4 == 1),
                "sway threshold/phase");
    }
    botany::Library all;
    for (auto kind : {"roble", "abeto", "cactus"})
      for (int phase : {0, 1, 2})
        for (double v : {.1, .3, .6, .9})
          for (bool forest : {false, true}) {
            generation::Tree t;
            t.kind = kind;
            t.phase = phase;
            t.height = 64;
            t.variant = v;
            all.get(t, forest);
          }
    check(all.cache.size() == 48, "finite complete source library48");
    size_t sourceBytes = 0;
    for (const auto &kv : all.cache)
      sourceBytes += kv.second.image.data.size() + kv.second.wind.data.size();
    check(sourceBytes < 1024 * 1024, "complete tree source RGBA budget under1MiB");
    for (int bad = 0; bad < 6; bad++) {
      botany::Library lib;
      generation::Tree t;
      t.kind = "roble";
      t.height = 64;
      if (bad == 0)
        t.phase = -1;
      if (bad == 1)
        t.phase = 3;
      if (bad == 2)
        t.height = 0;
      if (bad == 3)
        t.height = 513;
      if (bad == 4)
        t.variant = 1;
      if (bad == 5)
        t.kind = "invalid";
      bool rejected = false;
      try {
        lib.get(t, false);
      } catch (const std::runtime_error &) {
        rejected = true;
      }
      check(rejected && lib.cache.empty(), "invalid input rejected before caching");
    }
    all.clear();
    check(all.cache.empty(), "source library cleanup");
    std::cout << "PASS trees " << checks << " checks; " << planets << " planets, " << trees
              << " generated trees, " << edges << " independent edges; " << pixels
              << " image pixels including " << rootsPages << " root pages (" << opaque
              << " opaque, " << translucent << " translucent), " << maskPixels
              << " selection-mask pixels; alpha differences=" << alphaDiff
              << ", out-of-tolerance RGB=" << rgbDiff << ", max RGB=" << maxRGB
              << ", max alpha=" << maxAlpha << ", complete source RGBA bytes=" << sourceBytes
              << "\n";
  } catch (const std::exception &e) {
    std::cerr << "FAIL " << e.what() << "\n";
    return 1;
  }
}

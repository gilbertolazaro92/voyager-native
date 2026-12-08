#include "../src/landscape.hpp"
#include <iostream>
#include <zlib.h>
using namespace vy;
int checks = 0;
size_t pixels = 0, opaque = 0, translucent = 0, alphaDiff = 0, rgbDiff = 0, exactPixels = 0,
       differingPixels = 0;
int maxRGB = 0;
void check(bool b, const std::string &s) {
  ++checks;
  if (!b)
    throw std::runtime_error(s);
}
void compare(std::istream &in, const Raster &r, const std::string &tag, int edgeTolerance = 0) {
  int w = readU32(in), h = readU32(in);
  auto n = readU32(in);
  check(w == r.w && h == r.h && n > 0 && n < 4194304, tag + " dimensions");
  std::vector<uint8_t> zip(n), gold(size_t(w) * h * 4);
  in.read((char *)zip.data(), n);
  check(bool(in), tag + " oracle read");
  uLongf len = gold.size();
  check(uncompress(gold.data(), &len, zip.data(), n) == Z_OK && len == gold.size(),
        tag + " decompress");
  size_t ad = 0, rd = 0;
  for (size_t k = 0; k < gold.size(); k += 4) {
    ++pixels;
    bool equal = gold[k + 3] == r.data[k + 3];
    for (int j = 0; j < 3 && gold[k + 3]; ++j)
      equal = equal && gold[k + j] == r.data[k + j];
    exactPixels += equal;
    differingPixels += !equal;
    ad += gold[k + 3] != r.data[k + 3];
    if (gold[k + 3] == 255)
      ++opaque;
    else if (gold[k + 3])
      ++translucent;
    if (!gold[k + 3])
      continue;
    int tolerance = gold[k + 3] == 255 ? edgeTolerance : std::max(2, 255 / int(gold[k + 3]));
    for (int j = 0; j < 3; j++) {
      int d = std::abs(int(gold[k + j]) - r.data[k + j]);
      maxRGB = std::max(maxRGB, d);
      rd += d > tolerance;
    }
  }
  alphaDiff += ad;
  rgbDiff += rd;
  if (ad || rd)
    std::cerr << tag << " alpha=" << ad << " rgb=" << rd << "\n";
  check(ad == 0 && rd == 0, tag + " pixels (declared fractional-fill tolerance)");
}
int main() {
  try {
    std::ifstream manifest("reference/generation/manifest.txt");
    check(bool(manifest), "manifest");
    generation::Options o;
    std::string id;
    int planets = 0, bands = 0, plants = 0;
    while (manifest >> id >> o.seed >> o.width >> o.baseWidth >> o.air >> o.ground >> o.type) {
      generation::Planet p(o);
      std::ifstream in("reference/landscape-generation/" + id + ".bin", std::ios::binary);
      char magic[4];
      in.read(magic, 4);
      check(bool(in) && !std::memcmp(magic, "VYL1", 4), id + " header");
      check(readU32(in) == 27 && readU32(in) == p.plants.size(), id + " counts");
      for (int f = 0; f < 9; f++)
        for (int l = 0; l < 3; l++) {
          auto b = landscape::horizon(o.seed, o.width, f, l);
          check(int(readU32(in)) == b.cycles, id + " cycles");
          auto col = readU32(in);
          check(col == (uint32_t(b.bottom.r) << 16 | uint32_t(b.bottom.g) << 8 | b.bottom.b),
                id + " bottom");
          compare(in, b.image, id + " band " + std::to_string(f) + ":" + std::to_string(l), 2);
          ++bands;
        }
      for (auto &t : p.plants) {
        auto r = landscape::plant(t);
        compare(in, r, id + " plant " + std::to_string(plants) + " " + t.kind);
        if (t.kind == "hierba" || t.kind == "matorral" || t.kind == "liquen")
          for (int y = 0; y < r.h; y++)
            for (int x = 0; x < r.w; x++)
              check(landscape::plantHit(r, x - 11 + .5, y - 15 + .5) ==
                        (r.data[(size_t(y) * r.w + x) * 4 + 3] != 0),
                    "herb alpha mask");
        ++plants;
      }
      check(in.peek() == EOF, id + " eof");
      ++planets;
    }
    std::ifstream in("reference/landscape-generation/edges.bin", std::ios::binary);
    char magic[4];
    in.read(magic, 4);
    check(!std::memcmp(magic, "VYE1", 4) && readU32(in) == 108, "edges header");
    int edges = 0;
    for (auto kind : {"hierba", "matorral", "liquen", "hongo", "cristalillo", "hueso"})
      for (int x : {0, 8, 65520})
        for (double v : {0., .00001, .499999, .5, .500001, .999999}) {
          generation::Plant t;
          t.x = x;
          t.kind = kind;
          t.variant = v;
          compare(in, landscape::plant(t), std::string(kind) + " edge " + std::to_string(edges++));
        }
    check(in.peek() == EOF, "edges eof");
    for (auto args : {std::array<int, 3>{15, 0, 0},
                      {2049, 0, 0},
                      {256, -1, 0},
                      {256, 9, 0},
                      {256, 0, -1},
                      {256, 0, 3}}) {
      bool rejected = false;
      try {
        landscape::horizon(0, args[0], args[1], args[2]);
      } catch (const std::runtime_error &) {
        rejected = true;
      }
      check(rejected, "invalid horizon rejected");
    }
    constexpr int artIDs[] = {BIO_TEMPLATE,  BIO_DESERT,  BIO_TUNDRA,  BIO_VOLCANIC,
                              BIO_CRYSTAL,   BIO_BARREN,  BIO_PRAIRIE, BIO_HOT_WASTE,
                              BIO_ICE_WASTE, BIO_REGOLITH};
    for (int i = 0; i < 10; i++)
      for (bool moon : {false, true})
        for (auto type : {"normal", "scorched", "frozen"})
          check(landscape::familyOfArt(artIDs[i], moon, type) ==
                    landscape::familyOf(generation::Biome(i), moon, type),
                "Strata IDs are not generation enums");
    constexpr int map[] = {1, 2, 4, 3, 5, 6, 0, 3, 5, 6};
    for (int i = 0; i < 10; ++i) {
      check(landscape::familyOf(generation::Biome(i), false, "normal") == map[i], "biome family");
      check(landscape::familyOf(generation::Biome(i), true, "scorched") == 7, "hot moon");
      check(landscape::familyOf(generation::Biome(i), true, "frozen") == 8, "ice moon");
      check(landscape::familyOf(generation::Biome(i), true, "normal") == 6, "regolith moon");
    }
    for (int f = 0; f < 9; ++f) {
      auto b = landscape::horizon(12345, 256, f, 2);
      check(b.image.data == landscape::horizon(12345, 256, f, 2).image.data, "repeat determinism");
      check(b.image.data != landscape::horizon(54321, 256, f, 2).image.data, "seed affects art");
      for (double camera : {-8192., -4096., 0., 4096., 8192.})
        check(jr((wrap(camera, 4096.) / 4096.) * b.cycles * b.image.w) % b.image.w == 0,
              "periodic parallax phase");
    }
    check(!landscape::plantHit(Raster(23, 17), -100, -100), "mask bounds");
    std::cout << "PASS landscape " << checks << " checks; " << planets << " planets, " << bands
              << " bands, " << plants << " plants + " << edges << " edges; " << pixels
              << " pixels (" << opaque << " opaque, " << translucent
              << " translucent), alpha differences=" << alphaDiff
              << ", out-of-tolerance RGB=" << rgbDiff << ", exact pixels=" << exactPixels
              << ", differing pixels=" << differingPixels << ", max RGB=" << maxRGB << "\n";
  } catch (const std::exception &e) {
    std::cerr << "FAIL " << e.what() << "\n";
    return 1;
  }
}

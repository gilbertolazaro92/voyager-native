#include "../src/save_repository.hpp"
#include "../src/ship_art.hpp"
#include <iostream>
#include <sstream>
#include <zlib.h>
using namespace vy;
uint64_t checks = 0;
void check(bool b, const std::string &s) {
  ++checks;
  if (!b)
    throw std::runtime_error(s);
}
std::string unzip(const char *path) {
  auto f = gzopen(path, "rb");
  check(bool(f), "open oracle");
  std::string s;
  char b[32768];
  int n;
  while ((n = gzread(f, b, sizeof b)) > 0)
    s.append(b, n);
  check(n == 0 && gzclose(f) == Z_OK, "gzip read");
  return s;
}
void close(double a, double b, const std::string &s) {
  check(std::abs(a - b) <= 1e-10 * std::max({1., std::abs(a), std::abs(b)}), s);
}
int main(int argc, char **argv) {
  try {
    generation::Planet planet;
    World base = planet.world;
    Player eva;
    eva.spawn(base);
    SaveMeta meta;
    meta.identity = identify(planet);
    meta.inventory = Inventory{};
    meta.cargoHold = Inventory(32);
    meta.timestamp = 123456;
    double berth = ship::berth(base, planet.trees, base.spawnX + 6 * TILE);
    if (argc == 4 && std::string(argv[1]) == "--fixture") {
      auto w = base;
      if (std::string(argv[3]) == "dug") {
        // Excavation can change the future best berth, never a saved stationary ship's x.
        for (int col = int(std::floor((berth - 112) / 16));
             col <= int(std::floor((berth + 112) / 16)); col++) {
          int x = wrapi(col, w.cols), top = int(w.surfaceAt((x + .5) * 16) / 16);
          for (int y = top; y < std::min(w.rows - 1, top + 8); y++)
            w.mine(x, y);
        }
      }
      eva.x = ship::foot(w, berth);
      eva.y = w.span(eva.x - eva.w / 2, eva.x + eva.w / 2);
      eva.onGround = true;
      meta.surfaceShipX = berth;
      meta.cameraX = eva.x - 210;
      meta.cameraY = eva.y - 182;
      meta.inventory->add(6, 32);
      int bag[5];
      for (int i = 0; i < 5; i++)
        bag[i] = meta.inventory->count(bagItemIds[i]);
      savePrototype(argv[2], w, eva, bag, &meta);
      return 0;
    }
    auto original = base.tiles;
    auto originalSurface = base.surface;
    auto at = ship::berth(base, planet.trees, base.spawnX + 6 * TILE);
    check(base.tiles == original && base.surface == originalSurface,
          "berth must not flatten or mutate terrain");
    close(at, berth, "deterministic berth");
    meta.surfaceShipX = .125;
    int bag[5] = {};
    auto raw = serializePrototype(base, eva, bag, &meta);
    auto record = parsePrototype(raw);
    check(record.version == 7 && record.meta.surfaceShipX && *record.meta.surfaceShipX == .125,
          "v7 preserves exact x independent of berth");
    auto bank = decodeBank(encodeBank({{raw, meta.timestamp, 0}}, true), true);
    check(bank[0].raw == raw, "v7 bank exact");
    auto resign = [](std::string s) {
      s.resize(s.rfind("CHECKSUM "));
      return s + "CHECKSUM " + std::to_string(saveChecksum(s)) + "\n";
    };
    auto field = raw.find("SHIP7 outside ");
    auto end = raw.find('\n', field);
    for (auto repl :
         {std::string("SHIP7 ready 0.125"), std::string("SHIP7 outside -1"),
          std::string("SHIP7 outside nan"), std::string("SHIP7 outside inf"),
          std::string("SHIP7 outside 4096"), std::string("SHIP7 outside"),
          std::string("SHIP7 outside 0.125 extra"), std::string("WRONG outside 0.125")}) {
      auto bad = raw;
      bad.replace(field, end - field, repl);
      bool rejected = false;
      try {
        parsePrototype(resign(bad));
      } catch (...) {
        rejected = true;
      }
      check(rejected, "invalid surface record must reject even resigned");
    }
    for (double x : {-1., double(INFINITY), std::nan(""), base.width()}) {
      meta.surfaceShipX = x;
      bool rejected = false;
      try {
        serializePrototype(base, eva, bag, &meta);
      } catch (...) {
        rejected = true;
      }
      check(rejected, "invalid ship writer");
    }
    meta.surfaceShipX = .125;
    auto root =
        std::filesystem::temp_directory_path() / ("voyager-ship-" + std::to_string(getpid()));
    std::filesystem::remove_all(root);
    std::filesystem::create_directories(root);
    SaveRepository repo;
    repo.init(root);
    repo.save(0, base, eva, bag, meta);
    repo.save(3, base, eva, bag, meta, false, true);
    for (int index : {0, 3})
      check(readPrototype(repo.path(index)).meta.surfaceShipX == meta.surfaceShipX,
            "manual/auto ship anchor");
    std::filesystem::remove_all(root);
    std::istringstream input(unzip("reference/ship-surface-1.6.7/geometry.gz"));
    std::string line;
    int count = 0;
    while (std::getline(input, line)) {
      std::istringstream row(line);
      World w;
      row >> w.cols >> w.rows;
      w.surface.resize(w.cols);
      for (auto &y : w.surface)
        row >> y;
      int n;
      row >> n;
      std::vector<generation::Tree> trees(n);
      for (auto &t : trees)
        row >> t.x >> t.cut;
      ship::Reservations reserve;
      int has;
      double x;
      row >> has >> x;
      if (has)
        reserve.habitation = x;
      double lead;
      row >> has >> x >> lead;
      if (has)
        reserve.beacon = ship::Beacon{x, lead};
      row >> n;
      for (int i = 0; i < n; i++) {
        int lab;
        row >> x >> lab;
        reserve.ruins.push_back({x, bool(lab)});
      }
      double near, want;
      row >> near >> want;
      double at = ship::berth(w, trees, near, reserve);
      close(at, want, "berth " + std::to_string(count));
      auto p = ship::pose(w, at);
      for (double value : {p.y, ship::skid(w, at, -1), ship::skid(w, at, 1), ship::foot(w, at),
                           ship::footY(w, at), p.legL, p.legR, p.anchorL, p.anchorR}) {
        row >> want;
        close(value, want, "support/anchor");
      }
      for (auto &a : p.deck)
        for (auto value : a) {
          row >> want;
          close(value, want, "deck");
        }
      check(bool(row), "geometry row");
      count++;
    }
    check(count == 2400, "2400 geometry cases");
    auto inputArt = std::ifstream("reference/ship-surface-1.6.7/art.txt");
    auto gz = gzopen("reference/ship-surface-1.6.7/rgba.gz", "rb");
    check(bool(gz), "art oracle");
    int art = 0;
    uint64_t diffs[2] = {}, pixels[2] = {};
    int maxError[2] = {};
    int alphaMax = 0, compositeMax = 0;
    uint64_t miniDifferentPixels = 0;
    while (std::getline(inputArt, line)) {
      std::istringstream row(line);
      double time;
      ship::GroundPose p;
      row >> time >> p.legL >> p.legR >> p.anchorL >> p.anchorR;
      for (auto &a : p.deck)
        row >> a[0] >> a[1];
      check(bool(row), "art row");
      for (int sc = 0; sc < 2; sc++) {
        auto native = ship::render(p, time != 0, 320, 640, 140, 120, sc ? .8 : 1);
        std::vector<uint8_t> want(native.data.size());
        check(gzread(gz, want.data(), want.size()) == int(want.size()), "read RGBA");
        for (size_t i = 0; i < want.size(); i++) {
          if (want[i] != native.data[i]) {
            diffs[sc]++;
            maxError[sc] = std::max(maxError[sc], std::abs(int(want[i]) - native.data[i]));
          }
          pixels[sc]++;
        }
        if (sc) {
          for (size_t j = 0; j < want.size(); j += 4) {
            bool diff = false;
            int da = native.data[j + 3], sa = want[j + 3];
            alphaMax = std::max(alphaMax, std::abs(da - sa));
            for (int k = 0; k < 4; k++)
              diff |= want[j + k] != native.data[j + k];
            miniDifferentPixels += diff;
            for (int bg : {0, 32, 255})
              for (int k = 0; k < 3; k++) {
                int a = jr((native.data[j + k] * da + bg * (255 - da)) / 255.),
                    b = jr((want[j + k] * sa + bg * (255 - sa)) / 255.);
                compositeMax = std::max(compositeMax, std::abs(a - b));
              }
          }
        }
        if (art == 0) {
          std::ofstream f(sc ? "qa/ship-native-mini.rgba" : "qa/ship-native.rgba",
                          std::ios::binary);
          f.write((char *)native.data.data(), native.data.size());
          std::ofstream g(sc ? "qa/ship-original-mini.rgba" : "qa/ship-original.rgba",
                          std::ios::binary);
          g.write((char *)want.data(), want.size());
        }
      }
      art++;
    }
    char b;
    check(gzread(gz, &b, 1) == 0 && gzclose(gz) == Z_OK, "no extra art");
    check(art == 96, "96 art cases");
    std::cout << "ART byte diffs1=" << diffs[0] << " max=" << maxError[0] << " diffs.8=" << diffs[1]
              << " max=" << maxError[1] << " RGBA bytes/sc=" << pixels[0] << '\n';
    check(diffs[0] == 0, "ground art1x must match original");
    std::cout << "Miniature original Canvas raster bounds: alpha=" << alphaMax
              << " compositeRGB=" << compositeMax << " differentPixels=" << miniDifferentPixels
              << '\n';
    check(alphaMax <= 5 && compositeMax <= 5, "miniature Canvas raster bound");
    std::cout << "PASS " << checks << " ship surface checks " << sizeof(void *) * 8
              << "-bit; geometry=" << count << " art=" << art << "x2. Not boarding/flight.\n";
  } catch (const std::exception &e) {
    std::cerr << "FAIL ship surface: " << e.what() << '\n';
    return 1;
  }
}

#include "../src/state.hpp"
#include "../src/world_generation.hpp"
#include <chrono>
#include <filesystem>
#include <iomanip>
#include <iostream>
using namespace vy;
int checks = 0;
size_t total = 0;
void check(bool b, const std::string &s) {
  checks++;
  if (!b)
    throw std::runtime_error(s);
}
int main(int argc, char **argv) {
  bool dump = argc == 2 && std::string(argv[1]) == "--dump";
  try {
    std::ifstream noise("reference/generation/noise.txt");
    check(bool(noise), "noise vectors");
    std::string op;
    double x, y, seed, expected, maxError = 0;
    while (noise >> op >> x >> y >> seed >> expected) {
      double actual = op == "noise1" ? generation::noise1(x, seed)
                      : op == "fbm1" ? generation::fbm1(x, seed, 5, 2.1, .5)
                                     : generation::fbm2(x, y, seed, 5, 2.1, .5);
      maxError = std::max(maxError, std::abs(actual - expected));
      check(std::abs(actual - expected) <= 2e-14, "original " + op);
    }
    std::ifstream list("reference/generation/manifest.txt");
    check(bool(list), "planet manifest");
    std::string id;
    generation::Options o;
    int planets = 0;
    auto start = std::chrono::steady_clock::now();
    while (list >> id >> o.seed >> o.width >> o.baseWidth >> o.air >> o.ground >> o.type) {
      generation::Planet p(o);
      World expected;
      expected.load("reference/generation/" + id + ".bin");
      check(p.world.seed == expected.seed && p.world.cols == expected.cols &&
                p.world.rows == expected.rows,
            id + " dimensions");
      size_t mismatch = 0;
      for (size_t i = 0; i < expected.tiles.size(); i++)
        mismatch += expected.tiles[i] != p.world.tiles[i];
      check(mismatch == 0, id + " tiles differ " + std::to_string(mismatch));
      total += expected.tiles.size();
      if (dump) {
        std::filesystem::create_directories("qa/generated");
        std::ofstream raw("qa/generated/" + id + ".tiles", std::ios::binary);
        raw.write(reinterpret_cast<const char *>(p.world.tiles.data()), p.world.tiles.size());
        check(bool(raw), "native map dump");
      }
      check(p.world.original == expected.tiles, id + " pristine original");
      check(p.world.surface == expected.surface, id + " float32 surface exact");
      check(p.world.spawnX == expected.spawnX && p.world.spawnY == expected.spawnY,
            id + " spawn exact");
      std::ifstream meta("reference/generation/" + id + ".txt");
      std::string name;
      int sea, spawn, sterile;
      meta >> name >> sea >> spawn >> sterile;
      check(p.name == name && p.sea == sea && p.spawnTile == spawn && p.sterile == bool(sterile),
            id + " name/sea/spawn/type");
      for (int x = 0; x < o.width; x++) {
        int height;
        std::string biome, band;
        meta >> height >> biome >> band;
        check(p.heights[x] == height && biome == generation::biomeNames[p.biomes[x]] &&
                  band == generation::bandNames[p.bands[x]],
              id + " profile/biome/band");
        check(std::abs(p.heights[x] - p.heights[wrapi(x + 1, o.width)]) <= 2,
              id + " traversable seam");
        check(p.world.surfaceAt((x + .5) * 16) == p.world.surfaceAt((x + .5) * 16 + o.width * 16),
              id + " cylindrical surface");
      }
      size_t trees;
      meta >> trees;
      check(p.trees.size() == trees, id + " tree count");
      for (auto &t : p.trees) {
        int x, y, blocks, h, w, cut, phase, planted;
        double v, time;
        std::string kind;
        meta >> x >> y >> kind >> blocks >> h >> w >> v >> cut >> phase >> time >> planted;
        check(t.x == x && t.y == y && t.kind == kind && t.blocks == blocks && t.height == h &&
                  t.width == w && t.variant == v && t.cut == cut && t.phase == phase &&
                  t.time == time && t.planted == planted,
              id + " tree exact");
      }
      size_t plants;
      meta >> plants;
      check(p.plants.size() == plants, id + " plant count");
      for (auto &t : p.plants) {
        int x, y, cut;
        double v;
        std::string kind, drop;
        meta >> x >> y >> kind >> drop >> v >> cut;
        check(t.x == x && t.y == y && t.kind == kind && (t.drop.empty() ? "-" : t.drop) == drop &&
                  t.variant == v && t.cut == cut,
              id + " plant exact");
      }
      check(bool(meta), id + " complete oracle");
      check(p.world.tiles == generation::Planet(o).world.tiles, id + " deterministic repeat");
      planets++;
    }
    check(planets == 44, "expected 44 generation cases");
    World fixture;
    fixture.load("assets/world.bin");
    auto native = generation::initialWorld();
    check(native.tiles == fixture.tiles && native.surface == fixture.surface &&
              native.spawnX == fixture.spawnX && native.spawnY == fixture.spawnY,
          "runtime initial world identical to old fixture");
    auto old = readPrototype("reference/native-save-from-0.7.vyn");
    check(old.version == 2, "actual previous release fixture v2");
    Player legacy;
    legacy.spawn(native);
    int legacyBag[5]{};
    applyPrototype(old, native, legacy, legacyBag);
    check(legacy.x == old.x && legacy.y == old.y, "load actual 0.7 save over generated baseline");
    check(native.tiles == fixture.tiles, "old unmined save retains generated terrain");
    check(generation::signature(fixture) == generation::INITIAL_WORLD_FNV1A64,
          "original default fingerprint");
    auto corrupt = fixture;
    corrupt.tiles[0] ^= 1;
    check(generation::signature(corrupt) != generation::INITIAL_WORLD_FNV1A64,
          "baseline mismatch detected");
    // Existing native v2 format retains edits on top of regenerated pristine terrain.
    Player player;
    player.spawn(native);
    int bag[5]{};
    native.mine(20, int(native.surface[20] / 16));
    auto bytes = serializePrototype(native, player, bag);
    World regenerated = generation::initialWorld();
    Player other;
    other.spawn(regenerated);
    applyPrototype(parsePrototype(bytes), regenerated, other, bag);
    check(regenerated.tiles == native.tiles, "saved terrain edits over generated baseline");
    check(regenerated.original == fixture.tiles, "load keeps generated pristine baseline");
    for (auto bad : {generation::Options{1, 0, 0, 150, 84, "normal"},
                     generation::Options{1, 2049, 0, 150, 84, "normal"},
                     generation::Options{1, 256, 256, 31, 84, "normal"},
                     generation::Options{1, 256, 256, 150, 257, "normal"},
                     generation::Options{1, 256, 256, 150, 84, "unknown"}}) {
      bool failed = false;
      try {
        generation::Planet p(bad);
      } catch (...) {
        failed = true;
      }
      check(failed, "unsupported options rejected");
    }
    double seconds =
        std::chrono::duration<double>(std::chrono::steady_clock::now() - start).count();
    std::cout << "PASS " << checks << " generation checks, " << sizeof(void *) * 8 << "-bit; "
              << planets << " original planets, " << total
              << " tiles (0 mismatches), exact profiles/biomes/bands/spawn/initial vegetation. "
                 "Noise max error="
              << maxError << "; host-only suite seconds=" << seconds
              << ". No hardware performance claim.\n";
    return 0;
  } catch (const std::exception &e) {
    std::cerr << "Generation: " << e.what() << '\n';
    return 1;
  }
}

#include "../src/save_repository.hpp"
#include <iostream>
using namespace vy;
int checks = 0, planets = 0;
size_t tiles = 0;
void check(bool value, const std::string &label) {
  ++checks;
  if (!value)
    throw std::runtime_error(label);
}
template <class F> void rejects(F f, const char *label) {
  bool rejected = false;
  try {
    f();
  } catch (const std::exception &) {
    rejected = true;
  }
  check(rejected, label);
}
int main() {
  auto root =
      std::filesystem::path("qa") / (sizeof(void *) == 4 ? "planet-save32" : "planet-save64");
  try {
    std::filesystem::remove_all(root);
    std::filesystem::create_directories(root);
    std::ifstream manifest("reference/generation/manifest.txt");
    check(bool(manifest), "manifest");
    std::string name;
    generation::Options options;
    std::vector<BankEntry> exported;
    while (manifest >> name >> options.seed >> options.width >> options.baseWidth >> options.air >>
           options.ground >> options.type) {
      generation::Planet planet(options);
      auto id = identify(planet);
      World world = planet.world;
      Player player;
      player.spawn(world);
      int bag[] = {1, 2, 3, 4, 5};
      SaveMeta meta;
      meta.identity = id;
      meta.timestamp = 1000 + planets;
      meta.clock = 123.875;
      meta.played = 456.25;
      meta.cameraX = player.x - 240;
      meta.cameraY = player.y - 182;
      meta.thumb.assign(53 * 30 * 3, uint8_t(planets));
      int edits = 0;
      for (int y = 0; y < world.rows && edits < 5; ++y)
        for (int x = 0; x < world.cols && edits < 5; ++x)
          if (world.at(x, y) != 0 && world.at(x, y) != 9) {
            world.mine(x, y);
            ++edits;
          }
      auto raw = serializePrototype(world, player, bag, &meta);
      auto record = parsePrototype(raw);
      check(record.version == 4 && record.meta.identity.terrain == id.terrain, "v4 identity");
      check(record.meta.identity.options.type == options.type &&
                record.meta.identity.options.baseWidth == options.baseWidth,
            "recipe dimensions/type");
      validatePlayable(record);
      auto generated = planetForRecord(record);
      World restored = generated.world;
      Player other;
      other.spawn(restored);
      int items[5]{};
      SaveMeta got;
      applyPrototype(record, restored, other, items, &got);
      check(restored.tiles == world.tiles && restored.original == world.original &&
                restored.surface == world.surface,
            "exact base/edits/surface roundtrip");
      check(other.x == player.x && other.y == player.y && other.fuel == player.fuel &&
                std::equal(bag, bag + 5, items),
            "EVA/bag");
      check(got.identity.terrain == id.terrain && got.thumb == meta.thumb &&
                got.cameraX == meta.cameraX && got.cameraY == meta.cameraY &&
                got.clock == meta.clock && got.played == meta.played,
            "session metadata");
      auto bad = record;
      bad.meta.identity.terrain ^= 1;
      rejects([&] { validatePlayable(bad); }, "regeneration fingerprint mismatch");
      bad = record;
      bad.meta.identity.options.type = "unknown";
      rejects([&] { validatePlayable(bad); }, "unknown planet type");
      bad = record;
      bad.meta.identity.options.width += 1;
      rejects([&] { validatePlayable(bad); }, "different width/base");
      bad = record;
      bad.meta.identity.options.air += 1;
      rejects([&] { validatePlayable(bad); }, "different height/base");
      bad = record;
      bad.meta.identity.revision = 2;
      rejects([&] { validatePlayable(bad); }, "future generator revision");
      bad = record;
      bad.meta.identity.options.baseWidth = 0;
      rejects([&] { validatePlayable(bad); }, "unsupported base width");
      auto old = restored.tiles;
      double x = other.x;
      int item = items[0];
      bad = record;
      bad.y = world.height() - 1;
      rejects([&] { applyPrototype(bad, restored, other, items); }, "bad placement");
      check(restored.tiles == old && other.x == x && items[0] == item, "failed apply is atomic");
      SaveMeta invalid = meta;
      invalid.identity.terrain ^= 123;
      rejects([&] { serializePrototype(world, player, bag, &invalid); },
              "write wrong identity rejected");
      auto corrupt = raw;
      corrupt[corrupt.find("META2 ") + 6] = '9';
      rejects([&] { parsePrototype(corrupt); }, "checksum covers session");
      if (planets == 0 || planets == 8 || planets == 32)
        exported.push_back({raw, meta.timestamp, 0});
      ++planets;
      tiles += world.tiles.size();
    }
    check(planets == 44, "44 roundtrips");
    check(exported.size() == 3, "different planet bank fixtures");
    auto bank = encodeBank(exported, true);
    auto rows = decodeBank(bank, true);
    for (const auto &e : rows)
      validatePlayable(parsePrototype(e.raw));
    SaveRepository repo;
    repo.init(root);
    World unused;
    auto ids = repo.importEntries(rows, unused, repo.bankRaw);
    check(ids == std::vector<int>({4, 5, 6}), "mixed planets import atomically");
    for (int i = 0; i < 3; ++i) {
      auto r = parsePrototype(rows[i].raw);
      check(repo.slots[4 + i].seed == r.seed &&
                repo.slots[4 + i].planetName == generation::randomName(r.seed),
            "slot identity labels");
    }
    auto before = repo.bankRaw;
    repo.erase(6, true);
    before = repo.bankRaw;
    auto broken = exported[2];
    auto r = parsePrototype(broken.raw);
    auto at = broken.raw.find("PLANET3 1 ");
    broken.raw.replace(at, 10, "PLANET3 9 ");
    rejects([&] { repo.importEntries({broken}, unused, repo.bankRaw); }, "bad incoming recipe");
    check(before == repo.bankRaw, "bank unchanged on failure");
    auto active = planetForRecord(parsePrototype(exported[0].raw));
    Player player;
    player.spawn(active.world);
    int bag[5]{};
    auto meta = parsePrototype(exported[0].raw).meta;
    repo.save(0, active.world, player, bag, meta);
    check(repo.slots[0].valid && repo.slots[0].version == 4, "manual v4");
    repo.save(3, active.world, player, bag, meta, false, true);
    check(repo.slots[3].seed == active.options.seed, "auto retains planet identity");
    auto standalone = root / "native.vyn";
    atomicWrite(standalone, repo.rawRecord(0));
    check(inspectExchange(standalone)[0].timestamp == repo.slots[0].timestamp,
          "standalone v4 timestamp");
    auto out = repo.exportEntries({0, 4, 5});
    check(decodeBank(encodeBank(out, true), true).size() == 3, "mixed local/import export");
    uint32_t seed = 0;
    for (const char *v : {"-1", "4294967296", "1.5", "", "0x10", "NaN", " 12"})
      rejects(
          [&] {
            if (!parseSeed(v, seed))
              throw std::runtime_error("bad");
          },
          "strict seed text");
    check(parseSeed("4294967295", seed) && seed == 4294967295u && parseSeed("0", seed) && seed == 0,
          "full uint32 seeds");
    Config cfg;
    cfg.seed = 4294967295u;
    saveConfig(cfg, root / "settings.txt");
    check(loadConfig(root / "settings.txt").seed == cfg.seed, "seed preference");
    std::filesystem::remove_all(root);
    std::cout << "PASS " << checks << " planet identity/save checks, " << sizeof(void *) * 8
              << "-bit; " << planets << " full recipe/base/mined terrain/session roundtrips over "
              << tiles
              << " tiles; mixed-planet local/imported/auto/exchange, checksum/fingerprint/revision "
                 "and failure isolation. Native v4, not galaxy/travel.\n";
  } catch (const std::exception &e) {
    std::cerr << "Planet save: " << e.what() << '\n';
    return 1;
  }
}

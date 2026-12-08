#include "../src/harvest.hpp"
#include "../src/pack_ui.hpp"
#include "../src/save_repository.hpp"
#include <iostream>
#include <sstream>
#include <zlib.h>
using namespace vy;
uint64_t checks = 0;
void check(bool ok, const std::string &s) {
  ++checks;
  if (!ok)
    throw std::runtime_error(s);
}
std::string unzip(const char *name) {
  auto f = gzopen(name, "rb");
  check(bool(f), name);
  std::string out;
  char b[32768];
  int n;
  while ((n = gzread(f, b, sizeof b)) > 0)
    out.append(b, n);
  int status = gzclose(f);
  check(n == 0 && status == Z_OK, "gzip");
  return out;
}
std::string resign(std::string s) {
  auto i = s.rfind("CHECKSUM ");
  s.resize(i);
  return s + "CHECKSUM " + std::to_string(saveChecksum(s)) + "\n";
}
int main(int argc, char **argv) {
  try {
    if (argc == 4 && std::string(argv[1]) == "--fixture") {
      generation::Planet planet;
      Player p;
      p.spawn(planet.world);
      Inventory v;
      if (std::string(argv[3]) == "full")
        v.add(7, 1024);
      else {
        v.slots[0] = {6, 63, true};
        v.slots[1] = {6, 1, false};
        v.slots[2] = {7, 64, false};
        v.slots[3] = {2, 5, true};
      }
      SaveMeta meta;
      meta.identity = identify(planet);
      meta.timestamp = 123456;
      meta.inventory = v;
      meta.cameraX = p.x - 240;
      meta.cameraY = p.y - 182;
      int counts[5];
      for (int i = 0; i < 5; ++i)
        counts[i] = v.count(bagItemIds[i]);
      savePrototype(argv[2], planet.world, p, counts, &meta);
      return 0;
    }
    std::istringstream in(unzip("reference/inventory-1.6.7/operations.gz"));
    std::string line;
    std::array<Inventory, 2> bags;
    int steps = 0, size = 0;
    while (std::getline(in, line)) {
      std::istringstream row(line);
      if (line.rfind("CASE ", 0) == 0) {
        std::string tag;
        row >> tag >> size;
        bags = {Inventory(size), Inventory(size)};
        continue;
      }
      int which, op, id, from, to, protect, en, result;
      std::string qs;
      row >> which >> op >> id >> from >> to >> qs >> protect >> en >> result;
      double qty = std::stod(qs);
      auto &b = bags[which];
      int ret = 0;
      if (op == 0)
        ret = b.add(id, qty, protect);
      if (op == 1)
        ret = b.remove(id, qty);
      if (op == 2)
        ret = b.move(from, to, qty);
      if (op == 3)
        ret = b.removeAt(from, id, qty);
      if (op == 4)
        ret = b.transferAt(from, bags[1 - which], qty);
      if (op == 5)
        ret = b.favorite(from);
      if (op == 6)
        b.organize(en);
      if (op == 7)
        ret = b.room(id, protect);
      check(ret == result, "operation return step " + std::to_string(steps));
      for (auto &bag : bags) {
        check(bag.valid(), "stack invariants");
        for (auto &s : bag.slots) {
          int item, n, fav;
          row >> item >> n >> fav;
          check(bool(row) && s.id == item && s.n == n && int(s.favorite) == fav,
                "slots step " + std::to_string(steps));
        }
      }
      for (int k = 0; k < 6; ++k) {
        int v;
        row >> v;
        check(v == (k < 2   ? bags[k].total()
                    : k < 4 ? bags[k - 2].used()
                            : int(bags[k - 4].full())),
              "aggregates");
      }
      check(bool(row), "parse");
      steps++;
    }
    check(steps == 54000, "oracle length");
    auto iconBytes = unzip("reference/inventory-1.6.7/icons.gz");
    size_t pos = 0;
    for (int id = 0; id < 18; ++id) {
      auto r = startup::PackUI::icon(id);
      auto scaled = startup::PackUI::scaledIcon(id);
      for (auto *im : {&r, &scaled})
        for (auto v : im->data) {
          check(v == uint8_t(iconBytes.at(pos)),
                "icon RGBA " + std::to_string(id) + " byte " + std::to_string(pos));
          ++pos;
        }
    }
    check(pos == iconBytes.size(), "icon bytes");
    // Partial stacks, favorites, no-stock pending moves and cancellation; native UI subset.
    Inventory bag;
    bag.add(6, 100);
    bag.favorite(0);
    auto original = bag;
    startup::PackUI ui;
    ui.show();
    ui.choose(bag, 0, true);
    check(bag == original && ui.pending == 0, "pending no debit");
    ui.mode = 1;
    ui.choose(bag, 2, true);
    check(bag.count(6) == 100 && bag.slots[2].n == 32 && bag.slots[2].favorite, "split protection");
    ui.selected = 2;
    ui.choose(bag, 2, true);
    auto before = bag;
    ui.close();
    check(bag == before, "close cancels no loss");
    ui.show();
    ui.command(bag, 303, true);
    check(bag.slots[0].favorite && bag.slots[2].favorite, "sort preserves favorites");
    // Full-pack admission: do not destroy a tile or lose a partial yield.
    World w;
    w.cols = 16;
    w.rows = 16;
    w.tiles.assign(256, 3);
    w.original = w.tiles;
    w.surface.resize(16);
    for (int x = 0; x < 16; ++x)
      w.refresh(x);
    Inventory full;
    check(full.add(7, 1024) == 1024 && full.full(), "full");
    auto oldTiles = w.tiles;
    check(!mineToInventory(w, full, {0, 0, 3}, 1) && w.tiles == oldTiles && full.total() == 1024,
          "full preserves tile");
    full.removeAt(0, 7, 1);
    check(mineToInventory(w, full, {0, 0, 3}, 1) == 3 && full.total() == 1024 && w.at(0, 0) == 0,
          "admit exact");
    w.tiles[1] = 15;
    full.removeAt(0, 7, 4);
    oldTiles = w.tiles;
    auto oldBag = full;
    check(!mineToInventory(w, full, {1, 0, 15}, 5) && w.tiles == oldTiles && full == oldBag,
          "partial different material no loss");
    full.slots[0] = {2, 60, false};
    oldBag = full;
    check(!mineToInventory(w, full, {1, 0, 15}, 5) && full == oldBag && w.tiles[1] == 15,
          "yield5 requires five places");
    full.slots[0].n = 59;
    check(mineToInventory(w, full, {1, 0, 15}, 5) == 15 && full.slots[0].n == 64,
          "yield5 committed");
    check(tileYield(15, "normal") == 5 && tileYield(14, "normal") == 2 &&
              tileYield(14, "scorched") == 4 && tileYield(14, "frozen") == 4,
          "planet yields");
    // v5 data preserves slot positions, favorites and all 18 item ids, not just mined groups.
    generation::Planet planet;
    Player p;
    p.spawn(planet.world);
    SaveMeta meta;
    meta.identity = identify(planet);
    meta.timestamp = 123456;
    meta.inventory = bag;
    int projection[5];
    auto rawFor = [&](Inventory v) {
      meta.inventory = v;
      for (int i = 0; i < 5; ++i)
        projection[i] = v.count(bagItemIds[i]);
      return serializePrototype(planet.world, p, projection, &meta);
    };
    for (int id = 0; id < 18; ++id) {
      Inventory v;
      v.slots[15] = {id, 64, true};
      auto raw = rawFor(v);
      auto r = parsePrototype(raw);
      check(r.version == 5 && r.meta.inventory && *r.meta.inventory == v, "v5 roundtrip");
      validatePlayable(r);
      auto bank = encodeBank({{raw, meta.timestamp, 0}}, true);
      check(!bank.empty(), "v5 exchange");
    }
    auto raw = rawFor(bag);
    for (auto change : {std::pair<std::string, std::string>{"PACK5 16", "PACK5 32"},
                        {"-1 0 0", "-1 1 0"},
                        {"6 32 1", "6 65 1"},
                        {"6 32 1", "99 32 1"},
                        {"6 32 1", "6 32 2"}}) {
      auto corrupt = raw;
      auto at = corrupt.find(change.first);
      check(at != std::string::npos, "corruption needle");
      corrupt.replace(at, change.first.size(), change.second);
      bool rejected = false;
      try {
        parsePrototype(resign(corrupt));
      } catch (...) {
        rejected = true;
      }
      check(rejected, "reject resigned invalid pack");
    }
    auto root = std::filesystem::temp_directory_path() /
                ("voyager-inventory-test-" + std::to_string(getpid()));
    std::filesystem::remove_all(root);
    std::filesystem::create_directories(root);
    SaveRepository repository;
    repository.init(root);
    repository.save(0, planet.world, p, projection, meta);
    repository.save(3, planet.world, p, projection, meta, false, true);
    for (int i : {0, 3}) {
      auto record = readPrototype(repository.path(i));
      check(record.version == 5 && record.meta.inventory && *record.meta.inventory == bag,
            "repository slots/favorites");
    }
    std::filesystem::remove_all(root);
    auto badProjection = projection[0];
    projection[0]++;
    bool rejected = false;
    try {
      serializePrototype(planet.world, p, projection, &meta);
    } catch (...) {
      rejected = true;
    }
    check(rejected, "projection disagreement rejected");
    projection[0] = badProjection;
    std::cout
        << "PASS " << checks << " inventory checks " << sizeof(void *) * 8
        << "-bit; 54000 original operations, 8/16/32 slots, 18 icons12/18px exact, capacity/yields "
           "and v5 slots/favorites corruption checks. UI/cargo/crafting not complete.\n";
  } catch (const std::exception &e) {
    std::cerr << "FAIL inventory: " << e.what() << '\n';
    return 1;
  }
}

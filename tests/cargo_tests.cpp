#include "../src/cargo.hpp"
#include "../src/pack_ui.hpp"
#include "../src/save_repository.hpp"
#include "../src/ship_surface.hpp"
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
std::string unzip(const char *p) {
  auto f = gzopen(p, "rb");
  check(bool(f), "open corpus");
  std::string s;
  char buf[32768];
  int n;
  while ((n = gzread(f, buf, sizeof buf)) > 0)
    s.append(buf, n);
  check(n == 0 && gzclose(f) == Z_OK, "gzip");
  return s;
}
double number(std::istream &in) {
  std::string t;
  in >> t;
  return std::stod(t);
}
void slots(std::istream &in, Inventory &v) {
  for (auto &a : v.slots) {
    int f;
    in >> a.id >> a.n >> f;
    a.favorite = f;
  }
  check(bool(in) && v.valid(), "oracle slots");
}
std::string resign(std::string s) {
  s.resize(s.rfind("CHECKSUM "));
  return s + "CHECKSUM " + std::to_string(saveChecksum(s)) + "\n";
}
int main(int argc, char **argv) {
  try {
    generation::Planet planet;
    Player player;
    player.spawn(planet.world);
    Inventory eva, hold(32);
    SaveMeta meta;
    meta.identity = identify(planet);
    meta.timestamp = 123456;
    if (argc == 4 && std::string(argv[1]) == "--fixture") {
      std::string type = argv[3];
      auto &w = planet.world;
      double shipX = ship::berth(w, planet.trees, w.spawnX + 6 * TILE);
      meta.surfaceShipX = shipX;
      if (type == "far")
        player.x = wrap(shipX + 600, w.width());
      else
        player.x = ship::foot(w, shipX);
      player.y = w.surfaceAt(player.x);
      player.onGround = true;
      eva.slots[0] = {6, 63, false};
      eva.slots[1] = {7, 50, true};
      eva.slots[2] = {6, 20, false};
      eva.slots[3] = {2, 10, false};
      hold.slots[0] = {6, 63, false};
      hold.slots[16] = {4, 12, true};
      hold.slots[31] = {10, 64, false};
      if (type == "full")
        for (auto &a : hold.slots)
          a = {6, 64, false};
      meta.inventory = eva;
      meta.cargoHold = hold;
      meta.cameraX = player.x - 240;
      meta.cameraY = player.y - 182;
      int bag[5];
      for (int i = 0; i < 5; i++)
        bag[i] = eva.count(bagItemIds[i]);
      savePrototype(argv[2], w, player, bag, &meta);
      return 0;
    }
    std::istringstream input(unzip("reference/cargo-1.6.7/operations.gz"));
    std::string line;
    int count = 0;
    while (std::getline(input, line)) {
      std::istringstream row(line);
      cargo::Context c;
      int inside, aboard, free, yard, d0;
      std::string op;
      row >> inside >> aboard >> free >> yard >> d0 >> c.phase >> c.width >> c.foot >> c.footY >>
          c.x >> c.y >> op;
      c.inside = inside;
      c.aboard = aboard;
      c.free = free;
      c.yard = yard;
      c.yardD0 = d0;
      double index = number(row), qty = number(row);
      Inventory a, b(32);
      slots(row, a);
      slots(row, b);
      std::string kind, dist, why;
      int deposit, withdraw, n, asked;
      std::string reason;
      row >> kind >> dist >> deposit >> withdraw >> reason >> n >> why >> asked;
      auto l = cargo::link(c);
      std::string at = "case " + std::to_string(count);
      check(l.kind == kind && l.deposit == bool(deposit) && l.withdraw == bool(withdraw) &&
                l.hasDistance == (dist != "null"),
            "link " + at);
      if (l.hasDistance) {
        double d = std::stod(dist);
        check(std::abs(l.distance - d) <= 1e-11 * std::max(1., d), "distance " + at);
      }
      check(cargo::reason(a, b, op, index, l) == (reason == "-" ? "" : reason), "reason " + at);
      int before = a.total() + b.total();
      auto r = cargo::execute(a, b, c, op, index, qty);
      check(r.n == n && r.why == (why == "-" ? "" : why) && r.hasAsked == (asked >= 0) &&
                (!r.hasAsked || r.asked == asked),
            "result " + at);
      Inventory wantA, wantB(32);
      slots(row, wantA);
      slots(row, wantB);
      check(a == wantA && b == wantB, "stock/favorites " + at);
      check(a.total() + b.total() == before, "conservation " + at);
      count++;
    }
    check(count == 24000, "case count");
    cargo::Context near;
    near.width = 1000;
    near.foot = 40;
    near.x = 200;
    near.y = 0;
    check(cargo::link(near).deposit, "10 tile inclusive");
    near.x += 1e-8;
    check(!cargo::link(near).deposit, "no rounded range");
    near.x = 40;
    eva.slots[0] = {6, 64, false};
    eva.slots[1] = {7, 32, true};
    hold.slots[0] = {6, 63, false};
    hold.slots[1] = {6, 1, true};
    hold.slots[31] = {10, 64, true};
    startup::PackUI ui;
    ui.show();
    auto initial = eva;
    ui.commandCargo(eva, hold, near, 300, true);
    check(eva == initial && ui.pending == 0, "pending no debit");
    ui.commandCargo(eva, hold, near, 304, true);
    check(eva == initial, "pending disallows send");
    ui.back();
    ui.mode = 1;
    ui.commandCargo(eva, hold, near, 304, true);
    check(eva.slots[0].n == 32 && hold.slots[0].n == 64 && hold.slots[2].n == 31 &&
              hold.slots[1].n == 1,
          "half actual transfer protects destination favorite");
    ui.commandCargo(eva, hold, near, -2, true);
    check(ui.ship, "cargo view");
    ui.commandCargo(eva, hold, near, 300, true);
    check(ui.pending < 0, "no rearrange outside");
    auto keep = hold;
    ui.commandCargo(eva, hold, near, 301, true);
    ui.commandCargo(eva, hold, near, 302, true);
    ui.commandCargo(eva, hold, near, 303, true);
    check(keep == hold, "no withdraw/favorite/sort outside");
    ui.commandCargo(eva, hold, near, -3, true);
    check(ui.page == 1 && ui.selected == 16, "page 2");
    ui.commandCargo(eva, hold, near, 115, true);
    check(ui.selected == 31 && ui.pending < 0, "slot31 read only");
    auto far = near;
    far.x = 400;
    ui.commandCargo(eva, hold, far, 301, true);
    check(!ui.ship && keep == hold, "lost access closes view without transfer");
    ui.view(true, 0, cargo::link(near), true);
    auto beforeStale = eva;
    ui.commandCargo(eva, hold, far, 302, true);
    check(eva == beforeStale && !ui.ship, "stale hold command cannot mutate EVA after access loss");
    // Serialization is strict even when attackers recalculate the checksum.
    meta.inventory = eva;
    meta.cargoHold = hold;
    int bag[5];
    for (int i = 0; i < 5; i++)
      bag[i] = eva.count(bagItemIds[i]);
    auto raw = serializePrototype(planet.world, player, bag, &meta);
    auto record = parsePrototype(raw);
    check(record.version == 6 && record.meta.cargoHold && *record.meta.cargoHold == hold &&
              *record.meta.inventory == eva,
          "v6 round trip");
    validatePlayable(record);
    auto bankBytes = encodeBank({{raw, meta.timestamp, 0}}, true);
    auto bankRows = decodeBank(bankBytes, true);
    check(bankRows.size() == 1 && bankRows[0].raw == raw &&
              *parsePrototype(bankRows[0].raw).meta.cargoHold == hold,
          "v6 bank exact cargo");
    for (int id = 0; id < 18; id++) {
      Inventory testHold(32);
      testHold.slots[31] = {id, 64, true};
      meta.cargoHold = testHold;
      auto r = parsePrototype(serializePrototype(planet.world, player, bag, &meta));
      check(r.meta.cargoHold && *r.meta.cargoHold == testHold, "all ids survive cargo slot31");
    }
    meta.cargoHold = hold;
    auto root =
        std::filesystem::temp_directory_path() / ("voyager-cargo-" + std::to_string(getpid()));
    std::filesystem::remove_all(root);
    std::filesystem::create_directories(root);
    SaveRepository repo;
    repo.init(root);
    repo.save(0, planet.world, player, bag, meta);
    repo.save(3, planet.world, player, bag, meta, false, true);
    for (int index : {0, 3})
      check(*readPrototype(repo.path(index)).meta.cargoHold == hold, "manual/auto cargo");
    std::filesystem::remove_all(root);
    auto reject = [&](std::string bad) {
      bool rejected = false;
      try {
        parsePrototype(resign(bad));
      } catch (...) {
        rejected = true;
      }
      check(rejected, "corruption accepted");
    };
    for (auto replacement :
         {std::string("CARGO6 16"), std::string("CARGO6 33"), std::string("BROKEN 32")}) {
      auto bad = raw;
      bad.replace(bad.find("CARGO6 32"), 9, replacement);
      reject(bad);
    }
    auto start = raw.find("CARGO6 32\n") + 10;
    auto end = raw.find('\n', start);
    for (auto replacement : {"6 65 0", "18 1 0", "-1 0 1", "-1 1 0", "6 0 0", "6 1 2", "6 -1 0",
                             "2147483648 1 0", "nan 1 0", "6 1.5 0"}) {
      auto bad = raw;
      bad.replace(start, end - start, replacement);
      reject(bad);
    }
    auto bad = raw;
    bad.erase(start, end - start + 1);
    reject(bad);
    bad = raw;
    bad.insert(start, "-1 0 0\n");
    reject(bad);
    meta.cargoHold = Inventory(16);
    bool rejected = false;
    try {
      serializePrototype(planet.world, player, bag, &meta);
    } catch (...) {
      rejected = true;
    }
    check(rejected, "wrong size writer");
    meta.cargoHold = hold;
    meta.cargoHold->slots[31].n = 65;
    rejected = false;
    try {
      serializePrototype(planet.world, player, bag, &meta);
    } catch (...) {
      rejected = true;
    }
    check(rejected, "invalid writer");
    // Surface anchor uses displayed ship location; not the unported berth search or boarding
    // system.
    auto c = cargo::surface(planet.world, planet.world.spawnX, player.x, player.y);
    check(c.foot == wrap(planet.world.spawnX - 76.8, planet.world.width()) &&
              c.footY == planet.world.span(c.foot - 8, c.foot + 8),
          "ground anchor");
    std::cout << "PASS " << checks << " cargo checks " << sizeof(void *) * 8 << "-bit; " << count
              << " original policy/operation cases; v6 strict slots and partial UI. No "
                 "cabin/flight claim.\n";
  } catch (const std::exception &e) {
    std::cerr << "FAIL cargo: " << e.what() << '\n';
    return 1;
  }
}

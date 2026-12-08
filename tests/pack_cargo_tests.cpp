#include "../src/pack_ui.hpp"
#include "../src/save_repository.hpp"
#include <iostream>
#include <sstream>
#include <zlib.h>
using namespace vy;
int checks = 0;
void check(bool b, const std::string &s) {
  ++checks;
  if (!b)
    throw std::runtime_error(s);
}
void slots(std::istream &in, Inventory &v) {
  for (auto &s : v.slots)
    in >> s.id >> s.n >> s.favorite;
  check(bool(in) && v.valid(), "valid oracle inventory");
}
int main(int argc, char **argv) {
  try {
    if (argc == 3 && std::string(argv[1]) == "--fixture") {
      generation::Planet planet;
      auto &w = planet.world;
      ship::Access access;
      access.x = ship::berth(w, planet.trees, w.spawnX + 6 * TILE);
      access.y = ship::floor(w, access.x);
      ship::Passenger p;
      p.putOnSurface(w, ship::foot(w, access.x));
      check(access.board(w, p), "fixture board");
      for (int i = 0; i < 600 && !access.seated(); ++i)
        access.step(w, p, 1. / 60);
      check(access.seated(), "fixture seated");
      SaveMeta meta;
      meta.identity = identify(planet);
      meta.surfaceShipX = access.x;
      meta.access = ship::AccessState::capture(access, p);
      meta.inventory = Inventory{};
      meta.inventory->slots[0] = {6, 63, true};
      meta.inventory->slots[1] = {7, 60, false};
      meta.cargoHold = Inventory(32);
      meta.cargoHold->slots[0] = {7, 11, false};
      meta.cargoHold->slots[16] = {6, 9, false};
      meta.cargoHold->slots[31] = {10, 13, true};
      meta.timestamp = 123456;
      meta.cameraX = p.x - 240;
      meta.cameraY = p.y - 182;
      int counters[5]{};
      for (int i = 0; i < 5; ++i)
        counters[i] = meta.inventory->count(bagItemIds[i]);
      savePrototype(argv[2], w, p, counters, &meta);
      return 0;
    }
    auto gz = gzopen("reference/pack-cargo-1.6.7/trace.gz", "rb");
    check(bool(gz), "open original pack trace");
    std::string text;
    char buf[32768];
    int n;
    while ((n = gzread(gz, buf, sizeof buf)) > 0)
      text.append(buf, n);
    check(n == 0 && gzclose(gz) == Z_OK, "trace gzip");
    std::istringstream input(text);
    std::string line;
    startup::PackUI ui;
    Inventory eva, hold(32);
    cargo::Context ctx;
    ctx.width = 4096;
    bool es = true;
    int steps = 0, episodes = 0;
    while (std::getline(input, line)) {
      std::istringstream row(line);
      std::string tag;
      row >> tag;
      if (tag == "INIT") {
        int cabin, spanish;
        row >> cabin >> spanish;
        es = spanish;
        ctx.aboard = cabin;
        ctx.free = !cabin;
        ctx.phase = cabin ? "ready" : "outside";
        slots(row, eva);
        slots(row, hold);
        ui.show();
        ++episodes;
      } else {
        int cmd, ship, page, selected, pending, pendingId, mode, exact, actions, action;
        row >> cmd >> ship >> page >> selected >> pending >> pendingId >> mode >> exact >>
            actions >> action;
        ui.commandCargo(eva, hold, ctx, cmd, es);
        auto at = " episode=" + std::to_string(episodes) + " step=" + std::to_string(steps) +
                  " command=" + std::to_string(cmd);
        check(ui.ship == bool(ship) && ui.page == page && ui.selected == selected &&
                  ui.pending == pending && ui.pendingId == pendingId && ui.mode == mode &&
                  ui.exact == exact && ui.actions == bool(actions) && ui.action == action,
              "original UI state" + at + " got=" + std::to_string(ui.ship) + "," +
                  std::to_string(ui.page) + "," + std::to_string(ui.selected) + "," +
                  std::to_string(ui.pending) + "," + std::to_string(ui.pendingId) + "," +
                  std::to_string(ui.mode) + "," + std::to_string(ui.exact) + "," +
                  std::to_string(ui.actions) + "," + std::to_string(ui.action) +
                  " expected=" + std::to_string(ship) + "," + std::to_string(page) + "," +
                  std::to_string(selected) + "," + std::to_string(pending) + "," +
                  std::to_string(pendingId) + "," + std::to_string(mode) + "," +
                  std::to_string(exact) + "," + std::to_string(actions) + "," +
                  std::to_string(action));
        Inventory a, b(32);
        slots(row, a);
        slots(row, b);
        check(eva == a && hold == b, "original inventory state" + at);
        ++steps;
      }
    }
    check(episodes == 32 && steps == 7680, "oracle coverage");
    generation::Planet planet;
    World w = planet.world;
    ship::Passenger p;
    ship::Access access;
    access.x = 100;
    for (const auto &phase : {"outside", "approach", "boarding", "closing", "ready", "landed",
                              "opening", "disembark", "flight"}) {
      access.phase = phase;
      auto c = cargo::ground(w, access, p);
      auto l = cargo::link(c);
      bool seated = phase == std::string("ready") || phase == std::string("landed");
      check(l.withdraw == seated, "only seated native access authorizes withdrawal");
      if (!access.free() && !seated)
        check(!l.deposit && l.kind == "ramp", "transitions deny link");
      access.mooredWreck = true;
      check(!cargo::link(cargo::ground(w, access, p)).withdraw, "no moored access");
      access.mooredWreck = false;
    }
    ctx.aboard = true;
    ctx.free = false;
    ctx.phase = "ready";
    eva = Inventory{};
    hold = Inventory(32);
    hold.slots[31] = {7, 63, true};
    hold.slots[0] = {6, 11, false};
    ui.show();
    ui.commandCargo(eva, hold, ctx, -2, true);
    ui.commandCargo(eva, hold, ctx, -3, true);
    ui.commandCargo(eva, hold, ctx, 115, true);
    auto initial = hold;
    ui.commandCargo(eva, hold, ctx, 201, true); // half of slot31
    ui.commandCargo(eva, hold, ctx, -3, true);
    check(ui.pending == 31 && hold == initial, "cross-page pending retained without debit");
    ui.commandCargo(eva, hold, ctx, 101, true);
    check(hold.slots[31].n == 31 && hold.slots[1] == ItemStack{7, 32, true} && hold.total() == 74,
          "cross-page protected half move");
    ui.commandCargo(eva, hold, ctx, 101, true); // begin move
    auto a = eva, b = hold;
    ui.commandCargo(eva, hold, ctx, 301, true);
    check(eva == a && hold == b && ui.pending == 1, "pending blocks withdrawal");
    ui.commandCargo(eva, hold, ctx, -1, true);
    check(ui.pending < 0 && eva == a && hold == b, "bank switch cancels without debit");
    ui.commandCargo(eva, hold, ctx, -2, true);
    ui.commandCargo(eva, hold, ctx, 101, true);
    ctx.phase = "outside";
    ctx.aboard = false;
    ctx.free = true;
    ui.commandCargo(eva, hold, ctx, 100, true);
    check(ui.pending < 0 && hold == b,
          "revoked cabin right cancels pending and prevents stale move");
    ctx.phase = "opening";
    ctx.free = false;
    ui.commandCargo(eva, hold, ctx, 302, true);
    check(!ui.ship && eva == a && hold == b, "lost link never redirects a hold mutation into EVA");
    ctx.phase = "ready";
    ctx.aboard = true;
    ui.show();
    ui.commandCargo(eva, hold, ctx, -2, true);
    ui.selected = 0;
    ui.mode = 0;
    for (auto &s : eva.slots)
      s = {6, 64, true};
    a = eva;
    b = hold;
    ui.commandCargo(eva, hold, ctx, 301, true);
    check(eva == a && hold == b, "protected destination capacity excluded");
    eva.slots[0] = {6, 62, false};
    ui.commandCargo(eva, hold, ctx, 301, true);
    check(eva.slots[0].n == 64 && hold.slots[0].n == 9 && ui.note.find("9") != std::string::npos,
          "partial withdrawal preserves remainder and reports it");
    b = hold;
    ui.selected = 31;
    ui.commandCargo(eva, hold, ctx, 301, true);
    check(hold == b, "favorite source cannot withdraw");
    ui.commandCargo(eva, hold, ctx, 303, true);
    check(hold.slots[31] == b.slots[31] && hold.slots[1] == b.slots[1],
          "sort keeps favorites in fixed slots across both pages");
    // Permission and pending state use the same predicate for buttons and execution.
    for (bool cabin : {false, true})
      for (bool spanish : {false, true}) {
        ctx.aboard = cabin;
        ctx.free = !cabin;
        ctx.phase = cabin ? "ready" : "outside";
        ui.show();
        ui.commandCargo(eva, hold, ctx, -2, spanish);
        ui.render(eva, spanish, &hold, cargo::link(ctx));
        for (auto &control : ui.controls)
          if (control.id >= 300)
            check(control.enabled ==
                      ui.actionReason(eva, hold, cargo::link(ctx), control.id).empty(),
                  "button/execution predicate agreement");
      }
    std::cout << "PASS " << checks << " pack/cargo UI checks " << sizeof(void *) * 8
              << "-bit; original episodes=" << episodes << " steps=" << steps
              << "; cross-page/pending/revocation/partial/protected capacity.\n";
  } catch (const std::exception &e) {
    std::cerr << "FAIL pack cargo: " << e.what() << '\n';
    return 1;
  }
}

#define main voyager_application_entry
#include "../src/main.cpp"
#undef main
int main() {
  try {
    auto root =
        std::filesystem::temp_directory_path() / ("voyager-heat-" + std::to_string(getpid()));
    std::filesystem::create_directories(root);
    setenv("XDG_DATA_HOME", root.c_str(), 1);
    setenv("XDG_CONFIG_HOME", root.c_str(), 1);
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_GAMECONTROLLER))
      throw std::runtime_error(SDL_GetError());
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 1);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 4);
    auto win =
        SDL_CreateWindow("Thermoxite QA", 0, 0, 960, 540, SDL_WINDOW_OPENGL | SDL_WINDOW_HIDDEN);
    auto gl = SDL_GL_CreateContext(win);
    if (!gl)
      throw std::runtime_error(SDL_GetError());
    int checks = 0, frames = 0;
    auto check = [&](bool b, const char *s) {
      ++checks;
      if (!b)
        throw std::runtime_error(s);
    };
    {
      App a;
      a.win = win;
      a.ink.init("assets");
      a.front.init("assets", true);
      a.config.planetType = "scorched";
      a.newGame();
      a.front.nav.page = startup::Page::Game;
      a.front.nav.visible = true;
      a.blockGameInput = false;
      auto frame = [&]() {
        a.render(-1);
        ++frames;
        check(glGetError() == GL_NO_ERROR, "GL1.4");
      };
      check(a.heatVeins.enabled && a.heatVeins.veins.size() == 24, "new local scorched geology");
      auto original = a.world.original;
      auto q = a.heatVeins.veins.front();
      double x = (q.tx + .5) * 16, y = q.ty * 16;
      auto spawn = static_cast<vy::Player>(a.player);
      a.player.x = x - 16;
      a.player.y = y;
      a.player.facing = 1;
      a.player.onGround = true;
      a.cameraX = x - 200;
      a.cameraY = y - 170;
      frame();
      auto facet = vy::heat::facet(a.world, a.heatVeins, x, y - 6);
      check(bool(facet), "facet exposed");
      // Real App tool path, pointer above the solid tile; release resets progress.
      a.updateTool(.3, true, true, x, y - 6, 0);
      check(a.drillRun.firing && a.drillRun.target && a.drillRun.target->tile == 15,
            "mouse facet begins");
      check(a.world.at(q.tx, q.ty) == 15 && a.inventory.count(2) == 0, "not instant");
      a.updateTool(.01, false, true, x, y - 6, 0);
      check(!a.drillRun.target && a.drillRun.progress == 0, "release interrupts");
      for (auto &s : a.inventory.slots) {
        s.id = 6;
        s.n = 64;
      }
      auto full = a.world.tiles;
      for (int i = 0; i < 160; ++i)
        a.updateTool(.01, true, true, x, y - 6, 0);
      check(a.world.tiles == full && a.inventory.count(2) == 0, "App full bag no lost ore");
      a.inventory = vy::Inventory{};
      a.updateTool(.01, false, true, x, y - 6, 0);
      int ticks = 0;
      while (a.world.at(q.tx, q.ty) == 15 && ticks < 180) {
        a.updateTool(.01, true, true, x, y - 6, 0);
        ++ticks;
      }
      check(ticks == 146 && a.inventory.count(2) == 5 && a.world.at(q.tx, q.ty) == 0,
            "App 1.46s five units");
      a.updateTool(.01, false, true, x, y - 6, 0);
      frame();
      check(!vy::heat::facet(a.world, a.heatVeins, x, y - 6), "consumed crystal disappears");
      // A buried deposit becomes an actual surface facet only when its covering tiles are gone.
      auto buried = *std::find_if(a.heatVeins.veins.begin(), a.heatVeins.veins.end(),
                                  [](auto v) { return v.ty > v.top; });
      double bx = (buried.tx + .5) * 16, by = buried.ty * 16;
      check(!vy::heat::facet(a.world, a.heatVeins, bx, by - 6), "buried facet hidden");
      for (int row = 0; row < buried.ty; ++row)
        if (a.world.at(buried.tx, row))
          a.world.mine(buried.tx, row);
      check(bool(vy::heat::facet(a.world, a.heatVeins, bx, by - 6)), "cover removed exposes facet");
      // Keyboard front-of-EVA selector hits the exposed head, even without mouse pointing.
      a.player.x = bx - 13;
      a.player.y = by - 3;
      a.player.facing = 1;
      a.drillRun.reset();
      a.updateTool(.01, true, false, 0, 0, 0);
      check(a.drillRun.target && a.drillRun.target->x == buried.tx, "keyboard front facet");
      a.updateTool(.01, false, false, 0, 0, 0);
      a.controls.mode = vy::pc::Mode::Pad;
      a.drillRun.reset();
      a.updateTool(.01, true, true, bx, by - 6, 0);
      check(a.drillRun.firing && a.drillRun.target && a.drillRun.target->x == buried.tx,
            "pad-assisted facet selection");
      a.updateTool(.01, false, true, bx, by - 6, 0);
      a.controls.mode = vy::pc::Mode::Keys;
      static_cast<vy::Player &>(a.player) = spawn;
      a.syncBag();
      auto meta = a.snapshot();
      auto text = vy::serializePrototype(a.world, a.player, a.bag, &meta);
      auto record = vy::parsePrototype(text);
      check(record.version == 24 && record.meta.heat->veins.size() == 24, "v16 parse");
      auto expected = a.world.tiles;
      auto bank = vy::decodeBank(
          vy::encodeBank({vy::BankEntry{text, record.meta.timestamp, 0}}, true), true);
      check(bank.size() == 1 && vy::parsePrototype(bank[0].raw).meta.heat->veins.size() == 24,
            "bank preserves v16 overlay");
      auto rejectRaw = [&](std::string payload) {
        auto pos = payload.rfind("CHECKSUM ");
        payload.resize(pos);
        payload += "CHECKSUM " + std::to_string(vy::saveChecksum(payload)) + "\n";
        auto before = a.world.tiles;
        auto slots = a.inventory.slots;
        bool failed = false;
        try {
          a.restoreRecord(vy::parsePrototype(payload));
        } catch (...) {
          failed = true;
        }
        check(failed && a.world.tiles == before && a.inventory.slots == slots,
              "raw corrupt overlay with repaired checksum rejects atomically");
      };
      for (const char *header : {"HEAT16 0 24", "HEAT16 1 4097", "HEAT16 1 -1", "HEAT16 2 24"}) {
        auto damaged = text;
        auto pos = damaged.find("HEAT16 "), end = damaged.find('\n', pos);
        damaged.replace(pos, end - pos, header);
        rejectRaw(damaged);
      }
      {
        auto damaged = text;
        auto pos = damaged.find('\n', damaged.find("HEAT16 ")) + 1;
        auto end = damaged.find('\n', pos);
        damaged.replace(pos, end - pos, "-1 0 0 0 0");
        rejectRaw(damaged);
      }

      a.restoreRecord(record);
      check(a.world.tiles == expected && a.world.original == original && a.inventory.count(2) == 5,
            "load overlay + edits + inventory");
      check(a.snapshot().heat->veins.size() == 24, "snapshot does not reseed");
      frame();
      // Repeated round-trip, always preserve mined and unmined deposits.
      for (int i = 0; i < 3; ++i) {
        auto m = a.snapshot();
        a.restoreRecord(vy::parsePrototype(vy::serializePrototype(a.world, a.player, a.bag, &m)));
        check(a.world.tiles == expected && a.inventory.count(2) == 5, "repeat roundtrip");
      }
      auto bad = record;
      bad.meta.heat->veins[0].tx = -1;
      auto safe = a.world.tiles;
      double px = a.player.x;
      bool rejected = false;
      try {
        a.restoreRecord(bad);
      } catch (...) {
        rejected = true;
      }
      check(rejected && a.world.tiles == safe && a.player.x == px && a.inventory.count(2) == 5,
            "corrupt restore atomic");
      bad = record;
      bad.meta.heat.reset();
      rejected = false;
      try {
        a.restoreRecord(bad);
      } catch (...) {
        rejected = true;
      }
      check(rejected && a.world.tiles == safe, "missing v16 overlay rejected");
      // Exact v15-style absence: same original procedural terrain, never add heat on load/resave.
      a.newGame();
      auto legacy = a.snapshot();
      legacy.heat.reset();
      legacy.water.reset();
      legacy.lava.reset(); legacy.combat.reset(); legacy.scorch.reset();legacy.inLava=false;
      vy::World historical = a.world;
      historical.tiles = historical.original;
      for (int c = 0; c < historical.cols; ++c)
        historical.refresh(c);
      auto v15 = vy::parsePrototype(vy::serializePrototype(historical, a.player, a.bag, &legacy));
      check(v15.version == 15, "legacy v15 fixture");
      a.restoreRecord(v15);
      check(!a.heatVeins.enabled && a.heatVeins.veins.empty() && a.world.tiles == original,
            "v15 preserves no deposits");
      auto m = a.snapshot();
      auto upgraded = vy::parsePrototype(vy::serializePrototype(a.world, a.player, a.bag, &m));
      check(upgraded.version == 24 && !upgraded.meta.heat->enabled,
            "resave records legacy absence");
      a.restoreRecord(upgraded);
      check(a.world.tiles == original, "absence persists after v16 rewrite");
      for (const char *type : vy::planetTypes) {
        a.config.planetType = type;
        a.newGame();
        check(a.heatVeins.enabled == (std::string(type) == "scorched"),
              "only explicit scorched recipe");
        frame();
      }
      a.front.destroy(a.ink);
      a.reliefArt.destroy(a.ink);
      a.lightArt.destroy(a.ink);
      a.floraTool.destroy();
      a.art.destroy(a.ink);
    }
    SDL_GL_DeleteContext(gl);
    SDL_DestroyWindow(win);
    SDL_Quit();
    std::filesystem::remove_all(root);
    std::cout << "THERMOXITE_APP_PASS=1 CHECKS=" << checks << " FRAMES=" << frames
              << " GL_ERRORS=0\n";
  } catch (const std::exception &e) {
    std::cerr << e.what() << '\n';
    return 1;
  }
}

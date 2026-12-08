#include <limits>
#define main voyager_application_entry
#include "../src/main.cpp"
#undef main
int main(int argc, char **argv) {
  try {
    auto root =
        std::filesystem::temp_directory_path() / ("voyager-frost-" + std::to_string(getpid()));
    std::filesystem::create_directories(root);
    setenv("XDG_DATA_HOME", root.c_str(), 1);
    setenv("XDG_CONFIG_HOME", root.c_str(), 1);
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_GAMECONTROLLER))
      throw std::runtime_error(SDL_GetError());
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 1);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 4);
    auto win = SDL_CreateWindow("Frost QA", 0, 0, 960, 540, SDL_WINDOW_OPENGL | SDL_WINDOW_HIDDEN);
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
      a.config.planetType = "frozen";
      int lid = -1, bottom = -1;
      for (uint32_t seed : {0, 1, 27, 12345}) {
        a.config.seed = seed;
        a.newGame();
        for (int k : a.surfaceWater.frost.locked) {
          int n = 0, j = k;
          while (a.surfaceWater.at(j)) {
            ++n;
            j += a.world.cols;
          }
          if (n >= 4 && a.world.tiles[j] != 9) {
            lid = k;
            bottom = j;
            break;
          }
        }
        if (lid >= 0)
          break;
      }
      check(lid >= 0, "natural frozen deep basin available");
      a.front.nav.page = startup::Page::Game;
      a.front.nav.visible = true;
      a.blockGameInput = false;
      auto frame = [&]() {
        a.render(-1);
        ++frames;
        check(glGetError() == GL_NO_ERROR, "GL1.4");
      };
      auto original = a.world.original;
      int col = lid % a.world.cols;
      double plane = a.surfaceWater.frost.topY(a.surfaceWater, lid);
      auto tiles = a.world.tiles;
      int mass = a.surfaceWater.mass();
      auto locks = a.surfaceWater.frost.locked;
      auto shipY = vy::ship::floor(a.world, a.access.x);
      auto bag = a.inventory.slots;
      a.player.x = (col + .5) * 16;
      a.player.y = plane;
      a.player.vx = a.player.vy = 0;
      a.player.onGround = true;
      a.player.iceApex.reset();
      a.player.fallStartY = plane;
      a.cameraX = a.player.x - 240;
      a.cameraY = plane - 160;
      frame();
      a.ink.present(win);
      a.ink.capture(win, "qa/native-frost-040.bmp");
      auto meta = a.snapshot();
      auto raw = vy::serializePrototype(a.world, a.player, a.bag, &meta);
      auto record = vy::parsePrototype(raw);
      check(record.version == 24 && record.meta.water->frost.locked == locks, "save18 closed lids");
      a.restoreRecord(record);
      check(a.world.iceCaps.size() == locks.size() && a.world.tiles == tiles &&
                a.surfaceWater.mass() == mass,
            "load ice before placement validation");
      for (int i = 0; i < 30; ++i)
        a.stepGame(vy::STEP, false, false);
      check(a.player.onGround && std::abs(a.player.y - plane) < .021 &&
                a.surfaceWater.frost.locked == locks,
            "EVA real App support on ice");
      check(!vy::water::sample(a.world, a.surfaceWater, a.player).fill,
            "lid is not liquid suit volume");
      frame();
      if (argc == 3 && std::string(argv[1]) == "--fixture")
        vy::atomicWrite(argv[2], raw);
      // Falling from >5 tiles fractures touching columns and continues same fall, no health system.
      a.player.y = plane - 81;
      a.player.vx = a.player.vy = 0;
      a.player.onGround = false;
      a.player.iceApex.reset();
      a.player.fallStartY = a.player.y;
      if (argc == 3 && std::string(argv[1]) == "--fixture") {
        auto m = a.snapshot();
        vy::atomicWrite(std::string(argv[2]) + ".fall",
                        vy::serializePrototype(a.world, a.player, a.bag, &m));
      }
      bool broke = false;
      for (int i = 0; i < 100 && !broke; ++i) {
        a.stepGame(vy::STEP, false, false);
        broke = a.player.events.iceBreak;
      }
      check(broke && !a.player.onGround && a.player.vy > 0 &&
                !a.surfaceWater.frost.locked.count(lid),
            "App impact fracture continues same fall");
      check(a.world.tiles == tiles && a.surfaceWater.mass() == mass && a.inventory.slots == bag,
            "fracture changes no terrain/mass/inventory");
      frame();
      // Save/reload midfall: same apex and exact next simulation, including wait timers.
      meta = a.snapshot();
      auto falling = vy::parsePrototype(vy::serializePrototype(a.world, a.player, a.bag, &meta));
      auto apex = a.player.iceApex;
      for (int i = 0; i < 12; ++i)
        a.stepGame(vy::STEP, false, false);
      auto expected = a.player;
      auto expectedWater = a.surfaceWater;
      a.restoreRecord(falling);
      check(a.player.iceApex == apex, "apex persisted midfall");
      for (int i = 0; i < 12; ++i)
        a.stepGame(vy::STEP, false, false);
      check(a.player.x == expected.x && a.player.y == expected.y && a.player.vy == expected.vy &&
                a.surfaceWater.frost.wait == expectedWater.frost.wait &&
                a.surfaceWater.frost.locked == expectedWater.frost.locked,
            "exact next12 steps after midfall reload");
      frame();
      a.restoreRecord(record);
      int mineLid = -1;
      for (int k : a.surfaceWater.frost.locked) {
        int j = k, n = 0;
        while (a.surfaceWater.at(j)) {
          ++n;
          j += a.world.cols;
        }
        if (n <= 3 && a.world.tiles[j] && a.world.tiles[j] != 9) {
          mineLid = k;
          bottom = j;
          break;
        }
      }
      check(mineLid >= 0, "reachable natural ice basin floor");
      col = mineLid % a.world.cols;
      a.player.x = (col + .5) * 16;
      a.player.y = a.surfaceWater.frost.topY(a.surfaceWater, mineLid);
      a.player.onGround = true;
      a.player.vx = a.player.vy = 0;
      a.player.iceApex.reset();
      check(!vy::occupied(a.world, a.player.x, a.player.y, a.player.w, a.player.h),
            "valid EVA on lid before mining");
      auto toolItem = vy::minedItem(a.world.tiles[bottom]);
      int count = a.inventory.count(toolItem);
      a.drillRun.reset();
      a.floraTool.reset();
      for (int i = 0; i < 240 && a.world.tiles[bottom]; ++i)
        a.updateTool(vy::STEP, true, true, (col + .5) * 16, bottom / a.world.cols * 16 + 8, 0);
      a.updateTool(0, false, true, 0, 0, 0);
      check(!a.world.tiles[bottom] && a.inventory.count(toolItem) > count,
            "real mouse drill mines rock below water");
      check(!a.surfaceWater.frost.locked.count(mineLid) && !a.surfaceWater.active.empty(),
            "undermining unseals and wakes liquid");
      check(a.surfaceWater.mass() == mass && a.world.original == original,
            "mining never consumes frozen water or rewrites identity");
      frame();
      // Corruption with repaired checksum, and invalid direct objects, must remain fully atomic.
      meta = a.snapshot();
      auto valid = vy::serializePrototype(a.world, a.player, a.bag, &meta);
      auto before = a.world.tiles;
      auto caps = a.world.iceCaps;
      auto wet = a.surfaceWater;
      auto slots = a.inventory.slots;
      double px = a.player.x;
      auto unchanged = [&]() {
        return a.world.tiles == before && a.world.iceCaps == caps &&
               a.surfaceWater.cells == wet.cells &&
               a.surfaceWater.frost.locked == wet.frost.locked &&
               a.surfaceWater.frost.wait == wet.frost.wait && a.player.x == px &&
               a.inventory.slots == slots;
      };
      auto reject = [&](std::string s) {
        auto pos = s.rfind("CHECKSUM ");
        s.resize(pos);
        s += "CHECKSUM " + std::to_string(vy::saveChecksum(s)) + "\n";
        bool fail = false;
        try {
          a.restoreRecord(vy::parsePrototype(s));
        } catch (...) {
          fail = true;
        }
        check(fail && unchanged(), "repaired-checksum corrupt frost atomic");
      };
      for (const char *header : {"FROST18 2 0 0", "FROST18 1 -1 0", "FROST18 0 1 0",
                                 "FROST18 1 999999 0", "FROST18 1 2147483647 2147483647"}) {
        auto s = valid;
        auto pos = s.find("FROST18 "), end = s.find('\n', pos);
        s.replace(pos, end - pos, header);
        reject(s);
      }
      {
        auto s = valid;
        auto pos = s.find("APEX18 "), end = s.find('\n', pos);
        s.replace(pos, end - pos, "APEX18 1 nan");
        reject(s);
      }
      {
        auto bad = vy::parsePrototype(valid);
        bad.meta.water->frost.locked.insert(0);
        bool fail = false;
        try {
          a.restoreRecord(bad);
        } catch (...) {
          fail = true;
        }
        check(fail && unchanged(), "direct corrupt frost atomic");
      }
      {
        auto bad = vy::parsePrototype(valid);
        bad.motion.iceApex = std::numeric_limits<double>::quiet_NaN();
        bool fail = false;
        try {
          a.restoreRecord(bad);
        } catch (...) {
          fail = true;
        }
        check(fail && unchanged(), "direct corrupt apex atomic");
      }
      // No auto-thaw/refill/reseed of legitimate18 absence or17 warm-only records.
      a.restoreRecord(record);
      auto legacy = raw;
      auto start = legacy.find("FROST18 "), end = legacy.find("META2 ",start);
      legacy.erase(start, end - start);
      auto split = legacy.find('\n');
      legacy.replace(0, split, raw.substr(0, raw.find('\n') - 2) + "17");
      auto sum = legacy.rfind("CHECKSUM ");
      legacy.resize(sum);
      legacy += "CHECKSUM " + std::to_string(vy::saveChecksum(legacy)) + "\n";
      auto v17 = vy::parsePrototype(legacy);
      a.restoreRecord(v17);
      check(a.surfaceWater.mass() == mass && !a.surfaceWater.frost.enabled &&
                a.world.iceCaps.empty(),
            "legacy17 keeps all water no retroactive ice");
      meta = a.snapshot();
      a.restoreRecord(vy::parsePrototype(vy::serializePrototype(a.world, a.player, a.bag, &meta)));
      check(!a.surfaceWater.frost.enabled && a.world.iceCaps.empty(), "absence survives resave18");
      a.restoreRecord(record);
      auto q = a.surfaceWater.frost.wait;
      auto t = a.surfaceWater.frost.clock;
      a.paused = true;
      for (int i = 0; i < 160; ++i)
        a.stepGame(vy::STEP, false, false);
      check(q == a.surfaceWater.frost.wait && t == a.surfaceWater.frost.clock,
            "pause freezes frost");
      a.paused = false;
      check(vy::ship::floor(a.world, a.access.x) == shipY, "ice never changes ship support");
      frame();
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
    std::cout << "FROST_GAME40_PASS checks=" << checks << " frames=" << frames
              << " GL_ERRORS=0 POINTER_BITS=" << sizeof(void *) * 8 << '\n';
    return 0;
  } catch (const std::exception &e) {
    std::cerr << "FROST_GAME40_FAIL " << e.what() << '\n';
    return 1;
  }
}

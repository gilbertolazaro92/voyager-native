#include <limits>
#define main voyager_application_entry
#include "../src/main.cpp"
#undef main
int main(int argc, char **argv) {
  try {
    auto root =
        std::filesystem::temp_directory_path() / ("voyager-water-" + std::to_string(getpid()));
    std::filesystem::create_directories(root);
    setenv("XDG_DATA_HOME", root.c_str(), 1);
    setenv("XDG_CONFIG_HOME", root.c_str(), 1);
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_GAMECONTROLLER))
      throw std::runtime_error(SDL_GetError());
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 1);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 4);
    auto win =
        SDL_CreateWindow("Warm water QA", 0, 0, 960, 540, SDL_WINDOW_OPENGL | SDL_WINDOW_HIDDEN);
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
      a.config.seed = 3;
      a.config.planetType = "garden";
      a.newGame();
      a.front.nav.page = startup::Page::Game;
      a.front.nav.visible = true;
      a.blockGameInput = false;
      auto frame = [&]() {
        a.render(-1);
        ++frames;
        check(glGetError() == GL_NO_ERROR, "GL1.4");
      };
      auto original = a.world.original;
      check(a.surfaceWater.enabled && !a.surfaceWater.cells.empty() &&
                a.surfaceWater.active.empty(),
            "warm garden natural rest");
      int mass = a.surfaceWater.mass();
      // Choose the bottom of a real natural basin. No test-created water/terrain.
      int k = -1, deepest = 0;
      for (auto [id, n] : a.surfaceWater.cells)
        if (a.world.tiles[id + a.world.cols] && a.world.tiles[id + a.world.cols] != 9 && !a.surfaceWater.frost.cols.count(id % a.world.cols)) {
          int depth = 0;
          for (int j = id; a.surfaceWater.at(j); j -= a.world.cols)
            ++depth;
          if (depth > deepest) {
            deepest = depth;
            k = id;
          }
        }
      check(deepest >= 3, "real basin supports swimming");
      check(k >= 0, "natural floor");
      int col = k % a.world.cols, row = k / a.world.cols;
      a.player.x = (col + .5) * 16;
      a.player.y = (row + 1) * 16;
      a.player.onGround = true;
      a.player.vx = a.player.vy = 0;
      a.cameraX = a.player.x - 240;
      a.cameraY = a.player.y - 180;
      frame();
      auto poses = a.art.evaUploads;
      a.player.stroke = .9;
      frame();
      check(a.art.evaUploads > poses, "stroke invalidates texture");
      auto meta = a.snapshot();
      auto raw = vy::serializePrototype(a.world, a.player, a.bag, &meta);
      auto record = vy::parsePrototype(raw);
      check(record.version == 24 && record.meta.water->mass() == mass, "water17 checksum parse");
      check(vy::water::sample(a.world, a.surfaceWater, a.player).deep, "natural deep sample");
      frame();
      a.ink.present(win);
      a.ink.capture(win, "qa/native-water-039.bmp");
      if (argc == 3 && std::string(argv[1]) == "--fixture")
        vy::atomicWrite(argv[2], raw);
      // Real SDL virtual gamepad uses the shared PC route, not direct stride calls.
      SDL_SetHint(SDL_HINT_JOYSTICK_ALLOW_BACKGROUND_EVENTS, "1");
      int index = SDL_JoystickAttachVirtual(SDL_JOYSTICK_TYPE_GAMECONTROLLER, 6,
                                            SDL_CONTROLLER_BUTTON_MAX, 0);
      check(index >= 0, "attach SDL pad");
      auto joy = SDL_JoystickOpen(index);
      check(joy, "open SDL pad");
      SDL_JoystickSetVirtualAxis(joy, 4, -32768);
      SDL_JoystickSetVirtualAxis(joy, 5, -32768);
      auto step = [&](int count) {
        for (int j = 0; j < count; ++j) {
          SDL_PumpEvents();
          SDL_Event e{};
          while (SDL_PollEvent(&e))
            a.event(e);
          SDL_GameControllerUpdate();
          a.step(vy::STEP, false, false);
        }
      };
      step(2);
      a.controls.requireRelease();
      step(2);
      double bottom = a.player.y, fuel = a.player.fuel;
      SDL_JoystickSetVirtualAxis(joy, 1, -32768);
      step(22);
      check(a.controls.mode == vy::pc::Mode::Pad && a.player.swimCarry && a.player.y < bottom &&
                a.player.power == 0 && a.player.fuel == fuel,
            "actual pad up swims before ignition delay without jet cost");
      frame();
      SDL_JoystickSetVirtualAxis(joy, 1, 0);
      step(2);
      SDL_JoystickClose(joy);
      SDL_JoystickDetachVirtual(index);
      step(2);
      a.restoreRecord(record);
      a.blockGameInput = false;
      a.paused = false;
      // Assisted shore approach must not silently switch the same suit back to dry physics.
      a.access.phase = "approach";
      a.access.stuck = 0;
      a.access.elapsed = 0;
      a.stepGame(vy::STEP, false, false);
      check(a.player.swimCarry && a.player.power == 0, "assisted approach also samples real water");
      a.restoreRecord(record);
      a.blockGameInput = false;
      auto placed = a.player;
      placed.stroke = 1;
      placed.swimCarry = placed.swimGuard = true;
      placed.putOnSurface(a.world, a.world.spawnX);
      check(!placed.stroke && !placed.swimCarry && !placed.swimGuard,
            "surface placement clears swim state like original");
      // Bank export/import retains liquid queue, terrain and suit continuation.
      auto bank = vy::decodeBank(
          vy::encodeBank({vy::BankEntry{raw, record.meta.timestamp, 0}}, true), true);
      check(bank.size() == 1 && vy::parsePrototype(bank[0].raw).meta.water->mass() == mass,
            "bank water17");
      a.player.stroke = 0; // no visual stroke unless swimming
      for (int i = 0; i < 200 && a.world.at(col, row + 1); ++i)
        a.updateTool(.01, true, true, (col + .5) * 16, (row + 1.5) * 16, 0);
      check(!a.world.at(col, row + 1) && !a.surfaceWater.active.empty(),
            "real App mining wakes finite pool");
      a.updateTool(.01, false, true, 0, 0, 0);
      auto flowing = a.snapshot();
      auto continuation =
          vy::parsePrototype(vy::serializePrototype(a.world, a.player, a.bag, &flowing));
      auto expected = a.surfaceWater;
      for (int i = 0; i < 160; ++i)
        expected.step(a.world);
      for (int i = 0; i < 160; ++i)
        a.stepGame(vy::STEP, false, false);
      check(a.surfaceWater.mass() == mass && a.surfaceWater.cells == expected.cells &&
                a.surfaceWater.active.order == expected.active.order,
            "App flow cadence budget mass");
      frame();
      a.restoreRecord(continuation);
      for (int i = 0; i < 160; ++i)
        a.surfaceWater.step(a.world);
      check(a.surfaceWater.cells == expected.cells &&
                a.surfaceWater.active.order == expected.active.order &&
                a.surfaceWater.phase == expected.phase,
            "reload exact flow continuation");
      auto before = a.world.tiles;
      auto wet = a.surfaceWater;
      double px = a.player.x;
      auto damaged = continuation;
      damaged.meta.water->put(k, 17);
      bool rejected = false;
      try {
        a.restoreRecord(damaged);
      } catch (...) {
        rejected = true;
      }
      check(rejected && a.world.tiles == before && a.player.x == px &&
                a.surfaceWater.cells == wet.cells,
            "invalid object restore atomic");
      damaged = continuation;
      damaged.motion.stroke = std::numeric_limits<double>::quiet_NaN();
      rejected = false;
      try {
        a.restoreRecord(damaged);
      } catch (...) {
        rejected = true;
      }
      check(rejected && a.world.tiles == before && a.surfaceWater.cells == wet.cells,
            "direct invalid swim atomic");
      auto rejectRaw = [&](std::string text) {
        auto pos = text.rfind("CHECKSUM ");
        text.resize(pos);
        text += "CHECKSUM " + std::to_string(vy::saveChecksum(text)) + "\n";
        bool fail = false;
        try {
          a.restoreRecord(vy::parsePrototype(text));
        } catch (...) {
          fail = true;
        }
        check(fail && a.world.tiles == before && a.surfaceWater.cells == wet.cells,
              "corrupt repaired-checksum water atomic");
      };
      for (const char *header : {"WATER17 2 3 256 234 0 0 0 0", "WATER17 1 3 256 234 4 0 0 0",
                                 "WATER17 1 3 256 234 0 0 9999999 0"}) {
        auto bad = raw;
        auto pos = bad.find("WATER17 "), end = bad.find('\n', pos);
        bad.replace(pos, end - pos, header);
        rejectRaw(bad);
      }
      {
        auto bad = raw;
        auto pos = bad.find("SWIM17 "), end = bad.find('\n', pos);
        bad.replace(pos, end - pos, "SWIM17 0 2 0");
        rejectRaw(bad);
      }
      a.restoreRecord(record);
      check(a.world.original == original && a.surfaceWater.mass() == mass,
            "original terrain untouched after load");
      // Legacy16 garden never gains new water when opened or resaved.
      auto legacy = a.snapshot();
      legacy.water.reset();
      legacy.lava.reset(); legacy.combat.reset(); legacy.scorch.reset();legacy.inLava=false;
      auto old = vy::parsePrototype(vy::serializePrototype(a.world, a.player, a.bag, &legacy));
      check(old.version == 16, "legacy16 fixture");
      a.restoreRecord(old);
      check(!a.surfaceWater.enabled && a.surfaceWater.cells.empty(), "legacy dry absence");
      auto rewrite = a.snapshot();
      auto newer = vy::parsePrototype(vy::serializePrototype(a.world, a.player, a.bag, &rewrite));
      check(newer.version == 24 && !newer.meta.water->enabled, "dry absence in17");
      a.restoreRecord(newer);
      frame();
      // A legitimate emptied volume is not silently reinstalled.
      a.newGame();
      a.surfaceWater = vy::water::Flow(a.world);
      auto empty = a.snapshot();
      auto drained = vy::parsePrototype(vy::serializePrototype(a.world, a.player, a.bag, &empty));
      a.restoreRecord(drained);
      check(a.surfaceWater.enabled && a.surfaceWater.cells.empty(), "empty volume never refill");
      // Source-atop adapter preserves exact alpha, tints only intersecting cells; reflection too.
      vy::Raster raster(2, 2);
      for (int j = 0; j < 4; ++j) {
        raster.data[j * 4] = 100;
        raster.data[j * 4 + 1] = 100;
        raster.data[j * 4 + 2] = 100;
        raster.data[j * 4 + 3] = j ? 255 : 0;
      }
      auto untouched = raster;
      vy::water::Flow tint(a.world);
      tint.put(k, 16);
      SceneArt::wetTint(raster, &tint, col * 16, row * 16, 0, 0);
      check(raster.data[3] == 0 && raster.data[7] == 255 && raster.data[4] == 69 &&
                raster.data[5] == 112 && raster.data[6] == 154,
            "source atop RGB alpha");
      SceneArt::wetTint(untouched, &tint, (col + 2) * 16, row * 16, 0, 0);
      check(untouched.data[4] == 100, "outside patch untouched");
      for (auto type : vy::planetTypes) {
        a.config.planetType = type;
        a.newGame();
        check(a.surfaceWater.enabled == (std::string(type) == "garden" || std::string(type) == "frozen"),
              "warm/cold original recipes only, no lava");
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
    std::cout << "WATER_APP_PASS checks=" << checks << " frames=" << frames << " GL_ERRORS=0\n";
    return 0;
  } catch (const std::exception &e) {
    std::cerr << "WATER_APP_FAIL " << e.what() << '\n';
    return 1;
  }
}

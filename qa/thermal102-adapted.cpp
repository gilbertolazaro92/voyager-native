int water102_regression_entry(int argc, char **argv) {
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
      a.ink.capture(win, VY97_EVIDENCE_PREFIX "native-water-039.bmp");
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

int frost102_regression_entry(int argc, char **argv) {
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
      a.ink.capture(win, VY97_EVIDENCE_PREFIX "native-frost-040.bmp");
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

int lava102_regression_entry(int argc, char **argv) {
  try {
    auto root =
        std::filesystem::temp_directory_path() / ("voyager-lava-" + std::to_string(getpid()));
    std::filesystem::create_directories(root);
    setenv("XDG_DATA_HOME", root.c_str(), 1);
    setenv("XDG_CONFIG_HOME", root.c_str(), 1);
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_GAMECONTROLLER))
      throw std::runtime_error(SDL_GetError());
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 1);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 4);
    auto win = SDL_CreateWindow("Lava QA", 0, 0, 960, 540, SDL_WINDOW_OPENGL | SDL_WINDOW_HIDDEN);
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
      a.config.seed = 27;
      a.config.planetType = "scorched";
      a.newGame();
      a.front.nav.page = startup::Page::Game;
      a.front.nav.visible = true;
      a.blockGameInput = false;
      auto frame = [&]() {
        a.render(-1);
        ++frames;
        check(glGetError() == GL_NO_ERROR, "GL1.4 lava clean");
      };
      auto raw = [&]() {
        auto m = a.snapshot();
        m.timestamp = 1800000000000ll;
        return serializePrototype(a.world, a.player, a.bag, &m);
      };
      auto reload = [&]() {
        auto s = raw();
        auto r = parsePrototype(s);
        check(r.version == 24 && r.meta.lava && r.meta.returns, "save20 full continuation");
        auto hot = a.surfaceLava.cells;
        auto queue = a.surfaceLava.active.order;
        auto water = a.surfaceWater.cells;
        double hp = a.vital.health;
        bool in = a.thermalContact.in;
        a.restoreRecord(r);
        a.front.nav.page = startup::Page::Game;
        a.front.nav.visible = true;
        a.blockGameInput = false;
        check(a.vital.health == hp && a.thermalContact.in == in && a.surfaceLava.cells == hot &&
                  a.surfaceLava.active.order == queue && a.surfaceWater.cells == water,
              "restart preserves health contact both masses and order");
        return s;
      };
      check(a.surfaceLava.enabled && !a.surfaceLava.cells.empty() && a.rescue.enabled &&
                a.vital.enabled,
            "natural hot recipe with recovery");
      check(a.surfaceWater.cells.empty(), "no invented hot water");
      int ma = a.surfaceLava.mass();
      auto tiles = a.world.tiles;
      std::optional<recovery::Point> site;
      for (auto [k, n] : a.surfaceLava.cells) {
        double x = (k % a.world.cols + .5) * 16, y = actorSurface(a.world, x - 8, x + 8);
        Player p;
        p.x = x;
        p.y = y;
        p.onGround = true;
        if (water::sample(a.world, a.surfaceLava, p).hot && !occupied(a.world, x, y, 16, p.h)) {
          site = recovery::Point{x, y};
          break;
        }
      }
      check(bool(site), "natural reachable lava over solid support");
      a.player.putOnSurface(a.world, site->x);
      a.vital.fall = a.player.y;
      a.player.fallStartY = a.player.y;
      a.inventory = Inventory{};
      a.inventory.slots[3] = {7, 61, true};
      a.inventory.slots[12] = {6, 12, false};
      a.cargoHold.slots[9] = {13, 31, true};
      a.syncBag();
      auto bag = a.inventory.slots, hold = a.cargoHold.slots;
      double shipX = a.access.x, shipY = a.access.y;
      a.access.fuel = 37;
      a.vital.health = 100;
      a.vital.grace = 0;
      auto initial = reload();
      a.stepGame(STEP, false, false);
      check(a.vital.health < 99 && a.thermalContact.in, "real lava entry damage");
      double hp = a.vital.health;
      auto mid = reload();
      a.stepGame(STEP, false, false);
      check(a.vital.health < hp && hp - a.vital.health < .1,
            "continued contact no repeated entry penalty");
      a.vital.grace = 1;
      hp = a.vital.health;
      a.stepGame(STEP, false, false);
      check(a.vital.health == hp, "return grace prevents thermal damage");
      a.vital.grace = 0;
      a.cameraX = wrap(a.player.x - a.view().width() / 2, a.world.width());
      a.cameraY = a.player.y - a.view().followY();
      frame();
      a.ink.present(win);
      a.ink.capture(win, VY97_EVIDENCE_PREFIX "native-lava-042.bmp");
      a.night = true;
      frame();
      a.ink.present(win);
      a.ink.capture(win, VY97_EVIDENCE_PREFIX "native-lava-night-042.bmp");
      a.night = false;
      // A live state can be saved during burning and paused without modifying flow or health.
      auto live = reload();
      a.paused = true;
      auto frozen = raw();
      a.step(STEP, false, false);
      check(raw() == frozen, "modal pauses thermal state and paired flow");
      a.paused = false;
      // Checksum-valid structural corruption is still rejected before installation.
      auto repair = [](std::string s) {
        auto end = s.rfind("CHECKSUM ");
        if (end != std::string::npos)
          s.resize(end);
        std::ostringstream o;
        o << s << "CHECKSUM " << saveChecksum(s) << '\n';
        return o.str();
      };
      auto reject = [&](std::string bad) {
        auto before = raw();
        bool failed = false;
        try {
          auto r = parsePrototype(repair(bad));
          a.restoreRecord(r);
        } catch (...) {
          failed = true;
        }
        check(failed && raw() == before, "corrupt thermal save rejected transactionally");
      };
      auto bad = live;
      auto pos = bad.find("LAVA20 ");
      bad.replace(pos, 6, "WATER17");
      reject(bad);
      bad = live;
      pos = bad.find("HEAT20 ");
      bad[pos + 7] = '2';
      reject(bad);
      // Invalid decoded record cannot bypass placement/paired-liquid checks either.
      auto r = parsePrototype(live);
      auto before = raw();
      r.meta.water->put(r.meta.lava->cells.begin()->first, 1);
      bool fail = false;
      try {
        a.restoreRecord(r);
      } catch (...) {
        fail = true;
      }
      check(fail && raw() == before, "decoded overlap rejected before active swap");
      for (int kind = 0; kind < 5; ++kind) {
        auto invalid = parsePrototype(live);
        auto original = raw();
        if (kind == 0)
          invalid.meta.lava->phase = 24;
        if (kind == 1)
          invalid.meta.lava->lava = false;
        if (kind == 2) {
          invalid.meta.returns->first.enabled = false;
          invalid.meta.returns->second.enabled = false;
        }
        if (kind == 3)
          invalid.meta.lava->frost.enabled = true;
        if (kind == 4) {
          invalid.meta.lava->cells.clear();
          std::fill(invalid.meta.lava->rows.begin(), invalid.meta.lava->rows.end(), 0);
          invalid.meta.lava->active = {};
          invalid.meta.inLava = true;
        }
        bool denied = false;
        try {
          a.restoreRecord(invalid);
        } catch (...) {
          denied = true;
        }
        check(denied && raw() == original,
              "direct invalid kind/phase/recovery/frost/contact atomic");
      }
      a.vital.health = .01;
      a.stepGame(STEP, false, false);
      check(a.rescue.phase == 1 && a.vital.health == 0 && !a.inventory.used(),
            "fatal thermal entry uses return not deadlock");
      check(a.rescue.rows.size() == 1 && a.rescue.rows[0].load == bag &&
                a.rescue.rows[0].kind == "lava",
            "thermal load recorded exactly with cause");
      check(a.rescue.rows[0].anchor && a.returnContext().safe(*a.rescue.rows[0].anchor),
            "sealed case anchor dry and lava safe");
      double fuelAtLoss = a.access.fuel;
      auto lost = reload();
      for (int i = 0; i < 170 && a.rescue.phase; ++i)
        a.stepGame(STEP, false, false);
      check(!a.rescue.phase && a.vital.health == 100 && a.vital.grace > 0 && !a.thermalContact.in,
            "full safe return from lava");
      check(a.access.x == shipX && a.access.y == shipY && a.access.fuel == fuelAtLoss &&
                a.cargoHold.slots == hold,
            "Alondra cargo fuel unmoved");
      check(a.surfaceLava.mass() == ma && a.world.tiles == tiles,
            "fatal return no liquid/terrain fabrication");
      reload();
      auto point = *a.rescue.rows[0].anchor;
      a.player.putOnSurface(a.world, point.x);
      a.player.y = point.y;
      a.player.onGround = true;
      a.vital.fall = a.player.y;
      a.player.fallStartY = a.player.y;
      a.blockGameInput = false;
      SDL_Event e{};
      e.type = SDL_KEYDOWN;
      e.key.keysym.sym = SDLK_c;
      a.event(e);
      check(a.inventory.slots == bag && a.rescue.rows.empty(),
            "dry anchor permits whole thermal cargo pickup");
      reload();
      frame();
      // Explicit empty lava and pre20 saves never regenerate a pool on restart.
      a.surfaceLava = water::Flow(a.world);
      a.surfaceLava.lava = true;
      a.thermalContact.in = false;
      auto empty = reload();
      check(a.surfaceLava.cells.empty(), "explicit empty lava stays empty");
      auto m = a.snapshot();
      m.timestamp = 1800000000000ll;
      m.lava.reset(); m.combat.reset(); m.scorch.reset();
      m.inLava = false;
      auto old = parsePrototype(serializePrototype(a.world, a.player, a.bag, &m));
      check(old.version == 19 && !old.meta.lava, "real native19 fixture");
      a.restoreRecord(old);
      check(a.surfaceLava.cells.empty() && !a.surfaceLava.enabled,
            "no retroactive lava in native19");
      reload();
      if (argc == 3 && std::string(argv[1]) == "--fixture") {
        atomicWrite(argv[2], initial);
        atomicWrite(std::string(argv[2]) + ".live", live);
        atomicWrite(std::string(argv[2]) + ".lost", lost);
        atomicWrite(std::string(argv[2]) + ".empty", empty);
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
    std::cout << "LAVA_APP_PASS checks=" << checks << " frames=" << frames << " GL_ERRORS=0\n";
    return 0;
  } catch (const std::exception &e) {
    std::cerr << "LAVA_APP_FAIL " << e.what() << '\n';
    SDL_Quit();
    return 1;
  }
}

int scorch102_regression_entry(int argc, char **argv) {
  try {
    auto root =
        std::filesystem::temp_directory_path() / ("voyager-scorch-" + std::to_string(getpid()));
    std::filesystem::create_directories(root);
    setenv("XDG_DATA_HOME", root.c_str(), 1);
    setenv("XDG_CONFIG_HOME", root.c_str(), 1);
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_GAMECONTROLLER))
      throw std::runtime_error(SDL_GetError());
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 1);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 4);
    auto win = SDL_CreateWindow("Scorch QA", 0, 0, 960, 540, SDL_WINDOW_OPENGL | SDL_WINDOW_HIDDEN);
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
      a.config.seed = 27;
      a.config.planetType = "scorched";
      a.newGame();
      a.front.nav.page = startup::Page::Game;
      a.front.nav.visible = true;
      a.blockGameInput = false;
      auto raw = [&]() {
        auto m = a.snapshot();
        m.timestamp = 1800000000000ll;
        return serializePrototype(a.world, a.player, a.bag, &m);
      };
      auto reload = [&]() {
        auto s = raw();
        auto r = parsePrototype(s);
        check(r.version == 24 && r.meta.scorch, "full native21 visual state");
        auto marks = a.thermalMarks;
        double hp = a.vital.health, t = a.player.t;
        auto lava = a.surfaceLava.cells;
        auto tiles = a.world.tiles;
        a.restoreRecord(r);
        a.front.nav.page = startup::Page::Game;
        a.front.nav.visible = true;
        a.blockGameInput = false;
        check(a.thermalMarks == marks && a.vital.health == hp && a.player.t == t &&
                  a.surfaceLava.cells == lava && a.world.tiles == tiles,
              "restart preserves plate clocks health pose and mass");
        return s;
      };
      auto frame = [&](const char *name = nullptr) {
        a.cameraX = wrap(a.player.x - a.view().width() / 2, a.world.width());
        a.cameraY = a.player.y - a.view().followY();
        auto marks = a.thermalMarks;
        auto hp = a.vital.health;
        auto flow = a.surfaceLava.cells;
        a.render(-1);
        ++frames;
        check(glGetError() == GL_NO_ERROR, "native GL1.4 scorch clean");
        check(a.thermalMarks == marks && a.vital.health == hp && a.surfaceLava.cells == flow,
              "render pure no heat/flow/memory mutation");
        if (name) {
          a.ink.present(win);
          a.ink.capture(win, name);
        }
      };
      check(!a.thermalMarks.any(), "new EVA has no fabricated soot");
      std::optional<recovery::Point> site, dry;
      auto ctx = a.returnContext();
      for (auto [k, n] : a.surfaceLava.cells) {
        Player p;
        p.x = (k % a.world.cols + .5) * 16;
        p.y = actorSurface(a.world, p.x - 8, p.x + 8);
        p.onGround = true;
        if (water::sample(a.world, a.surfaceLava, p).hot && !occupied(a.world, p.x, p.y, 16, p.h)) {
          site = recovery::Point{p.x, p.y};
          break;
        }
      }
      for (int x = 8; x < a.world.width(); x += 16) {
        recovery::Point p{double(x), a.world.surfaceAt(x)};
        if (ctx.safe(p) && std::abs(wrapDelta(x, a.access.x, a.world.width())) > 180) {
          dry = p;
          break;
        }
      }
      check(bool(site) && bool(dry), "natural hot and safe dry sites");
      auto place = [&](recovery::Point p) {
        a.player.putOnSurface(a.world, p.x);
        a.player.y = p.y;
        a.player.onGround = true;
        a.player.fallStartY = p.y;
        a.vital.fall = p.y;
      };
      place(*site);
      a.inventory.slots[3] = {7, 61, true};
      a.syncBag();
      a.stepGame(STEP, false, false);
      check(a.thermalContact.in && a.thermalMarks.any() && a.vital.health < 99,
            "real contact heats original plates once");
      auto hot = reload();
      auto hp = a.vital.health;
      frame(VY97_EVIDENCE_PREFIX "native-scorch-043.bmp");
      a.night = true;
      frame(VY97_EVIDENCE_PREFIX "native-scorch-night-043.bmp");
      a.night = false;
      check(a.vital.health == hp, "drawing flames does not add damage");
      auto marks = a.thermalMarks;
      a.paused = true;
      for (int i = 0; i < 60; ++i)
        a.stepGame(STEP, false, false);
      check(a.thermalMarks == marks && a.vital.health == hp,
            "pause freezes memory and thermal damage");
      a.paused = false;
      // A native20 record has no visual block: rebuild only the missing image at dt0, never a new
      // heat entry.
      auto meta = a.snapshot();
      meta.combat.reset(); meta.scorch.reset();
      auto legacy = parsePrototype(serializePrototype(a.world, a.player, a.bag, &meta));
      check(legacy.version == 20 && !legacy.meta.scorch, "native20 visual absence fixture");
      a.restoreRecord(legacy);
      check(a.thermalMarks.any() && a.vital.health == hp && a.player.t == legacy.motion.t,
            "native20 reconstruct image without damage or time");
      place(*dry);
      a.stepGame(.5, false, false);
      check(a.thermalMarks.any() && !a.thermalContact.in && a.vital.health == hp,
            "leave liquid retains only cooling visuals");
      auto cooling = reload();
      frame(VY97_EVIDENCE_PREFIX "native-scorch-cooling-043.bmp");
      for (int i = 0; i < 150; ++i)
        a.stepGame(STEP, false, false);
      check(!a.thermalMarks.any() && a.vital.health == hp,
            "soot fully cools without residual damage");
      frame();
      reload();
      // Repaired-checksum and decoded corruptions must be rejected before committing world/GL
      // identity.
      auto reject = [&](SaveRecord r) {
        auto before = raw();
        auto tex = a.art.terrainAtlas;
        bool fail = false;
        try {
          a.restoreRecord(r);
        } catch (...) {
          fail = true;
        }
        check(fail && raw() == before && a.art.terrainAtlas == tex,
              "bad visual state rejected atomically");
      };
      for (double value :
           {-1., 2.4000001, double(INFINITY), std::numeric_limits<double>::quiet_NaN()}) {
        auto r = parsePrototype(cooling);
        r.meta.scorch->p[0] = value;
        reject(r);
      }
      auto bad = hot;
      auto pos = bad.find("SCORCH21 "), end = bad.find('\n', pos);
      bad.replace(pos, end - pos, "SCORCH21 3 0 0 0 0 0 0 0 0 0 0 0 0 0");
      auto sum = bad.rfind("CHECKSUM ");
      bad.resize(sum);
      bad += "CHECKSUM " + std::to_string(saveChecksum(bad)) + "\n";
      bool fail = false;
      try {
        a.restoreRecord(parsePrototype(bad));
      } catch (...) {
        fail = true;
      }
      check(fail, "repaired checksum cannot bypass per-plate limits");
      // Return clears all soot and no plate memory contaminates a new planet.
      a.restoreRecord(parsePrototype(hot));
      a.blockGameInput = false;
      a.vital.health = .01;
      a.stepGame(STEP, false, false);
      check(a.rescue.phase == 1 && a.thermalMarks.any(),
            "fatal hot state starts existing recovery");
      for (int i = 0; i < 170 && a.rescue.phase; ++i)
        a.stepGame(STEP, false, false);
      check(a.vital.health == 100 && !a.thermalMarks.any() && !a.thermalContact.in,
            "return resets marks and restores health");
      reload();
      // Real boarding path clears marks; manually advancing visual cooldown cannot create cargo.
      place({ship::foot(a.world, a.access.x) - 8,
             actorSurface(a.world, ship::foot(a.world, a.access.x) - 16,
                          ship::foot(a.world, a.access.x))});
      a.thermalMarks.p.fill(2.4);
      SDL_Event e{};
      e.type = SDL_KEYDOWN;
      e.key.keysym.sym = SDLK_c;
      a.event(e);
      for (int i = 0; i < 400 && !a.access.aboard(); ++i)
        a.stepGame(STEP, false, false);
      check(a.access.aboard() && !a.thermalMarks.any(), "actual cabin entry clears scorch");
      reload();
      a.config.planetType = "garden";
      a.newGame();
      check(!a.thermalMarks.any() && a.surfaceLava.cells.empty(),
            "planet swap no visual contamination");
      frame();
      if (argc == 3 && std::string(argv[1]) == "--fixture") {
        atomicWrite(argv[2], hot);
        atomicWrite(std::string(argv[2]) + ".cooling", cooling);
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
    std::cout << "SCORCH_APP_PASS checks=" << checks << " frames=" << frames << " GL_ERRORS=0\n";
    return 0;
  } catch (const std::exception &e) {
    std::cerr << "SCORCH_APP_FAIL " << e.what() << '\n';
    SDL_Quit();
    return 1;
  }
}

int recovery102_regression_entry(int argc, char **argv) {
  try {
    auto root =
        std::filesystem::temp_directory_path() / ("voyager-return-" + std::to_string(getpid()));
    std::filesystem::create_directories(root);
    setenv("XDG_DATA_HOME", root.c_str(), 1);
    setenv("XDG_CONFIG_HOME", root.c_str(), 1);
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_GAMECONTROLLER))
      throw std::runtime_error(SDL_GetError());
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 1);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 4);
    auto win =
        SDL_CreateWindow("Recovery QA", 0, 0, 960, 540, SDL_WINDOW_OPENGL | SDL_WINDOW_HIDDEN);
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
      a.config.seed = 12345;
      a.config.planetType = "normal";
      a.newGame();
      a.front.nav.page = startup::Page::Game;
      a.front.nav.visible = true;
      a.blockGameInput = false;
      auto frame = [&]() {
        a.render(-1);
        ++frames;
        check(glGetError() == GL_NO_ERROR, "GL1.4 clean");
      };
      auto reload = [&]() {
        auto m = a.snapshot();
        auto raw = vy::serializePrototype(a.world, a.player, a.bag, &m);
        auto r = vy::parsePrototype(raw);
        check(r.version == 24 && r.meta.returns.has_value(), "save20 includes prior recovery continuation");
        a.restoreRecord(r);
        a.front.nav.page = startup::Page::Game;
        a.front.nav.visible = true;
        a.blockGameInput = false;
        return raw;
      };
      // Locate dry support; no invented world edits in end-to-end recovery.
      auto c = a.returnContext();
      std::optional<vy::recovery::Point> site;
      for (int x = 8; x < a.world.width(); x += 16) {
        vy::recovery::Point p{double(x), a.world.surfaceAt(x)};
        if (c.safe(p) && std::abs(vy::wrapDelta(c.doorX, x, a.world.width())) > 180) {
          site = p;
          break;
        }
      }
      check(bool(site), "dry natural support");
      a.player.putOnSurface(a.world, site->x);
      a.inventory = vy::Inventory{};
      a.inventory.slots[3] = {7, 61, true};
      a.inventory.slots[12] = {6, 12, false};
      a.cargoHold.slots[9] = {13, 31, true};
      a.syncBag();
      auto bag = a.inventory.slots, hold = a.cargoHold.slots;
      auto terrain = a.world.tiles;
      int mass = a.surfaceWater.mass();
      a.access.fuel = 37;
      double shipX = a.access.x, shipY = a.access.y;
      a.player.y -= 160;
      a.player.vx = a.player.vy = 0;
      a.player.onGround = false;
      a.player.fallStartY = a.player.y;
      a.vital.fall = a.player.y;
      a.vital.health = 5;
      for (int i = 0; i < 240 && !a.rescue.phase; ++i)
        a.stepGame(vy::STEP, false, false);
      check(a.rescue.phase == 1 && !a.inventory.used() && a.rescue.rows.size() == 1,
            "real fatal gravity landing seals EVA");
      check(a.cargoHold.slots == hold && a.rescue.rows[0].load == bag,
            "cargo untouched only EVA sealed");
      auto row = a.rescue.rows.front();
      frame();
      auto lost = reload();
      check(a.rescue.phase == 1 && a.vital.health == 0 && a.rescue.rows[0].load == bag,
            "reload lost no duplicated load");
      // Normal movement/mining/modal hotkeys cannot advance avatar during lost. Pause must freeze.
      auto key = [&](SDL_Keycode k) {
        SDL_Event e{};
        e.type = SDL_KEYDOWN;
        e.key.keysym.sym = k;
        a.event(e);
      };
      double px = a.player.x, py = a.player.y;
      key(SDLK_i);
      key(SDLK_k);
      key(SDLK_c);
      check(!a.packUI.open && !a.bookUI.open && !a.returnUI.open, "lost gates gameplay modals");
      key(SDLK_ESCAPE);
      double rt = a.rescue.time;
      a.stepGame(.5, false, false);
      check(a.rescue.time == rt, "pause freezes return timer");
      key(SDLK_ESCAPE);
      a.blockGameInput = false;
      auto fuel = a.access.fuel;
      for (int i = 0; i < 90 && a.rescue.phase == 1; ++i)
        a.stepGame(vy::STEP, true, true);
      check(a.rescue.phase == 2 && a.vital.health == 100, "lost to sync exactly once");
      check(a.access.x == shipX && a.access.y == shipY && a.access.fuel == fuel,
            "rescue neither moves nor refuels Alondra");
      check(a.player.x != px || a.player.y != py, "reconnect near Alondra");
      check(a.returnContext().safe({a.player.x, a.player.y}, true),
            "safe arrival supports real suit");
      frame();
      auto sync = reload();
      check(a.rescue.phase == 2 && a.rescue.rows.size() == 1, "reload sync remains sync");
      for (int i = 0; i < 60 && a.rescue.phase; ++i)
        a.stepGame(vy::STEP, false, false);
      check(!a.rescue.phase && a.vital.grace == 3, "sync to grace");
      check(a.inventory.used() == 0 && a.cargoHold.slots == hold && a.world.tiles == terrain &&
                a.surfaceWater.mass() == mass,
            "return preserves load cargo terrain fluid");
      // Keyboard, pad and pointer panel paths share a single model, no duplicated objects.
      a.blockGameInput = false;
      key(SDLK_i);
      check(a.packUI.open, "pack open");
      key(SDLK_l);
      check(a.returnUI.open && !a.packUI.open && !a.returnUI.box, "key ring keyboard");
      frame();
      a.padButton(1, true);
      check(!a.returnUI.open && a.packUI.open, "pad back to pack");
      a.padButton(11, true);
      check(a.returnUI.open, "pad stick opens key ring");
      a.returnAction(1);
      check(!a.rescue.selected, "turn guidance off");
      a.returnAction(0);
      check(a.rescue.selected == row.id, "turn guidance on");
      a.closeReturnUI();
      a.packUI.close();
      a.blockGameInput = false;
      auto anchor = a.rescue.rows[0].anchor;
      check(bool(anchor), "sealed physical case anchor");
      a.player.putOnSurface(a.world, anchor->x);
      a.player.y = anchor->y;
      a.player.onGround = true;
      a.vital.fall = a.player.y;
      a.vital.grace = 0;
      a.cameraX = vy::wrap(a.player.x - a.view().width() / 2, a.world.width());
      a.cameraY = a.player.y - a.view().followY();
      frame();
      a.ink.present(win);
      a.ink.capture(win, VY97_EVIDENCE_PREFIX "native-recovery-041.bmp");
      auto nearMeta = a.snapshot();
      auto nearCase = vy::serializePrototype(a.world, a.player, a.bag, &nearMeta);
      // Full bag opens modal and does not partially take anything; reload preserves refusal.
      a.inventory.slots.assign(16, vy::ItemStack{17, 64, false});
      a.syncBag();
      auto full = a.inventory.slots;
      key(SDLK_c);
      check(a.returnUI.open && a.returnUI.box && a.returnUI.notice > 0,
            "C full bag opens exact missing panel");
      a.returnAction(0);
      check(a.inventory.slots == full && a.rescue.rows.size() == 1, "refusal atomic");
      frame();
      auto fullMeta = a.snapshot();
      auto fullCase = vy::serializePrototype(a.world, a.player, a.bag, &fullMeta);
      reload();
      check(!a.returnUI.open && a.inventory.slots == full && a.rescue.rows[0].load == bag,
            "save blocked take no duplication");
      a.inventory = vy::Inventory{};
      a.syncBag();
      a.blockGameInput = false;
      key(SDLK_c);
      check(a.rescue.rows.empty() && a.inventory.slots == bag && !a.rescue.selected,
            "C complete exact pickup");
      key(SDLK_c);
      check(a.inventory.slots == bag && a.rescue.rows.empty(), "repeated C no second copy");
      reload();
      check(a.inventory.slots == bag && a.rescue.rows.empty(),
            "picked state stays picked after restart");
      // Empty EVA still reconnects, creates no counterfeit key.
      a.inventory = vy::Inventory{};
      a.syncBag();
      a.vital.health = 0;
      a.blockGameInput = false;
      a.stepGame(vy::STEP, false, false);
      check(a.rescue.phase == 1 && a.rescue.rows.empty(), "empty EVA return no load row");
      reload();
      for (int i = 0; i < 160 && a.rescue.phase; ++i)
        a.stepGame(vy::STEP, false, false);
      check(!a.rescue.phase && a.rescue.rows.empty() && !a.inventory.used(),
            "empty cycle completes");
      // Real gravity landing applies original fall formula once, only outside grace.
      a.player.putOnSurface(a.world, site->x);
      a.player.y -= 160;
      a.player.vx = a.player.vy = 0;
      a.player.onGround = false;
      a.player.fallStartY = a.player.y;
      a.vital.fall = a.player.y;
      a.vital.health = 100;
      a.vital.grace = 0;
      a.blockGameInput = false;
      int lands = 0;
      for (int i = 0; i < 240 && !a.player.onGround; ++i) {
        a.stepGame(vy::STEP, false, false);
        lands += a.player.events.land;
      }
      check(lands == 1 && a.vital.health == 91, "real ten-tile fall original nine damage");
      reload();
      a.blockGameInput = false;
      for (int i = 0; i < 30; ++i)
        a.stepGame(vy::STEP, false, false);
      check(a.vital.health == 91, "landing never reapplies after save");
      // Midfall reload preserves the same damage origin, then grace suppresses a full landing.
      a.player.putOnSurface(a.world, site->x);
      a.player.y -= 160;
      a.player.vx = a.player.vy = 0;
      a.player.onGround = false;
      a.player.fallStartY = a.player.y;
      a.vital.fall = a.player.y;
      a.vital.health = 100;
      a.vital.grace = 0;
      a.blockGameInput = false;
      for (int i = 0; i < 10; ++i)
        a.stepGame(vy::STEP, false, false);
      double fallOrigin = a.vital.fall, midY = a.player.y;
      reload();
      check(a.vital.fall == fallOrigin && a.player.y == midY, "midfall exact damage origin");
      for (int i = 0; i < 240 && !a.player.onGround; ++i)
        a.stepGame(vy::STEP, false, false);
      check(a.vital.health == 91, "midfall reload same landing damage");
      a.player.putOnSurface(a.world, site->x);
      a.player.y -= 160;
      a.player.vx = a.player.vy = 0;
      a.player.onGround = false;
      a.player.fallStartY = a.player.y;
      a.vital.fall = a.player.y;
      a.vital.health = 100;
      a.vital.grace = 3;
      a.blockGameInput = false;
      for (int i = 0; i < 240 && !a.player.onGround; ++i)
        a.stepGame(vy::STEP, false, false);
      check(a.player.onGround && a.vital.health == 100, "grace prevents full landing damage");
      a.vital.health = 91;
      a.vital.grace = 0;
      // Native19 rejects malformed vitality transactionally: old state is unchanged.
      auto live = a.snapshot();
      auto raw = vy::serializePrototype(a.world, a.player, a.bag, &live);
      auto corrupted = raw;
      auto start = corrupted.find("VITAL19 ");
      auto end = corrupted.find('\n', start);
      corrupted.replace(start, end - start, "VITAL19 1 0 0 0");
      auto checksum = corrupted.rfind("CHECKSUM ");
      corrupted.resize(checksum);
      corrupted += "CHECKSUM " + std::to_string(vy::saveChecksum(corrupted)) + "\n";
      bool reject = false;
      try {
        a.restoreRecord(vy::parsePrototype(corrupted));
      } catch (...) {
        reject = true;
      }
      check(reject && a.vital.health == 91, "corrupt recovery rejected atomically");
      for (int kind = 0; kind < 3; ++kind) {
        auto bad = vy::parsePrototype(raw);
        auto &state = bad.meta.returns->first;
        auto &v = bad.meta.returns->second;
        if (kind == 0)
          v.health = 0;
        else if (kind == 1) {
          state.phase = 1;
          v.health = 100;
        } else {
          state.phase = 1;
          v.health = 0;
          bad.meta.inventory->add(7, 1);
        }
        bool rejected = false;
        try {
          a.restoreRecord(bad);
        } catch (...) {
          rejected = true;
        }
        check(rejected && a.vital.health == 91 && a.rescue.phase == 0,
              "direct incoherent return rejected atomically");
      }
      // Explicit18 metadata retains no damage; source historical saves never acquire health
      // silently.
      live.returns.reset();live.lava.reset(); live.combat.reset(); live.scorch.reset();live.inLava=false;
      auto legacy = vy::serializePrototype(a.world, a.player, a.bag, &live);
      auto r = vy::parsePrototype(legacy);
      check(r.version == 18 && !r.meta.returns, "legacy18 still parses");
      a.restoreRecord(r);
      check(!a.vital.enabled && !a.rescue.enabled, "legacy absence remains absent");
      if (argc == 3 && std::string(argv[1]) == "--fixture") {
        vy::atomicWrite(argv[2], lost);
        vy::atomicWrite(std::string(argv[2]) + ".case", nearCase);
        vy::atomicWrite(std::string(argv[2]) + ".full", fullCase);
        vy::atomicWrite(std::string(argv[2]) + ".sync", sync);
        vy::atomicWrite(std::string(argv[2]) + ".live", raw);
      }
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
    std::cout << "RECOVERY_APP_PASS checks=" << checks << " frames=" << frames << " GL_ERRORS=0\n";
    return 0;
  } catch (const std::exception &e) {
    std::cerr << "RECOVERY_APP_FAIL " << e.what() << "\n";
    SDL_Quit();
    return 1;
  }
}

int ecology102_regression_entry() {
  try {
    auto root =
        std::filesystem::temp_directory_path() / ("voyager-ecology-" + std::to_string(getpid()));
    std::filesystem::create_directories(root);
    setenv("XDG_DATA_HOME", root.c_str(), 1);
    setenv("XDG_CONFIG_HOME", root.c_str(), 1);
    if (SDL_Init(SDL_INIT_VIDEO))
      throw std::runtime_error(SDL_GetError());
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 1);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 4);
    auto win =
        SDL_CreateWindow("Ecology QA", 0, 0, 480, 270, SDL_WINDOW_OPENGL | SDL_WINDOW_HIDDEN);
    auto gl = SDL_GL_CreateContext(win);
    if (!gl)
      throw std::runtime_error(SDL_GetError());
    int checks = 0, renders = 0;
    auto check = [&](bool b, const char *s) {
      ++checks;
      if (!b)
        throw std::runtime_error(s);
    };
    {
      App app;
      app.win = win;
      app.ink.init("assets");
      app.front.init("assets", true);
      app.newGame();
      app.front.nav.visible = true;
      app.front.nav.page = startup::Page::Game;
      auto foliage = [&]() {
        app.ink.begin(win);
        glClearColor(.1, .1, .1, 1);
        glClear(GL_COLOR_BUFFER_BIT);
        app.syncView();
        app.worldProjection(true);
        app.art.foliage(app.ink, app.cameraX, app.cameraY, qualities[app.config.quality]);
        app.worldProjection(false);
        app.ink.end();
        std::vector<uint8_t> out(480 * 270 * 4);
        glReadPixels(0, 0, 480, 270, GL_RGBA, GL_UNSIGNED_BYTE, out.data());
        ++renders;
        return out;
      };
      for (const auto &kind : {"tree", "plant", "full", "support"}) {
        EcologyFixture f(kind);
        app.restoreRecord(parsePrototype(f.raw()));
        auto before = foliage();
        auto initial = app.inventory;
        for (int frame = 0; frame < 160; frame++) {
          app.updateTool(1. / 60, true, true, f.aimX, f.aimY, 0);
          if (app.floraTool.stopped || app.mined)
            break;
        }
        check(f.tree ? app.art.vegetation().nativeTrees[f.index].cut : app.art.vegetation().nativePlants[f.index].cut,
              "live flora removed");
        auto after = foliage();
        check(before != after,
              "cut vegetation disappears from GL render without stale cached image");
        if (std::string(kind) == "full")
          check(app.inventory == initial,
                "original full bag destroys tree but does not invent stock");
        else if (std::string(kind) == "plant")
          check(app.inventory.count(9) + app.inventory.count(10) == 1, "plant yields one material");
        else
          check(app.inventory.count(8) > 0, "tree/support yields wood");
        if (std::string(kind) == "support")
          check(app.mined == 1, "support removal happens in mining path");
        auto meta = app.snapshot();
        auto raw = serializePrototype(app.world, app.player, app.bag, &meta);
        auto inventory = app.inventory;
        auto rng = app.floraRandom.a;
        auto removed = meta.flora;
        auto texture = app.art.terrainAtlas;
        auto invalid = parsePrototype(raw);
        invalid.meta.flora->plants++;
        bool rejected = false;
        try {
          app.restoreRecord(invalid);
        } catch (...) {
          rejected = true;
        }
        check(rejected && app.inventory == inventory && app.floraRandom.a == rng &&
                  app.art.terrainAtlas == texture,
              "bad ecology cannot replace App stock/RNG/GL");
        SaveRepository repo;
        auto dir = root / kind;
        std::filesystem::create_directories(dir);
        repo.init(dir);
        repo.save(0, app.world, app.player, app.bag, meta);
        repo.save(3, app.world, app.player, app.bag, meta, false, true);
        auto ids = repo.importEntries({{raw, meta.timestamp, 0}}, app.world, repo.bankRaw);
        check(repo.exportEntries(ids)[0].raw == raw, "flora exchange exact bytes");
        for (int slot : {0, 3, 4}) {
          app.restoreRecord(parsePrototype(repo.rawRecord(slot)));
          auto state =
              ecology::capture(app.art.vegetation().nativeTrees, app.art.vegetation().nativePlants, app.floraRandom.a);
          check(app.inventory == inventory && state.cutTrees == removed->cutTrees &&
                    state.cutPlants == removed->cutPlants && state.random == rng,
                "manual/auto/import flora restore");
        }
        if (std::string(kind) != "support") {
          for (int frame = 0; frame < 50; frame++)
            app.updateTool(1. / 60, true, true, f.aimX, f.aimY, 0);
          check(app.inventory == inventory,
                "reharvest after load cannot duplicate vegetation loot");
        }
      }
      app.newGame();
      check(std::none_of(app.art.vegetation().nativeTrees.begin(), app.art.vegetation().nativeTrees.end(),
                         [](const auto &t) { return t.cut; }) &&
                std::none_of(app.art.vegetation().nativePlants.begin(), app.art.vegetation().nativePlants.end(),
                             [](const auto &p) { return p.cut; }),
            "new game resets ecology");
      app.art.destroy(app.ink);
      app.front.destroy(app.ink);
    }
    check(glGetError() == GL_NO_ERROR, "GL errors");
    SDL_GL_DeleteContext(gl);
    SDL_DestroyWindow(win);
    SDL_Quit();
    std::filesystem::remove_all(root);
    std::cout << "PASS " << checks << " ecology game checks " << sizeof(void *) * 8
              << "-bit; foliage renders=" << renders
              << "; harvesting/support/v9/CPU-GL rollback GL_ERRORS=0.\n";
    return 0;
  } catch (const std::exception &e) {
    std::cerr << "FAIL ecology game: " << e.what() << '\n';
    SDL_Quit();
    return 1;
  }
}

int cultivation102_regression_entry() {
  try {
    auto root = std::filesystem::temp_directory_path() /
                ("voyager-cultivation-" + std::to_string(getpid()));
    std::filesystem::create_directories(root);
    setenv("XDG_DATA_HOME", root.c_str(), 1);
    setenv("XDG_CONFIG_HOME", root.c_str(), 1);
    if (SDL_Init(SDL_INIT_VIDEO))
      throw std::runtime_error(SDL_GetError());
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 1);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 4);
    auto win =
        SDL_CreateWindow("Cultivation QA", 0, 0, 480, 270, SDL_WINDOW_OPENGL | SDL_WINDOW_HIDDEN);
    auto gl = SDL_GL_CreateContext(win);
    if (!gl)
      throw std::runtime_error(SDL_GetError());
    int checks = 0, renders = 0;
    auto check = [&](bool b, const char *s) {
      ++checks;
      if (!b)
        throw std::runtime_error(s);
    };
    {
      App app;
      app.win = win;
      app.ink.init("assets");
      app.front.init("assets", true);
      app.newGame();
      app.front.nav.visible = true;
      app.front.nav.page = startup::Page::Game;
      auto foliage = [&]() {
        app.ink.begin(win);
        glClearColor(.1, .1, .1, 1);
        glClear(GL_COLOR_BUFFER_BIT);
        app.syncView();
        app.worldProjection(true);
        app.art.foliage(app.ink, app.cameraX, app.cameraY, qualities[app.config.quality]);
        app.worldProjection(false);
        app.ink.end();
        std::vector<uint8_t> out(480 * 270 * 4);
        glReadPixels(0, 0, 480, 270, GL_RGBA, GL_UNSIGNED_BYTE, out.data());
        ++renders;
        return out;
      };
      CultivationFixture f;
      app.restoreRecord(parsePrototype(f.raw()));
      auto generated = app.art.vegetation().nativeTrees.size();
      app.packUI.show();
      app.packUI.selected = 3;
      auto panel = app.packUI.render(app.inventory, true, &app.cargoHold,
                                     cargo::link(app.cargoContext()), app.access.free());
      bool enabled = false;
      for (auto c : app.packUI.controls)
        if (c.id == 301)
          enabled = c.enabled;
      check(enabled, "Plant button enabled on selected seeds");
      auto before = foliage();
      app.packCommand(301);
      check(app.art.vegetation().nativeTrees.size() == generated + 1 && app.inventory.slots[3].n == 2 &&
                app.inventory.slots[3].favorite,
            "production pack action plants favorite selected seed");
      auto sprout = foliage();
      check(before != sprout, "new sprout visible immediately");
      app.step(1, false, false);
      check(app.art.vegetation().nativeTrees.back().time == 0, "inventory pauses growth");
      app.packCommand(301);
      check(app.inventory.slots[3].n == 2 && app.art.vegetation().nativeTrees.size() == generated + 1,
            "repeat plant on occupied column no debit");
      app.packUI.close();
      app.paused = true;
      app.step(1, false, false);
      check(app.art.vegetation().nativeTrees.back().time == 0, "pause freezes growth");
      app.paused = false;
      app.blockGameInput = false;
      app.growTrees(13.875);
      check(app.art.vegetation().nativeTrees.back().phase == 0, "sprout timing before threshold");
      auto snap = app.snapshot();
      auto raw = serializePrototype(app.world, app.player, app.bag, &snap);
      check(parsePrototype(raw).version == 24, "production writes v15");
      auto texture = app.art.terrainAtlas;
      auto bad = parsePrototype(raw);
      bad.meta.garden->back().column = app.world.cols;
      bool rejected = false;
      try {
        app.restoreRecord(bad);
      } catch (...) {
        rejected = true;
      }
      check(rejected && app.art.terrainAtlas == texture &&
                app.art.vegetation().nativeTrees.back().time == 13.875 && app.inventory.slots[3].n == 2,
            "bad garden load preserves live CPU/GL/stock");
      SaveRepository repo;
      auto dir = root / "saves";
      std::filesystem::create_directories(dir);
      repo.init(dir);
      repo.save(0, app.world, app.player, app.bag, snap);
      repo.save(3, app.world, app.player, app.bag, snap, false, true);
      auto ids = repo.importEntries({{raw, snap.timestamp, 0}}, app.world, repo.bankRaw);
      check(repo.exportEntries(ids)[0].raw == raw, "garden exchange exact bytes");
      for (int slot : {0, 3, 4}) {
        app.restoreRecord(parsePrototype(repo.rawRecord(slot)));
        check(app.art.vegetation().nativeTrees.back().time == 13.875 && app.art.vegetation().nativeTrees.back().phase == 0 &&
                  app.inventory.slots[3].n == 2,
              "manual/auto/import exact planted continuation");
      }
      foliage();
      texture = app.art.terrainAtlas;
      app.growTrees(.125);
      check(app.art.vegetation().nativeTrees.back().phase == 1 && app.art.vegetation().nativeTrees.back().time == 0,
            "14-second young transition");
      check(app.art.terrainAtlas == texture, "growth does not rebuild terrain atlas");
      auto young = foliage();
      check(young != sprout, "young tree invalidates cached sprout texture");
      app.growTrees(33.875);
      check(app.art.vegetation().nativeTrees.back().phase == 1, "young stage duration");
      app.growTrees(.125);
      auto adult = foliage();
      check(app.art.vegetation().nativeTrees.back().phase == 2 && adult != young,
            "34-second adult transition replaces young cached texture");
      app.growTrees(100);
      check(app.art.vegetation().nativeTrees.back().time == 0 && app.art.vegetation().nativeTrees.back().phase == 2,
            "adult stops growth clock");
      auto target = app.art.vegetation().nativeTrees.back();
      bool found = false;
      double ax = 0, ay = 0;
      for (int dy = -2; dy > -100 && !found; --dy)
        for (int dx = -20; dx <= 20 && !found; ++dx) {
          auto q = app.floraTool.point(app.world, app.art.vegetation().nativeTrees, app.art.vegetation().nativePlants,
                                       app.art.vegetation().forestTrees, app.art.vegetation().treeLibrary,
                                       target.x + dx + .25, target.y + dy + .25);
          if (q && q->tree && q->index == generated &&
              !drill::point(app.world, target.x + dx + .25, target.y + dy + .25)) {
            found = true;
            ax = target.x + dx + .25;
            ay = target.y + dy + .25;
          }
        }
      check(found, "grown tree original botanical mask selectable");
      for (int n = 0; n < 30 && !app.floraTool.stopped; ++n)
        app.updateTool(1. / 60, true, true, ax, ay, 0);
      check(app.art.vegetation().nativeTrees.back().cut && app.inventory.count(8) > 0,
            "planted adult yields wood through production harvest");
      check(app.snapshot().garden->empty(), "cut planted adult excluded from save");
      app.packUI.show();
      app.packUI.selected = 3;
      app.packCommand(301);
      check(app.art.vegetation().nativeTrees.size() == generated + 1 && !app.art.vegetation().nativeTrees.back().cut &&
                app.art.vegetation().nativeTrees.back().phase == 0,
            "replant compacts cut tree safely");
      auto replanted = foliage();
      check(replanted == sprout, "reused image index cannot retain adult texture");
      app.packUI.close();
      app.floraTool.reset();
      int tx = f.column, ty = int(app.art.vegetation().nativeTrees.back().y / TILE);
      for (int n = 0; n < 150 && !app.mined; ++n)
        app.updateTool(1. / 60, true, true, (tx + .5) * TILE, (ty + .5) * TILE, 0);
      check(app.mined == 1 && app.art.vegetation().nativeTrees.back().cut && app.snapshot().garden->empty(),
            "mining planted support removes sprout from persisted garden");
      // Seed in a cabin is not an authorization shortcut; UI reason and execution agree.
      app.restoreRecord(parsePrototype(f.raw()));
      app.access.phase = "ready";
      app.packUI.show();
      app.packUI.selected = 3;
      auto stock = app.inventory;
      app.packCommand(301);
      check(app.inventory == stock && app.art.vegetation().nativeTrees.size() == generated,
            "seated planting denied without consuming seed");
      app.newGame();
      check(app.snapshot().garden->empty(), "new game clears garden");
      app.art.destroy(app.ink);
      app.front.destroy(app.ink);
    }
    check(glGetError() == GL_NO_ERROR, "GL error");
    SDL_GL_DeleteContext(gl);
    SDL_DestroyWindow(win);
    SDL_Quit();
    std::filesystem::remove_all(root);
    std::cout << "PASS " << checks << " cultivation game checks " << sizeof(void *) * 8
              << "-bit; foliage renders=" << renders
              << "; pack/3stages/cache/harvest/replant/support/v10 GL_ERRORS=0.\n";
    return 0;
  } catch (const std::exception &e) {
    std::cerr << "FAIL cultivation game: " << e.what() << '\n';
    SDL_Quit();
    return 1;
  }
}

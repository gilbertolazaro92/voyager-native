#define main voyager_application_entry
#include "../src/main.cpp"
#undef main
int main(int argc, char **argv) {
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
      a.ink.capture(win, "qa/native-lava-042.bmp");
      a.night = true;
      frame();
      a.ink.present(win);
      a.ink.capture(win, "qa/native-lava-night-042.bmp");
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

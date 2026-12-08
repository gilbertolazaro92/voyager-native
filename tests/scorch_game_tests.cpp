#define main voyager_application_entry
#include "../src/main.cpp"
#undef main
int main(int argc, char **argv) {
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
      frame("qa/native-scorch-043.bmp");
      a.night = true;
      frame("qa/native-scorch-night-043.bmp");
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
      frame("qa/native-scorch-cooling-043.bmp");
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

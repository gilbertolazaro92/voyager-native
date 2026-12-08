#define main voyager_application_entry
#include "../src/main.cpp"
#undef main
int main(int argc, char **argv) {
  try {
    auto root =
        std::filesystem::temp_directory_path() / ("voyager-pocket-" + std::to_string(getpid()));
    std::filesystem::create_directories(root);
    setenv("XDG_DATA_HOME", root.c_str(), 1);
    setenv("XDG_CONFIG_HOME", root.c_str(), 1);
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_GAMECONTROLLER))
      throw std::runtime_error(SDL_GetError());
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 1);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 4);
    auto win = SDL_CreateWindow("Pocket QA", 0, 0, 960, 540, SDL_WINDOW_OPENGL | SDL_WINDOW_HIDDEN);
    auto gl = SDL_GL_CreateContext(win);
    if (!gl)
      throw std::runtime_error(SDL_GetError());
    int checks = 0, frames = 0;
    auto ck = [&](bool b, const char *s) {
      ++checks;
      if (!b)
        throw std::runtime_error(s);
    };
    {
      App a;
      a.win = win;
      a.ink.init("assets");
      a.front.init("assets", true);
      a.config.planetType = "garden";
      a.config.planetExtra = 192;
      bool found = false;
      for (uint32_t seed = 0; seed < 100 && !found; ++seed) {
        a.config.seed = seed;
        a.newGame();
        found = bool(a.prairieLife.pocketTx);
      }
      ck(found, "Natural expanded compact garden exists");
      a.front.nav.page = startup::Page::Game;
      a.front.nav.visible = true;
      a.blockGameInput = false;
      a.help = false;
      int tx = *a.prairieLife.pocketTx;
      auto at = a.prairieLife.groups[0].site.x;
      ck(a.world.cols == 448 && a.prairieLife.groups.size() == 1 && a.sailLife.pairs.size() == 1,
         "Three tripods two birds in compact only");
      auto focus = [&]() {
        a.player.putOnSurface(a.world, at - 48);
        a.player.fallStartY = a.vital.fall = a.player.y;
        a.cameraX = wrap(at - a.view().width() / 2, a.world.width());
        a.cameraY = a.prairieLife.groups[0].site.y - 170;
      };
      focus();
      auto raw = [&]() {
        auto m = a.snapshot();
        m.timestamp = 1800000000000ll;
        return serializePrototype(a.world, a.player, a.bag, &m);
      };
      auto wildlife = [&]() {
        std::ostringstream o;
        o << std::setprecision(17);
        prairie::write(o, a.prairieLife);
        sail::write(o, a.sailLife);
        return o.str();
      };
      auto restore = [&](const std::string &s) {
        a.restoreRecord(parsePrototype(s));
        a.front.nav.page = startup::Page::Game;
        a.front.nav.visible = true;
        a.blockGameInput = false;
      };
      auto initial = raw();
      ck(parsePrototype(initial).version == 24, "Full native24 compact continuation");
      auto tiles = a.world.tiles;
      auto before = wildlife();
      a.render(-1);
      ++frames;
      ck(!glGetError() && before == wildlife() && tiles == a.world.tiles, "Pure compact GL render");
      a.ink.present(win);
      a.ink.capture(win, "qa/native-pocket-field-046.bmp");
      for (int i = 0; i < 180; ++i)
        a.stepGame(STEP, false, false);
      auto saved = raw(), expected = wildlife();
      for (int i = 0; i < 90; ++i)
        a.stepGame(STEP, false, false);
      auto continuation = wildlife();
      restore(saved);
      ck(expected == wildlife(), "Exact fauna/bird load");
      for (int i = 0; i < 90; ++i)
        a.stepGame(STEP, false, false);
      ck(continuation == wildlife(), "Deterministic compact continuation");
      a.paused = true;
      before = wildlife();
      for (int i = 0; i < 60; ++i)
        a.stepGame(STEP, false, false);
      ck(before == wildlife(), "Pause freezes compact life");
      a.paused = false;
      // Actual Unit::step flash reaches game wildlife wrapper, not just direct herd fixture.
      restore(initial);
      focus();
      a.encounter.unit.fire = true;
      a.encounter.unit.waitRelease = false;
      a.encounter.unit.flash = .065;
      a.prairieLife.groups[0].pasture.reset();
      a.stepGame(STEP, false, false);
      ck(a.prairieLife.groups[0].pasture && a.prairieLife.groups[0].pasture->reason == "disparo",
         "Game shot flash scares fauna");
      auto shot = raw();
      a.render(-1);
      ++frames;
      ck(!glGetError(), "Shot GL clean");
      a.ink.present(win);
      a.ink.capture(win, "qa/native-pocket-alert-046.bmp");
      a.restoreRecord(parsePrototype(shot));
      ck(a.prairieLife.groups[0].pasture->reason == "disparo", "Alert reason survives save");
      // An invalid fixed coordinate is rejected transactionally. Checksum is recomputed, not
      // bypassed.
      auto corrupt = initial;
      auto pos = corrupt.find("PRAIRIE24 ");
      ck(pos != std::string::npos, "Compact marker exists");
      auto end = corrupt.find(' ', pos + 10);
      corrupt.replace(pos + 10, end - (pos + 10), std::to_string(a.world.cols));
      corrupt.resize(corrupt.rfind("CHECKSUM "));
      corrupt += "CHECKSUM " + std::to_string(saveChecksum(corrupt)) + "\n";
      before = wildlife();
      bool rejected = false;
      try {
        restore(corrupt);
      } catch (...) {
        rejected = true;
      }
      ck(rejected && before == wildlife(), "Corrupt coordinate leaves live fauna unchanged");
      // Empty historical life never receives a compact patch on load/resave.
      restore(initial);
      a.prairieLife.groups.clear();
      a.prairieLife.pocketTx.reset();
      a.sailLife.pairs.clear();
      auto empty = raw();
      empty.replace(0, empty.find('\n'), "VOYAGER-NATIVE-PROTOTYPE 23");
      empty.resize(empty.rfind("CHECKSUM "));
      empty += "CHECKSUM " + std::to_string(saveChecksum(empty)) + "\n";
      restore(empty);
      ck(a.prairieLife.groups.empty() && !a.prairieLife.pocketTx && a.sailLife.pairs.empty(),
         "Legacy23 absence preserved");
      restore(raw());
      ck(a.prairieLife.groups.empty(), "Resave never invents fauna");
      // Selector is shared by mouse/keyboard/controller; config persists only future recipes.
      a.front.change(startup::Page::Seed);
      a.front.setExtraDraft(0);
      a.front.typeDraft = 1;
      a.front.seedDraft = 3;
      a.front.nav.index = 5;
      SDL_Event pad{};
      pad.type = SDL_CONTROLLERBUTTONDOWN;
      pad.cbutton.button = SDL_CONTROLLER_BUTTON_DPAD_LEFT;
      a.front.event(a, pad);
      ck(a.front.extraDraft == 3 && a.front.nav.index == 5,
         "Pad horizon wraps left without focus loss");
      pad.cbutton.button = SDL_CONTROLLER_BUTTON_DPAD_RIGHT;
      a.front.event(a, pad);
      ck(a.front.extraDraft == 0, "Pad horizon right restores default");
      a.front.activate(a);
      ck(a.front.extraDraft == 1, "Selector horizon cycles");
      a.front.nav.index = 1;
      a.front.activate(a);
      ck(a.config.planetExtra == 96, "Selector applies future horizon");
      auto config = loadConfig(userDir(true) / "settings.txt");
      ck(config.planetExtra == 96, "Future horizon persisted");
      ck(a.world.cols == 448, "Selector cannot mutate current terrain");
      restore(initial);
      focus();
      if (argc == 3 && std::string(argv[1]) == "--fixture")
        std::ofstream(argv[2]) << raw();
      std::cout << "POCKET_GAME46_PASS checks=" << checks << " frames=" << frames << " tx=" << tx
                << " seed=" << a.world.seed << " GL_ERRORS=0\n";
    }
    SDL_GL_DeleteContext(gl);
    SDL_DestroyWindow(win);
    SDL_Quit();
    std::filesystem::remove_all(root);
  } catch (const std::exception &e) {
    std::cerr << "POCKET_GAME46_FAIL " << e.what() << '\n';
    return 1;
  }
}

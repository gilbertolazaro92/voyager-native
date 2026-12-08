#define main voyager_application_entry
#include "../src/main.cpp"
#undef main
#include "prairie_fixture.hpp"
std::string fauna(const prairie::Life &l) {
  std::ostringstream o;
  o << std::setprecision(17);
  prairie::write(o, l);
  return o.str();
}
int main(int argc, char **argv) {
  try {
    auto root =
        std::filesystem::temp_directory_path() / ("voyager-prairie-" + std::to_string(getpid()));
    std::filesystem::create_directories(root);
    setenv("XDG_DATA_HOME", root.c_str(), 1);
    setenv("XDG_CONFIG_HOME", root.c_str(), 1);
    if (SDL_Init(SDL_INIT_VIDEO))
      throw std::runtime_error(SDL_GetError());
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 1);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 4);
    auto win =
        SDL_CreateWindow("Prairie QA", 0, 0, 960, 540, SDL_WINDOW_OPENGL | SDL_WINDOW_HIDDEN);
    auto gl = SDL_GL_CreateContext(win);
    check(gl, "GL1.4 context");
    int frames = 0, maxRGB = 0;
    {
      App app;
      app.win = win;
      app.ink.init("assets");
      app.front.init("assets", true);
      app.front.nav.visible = true;
      app.front.nav.page = startup::Page::Game;
      app.config.seed = 27;
      app.config.planetType = "garden";
      app.newGame();
      app.help = false;
      app.blockGameInput = false;
      check(app.prairieLife.enabled && app.prairieLife.groups.size() == 1,
            "fresh garden27 has historical primary group");
      auto site = app.prairieLife.groups.front().site;
      app.player.putOnSurface(app.world, site.x + 115);
      app.cameraX = site.x - 240;
      app.cameraY = site.y - 182;
      if (argc == 3 && std::string(argv[1]) == "--fixture") {
        auto snap = app.snapshot();
        savePrototype(argv[2], app.world, app.player, app.bag, &snap);
        std::cout << "PRAIRIE_FIXTURE x=" << app.player.x << " tx=" << site.tx << '\n';
        app.reliefArt.destroy(app.ink);
        app.lightArt.destroy(app.ink);
        app.art.destroy(app.ink);
        app.front.destroy(app.ink);
        SDL_GL_DeleteContext(gl);
        SDL_DestroyWindow(win);
        SDL_Quit();
        std::filesystem::remove_all(root);
        return 0;
      }
      // Actual fixed-function GL batch, all independent original tripod poses on opaque
      // backgrounds.
      std::ifstream ai("reference/prairie-1.6.7/art.txt");
      auto rgba = unzip("reference/prairie-1.6.7/rgba.gz");
      int kind, frame = 0;
      while (ai >> kind) {
        auto a = readAnimal(ai);
        app.ink.begin(win);
        glViewport(0, 0, 128, 96);
        glMatrixMode(GL_PROJECTION);
        glLoadIdentity();
        glOrtho(0, 128, 96, 0, -1, 1);
        glMatrixMode(GL_MODELVIEW);
        glLoadIdentity();
        glClearColor(37 / 255.f, 51 / 255.f, 63 / 255.f, 1);
        glClear(GL_COLOR_BUFFER_BIT);
        tripod(fixture(kind), a, 56, 78,
               [&](double x, double y, double w, double h, const char *c) {
                 app.ink.rect(x, y, w, h, SceneArt::color(startup::rgb(c)));
               });
        app.ink.end();
        std::vector<uint8_t> out(128 * 96 * 4);
        glReadPixels(0, 0, 128, 96, GL_RGBA, GL_UNSIGNED_BYTE, out.data());
        int err = 0;
        for (int y = 0; y < 96; ++y)
          for (int x = 0; x < 128; ++x) {
            size_t dst = ((95 - y) * 128 + x) * 4,
                   src = (size_t(frame) * 128 * 96 + y * 128 + x) * 4;
            for (int c = 0; c < 3; ++c) {
              int want = uint8_t(rgba[src + 3]) ? uint8_t(rgba[src + c])
                                                : std::array<int, 3>{37, 51, 63}[c];
              err = std::max(err, std::abs(int(out[dst + c]) - want));
            }
          }
        maxRGB = std::max(maxRGB, err);
        check(err <= 1, "GPU original RGBA maxRGB1");
        ++frame;
        ++frames;
      }
      check(frame == 512, "all GL poses");
      // Core application step, no independent fauna clock on pause/modal screens.
      app.step(1. / 30, false, false);
      check(app.prairieLife.groups.front().active, "real production activates group");
      check(app.prairieLife.groups.front().pasture.has_value(), "production herd update");
      auto prior = fauna(app.prairieLife);
      for (int modal = 0; modal < 5; ++modal) {
        app.paused = modal == 0;
        app.help = modal == 1;
        app.settings = modal == 2;
        app.packUI.open = modal == 3;
        if (modal == 4)
          app.front.nav.page = startup::Page::Title;
        app.step(.1, false, false);
        check(fauna(app.prairieLife) == prior, "modal freezes fauna exactly");
      }
      app.paused = app.help = app.settings = app.packUI.open = false;
      app.front.nav.page = startup::Page::Game;
      auto snap = app.snapshot();
      auto raw = serializePrototype(app.world, app.player, app.bag, &snap);
      auto parsed = parsePrototype(raw);
      check(parsed.version == 24 && parsed.meta.prairie && fauna(*parsed.meta.prairie) == prior,
            "v13 exact complete fauna snapshot");
      app.restoreRecord(parsed);
      check(fauna(app.prairieLife) == prior, "v13 app restore exact");
      // Continue real native generated topology through EVA, jet, rain, mining and repeated
      // reloads.
      generation::Planet planet =
          regenerate(parsed.meta.identity); // regenerated immutable reference
      auto resumed = app.prairieLife;
      World w = app.world;
      std::vector<generation::Biome> b = app.art.vegetation().nativeBiomes;
      auto plants = app.art.vegetation().nativePlants;
      for (int i = 0; i < 2400; ++i) {
        double dt = 1. / 30;
        auto &g = app.prairieLife.groups.front();
        std::optional<Eye> e;
        if ((i / 100) % 3)
          e = Eye{wrap(site.x + (i % 2 ? 40 : -50), w.width()), site.y - 24};
        double power = (i / 200) % 3 == 1 ? .5 : 0;
        Weather wet{(i / 150) % 3 == 1, (i / 150) % 3 == 1 ? .8 : 0};
        if (i == 900 || i == 1300) {
          int col = site.tx + 2;
          int row = int(w.surface[wrapi(col, w.cols)] / 16);
          w.mine(col, row);
          w.refresh(wrapi(col, w.cols));
        }
        g.clock += dt;
        herdStep(w, b, plants, g, wet, e, power, false, {}, dt);
        auto &q = resumed.groups.front();
        q.clock += dt;
        herdStep(w, b, plants, q, wet, e, power, false, {}, dt);
        check(fauna(app.prairieLife) == fauna(resumed),
              "exact deterministic continuation after load");
        if (i % 37 == 0) {
          std::istringstream in(fauna(resumed));
          resumed = prairie::read(in, planet);
        }
      }
      // Do not retroactively add fauna to v12 gardens, including after upgrading and saving.
      snap = app.snapshot();
      snap.prairie.reset();
      snap.sails.reset();
      snap.heat.reset();
      snap.water.reset();
      snap.lava.reset(); snap.combat.reset(); snap.scorch.reset();snap.inLava=false;
      snap.book.reset();
      auto legacy = serializePrototype(app.world, app.player, app.bag, &snap);
      check(parsePrototype(legacy).version == 12, "explicit v12 garden fixture");
      app.restoreRecord(parsePrototype(legacy));
      check(!app.prairieLife.enabled && app.prairieLife.groups.empty(),
            "v12 garden preserves fauna absence");
      snap = app.snapshot();
      app.restoreRecord(parsePrototype(serializePrototype(app.world, app.player, app.bag, &snap)));
      check(!app.prairieLife.enabled && app.prairieLife.groups.empty(), "v13 optout persists");
      // Invalid fauna records fail transactionally, even with a freshly recomputed outer checksum.
      app.config.seed = 27;
      app.config.planetType = "garden";
      app.newGame();
      app.player.putOnSurface(app.world, site.x + 115);
      snap = app.snapshot();
      raw = serializePrototype(app.world, app.player, app.bag, &snap);
      prior = fauna(app.prairieLife);
      for (const auto &bad :
           std::vector<std::pair<std::string, std::string>>{{"PRAIRIE13 1 1", "PRAIRIE13 1 5"},
                                                            {"PRAIRIE13 1 1", "PRAIRIE13 0 1"},
                                                            {"PRAIRIE13 1 1", "PRAIRIE13 2 1"}}) {
        auto v = raw;
        auto pos = v.find(bad.first);
        check(pos != std::string::npos, "mutation found");
        v.replace(pos, bad.first.size(), bad.second);
        v = v.substr(0, v.find("CHECKSUM "));
        v += "CHECKSUM " + std::to_string(saveChecksum(v)) + "\n";
        bool reject = false;
        try {
          app.restoreRecord(parsePrototype(v));
        } catch (...) {
          reject = true;
        }
        check(reject && fauna(app.prairieLife) == prior,
              "malformed fauna rejected without mutation");
      }
      // Fuzz individual dynamic fields with a valid outer checksum: reject instead of accepting
      // NaNs, impossible poses, foreign site IDs, fractional directions and unbounded timers.
      auto begin = raw.find("PRAIRIE13 "), end = raw.find("META2 ", begin);
      std::vector<std::vector<std::string>> fields;
      std::istringstream rows(raw.substr(begin, end - begin));
      std::string row;
      while (std::getline(rows, row)) {
        std::istringstream words(row);
        std::vector<std::string> values;
        std::string value;
        while (words >> value)
          values.push_back(value);
        fields.push_back(values);
      }
      struct Mutation {
        int row, col;
        const char *value;
      };
      for (const auto &m : std::vector<Mutation>{
               {1, 0, "0"},   {1, 1, "nan"},      {1, 1, "1e20"},    {1, 2, "2"},   {1, 3, "-1"},
               {2, 0, "900"}, {2, 1, "-1"},       {2, 1, "1e9"},     {2, 2, "nan"}, {2, 3, "0"},
               {2, 3, "1.5"}, {2, 4, "-1"},       {2, 5, "inf"},     {2, 6, "1.1"}, {2, 7, "-0.1"},
               {2, 8, "2"},   {2, 9, "invented"}, {2, 10, "attack"}, {2, 11, "-1"}, {2, 12, "1.1"},
               {2, 13, "2"},  {2, 14, "1e40"}}) {
        auto f = fields;
        f[m.row][m.col] = m.value;
        std::string block;
        for (const auto &r : f) {
          for (const auto &v : r)
            block += v + " ";
          block += '\n';
        }
        auto bad = raw.substr(0, begin) + block + raw.substr(end);
        bad = bad.substr(0, bad.find("CHECKSUM "));
        bad += "CHECKSUM " + std::to_string(saveChecksum(bad)) + "\n";
        bool reject = false;
        try {
          app.restoreRecord(parsePrototype(bad));
        } catch (...) {
          reject = true;
        }
        check(reject && fauna(app.prairieLife) == prior,
              "individual bad fauna field transactional reject");
      }
      auto dormant = app.prairieLife;
      dormant.step(app.world, app.art.vegetation().nativeBiomes, app.art.vegetation().nativePlants, .1, site.x, site.y, 480,
                   270, site.x, true, std::nullopt, {}, 0);
      check(!dormant.groups.front().active && fauna(dormant) == prior,
            "ship exclusion freezes group");
      dormant.step(app.world, app.art.vegetation().nativeBiomes, app.art.vegetation().nativePlants, .1, site.x + 1500, site.y,
                   480, 270, app.access.x, true, std::nullopt, {}, 0);
      check(!dormant.groups.front().active && fauna(dormant) == prior,
            "out-of-view group does not tick");
      // Types only influence NEW games. Preferences are independent of active saved identity.
      auto tiles = app.world.tiles;
      auto identity = app.activeIdentity.terrain;
      auto key = [&](SDL_Keycode k) {
        SDL_Event e{};
        e.type = SDL_KEYDOWN;
        e.key.keysym.sym = k;
        app.front.event(app, e);
      };
      app.front.change(startup::Page::Title);
      app.front.nav.index = 1;
      app.front.activate(app);
      check(app.front.nav.page == startup::Page::Seed && app.front.count() == 6 &&
                app.front.nav.count() == 6,
            "all six recipe controls reachable");
      key(SDLK_3);
      key(SDLK_1);
      check(app.front.seedDraft == 31, "typed explicit seed");
      key(SDLK_BACKSPACE);
      key(SDLK_5);
      check(app.front.seedDraft == 35, "seed editing");
      app.front.nav.index = 4;
      int old = app.front.typeDraft;
      key(SDLK_RIGHT);
      check(app.front.typeDraft == (old + 1) % 7 && app.front.nav.index == 4,
            "type arrows don't lose focus");
      key(SDLK_LEFT);
      app.front.nav.index = 1;
      app.front.activate(app);
      auto config = loadConfig(userDir(true) / "settings.txt");
      check(config.seed == 35 && config.planetType == "garden", "seed and type config persists");
      check(app.world.tiles == tiles && app.activeIdentity.terrain == identity &&
                fauna(app.prairieLife) == prior,
            "selector never mutates existing world");
      app.front.change(startup::Page::Seed);
      app.front.seedTyping = false;
      for (char c : std::string("4294967295"))
        key(SDL_Keycode(SDLK_0 + c - '0'));
      check(app.front.seedDraft == UINT32_MAX, "full uint32 accepted");
      key(SDLK_9);
      check(app.front.seedDraft == UINT32_MAX && !app.front.seedError.empty(), "overflow refused");
      app.front.nav.index = 2;
      app.front.activate(app);
      check(app.front.seedDraft == 12345 && app.front.typeDraft == 0,
            "default restores normal recipe");
      // Bounded visibility and all quality/resolution/zoom paths use the same herd state.
      app.front.nav.page = startup::Page::Game;
      app.front.nav.visible = true;
      app.cameraX = site.x - 240;
      app.cameraY = site.y - 182;
      app.prairieLife.step(app.world, app.art.vegetation().nativeBiomes, app.art.vegetation().nativePlants, .01, site.x,
                           site.y, 480, 270, app.access.x, true, std::nullopt, {}, 0);
      prior = fauna(app.prairieLife);
      for (int quality = 0; quality < 6; ++quality)
        for (int resolution : {0, 3, 6}) {
          app.config.quality = quality;
          app.config.resolution = resolution;
          app.config.zoom = quality % 2 ? 75 : 125;
          app.applyResolution(true);
          app.syncView();
          app.render(-1);
          check(app.prairieDraws > 0, "actual production draws ground family");
          check(fauna(app.prairieLife) == prior, "render cannot advance life or PRNG");
          ++frames;
        }
      app.config.quality = 2;
      app.config.resolution = 3;
      app.config.zoom = 100;
      app.applyResolution(true);
      app.syncView();
      app.render(-1);
      app.ink.present(win);
      app.ink.capture(win, "qa/prairie-live31.bmp");
      for (const char *type : planetTypes) {
        app.config.planetType = type;
        app.newGame();
        check(app.prairieLife.enabled &&
                  (std::string(type) == "garden" ? app.prairieLife.groups.size() == 1
                                                 : app.prairieLife.groups.empty()),
              "no accidental fauna in other recipes");
      }
      app.reliefArt.destroy(app.ink);
      app.lightArt.destroy(app.ink);
      app.art.destroy(app.ink);
      app.front.destroy(app.ink);
    }
    check(glGetError() == GL_NO_ERROR, "GL errors");
    SDL_GL_DeleteContext(gl);
    SDL_DestroyWindow(win);
    SDL_Quit();
    std::filesystem::remove_all(root);
    std::cout << "PASS prairie game bits=" << sizeof(void *) * 8 << " checks=" << checks
              << " frames=" << frames << " maxRGB=" << maxRGB
              << " continuation2400/legacy/selector/mining/modal/quality/resolution GL_ERRORS=0\n";
    return 0;
  } catch (const std::exception &e) {
    std::cerr << "FAIL prairie game " << e.what() << '\n';
    SDL_Quit();
    return 1;
  }
}

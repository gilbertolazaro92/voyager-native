#define main voyager_application_entry
#include "../src/main.cpp"
#undef main
#include "cultivation_fixture.hpp"
int main() {
  try {
    auto root =
        std::filesystem::temp_directory_path() / ("voyager-weather-" + std::to_string(getpid()));
    std::filesystem::create_directories(root);
    setenv("XDG_DATA_HOME", root.c_str(), 1);
    setenv("XDG_CONFIG_HOME", root.c_str(), 1);
    if (SDL_Init(SDL_INIT_VIDEO))
      throw std::runtime_error(SDL_GetError());
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 1);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 4);
    auto win =
        SDL_CreateWindow("Weather QA", 0, 0, 960, 540, SDL_WINDOW_OPENGL | SDL_WINDOW_HIDDEN);
    auto gl = SDL_GL_CreateContext(win);
    if (!gl)
      throw std::runtime_error(SDL_GetError());
    int checks = 0, frames = 0, maxRGB = 0;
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
      glDisable(GL_DITHER);
      CultivationFixture fixture;
      app.restoreRecord(parsePrototype(fixture.raw()));
      // Palette IDs are not generation IDs. Exercise all ten names at the actual boundary.
      constexpr int visual[] = {BIO_TEMPLATE,  BIO_DESERT,  BIO_TUNDRA,  BIO_VOLCANIC,
                                BIO_CRYSTAL,   BIO_BARREN,  BIO_PRAIRIE, BIO_HOT_WASTE,
                                BIO_ICE_WASTE, BIO_REGOLITH};
      for (int b = 0; b < 10; b++) {
        auto q = weather::fromVisual({visual[b], visual[(b + 1) % 10], .25});
        check(q.a == b && q.b == (b + 1) % 10 && q.t == .25,
              "renderer/generation biome ID boundary");
      }
      auto initial = app.weather;
      check(initial.t == 0 && initial.next == 25 && !initial.active && initial.intensity == 0,
            "new/load resets forecast like original");
      auto stock = app.inventory;
      auto terrain = app.world.tiles;
      auto rng = app.floraRandom.a;
      auto snap = app.snapshot();
      auto raw = serializePrototype(app.world, app.player, app.bag, &snap);
      check(parsePrototype(raw).version == 24, "production v15 with boot trail and relief stamp");
      app.weather.t = 24.99;
      app.blockGameInput = false;
      app.step(.1, false, false);
      check(app.weather.active && app.weather.t == 0 && app.weather.intensity > 0,
            "production 25-second forecast toggle");
      double clock = app.weather.t;
      auto random = app.weather.random.a;
      app.paused = true;
      app.step(1, false, false);
      app.paused = false;
      app.packUI.show();
      app.step(1, false, false);
      app.packUI.close();
      app.help = true;
      app.step(1, false, false);
      app.help = false;
      app.settings = true;
      app.step(1, false, false);
      app.settings = false;
      check(app.weather.t == clock && app.weather.random.a == random,
            "pause/help/settings/inventory freeze weather and its RNG");
      app.weather.t = 8;
      app.weather.intensity = .75;
      auto invalid = parsePrototype(raw);
      invalid.meta.garden->push_back({app.world.cols, "roble", 0, 0});
      bool rejected = false;
      auto tex = app.art.terrainAtlas;
      try {
        app.restoreRecord(invalid);
      } catch (...) {
        rejected = true;
      }
      check(rejected && app.weather.t == 8 && app.weather.intensity == .75 &&
                app.art.terrainAtlas == tex,
            "failed restore preserves forecast and active GL");
      app.restoreRecord(parsePrototype(raw));
      check(app.weather.t == 0 && !app.weather.active && app.weather.random.a == initial.random.a,
            "valid restore resets independent weather RNG like original");
      // Forecast changes must never consume flora RNG, stock, cuts or terrain.
      for (int i = 0; i < 300; i++)
        app.weather.step(app.world, .2, app.cameraX, app.cameraY, {i % 10, (i + 1) % 10, .4}, 220);
      check(app.world.tiles == terrain && app.inventory == stock && app.floraRandom.a == rng &&
                app.snapshot().flora->cutTrees == snap.flora->cutTrees,
            "weather is observational, no gameplay stock/terrain/harvest RNG mutation");
      World w;
      w.cols = 64;
      w.rows = 80;
      w.seed = 12345;
      w.surface.resize(64);
      w.tiles.assign(64 * 80, 3);
      for (int i = 0; i < 64; i++)
        w.surface[i] = (8 + i % 10) * 16;
      weather::Field field;
      field.reset(w, 480, 270);
      for (int sample = 0; sample < 40; sample++) {
        BiomeMix mix{sample % 10, (sample * 3 + 1) % 10, (sample % 5) / 8.};
        double cx = sample % 2 ? w.width() - 100. : 17, cy = sample % 3 == 0 ? 160 : 0;
        field.active = true;
        field.intensity = .8;
        field.step(w, .1, cx, cy, mix, qualities[sample % 6].maxParticles);
        startup::Canvas expected(480, 270);
        expected.rect(0, 0, 480, 270, RGB{37, 37, 37});
        field.draw(w, mix, cx, cy,
                   [&](double x, double y, double width, double height, RGB c, double a) {
                     expected.alpha = a;
                     expected.rect(x, y, width, height, c);
                   });
        app.ink.begin(win);
        glViewport(0, 0, 480, 270);
        glMatrixMode(GL_PROJECTION);
        glLoadIdentity();
        glOrtho(0, 480, 270, 0, -1, 1);
        glMatrixMode(GL_MODELVIEW);
        glLoadIdentity();
        glClearColor(37 / 255.f, 37 / 255.f, 37 / 255.f, 1);
        glClear(GL_COLOR_BUFFER_BIT);
        field.draw(w, mix, cx, cy,
                   [&](double x, double y, double width, double height, RGB c, double a) {
                     app.ink.rect(x, y, width, height, SceneArt::color(c, a));
                   });
        app.ink.end();
        std::vector<uint8_t> pixels(480 * 270 * 4);
        glReadPixels(0, 0, 480, 270, GL_RGBA, GL_UNSIGNED_BYTE, pixels.data());
        for (int y = 0; y < 270; y++)
          for (int x = 0; x < 480; x++)
            for (int c = 0; c < 3; c++)
              maxRGB = std::max(maxRGB, std::abs(int(expected.r.data[(y * 480 + x) * 4 + c]) -
                                                 int(pixels[((269 - y) * 480 + x) * 4 + c])));
        ++frames;
      }
      check(maxRGB <= 1, "weather veil/particles CPU versus actual GL1.4 RGB");
      for (int zoom : {75, 100, 130, 180})
        for (int resolution : {0, 3, 6}) {
          app.config.zoom = zoom;
          app.config.resolution = resolution;
          app.applyResolution(true);
          app.syncView();
          check(app.weather.width == app.view().width() &&
                    app.weather.height == app.view().height(),
                "zoom follows world viewport, not window/internal buffer");
          for (int n = 0; n < 5; n++)
            app.weather.step(app.world, .1, app.cameraX, app.cameraY, {n, n, .1}, 220);
          app.render(-1);
          check(app.art.pictures.size() <= 48 && app.weather.particles.size() == 160,
                "bounded foliage LRU and fixed weather pool across sizes");
          ++frames;
        }
      for (int cover = 0; cover < 3; ++cover)
        for (bool es : {false, true}) {
          auto c = environment::Cover(cover);
          int bw = environment::badgeWidth(c, es);
          startup::Canvas expected(bw, 13);
          expected.rect(0, 0, bw, 13, RGB{37, 37, 37});
          environment::badge(
              c, es, 0, 0,
              [&](int x, int y, int w, int h, RGB ink) { expected.rect(x, y, w, h, ink); },
              [&](const char *s, int x, int y, RGB ink) {
                char hex[8];
                snprintf(hex, sizeof hex, "#%02x%02x%02x", ink.r, ink.g, ink.b);
                startup::uiText(expected, s, x, y, hex);
              });
          app.ink.begin(win);
          glViewport(0, 0, 480, 270);
          glMatrixMode(GL_PROJECTION);
          glLoadIdentity();
          glOrtho(0, 480, 270, 0, -1, 1);
          glMatrixMode(GL_MODELVIEW);
          glLoadIdentity();
          glClearColor(37 / 255.f, 37 / 255.f, 37 / 255.f, 1);
          glClear(GL_COLOR_BUFFER_BIT);
          environment::badge(
              c, es, 0, 0,
              [&](int x, int y, int w, int h, RGB ink) {
                app.ink.rect(x, y, w, h, SceneArt::color(ink));
              },
              [&](const char *s, int x, int y, RGB ink) {
                app.ink.text(s, x, y, SceneArt::color(ink));
              });
          app.ink.end();
          std::vector<uint8_t> pixels(bw * 13 * 4);
          glReadPixels(0, 270 - 13, bw, 13, GL_RGBA, GL_UNSIGNED_BYTE, pixels.data());
          bool exact = true;
          for (int y = 0; y < 13; y++)
            for (int x = 0; x < bw; x++)
              for (int k = 0; k < 3; k++)
                if (expected.r.data[(y * bw + x) * 4 + k] != pixels[((12 - y) * bw + x) * 4 + k])
                  exact = false;
          check(exact, "all six original badges match actual GPU text/shape pixels");
          ++frames;
        }
      for (const auto &phase : {"outside", "approach", "boarding", "closing", "ready", "opening",
                                "disembark", "landed"}) {
        app.access.phase = phase;
        auto c = environment::exposure(app.world, app.player, app.access);
        auto expected = (std::string(phase) == "closing" || std::string(phase) == "opening")
                            ? environment::Covered
                        : (std::string(phase) == "ready" || std::string(phase) == "landed")
                            ? environment::Sealed
                            : environment::Exposed;
        check(c == expected, "normal access exposure phases");
      }
      app.restoreRecord(parsePrototype(raw));
      app.config.zoom = 100;
      app.config.resolution = 3;
      app.config.quality = 3;
      app.applyResolution(true);
      app.syncView();
      app.weather.t = 24.99;
      app.weather.step(app.world, 1., app.cameraX, app.cameraY, {0, 0, 0}, 116);
      for (int i = 0; i < 140; i++)
        app.weather.step(app.world, .1, app.cameraX, app.cameraY, {0, 0, 0}, 116);
      app.render(-1);
      app.ink.present(win);
      app.ink.capture(win, "qa/weather-live27.bmp");
      app.newGame();
      check(app.weather.t == 0 && !app.weather.active, "new game resets weather");
      app.art.destroy(app.ink);
      app.front.destroy(app.ink);
    }
    check(glGetError() == GL_NO_ERROR, "GL errors");
    SDL_GL_DeleteContext(gl);
    SDL_DestroyWindow(win);
    SDL_Quit();
    std::filesystem::remove_all(root);
    std::cout << "PASS " << checks << " weather game checks " << sizeof(void *) * 8
              << "-bit; frames=" << frames << " maxRGB=" << maxRGB
              << "; pool/cache/zoom/resolution/pause/reset/rollback/exposure GL_ERRORS=0.\n";
  } catch (const std::exception &e) {
    std::cerr << "FAIL weather game: " << e.what() << '\n';
    SDL_Quit();
    return 1;
  }
}

#define main voyager_application_entry
#include "../src/main.cpp"
#undef main
#include "cultivation_fixture.hpp"
int main() {
  try {
    auto root =
        std::filesystem::temp_directory_path() / ("voyager-feedback-" + std::to_string(getpid()));
    std::filesystem::create_directories(root);
    setenv("XDG_DATA_HOME", root.c_str(), 1);
    setenv("XDG_CONFIG_HOME", root.c_str(), 1);
    if (SDL_Init(SDL_INIT_VIDEO))
      throw std::runtime_error(SDL_GetError());
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 1);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 4);
    auto win =
        SDL_CreateWindow("Feedback QA", 0, 0, 960, 540, SDL_WINDOW_OPENGL | SDL_WINDOW_HIDDEN);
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
      app.front.nav.visible = true;
      app.front.nav.page = startup::Page::Game;
      app.newGame();
      CultivationFixture f;
      app.restoreRecord(parsePrototype(f.raw()));
      app.blockGameInput = false;
      app.help = false;
      auto audio = [&]() {
        if (app.front.audio.device)
          SDL_LockAudioDevice(app.front.audio.device);
        auto copy = app.front.audio.world;
        if (app.front.audio.device)
          SDL_UnlockAudioDevice(app.front.audio.device);
        return copy;
      };
      check(app.front.audio.device != 0, "SDL dummy device initialized");
      auto terrain = app.world.tiles;
      auto stock = app.inventory;
      auto floraRng = app.floraRandom.a;
      auto weatherRng = app.weather.random.a;
      check(app.trail.stamp(app.world, app.player.x, app.player.y, 1, 0),
            "production grounded stamp");
      app.actorFX.dust(app.player.x, app.player.y, 20, 19);
      app.step(STEP, false, false);
      check(std::abs(app.trail.clock - STEP) < 1e-12,
            "feedback steps once, not again in updateTool");
      check(app.world.tiles == terrain && app.inventory == stock && app.floraRandom.a == floraRng,
            "feedback observational terrain/inventory/flora");
      check(app.weather.random.a == weatherRng, "feedback never consumes weather RNG in calm");
      check(audio().open, "game opens world audio");
      std::string raw; // Fixture v10 compatibility covered below.
      auto snap = app.snapshot();
      raw = serializePrototype(app.world, app.player, app.bag, &snap);
      auto parsed = parsePrototype(raw);
      check(parsed.version == 24 && parsed.meta.trail->size() == 1,
            "production persists marks v12");
      auto saved = app.trail.save();
      auto clock = app.trail.clock;
      auto count = app.actorFX.items.size();
      auto rng = app.actorFX.random.a;
      for (int pause = 0; pause < 5; ++pause) {
        app.paused = pause == 0;
        app.help = pause == 1;
        app.settings = pause == 2;
        if (pause == 3)
          app.packUI.show();
        if (pause == 4)
          app.front.nav.visible = false;
        app.step(1, false, true);
        check(app.trail.clock == clock && app.actorFX.items.size() == count &&
                  app.actorFX.random.a == rng,
              "all modal/focus freezes FX and trail");
        check(!audio().open, "all modal/focus closes audio bus");
        app.paused = app.help = app.settings = false;
        app.packUI.close();
        app.front.nav.visible = true;
      }
      app.step(STEP, false, false);
      app.front.audio.play("jump");
      auto starts = audio().starts;
      SDL_Delay(90);
      check(audio().clock > 0 && starts > 0, "actual audio callback progresses independently");
      auto bad = parsed;
      bad.meta.trail = feedback::Record{{0, 0, 99, 1, 0, 10}};
      bool rejected = false;
      auto oldTex = app.art.terrainAtlas;
      auto before = app.trail.save();
      auto fxRng = app.actorFX.random.a;
      try {
        app.restoreRecord(bad);
      } catch (...) {
        rejected = true;
      }
      check(rejected && app.trail.save() == before && app.actorFX.random.a == fxRng &&
                app.art.terrainAtlas == oldTex,
            "bad trail restore is transactional CPU/GL/FX");
      app.restoreRecord(parsed);
      check(app.trail.save() == saved && app.actorFX.items.empty() && app.actorFX.residue == 0,
            "load keeps marks and drops ephemeral FX");
      check(!audio().open && !audio().command, "load cancels audio and jet");
      app.restoreRecord(parsePrototype(f.raw()));
      check(app.trail.marks.empty(), "legacy v10 loads without invented marks");
      // Real stride events, independent from draw rate.
      Player p;
      p.spawn(app.world);
      p.x = app.player.x;
      p.y = app.player.y;
      p.onGround = true;
      bool jump = false, land = false, boot = false;
      for (int i = 0; i < 300; ++i) {
        p.step(app.world, STEP, i < 90 ? 1 : 0, i == 90, 0);
        jump |= p.events.jump;
        land |= p.events.land;
        boot |= p.events.boot;
      }
      check(jump && land && boot,
            "kinematic event edges: foot phase, anticipation jump and landing");
      // CPU primitive raster versus the actual legacy GL transport, seam/material/alpha paths.
      World w;
      w.cols = 32;
      w.rows = 32;
      w.surface.assign(32, 256);
      w.tiles.assign(1024, 0);
      for (int y = 16; y < 32; ++y)
        for (int x = 0; x < 32; ++x)
          w.tiles[y * 32 + x] = 1 + x % 15;
      feedback::Trail trail;
      feedback::FX fx;
      fx.reset(12345);
      glDisable(GL_DITHER);
      for (int sample = 0; sample < 45; ++sample) {
        trail.stamp(w, 8 + sample * 17, 256, sample % 2 ? -1 : 1, sample);
        trail.step(w, .1);
        fx.step(w, .03);
        fx.dust(8 + sample * 17, 240, 2, 10);
        fx.jet(8 + sample * 17, 232, 5, 1, .04);
        double cx = sample % 2 ? 490 : 0, cy = 160;
        startup::Canvas expected(480, 270);
        expected.rect(0, 0, 480, 270, RGB{37, 37, 37});
        auto cpu = [&](double x, double y, double a, double b, const char *c, double alpha) {
          expected.alpha = alpha;
          expected.rect(x, y, a, b, startup::rgb(c));
        };
        trail.draw(w, cx, cy, 480, 270, cpu);
        fx.draw(w, cx, cy, cpu);
        app.ink.begin(win);
        glViewport(0, 0, 480, 270);
        glMatrixMode(GL_PROJECTION);
        glLoadIdentity();
        glOrtho(0, 480, 270, 0, -1, 1);
        glMatrixMode(GL_MODELVIEW);
        glLoadIdentity();
        glClearColor(37 / 255.f, 37 / 255.f, 37 / 255.f, 1);
        glClear(GL_COLOR_BUFFER_BIT);
        auto gpu = [&](double x, double y, double a, double b, const char *c, double alpha) {
          app.ink.rect(x, y, a, b, SceneArt::color(startup::rgb(c), alpha));
        };
        trail.draw(w, cx, cy, 480, 270, gpu);
        fx.draw(w, cx, cy, gpu);
        app.ink.end();
        std::vector<uint8_t> pixels(480 * 270 * 4);
        glReadPixels(0, 0, 480, 270, GL_RGBA, GL_UNSIGNED_BYTE, pixels.data());
        for (int y = 0; y < 270; ++y)
          for (int x = 0; x < 480; ++x)
            for (int c = 0; c < 3; ++c)
              maxRGB = std::max(maxRGB, std::abs(int(expected.r.data[(y * 480 + x) * 4 + c]) -
                                                 int(pixels[((269 - y) * 480 + x) * 4 + c])));
        ++frames;
      }
      check(maxRGB <= 2, "trail and FX CPU/GL alpha raster");
      for (int zoom : {75, 100, 130, 180})
        for (int res : {0, 3, 6}) {
          app.config.zoom = zoom;
          app.config.resolution = res;
          app.applyResolution(true);
          app.syncView();
          for (int i = 0; i < 20; ++i)
            app.trail.stamp(app.world, app.player.x, app.player.y, 1, i);
          app.actorFX.dust(app.player.x, app.player.y, 10, 18);
          app.render(-1);
          check(app.trail.marks.size() <= 160 && app.actorFX.items.size() <= 96 &&
                    app.art.pictures.size() <= 48,
                "bounded feedback/cache across zoom and internal resolutions");
          ++frames;
        }
      app.config.zoom = 100;
      app.config.resolution = 3;
      app.applyResolution(true);
      app.syncView();
      app.player.putOnSurface(app.world, app.player.x);
      app.cameraX = app.player.x - 240;
      app.cameraY = app.player.y - 182;
      for (int i = -12; i <= 12; ++i) {
        double x = wrap(app.player.x + i * 4, app.world.width()), y = app.world.span(x - 8, x + 8);
        app.trail.stamp(app.world, x, y, i % 2 ? 1 : -1, i);
      }
      app.actorFX.dust(app.player.x, app.player.y, 8, 18);
      app.render(-1);
      app.ink.present(win);
      app.ink.capture(win, "qa/feedback-live28.bmp");
      app.newGame();
      check(app.trail.marks.empty() && app.trail.clock == 0 && app.actorFX.items.empty(),
            "new planet clears feedback");
      app.art.destroy(app.ink);
      app.front.destroy(app.ink);
    }
    check(glGetError() == GL_NO_ERROR, "GL errors");
    SDL_GL_DeleteContext(gl);
    SDL_DestroyWindow(win);
    SDL_Quit();
    std::filesystem::remove_all(root);
    std::cout << "PASS " << checks << " feedback game checks " << sizeof(void *) * 8
              << "-bit frames=" << frames << " maxRGB=" << maxRGB
              << " trail/FX/save11/legacy/pause/SDL/cache/resolution GL_ERRORS=0.\n";
  } catch (const std::exception &e) {
    std::cerr << "FAIL feedback game " << e.what() << '\n';
    SDL_Quit();
    return 1;
  }
}

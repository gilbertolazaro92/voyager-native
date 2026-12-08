#define main voyager_application_entry
#include "../src/main.cpp"
#undef main
#include "cultivation_fixture.hpp"
int main() {
  try {
    auto root =
        std::filesystem::temp_directory_path() / ("voyager-lighting-" + std::to_string(getpid()));
    std::filesystem::create_directories(root);
    setenv("XDG_DATA_HOME", root.c_str(), 1);
    setenv("XDG_CONFIG_HOME", root.c_str(), 1);
    if (SDL_Init(SDL_INIT_VIDEO))
      throw std::runtime_error(SDL_GetError());
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 1);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 4);
    auto win =
        SDL_CreateWindow("Lighting QA", 0, 0, 960, 540, SDL_WINDOW_OPENGL | SDL_WINDOW_HIDDEN);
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
      // UI tone is finite and uses UI gain independently from the world bus.
      startup::IntroAudio probe;
      std::array<float, 4410> pcm{};
      probe.uiTime = 0;
      probe.samples(pcm.data(), 2205);
      double energy = 0;
      for (float q : pcm)
        energy += q * q;
      check(energy > 0 && probe.uiTime < 0, "35ms UI triangle tone terminates");
      probe.world.levels[7] = probe.world.target[7] = 0;
      probe.uiTime = 0;
      probe.samples(pcm.data(), 2205);
      energy = 0;
      for (float q : pcm)
        energy += q * q;
      check(energy == 0, "helmet switch tone honors UI volume");
      auto key = [&](int sym) {
        SDL_Event e{};
        e.type = SDL_KEYDOWN;
        e.key.keysym.sym = sym;
        app.event(e);
      };
      check(!app.lamp && app.lampArea() == lighting::Area::None,
            "default daylight no helmet controls");
      key(SDLK_t);
      check(!app.lamp, "daylight T ignored");
      app.night = true;
      check(app.lampButtonVisible(), "surface night button eligible");
      key(SDLK_t);
      check(app.lamp, "night T toggles");
      for (int mode = 0; mode < 5; ++mode) {
        app.paused = mode == 0;
        app.help = mode == 1;
        app.settings = mode == 2;
        if (mode == 3)
          app.packUI.show();
        if (mode == 4)
          app.front.nav.visible = false;
        key(SDLK_t);
        check(app.lamp, "modal/focus blocks toggle");
        double old = app.lightRig.travel;
        app.step(.1, false, false);
        check(app.lightRig.travel == old, "modal/focus freezes rig");
        app.paused = app.help = app.settings = false;
        app.packUI.close();
        app.front.nav.visible = true;
      }
      auto terrain = app.world.tiles;
      auto inventory = app.inventory;
      auto rng = app.floraRandom.a;
      app.step(.1, false, false);
      app.step(.1, false, false);
      check(app.lightRig.travel > 0, "night deploys work lamps in simulation");
      auto travel = app.lightRig.travel;
      app.render(-1);
      app.render(-1);
      check(app.lightRig.travel == travel, "render never advances rig");
      check(app.lightArt.uploads == 3, "fixed three small masks uploaded once");
      auto snap = app.snapshot();
      auto raw = serializePrototype(app.world, app.player, app.bag, &snap);
      check(parsePrototype(raw).version == 24, "production v15 with relief opt-out");
      auto before = app.lightRig.travel;
      auto invalid = parsePrototype(raw);
      invalid.meta.trail = feedback::Record{{0, 0, 99, 1, 0, 2}};
      bool rejected = false;
      try {
        app.restoreRecord(invalid);
      } catch (...) {
        rejected = true;
      }
      check(rejected && app.lamp && app.lightRig.travel == before,
            "failed load preserves lamp and rig");
      app.restoreRecord(parsePrototype(raw));
      check(!app.lamp && app.lightRig.travel == 1,
            "valid night load resets helmet off and rig already deployed");
      check(app.world.tiles == terrain && app.inventory == inventory && app.floraRandom.a == rng,
            "lighting observational terrain/stock/RNG");
      // Open a real shaft. Moving current surface down must not erase the virgin crust test.
      int col = int(app.player.x / 16), row = int(app.crust[col] / 16);
      for (int x = col - 2; x <= col + 2; ++x)
        for (int y = row; y < row + 7; ++y)
          app.world.mine(x, y);
      app.player.x = (col + .5) * 16;
      app.player.y = (row + 6) * 16;
      app.night = false;
      check(app.lampArea() == lighting::Area::Cave,
            "mined vertical shaft detected by original crust");
      key(SDLK_t);
      check(app.lamp, "daytime cave T toggles");
      app.cameraY = app.player.y - app.view().followY();
      app.render(-1);
      check(app.lightArt.draws > 0, "daytime cave beam actually painted");
      app.ink.present(win);
      app.ink.capture(win, "qa/lighting-cave29.bmp");
      // Screen transport compared against independent polygon scan conversion + original mask
      // lookup.
      World w;
      w.cols = w.rows = 32;
      w.tiles.assign(1024, 0);
      w.surface.assign(32, 384);
      for (int y = 24; y < 32; ++y)
        for (int x = 0; x < 32; ++x)
          w.tiles[y * 32 + x] = 3;
      for (int y = 6; y < 24; ++y)
        w.tiles[y * 32 + 17] = 3;
      auto start = [&]() {
        app.ink.begin(win);
        glViewport(0, 0, 480, 270);
        glMatrixMode(GL_PROJECTION);
        glLoadIdentity();
        glOrtho(0, 480, 270, 0, -1, 1);
        glMatrixMode(GL_MODELVIEW);
        glLoadIdentity();
        glClearColor(37 / 255.f, 37 / 255.f, 37 / 255.f, 1);
        glClear(GL_COLOR_BUFFER_BIT);
      };
      // Non-tie sample coordinates: exact half-texel boundaries are API rasterization conventions,
      // not optical errors.
      for (int sample = 0; sample < 42; ++sample) {
        int type = sample % 3, dir = sample % 2 ? 1 : -1;
        lighting::Point o{160.1731 + sample * .1273, 160.3187 + sample * .0713};
        double r = type == 0   ? 154
                   : type == 1 ? 31
                               : 80,
               lo = type == 0   ? -.43
                    : type == 1 ? -lighting::PI
                                : -.24,
               hi = type == 0   ? .65
                    : type == 1 ? lighting::PI
                                : 2.38,
               skin = type == 2 ? 2.2 : .85, ox = 80, oy = -25, amount = .35 + (sample % 4) * .2;
        auto mask = type == 0   ? lighting::lensMask()
                    : type == 1 ? lighting::bootMask()
                                : lighting::floodMask();
        double left = type == 0   ? 0
                      : type == 1 ? -31
                                  : -80,
               top = type == 0   ? -154
                     : type == 1 ? -31
                                 : -80;
        lighting::Aperture a;
        a.build(&w, o, dir, lo, hi, r, skin);
        std::vector<lighting::Point> poly;
        poly.push_back({o[0] + ox, o[1] + oy});
        for (auto p : a.points)
          poly.push_back({p[0] + ox, p[1] + oy});
        std::vector<uint8_t> expected(480 * 270 * 3, 37);
        for (int y = 0; y < 270; ++y) {
          std::vector<double> xs;
          for (size_t i = 0, j = poly.size() - 1; i < poly.size(); j = i++) {
            auto u = poly[j], v = poly[i];
            if ((u[1] > y + .5) != (v[1] > y + .5))
              xs.push_back(u[0] + (y + .5 - u[1]) * (v[0] - u[0]) / (v[1] - u[1]));
          }
          std::sort(xs.begin(), xs.end());
          for (size_t i = 0; i + 1 < xs.size(); i += 2)
            for (int x = std::max(0, int(std::ceil(xs[i] - .5)));
                 x < std::min(480, int(std::ceil(xs[i + 1] - .5))); ++x) {
              int u = int(std::floor((x + .5 - ox - o[0]) * dir - left)),
                  v = int(std::floor(y + .5 - oy - o[1] - top));
              if (u < 0 || v < 0 || u >= mask.w || v >= mask.h)
                continue;
              size_t k = (size_t(v) * mask.w + u) * 4;
              for (int c = 0; c < 3; ++c) {
                double src = ((int(mask.data[k + c]) * mask.data[k + 3] + 127) / 255) * amount;
                expected[(y * 480 + x) * 3 + c] =
                    uint8_t(std::floor(src + 37 * (1 - src / 255.) + .5));
              }
            }
        }
        start();
        app.lightArt.beam(app.ink, type, type, &w, o, dir, lo, hi, r, skin, ox, oy, amount);
        app.ink.end();
        std::vector<uint8_t> pixels(480 * 270 * 4);
        glReadPixels(0, 0, 480, 270, GL_RGBA, GL_UNSIGNED_BYTE, pixels.data());
        for (int y = 0; y < 270; ++y)
          for (int x = 0; x < 480; ++x)
            for (int c = 0; c < 3; ++c)
              maxRGB = std::max(maxRGB, std::abs(int(expected[(y * 480 + x) * 3 + c]) -
                                                 int(pixels[((269 - y) * 480 + x) * 4 + c])));
        ++frames;
      }
      check(maxRGB <= 2, "screen blend / clipped masks match independent CPU raster");
      lighting::Point o{160, 160};
      app.lightArt.mesh(0, &w, o, 1, -.43, .65, 154, .85);
      auto builds = app.lightArt.rebuilds;
      app.lightArt.mesh(0, &w, o, 1, -.43, .65, 154, .85);
      check(app.lightArt.rebuilds == builds, "stationary aperture cache reused");
      w.tiles[12 * 32 + 17] = 0;
      app.lightArt.mesh(0, &w, o, 1, -.43, .65, 154, .85);
      check(app.lightArt.rebuilds == builds + 1, "mining invalidates same-pose cached aperture");
      app.restoreRecord(parsePrototype(f.raw()));
      app.blockGameInput = false;
      app.night = true;
      app.lamp = true;
      app.lightRig.reset(true);
      for (int zoom : {75, 100, 130, 180})
        for (int res : {0, 3, 6}) {
          app.config.zoom = zoom;
          app.config.resolution = res;
          app.applyResolution(true);
          app.syncView();
          app.render(-1);
          check(app.lightArt.uploads == 3 && app.lightArt.lastVertices < 2048,
                "small fixed texture pool across zoom/resolution");
          check(app.art.pictures.size() <= 48, "foliage LRU remains bounded");
          ++frames;
        }
      app.config.zoom = 100;
      app.config.resolution = 3;
      app.applyResolution(true);
      app.syncView();
      app.render(-1);
      app.ink.present(win);
      app.ink.capture(win, "qa/lighting-live29.bmp");
      app.lightArt.destroy(app.ink);
      check(app.lightArt.textures[0].id == 0, "GL lighting resources explicitly released");
      app.art.destroy(app.ink);
      app.front.destroy(app.ink);
    }
    check(glGetError() == GL_NO_ERROR, "GL errors");
    SDL_GL_DeleteContext(gl);
    SDL_DestroyWindow(win);
    SDL_Quit();
    std::filesystem::remove_all(root);
    std::cout << "PASS " << checks << " lighting game checks bits=" << sizeof(void *) * 8
              << " frames=" << frames << " maxRGB=" << maxRGB
              << " cache/mining/modals/load/GL1.4/screen/resolution GL_ERRORS=0\n";
  } catch (const std::exception &e) {
    std::cerr << "FAIL lighting game " << e.what() << '\n';
    SDL_Quit();
    return 1;
  }
}

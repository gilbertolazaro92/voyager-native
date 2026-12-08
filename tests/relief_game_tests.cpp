#define main voyager_application_entry
#include "../src/main.cpp"
#undef main
#include "relief_fixture.hpp"
#include <unistd.h>
int main() {
  try {
    auto root =
        std::filesystem::temp_directory_path() / ("voyager-relief-" + std::to_string(getpid()));
    std::filesystem::create_directories(root);
    setenv("XDG_DATA_HOME", root.c_str(), 1);
    setenv("XDG_CONFIG_HOME", root.c_str(), 1);
    if (SDL_Init(SDL_INIT_VIDEO))
      throw std::runtime_error(SDL_GetError());
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 1);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 4);
    auto win = SDL_CreateWindow("Relief QA", 0, 0, 960, 540, SDL_WINDOW_OPENGL | SDL_WINDOW_HIDDEN);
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
      app.help = false;
      app.blockGameInput = false;
      check(app.caveRelief.enabled && app.caveRelief.count > 0,
            "fresh games lay immutable natural relief");
      check(app.reliefArt.uploads == 1, "single fixed512atlas upload");
      auto bytes = relief::readAtlas("assets/relief.rgba.gz"),
           oracle = relief::readAtlas("reference/relief-1.6.7/atlas.gz");
      check(bytes == oracle, "all720source parts byte-exact original raster");
      app.ink.end();
      app.ink.selectTexture(app.reliefArt.texture);
      std::vector<uint8_t> gpu(bytes.size());
      glGetTexImage(GL_TEXTURE_2D, 0, GL_RGBA, GL_UNSIGNED_BYTE, gpu.data());
      check(gpu == oracle, "uploaded atlas matches every original RGBA byte");
      // Independent CPU source-over compositor for all720parts and opacity levels. Actual fixed
      // GL1.4.
      for (int a = 0; a < 4; ++a)
        for (int page = 0; page < 2; ++page) {
          app.ink.begin(win);
          glViewport(0, 0, 480, 270);
          glMatrixMode(GL_PROJECTION);
          glLoadIdentity();
          glOrtho(0, 480, 270, 0, -1, 1);
          glMatrixMode(GL_MODELVIEW);
          glLoadIdentity();
          glClearColor(37 / 255.f, 51 / 255.f, 63 / 255.f, 1);
          glClear(GL_COLOR_BUFFER_BIT);
          double alpha = std::array<double, 4>{.7, .9, .9731, 1}[a];
          for (int i = 0; i < 480 && page * 480 + i < 720; ++i) {
            int slot = page * 480 + i;
            app.ink.textureQuad(app.reliefArt.texture, 512, 512, slot % 32 * 16, slot / 32 * 16, 16,
                                16, (i % 30) * 16, (i / 30) * 16, 16, 16, {1, 1, 1, float(alpha)});
          }
          app.ink.end();
          std::vector<uint8_t> out(480 * 270 * 4);
          glReadPixels(0, 0, 480, 270, GL_RGBA, GL_UNSIGNED_BYTE, out.data());
          int err = 0;
          for (int i = 0; i < 480 && page * 480 + i < 720; ++i) {
            int slot = page * 480 + i;
            for (int y = 0; y < 16; ++y)
              for (int x = 0; x < 16; ++x) {
                size_t from = ((slot / 32 * 16 + y) * 512 + slot % 32 * 16 + x) * 4,
                       to = ((269 - (i / 30 * 16 + y)) * 480 + i % 30 * 16 + x) * 4;
                double al = oracle[from + 3] / 255. * alpha;
                for (int c = 0; c < 3; ++c) {
                  int base = std::array<int, 3>{37, 51, 63}[c],
                      want = jr(oracle[from + c] * al + base * (1 - al));
                  err = std::max(err, std::abs(int(out[to + c]) - want));
                }
              }
          }
          maxRGB = std::max(maxRGB, err);
          check(err <= 1, "GPU source-over maxRGB1 all720parts");
          ++frames;
        }
      ReliefFixture f;
      app.restoreRecord(parsePrototype(f.raw()));
      check(app.caveRelief.enabled, "v12 enabled load");
      app.lamp = true;
      check(app.reliefEye().has_value(), "free cave observer");
      app.render(-1);
      check(app.reliefArt.draws >= 2, "actual production relief visible in natural cavern");
      app.ink.present(win);
      app.ink.capture(win, "qa/relief-natural30.bmp");
      auto snap = app.snapshot();
      auto production = serializePrototype(app.world, app.player, app.bag, &snap);
      check(parsePrototype(production).version == 24 && *parsePrototype(production).meta.relief,
            "production writes full v12 stamp");
      auto stock = app.inventory;
      auto tiles = app.world.tiles;
      auto random = app.floraRandom.a;
      auto anchors = app.caveRelief.count;
      for (int quality = 0; quality < 6; ++quality)
        for (int zoom : {75, 100, 125}) {
          app.config.quality = quality;
          app.config.zoom = zoom;
          app.syncView();
          app.cameraX = app.player.x - app.view().width() / 2;
          app.cameraY = app.player.y - app.view().followY();
          app.render(-1);
          ++frames;
          check(app.reliefArt.draws > 0 && app.reliefArt.uploads == 1,
                "all quality/zoom visible with one atlas");
        }
      for (int resolution = 0; resolution < int(internalResolutions.size()); ++resolution) {
        app.config.resolution = resolution;
        app.applyResolution(true);
        app.config.zoom = 100;
        app.syncView();
        app.cameraX = app.player.x - 240;
        app.cameraY = app.player.y - 182;
        app.render(-1);
        app.ink.present(win);
        ++frames;
        check(app.reliefArt.draws > 0 && app.reliefArt.uploads == 1,
              "all internal resolutions use same atlas");
      }
      check(app.world.tiles == tiles && app.inventory == stock && app.floraRandom.a == random &&
                app.caveRelief.count == anchors,
            "render never alters terrain/loot/PRNG/anchors");
      app.restoreRecord(parsePrototype(production));
      check(app.caveRelief.enabled && app.caveRelief.count == anchors && !app.lamp,
            "successful v12 load resets lamp and regenerates same anchors");
      auto bad = parsePrototype(production);
      bad.meta.trail = feedback::Record{{0, 0, 99, 1, 0, 2}};
      bool rejected = false;
      app.lamp = true;
      auto position = app.player.x;
      try {
        app.restoreRecord(bad);
      } catch (...) {
        rejected = true;
      }
      check(rejected && app.caveRelief.count == anchors && app.player.x == position && app.lamp,
            "failed load preserves playable relief/player/lamp");
      // No observer in the cabin or at surface, no relief in an artificially dug shaft.
      app.access.phase = "ready";
      check(!app.reliefEye(), "cabin does not show cave relief");
      app.access.phase = "outside";
      app.player.putOnSurface(app.world, app.world.spawnX);
      check(!app.reliefEye(), "surface does not show cave relief");
      // Native opt-out preserved on re-save: historical worlds do not gain decoration
      // retroactively.
      f.meta.relief.reset();
      f.meta.heat.reset();
      f.meta.water.reset();
      f.meta.lava.reset(); f.meta.combat.reset(); f.meta.scorch.reset();f.meta.inLava=false;
      f.meta.book.reset();
      app.restoreRecord(parsePrototype(f.raw()));
      check(!app.caveRelief.enabled && app.caveRelief.cols.empty(),
            "historical v11 loads undecorated");
      snap = app.snapshot();
      auto upgraded = parsePrototype(serializePrototype(app.world, app.player, app.bag, &snap));
      check(upgraded.version == 24 && upgraded.meta.relief.has_value() && !*upgraded.meta.relief,
            "historical absence remains explicit after v12 re-save");
      app.restoreRecord(upgraded);
      check(!app.caveRelief.enabled, "historical opt-out survives another load");
      app.restoreRecord(parsePrototype(production));
      app.lamp = true;
      auto eye = app.reliefEye();
      std::vector<relief::Part> visible;
      app.caveRelief.visible(app.world, eye, app.cameraX, app.cameraY, 480, 270,
                             [&](const auto &p) { visible.push_back(p); });
      check(!visible.empty(), "mining fixture shows anchor");
      auto target = visible.front().anchor;
      for (const auto &p : visible)
        if (p.anchor.f != relief::Back) {
          target = p.anchor;
          break;
        }
      check(target.f != relief::Back, "a live supported anchor exists");
      constexpr int mx[] = {0, 0, -1, 1, 0}, my[] = {1, -1, 0, 0, 0};
      int sx = wrapi(target.x + mx[target.f], app.world.cols), sy = target.y + my[target.f];
      check(app.world.mine(sx, sy) != 0, "mining removes actual support");
      app.art.edit(sx, sy);
      check(!relief::alive(app.world, target), "mined anchor disappears immediately");
      snap = app.snapshot();
      auto mined = serializePrototype(app.world, app.player, app.bag, &snap);
      app.restoreRecord(parsePrototype(mined));
      check(app.caveRelief.count == anchors && !relief::alive(app.world, target),
            "mined support remains gone after save/load with same immutable anchors");
      // Atlas decode fails closed on truncated and oversized gzip, without GL mutation.
      for (int kind = 0; kind < 2; ++kind) {
        auto path = root / (kind ? "oversize.gz" : "short.gz");
        auto file = gzopen(path.c_str(), "wb");
        std::vector<uint8_t> b(kind ? 512 * 512 * 4 + 1 : 3);
        gzwrite(file, b.data(), b.size());
        gzclose(file);
        bool reject = false;
        try {
          relief::readAtlas(path);
        } catch (...) {
          reject = true;
        }
        check(reject, "malformed atlas rejected");
      }
      app.reliefArt.destroy(app.ink);
      check(app.reliefArt.texture == 0, "atlas explicitly released");
      app.lightArt.destroy(app.ink);
      app.art.destroy(app.ink);
      app.front.destroy(app.ink);
    }
    check(glGetError() == GL_NO_ERROR, "no GL errors");
    SDL_GL_DeleteContext(gl);
    SDL_DestroyWindow(win);
    SDL_Quit();
    std::filesystem::remove_all(root);
    std::cout
        << "PASS relief game checks=" << checks << " bits=" << 8 * sizeof(void *)
        << " frames=" << frames << " maxRGB=" << maxRGB
        << " atlas720parts=exact natural/mining/save/legacy/quality/zoom/resolutions GL_ERRORS=0\n";
    return 0;
  } catch (const std::exception &e) {
    std::cerr << "FAIL relief game: " << e.what() << '\n';
    SDL_Quit();
    return 1;
  }
}

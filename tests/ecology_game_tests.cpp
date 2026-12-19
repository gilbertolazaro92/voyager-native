#define main voyager_application_entry
#include "../src/main.cpp"
#undef main
#include "ecology_fixture.hpp"
int main() {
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
        if (std::string(kind) == "full") {
          check(!app.art.vegetation().nativeTrees[f.index].cut,
                "1.8.2 full bag refuses the cut whole, tree keeps standing");
          check(app.inventory == initial,
                "no invented stock when the cut is refused");
        } else {
          check(f.tree ? app.art.vegetation().nativeTrees[f.index].cut : app.art.vegetation().nativePlants[f.index].cut,
                "live flora removed");
          auto after = foliage();
          check(before != after,
                "cut vegetation disappears from GL render without stale cached image");
        }
        if (std::string(kind) == "plant")
          check(app.inventory.count(9) + app.inventory.count(10) == 1, "plant yields one material");
        else if (std::string(kind) != "full")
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
  } catch (const std::exception &e) {
    std::cerr << "FAIL ecology game: " << e.what() << '\n';
    SDL_Quit();
    return 1;
  }
}

#define main voyager_application_entry
#include "../src/main.cpp"
#undef main
#include "cultivation_fixture.hpp"
int main() {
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
  } catch (const std::exception &e) {
    std::cerr << "FAIL cultivation game: " << e.what() << '\n';
    SDL_Quit();
    return 1;
  }
}

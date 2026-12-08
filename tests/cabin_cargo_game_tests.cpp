#define main voyager_application_entry
#include "../src/main.cpp"
#undef main
int main() {
  try {
    auto root = std::filesystem::temp_directory_path() /
                ("voyager-cabin-cargo-" + std::to_string(getpid()));
    std::filesystem::create_directories(root);
    setenv("XDG_DATA_HOME", root.c_str(), 1);
    setenv("XDG_CONFIG_HOME", root.c_str(), 1);
    if (SDL_Init(SDL_INIT_VIDEO))
      throw std::runtime_error(SDL_GetError());
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 1);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 4);
    auto win =
        SDL_CreateWindow("Cabin cargo QA", 0, 0, 480, 270, SDL_WINDOW_OPENGL | SDL_WINDOW_HIDDEN);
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
      App app;
      app.win = win;
      app.ink.init("assets");
      app.front.init("assets", true);
      app.newGame();
      app.front.nav.page = startup::Page::Game;
      app.front.nav.visible = true;
      app.player.putOnSurface(app.world, ship::foot(app.world, app.access.x));
      app.access.board(app.world, app.player);
      while (!app.access.seated())
        app.step(1. / 60, false, false);
      check(cargo::link(app.cargoContext()).withdraw, "normal ready authorizes cargo");
      app.inventory.slots[0] = {6, 63, true};
      app.cargoHold.slots[0] = {6, 15, false};
      app.cargoHold.slots[16] = {7, 11, false};
      app.cargoHold.slots[31] = {10, 13, true};
      app.syncBag();
      auto total = app.inventory.total() + app.cargoHold.total();
      auto key = [&](SDL_Keycode code) {
        SDL_Event e{};
        e.type = SDL_KEYDOWN;
        e.key.keysym.sym = code;
        app.event(e);
      };
      key(SDLK_i);
      key(SDLK_TAB);
      key(SDLK_h);
      key(SDLK_f);
      key(SDLK_RIGHT);
      key(SDLK_RETURN);
      check(app.inventory.count(6) == 71 && app.inventory.slots[0] == ItemStack{6, 63, true} &&
                app.cargoHold.slots[0].n == 7 && app.bag[0] == 71,
            "half withdraw bypasses protected destination; sync counters");
      key(SDLK_f);
      key(SDLK_RETURN);
      key(SDLK_PAGEDOWN);
      check(app.packUI.pending == 0, "pending survives SDL page switch");
      key(SDLK_RIGHT);
      key(SDLK_RETURN);
      check(app.cargoHold.slots[0].n == 3 && app.cargoHold.slots[17] == ItemStack{6, 4, false},
            "SDL half move page1->2");
      key(SDLK_q);
      check(app.packUI.page == 0 && app.packUI.ship, "Q previous view");
      key(SDLK_q);
      check(!app.packUI.ship, "Q EVA view");
      app.packUI.mode = 3;
      app.packUI.exact = 2;
      app.packUI.note = "stale";
      key(SDLK_h);
      check(app.packUI.mode == 0 && app.packUI.note.empty(),
            "H returns exact quantity to stack and clears stale note");
      key(SDLK_r);
      key(SDLK_r);
      check(app.packUI.ship && app.packUI.page == 1, "R next view cycles through pages");
      key(SDLK_i);
      check(app.inventory.total() + app.cargoHold.total() == total, "bilateral count conserved");
      auto meta = app.snapshot();
      auto raw = serializePrototype(app.world, app.player, app.bag, &meta);
      auto beforePack = app.inventory, beforeHold = app.cargoHold;
      SaveRepository repo;
      repo.init(root / "repo");
      std::filesystem::create_directories(repo.root);
      repo.save(0, app.world, app.player, app.bag, meta);
      repo.save(3, app.world, app.player, app.bag, meta, false, true);
      auto ids = repo.importEntries({{raw, meta.timestamp, 0}}, app.world, repo.bankRaw);
      auto exported = repo.exportEntries(ids);
      check(exported[0].raw == raw, "exchange preserves post-withdrawal access and inventories");
      for (int slot : {0, 3, 4}) {
        auto rec = parsePrototype(repo.rawRecord(slot));
        app.restoreRecord(rec);
        check(app.inventory == beforePack && app.cargoHold == beforeHold && app.access.seated() &&
                  cargo::link(app.cargoContext()).withdraw,
              "manual/auto/import restore stock and permission");
      }
      // CPU inventory panel -> GL transport in both languages/page1/page2 including off-page
      // origin.
      glDisable(GL_DITHER);
      for (bool es : {false, true})
        for (int page : {0, 1}) {
          app.packUI.show();
          app.packUI.view(true, page, cargo::link(app.cargoContext()), es);
          app.packUI.selected = page * 16;
          auto cpu =
              app.packUI.render(app.inventory, es, &app.cargoHold, cargo::link(app.cargoContext()));
          app.ink.begin(win);
          glClearColor(0, 0, 0, 0);
          glClear(GL_COLOR_BUFFER_BIT);
          app.front.drawCanvas(app.ink, cpu);
          app.ink.end();
          std::vector<uint8_t> pixels(480 * 270 * 4);
          glReadPixels(0, 0, 480, 270, GL_RGBA, GL_UNSIGNED_BYTE, pixels.data());
          bool exact = true;
          for (int y = 28; y < 242; ++y)
            for (int x = 34; x < 446; ++x)
              for (int k = 0; k < 3; ++k)
                if (pixels[((269 - y) * 480 + x) * 4 + k] != cpu.r.data[(y * 480 + x) * 4 + k])
                  exact = false;
          check(exact, "seated cargo UI CPU/GL exact panel transport");
          ++frames;
        }
      // Even stale direct UI commands lose permission as soon as opening starts.
      app.packUI.show();
      app.packUI.view(true, 0, cargo::link(app.cargoContext()), true);
      app.packCommand(100);
      check(app.packUI.pending == 0, "pending before revocation");
      app.access.exit();
      app.packCommand(301);
      check(app.packUI.pending < 0 && !app.packUI.ship && app.inventory == beforePack &&
                app.cargoHold == beforeHold,
            "opening invalidates pending and denied withdrawal cannot target EVA");
      app.packUI.close();
      app.blockGameInput = false;
      while (!app.access.free())
        app.step(1. / 60, false, false);
      app.packUI.show();
      app.packCommand(0);
      check(!app.packUI.open && app.blockGameInput, "pointer close quarantines held game input");
      auto link = cargo::link(app.cargoContext());
      check(link.deposit && !link.withdraw, "exit returns read-only surface hold");
      auto bad = parsePrototype(raw);
      // A geometry-invalid load must not roll back successful cargo operations.
      auto oldTerrain = app.art.terrainAtlas;
      bad.meta.access->access.y += 1;
      bool rejected = false;
      try {
        app.restoreRecord(bad);
      } catch (...) {
        rejected = true;
      }
      check(rejected && app.inventory == beforePack && app.cargoHold == beforeHold &&
                app.art.terrainAtlas == oldTerrain && app.access.free(),
            "bad access load preserves live post-transfer stocks and GL");
      app.packUI.show();
      app.packUI.view(true, 1, link, true);
      app.newGame();
      check(app.cargoHold.total() == 0 && !app.packUI.open &&
                !cargo::link(app.cargoContext()).withdraw,
            "new game resets hold/modal/permissions");
      app.art.destroy(app.ink);
      app.front.destroy(app.ink);
    }
    check(glGetError() == GL_NO_ERROR, "GL errors");
    SDL_GL_DeleteContext(gl);
    SDL_DestroyWindow(win);
    SDL_Quit();
    std::filesystem::remove_all(root);
    std::cout << "PASS " << checks << " seated cargo game checks " << sizeof(void *) * 8
              << "-bit; UI frames=" << frames
              << " manual/auto/import/export+access+stock GL_ERRORS=0.\n";
  } catch (const std::exception &e) {
    std::cerr << "FAIL cabin cargo game: " << e.what() << '\n';
    SDL_Quit();
    return 1;
  }
}

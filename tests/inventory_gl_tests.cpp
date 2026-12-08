#define main voyager_application_entry
#include "../src/main.cpp"
#undef main
int main() {
  try {
    if (SDL_Init(SDL_INIT_VIDEO))
      throw std::runtime_error(SDL_GetError());
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 1);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 4);
    auto window =
        SDL_CreateWindow("Inventory GL QA", 0, 0, 480, 270, SDL_WINDOW_OPENGL | SDL_WINDOW_HIDDEN);
    if (!window)
      throw std::runtime_error(SDL_GetError());
    auto ctx = SDL_GL_CreateContext(window);
    if (!ctx)
      throw std::runtime_error(SDL_GetError());
    glDisable(GL_DITHER);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    int checks = 0, frames = 0;
    auto check = [&](bool ok, const char *s) {
      ++checks;
      if (!ok)
        throw std::runtime_error(s);
    };
    Painter ink;
    startup::Frontend front;
    SceneArt::setupTexture(front.texture, 512, 512);
    for (bool es : {false, true})
      for (int state = 0; state < 9; ++state) {
        Inventory bag;
        for (int i = 0; i < 16; ++i)
          bag.slots[i] = {i, (i * 7) % 64 + 1, i % 3 == 0};
        startup::PackUI ui;
        ui.show();
        ui.selected = state % 4;
        ui.mode = state % 4;
        ui.exact = 3;
        if (state == 1)
          ui.choose(bag, 0, true);
        if (state == 2)
          ui.actions = true;
        if (state == 3)
          bag = Inventory{};
        if (state == 4)
          bag.organize(!es);
        if (state == 5) {
          bag = Inventory{};
          bag.add(7, 1024);
        }
        if (state == 6)
          ui.note = "NO STOCK LOST / SIN PÉRDIDAS";
        if (state == 7)
          ui.adjust(bag, -1);
        if (state == 8)
          ui.command(bag, 302, es);
        auto c = ui.render(bag, es);
        ink.begin(window);
        glClearColor(0, 0, 0, 0);
        glClear(GL_COLOR_BUFFER_BIT);
        front.drawCanvas(ink, c);
        ink.end();
        std::vector<uint8_t> gpu(480 * 270 * 4);
        glReadPixels(0, 0, 480, 270, GL_RGBA, GL_UNSIGNED_BYTE, gpu.data());
        bool exact = true;
        for (int y = 28; y < 242; ++y)
          for (int x = 34; x < 446; ++x)
            for (int k = 0; k < 3; ++k)
              if (gpu[((269 - y) * 480 + x) * 4 + k] != c.r.data[(y * 480 + x) * 4 + k])
                exact = false;
        check(exact, "native panel GL differs CPU (not original full UI equivalence)");
        check(ui.controls.size() == 30, "bounded controls");
        frames++;
      }
    {
      App app;
      app.newGame();
      app.inventory.slots[15] = {2, 63, true};
      app.syncBag();
      auto previous = app.inventory;
      auto tiles = app.world.tiles;
      auto texture = app.art.terrainAtlas;
      SaveMeta meta;
      meta.identity = app.activeIdentity;
      meta.timestamp = 1234;
      meta.inventory = app.inventory;
      meta.inventory->slots[0] = {7, 65, false};
      bool rejected = false;
      try {
        app.installPlanet(generation::Planet{}, app.world, app.player, app.bag, meta);
      } catch (...) {
        rejected = true;
      }
      check(rejected && app.inventory == previous && app.world.tiles == tiles &&
                app.art.terrainAtlas == texture,
            "invalid staged pack changed app");
      SaveMeta oldMeta;
      int oversized[5] = {1025, 0, 0, 0, 0};
      bool oldRejected = false;
      try {
        app.installPlanet(generation::Planet{}, app.world, app.player, oversized, oldMeta);
      } catch (...) {
        oldRejected = true;
      }
      check(oldRejected && app.inventory == previous && app.world.tiles == tiles &&
                app.art.terrainAtlas == texture,
            "legacy over-capacity must reject, not truncate");
      meta.inventory = previous;
      auto raw = serializePrototype(app.world, app.player, app.bag, &meta);
      auto r = parsePrototype(raw);
      app.inventory = Inventory{};
      app.syncBag();
      app.restoreRecord(r);
      check(app.inventory == previous && app.bag[4] == 63, "App v5 restores slots/favorites");
      app.packUI.show();
      app.packUI.choose(app.inventory, 15, true);
      app.newGame();
      check(!app.packUI.open && app.inventory.total() == 0, "new planet clears modal/inventory");
      app.art.destroy(ink);
    }
    front.destroy(ink);
    check(glGetError() == GL_NO_ERROR, "GL errors");
    SDL_GL_DeleteContext(ctx);
    SDL_DestroyWindow(window);
    SDL_Quit();
    std::cout << "PASS " << checks << " inventory SDL/GL1.4 checks " << sizeof(void *) * 8
              << "-bit; " << frames
              << " native panel frames / 1587024 RGB pixels exact to native CPU, ES/EN modal "
                 "states, staged invalid-pack isolation and App v5 restore. Not full original UI "
                 "equivalence or hardware FPS.\n";
  } catch (const std::exception &e) {
    std::cerr << "FAIL inventory GL: " << e.what() << '\n';
    SDL_Quit();
    return 1;
  }
}

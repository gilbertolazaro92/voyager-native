#define main voyager_application_entry
#include "../src/main.cpp"
#undef main
int main() {
  try {
    if (SDL_Init(SDL_INIT_VIDEO))
      throw std::runtime_error(SDL_GetError());
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 1);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 4);
    auto win =
        SDL_CreateWindow("Cargo GL QA", 0, 0, 480, 270, SDL_WINDOW_OPENGL | SDL_WINDOW_HIDDEN);
    if (!win)
      throw std::runtime_error(SDL_GetError());
    auto ctx = SDL_GL_CreateContext(win);
    if (!ctx)
      throw std::runtime_error(SDL_GetError());
    glDisable(GL_DITHER);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    int checks = 0, frames = 0;
    auto check = [&](bool b, const char *s) {
      ++checks;
      if (!b)
        throw std::runtime_error(s);
    };
    Painter ink;
    startup::Frontend front;
    SceneArt::setupTexture(front.texture, 512, 512);
    Inventory eva, hold(32);
    for (int i = 0; i < 16; i++)
      eva.slots[i] = {i, i + 1, i % 3 == 0};
    for (int i = 0; i < 32; i++)
      hold.slots[i] = {i % 18, i + 2, i % 3 == 0};
    cargo::Context near;
    near.width = 1024;
    near.x = 80;
    auto get = [](const startup::PackUI &ui, int id) {
      for (auto &c : ui.controls)
        if (c.id == id)
          return c.enabled;
      throw std::runtime_error("missing control");
    };
    for (bool es : {false, true})
      for (int state = 0; state < 12; state++) {
        startup::PackUI ui;
        ui.show();
        auto c = near;
        Inventory a = eva, b = hold;
        if (state == 0 || state == 10)
          c.x = 400;
        if (state == 1)
          c.x = 160;
        if (state >= 2 && state <= 7)
          ui.view(true, state % 2, cargo::link(c), es);
        if (state == 4 || state == 5)
          b = Inventory(32);
        if (state == 6 || state == 7)
          ui.selected = ui.page * 16 + 15;
        if (state == 8)
          ui.choose(a, 1, true);
        if (state == 9)
          ui.note = es ? "Movidas: 1 / 32" : "Moved: 1 / 32";
        if (state == 10) {
          ui.view(true, 0, cargo::link(near), es);
          ui.access(cargo::link(c), es);
        }
        if (state == 11) {
          c.aboard = true;
          c.phase = "landed";
          ui.view(true, 1, cargo::link(c), es);
        } // Tested policy; not reachable via gameplay.
        auto canvas = ui.render(a, es, &b, cargo::link(c));
        ink.begin(win);
        glClearColor(0, 0, 0, 0);
        glClear(GL_COLOR_BUFFER_BIT);
        front.drawCanvas(ink, canvas);
        ink.end();
        std::vector<uint8_t> gpu(480 * 270 * 4);
        glReadPixels(0, 0, 480, 270, GL_RGBA, GL_UNSIGNED_BYTE, gpu.data());
        bool exact = true;
        for (int y = 28; y < 242; y++)
          for (int x = 34; x < 446; x++)
            for (int k = 0; k < 3; k++)
              if (gpu[((269 - y) * 480 + x) * 4 + k] != canvas.r.data[(y * 480 + x) * 4 + k])
                exact = false;
        check(exact, "GL panel differs from native CPU (not original full UI)");
        check(ui.controls.size() == 30, "bounded controls");
        if (state < 11 && ui.ship) {
          check(!get(ui, 300) && !get(ui, 301) && !get(ui, 302) && !get(ui, 303),
                "outside cargo must be read only");
        }
        if (!ui.ship && (state == 0 || state == 10))
          check(!get(ui, 304) && !get(ui, 305) && !get(ui, -2), "far disabled links");
        frames++;
      }
    {
      App app;
      app.newGame();
      app.front.nav.visible = true;
      app.front.nav.page = startup::Page::Game;
      app.player.x = ship::foot(app.world, app.surfaceShipX);
      app.player.y = app.world.span(app.player.x - 8, app.player.x + 8);
      app.player.onGround = true;
      app.inventory.add(6, 64);
      app.cargoHold.slots[31] = {4, 12, true};
      app.syncBag();
      auto previous = app.cargoHold;
      auto pack = app.inventory;
      auto tiles = app.world.tiles;
      auto texture = app.art.terrainAtlas;
      SaveMeta invalid;
      invalid.identity = app.activeIdentity;
      invalid.inventory = app.inventory;
      invalid.cargoHold = Inventory(16);
      bool rejected = false;
      try {
        app.installPlanet(generation::Planet{}, app.world, app.player, app.bag, invalid);
      } catch (...) {
        rejected = true;
      }
      check(rejected && app.inventory == pack && app.cargoHold == previous &&
                app.world.tiles == tiles && app.art.terrainAtlas == texture,
            "invalid cargo must not partially install world/GL/pack");
      auto event = [&](SDL_Keycode key) {
        SDL_Event e{};
        e.type = SDL_KEYDOWN;
        e.key.keysym.sym = key;
        check(app.packEvent(e), "pack event consumed");
      };
      app.packUI.show();
      event(SDLK_f);
      event(SDLK_DOWN);
      event(SDLK_DOWN);
      event(SDLK_RETURN); // action4 send
      check(app.inventory.total() == 0 && app.cargoHold.count(6) == 64 && app.bag[0] == 0,
            "SDL event send/sync bag");
      event(SDLK_TAB);
      check(app.packUI.ship, "tab cargo");
      event(SDLK_PAGEDOWN);
      check(app.packUI.page == 1, "page2 event");
      event(SDLK_RETURN);
      check(app.packUI.pending < 0, "outside enter cannot move");
      SaveMeta meta;
      meta.identity = app.activeIdentity;
      meta.inventory = app.inventory;
      meta.cargoHold = app.cargoHold;
      meta.timestamp = 1234;
      auto raw = serializePrototype(app.world, app.player, app.bag, &meta);
      auto record = parsePrototype(raw);
      auto savedHold = app.cargoHold;
      app.cargoHold = Inventory(32);
      app.restoreRecord(record);
      check(app.cargoHold == savedHold && !app.packUI.open,
            "App v6 restore closes modal and preserves all32 slots");
      app.packUI.show();
      app.packUI.view(true, 1, cargo::link(app.cargoContext()), true);
      app.newGame();
      check(app.cargoHold.total() == 0 && !app.packUI.open, "new game resets cargo/modal");
      app.art.destroy(ink);
    }
    front.destroy(ink);
    check(glGetError() == GL_NO_ERROR, "GL errors");
    SDL_GL_DeleteContext(ctx);
    SDL_DestroyWindow(win);
    SDL_Quit();
    std::cout << "PASS " << checks << " cargo SDL/GL1.4 checks " << sizeof(void *) * 8 << "-bit; "
              << frames << " frames / " << frames * 412 * 214
              << " native CPU RGB pixels. No full original UI or hardware FPS claim.\n";
  } catch (const std::exception &e) {
    std::cerr << "FAIL cargo GL: " << e.what() << '\n';
    SDL_Quit();
    return 1;
  }
}

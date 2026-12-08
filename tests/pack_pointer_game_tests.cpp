#define main voyager_application_entry
#include "../src/main.cpp"
#undef main
int main(int argc, char **argv) {
  try {
    auto root =
        std::filesystem::temp_directory_path() / ("voyager-pointer-" + std::to_string(getpid()));
    std::filesystem::create_directories(root);
    setenv("XDG_DATA_HOME", root.c_str(), 1);
    setenv("XDG_CONFIG_HOME", root.c_str(), 1);
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_GAMECONTROLLER))
      throw std::runtime_error(SDL_GetError());
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 1);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 4);
    auto win =
        SDL_CreateWindow("Pack pointer QA", 0, 0, 960, 540, SDL_WINDOW_OPENGL | SDL_WINDOW_HIDDEN);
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
      app.help = false;
      app.blockGameInput = false;
      app.inventory = Inventory{};
      app.inventory.slots[0] = {6, 63, true};
      app.inventory.slots[2] = {7, 13, false};
      app.cargoHold = Inventory(32);
      app.cargoHold.slots[16] = {8, 21, true};
      auto frame = [&]() {
        app.render(-1);
        ++frames;
        check(glGetError() == GL_NO_ERROR, "GL1.4 pointer panel");
      };
      auto key = [&](SDL_Keycode k) {
        SDL_Event e{};
        e.type = SDL_KEYDOWN;
        e.key.keysym.sym = k;
        app.event(e);
      };
      auto point = [&](double x, double y) {
        int ww, wh, dw, dh;
        SDL_GetWindowSize(win, &ww, &wh);
        SDL_GL_GetDrawableSize(win, &dw, &dh);
        return std::pair<int, int>{jr((app.ink.viewX + x * app.ink.viewW / W) * ww / double(dw)),
                                   jr((app.ink.viewY + y * app.ink.viewH / H) * wh / double(dh))};
      };
      auto mouse = [&](Uint32 type, double x, double y) {
        auto q = point(x, y);
        SDL_Event e{};
        e.type = type;
        if (type == SDL_MOUSEMOTION) {
          e.motion.x = q.first;
          e.motion.y = q.second;
          e.motion.xrel = 1;
        } else {
          e.button.x = q.first;
          e.button.y = q.second;
          e.button.button = SDL_BUTTON_LEFT;
        }
        app.event(e);
      };
      auto down = [&](double x, double y) { mouse(SDL_MOUSEBUTTONDOWN, x, y); };
      auto up = [&](double x, double y) { mouse(SDL_MOUSEBUTTONUP, x, y); };
      auto move = [&](double x, double y) { mouse(SDL_MOUSEMOTION, x, y); };
      auto drag = [&](double x, double y, double a, double b) {
        down(x, y);
        move(a, b);
        up(a, b);
      };
      key(SDLK_i);
      frame();
      auto before = app.inventory.slots;
      down(55, 80);
      check(app.inventory.slots == before && app.packUI.pointer.hold.has_value(),
            "mousedown never debits or executes");
      up(55, 80);
      check(app.packUI.selected == 0 && app.packUI.pending < 0 && app.inventory.slots == before,
            "plain click selects, does not pick up");
      key(SDLK_h);
      down(55, 80);
      move(88, 80);
      frame();
      check(app.inventory.slots == before && app.packUI.pointer.hold->drag,
            "ghost leaves actual stock untouched");
      if (argc > 1 && std::string(argv[1]) == "--capture")
        app.ink.capture(win, "qa/pack-pointer36.bmp");
      up(88, 80);
      check(app.inventory.slots[0] == ItemStack{6, 31, true} &&
                app.inventory.slots[1] == ItemStack{6, 32, true},
            "half drag ceil and favorite propagated");
      check(!app.packUI.pointer.hold && app.packUI.pending < 0 && app.packUI.selected == 1,
            "successful drop clears gesture and selects destination");
      auto once = app.inventory.slots;
      up(88, 80);
      check(app.inventory.slots == once, "duplicate mouseup cannot double-commit");
      // Whole stack exchange with unlike item, partial into unlike slot is denied unchanged.
      down(88, 80);
      move(121, 80);
      up(121, 80);
      check(app.inventory.slots == once && app.packUI.cue == "deny" && app.packUI.pending < 0,
            "partial unlike drop denied atomically");
      key(SDLK_1);
      drag(88, 80, 121, 80);
      check(app.inventory.slots[1] == ItemStack{7, 13, false} &&
                app.inventory.slots[2] == ItemStack{6, 32, true},
            "whole stack swaps unlike items and favorites");
      app.inventory.slots[3] = {6, 64, false};
      before = app.inventory.slots;
      drag(121, 80, 154, 80);
      check(app.inventory.slots == before && app.packUI.pending < 0,
            "full matching target is noop");
      drag(55, 113, 88, 113);
      check(app.inventory.slots == before, "empty source noop");
      drag(55, 80, 5, 260);
      check(app.inventory.slots == before && !app.packUI.pointer.hold,
            "outside release never drops to world");
      down(55, 80);
      move(61, 80);
      move(55, 80);
      up(55, 80);
      check(app.inventory.slots == before && app.packUI.pending < 0,
            "drag returning to source noop");
      // Buttons also commit only on release, same target and <=4px travel.
      bool fav = app.inventory.slots[app.packUI.selected].favorite;
      down(200, 149);
      check(app.inventory.slots[app.packUI.selected].favorite == fav,
            "favorite action not on press");
      up(200, 149);
      check(app.inventory.slots[app.packUI.selected].favorite != fav,
            "favorite action executes on release");
      before = app.inventory.slots;
      drag(200, 149, 330, 149);
      check(app.inventory.slots == before, "drag across action buttons cannot activate");
      down(55, 80);
      move(88, 80);
      key(SDLK_h);
      check(!app.packUI.pointer.hold, "keyboard/pad action cancels in-flight mouse gesture");
      up(88, 80);
      check(app.inventory.slots == before, "release after source change cannot act");
      down(55, 80);
      move(88, 80);
      SDL_Event resize{};
      resize.type = SDL_WINDOWEVENT;
      resize.window.event = SDL_WINDOWEVENT_SIZE_CHANGED;
      app.event(resize);
      check(!app.packUI.pointer.hold, "resize cancels stale geometry");
      up(88, 80);
      check(app.inventory.slots == before, "resize release no mutation");
      // Save is observational even during a drag; loading never restores the transient transaction.
      down(55, 80);
      move(88, 80);
      auto meta = app.snapshot();
      auto raw = serializePrototype(app.world, app.player, app.bag, &meta);
      check(app.inventory.slots == before, "snapshot no drag debit");
      app.restoreRecord(parsePrototype(raw));
      check(!app.packUI.open && !app.packUI.pointer.hold && app.inventory.slots == before,
            "load closes and discards drag without data loss");
      key(SDLK_i);
      frame();
      down(55, 80);
      move(88, 80);
      SDL_Event focus{};
      focus.type = SDL_WINDOWEVENT;
      focus.window.event = SDL_WINDOWEVENT_FOCUS_LOST;
      app.event(focus);
      check(!app.packUI.open && !app.packUI.pointer.hold && !app.front.nav.visible,
            "focus loss closes native pack/cancels gesture");
      focus.window.event = SDL_WINDOWEVENT_FOCUS_GAINED;
      app.event(focus);
      up(88, 80);
      check(app.inventory.slots == before, "stale release cannot mine or move after focus");
      // Real ground boarding gives cargo rearrangement authority; surface deposit is read-only.
      app.blockGameInput = false;
      app.player.putOnSurface(app.world, ship::foot(app.world, app.access.x));
      app.access.board(app.world, app.player);
      for (int i = 0; i < 1200 && !app.access.seated(); ++i)
        app.step(1. / 60, false, false);
      check(app.access.seated(), "real seated cargo fixture");
      if (argc > 2 && std::string(argv[1]) == "--fixture") {
        auto m = app.snapshot();
        savePrototype(argv[2], app.world, app.player, app.bag, &m);
      }
      key(SDLK_i);
      key(SDLK_r);
      key(SDLK_r);
      frame();
      check(app.packUI.ship && app.packUI.page == 1, "cargo page1 shown");
      auto holdBefore = app.cargoHold.slots;
      down(55, 80);
      move(88, 80);
      key(SDLK_PAGEUP);
      up(88, 80);
      check(app.cargoHold.slots == holdBefore && app.packUI.page == 0,
            "page change fences drag even before redraw");
      key(SDLK_PAGEDOWN);
      frame();
      key(SDLK_2);
      drag(55, 80, 88, 80);
      check(app.cargoHold.slots[16].n == 10 && app.cargoHold.slots[17].n == 11 &&
                app.cargoHold.slots[17].favorite,
            "cargo page1 drag has absolute32-slot indices");
      // Explicit keyboard pick may span cargo pages; drag may not.
      key(SDLK_1);
      app.packUI.selected = 17;
      key(SDLK_RETURN);
      key(SDLK_PAGEUP);
      app.packUI.selected = 0;
      key(SDLK_RETURN);
      check(app.cargoHold.slots[0].n == 11 && !app.cargoHold.slots[17],
            "existing keyboard cross-page placement preserved");
      app.packUI.close();
      app.access.exit();
      for(int i=0;i<1200&&!app.access.free();++i)app.step(1./60,false,false);
      check(app.access.free(),"actual ramp exit for surface link");
      app.player.putOnSurface(app.world, ship::foot(app.world, app.access.x));
      app.blockGameInput = false;
      key(SDLK_i);
      key(SDLK_r);
      frame();
      holdBefore = app.cargoHold.slots;
      drag(55, 80, 88, 80);
      check(app.cargoHold.slots == holdBefore && app.packUI.cue == "deny",
            "surface cannot rearrange cargo");
      check(app.inventory.valid() && app.cargoHold.valid(), "inventories remain valid");
      app.front.destroy(app.ink);
      app.reliefArt.destroy(app.ink);
      app.lightArt.destroy(app.ink);
      app.floraTool.destroy();
      app.art.destroy(app.ink);
    }
    SDL_GL_DeleteContext(gl);
    SDL_DestroyWindow(win);
    SDL_Quit();
    std::filesystem::remove_all(root);
    std::cout << "PASS pack pointer App checks=" << checks << " frames=" << frames
              << " bits=" << sizeof(void *) * 8 << " GL_ERRORS=0\n";
  } catch (const std::exception &e) {
    std::cerr << "FAIL pack pointer App: " << e.what() << '\n';
    return 1;
  }
}

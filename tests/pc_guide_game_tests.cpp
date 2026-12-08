#define main voyager_application_entry
#include "../src/main.cpp"
#undef main
int main() {
  try {
    auto root =
        std::filesystem::temp_directory_path() / ("voyager-guide-" + std::to_string(getpid()));
    std::filesystem::create_directories(root);
    setenv("XDG_DATA_HOME", root.c_str(), 1);
    setenv("XDG_CONFIG_HOME", root.c_str(), 1);
    SDL_SetHint(SDL_HINT_JOYSTICK_ALLOW_BACKGROUND_EVENTS, "1");
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_GAMECONTROLLER))
      throw std::runtime_error(SDL_GetError());
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 1);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 4);
    auto win = SDL_CreateWindow("Guide QA", 0, 0, 960, 540, SDL_WINDOW_OPENGL | SDL_WINDOW_HIDDEN);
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
      app.blockGameInput = false;
      auto key = [&](SDL_Keycode k, int repeat = 0) {
        SDL_Event e{};
        e.type = SDL_KEYDOWN;
        e.key.keysym.sym = k;
        e.key.repeat = repeat;
        app.event(e);
      };
      auto click = [&](int x, int y) {
        SDL_Event e{};
        e.type = SDL_MOUSEBUTTONDOWN;
        e.button.button = SDL_BUTTON_LEFT;
        int ww, wh, dw, dh;
        SDL_GetWindowSize(win, &ww, &wh);
        SDL_GL_GetDrawableSize(win, &dw, &dh);
        e.button.x = vy::jr((app.ink.viewX + x * app.ink.viewW / double(W)) * ww / dw);
        e.button.y = vy::jr((app.ink.viewY + y * app.ink.viewH / double(H)) * wh / dh);
        app.event(e);
      };
      auto frame = [&]() {
        app.render(-1);
        ++frames;
        check(glGetError() == GL_NO_ERROR, "GL1.4 guide");
      };
      frame();
      key(SDLK_F1);
      check(app.help && app.guide.page == 0 && !app.guide.pad, "EVA guide from F1");
      double x = app.player.x, y = app.player.y, t = app.player.t;
      int total = app.inventory.total();
      bool night = app.night;
      int quality = app.config.quality;
      for (auto k : {SDLK_r, SDLK_n, SDLK_c, SDLK_t, SDLK_1, SDLK_F5, SDLK_F9, SDLK_i, SDLK_k,
                     SDLK_F2, SDLK_ESCAPE}) {
        if (k == SDLK_ESCAPE)
          break;
        key(k);
        app.stepGame(1. / 60, true, false);
        check(app.help && app.player.x == x && app.player.y == y && app.player.t == t &&
                  app.night == night && app.config.quality == quality &&
                  app.inventory.total() == total,
              "covered gameplay/debug/save/settings blocked");
      }
      for (int p = 0; p < 4; ++p) {
        check(app.guide.page == p, "keyboard page");
        frame();
        key(SDLK_RIGHT);
      }
      check(app.guide.page == 0, "page wraps");
      key(SDLK_LEFT, 1);
      check(app.guide.page == 0, "repeat ignored");
      key(SDLK_TAB);
      check(app.guide.pad, "device preview");
      for (int p = 0; p < 4; ++p) {
        frame();
        app.padButton(5, true);
      }
      check(app.guide.page == 0, "pad shoulder pages");
      app.padButton(3, true);
      check(!app.guide.pad, "pad Y preview");
      app.padButton(0, true);
      check(!app.help && !app.paused && app.blockGameInput, "pad A returns without gameplay");
      // Modal references: guide neither cancels a click-to-place transaction nor reads a book
      // entry.
      app.packUI.show();
      app.inventory.slots[0] = {6, 13, false};
      app.packUI.selected = 0;
      app.packUI.pending = 0;
      app.packUI.pendingId = 6;
      key(SDLK_F1);
      check(app.help && app.guide.page == 1 && app.packUI.pending == 0,
            "guide over pending inventory");
      frame();
      auto slots = app.inventory.slots;
      click(55, 80);
      key(SDLK_RETURN);
      check(!app.help && app.packUI.open && app.packUI.pending == 0 && slots == app.inventory.slots,
            "guide clicks do not move stacks; Enter returns");
      app.packUI.close();
      app.bookUI.open = true;
      app.bookUI.sheet = -1;
      auto unread = app.fieldBook.data.unread;
      key(SDLK_F1);
      check(app.help && app.guide.page == 2, "book guide page");
      key(SDLK_RIGHT);
      key(SDLK_ESCAPE);
      check(app.bookUI.open && app.bookUI.sheet == -1 && app.fieldBook.data.unread == unread,
            "book preserved");
      app.bookUI.close();
      // Pause owns the return destination; help dismissal is never resume.
      app.paused = true;
      app.controls.mode = pc::Mode::Pad;
      app.pauseAction(4);
      check(app.help && app.guide.pad && app.paused, "pause help defaults active device");
      frame();
      click(60, 224);
      check(app.help && app.guide.page == 3, "mouse previous");
      click(90, 224);
      check(app.guide.page == 0, "mouse next");
      click(130, 224);
      check(!app.guide.pad, "mouse switch");
      click(390, 224);
      check(!app.help && app.paused, "mouse back preserves pause");
      app.paused = false;
      key(SDLK_F1);
      SDL_Event focus{};
      focus.type = SDL_WINDOWEVENT;
      focus.window.event = SDL_WINDOWEVENT_FOCUS_LOST;
      app.event(focus);
      check(app.help && !app.front.nav.visible, "guide focus loss");
      key(SDLK_ESCAPE);
      check(app.help, "hidden guide ignores close");
      focus.window.event = SDL_WINDOWEVENT_FOCUS_GAINED;
      app.event(focus);
      key(SDLK_ESCAPE);
      check(!app.help, "restored guide closes");
      app.controls.mode = pc::Mode::Pad;
      app.openGuide();
      app.refreshPadFence = false;
      app.controls.sample.device = 9;
      app.controls.raw.device = 9;
      app.samplePad(1. / 60);
      check(app.help && app.paused && app.controls.mode == pc::Mode::Keys,
            "disconnect retains guide, safe pause and PC fallback");
      frame();
      key(SDLK_F1);
      check(!app.help && app.paused, "disconnect guide returns paused");
      // Sampled real SDL virtual controller, not injected padButton calls.
      auto pump = [&]() {
        SDL_PumpEvents();
        SDL_Event e{};
        while (SDL_PollEvent(&e))
          app.event(e);
        SDL_GameControllerUpdate();
        app.step(1. / 60, false, false);
      };
      int index = SDL_JoystickAttachVirtual(SDL_JOYSTICK_TYPE_GAMECONTROLLER, 6,
                                            SDL_CONTROLLER_BUTTON_MAX, 0);
      check(index >= 0, "virtual controller attaches");
      auto joy = SDL_JoystickOpen(index);
      check(joy, "virtual joystick opens");
      SDL_JoystickSetVirtualAxis(joy, 4, -32768);
      SDL_JoystickSetVirtualAxis(joy, 5, -32768);
      pump();
      pump();
      auto tap = [&](SDL_GameControllerButton b) {
        check(SDL_JoystickSetVirtualButton(joy, b, 1) == 0, "virtual press");
        pump();
        check(SDL_JoystickSetVirtualButton(joy, b, 0) == 0, "virtual release");
        pump();
      };
      app.paused = true;
      app.pauseIndex = 4;
      app.refreshPadFence = false;
      tap(SDL_CONTROLLER_BUTTON_A);
      check(app.help && app.guide.pad && app.paused, "sampled A opens pause guide as pad");
      int current = app.guide.page;
      tap(SDL_CONTROLLER_BUTTON_LEFTSHOULDER);
      check(app.guide.page == (current + 3) % 4, "sampled LB previous");
      tap(SDL_CONTROLLER_BUTTON_RIGHTSHOULDER);
      check(app.guide.page == current, "sampled RB next");
      tap(SDL_CONTROLLER_BUTTON_Y);
      check(!app.guide.pad, "sampled Y previews PC without changing input owner");
      tap(SDL_CONTROLLER_BUTTON_B);
      check(!app.help && app.paused, "sampled B returns pause");
      app.pauseIndex = 4;
      tap(SDL_CONTROLLER_BUTTON_A);
      check(app.help, "sampled reopen");
      SDL_JoystickDetachVirtual(index);
      pump();
      check(app.help && app.paused && app.controls.mode == pc::Mode::Keys,
            "sampled disconnect guide PC fallback");
      SDL_JoystickClose(joy);
      // Screens of all localized pages pass real GL, not just CPU rasterization.
      for (bool es : {true, false}) {
        app.front.nav.opening.language = es ? "es" : "en";
        for (bool pad : {false, true})
          for (int p = 0; p < 4; ++p) {
            app.help = true;
            app.guide.show(pad, p);
            frame();
          }
      }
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
    std::cout << "PC_GUIDE_APP_PASS checks=" << checks << " frames=" << frames
              << " bits=" << sizeof(void *) * 8 << " GL_ERRORS=0\n";
  } catch (const std::exception &e) {
    std::cerr << "PC_GUIDE_APP_FAIL " << e.what() << '\n';
    return 1;
  }
}

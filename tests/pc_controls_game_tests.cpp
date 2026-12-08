#define main voyager_application_entry
#include "../src/main.cpp"
#undef main
int main() {
  try {
    auto root =
        std::filesystem::temp_directory_path() / ("voyager-pad-" + std::to_string(getpid()));
    std::filesystem::create_directories(root);
    setenv("XDG_DATA_HOME", root.c_str(), 1);
    setenv("XDG_CONFIG_HOME", root.c_str(), 1);
    SDL_SetHint(SDL_HINT_JOYSTICK_ALLOW_BACKGROUND_EVENTS, "1");
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_GAMECONTROLLER))
      throw std::runtime_error(SDL_GetError());
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 1);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 4);
    auto win =
        SDL_CreateWindow("PC controls QA", 0, 0, 960, 540, SDL_WINDOW_OPENGL | SDL_WINDOW_HIDDEN);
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
      auto pump = [&]() {
        SDL_PumpEvents();
        SDL_Event e{};
        while (SDL_PollEvent(&e))
          app.event(e);
        SDL_GameControllerUpdate();
      };
      auto step = [&](int n = 1) {
        for (int k = 0; k < n; ++k) {
          pump();
          app.step(1. / 60, false, false);
        }
      };
      int index = SDL_JoystickAttachVirtual(SDL_JOYSTICK_TYPE_GAMECONTROLLER, 6,
                                            SDL_CONTROLLER_BUTTON_MAX, 0);
      check(index >= 0, "SDL virtual controller attach");
      auto joy = SDL_JoystickOpen(index);
      check(joy, "open virtual test device");
      SDL_JoystickSetVirtualAxis(joy, 4, -32768);
      SDL_JoystickSetVirtualAxis(joy, 5, -32768);
      step();
      check(app.front.pads.handles.size() == 1, "one owner despite enumerate + device event");
      check(app.controls.mode == pc::Mode::Keys, "idle connect not pad activity");
      check(!app.controls.sample.buttons[6] && !app.controls.sample.buttons[7],
            "unpressed SDL triggers");
      auto button = [&](SDL_GameControllerButton b, bool down) {
        check(SDL_JoystickSetVirtualButton(joy, b, down) == 0, "SDL virtual button update");
        step();
      };
      auto tap = [&](SDL_GameControllerButton b) {
        button(b, true);
        button(b, false);
      };
      auto axis = [&](int a, Sint16 value) {
        check(SDL_JoystickSetVirtualAxis(joy, a, value) == 0, "SDL virtual axis update");
        step();
      };
      auto frame = [&]() {
        app.render(-1);
        ++frames;
        check(glGetError() == GL_NO_ERROR, "OpenGL1.4 modal/cursor frame");
      };
      // Raw SDL event alone cannot act: only the sampled state drives gameplay.
      SDL_Event raw{};
      raw.type = SDL_CONTROLLERBUTTONDOWN;
      raw.cbutton.button = SDL_CONTROLLER_BUTTON_START;
      app.event(raw);
      check(!app.paused, "raw events not duplicate actions");
      double x = app.player.x;
      axis(0, 24575);
      step(20);
      check(app.player.x != x && app.controls.mode == pc::Mode::Pad,
            "left stick drives EVA and selects pad");
      axis(0, 0);
      frame();
      app.night = true;
      auto light = app.lamp;
      tap(SDL_CONTROLLER_BUTTON_RIGHTSTICK);
      check(app.lamp != light, "R3 toggles light");
      button(SDL_CONTROLLER_BUTTON_START, true);
      check(app.paused && app.pauseIndex == 0, "Start pauses root");
      double clock = app.clock;
      step(50);
      check(app.paused && app.clock == clock, "held Start cannot unpause or run world");
      frame();
      button(SDL_CONTROLLER_BUTTON_START, false);
      axis(1, 32767);
      check(app.pauseIndex == 1, "stick pause navigation immediate");
      step(21);
      check(app.pauseIndex == 1, "menu repeat waits .38sec");
      step(3);
      check(app.pauseIndex == 2, "menu repeat after .38sec");
      axis(1, 0);
      tap(SDL_CONTROLLER_BUTTON_B);
      check(!app.paused, "B resume");
      step(2);
      // Focus loss freezes game, clears hold and prevents held tool/Start from crossing back.
      SDL_Event focus{};
      focus.type = SDL_WINDOWEVENT;
      focus.window.event = SDL_WINDOWEVENT_FOCUS_LOST;
      app.event(focus);
      button(SDL_CONTROLLER_BUTTON_START, true);
      clock = app.clock;
      step(8);
      check(!app.front.nav.visible && !app.paused && app.clock == clock,
            "unfocused pad cannot act");
      focus.window.event = SDL_WINDOWEVENT_FOCUS_GAINED;
      app.event(focus);
      step(3);
      check(!app.paused, "held Start fenced on focus return");
      button(SDL_CONTROLLER_BUTTON_START, false);
      step(2);
      tap(SDL_CONTROLLER_BUTTON_BACK);
      check(app.packUI.open, "View opens backpack");
      frame();
      auto selected = app.packUI.selected;
      tap(SDL_CONTROLLER_BUTTON_DPAD_RIGHT);
      check(app.packUI.selected != selected, "Dpad navigates backpack");
      tap(SDL_CONTROLLER_BUTTON_B);
      check(!app.packUI.open, "B closes backpack");
      step(3);
      // Real sampled trigger -> existing tool rules, including terrain mutation.
      app.player.putOnSurface(app.world, app.player.x);
      app.controls.cursor = true;
      app.controls.cursorX = 0;
      app.controls.cursorY = 8;
      int mined = app.mined;
      axis(5, 32767);
      check(app.controls.sample.buttons[7] && app.drillRun.firing,
            "RT sampled threshold drives tool");
      for (int k = 0; k < 160 && app.mined == mined; ++k)
        step();
      check(app.mined > mined, "RT mines with inventory yield and original duration");
      tap(SDL_CONTROLLER_BUTTON_START);
      check(app.paused, "pause during held RT");
      tap(SDL_CONTROLLER_BUTTON_B);
      step(4);
      check(!app.drillRun.firing && !app.controls.sample.buttons[7], "held RT fenced across modal");
      axis(5, -32768);
      step(2);
      // Native pause destinations, not the missing radar from original.
      tap(SDL_CONTROLLER_BUTTON_START);
      app.pauseIndex = 1;
      tap(SDL_CONTROLLER_BUTTON_A);
      check(app.front.nav.page == startup::Page::Slots && app.front.saving,
            "pause Save opens production slots");
      tap(SDL_CONTROLLER_BUTTON_B);
      check(app.front.nav.page == startup::Page::Game && app.paused, "slots back restores pause");
      app.pauseIndex = 2;
      tap(SDL_CONTROLLER_BUTTON_A);
      check(app.front.nav.page == startup::Page::Slots && !app.front.saving,
            "pause Load opens production slots");
      tap(SDL_CONTROLLER_BUTTON_B);
      app.pauseIndex = 3;
      tap(SDL_CONTROLLER_BUTTON_A);
      check(app.settings, "pause settings opens");
      tap(SDL_CONTROLLER_BUTTON_B);
      check(!app.settings && app.paused, "settings back to pause");
      app.pauseIndex = 4;
      tap(SDL_CONTROLLER_BUTTON_A);
      check(app.help, "pause Help opens, not radar");
      tap(SDL_CONTROLLER_BUTTON_B);
      check(!app.help && app.paused, "help back to pause");
      tap(SDL_CONTROLLER_BUTTON_B);
      step(3);
      // Actual boarding via X, with all native constraints and animation.
      app.player.putOnSurface(app.world, ship::foot(app.world, app.access.x) - 8);
      tap(SDL_CONTROLLER_BUTTON_X);
      check(!app.access.free(), "X starts real Alondra access");
      for (int k = 0; k < 1200 && !app.access.seated(); ++k)
        step();
      check(app.access.seated() && app.bookLive(), "boarding animation completes");
      app.inventory.add(8, 3);
      step();
      tap(SDL_CONTROLLER_BUTTON_LEFTSTICK);
      check(app.bookUI.open, "L3 opens field book at stable cabin");
      frame();
      int bookSelection=app.bookUI.selected;
      tap(SDL_CONTROLLER_BUTTON_A);
      check(app.bookUI.sheet == bookSelection, "A reads known sheet");
      frame();
      tap(SDL_CONTROLLER_BUTTON_B);
      check(app.bookUI.open && app.bookUI.sheet < 0, "B sheet to index");
      tap(SDL_CONTROLLER_BUTTON_B);
      check(!app.bookUI.open, "B closes book");
      step(3);
      tap(SDL_CONTROLLER_BUTTON_BACK);
      check(app.packUI.open, "View cabin cargo modal");
      tap(SDL_CONTROLLER_BUTTON_RIGHTSHOULDER);
      check(app.packUI.ship && app.packUI.page == 0, "RB cargo bank0");
      tap(SDL_CONTROLLER_BUTTON_RIGHTSHOULDER);
      check(app.packUI.ship && app.packUI.page == 1, "RB cargo bank1");
      tap(SDL_CONTROLLER_BUTTON_LEFTSHOULDER);
      check(app.packUI.ship && app.packUI.page == 0, "LB previous cargo bank");
      tap(SDL_CONTROLLER_BUTTON_B);
      step(3);
      // Disconnect active controller pauses rather than continuing a held action.
      axis(2, 24000);
      check(app.controls.mode == pc::Mode::Pad, "active pad before unplug");
      SDL_JoystickClose(joy);
      check(SDL_JoystickDetachVirtual(index) == 0, "detach active virtual controller");
      step();
      check(app.front.pads.handles.empty() && app.paused && !app.drillRun.firing,
            "unplug closes handle and pauses");
      frame();
      // Reconnect held A must not activate selected Resume. Neutral then fresh A does.
      index = SDL_JoystickAttachVirtual(SDL_JOYSTICK_TYPE_GAMECONTROLLER, 6,
                                        SDL_CONTROLLER_BUTTON_MAX, 0);
      joy = SDL_JoystickOpen(index);
      SDL_JoystickSetVirtualAxis(joy, 4, -32768);
      SDL_JoystickSetVirtualAxis(joy, 5, -32768);
      SDL_JoystickSetVirtualButton(joy, SDL_CONTROLLER_BUTTON_A, 1);
      step(5);
      check(app.paused && app.front.pads.handles.size() == 1, "reconnect held A blocked");
      button(SDL_CONTROLLER_BUTTON_A, false);
      tap(SDL_CONTROLLER_BUTTON_A);
      check(!app.paused, "fresh A resumes after release");
      step(3);
      // Film confirmation is a continuous hold; release and focus loss cancel it.
      app.front.nav.page = startup::Page::Film;
      app.front.nav.index = 0;
      app.inputBarrier();
      button(SDL_CONTROLLER_BUTTON_A, true);
      check(app.front.holding == 10000 + SDL_CONTROLLER_BUTTON_A, "film sampled A begins hold");
      app.front.tick(.2);
      check(app.front.nav.hold > 0, "film hold accumulates");
      button(SDL_CONTROLLER_BUTTON_A, false);
      check(app.front.holding == 0 && app.front.nav.hold == 0, "sampled release cancels film hold");
      button(SDL_CONTROLLER_BUTTON_A, true);
      app.front.tick(.1);
      focus.window.event = SDL_WINDOWEVENT_FOCUS_LOST;
      app.event(focus);
      check(app.front.holding == 0 && app.front.nav.hold == 0,
            "focus clears frontend continuous hold");
      focus.window.event = SDL_WINDOWEVENT_FOCUS_GAINED;
      app.event(focus);
      button(SDL_CONTROLLER_BUTTON_A, false);
      SDL_JoystickClose(joy);
      SDL_JoystickDetachVirtual(index);
      pump();
      app.front.destroy(app.ink);
      app.art.destroy(app.ink);
      app.reliefArt.destroy(app.ink);
      app.lightArt.destroy(app.ink);
      app.floraTool.destroy();
    }
    SDL_GL_DeleteContext(gl);
    SDL_DestroyWindow(win);
    SDL_Quit();
    std::filesystem::remove_all(root);
    std::cout << "PASS PC controls SDL virtual/App checks=" << checks << " frames=" << frames
              << " GL0 bits=" << sizeof(void *) * 8 << '\n';
  } catch (const std::exception &e) {
    std::cerr << "FAIL PC controls SDL/App: " << e.what() << '\n';
    return 1;
  }
}

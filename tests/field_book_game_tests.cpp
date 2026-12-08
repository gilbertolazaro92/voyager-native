#define main voyager_application_entry
#include "../src/main.cpp"
#undef main
int main(int argc, char **argv) {
  try {
    auto root =
        std::filesystem::temp_directory_path() / ("voyager-book-" + std::to_string(getpid()));
    std::filesystem::create_directories(root);
    setenv("XDG_DATA_HOME", root.c_str(), 1);
    setenv("XDG_CONFIG_HOME", root.c_str(), 1);
    if (SDL_Init(SDL_INIT_VIDEO))
      throw std::runtime_error(SDL_GetError());
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 1);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 4);
    auto win = SDL_CreateWindow("Book QA", 0, 0, 960, 540, SDL_WINDOW_OPENGL | SDL_WINDOW_HIDDEN);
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
      app.front.nav.page = startup::Page::Game;
      app.front.nav.visible = true;
      app.newGame();
      app.help = false;
      app.blockGameInput = false;
      auto key = [&](SDL_Keycode k) {
        SDL_Event e{};
        e.type = SDL_KEYDOWN;
        e.key.keysym.sym = k;
        app.event(e);
      };
      auto frame = [&]() {
        app.render(-1);
        ++frames;
        check(glGetError() == GL_NO_ERROR, "GL render");
      };
      auto audio = [&]() { return app.front.audio.effectsSnapshot(); };
      auto count = [&](const char *id) { return audio().started[foley::index(id)]; };
      auto raw = [&]() {
        auto m = app.snapshot();
        return serializePrototype(app.world, app.player, app.bag, &m);
      };
      key(SDLK_k);
      check(!app.bookUI.open, "outside cannot open");
      app.inventory.add(8, 2);
      app.packUI.show();
      app.step(.1, false, false);
      check(app.fieldBook.data.unread == std::vector<int>{8} && app.fieldBook.ping,
            "pack discovery deferred notification");
      check(count("logEntry") == 0, "pack hides notification sound");
      double t = app.fieldBook.message->time;
      app.step(.5, false, false);
      check(app.fieldBook.message->time == t, "pack freezes message timer");
      app.packUI.close();
      app.blockGameInput = false;
      app.step(.1, false, false);
      check(count("logEntry") == 1 && !app.fieldBook.ping, "world emits logEntry once");
      frame();
      app.player.putOnSurface(app.world, ship::foot(app.world, app.access.x));
      app.access.board(app.world, app.player);
      int guard = 0;
      while (!app.access.seated() && guard++ < 1200)
        app.step(1. / 60, false, false);
      check(app.access.seated() && app.bookLive(), "real ground boarding to ready");
      key(SDLK_k);
      check(app.bookUI.open && app.bookUI.selected == 8 && !app.fieldBook.message,
            "first unread chosen and banner cleared");
      check(count("panel") == 1 && !audio().open, "panel cue with world closed");
      SDL_Event focus{};
      focus.type = SDL_WINDOWEVENT;
      focus.window.event = SDL_WINDOWEVENT_FOCUS_LOST;
      app.event(focus);
      check(!app.front.nav.visible && app.bookUI.open,
            "focus lost preserves modal but hides world");
      app.step(.1, false, false);
      focus.window.event = SDL_WINDOWEVENT_FOCUS_GAINED;
      app.event(focus);
      check(app.front.nav.visible && app.bookUI.open, "focus regained passes modal gateway");
      frame();
      auto clock = app.clock, play = app.played, x = app.player.x;
      key(SDLK_c);
      key(SDLK_i);
      key(SDLK_F2);
      key(SDLK_F5);
      key(SDLK_r);
      for (int i = 0; i < 60; ++i)
        app.step(1. / 60, false, true);
      check(app.bookUI.open && !app.packUI.open && !app.settings && app.access.seated(),
            "modal swallows cabin/pack/settings/save/respawn");
      check(app.clock == clock && app.played == play && app.player.x == x,
            "modal freezes simulation");
      key(SDLK_RETURN);
      check(app.bookUI.sheet == 8 && app.fieldBook.data.unread.empty(), "Enter reads known sheet");
      check(count("pageTurn") == 1, "sheet cue admitted");
      frame();
      key(SDLK_RIGHT);
      check(app.bookUI.selected == 8, "sheet ignores navigation");
      key(SDLK_ESCAPE);
      check(app.bookUI.open && app.bookUI.sheet < 0, "escape sheet back");
      app.bookUI.selected = 17;
      key(SDLK_RETURN);
      check(app.bookUI.sheet < 0 && count("deny") == 1, "unknown denied");
      key(SDLK_ESCAPE);
      check(!app.bookUI.open && app.blockGameInput, "index escape closes with held-input barrier");
      // Pending stock saved before any step: no mutation or new notification on load.
      app.inventory.add(9, 1);
      auto known = app.fieldBook.data.known;
      auto pending = raw();
      check(app.fieldBook.data.known == known, "snapshot is observational");
      if (argc == 3 && std::string(argv[1]) == "--fixture")
        atomicWrite(argv[2], pending);
      auto rec = parsePrototype(pending);
      check(rec.version == 24 && rec.meta.book && book::contains(rec.meta.book->unread, 9),
            "production v15 includes unstepped stock");
      app.restoreRecord(rec);
      check(book::contains(app.fieldBook.data.unread, 9) && !app.fieldBook.message &&
                !app.fieldBook.ping && !app.bookUI.open,
            "load unread silently and closes UI");
      auto logs = count("logEntry");
      app.blockGameInput = false;
      app.step(.1, false, false);
      check(count("logEntry") == logs, "load does not repeat discovery");
      auto bank = encodeBank({BankEntry{pending, rec.meta.timestamp, 0}}, true);
      auto decoded = decodeBank(bank, true);
      check(decoded.size() == 1 &&
                parsePrototype(decoded[0].raw).meta.book->unread == rec.meta.book->unread,
            "normal exchange bank preserves book");
      // Malformed v15 with a repaired checksum still rejected before active state changes.
      auto reject = [&](std::string payload) {
        auto at = payload.rfind("CHECKSUM ");
        payload = payload.substr(0, at);
        payload += "CHECKSUM " + std::to_string(saveChecksum(payload)) + "\n";
        bool failed = false;
        auto before = app.fieldBook.data.known;
        double px = app.player.x;
        try {
          app.restoreRecord(parsePrototype(payload));
        } catch (...) {
          failed = true;
        }
        check(failed && before == app.fieldBook.data.known && px == app.player.x,
              "malformed load transactional");
      };
      auto damaged = pending;
      auto at = damaged.find("BOOK15 ");
      auto end = damaged.find("HEAT16 ", at);
      damaged.replace(at, end - at, "BOOK15 1 2 1\n8 8\n8\n");
      reject(damaged);
      damaged = pending;
      damaged.erase(at, end - at);
      reject(damaged);
      rec.meta.book->known = {-1};
      bool failed = false;
      try {
        app.restoreRecord(rec);
      } catch (...) {
        failed = true;
      }
      check(failed, "direct malformed SaveRecord rejected");
      // Legacy native record: current stock seeded as read, no retroactive discovery/animals.
      auto m = app.snapshot();
      m.heat.reset();
      m.water.reset();
      m.lava.reset(); m.combat.reset(); m.scorch.reset();m.inLava=false;
      m.book.reset();
      auto legacy = serializePrototype(app.world, app.player, app.bag, &m);
      check(parsePrototype(legacy).version == 14, "explicit historical v14");
      app.restoreRecord(parsePrototype(legacy));
      check(app.fieldBook.data.unread.empty() && book::contains(app.fieldBook.data.known, 9) &&
                !app.fieldBook.message,
            "v14 baseline known/read quietly");
      // No synthetic relief/flock added when loading historical opt-out and then writing15.
      m = app.snapshot();
      m.relief = false;
      m.prairie->enabled = false;
      m.prairie->groups.clear();
      m.sails->enabled = false;
      m.sails->pairs.clear();
      app.restoreRecord(parsePrototype(serializePrototype(app.world, app.player, app.bag, &m)));
      auto saved = parsePrototype(raw());
      check(!*saved.meta.relief && !saved.meta.prairie->enabled && !saved.meta.sails->enabled,
            "v15 preserves historical optouts");
      app.front.nav.visible = false;
      key(SDLK_k);
      check(!app.bookUI.open, "hidden cannot open");
      app.front.nav.visible = true;
      key(SDLK_k);
      check(app.bookUI.open, "open restored cabin");
      app.newGame();
      check(!app.bookUI.open && app.fieldBook.data.known.empty() && !app.fieldBook.message,
            "new game clears whole book");
      frame();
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
    std::cout << "PASS field book App checks=" << checks << " frames=" << frames
              << " pointerBits=" << sizeof(void *) * 8 << " GL_ERRORS=0\n";
  } catch (const std::exception &e) {
    std::cerr << "FAIL book App: " << e.what() << '\n';
    return 1;
  }
}

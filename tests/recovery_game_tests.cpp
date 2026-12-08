#define main voyager_application_entry
#include "../src/main.cpp"
#undef main
int main(int argc, char **argv) {
  try {
    auto root =
        std::filesystem::temp_directory_path() / ("voyager-return-" + std::to_string(getpid()));
    std::filesystem::create_directories(root);
    setenv("XDG_DATA_HOME", root.c_str(), 1);
    setenv("XDG_CONFIG_HOME", root.c_str(), 1);
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_GAMECONTROLLER))
      throw std::runtime_error(SDL_GetError());
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 1);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 4);
    auto win =
        SDL_CreateWindow("Recovery QA", 0, 0, 960, 540, SDL_WINDOW_OPENGL | SDL_WINDOW_HIDDEN);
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
      App a;
      a.win = win;
      a.ink.init("assets");
      a.front.init("assets", true);
      a.config.seed = 12345;
      a.config.planetType = "normal";
      a.newGame();
      a.front.nav.page = startup::Page::Game;
      a.front.nav.visible = true;
      a.blockGameInput = false;
      auto frame = [&]() {
        a.render(-1);
        ++frames;
        check(glGetError() == GL_NO_ERROR, "GL1.4 clean");
      };
      auto reload = [&]() {
        auto m = a.snapshot();
        auto raw = vy::serializePrototype(a.world, a.player, a.bag, &m);
        auto r = vy::parsePrototype(raw);
        check(r.version == 24 && r.meta.returns.has_value(), "save20 includes prior recovery continuation");
        a.restoreRecord(r);
        a.front.nav.page = startup::Page::Game;
        a.front.nav.visible = true;
        a.blockGameInput = false;
        return raw;
      };
      // Locate dry support; no invented world edits in end-to-end recovery.
      auto c = a.returnContext();
      std::optional<vy::recovery::Point> site;
      for (int x = 8; x < a.world.width(); x += 16) {
        vy::recovery::Point p{double(x), a.world.surfaceAt(x)};
        if (c.safe(p) && std::abs(vy::wrapDelta(c.doorX, x, a.world.width())) > 180) {
          site = p;
          break;
        }
      }
      check(bool(site), "dry natural support");
      a.player.putOnSurface(a.world, site->x);
      a.inventory = vy::Inventory{};
      a.inventory.slots[3] = {7, 61, true};
      a.inventory.slots[12] = {6, 12, false};
      a.cargoHold.slots[9] = {13, 31, true};
      a.syncBag();
      auto bag = a.inventory.slots, hold = a.cargoHold.slots;
      auto terrain = a.world.tiles;
      int mass = a.surfaceWater.mass();
      a.access.fuel = 37;
      double shipX = a.access.x, shipY = a.access.y;
      a.player.y -= 160;
      a.player.vx = a.player.vy = 0;
      a.player.onGround = false;
      a.player.fallStartY = a.player.y;
      a.vital.fall = a.player.y;
      a.vital.health = 5;
      for (int i = 0; i < 240 && !a.rescue.phase; ++i)
        a.stepGame(vy::STEP, false, false);
      check(a.rescue.phase == 1 && !a.inventory.used() && a.rescue.rows.size() == 1,
            "real fatal gravity landing seals EVA");
      check(a.cargoHold.slots == hold && a.rescue.rows[0].load == bag,
            "cargo untouched only EVA sealed");
      auto row = a.rescue.rows.front();
      frame();
      auto lost = reload();
      check(a.rescue.phase == 1 && a.vital.health == 0 && a.rescue.rows[0].load == bag,
            "reload lost no duplicated load");
      // Normal movement/mining/modal hotkeys cannot advance avatar during lost. Pause must freeze.
      auto key = [&](SDL_Keycode k) {
        SDL_Event e{};
        e.type = SDL_KEYDOWN;
        e.key.keysym.sym = k;
        a.event(e);
      };
      double px = a.player.x, py = a.player.y;
      key(SDLK_i);
      key(SDLK_k);
      key(SDLK_c);
      check(!a.packUI.open && !a.bookUI.open && !a.returnUI.open, "lost gates gameplay modals");
      key(SDLK_ESCAPE);
      double rt = a.rescue.time;
      a.stepGame(.5, false, false);
      check(a.rescue.time == rt, "pause freezes return timer");
      key(SDLK_ESCAPE);
      a.blockGameInput = false;
      auto fuel = a.access.fuel;
      for (int i = 0; i < 90 && a.rescue.phase == 1; ++i)
        a.stepGame(vy::STEP, true, true);
      check(a.rescue.phase == 2 && a.vital.health == 100, "lost to sync exactly once");
      check(a.access.x == shipX && a.access.y == shipY && a.access.fuel == fuel,
            "rescue neither moves nor refuels Alondra");
      check(a.player.x != px || a.player.y != py, "reconnect near Alondra");
      check(a.returnContext().safe({a.player.x, a.player.y}, true),
            "safe arrival supports real suit");
      frame();
      auto sync = reload();
      check(a.rescue.phase == 2 && a.rescue.rows.size() == 1, "reload sync remains sync");
      for (int i = 0; i < 60 && a.rescue.phase; ++i)
        a.stepGame(vy::STEP, false, false);
      check(!a.rescue.phase && a.vital.grace == 3, "sync to grace");
      check(a.inventory.used() == 0 && a.cargoHold.slots == hold && a.world.tiles == terrain &&
                a.surfaceWater.mass() == mass,
            "return preserves load cargo terrain fluid");
      // Keyboard, pad and pointer panel paths share a single model, no duplicated objects.
      a.blockGameInput = false;
      key(SDLK_i);
      check(a.packUI.open, "pack open");
      key(SDLK_l);
      check(a.returnUI.open && !a.packUI.open && !a.returnUI.box, "key ring keyboard");
      frame();
      a.padButton(1, true);
      check(!a.returnUI.open && a.packUI.open, "pad back to pack");
      a.padButton(11, true);
      check(a.returnUI.open, "pad stick opens key ring");
      a.returnAction(1);
      check(!a.rescue.selected, "turn guidance off");
      a.returnAction(0);
      check(a.rescue.selected == row.id, "turn guidance on");
      a.closeReturnUI();
      a.packUI.close();
      a.blockGameInput = false;
      auto anchor = a.rescue.rows[0].anchor;
      check(bool(anchor), "sealed physical case anchor");
      a.player.putOnSurface(a.world, anchor->x);
      a.player.y = anchor->y;
      a.player.onGround = true;
      a.vital.fall = a.player.y;
      a.vital.grace = 0;
      a.cameraX = vy::wrap(a.player.x - a.view().width() / 2, a.world.width());
      a.cameraY = a.player.y - a.view().followY();
      frame();
      a.ink.present(win);
      a.ink.capture(win, "qa/native-recovery-041.bmp");
      auto nearMeta = a.snapshot();
      auto nearCase = vy::serializePrototype(a.world, a.player, a.bag, &nearMeta);
      // Full bag opens modal and does not partially take anything; reload preserves refusal.
      a.inventory.slots.assign(16, vy::ItemStack{17, 64, false});
      a.syncBag();
      auto full = a.inventory.slots;
      key(SDLK_c);
      check(a.returnUI.open && a.returnUI.box && a.returnUI.notice > 0,
            "C full bag opens exact missing panel");
      a.returnAction(0);
      check(a.inventory.slots == full && a.rescue.rows.size() == 1, "refusal atomic");
      frame();
      auto fullMeta = a.snapshot();
      auto fullCase = vy::serializePrototype(a.world, a.player, a.bag, &fullMeta);
      reload();
      check(!a.returnUI.open && a.inventory.slots == full && a.rescue.rows[0].load == bag,
            "save blocked take no duplication");
      a.inventory = vy::Inventory{};
      a.syncBag();
      a.blockGameInput = false;
      key(SDLK_c);
      check(a.rescue.rows.empty() && a.inventory.slots == bag && !a.rescue.selected,
            "C complete exact pickup");
      key(SDLK_c);
      check(a.inventory.slots == bag && a.rescue.rows.empty(), "repeated C no second copy");
      reload();
      check(a.inventory.slots == bag && a.rescue.rows.empty(),
            "picked state stays picked after restart");
      // Empty EVA still reconnects, creates no counterfeit key.
      a.inventory = vy::Inventory{};
      a.syncBag();
      a.vital.health = 0;
      a.blockGameInput = false;
      a.stepGame(vy::STEP, false, false);
      check(a.rescue.phase == 1 && a.rescue.rows.empty(), "empty EVA return no load row");
      reload();
      for (int i = 0; i < 160 && a.rescue.phase; ++i)
        a.stepGame(vy::STEP, false, false);
      check(!a.rescue.phase && a.rescue.rows.empty() && !a.inventory.used(),
            "empty cycle completes");
      // Real gravity landing applies original fall formula once, only outside grace.
      a.player.putOnSurface(a.world, site->x);
      a.player.y -= 160;
      a.player.vx = a.player.vy = 0;
      a.player.onGround = false;
      a.player.fallStartY = a.player.y;
      a.vital.fall = a.player.y;
      a.vital.health = 100;
      a.vital.grace = 0;
      a.blockGameInput = false;
      int lands = 0;
      for (int i = 0; i < 240 && !a.player.onGround; ++i) {
        a.stepGame(vy::STEP, false, false);
        lands += a.player.events.land;
      }
      check(lands == 1 && a.vital.health == 91, "real ten-tile fall original nine damage");
      reload();
      a.blockGameInput = false;
      for (int i = 0; i < 30; ++i)
        a.stepGame(vy::STEP, false, false);
      check(a.vital.health == 91, "landing never reapplies after save");
      // Midfall reload preserves the same damage origin, then grace suppresses a full landing.
      a.player.putOnSurface(a.world, site->x);
      a.player.y -= 160;
      a.player.vx = a.player.vy = 0;
      a.player.onGround = false;
      a.player.fallStartY = a.player.y;
      a.vital.fall = a.player.y;
      a.vital.health = 100;
      a.vital.grace = 0;
      a.blockGameInput = false;
      for (int i = 0; i < 10; ++i)
        a.stepGame(vy::STEP, false, false);
      double fallOrigin = a.vital.fall, midY = a.player.y;
      reload();
      check(a.vital.fall == fallOrigin && a.player.y == midY, "midfall exact damage origin");
      for (int i = 0; i < 240 && !a.player.onGround; ++i)
        a.stepGame(vy::STEP, false, false);
      check(a.vital.health == 91, "midfall reload same landing damage");
      a.player.putOnSurface(a.world, site->x);
      a.player.y -= 160;
      a.player.vx = a.player.vy = 0;
      a.player.onGround = false;
      a.player.fallStartY = a.player.y;
      a.vital.fall = a.player.y;
      a.vital.health = 100;
      a.vital.grace = 3;
      a.blockGameInput = false;
      for (int i = 0; i < 240 && !a.player.onGround; ++i)
        a.stepGame(vy::STEP, false, false);
      check(a.player.onGround && a.vital.health == 100, "grace prevents full landing damage");
      a.vital.health = 91;
      a.vital.grace = 0;
      // Native19 rejects malformed vitality transactionally: old state is unchanged.
      auto live = a.snapshot();
      auto raw = vy::serializePrototype(a.world, a.player, a.bag, &live);
      auto corrupted = raw;
      auto start = corrupted.find("VITAL19 ");
      auto end = corrupted.find('\n', start);
      corrupted.replace(start, end - start, "VITAL19 1 0 0 0");
      auto checksum = corrupted.rfind("CHECKSUM ");
      corrupted.resize(checksum);
      corrupted += "CHECKSUM " + std::to_string(vy::saveChecksum(corrupted)) + "\n";
      bool reject = false;
      try {
        a.restoreRecord(vy::parsePrototype(corrupted));
      } catch (...) {
        reject = true;
      }
      check(reject && a.vital.health == 91, "corrupt recovery rejected atomically");
      for (int kind = 0; kind < 3; ++kind) {
        auto bad = vy::parsePrototype(raw);
        auto &state = bad.meta.returns->first;
        auto &v = bad.meta.returns->second;
        if (kind == 0)
          v.health = 0;
        else if (kind == 1) {
          state.phase = 1;
          v.health = 100;
        } else {
          state.phase = 1;
          v.health = 0;
          bad.meta.inventory->add(7, 1);
        }
        bool rejected = false;
        try {
          a.restoreRecord(bad);
        } catch (...) {
          rejected = true;
        }
        check(rejected && a.vital.health == 91 && a.rescue.phase == 0,
              "direct incoherent return rejected atomically");
      }
      // Explicit18 metadata retains no damage; source historical saves never acquire health
      // silently.
      live.returns.reset();live.lava.reset(); live.combat.reset(); live.scorch.reset();live.inLava=false;
      auto legacy = vy::serializePrototype(a.world, a.player, a.bag, &live);
      auto r = vy::parsePrototype(legacy);
      check(r.version == 18 && !r.meta.returns, "legacy18 still parses");
      a.restoreRecord(r);
      check(!a.vital.enabled && !a.rescue.enabled, "legacy absence remains absent");
      if (argc == 3 && std::string(argv[1]) == "--fixture") {
        vy::atomicWrite(argv[2], lost);
        vy::atomicWrite(std::string(argv[2]) + ".case", nearCase);
        vy::atomicWrite(std::string(argv[2]) + ".full", fullCase);
        vy::atomicWrite(std::string(argv[2]) + ".sync", sync);
        vy::atomicWrite(std::string(argv[2]) + ".live", raw);
      }
      frame();
      a.front.destroy(a.ink);
      a.reliefArt.destroy(a.ink);
      a.lightArt.destroy(a.ink);
      a.floraTool.destroy();
      a.art.destroy(a.ink);
    }
    SDL_GL_DeleteContext(gl);
    SDL_DestroyWindow(win);
    SDL_Quit();
    std::filesystem::remove_all(root);
    std::cout << "RECOVERY_APP_PASS checks=" << checks << " frames=" << frames << " GL_ERRORS=0\n";
    return 0;
  } catch (const std::exception &e) {
    std::cerr << "RECOVERY_APP_FAIL " << e.what() << "\n";
    SDL_Quit();
    return 1;
  }
}

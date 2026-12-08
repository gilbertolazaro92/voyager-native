#define main voyager_application_entry
#include "../src/main.cpp"
#undef main
int main(int argc, char **argv) {
  try {
    auto root =
        std::filesystem::temp_directory_path() / ("voyager-combat-" + std::to_string(getpid()));
    std::filesystem::create_directories(root);
    setenv("XDG_DATA_HOME", root.c_str(), 1);
    setenv("XDG_CONFIG_HOME", root.c_str(), 1);
    SDL_SetHint(SDL_HINT_JOYSTICK_ALLOW_BACKGROUND_EVENTS, "1");
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_GAMECONTROLLER))
      throw std::runtime_error(SDL_GetError());
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 1);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 4);
    auto win = SDL_CreateWindow("Combat QA", 0, 0, 960, 540, SDL_WINDOW_OPENGL | SDL_WINDOW_HIDDEN);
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
      a.config.seed = 27;
      a.config.planetType = "scorched";
      a.newGame();
      a.front.nav.page = startup::Page::Game;
      a.front.nav.visible = true;
      a.blockGameInput = false;
      auto raw = [&]() {
        auto m = a.snapshot();
        m.timestamp = 1800000000000ll;
        return serializePrototype(a.world, a.player, a.bag, &m);
      };
      auto state = [&]() {
        std::ostringstream o;
        combat::write(o, a.encounter);
        return o.str();
      };
      auto load = [&](const std::string &s) {
        a.restoreRecord(parsePrototype(s));
        a.front.nav.page = startup::Page::Game;
        a.front.nav.visible = true;
        a.blockGameInput = false;
      };
      auto frame = [&](const char *name = nullptr) {
        auto before = state();
        auto health = a.vital.health;
        auto tiles = a.world.tiles;
        auto water = a.surfaceWater.mass(), lava = a.surfaceLava.mass();
        a.render(-1);
        ++frames;
        check(glGetError() == GL_NO_ERROR, "combat GL1.4 clean");
        check(state() == before && a.vital.health == health && a.world.tiles == tiles &&
                  a.surfaceWater.mass() == water && a.surfaceLava.mass() == lava,
              "render no simulation mutation");
        if (name) {
          a.ink.present(win);
          a.ink.capture(win, name);
        }
      };
      check(a.encounter.enabled && a.encounter.post && a.vital.enabled && a.rescue.enabled,
            "new local recipe danger2 probe and recovery");
      check(a.encounter.post->hp == 30 && !a.encounter.unit.fire && a.encounter.shield.value == 100,
            "base suit/tool/probe defaults");
      double base = a.encounter.post->base;
      std::cout << "COMBAT_SITE base=" << base << " spawn=" << a.world.spawnX
                << " ship=" << a.access.x << '\n';
      // Configure a natural nearby safe dry support, not arbitrary terrain or an invented enemy.
      auto place = [&](double x) {
        a.player.putOnSurface(a.world, x);
        a.player.fallStartY = a.vital.fall = a.player.y;
        a.cameraX = wrap(a.player.x - a.view().width() / 2, a.world.width());
        a.cameraY = a.player.y - a.view().followY();
      };
      std::optional<double> site;
      for (int d : {80, -80, 96, -96, 112, -112, 64, -64}) {
        ship::Passenger p;
        p.putOnSurface(a.world, wrap(base + d, a.world.width()));
        if (!water::sampleLiquids(a.world, a.surfaceWater, a.surfaceLava, p).hot &&
            !occupied(a.world, p.x, p.y, p.w, p.h) &&
            std::abs(p.y - a.world.surfaceAt(base)) < 70) {
          site = p.x;
          break;
        }
      }
      check(bool(site), "natural accessible dry post approach");
      place(*site);
      a.inventory.slots[3] = {7, 24, true};
      a.syncBag();
      auto initial = raw();
      check(parsePrototype(initial).version == 24, "full native22 record");
      a.encounter.shield.value = 31;
      a.encounter.shield.delay = 1.2;
      a.encounter.unit.fire = true;
      a.encounter.unit.heat = 8;
      a.encounter.unit.lock = 1.3;
      a.encounter.unit.delay = .09;
      a.encounter.post->state = 1;
      a.encounter.post->wind = .4;
      a.encounter.post->aimX = a.player.x;
      a.encounter.post->aimY = a.player.y - a.player.h * .53;
      auto durable = state(), saved = raw();
      load(saved);
      check(state() == durable && a.encounter.unit.waitRelease && a.encounter.bolts.empty(),
            "heat/shield/warning continuation, no transient shot or held input on load");
      auto hp = a.vital.health;
      a.paused = true;
      for (int i = 0; i < 60; i++)
        a.stepGame(STEP, false, false);
      check(state() == durable && a.vital.health == hp,
            "pause freezes heat shield warning and health");
      frame("qa/native-combat-warning-044.bmp");
      a.paused = false;
      a.bookUI.open = true;
      a.stepGame(.5, false, false);
      check(state() == durable, "modal freezes encounter");
      a.bookUI.open = false;
      // Invalid decoded state and repaired-checksum bytes cannot replace current world/GL/suit.
      auto reject = [&](SaveRecord r) {
        auto before = raw();
        auto tex = a.art.terrainAtlas;
        bool failed = false;
        try {
          a.restoreRecord(r);
        } catch (...) {
          failed = true;
        }
        check(failed && raw() == before && a.art.terrainAtlas == tex,
              "invalid combat rejects transactionally");
      };
      for (double n : {-1., 100.001, double(INFINITY), double(NAN)}) {
        auto r = parsePrototype(saved);
        r.meta.combat->shield.value = n;
        reject(r);
      }
      auto bad = parsePrototype(saved);
      bad.meta.combat->post->base += 16;
      bad.meta.combat->post->x += 16;
      reject(bad);
      bad = parsePrototype(saved);
      bad.meta.combat->unit.heat = 7;
      reject(bad);
      bad = parsePrototype(saved);
      bad.meta.returns->first.enabled = false;
      reject(bad);
      auto bytes = saved;
      auto pos = bytes.find("COMBAT22 "), end = bytes.find('\n', pos);
      bytes.replace(pos, end - pos, "COMBAT22 1 1 8 1.3 0.09 -1 1.2 1");
      auto sum = bytes.rfind("CHECKSUM ");
      bytes.resize(sum);
      bytes += "CHECKSUM " + std::to_string(saveChecksum(bytes)) + "\n";
      bool failed = false;
      try {
        load(bytes);
      } catch (...) {
        failed = true;
      }
      check(failed, "repaired checksum bad shield rejected");
      // Preserve historical absence: loading21 never creates a probe, shield gameplay or weapon.
      auto m = a.snapshot();
      m.combat.reset();
      auto legacy = parsePrototype(serializePrototype(a.world, a.player, a.bag, &m));
      check(legacy.version == 21, "legacy21 fixture");
      a.restoreRecord(legacy);
      check(!a.encounter.enabled && !a.encounter.post, "legacy21 combat absence preserved");
      auto lr = parsePrototype(raw());
      check(lr.version == 24 && !lr.meta.combat->enabled, "resave absence explicit in22");
      load(initial);
      place(*site);
      // Real App input gates and heat cost. Keyboard X is one of original fire bindings, not the
      // drill E.
      SDL_Event key{};
      key.type = SDL_KEYDOWN;
      key.key.keysym.sym = SDLK_v;
      a.event(key);
      check(a.encounter.unit.fire && a.encounter.unit.waitRelease,
            "V switches mode with release fence");
      auto keys = const_cast<Uint8 *>(SDL_GetKeyboardState(nullptr));
      keys[SDL_SCANCODE_X] = 1;
      int shots = a.encounter.shots;
      auto ground = a.world.tiles;
      a.stepGame(STEP, false, false);
      check(a.encounter.shots == shots, "mode change cannot fire held trigger");
      keys[SDL_SCANCODE_X] = 0;
      a.stepGame(STEP, false, false);
      keys[SDL_SCANCODE_X] = 1;
      a.stepGame(STEP, false, false);
      check(a.encounter.shots == shots + 1 && a.encounter.unit.heat == 1 &&
                a.encounter.unit.flash > 0,
            "X fires physical bolt with heat and delay");
      frame("qa/native-combat-fire-044.bmp");
      check(a.world.tiles == ground && a.mined == 0, "weapon does not mine terrain");
      a.encounter.unit.heat = 4;
      a.encounter.unit.delay = 0;
      a.encounter.unit.interrupt();
      int fencedShots = a.encounter.shots;
      a.stepGame(.1, false, false);
      check(std::abs(a.encounter.unit.heat - 3.68) < 1e-12 && a.encounter.shots == fencedShots,
            "held trigger behind release fence cools like original scene, never fires");
      keys[SDL_SCANCODE_X] = 0;
      a.encounter.interrupt();
      a.encounter.unit = {};
      a.encounter.shield = {};
      // Field bolts resolve through live App update: natural probe hull30, damage3, loot once.
      for (int i = 0; i < 10; i++) {
        auto &p = *a.encounter.post;
        a.encounter.add(a.world, p.x, p.y, 0, 0);
        a.stepGame(STEP, false, false);
      }
      check(a.encounter.post->state == 2 && a.encounter.post->hp == 0 && a.encounter.kills == 1 &&
                a.encounter.post->paid,
            "10 real hits disable30 hull and pay once");
      check(a.encounter.loot.size() >= 3, "salvage scrap+iron+copper produced");
      auto dead = raw();
      auto loot = a.encounter.loot.size();
      load(dead);
      check(a.encounter.post->state == 2 && a.encounter.post->paid &&
                a.encounter.loot.size() == loot,
            "inactive paid state and salvage survive process record");
      frame("qa/native-combat-inactive-044.bmp");
      a.encounter.post->reset(a.world);
      for (int i = 0; i < 10; i++) {
        auto &p = *a.encounter.post;
        a.encounter.add(a.world, p.x, p.y, 0, 0);
        a.stepGame(STEP, false, false);
      }
      check(a.encounter.loot.size() == loot, "reboot never pays second loot");
      // Pickup preserves full/favorite backpack rules and does not disappear on refusal.
      a.inventory.slots.assign(16, ItemStack{7, 64, true});
      a.syncBag();
      a.encounter.loot = {{"iron", 1, a.player.x, a.player.y - 22, 0}};
      a.stepGame(STEP, false, false);
      check(a.encounter.loot.size() == 1, "full bag retains salvage");
      a.inventory.slots[0] = {};
      a.encounter.loot[0].y = a.player.y - 22;
      a.stepGame(STEP, false, false);
      check(a.encounter.loot.empty() && a.inventory.count(13) == 1, "pickup after making room");
      a.vital.health = 80;
      a.encounter.loot = {{"heart", 1, a.player.x, a.player.y - 22, 0}};
      a.stepGame(STEP, false, false);
      check(a.vital.health == 100 && a.encounter.loot.empty(), "heart heals25 capped at100");
      // Incoming pulse consumes shield first; lava and fall keep their independent health
      // semantics.
      load(initial);
      place(*site);
      a.encounter.post->delay = 2;
      a.encounter.add(a.world, a.player.x, a.player.y - a.player.h * .5, 0, 0, true, 1.8);
      a.stepGame(STEP, false, false);
      check(a.encounter.shield.value == 82 && a.vital.health == 100 &&
                a.encounter.shield.delay == 4,
            "pulse18 absorbed by shield");
      a.encounter.shield.delay = .01;
      a.encounter.shield.service(.02);
      check(a.encounter.shield.value == 82 && a.encounter.shield.delay == 0,
            "delay expiry does not spend remainder recharging");
      a.encounter.shield.service(.2);
      check(a.encounter.shield.value == 87, "base recharge25 per second");
      a.vital.grace = 3;
      auto shield = a.encounter.shield.value;
      a.encounter.add(a.world, a.player.x, a.player.y - a.player.h * .5, 0, 0, true, 1.8);
      a.stepGame(STEP, false, false);
      check(a.encounter.shield.value >= shield && a.vital.health == 100,
            "return grace blocks pulse");
      a.vital.grace = 0;
      a.vital.health = 1;
      a.encounter.shield.value = 0;
      a.encounter.add(a.world, a.player.x, a.player.y - a.player.h * .5, 0, 0, true, 1.8);
      a.stepGame(STEP, false, false);
      check(a.rescue.phase == 1 && a.vital.health == 0 && a.encounter.bolts.empty() &&
                a.inventory.used() == 0,
            "fatal pulse seals actual backpack and starts return");
      auto lost = raw();
      load(lost);
      for (int i = 0; i < 180 && a.rescue.phase; i++)
        a.stepGame(STEP, false, false);
      check(!a.rescue.phase && a.vital.health == 100 && a.encounter.shield.value == 100 &&
                a.encounter.shield.delay == 0 && a.vital.grace > 0,
            "return reconnect restores base shield without moving ship");
      load(initial);
      place(*site);
      a.encounter.unit.fire = true;
      a.encounter.unit.heat = 2.5;
      a.encounter.unit.delay = .07;
      a.encounter.shield.value = 72;
      a.encounter.shield.delay = 1.1;
      a.encounter.post->delay = 2;
      auto fixture = raw();
      if (argc == 3 && std::string(argv[1]) == "--fixture") {
        atomicWrite(argv[2], fixture);
      }
      a.config.planetType = "garden";
      a.newGame();
      check(a.encounter.enabled && !a.encounter.post && a.encounter.loot.empty() &&
                a.encounter.shield.value == 100 && !a.encounter.unit.fire,
            "new planet no hostile/heat/loot contamination");
      frame();
      // Real boarding makes the encounter safe, clears projectiles, and fences weapon input.
      a.blockGameInput = false;
      a.encounter.unit.fire = true;
      double foot = ship::foot(a.world, a.access.x);
      place(foot - 8);
      a.encounter.add(a.world, a.player.x, a.player.y - 20, 50, 0);
      key.key.keysym.sym = SDLK_c;
      a.event(key);
      for (int i = 0; i < 400 && !a.access.aboard(); i++)
        a.stepGame(STEP, false, false);
      check(a.access.aboard() && a.encounter.bolts.empty() && a.encounter.unit.waitRelease,
            "actual cabin entry is safe and interrupts fire");
      a.newGame();
      a.blockGameInput = false;
      // Real SDL virtual controller sampling exercises newly bound LT/RT and right-stick aim.
      auto pump = [&]() {
        SDL_PumpEvents();
        SDL_Event ev{};
        while (SDL_PollEvent(&ev))
          a.event(ev);
        SDL_GameControllerUpdate();
      };
      auto tick = [&](int n = 1) {
        for (int i = 0; i < n; i++) {
          pump();
          a.step(1. / 60, false, false);
        }
      };
      int index = SDL_JoystickAttachVirtual(SDL_JOYSTICK_TYPE_GAMECONTROLLER, 6,
                                            SDL_CONTROLLER_BUTTON_MAX, 0);
      check(index >= 0, "combat pad attach");
      auto joy = SDL_JoystickOpen(index);
      check(joy, "combat pad open");
      SDL_JoystickSetVirtualAxis(joy, 4, -32768);
      SDL_JoystickSetVirtualAxis(joy, 5, -32768);
      tick(2);
      SDL_JoystickSetVirtualAxis(joy, 4, 32767);
      tick();
      check(a.encounter.unit.fire, "LT toggles fire mode through sampled SDL");
      tick(4);
      check(a.encounter.unit.fire, "held LT cannot repeat toggle");
      SDL_JoystickSetVirtualAxis(joy, 4, -32768);
      tick(2);
      SDL_JoystickSetVirtualAxis(joy, 2, 22000);
      SDL_JoystickSetVirtualAxis(joy, 3, -16000);
      tick();
      check(a.encounter.unit.angle < 0 && a.player.facing == 1, "right stick physical gun aim");
      int fired = a.encounter.shots;
      SDL_JoystickSetVirtualAxis(joy, 5, 32767);
      tick(85);
      check(a.encounter.shots == fired + 8 && a.encounter.unit.lock > 0,
            "RT8 shots then thermal lock");
      a.paused = true;
      double heat = a.encounter.unit.heat, lock = a.encounter.unit.lock;
      tick(20);
      check(a.encounter.unit.heat == heat && a.encounter.unit.lock == lock,
            "pad pause freezes gun lock");
      a.paused = false;
      tick(180);
      check(a.encounter.shots == fired + 8, "held RT cannot fire after interrupted lock expires");
      SDL_JoystickSetVirtualAxis(joy, 5, -32768);
      tick(2);
      SDL_JoystickSetVirtualAxis(joy, 5, 32767);
      tick();
      check(a.encounter.shots == fired + 9, "RT release rearms");
      SDL_JoystickClose(joy);
      SDL_JoystickDetachVirtual(index);
      tick(2);
      check(a.encounter.unit.waitRelease, "unplug interrupts trigger");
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
    std::cout << "COMBAT_APP_PASS checks=" << checks << " frames=" << frames << " GL_ERRORS=0\n";
    return 0;
  } catch (const std::exception &e) {
    std::cerr << "COMBAT_APP_FAIL " << e.what() << '\n';
    SDL_Quit();
    return 1;
  }
}

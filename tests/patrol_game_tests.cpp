#define main voyager_application_entry
#include "../src/main.cpp"
#undef main
int main(int argc, char **argv) {
  try {
    auto root =
        std::filesystem::temp_directory_path() / ("voyager-patrol-" + std::to_string(getpid()));
    std::filesystem::create_directories(root);
    setenv("XDG_DATA_HOME", root.c_str(), 1);
    setenv("XDG_CONFIG_HOME", root.c_str(), 1);
    SDL_SetHint(SDL_HINT_JOYSTICK_ALLOW_BACKGROUND_EVENTS, "1");
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_GAMECONTROLLER))
      throw std::runtime_error(SDL_GetError());
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 1);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 4);
    auto win = SDL_CreateWindow("Patrol QA", 0, 0, 960, 540, SDL_WINDOW_OPENGL | SDL_WINDOW_HIDDEN);
    auto gl = SDL_GL_CreateContext(win);
    if (!gl)
      throw std::runtime_error(SDL_GetError());
    int checks = 0, frames = 0;
    auto check = [&](bool b, const char *s) {
      checks++;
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
      auto state = [&]() {
        std::ostringstream out;
        combat::write(out, a.encounter);
        combat::writePatrol(out, a.encounter);
        return out.str();
      };
      auto raw = [&]() {
        auto m = a.snapshot();
        m.timestamp = 1800000000000ll;
        return serializePrototype(a.world, a.player, a.bag, &m);
      };
      auto load = [&](const std::string &s) {
        a.restoreRecord(parsePrototype(s));
        a.front.nav.page = startup::Page::Game;
        a.front.nav.visible = true;
        a.blockGameInput = false;
      };
      auto place = [&](double x) {
        a.player.putOnSurface(a.world, x);
        a.player.fallStartY = a.vital.fall = a.player.y;
        a.cameraX = wrap(a.player.x - a.view().width() / 2, a.world.width());
        a.cameraY = a.player.y - a.view().followY();
      };
      auto frame = [&](const char *path) {
        auto before = state();
        auto tiles = a.world.tiles;
        auto health = a.vital.health;
        a.render(-1);
        frames++;
        check(glGetError() == GL_NO_ERROR, "patrol GL1.4 clean");
        check(before == state() && tiles == a.world.tiles && health == a.vital.health,
              "render is pure including wheel warning aim");
        if (path) {
          a.ink.present(win);
          a.ink.capture(win, path);
        }
      };
      check(a.encounter.patrolEnabled && a.encounter.robots.size() >= 4,
            "new danger2 native patrol roster");
      int drones = 0, wheels = 0;
      for (auto &r : a.encounter.robots) {
        drones += !r.wheel;
        wheels += r.wheel;
        std::cout << "PATROL_SITE " << r.id << " base=" << r.base << " floor=" << r.floor << "\n";
      }
      check(drones >= 3 && wheels >= 1, "both mobile classes present");
      check(parsePrototype(raw()).version == 24, "full save23");
      auto initial = raw();
      // Isolate each original unit without changing terrain or immutable placement.
      auto isolate = [&](size_t who) {
        for (size_t i = 0; i < a.encounter.robots.size(); i++)
          if (i != who) {
            auto &r = a.encounter.robots[i];
            r.hp = 0;
            r.state = 2;
            r.paid = true;
          }
        a.encounter.clear();
      };
      size_t wi = 0, di = 0;
      for (size_t i = 0; i < a.encounter.robots.size(); i++) {
        auto &r = a.encounter.robots[i];
        if (r.wheel && !r.cave)
          wi = i;
        if (!r.wheel && !r.cave)
          di = i;
      }
      check(a.encounter.robots[wi].wheel && !a.encounter.robots[wi].cave, "surface wheel");
      auto &r = a.encounter.robots[wi];
      place(r.base);
      isolate(wi);
      double ex = a.player.x, ey = a.player.y - a.player.h * .5;
      // Set only mobile coordinates/target, within the encounter: exact eye at player centre.
      r.x = ex;
      r.y = ey + 10;
      r.state = 1;
      r.wind = .01;
      r.delay = 0;
      r.aimX = ex;
      r.aimY = ey;
      r.facing = 1;
      a.encounter.shield.value = 100;
      a.vital.grace = 0;
      auto tiles = a.world.tiles;
      a.stepCombat(.02);
      check(a.encounter.shield.value == 82 && a.vital.health == 100,
            "R1 hitscan reaches real shield through stepCombat");
      check(r.beam == .16 && r.delay == 1.65 && a.encounter.pulses == 1,
            "R1 beam and real shot cooldown");
      frame("qa/native-patrol-beam-045.bmp");
      check(a.world.tiles == tiles, "beam never mines");
      // Offscreen optical source must cancel warning, not fire from a visible far beam segment.
      r.state = 1;
      r.wind = .01;
      r.delay = 0;
      r.aimX = ex;
      r.aimY = ey;
      a.cameraX = wrap(r.x + 100, a.world.width());
      double shield = a.encounter.shield.value;
      a.stepCombat(.02);
      check(a.encounter.shield.value == shield && r.state == 0 && r.wind == 0,
            "offscreen emitter cannot fire");
      // Cabin clears beams/bolts and cancels warning, preserves earned cooldown minus dt.
      r.state = 1;
      r.wind = .7;
      r.beam = .16;
      r.delay = 1.3;
      a.access.enter("ready");
      a.stepCombat(.1);
      check(r.state == 0 && r.wind == 0 && r.beam == 0 && std::abs(r.delay - 1.2) < 1e-12 &&
                a.encounter.bolts.empty(),
            "cabin calm preserves cooldown");
      load(initial);
      isolate(wi);
      auto &rw = a.encounter.robots[wi];
      place(wrap(rw.base + 80, a.world.width()));
      rw.state = 1;
      rw.wind = .65;
      rw.delay = 0;
      rw.aimX = a.player.x;
      rw.aimY = a.player.y - a.player.h * .49;
      rw.hunt = 2.1;
      rw.spin = 1.234;
      auto saved = raw(), durable = state();
      load(saved);
      check(state() == durable, "warning hunt wheel spin full continuation");
      check(a.encounter.bolts.empty() && a.encounter.sparks.empty() && a.encounter.unit.waitRelease,
            "load resets transient bolts input fence");
      frame("qa/native-patrol-warning-045.bmp");
      a.paused = true;
      for (int i = 0; i < 30; i++)
        a.stepGame(STEP, false, false);
      check(state() == durable, "pause freezes all patrol state");
      a.paused = false;
      a.bookUI.open = true;
      a.stepGame(.2, false, false);
      check(state() == durable, "modal freezes all patrol state");
      a.bookUI.open = false;
      auto reject = [&](SaveRecord record) {
        auto before = raw();
        auto tex = a.art.terrainAtlas;
        bool fail = false;
        try {
          a.restoreRecord(record);
        } catch (...) {
          fail = true;
        }
        check(fail && raw() == before && tex == a.art.terrainAtlas,
              "corrupt patrol rejects before mutation");
      };
      for (int k = 0; k < 7; k++) {
        auto record = parsePrototype(saved);
        auto &q = record.meta.combat->robots[wi];
        if (k == 0)
          q.base += 16;
        if (k == 1)
          q.phase += .1;
        if (k == 2)
          q.id = "R/surface/99";
        if (k == 3)
          q.delay = 2;
        if (k == 4)
          q.x = NAN;
        if (k == 5)
          record.meta.combat->robots.push_back(q);
        if (k == 6)
          q.cave = !q.cave;
        reject(record);
      }
      auto beforeCorrupt = raw();
      auto bytes = saved;
      auto pos = bytes.find("PATROL23 "), end = bytes.find('\n', pos);
      bytes.replace(pos, end - pos, "PATROL23 1 999");
      bytes.resize(bytes.rfind("CHECKSUM "));
      bytes += "CHECKSUM " + std::to_string(saveChecksum(bytes)) + "\n";
      bool rejected = false;
      try {
        load(bytes);
      } catch (...) {
        rejected = true;
      }
      check(rejected && raw() == beforeCorrupt,
            "bad roster count with repaired checksum rejected atomically");
      // Actual friendly bolts choose and destroy a roster target, rather than always hitting the
      // post.
      load(initial);
      isolate(di);
      auto &d = a.encounter.robots[di];
      place(d.base);
      d.delay = 1.65;
      d.x = a.player.x;
      d.y = a.player.y - 45;
      d.state = 1;
      d.wind = 1;
      d.aimX = a.player.x;
      d.aimY = a.player.y - 25;
      a.inventory.slots.assign(16, ItemStack{7, 64, true});
      a.syncBag();
      for (int i = 0; i < 10; i++) {
        a.encounter.add(a.world, d.x, d.y, 308, 0);
        a.stepCombat(.001);
      }
      check(d.hp == 0 && d.state == 2 && d.paid && a.encounter.kills == 1,
            "ten physical hits disable drone and pay once");
      check(a.encounter.loot.size() >= 3 && a.encounter.loot.front().owner == d.id,
            "patrol-owned deterministic salvage");
      auto count = a.encounter.loot.size();
      a.encounter.drop(a.world, d, d.id);
      check(a.encounter.loot.size() == count, "no repeated salvage payment");
      auto killed = raw();
      load(killed);
      check(a.encounter.robots[di].hp == 0 && a.encounter.loot.size() == count,
            "dead roster and loot process continuation");
      frame("qa/native-patrol-inactive-045.bmp");
      // Lethal patrol-owned pulse enters real recovery, seals cargo and reconnects safely.
      load(initial);
      isolate(di);
      place(a.encounter.robots[di].base);
      auto &dd = a.encounter.robots[di];
      dd.x = a.player.x;
      dd.y = a.player.y - 25;
      dd.delay = 1.65;
      dd.state = 1;
      dd.wind = 1;
      a.encounter.shield.value = 0;
      a.vital.health = 10;
      a.vital.grace = 0;
      a.encounter.add(a.world, a.player.x, a.player.y - 25, 0, 0, true, 1.8, int(di));
      a.stepGame(STEP, false, false);
      check(a.rescue.phase == 1 && a.vital.health == 0,
            "patrol pulse lethal enters existing return");
      check(a.encounter.bolts.empty(), "return clears all projectile owners");
      for (int i = 0; i < 240; i++)
        a.stepGame(STEP, false, false);
      check(a.vital.health == 100 && a.encounter.shield.value == 100 && a.rescue.phase == 0,
            "patrol death completes real reconnect");
      // Legacy22 must not gain mobile patrols on load or save23.
      load(initial);
      auto m = a.snapshot();
      m.combat->patrolEnabled = false;
      m.combat->robots.clear();
      auto old = serializePrototype(a.world, a.player, a.bag, &m);
      auto at = old.find("PATROL23 ");
      old.erase(at, old.find("META2 ", at) - at);
      old.replace(0, old.find('\n'), "VOYAGER-NATIVE-PROTOTYPE 22");
      old.resize(old.rfind("CHECKSUM "));
      old += "CHECKSUM " + std::to_string(saveChecksum(old)) + "\n";
      load(old);
      check(!a.encounter.patrolEnabled && a.encounter.robots.empty() && a.encounter.enabled,
            "legacy22 retains existing probe only");
      auto rewrite = parsePrototype(raw());
      check(rewrite.version == 24 && !rewrite.meta.combat->patrolEnabled &&
                rewrite.meta.combat->robots.empty(),
            "save23 preserves absent roster");
      if (argc == 3 && std::string(argv[1]) == "--fixture") {
        load(saved);
        a.encounter.unit.fire = true;
        a.encounter.unit.waitRelease = true;
        a.encounter.unit.heat = 0;
        a.encounter.unit.lock = a.encounter.unit.delay = 0;
        a.encounter.shield.value = 100;
        a.encounter.shield.delay = 0;
        std::ofstream(argv[2]) << raw();
      }
    }
    SDL_GL_DeleteContext(gl);
    SDL_DestroyWindow(win);
    SDL_Quit();
    std::filesystem::remove_all(root);
    std::cout << "PATROL_APP_PASS checks=" << checks << " frames=" << frames << " GL_ERRORS=0\n";
    return 0;
  } catch (const std::exception &e) {
    std::cerr << "PATROL_APP_FAIL " << e.what() << "\n";
    return 1;
  }
}

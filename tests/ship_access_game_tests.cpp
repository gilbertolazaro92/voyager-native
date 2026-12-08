#define main voyager_application_entry
#include "../src/main.cpp"
#undef main
#include <set>
int main() {
  try {
    auto root = std::filesystem::temp_directory_path() /
                ("voyager-access-game-" + std::to_string(getpid()));
    std::filesystem::create_directories(root);
    setenv("XDG_DATA_HOME", root.c_str(), 1);
    setenv("XDG_CONFIG_HOME", root.c_str(), 1);
    if (SDL_Init(SDL_INIT_VIDEO))
      throw std::runtime_error(SDL_GetError());
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 1);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 4);
    auto win =
        SDL_CreateWindow("Access game QA", 0, 0, 480, 270, SDL_WINDOW_OPENGL | SDL_WINDOW_HIDDEN);
    auto ctx = SDL_GL_CreateContext(win);
    if (!ctx)
      throw std::runtime_error(SDL_GetError());
    int checks = 0, frames = 0, restores = 0;
    auto check = [&](bool b, const std::string &s) {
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
      app.player.putOnSurface(app.world, ship::foot(app.world, app.surfaceShipX) - 8);
      auto key = [&](SDL_Keycode code) {
        SDL_Event e{};
        e.type = SDL_KEYDOWN;
        e.key.keysym.sym = code;
        app.event(e);
      };
      key(SDLK_c);
      check(app.access.phase == "approach", "normal C starts approach");
      key(SDLK_c);
      check(app.access.free(), "normal C cancels approach");
      key(SDLK_c);
      std::set<std::string> phases;
      std::string previous;
      bool exited = false;
      for (int f = 0; f < 640; ++f) {
        app.step(1. / 60, true, true); // jump, walking and jet demo must not escape access.
        if (app.access.free() && exited)
          break;
        phases.insert(app.access.phase);
        if (app.access.seated() && app.access.elapsed > .2) {
          key(SDLK_c);
          exited = true;
        }
        if (previous != app.access.phase) {
          previous = app.access.phase;
          auto m = app.snapshot();
          auto raw = serializePrototype(app.world, app.player, app.bag, &m);
          auto p = app.player;
          auto s = app.access;
          auto beforeTiles = app.world.tiles;
          auto beforeTerrain = app.art.terrainAtlas;
          auto beforeCargo = app.cargoHold;
          auto invalid = parsePrototype(raw);
          invalid.meta.access->access.y += 1;
          bool rejected = false;
          try {
            app.restoreRecord(invalid);
          } catch (...) {
            rejected = true;
          }
          check(rejected && app.world.tiles == beforeTiles &&
                    app.art.terrainAtlas == beforeTerrain && app.player.x == p.x &&
                    app.player.y == p.y && app.access.phase == s.phase &&
                    app.cargoHold == beforeCargo,
                "failed App restore preserves CPU/GL/access/cargo");
          // Direct installation must also reject before GL allocation/commit.
          invalid.meta = m;
          invalid.meta.access->access.x += 1;
          rejected = false;
          try {
            app.installPlanet(generation::Planet{}, app.world, app.player, app.bag, invalid.meta);
          } catch (...) {
            rejected = true;
          }
          check(rejected && app.art.terrainAtlas == beforeTerrain && app.access.phase == s.phase,
                "direct install validates continuation");
          app.restoreRecord(parsePrototype(raw));
          check(app.player.x == p.x && app.player.y == p.y && app.player.evaScale == p.evaScale &&
                    app.access.phase == s.phase && app.access.elapsed == s.elapsed &&
                    app.access.clock == s.clock,
                "App restore preserves exact phase and EVA");
          ++restores;
          auto cargo = cargo::link(app.cargoContext());
          check(cargo.withdraw == app.access.seated() && cargo.deposit == app.access.seated(),
                "cargo authorized only in stable seat");
          auto before = app.player;
          key(SDLK_r);
          check(app.player.x == before.x && app.player.y == before.y && app.access.phase == s.phase,
                "debug R cannot break an active access");
          auto t = app.access.elapsed;
          key(SDLK_ESCAPE);
          app.step(.1, true, true);
          check(app.access.elapsed == t, "pause freezes access");
          key(SDLK_ESCAPE);
          key(SDLK_i);
          app.step(.1, true, true);
          check(app.access.elapsed == t, "inventory freezes access");
          key(SDLK_i);
          app.blockGameInput = false;
          if (app.access.seated()) {
            key(SDLK_F5);
            auto saved = readPrototype(userDir(false) / "slot1.vyn");
            check(saved.version == 24 && saved.meta.access->access.phase == "ready",
                  "F5 inside seated");
            key(SDLK_c);
            app.step(.1, false, false);
            key(SDLK_F9);
            check(app.access.phase == "ready" && app.access.elapsed == s.elapsed,
                  "F9 inside seated");
          }
        }
        if (f % 17 == 0) {
          app.render(60);
          ++frames;
        }
      }
      check(exited && app.access.free() && phases.size() == 6,
            "normal game complete board/exit cycle");
      check(app.player.evaScale == 1 && app.player.onGround, "exit recovers normal EVA");
      check(!cargo::link(app.cargoContext()).withdraw && cargo::link(app.cargoContext()).deposit,
            "surface deposit restored; withdrawal stays blocked");
      auto outside = app.snapshot();
      check(outside.access && outside.access->access.free(), "snapshot outside v8");
      auto old = outside;
      old.access.reset();
      old.flora.reset();
      old.garden.reset();
      old.trail.reset();
      old.relief.reset(); // Explicitly construct pre-v12 metadata for this legacy-reader test.
      old.sails.reset();
      old.heat.reset();
      old.water.reset();
      old.lava.reset(); old.combat.reset(); old.scorch.reset();old.inLava=false;
      old.book.reset();
      old.prairie.reset(); // Explicit pre-v13 fixture, no fauna continuation.
      old.surfaceShipX.reset();
      app.restoreRecord(parsePrototype(serializePrototype(app.world, app.player, app.bag, &old)));
      check(app.access.free() && app.player.evaScale == 1 && app.access.x == app.surfaceShipX,
            "older save gets a coherent outside access");
      app.newGame();
      check(app.access.free() && app.access.elapsed == 0 && app.access.clock == 0 &&
                app.player.evaScale == 1,
            "new game resets access");
      app.art.destroy(app.ink);
      app.front.destroy(app.ink);
    }
    check(glGetError() == GL_NO_ERROR, "GL errors");
    SDL_GL_DeleteContext(ctx);
    SDL_DestroyWindow(win);
    SDL_Quit();
    std::filesystem::remove_all(root);
    std::cout << "PASS " << checks << " normal access game checks " << sizeof(void *) * 8
              << "-bit; renders=" << frames << " restores=" << restores << " GL_ERRORS=0.\n";
  } catch (const std::exception &e) {
    std::cerr << "FAIL access game: " << e.what() << '\n';
    SDL_Quit();
    return 1;
  }
}

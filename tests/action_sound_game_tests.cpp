#define main voyager_application_entry
#include "../src/main.cpp"
#undef main
#include "cultivation_fixture.hpp"
#include "ecology_fixture.hpp"
#include "sails_fixture.hpp"
using namespace sailsQA;
int main() {
  try {
    auto root = std::filesystem::temp_directory_path() /
                ("voyager-action-sound-" + std::to_string(getpid()));
    std::filesystem::create_directories(root);
    setenv("XDG_DATA_HOME", root.c_str(), 1);
    setenv("XDG_CONFIG_HOME", root.c_str(), 1);
    if (SDL_Init(SDL_INIT_VIDEO))
      throw std::runtime_error(SDL_GetError());
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 1);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 4);
    auto win =
        SDL_CreateWindow("Action sound QA", 0, 0, 960, 540, SDL_WINDOW_OPENGL | SDL_WINDOW_HIDDEN);
    auto gl = SDL_GL_CreateContext(win);
    check(gl, "actual GL1.4");
    int frames = 0;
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
      check(app.front.audio.device, "actual SDL dummy audio device");
      std::array<int, 9> levels{100, 0, 0, 100, 100, 100, 100, 100, 0};
      app.front.audio.worldLevels(levels, false);
      auto audio = [&]() { return app.front.audio.effectsSnapshot(); };
      auto count = [&](const char *id) { return audio().started[foley::index(id)]; };
      auto cooldown = [&]() {
        SDL_LockAudioDevice(app.front.audio.device);
        app.front.audio.world.last.fill(-5);
        SDL_UnlockAudioDevice(app.front.audio.device);
      };
      auto key = [&](SDL_Keycode k) {
        SDL_Event e{};
        e.type = SDL_KEYDOWN;
        e.key.keysym.sym = k;
        app.event(e);
      };
      app.step(STEP, false, false);
      auto baseline = audio().starts;
      key(SDLK_i);
      check(app.packUI.open && audio().toneStarts == 1 && !audio().open,
            "opening pack is UI scoped, stops world");
      key(SDLK_ESCAPE);
      check(!app.packUI.open && count("packClose") == 1, "user closes pack cue");
      app.packUI.show();
      app.inventory = Inventory{};
      app.inventory.add(8, 10);
      app.inventory.add(9, 2);
      app.packCommand(100);
      app.packCommand(102);
      check(count("stack") == 1 && app.inventory.slots[2].n == 10, "real stack move cue");
      app.packCommand(302);
      check(count("mark") == 1 && app.inventory.slots[2].favorite, "real mark cue");
      cooldown();
      app.packCommand(303);
      check(count("stack") == 2, "actual sort cue");
      app.packCommand(304);
      check(count("deny") == 1, "failed cargo action cue");
      app.packUI.close();
      app.blockGameInput = false;
      // Every native flora tool path retains original silent-support versus explicit harvest rules.
      for (const char *kind : {"tree", "plant", "full", "support"}) {
        EcologyFixture f(kind);
        app.restoreRecord(parsePrototype(f.raw()));
        app.front.audio.setWorld(true);
        cooldown();
        auto before = audio();
        auto drillBefore = app.toolSound.admitted;
        for (int j = 0; j < 160; ++j) {
          app.updateTool(1. / 60, true, true, f.aimX, f.aimY, 0);
          if (app.floraTool.stopped || app.mined)
            break;
        }
        check(f.tree ? app.art.vegetation().nativeTrees[f.index].cut : app.art.vegetation().nativePlants[f.index].cut,
              "actual completed tool action");
        auto after = audio();
        uint64_t tones = std::string(kind) == "plant" ? 1 : std::string(kind) == "support" ? 0 : 2;
        check(after.toneStarts == before.toneStarts + tones + app.toolSound.admitted - drillBefore,
              "original harvesting tone count, even full tree bag");
        if (std::string(kind) == "support") {
          int k = foley::index(sound::mineralCue(
              f.planet.world.at(int(f.aimX / TILE), int(f.aimY / TILE)),
              items::catalog[minedItem(f.planet.world.at(int(f.aimX / TILE), int(f.aimY / TILE)))]
                  .id));
          check(after.started[k] == before.started[k] + 1, "actual support excavation mineral cue");
        }
        auto moreDrill = app.toolSound.admitted;
        app.updateTool(1. / 60, true, true, f.aimX, f.aimY, 0);
        check(audio().toneStarts == after.toneStarts + app.toolSound.admitted - moreDrill,
              "holding completed harvest cannot duplicate sound");
      }
      CultivationFixture seed;
      app.restoreRecord(parsePrototype(seed.raw()));
      app.packUI.show();
      app.packUI.selected = 3;
      app.front.audio.setWorld(false);
      auto tones = audio().toneStarts;
      app.packCommand(301);
      check(audio().toneStarts == tones + 1 && app.inventory.slots[3].n == 2,
            "seed tone audible in modal UI scope, seed consumed once");
      auto trees = app.art.vegetation().nativeTrees.size();
      cooldown();
      auto denials = count("deny");
      app.packCommand(301);
      check(count("deny") == denials + 1 && app.art.vegetation().nativeTrees.size() == trees,
            "invalid seed site denial, no fake plant");
      app.packUI.close();
      app.blockGameInput = false;
      app.config.seed = 27;
      app.config.planetType = "garden";
      app.newGame();
      app.player.putOnSurface(app.world, app.prairieLife.groups[0].site.x + 115);
      app.step(.03, false, false);
      // Production observer is invoked by actual App.step. Transition into and out of a real perch.
      auto &g = app.sailLife.pairs[0];
      auto &b = g.birds[0];
      b.mode = "posada";
      b.reason = "lluvia";
      b.perch = sail::Perch{b.x, b.y, b.u, -2, true};
      app.wildlifeSound.step(app.world, app.prairieLife, app.sailLife, true, true,
                             {b.x, b.y + 21.6, 48}, app.front.audio);
      app.player.x = b.x;
      app.player.y = b.y + 21.6;
      cooldown();
      auto wings = count("wingsUp");
      app.step(.03, false, false);
      check(count("wingsUp") == wings + 1 && b.mode == "traslado",
            "production physics invalidates support and source emits wingsUp once");
      auto world = app.world.tiles;
      auto inv = app.inventory;
      auto flora = app.floraRandom.a, climate = app.weather.random.a;
      auto started = audio().starts;
      for (int i = 0; i < 8; ++i) {
        app.render(-1);
        ++frames;
      }
      check(audio().starts == started && app.world.tiles == world && app.inventory == inv &&
                app.floraRandom.a == flora && app.weather.random.a == climate,
            "render does not trigger sound or consume simulation randomness");
      // Modal reset remembers no old wings/hooves on resume; no retrospective sound after
      // save/load.
      auto snapshot = app.snapshot();
      auto raw = serializePrototype(app.world, app.player, app.bag, &snapshot);
      app.restoreRecord(parsePrototype(raw));
      check(!audio().open && !audio().command, "restoring cancels live effects/jet");
      started = audio().starts;
      app.step(.01, false, false);
      check(audio().starts == started, "load initializes observers silently");
      for (int modal = 0; modal < 5; ++modal) {
        app.paused = modal == 0;
        app.help = modal == 1;
        app.settings = modal == 2;
        app.packUI.open = modal == 3;
        app.front.nav.visible = modal != 4;
        app.step(.03, false, false);
        check(!audio().open, "all modals/focus close world scope");
        app.paused = app.help = app.settings = app.packUI.open = false;
        app.front.nav.visible = true;
        app.step(.01, false, false);
      }
      // Ground access: acoustic edges follow actual access mechanics and have silent restoration.
      app.config.seed = 12345;
      app.config.planetType = "normal";
      app.newGame();
      app.player.putOnSurface(app.world, ship::foot(app.world, app.access.x));
      app.step(.01, false, false);
      cooldown();
      auto ramp = count("rampMove"), seal = count("hatchSeal"), metal = count("bootMetal");
      check(app.access.board(app.world, app.player), "actual boarding starts");
      for (int i = 0; i < 700 && !app.access.seated(); ++i) {
        app.step(1. / 60, false, false);
        SDL_Delay(1);
      }
      check(app.access.seated() && count("rampMove") == ramp + 1 &&
                count("hatchSeal") == seal + 1 && count("bootMetal") > metal,
            "boarding/ramp/seal/metal sources exactly at real edges");
      cooldown();
      auto hatch = count("hatchOpen");
      check(app.access.exit(), "actual exit starts");
      for (int i = 0; i < 700 && !app.access.free(); ++i) {
        app.step(1. / 60, false, false);
        SDL_Delay(1);
      }
      check(app.access.free() && count("hatchOpen") == hatch + 1 && count("rampMove") == ramp + 2,
            "exit hatch and opening ramp thresholds");
      // Visible UI effects survive a paused world; focus loss kills every group without replay.
      app.paused = true;
      app.step(.03, false, false);
      cooldown();
      check(app.front.audio.play("panel"), "UI audible during pause");
      SDL_Delay(60);
      auto clock = audio().clock;
      SDL_Delay(60);
      check(audio().clock > clock, "actual callback advances while world paused");
      SDL_Event focus{};
      focus.type = SDL_WINDOWEVENT;
      focus.window.event = SDL_WINDOWEVENT_FOCUS_LOST;
      app.event(focus);
      check(!app.front.audio.play("panel") && !audio().visible,
            "actual focus event blocks UI and world immediately");
      SDL_Delay(40);
      check(!audio().live(), "focus fades all transient sources");
      app.front.audio.setVisible(true);
      app.front.nav.visible = true;
      levels[7] = 0;
      app.front.audio.worldLevels(levels, false);
      check(!app.front.audio.play("panel"), "UI family zero");
      levels[7] = 100;
      app.front.audio.worldLevels(levels, true);
      check(!app.front.audio.play("mineOre") && !app.front.audio.tone(660, .08, true, .18),
            "mute applies to tones and Foley");
      app.front.audio.worldLevels(levels, false);
      app.front.audio.clearEffects();
      check(audio().starts > baseline, "new sounds actually admitted by SDL mixer");
      app.reliefArt.destroy(app.ink);
      app.lightArt.destroy(app.ink);
      app.art.destroy(app.ink);
      app.front.destroy(app.ink);
    }
    check(glGetError() == GL_NO_ERROR, "GL errors");
    SDL_GL_DeleteContext(gl);
    SDL_DestroyWindow(win);
    SDL_Quit();
    std::filesystem::remove_all(root);
    std::cout
        << "PASS action sound game bits=" << sizeof(void *) * 8 << " checks=" << checks
        << " frames=" << frames
        << " SDL_callback/pack/mining/harvest/seed/wings/access/scopes/quiet-load GL_ERRORS=0\n";
    return 0;
  } catch (const std::exception &e) {
    std::cerr << "FAIL action sound game " << e.what() << '\n';
    SDL_Quit();
    return 1;
  }
}

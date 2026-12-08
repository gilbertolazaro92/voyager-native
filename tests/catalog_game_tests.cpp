#define main voyager_application_entry
#include "../src/main.cpp"
#undef main
#include "../src/meadow_watch.hpp"
// Negative integration boundary: an isolated local garden must NOT acquire danger1 or
// extra actors merely because a future catalogue planner exists in the source tree.
int main() {
  try {
    auto root = std::filesystem::temp_directory_path() / ("voyager-catalog-" + std::to_string(getpid()));
    std::filesystem::create_directories(root);
    setenv("XDG_DATA_HOME", root.c_str(), 1); setenv("XDG_CONFIG_HOME", root.c_str(), 1);
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_GAMECONTROLLER)) throw std::runtime_error(SDL_GetError());
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 1); SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 4);
    auto win = SDL_CreateWindow("Catalogue boundary QA", 0, 0, 960, 540, SDL_WINDOW_OPENGL | SDL_WINDOW_HIDDEN);
    auto gl = SDL_GL_CreateContext(win); if (!gl) throw std::runtime_error(SDL_GetError());
    int checks = 0, frames = 0;
    auto ck = [&](bool b, const char *s) { ++checks; if (!b) throw std::runtime_error(s); };
    {
      App a; a.win = win; a.ink.init("assets"); a.front.init("assets", true);
      for (auto [seed, extra] : {std::pair<uint32_t,int>{4,192}, {7,0}, {41,320}}) {
        a.config.planetType = "garden"; a.config.seed = seed; a.config.planetExtra = extra; a.newGame();
        a.front.nav.page = startup::Page::Game; a.front.nav.visible = true; a.blockGameInput = false;
        ck(a.encounter.robots.empty() && !a.encounter.post, "No invented local danger1 patrol");
        auto raw = [&]() { auto m = a.snapshot(); m.timestamp = 1800000000000ll; return serializePrototype(a.world, a.player, a.bag, &m); };
        auto before = raw(); auto r = parsePrototype(before);
        ck(r.version == 24 && r.meta.combat && r.meta.combat->robots.empty(), "Native24 absence preserved");
        // Real original start policy, tested separately against actual original catalogues.
        std::vector<catalog::Body> single{{"local", "planeta", "garden", seed, 99}};
        catalog::assignRisk(single, "local", seed);
        ck(single[0].danger == 0 && !watch::plan(single[0], regenerate(r.meta.identity)), "Initial world is not eligible");
        for (const auto &key : {"home", "K", "G", "A"}) {
          auto report=catalog::query({"--catalog-seed",std::to_string(seed),"--catalog-profile",key});
          ck(report.get(u"mode").is("catalogue-read-only") && !report.get(u"localSaveBound").boolean,"Explicit unbound query");
          ck(raw()==before,"Query cannot mutate current world, actor, cargo or continuation");
        }
        for (int i = 0; i < 120; ++i) a.stepGame(STEP, false, false);
        ck(a.encounter.robots.empty(), "No delayed watch injection");
        a.restoreRecord(r);
        ck(raw() == before && a.encounter.robots.empty(), "Exact load without new catalogue metadata");
        a.render(-1); ++frames; ck(glGetError() == GL_NO_ERROR, "GL1.4 clean");
      }
    }
    SDL_GL_DeleteContext(gl); SDL_DestroyWindow(win); SDL_Quit(); std::filesystem::remove_all(root);
    std::cout << "CATALOG_GAME48_PASS checks=" << checks << " frames=" << frames << " GL_ERRORS=0 NO_LOCAL_INJECTION=1\n";
  } catch (const std::exception &e) { std::cerr << "CATALOG_GAME48_FAIL " << e.what() << '\n'; return 1; }
}

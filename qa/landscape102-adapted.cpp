// Exercise the real SceneArt/Painter implementation with a real legacy GL context.
#define main voyager_application_entry
#include "../src/main.cpp"
#undef main
int main() {
  SDL_Window *window = nullptr;
  SDL_GLContext context = nullptr;
  int checks = 0;
  auto check = [&](bool b, const char *msg) {
    ++checks;
    if (!b)
      throw std::runtime_error(msg);
  };
  try {
    check(SDL_Init(SDL_INIT_VIDEO) == 0, "SDL init");
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 1);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 4);
    window = SDL_CreateWindow("Landscape cache QA", 0, 0, 480, 270,
                              SDL_WINDOW_OPENGL | SDL_WINDOW_HIDDEN);
    check(window, "window");
    context = SDL_GL_CreateContext(window);
    check(context, "GL context");
    Painter ink;ink.assetBase="assets";
    SceneArt art;
    generation::Planet p;
    World w = p.world;
    art.init(w, p, ink);
    check(art.pictures.empty(), "empty initial cache");
    check(art.atmosphere.seed == p.options.seed && art.atmosphere.clouds.size() == 18 &&
              art.atmosphere.nearStars.size() == 150 && art.atmosphere.farStars.size() == 90,
          "native atmosphere identity and bounded counts");
    auto atmosphereFrame = [&]() {
      ink.begin(window);
      glEnable(GL_BLEND);
      glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
      art.currentStars = 150;
      art.sky(ink, 1024.75, {0, 1, .5}, cycle(0));
      art.clouds(ink, -4096.25, 123.5, {0, 1, .5}, qualities[5]);
      ink.end();
      std::vector<uint8_t> rgba(480 * 270 * 4);
      glReadPixels(0, 0, 480, 270, GL_RGBA, GL_UNSIGNED_BYTE, rgba.data());
      return rgba;
    };
    auto firstAtmosphere = atmosphereFrame();
    auto cloudX = art.atmosphere.clouds[0].x;
    art.vw = 640;
    art.vh = 360;
    atmosphereFrame();
    check(art.atmosphere.clouds[0].x == cloudX && art.atmosphere.initialWidth == 480,
          "resize only changes drawing bounds, never re-rolls clouds");
    art.vw = 480;
    art.vh = 270;
    check(atmosphereFrame() == firstAtmosphere, "atmosphere after viewport roundtrip");
    auto pixels = art.picture(-3, ink).cpu.data;
    check(pixels == landscape::horizon(p.options.seed, w.cols, 0, 2).image.data,
          "real cached native band");
    for (int pass = 0; pass < 2; pass++) {
      for (int f = 0; f < 9; f++)
        for (int l = 0; l < 3; l++) {
          auto &t = art.picture(-1 - f * 3 - l, ink);
          auto b = landscape::horizon(p.options.seed, w.cols, f, l);
          check(t.cpu.data == b.image.data && t.cycles == b.cycles, "band after LRU eviction");
          check(art.pictures.size() <= 48, "bounded band cache");
        }
      for (size_t i = 0; i < p.trees.size(); ++i)
        for (bool wind : {false, true}) {
          const auto &tree = p.trees[i];
          int id = -1000000 - int(i) * 2 - int(wind);
          auto &texture = art.picture(id, ink);
          auto expected = botany::canopyKind(tree.kind)
                              ? botany::canopy(art.vegetation().treeLibrary, tree, art.vegetation().forestTrees[i], wind)
                              : botany::fallback(tree);
          check(texture.cpu.data == expected.image.data && texture.ax == expected.ax &&
                    texture.ay == expected.ay,
                "tree after LRU eviction / anchors");
          check(art.pictures.size() <= 48, "bounded tree textures");
        }
      for (size_t i = 0; i < p.plants.size(); i++) {
        auto &t = art.picture(-1000 - int(i), ink);
        check(t.cpu.data == landscape::plant(p.plants[i]).data, "plant after LRU eviction");
        check(art.pictures.size() <= 48, "bounded plant cache");
      }
    }
    check(art.picture(-3, ink).cpu.data == pixels, "band regenerated identically");
    art.reset();
    check(art.picture(-3, ink).cpu.data == pixels && !art.haveHorizon, "same planet reset");
    check(atmosphereFrame() == firstAtmosphere && art.atmosphere.clouds[0].x == cloudX,
          "terrain cache reset does not re-roll atmosphere");
    generation::Options o;
    o.seed = 54321;
    o.width = 320;
    o.type = "garden";
    generation::Planet other(o);
    World otherWorld = other.world;
    art.init(otherWorld, other, ink);
    check(art.atmosphere.seed == o.seed && art.atmosphere.clouds[0].x != cloudX &&
              atmosphereFrame() != firstAtmosphere,
          "new planet has its own atmosphere and visible sky");
    check(art.pictures.empty() && art.vegetation().nativePlants.size() == other.plants.size(),
          "new planet clears generated cache");
    check(art.picture(-3, ink).cpu.data == landscape::horizon(o.seed, o.width, 0, 2).image.data,
          "new seed and width");
    for (size_t i = 0; i < other.plants.size(); i++)
      check(art.picture(-1000 - int(i), ink).cpu.data == landscape::plant(other.plants[i]).data,
            "new planet plant identity");
    check(art.vegetation().nativeTrees.size() == other.trees.size(), "new tree metadata");
    for (size_t i = 0; i < other.trees.size(); ++i) {
      const auto &tree = other.trees[i];
      auto expected = botany::canopyKind(tree.kind)
                          ? botany::canopy(art.vegetation().treeLibrary, tree, art.vegetation().forestTrees[i])
                          : botany::fallback(tree);
      check(art.picture(-1000000 - int(i) * 2, ink).cpu.data == expected.image.data,
            "new planet tree identity");
    }
    bool rejected = false;
    try {
      art.picture(-500, ink);
    } catch (const std::runtime_error &) {
      rejected = true;
    }
    check(rejected, "bad generated key rejected");
    // Exercise the real draw path, not only the CPU art/cache lookup.
    art.init(w, p, ink);
    check(atmosphereFrame() == firstAtmosphere, "return to first planet restores identical sky");
    generation::Tree tree;
    tree.kind = "roble";
    tree.height = 64;
    tree.width = 40;
    tree.x = 128;
    tree.y = 128;
    tree.variant = .13;
    art.vegetation().nativeTrees = {tree};
    art.vegetation().forestTrees = {false};
    art.vegetation().nativePlants.clear();
    auto q = qualities[3];
    ink.begin(window);
    art.foliage(ink, tree.x - 240, tree.y - 180, q, 0, 8);
    ink.end();
    check(art.pictures.count(-1000001) == 1 && art.pictures.count(-1000000) == 0,
          "draw chooses wind crown above7");
    ink.begin(window);
    art.foliage(ink, tree.x - 240, tree.y - 180, q, 0, 7);
    ink.end();
    check(art.pictures.count(-1000000) == 1, "draw chooses still crown at7");
    auto oldWindAge = art.pictures.at(-1000001).age;
    q.wind = false;
    ink.begin(window);
    art.foliage(ink, tree.x - 240, tree.y - 180, q, 0, -8);
    ink.end();
    check(art.pictures.at(-1000001).age == oldWindAge, "quality wind disabled");
    q.wind = true;
    ink.begin(window);
    art.foliage(ink, tree.x - 240, tree.y - 180, q, .5, -8);
    ink.end();
    check(art.pictures.at(-1000001).age == oldWindAge, "draw phase chooses still crown");
    art.vegetation().nativeTrees[0].cut = 1;
    auto age = art.age;
    ink.begin(window);
    art.foliage(ink, tree.x - 240, tree.y - 180, q, 0, 8);
    ink.end();
    check(art.age == age, "cut metadata suppresses drawing (not playable logging)");
    art.destroy(ink);
    check(art.pictures.empty() && art.terrainAtlas == 0 && art.blendTexture == 0 &&
              art.vegetation().nativePlants.empty() && art.vegetation().nativeTrees.empty() && art.vegetation().treeLibrary.cache.empty(),
          "destroy all native scene resources");
    check(art.atmosphere.clouds.empty() && art.atmosphere.nearStars.empty() &&
              art.atmosphere.farStars.empty() && art.atmosphere.initialWidth == 0,
          "destroy atmosphere identity");
    {
      App app;app.ink.assetBase="assets";
      app.newGame();
      auto oldTiles = app.world.tiles;
      auto oldTexture = app.art.terrainAtlas;
      auto oldIdentity = app.activeIdentity.terrain;
      auto oldX = app.player.x;
      auto corrupt = app.world;
      corrupt.original[0] ^= 1;
      SaveMeta meta;
      int items[5]{};
      bool rejected = false;
      try {
        app.installPlanet(p, std::move(corrupt), app.player, items, meta);
      } catch (const std::exception &) {
        rejected = true;
      }
      check(rejected, "staged art mismatch rejected");
      check(app.world.tiles == oldTiles && app.activeIdentity.terrain == oldIdentity &&
                app.art.terrainAtlas == oldTexture && glIsTexture(oldTexture) &&
                app.player.x == oldX && app.art.strata.p == &app.world,
            "staged installation failure preserves world, EVA, identity and live GL resources");
      app.config.seed = 876;
      app.newGame();
      check(app.world.seed == 876 && app.art.atmosphere.seed == 876 &&
                app.art.strata.p == &app.world && app.activeIdentity.options.seed == 876,
            "application commits world and all art to new identity together");
      app.config.seed = 12345;
      app.newGame();
      check(app.world.tiles == oldTiles && app.activeIdentity.terrain == oldIdentity &&
                app.art.strata.p == &app.world,
            "application returns to initial identity without stale caches");
      app.art.destroy(app.ink);
    }
    check(glGetError() == GL_NO_ERROR, "no GL error");
    SDL_GL_DeleteContext(context);
    SDL_DestroyWindow(window);
    SDL_Quit();
    std::cout
        << "PASS " << checks << " real scene cache checks; " << sizeof(void *) * 8
        << "-bit; LRU48, deterministic regeneration (trees/horizon/low plants/atmosphere), reset, "
           "changed planet identity, "
           "cleanup and atomic App planet installation; GL errors0. Single-planet test selector, "
           "not galaxy.\n";
  } catch (const std::exception &e) {
    std::cerr << "FAIL " << e.what() << "\n";
    if (context)
      SDL_GL_DeleteContext(context);
    if (window)
      SDL_DestroyWindow(window);
    SDL_Quit();
    return 1;
  }
}

#define main voyager_application_entry
#include "../src/main.cpp"
#undef main
int main() {
  try {
    if (SDL_Init(SDL_INIT_VIDEO))
      throw std::runtime_error(SDL_GetError());
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 1);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 4);
    auto win = SDL_CreateWindow("Ship ground GL QA", 0, 0, 320, 640,
                                SDL_WINDOW_OPENGL | SDL_WINDOW_HIDDEN);
    if (!win)
      throw std::runtime_error(SDL_GetError());
    auto ctx = SDL_GL_CreateContext(win);
    if (!ctx)
      throw std::runtime_error(SDL_GetError());
    glDisable(GL_DITHER);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    Painter ink;
    SceneArt art;
    int checks = 0, frames = 0, maxRGB = 0;
    uint64_t pixels = 0;
    auto check = [&](bool b, const char *s) {
      checks++;
      if (!b)
        throw std::runtime_error(s);
    };
    std::ifstream input("reference/ship-surface-1.6.7/art.txt");
    std::string line;
    for (int state = 0; state < 25; state++) {
      ship::GroundPose p;
      double time = 0;
      if (state < 24) {
        std::getline(input, line);
        std::istringstream row(line);
        row >> time >> p.legL >> p.legR >> p.anchorL >> p.anchorR;
        for (auto &a : p.deck)
          row >> a[0] >> a[1];
        check(bool(row), "art input");
      } else {
        p.anchorL = 900;
        p.anchorR = 400;
        p.legL = p.legR = 16;
        for (int i = 0; i < 13; i++)
          p.deck[i] = {ship::mix(-38, -96, i / 12.), ship::mix(-24, 600, i / 12.)};
      }
      bool blink = time != 0;
      auto cpu = ship::render(p, blink, 256, 640, 112, 96, .8);
      ink.begin(win);
      glViewport(0, 0, 320, 640);
      glMatrixMode(GL_PROJECTION);
      glLoadIdentity();
      glOrtho(0, 320, 640, 0, -1, 1);
      glMatrixMode(GL_MODELVIEW);
      glLoadIdentity();
      glClearColor(0, 0, 0, 1);
      glClear(GL_COLOR_BUFFER_BIT);
      art.drawShip(p, blink, 112, 96, ink);
      ink.end();
      auto uploads = art.shipUploads;
      auto textureIDs = art.shipTextures;
      std::vector<uint8_t> gpu(320 * 640 * 4);
      glReadPixels(0, 0, 320, 640, GL_RGBA, GL_UNSIGNED_BYTE, gpu.data());
      int frameMax = 0;
      for (int y = 0; y < 640; y++)
        for (int x = 0; x < 256; x++)
          for (int k = 0; k < 3; k++) {
            auto j = (y * 256 + x) * 4;
            int expected = jr(cpu.data[j + k] * cpu.data[j + 3] / 255.);
            int got = gpu[((639 - y) * 320 + x) * 4 + k];
            frameMax = std::max(frameMax, std::abs(got - expected));
            pixels++;
          }
      maxRGB = std::max(maxRGB, frameMax);
      check(frameMax <= 1, "GL ground chunks differ from native CPU");
      art.drawShip(p, blink, -100, 300, ink);
      ink.end();
      check(art.shipUploads == uploads && art.shipTextures == textureIDs,
            "camera movement must reuse ship cache");
      for (auto id : art.shipTextures) {
        glBindTexture(GL_TEXTURE_2D, id);
        int w, h;
        glGetTexLevelParameteriv(GL_TEXTURE_2D, 0, GL_TEXTURE_WIDTH, &w);
        glGetTexLevelParameteriv(GL_TEXTURE_2D, 0, GL_TEXTURE_HEIGHT, &h);
        check(w == 256 && h == 256, "GL1.4 POT ship pages bounded256");
      }
      if (state == 24)
        check(art.shipTextures.size() >= 4, "long cable must use multiple bounded pages");
      frames++;
    }
    auto textures = art.shipTextures;
    art.destroy(ink);
    for (auto id : textures)
      check(!glIsTexture(id), "ground texture cleanup");
    {
      App app;
      app.newGame();
      auto initialTiles = app.world.tiles;
      auto initial = app.surfaceShipX;
      check(initial == ship::berth(app.world, app.art.vegetation().nativeTrees, app.world.spawnX + 6 * TILE),
            "App original berth placement");
      app.art.drawShip(ship::pose(app.world, initial), false, 112, 96, ink);
      ink.end();
      auto oldTextures = app.art.shipTextures;
      auto terrain = app.art.terrainAtlas;
      SaveMeta invalid;
      invalid.identity = app.activeIdentity;
      invalid.inventory = app.inventory;
      invalid.cargoHold = app.cargoHold;
      invalid.surfaceShipX = app.world.width();
      bool rejected = false;
      try {
        app.installPlanet(generation::Planet{}, app.world, app.player, app.bag, invalid);
      } catch (...) {
        rejected = true;
      }
      check(rejected && app.surfaceShipX == initial && app.world.tiles == initialTiles &&
                app.art.terrainAtlas == terrain && app.art.shipTextures == oldTextures,
            "bad ship cannot mutate App world/GL/anchor");
      SaveMeta meta;
      meta.identity = app.activeIdentity;
      meta.inventory = app.inventory;
      meta.cargoHold = app.cargoHold;
      meta.surfaceShipX = .125;
      meta.timestamp = 1234;
      auto raw = serializePrototype(app.world, app.player, app.bag, &meta);
      auto record = parsePrototype(raw);
      app.packUI.show();
      app.restoreRecord(record);
      check(app.surfaceShipX == .125 && !app.packUI.open,
            "v7 load restores exact anchor instead of recomputing berth");
      for (auto id : oldTextures)
        check(!glIsTexture(id), "restore releases previous ship pages");
      auto link = app.cargoContext();
      check(link.foot == ship::foot(app.world, .125) && link.footY == ship::footY(app.world, .125),
            "cargo shares displayed geometry");
      app.newGame();
      check(app.surfaceShipX == initial && app.cargoHold.total() == 0,
            "new game resets ground anchor/cargo");
      app.art.destroy(ink);
    }
    check(glGetError() == GL_NO_ERROR, "GL errors");
    SDL_GL_DeleteContext(ctx);
    SDL_DestroyWindow(win);
    SDL_Quit();
    std::cout << "PASS " << checks << " ship ground SDL/GL1.4 checks " << sizeof(void *) * 8
              << "-bit; " << frames << " frames, " << pixels / 3
              << " native CPU RGB pixels, maxRGB=" << maxRGB
              << "; POT256 pages/cache/cleanup, v7 transaction. No boarding/flight or hardware FPS "
                 "claim.\n";
  } catch (const std::exception &e) {
    std::cerr << "FAIL ship ground GL: " << e.what() << '\n';
    SDL_Quit();
    return 1;
  }
}

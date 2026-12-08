#define main voyager_application_entry
#include "../src/main.cpp"
#undef main
#include "../src/ship_cabin.hpp"
int main() {
  SDL_Window *win = nullptr;
  SDL_GLContext ctx = nullptr;
  try {
    int checks = 0;
    auto check = [&](bool b, const char *s) {
      checks++;
      if (!b)
        throw std::runtime_error(s);
    };
    check(SDL_Init(SDL_INIT_VIDEO) == 0, "SDL");
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 1);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 4);
    win = SDL_CreateWindow("Cabin GL1.4 QA", 0, 0, 320, 270, SDL_WINDOW_OPENGL | SDL_WINDOW_HIDDEN);
    check(win, "window");
    ctx = SDL_GL_CreateContext(win);
    check(ctx, "context");
    glDisable(GL_DITHER);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    Painter ink;
    SceneArt art;
    ship::CabinCompositor cabin;
    World w;
    w.cols = 64;
    w.rows = 80;
    w.surface.assign(64, 720);
    w.tiles.resize(64 * 80);
    for (int y = 45; y < 80; y++)
      for (int x = 0; x < 64; x++)
        w.tiles[y * 64 + x] = y == 79 ? 9 : 1;
    auto ground = ship::pose(w, 512);
    auto begin = [&](int bg) {
      ink.begin(win);
      glViewport(0, 0, 320, 270);
      glMatrixMode(GL_PROJECTION);
      glLoadIdentity();
      glOrtho(0, 320, 270, 0, -1, 1);
      glMatrixMode(GL_MODELVIEW);
      glLoadIdentity();
      glClearColor(bg / 255.f, bg / 255.f, bg / 255.f, 1);
      glClear(GL_COLOR_BUFFER_BIT);
    };
    std::ifstream in("reference/ship-cabin-1.6.7/trace.txt");
    auto gz = gzopen("reference/ship-cabin-1.6.7/movie.gz", "rb");
    check(gz, "original movie");
    std::string line;
    int frames = 0, maxRGB = 0;
    uint64_t channels = 0;
    while (std::getline(in, line)) {
      std::istringstream row(line);
      int index;
      std::string phase;
      ship::CabinPose pose;
      double ramp, dx, dy, scale;
      bool visible;
      eva::Pose ev;
      row >> index >> phase >> pose.time >> pose.hatch >> ramp >> pose.pilot >> pose.inDoor >>
          pose.leaving >> pose.lights >> visible >> dx >> dy >> ev.time >> ev.phase >> ev.walk >>
          ev.air >> ev.fly >> ev.thrust >> ev.crouch >> ev.rise >> ev.direction >> scale;
      check(bool(row), "trace row");
      auto &body = cabin.get(pose);
      std::vector<uint8_t> original(320 * 270 * 4), gpu(original.size());
      check(gzread(gz, original.data(), original.size()) == int(original.size()), "original frame");
      for (int bg : {0, 32, 255}) {
        begin(bg);
        art.drawShip(ground, std::sin(pose.time * 2.75) > .65, 160, 190, ink, &body, ramp,
                     cabin.revision);
        if (visible)
          art.drawEva(ev, 160 + dx, 190 + dy, ink, scale);
        ink.end();
        glReadPixels(0, 0, 320, 270, GL_RGBA, GL_UNSIGNED_BYTE, gpu.data());
        for (int y = 0; y < 270; y++)
          for (int x = 0; x < 320; x++)
            for (int k = 0; k < 3; k++) {
              size_t j = (size_t(y) * 320 + x) * 4;
              int alpha = original[j + 3],
                  expected = jr((original[j + k] * alpha + bg * (255 - alpha)) / 255.);
              maxRGB =
                  std::max(maxRGB, std::abs(expected - int(gpu[((269 - y) * 320 + x) * 4 + k])));
              channels++;
            }
        check(glGetError() == GL_NO_ERROR, "movie GL errors");
        frames++;
      }
    }
    check(gzclose(gz) == Z_OK, "close corpus");
    check(frames == 279, "movie frames");
    check(maxRGB <= 6, "original composite tolerance");
    ship::CabinPose still;
    auto &body = cabin.get(still);
    begin(0);
    art.drawShip(ground, false, 160, 190, ink, &body, 1, cabin.revision);
    ink.end();
    auto uploads = art.shipUploads;
    still.time = .001;
    auto revision = cabin.revision;
    cabin.get(still);
    check(cabin.revision == revision, "no idle CPU rebuild");
    art.drawShip(ground, false, 180, 170, ink, &body, 1, cabin.revision);
    ink.end();
    check(art.shipUploads == uploads, "camera/idle reuse GPU pages");
    ship::CabinCompositor other;
    ship::CabinPose sealed;
    sealed.hatch = 0;
    sealed.pilot = 1;
    auto &closed = other.get(sealed);
    art.drawShip(ground, false, 160, 190, ink, &closed, 0, other.revision);
    ink.end();
    check(art.shipUploads == uploads + 1, "different compositor source invalidates pages");
    for (double scale : {.616, .62, .77, .8, 1.}) {
      eva::Pose pose;
      begin(0);
      art.drawEva(pose, 100, 100, ink, scale);
      ink.end();
      check(glGetError() == GL_NO_ERROR, "variable EVA scale");
    }
    for (double scale : {0., -1., double(INFINITY), double(NAN), 1.1}) {
      bool rejected = false;
      try {
        eva::Pose pose;
        art.drawEva(pose, 100, 100, ink, scale);
      } catch (...) {
        rejected = true;
      }
      check(rejected, "invalid EVA scale rejected");
    }
    auto textures = art.shipTextures;
    auto evaTexture = art.evaTexture;
    art.destroy(ink);
    for (auto id : textures)
      check(!glIsTexture(id), "ship cleanup");
    check(!glIsTexture(evaTexture), "suit cleanup");
    check(!art.shipBodySource, "custom body identity cleared");
    check(glGetError() == GL_NO_ERROR, "GL final errors");
    std::cout << "PASS cabin GL bits=" << sizeof(void *) * 8 << " checks=" << checks
              << " frames=" << frames << " original_RGB_channels=" << channels
              << " maxRGB=" << maxRGB << " GL_ERRORS=0\n";
    SDL_GL_DeleteContext(ctx);
    SDL_DestroyWindow(win);
    SDL_Quit();
    return 0;
  } catch (const std::exception &e) {
    std::cerr << "FAIL cabin GL " << e.what() << "\n";
    if (ctx)
      SDL_GL_DeleteContext(ctx);
    if (win)
      SDL_DestroyWindow(win);
    SDL_Quit();
    return 1;
  }
}

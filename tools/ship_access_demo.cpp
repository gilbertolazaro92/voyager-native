// Isolated native diagnostic; does not load/save a game or enable the normal cabin.
#define main voyager_application_entry
#include "../src/main.cpp"
#undef main
#include "../src/ship_cabin.hpp"
#include <set>
int main(int argc, char **argv) {
  SDL_Window *win = nullptr;
  SDL_GLContext ctx = nullptr;
  try {
    int limit = 0;
    bool automatic = false, selfTest = false;
    std::string capture;
    for (int i = 1; i < argc; i++) {
      std::string a = argv[i];
      if (a == "--auto")
        automatic = true;
      else if (a == "--self-test") {
        selfTest = true;
        automatic = true;
        limit = 1200;
      } else if (a == "--frames" && i + 1 < argc)
        limit = std::stoi(argv[++i]);
      else if (a == "--capture" && i + 1 < argc)
        capture = argv[++i];
      else
        throw std::runtime_error("Use --auto --self-test --frames N --capture file.bmp");
    }
    if (SDL_Init(SDL_INIT_VIDEO))
      throw std::runtime_error(SDL_GetError());
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 1);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 4);
    win = SDL_CreateWindow("Voyager - ensayo aislado de acceso / sin persistencia",
                           SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, 960, 540,
                           SDL_WINDOW_OPENGL);
    if (!win)
      throw std::runtime_error(SDL_GetError());
    ctx = SDL_GL_CreateContext(win);
    if (!ctx)
      throw std::runtime_error(SDL_GetError());
    SDL_GL_SetSwapInterval(0);
    char *base = SDL_GetBasePath();
    if (!base)
      throw std::runtime_error(SDL_GetError());
    auto assets = std::filesystem::path(base) / "../assets";
    SDL_free(base);
    Painter ink;
    ink.init(assets);
    SceneArt art;
    ship::CabinCompositor cabin;
    World w;
    w.cols = 64;
    w.rows = 80;
    w.seed = 12345;
    w.surface.assign(w.cols, 720);
    w.tiles.resize(w.cols * w.rows);
    for (int y = 45; y < w.rows; y++)
      for (int x = 0; x < w.cols; x++)
        w.tiles[y * w.cols + x] = y == w.rows - 1 ? 9 : 1;
    ship::Access s;
    ship::Passenger p;
    auto reset = [&]() {
      s = ship::Access{};
      s.x = 512;
      s.y = ship::floor(w, s.x);
      p = ship::Passenger{};
      p.putOnSurface(w, ship::foot(w, s.x) - 25);
    };
    reset();
    bool done = false, first = true;
    int frame = 0, cycles = 0, glChecks = 0, maxRGB = 0;
    std::set<std::string> phases;
    std::string old;
    while (!done) {
      auto tick = SDL_GetTicks();
      SDL_Event e;
      while (SDL_PollEvent(&e)) {
        if (e.type == SDL_QUIT)
          done = true;
        if (e.type == SDL_KEYDOWN && !e.key.repeat) {
          if (e.key.keysym.sym == SDLK_ESCAPE)
            done = true;
          else if (e.key.keysym.sym == SDLK_c)
            s.context(w, p);
          else if (e.key.keysym.sym == SDLK_r)
            reset();
        }
      }
      if (automatic) {
        if (first) {
          s.board(w, p);
          first = false;
        } else if (s.seated() && s.elapsed > .6)
          s.exit();
        else if (s.free() && phases.count("disembark")) {
          cycles++;
          reset();
          s.board(w, p);
        }
      }
      s.step(w, p, 1. / 60);
      phases.insert(s.phase);
      if (old != s.phase) {
        std::cout << "PHASE " << s.phase << " frame=" << frame << "\n";
        old = s.phase;
      }
      auto pose = ship::pose(w, s.x);
      auto interior = ship::accessCabinPose(s);
      const auto &body = cabin.get(interior);
      eva::Pose ev;
      ev.time = p.t;
      ev.phase = p.phase;
      ev.walk = p.walk;
      ev.air = p.air;
      ev.fly = p.fly;
      ev.thrust = p.power;
      ev.crouch = p.crouch;
      ev.direction = p.facing;
      ev.rise = clamp(-p.vy / (76 * .8 * 1.6), -1., 1.);
      auto drawAccess = [&](double x, double y) {
        art.drawShip(pose, std::sin(s.clock * 2.75) > .65, x, y, ink, &body, s.ramp,
                     cabin.revision);
        if (s.visibleEVA())
          art.drawEva(ev, x + wrapDelta(s.x, p.x, w.width()), y + p.y - s.y, ink, .8 * p.evaScale);
        ink.end();
      };
      ink.begin(win);
      ink.rect(0, 0, W, H, {.045f, .065f, .09f, 1});
      ink.text("ENSAYO AISLADO - NO MODIFICA PARTIDAS", 12, 10, AMBER);
      ink.text("C ACCION/CANCELAR - R REINICIAR - ESC SALIR", 12, 24);
      ink.text("FASE: " + s.phase, 12, 42);
      ink.text("ACCESO VISUAL; GUARDADO Y CABINA PENDIENTES", 12, 248, AMBER);
      for (int x = 0; x < W; x += 16) {
        ink.rect(x, 181, 16, 5, {.35f, .33f, .29f, 1});
        ink.rect(x, 186, 16, 48, {.18f, .20f, .22f, 1});
      }
      drawAccess(240, 180);
      if (!capture.empty() && limit > 0 && frame == limit - 1)
        ink.capture(win, capture);
      if (selfTest && frame % 40 == 0) {
        // Full native ship + external suit transport check; original comparison is a CPU corpus.
        ink.end();
        glClearColor(0, 0, 0, 1);
        glClear(GL_COLOR_BUFFER_BIT);
        glViewport(0, 0, 320, 270);
        glMatrixMode(GL_PROJECTION);
        glLoadIdentity();
        glOrtho(0, 320, 270, 0, -1, 1);
        glMatrixMode(GL_MODELVIEW);
        glLoadIdentity();
        drawAccess(160, 190);
        startup::Canvas cpu(320, 270);
        cpu.r = ship::render(pose, std::sin(s.clock * 2.75) > .65, 320, 270, 160, 190, .8, true,
                             &body, s.ramp);
        if (s.visibleEVA()) {
          auto image = eva::scaled(ev, .8 * p.evaScale);
          double scale = .8 * p.evaScale;
          ship::cabinBlit(cpu, image, jr(160 + wrapDelta(s.x, p.x, w.width()) - 42 * scale),
                          jr(190 + p.y - s.y - 73 * scale));
        }
        std::vector<uint8_t> gpu(320 * 270 * 4);
        glReadPixels(0, 0, 320, 270, GL_RGBA, GL_UNSIGNED_BYTE, gpu.data());
        for (int y = 0; y < 270; y++)
          for (int x = 0; x < 320; x++)
            for (int k = 0; k < 3; k++) {
              size_t j = (size_t(y) * 320 + x) * 4;
              int expected = jr(cpu.r.data[j + k] * cpu.r.data[j + 3] / 255.);
              maxRGB =
                  std::max(maxRGB, std::abs(int(gpu[((269 - y) * 320 + x) * 4 + k]) - expected));
            }
        glChecks++;
      }
      if (glGetError() != GL_NO_ERROR)
        throw std::runtime_error("GL diagnostic error");
      SDL_GL_SwapWindow(win);
      frame++;
      if (limit > 0 && frame >= limit)
        done = true;
      if (!limit) {
        auto spent = SDL_GetTicks() - tick;
        if (spent < 16)
          SDL_Delay(16 - spent);
      }
    }
    ink.end();
    auto textures = art.shipTextures;
    auto evaTexture = art.evaTexture;
    art.destroy(ink);
    for (auto id : textures)
      if (glIsTexture(id))
        throw std::runtime_error("ship texture cleanup");
    if (evaTexture && glIsTexture(evaTexture))
      throw std::runtime_error("EVA texture cleanup");
    glDeleteTextures(1, &ink.tex);
    if (selfTest && (phases.size() != 7 || cycles < 1 || glChecks != 30 || maxRGB > 2))
      throw std::runtime_error("incomplete access/GL diagnostic");
    std::cout << "ACCESS_DEMO PASS bits=" << sizeof(void *) * 8 << " frames=" << frame
              << " phases=" << phases.size() << " cycles=" << cycles << " glFrames=" << glChecks
              << " glMaxRGB=" << maxRGB << " cabin_builds=" << cabin.revision
              << " GL_ERRORS=0 no_game_saves=1\n";
    SDL_GL_DeleteContext(ctx);
    SDL_DestroyWindow(win);
    SDL_Quit();
    return 0;
  } catch (const std::exception &e) {
    std::cerr << "ACCESS_DEMO FAIL " << e.what() << "\n";
    if (ctx)
      SDL_GL_DeleteContext(ctx);
    if (win)
      SDL_DestroyWindow(win);
    SDL_Quit();
    return 1;
  }
}

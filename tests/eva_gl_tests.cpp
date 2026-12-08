#define main voyager_application_entry
#include "../src/main.cpp"
#undef main
#include <zlib.h>
int main() {
  SDL_Window *window = nullptr;
  SDL_GLContext ctx = nullptr;
  try {
    if (SDL_Init(SDL_INIT_VIDEO) != 0)
      throw std::runtime_error(SDL_GetError());
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 1);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 4);
    window =
        SDL_CreateWindow("Native EVA GL QA", 0, 0, 480, 270, SDL_WINDOW_OPENGL | SDL_WINDOW_HIDDEN);
    if (!window)
      throw std::runtime_error(SDL_GetError());
    ctx = SDL_GL_CreateContext(window);
    if (!ctx)
      throw std::runtime_error(SDL_GetError());
    glDisable(GL_DITHER);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    std::vector<uint8_t> oracle(320 * (88 * 100 + 70 * 80) * 4);
    auto f = gzopen("reference/eva-1.6.7/rgba.gz", "rb");
    if (!f)
      throw std::runtime_error("oracle");
    int n = gzread(f, oracle.data(), oracle.size());
    gzclose(f);
    if (n != int(oracle.size()))
      throw std::runtime_error("oracle length");
    std::ifstream poses("reference/eva-1.6.7/art.txt");
    eva::Pose p;
    double gx, gy, lx, ly;
    int frames = 0, checks = 0;
    Painter ink;
    SceneArt art;
    auto check = [&](bool ok, const char *msg) {
      ++checks;
      if (!ok)
        throw std::runtime_error(msg);
    };
    while (poses >> p.time >> p.phase >> p.walk >> p.air >> p.fly >> p.thrust >> p.crouch >>
           p.rise >> p.direction >> p.lamp >> p.tool >> gx >> gy >> lx >> ly) {
      ink.begin(window);
      glClearColor(0, 0, 0, 0);
      glClear(GL_COLOR_BUFFER_BIT);
      art.drawEva(p, 34, 58, ink);
      ink.end();
      std::vector<uint8_t> gpu(70 * 80 * 4);
      glReadPixels(0, 270 - 80, 70, 80, GL_RGBA, GL_UNSIGNED_BYTE, gpu.data());
      size_t offset = size_t(frames) * (88 * 100 + 70 * 80) * 4 + 88 * 100 * 4;
      bool exact = true;
      for (int y = 0; y < 80; y++)
        for (int x = 0; x < 70; x++)
          for (int c = 0; c < 3; c++)
            if (gpu[((79 - y) * 70 + x) * 4 + c] != oracle[offset + (y * 70 + x) * 4 + c])
              exact = false;
      check(exact, "GL miniature RGB differs from original Canvas");
      auto uploads = art.evaUploads;
      art.drawEva(p, 150, 120, ink);
      ink.end();
      check(art.evaUploads == uploads, "same pose reuploaded");
      ++frames;
    }
    check(frames == 320, "pose count");
    check(art.evaUploads == 320, "one bounded texture, exact pose key");
    GLuint texture = art.evaTexture;
    art.destroy(ink);
    check(!glIsTexture(texture) && !art.evaTexture && !art.haveEva, "EVA cleanup");
    check(glGetError() == GL_NO_ERROR, "GL errors");
    SDL_GL_DeleteContext(ctx);
    SDL_DestroyWindow(window);
    SDL_Quit();
    std::cout << "PASS " << checks << " real EVA SDL/GL1.4 checks; " << sizeof(void *) * 8
              << "-bit; 320 original miniature RGB frames exact (1792000 pixels), unchanged-pose "
                 "upload reuse and texture cleanup. Not hardware FPS or complete EVA gameplay.\n";
  } catch (const std::exception &e) {
    std::cerr << "FAIL EVA GL: " << e.what() << '\n';
    if (ctx)
      SDL_GL_DeleteContext(ctx);
    if (window)
      SDL_DestroyWindow(window);
    SDL_Quit();
    return 1;
  }
}

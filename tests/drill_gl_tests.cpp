#define main voyager_application_entry
#include "../src/main.cpp"
#undef main
#include <zlib.h>
int main() {
  try {
    if (SDL_Init(SDL_INIT_VIDEO))
      throw std::runtime_error(SDL_GetError());
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 1);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 4);
    auto window = SDL_CreateWindow("Native drill GL QA", 0, 0, 480, 270,
                                   SDL_WINDOW_OPENGL | SDL_WINDOW_HIDDEN);
    if (!window)
      throw std::runtime_error(SDL_GetError());
    auto ctx = SDL_GL_CreateContext(window);
    if (!ctx)
      throw std::runtime_error(SDL_GetError());
    glDisable(GL_DITHER);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    auto f = gzopen("reference/drill-1.6.7/gl.gz", "rb");
    if (!f)
      throw std::runtime_error("oracle missing");
    std::vector<uint8_t> oracle(144 * 128 * 128 * 4);
    int len = gzread(f, oracle.data(), oracle.size());
    gzclose(f);
    if (len != int(oracle.size()))
      throw std::runtime_error("oracle length");
    std::ifstream poses("reference/drill-1.6.7/gl.txt");
    Painter ink;
    SceneArt art;
    int near, tx, ty, n = 0, checks = 0;
    double g, time, progress;
    eva::Pose p;
    auto check = [&](bool ok, const std::string &s) {
      ++checks;
      if (!ok)
        throw std::runtime_error(s);
    };
    while (poses >> g >> time >> p.direction >> near >> progress >> tx >> ty) {
      p.walk = .37;
      p.air = .11;
      p.fly = .19;
      p.thrust = .3;
      p.crouch = .27;
      p.rise = -.4;
      p.time = time;
      p.phase = .7;
      p.tool = g;
      ink.begin(window);
      glClearColor(0, 0, 0, 0);
      glClear(GL_COLOR_BUFFER_BIT);
      art.drawTool(p, 64.25, 100.625, time, ink);
      art.drawQuarry(near, progress, tx, ty, 8, 8, ink);
      ink.end();
      std::vector<uint8_t> gpu(128 * 128 * 4);
      glReadPixels(0, 270 - 128, 128, 128, GL_RGBA, GL_UNSIGNED_BYTE, gpu.data());
      int diff = 0;
      for (int y = 0; y < 128; ++y)
        for (int x = 0; x < 128; ++x)
          for (int c = 0; c < 3; ++c)
            if (gpu[((127 - y) * 128 + x) * 4 + c] != oracle[(n * 128 * 128 + y * 128 + x) * 4 + c])
              ++diff;
      check(!diff, "GL drill/quarry differs frame " + std::to_string(n) + " bytes " +
                       std::to_string(diff));
      auto count = art.toolUploads;
      art.drawTool(p, 64.25, 100.625, time, ink);
      ink.end();
      check(count == art.toolUploads, "same tool reuploaded");
      n++;
    }
    check(n == 144, "frame count");
    GLuint tool = art.toolTexture, mark = art.quarryTexture;
    art.destroy(ink);
    check(!glIsTexture(tool) && !glIsTexture(mark) && !art.toolTexture && !art.quarryTexture,
          "cleanup");
    // Recreate after destruction and draw the live tile-contact beam on both orientations.
    ink.begin(window);
    art.drawTool(p, 200, 120, time, ink);
    SceneArt::drawDrillBeam({200, 90}, {240, 120}, .123, ink);
    ink.end();
    check(art.toolTexture != 0, "recreate");
    art.destroy(ink);
    check(glGetError() == GL_NO_ERROR, "GL errors");
    SDL_GL_DeleteContext(ctx);
    SDL_DestroyWindow(window);
    SDL_Quit();
    std::cout << "PASS " << checks << " drill SDL/GL1.4 checks " << sizeof(void *) * 8
              << "-bit; 144 RGB frames exact (2359296 pixels), both directions, grip placement, "
                 "quarry stages, cache/cleanup/recreation. Beam smoke only; no FPS claim.\n";
  } catch (const std::exception &e) {
    std::cerr << "FAIL drill GL: " << e.what() << '\n';
    SDL_Quit();
    return 1;
  }
}

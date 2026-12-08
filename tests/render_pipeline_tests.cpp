#define main voyager_application_entry
#include "../src/main.cpp"
#undef main
#include <iomanip>
int main() {
  SDL_Window *win = nullptr;
  SDL_GLContext ctx = nullptr;
  try {
    int checks = 0;
    auto check = [&](bool b, const std::string &s) {
      checks++;
      if (!b)
        throw std::runtime_error(s);
    };
    check(SDL_Init(SDL_INIT_VIDEO) == 0, "SDL");
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 1);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 4);
    win = SDL_CreateWindow("Internal and panorama QA", 0, 0, 960, 540,
                           SDL_WINDOW_OPENGL | SDL_WINDOW_HIDDEN);
    check(win, "window");
    ctx = SDL_GL_CreateContext(win);
    check(ctx, "GL");
    glDisable(GL_DITHER);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    Painter ink;
    generation::Planet planet;
    World w = planet.world;
    SceneArt art;
    art.init(w, planet, ink);
    auto begin = [&](int width, int height, int bg) {
      ink.begin(win);
      glViewport(0, 0, width, height);
      glMatrixMode(GL_PROJECTION);
      glLoadIdentity();
      glOrtho(0, width, height, 0, -1, 1);
      glMatrixMode(GL_MODELVIEW);
      glLoadIdentity();
      glClearColor(bg / 255.f, bg / 255.f, bg / 255.f, 1);
      glClear(GL_COLOR_BUFFER_BIT);
    };
    auto read = [&](int width, int height) {
      ink.end();
      std::vector<uint8_t> out(size_t(width) * height * 4);
      glReadPixels(0, 0, width, height, GL_RGBA, GL_UNSIGNED_BYTE, out.data());
      return out;
    };
    auto oldPixels = [&](double camera, BiomeMix mix, int layers) {
      int y = jr(clamp(art.horizon, -30., art.vh + 16.) - 108);
      auto a = art.familyPixels(ink, landscape::familyOfArt(mix.a, false, art.planetType), camera,
                                y, layers),
           b = art.familyPixels(ink, landscape::familyOfArt(mix.b, false, art.planetType), camera,
                                y, layers);
      for (size_t i = 0; i < a.data.size(); i += 4) {
        double aa = a.data[i + 3] * (1 - mix.t), ab = b.data[i + 3] * mix.t, total = aa + ab;
        for (int c = 0; c < 3; c++)
          a.data[i + c] =
              total ? uint8_t(jr((a.data[i + c] * aa + b.data[i + c] * ab) / total)) : 0;
        a.data[i + 3] = uint8_t(jr(total));
      }
      return a;
    };
    int frames = 0, maxError = 0;
    uint64_t channels = 0;
    for (int width : {480, 640})
      for (int layers : {1, 2, 3})
        for (int sample = 0; sample < 18; sample++) {
          art.vw = width;
          art.vh = width == 480 ? 270 : 360;
          art.horizon = sample % 3 == 0 ? -12 : sample % 3 == 1 ? 132 : 348;
          BiomeMix mix{sample % 10, (sample * 3 + 1) % 10, (sample % 7 + 1) / 8.};
          double camera = sample % 2 ? w.width() - sample * 9.375 : -sample * 33.25;
          int bg = (sample % 3) * 97;
          begin(art.vw, art.vh, bg);
          auto ref = oldPixels(camera, mix, layers);
          art.panorama(ink, camera, mix, layers);
          auto gpu = read(art.vw, art.vh);
          for (int y = 0; y < art.vh; y++)
            for (int x = 0; x < art.vw; x++) {
              size_t i = (size_t(y) * art.vw + x) * 4,
                     j = (size_t(art.vh - 1 - y) * art.vw + x) * 4;
              int alpha = ref.data[i + 3];
              for (int c = 0; c < 3; c++) {
                int expected = jr((ref.data[i + c] * alpha + bg * (255 - alpha)) / 255.);
                maxError = std::max(maxError, std::abs(expected - gpu[j + c]));
                channels++;
              }
            }
          check(glGetError() == GL_NO_ERROR, "transition GL state");
          frames++;
        }
    check(maxError <= 2, "premultiplied transition maxRGB=" + std::to_string(maxError));
    art.vw = 480;
    art.vh = 270;
    art.horizon = 130;
    BiomeMix mix{BIO_PRAIRIE, BIO_DESERT, .3};
    begin(480, 270, 0);
    art.panorama(ink, 123.25, mix, 3);
    ink.end();
    auto uploads = art.panoramaUploads;
    for (int i = 0; i < 50; i++) {
      mix.t = .1 + i * .015;
      art.horizon = 110 + i;
      begin(480, 270, 0);
      art.panorama(ink, 123.25, mix, 3);
      ink.end();
    }
    check(art.panoramaUploads == uploads,
          "weight/horizon changes must not rebuild or upload panoramas");
    auto bands = art.horizonPictures.size();
    std::map<int, GLuint> ids;
    for (auto &kv : art.horizonPictures)
      ids[kv.first] = kv.second.id;
    for (int i = 0; i < 100 && i < int(planet.plants.size()); i++)
      art.picture(-1000 - i, ink);
    for (int i = 0; i < 80 && i < int(planet.trees.size()); i++)
      art.picture(-1000000 - i * 2, ink);
    for (auto &kv : ids)
      check(art.horizonPictures.at(kv.first).id == kv.second, "foliage evicted a pinned horizon");
    check(art.horizonPictures.size() == bands && bands <= 27 && art.pictures.size() <= 48,
          "separate bounded caches");
    // Compare the former per-pixel path vs the new GL path, with warm images and moving camera.
    GLuint legacy = 0;
    SceneArt::setupTexture(legacy, 1024, 512);
    ink.boundTexture = 0;
    mix = {BIO_PRAIRIE, BIO_DESERT, .5};
    art.horizon = 130;
    auto bench = [&](bool old) {
      glFinish();
      auto start = std::chrono::steady_clock::now();
      for (int i = 0; i < 180; i++) {
        double camera = 300 + i * .73;
        begin(480, 270, 32);
        if (old) {
          auto cpu = oldPixels(camera, mix, 3);
          ink.end();
          ink.selectTexture(legacy);
          glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, 480, 270, GL_RGBA, GL_UNSIGNED_BYTE,
                          cpu.data.data());
          ink.textureQuad(legacy, 1024, 512, 0, 0, 480, 270, 0, 0, 480, 270);
        } else
          art.panorama(ink, camera, mix, 3);
        ink.end();
      }
      glFinish();
      return std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - start)
                 .count() /
             180;
    };
    bench(false);
    double oldMs = bench(true), newMs = bench(false);
    std::cout << std::fixed << std::setprecision(3)
              << "PANORAMA warm moving camera legacy_ms=" << oldMs << " new_ms=" << newMs
              << " ratio=" << oldMs / newMs << " renderer=" << glGetString(GL_RENDERER)
              << " (not EM250 FPS)\n";
    glDeleteTextures(1, &legacy);
    ink.boundTexture = 0;
    // Every selectable resolution has a real viewport and POT copy texture; no window resize.
    for (auto res : internalResolutions) {
      ink.requestedWidth = res.w;
      ink.requestedHeight = res.h;
      ink.begin(win);
      GLint viewport[4];
      glGetIntegerv(GL_VIEWPORT, viewport);
      check(viewport[2] == res.w && viewport[3] == res.h, "actual internal raster viewport");
      ink.rect(0, 0, 480, 135, {1, 0, 0, 1});
      ink.rect(0, 135, 480, 135, {0, 0, 1, 1});
      ink.present(win);
      auto data = read(960, 540);
      auto at = [&](int x, int y, int c) { return data[(size_t(539 - y) * 960 + x) * 4 + c]; };
      check(at(480, 80, 0) == 255 && at(480, 80, 2) == 0 && at(480, 460, 2) == 255 &&
                at(480, 460, 0) == 0,
            "copy orientation and nearest upscale");
      int ww, hh;
      SDL_GetWindowSize(win, &ww, &hh);
      check(ww == 960 && hh == 540, "internal resolution must not resize window");
      check(glGetError() == GL_NO_ERROR, "internal raster GL");
    }
    // Smaller drawable caps the target, rather than copying undefined pixels outside the
    // backbuffer.
    SDL_SetWindowSize(win, 320, 180);
    SDL_PumpEvents();
    ink.requestedWidth = 960;
    ink.requestedHeight = 540;
    ink.begin(win);
    check(ink.internalWidth == 320 && ink.internalHeight == 180, "drawable-size cap");
    ink.present(win);
    check(glGetError() == GL_NO_ERROR, "small drawable GL");
    auto frameTexture = ink.frameTexture;
    ink.destroyFrame();
    check(!glIsTexture(frameTexture), "frame texture cleanup");
    std::vector<GLuint> textures;
    for (auto &kv : art.horizonPictures)
      textures.push_back(kv.second.id);
    for (auto &f : art.panoramaFrames)
      textures.push_back(f.texture);
    art.destroy(ink);
    for (auto id : textures)
      check(!glIsTexture(id), "horizon/transition cleanup");
    std::cout << "PASS render pipeline bits=" << sizeof(void *) * 8 << " checks=" << checks
              << " transition_frames=" << frames << " channels=" << channels
              << " maxRGB=" << maxError << " GL_ERRORS=0\n";
    SDL_GL_DeleteContext(ctx);
    SDL_DestroyWindow(win);
    SDL_Quit();
    return 0;
  } catch (const std::exception &e) {
    std::cerr << "FAIL render pipeline: " << e.what() << "\n";
    if (ctx)
      SDL_GL_DeleteContext(ctx);
    if (win)
      SDL_DestroyWindow(win);
    SDL_Quit();
    return 1;
  }
}

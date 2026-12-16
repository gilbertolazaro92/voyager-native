#pragma once
#include "native_background.hpp"
#include "classic_render_context.hpp"
#include "atmosphere.hpp"
#include "eva_art.hpp"
#include "lava_art.hpp"
#include "scorch_art.hpp"
#include "ship_art.hpp"
#include "tool_art.hpp"
#include "tree_art.hpp"
#include "water.hpp"
#include "surface_state.hpp"
#include "ambient_window.hpp"
#include "classic_panorama_key.hpp"
#include "classic_panorama_circular.hpp"
#include <chrono>
// Included after Painter: legacy-GL presentation of original 1.6.7 scene assets.
struct SceneArt {
  int vw = 480, vh = 270;
  ClassicSkyRows skyRows213;ClassicFloraView floraView213;
  Strata strata;
  atmosphere::Field atmosphere;
  std::shared_ptr<surface::Vegetation> vegetation_=std::make_shared<surface::Vegetation>();
  surface::Vegetation&vegetation(){if(!vegetation_)vegetation_=std::make_shared<surface::Vegetation>();return *vegetation_;}
  const surface::Vegetation&vegetation()const{if(!vegetation_)throw std::runtime_error("Unbound scene vegetation");return *vegetation_;}
  void bindVegetation(const std::shared_ptr<surface::Vegetation>&v){if(!v)throw std::runtime_error("Missing scene vegetation");vegetation_=v;}
  std::string planetType;
  struct Texture {
    GLuint id = 0;
    int w = 0, h = 0;
    Raster cpu;
    uint64_t age = 0;
    RGB bottom{};
    int cycles = 0;
    int ax = 0, ay = 0;
  };
  std::map<int, Texture> pictures, horizonPictures;
  uint64_t age = 0;
  GLuint lavaTexture = 0, lavaGlow = 0;
  GLuint terrainAtlas = 0, blendTexture = 0, evaTexture = 0;
  //220 Fase1/§4.1: clave ambiental local acotada; la existencia del puntero ya no
  // invalida. Misma aritmética que wetTint; sin estado extra; destroy() fuerza re-subida.
  struct EvaSignature {
    std::array<double, 14> pose{};
    double scale = 0, localX = 0, localY = 0;
    uint64_t window = 0;
    std::array<double, 14> marks{};
    uint8_t withMarks = 0;
    bool operator==(const EvaSignature &o) const {
      return pose == o.pose && scale == o.scale && localX == o.localX && localY == o.localY &&
             window == o.window && marks == o.marks && withMarks == o.withMarks;
    }
  };
  struct ToolSignature {
    int degrees = 0, phase = 0, direction = 1, left = 0, top = 0;
    uint64_t window = 0;
    bool operator==(const ToolSignature &o) const {
      return degrees == o.degrees && phase == o.phase && direction == o.direction &&
             left == o.left && top == o.top && window == o.window;
    }
  };
  EvaSignature evaSignature_{};
  ToolSignature toolSignature_{};
  uint64_t evaHits = 0, evaBuilds = 0, toolHits = 0, toolBuilds = 0;
  bool haveEva = false;
  static void wetTint(Raster &r, const water::Flow *f, double left, double top, double cx,
                      double cy, int dir = 1, const water::Flow *hot = nullptr) {
    if (!f && !hot)
      return;
    for (int y = 0; y < r.h; ++y)
      for (int x = 0; x < r.w; ++x) {
        auto *p = &r.data[(y * r.w + x) * 4];
        if (!p[3])
          continue;
        double sx = dir == 1 ? left + x + .5 : left - x - .5, sy = top + y + .5;
        int col = int(std::floor((sx - jr(-cx)) / 16)), row = int(std::floor((sy - jr(-cy)) / 16));
        if (row < 0 || row >= (f ? f->h : hot->h))
          continue;
        int cols = f ? f->w : hot->w;
        int key = row * cols + wrapi(col, cols);
        int n = f ? (f->frost.locked.count(key) ? 0 : f->at(key)) : 0;
        int burn = hot ? hot->at(key) : 0;
        int bot = jr((row + 1) * 16 - cy);
        if (n && sy >= bot - n && sy < bot) {
          const int rgb[3] = {37, 124, 207};
          for (int k = 0; k < 3; ++k)
            p[k] = uint8_t((int(p[k]) + rgb[k] + 1) / 2);
        }
        if (burn && sy >= bot - burn && sy < bot) {
          const int rgb[3] = {234, 92, 24};
          for (int k = 0; k < 3; ++k)
            p[k] = uint8_t(std::floor(p[k] * .42 + rgb[k] * .58 + .5));
        }
      }
  }
  uint64_t evaUploads = 0;
  void drawEva(const eva::Pose &pose, double x, double y, Painter &ink, double scale = .8,
               const water::Flow *wet = nullptr, double cx = 0, double cy = 0,
               const water::Flow *hot = nullptr, const scorch::Marks *marks = nullptr,
               const scorch::View *view = nullptr) {
    if (!std::isfinite(scale) || scale <= 0 || scale > 1)
      throw std::runtime_error("Invalid dry EVA draw scale");
    int ew = std::max(1, jr(88 * scale)), eh = std::max(1, jr(100 * scale));
    std::array<double, 14> key{{pose.time, pose.phase, pose.walk, pose.air, pose.fly, pose.thrust,
                                pose.crouch, pose.rise, double(pose.direction), double(pose.lamp),
                                pose.tool, scale, double(pose.swim), pose.stroke}};
    if (!evaTexture) {
      ink.end();
      setupTexture(evaTexture, 128, 128);
      ink.boundTexture = 0;
    }
    EvaSignature sig;
    sig.pose = key;
    sig.scale = scale;
    sig.withMarks = marks ? 1 : 0;
    if (marks) {
      sig.marks = marks->p;
      sig.localX = x - jr(x - 42 * scale);
      sig.localY = y - jr(y - 73 * scale);
    }
    if (wet || hot)
      sig.window = vy::ambientWindow(jr(x - 42 * scale), jr(y - 73 * scale), std::max(1, jr(88 * scale)),
                                     std::max(1, jr(100 * scale)), cx, cy, 1, wet, hot);
    if (haveEva && sig == evaSignature_) {
      ++evaHits;
    } else {
      auto frame = eva::scaled(pose, scale);
      wetTint(frame, wet, jr(x - 42 * scale), jr(y - 73 * scale), cx, cy, 1, hot);
      if (marks)
        scorch::paint(frame, pose, *marks, x - jr(x - 42 * scale), y - jr(y - 73 * scale), scale);
      ink.end();
      glBindTexture(GL_TEXTURE_2D, evaTexture);
      glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, frame.w, frame.h, GL_RGBA, GL_UNSIGNED_BYTE,
                      frame.data.data());
      ink.boundTexture = 0;
      evaSignature_ = sig;
      haveEva = true;
      ++evaUploads;
      ++evaBuilds;
    }
    ink.textureQuad(evaTexture, 128, 128, 0, 0, ew, eh, jr(x - 42 * scale), jr(y - 73 * scale), ew,
                    eh);
    if (marks && view && view->in && !view->aboard) {
      auto rig = eva::plates(pose, scale);
      scorch::flames(*view, pose, rig, x, y, scale,
                     [&](int x, int y, int w, int h, const char *c, double alpha) {
                       ink.rect(x, y, w, h, SceneArt::color(startup::rgb(c), alpha));
                     });
    }
  }
  std::vector<GLuint> shipTextures;
  std::vector<double> shipKey;
  int shipHeight = 0;
  uint64_t shipUploads = 0;
  const Raster *shipBodySource = nullptr;
  void drawShip(const ship::GroundPose &p, bool blink, double x, double y, Painter &ink,
                const Raster *bodyFrame = nullptr, double rampPosition = 1, uint64_t revision = 0) {
    std::vector<double> key{p.legL,       p.legR,          p.anchorL,
                            p.anchorR,    double(blink),   double(bodyFrame != nullptr),
                            rampPosition, double(revision)};
    for (auto &a : p.deck) {
      key.push_back(a[0]);
      key.push_back(a[1]);
    }
    if (shipTextures.empty() || key != shipKey || shipBodySource != bodyFrame) {
      double bottom = std::max(p.legL + p.anchorL, p.legR + p.anchorR);
      for (auto &a : p.deck)
        bottom = std::max(bottom, a[1]);
      int height = std::max(160, int(std::ceil(112 + bottom * MODEL_SCALE)));
      if (height > 16384)
        throw std::runtime_error("Alondra ground extent too large");
      auto image =
          ship::render(p, blink, 256, height, 112, 96, MODEL_SCALE, true, bodyFrame, rampPosition);
      ink.end();
      int chunks = (height + 255) / 256;
      if (int(shipTextures.size()) != chunks) {
        std::vector<GLuint> next(chunks);
        for (auto &id : next)
          setupTexture(id, 256, 256);
        if (glGetError() != GL_NO_ERROR) {
          for (auto id : next)
            if (id)
              glDeleteTextures(1, &id);
          throw std::runtime_error("Cannot initialize Alondra GL pages");
        }
        for (auto id : shipTextures)
          glDeleteTextures(1, &id);
        shipTextures.swap(next);
      }
      for (int i = 0; i < chunks; i++) {
        Raster page(256, 256);
        int rows = std::min(256, height - i * 256);
        std::copy_n(image.data.data() + size_t(i) * 256 * 256 * 4, size_t(rows) * 256 * 4,
                    page.data.data());
        glBindTexture(GL_TEXTURE_2D, shipTextures[i]);
        glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, 256, 256, GL_RGBA, GL_UNSIGNED_BYTE,
                        page.data.data());
      }
      ink.boundTexture = 0;
      shipKey = std::move(key);
      shipBodySource = bodyFrame;
      shipHeight = height;
      shipUploads++;
    }
    for (size_t i = 0; i < shipTextures.size(); i++) {
      int rows = std::min(256, shipHeight - int(i) * 256);
      ink.textureQuad(shipTextures[i], 256, 256, 0, 0, 256, rows, jr(x) - 112,
                      jr(y) - 96 + int(i) * 256, 256, rows);
    }
  }
  GLuint toolTexture = 0;
  int toolDegrees = 1000, toolPhase = -1;
  uint64_t toolUploads = 0;
  void drawTool(const eva::Pose &pose, double x, double y, double time, Painter &ink,
                const water::Flow *wet = nullptr, double cx = 0, double cy = 0,
                const water::Flow *hot = nullptr, const tool::Frame *weapon = nullptr) {
    const auto &frame = weapon ? *weapon : tool::get(pose.tool, time);
    if (!toolTexture) {
      ink.end();
      setupTexture(toolTexture, 64, 64);
      ink.boundTexture = 0;
    }
    auto grip = eva::grip(pose, x, y);
    double gx = jr(grip[0]), gy = jr(grip[1]);
    int f = pose.direction;
    ToolSignature tsig;
    tsig.degrees = frame.degrees;
    tsig.phase = frame.phase;
    tsig.direction = f;
    tsig.left = gx - f * 24;
    tsig.top = gy - 26;
    if (wet || hot)
      tsig.window = vy::ambientWindow(tsig.left, tsig.top, 54, 52, cx, cy, f, wet, hot);
    if (toolDegrees == frame.degrees && toolPhase == frame.phase && toolSignature_ == tsig) {
      ++toolHits;
    } else {
      Raster image = frame.image;
      wetTint(image, wet, gx - f * 24, gy - 26, cx, cy, f, hot);
      ink.end();
      glBindTexture(GL_TEXTURE_2D, toolTexture);
      glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, 54, 52, GL_RGBA, GL_UNSIGNED_BYTE, image.data.data());
      ink.boundTexture = 0;
      toolDegrees = frame.degrees;
      toolPhase = frame.phase;
      toolSignature_ = tsig;
      ++toolUploads;
      ++toolBuilds;
    }
    // The grip uses the unrounded Player.render origin, then tool.js rounds the hand.

    ink.textureQuad(toolTexture, 64, 64, 0, 0, 54, 52, gx - f * 24, gy - 26, f * 54, 52);
  }
  GLuint quarryTexture = 0;
  std::array<int, 3> quarryKey{{-1, -1, -1}};
  void drawQuarry(bool near, double progress, int tx, int ty, double x, double y, Painter &ink) {
    std::array<int, 3> key{{int(near),
                            near && progress > .08 ? std::min(7, int(std::ceil(progress * 7))) : 0,
                            (tx ^ ty) & 1}};
    if (!quarryTexture) {
      ink.end();
      setupTexture(quarryTexture, 32, 32);
      ink.boundTexture = 0;
    }
    if (key != quarryKey) {
      auto frame = tool::quarry(near, progress, tx, ty);
      ink.end();
      glBindTexture(GL_TEXTURE_2D, quarryTexture);
      glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, 16, 16, GL_RGBA, GL_UNSIGNED_BYTE, frame.data.data());
      ink.boundTexture = 0;
      quarryKey = key;
    }
    ink.textureQuad(quarryTexture, 32, 32, 0, 0, 16, 16, jr(x), jr(y), 16, 16);
  }
  static void drawDrillBeam(eva::Point start, eva::Point end, double time, Painter &ink) {
    double dx = end[0] - start[0], dy = end[1] - start[1];
    int steps = std::max(1, jr(std::hypot(dx, dy) * 2));
    double tremor = std::sin(time * 47) * .6;
    const Color colors[] = {{19 / 255.f, 232 / 255.f, 232 / 255.f, .35f},
                            {126 / 255.f, 231 / 255.f, 239 / 255.f, .75f},
                            {1, 1, 1, 1}};
    const int widths[] = {5, 3, 1};
    for (int j = 0; j < 3; ++j)
      for (int i = 0; i <= steps; ++i) {
        double t = double(i) / steps;
        int w = widths[j];
        ink.rect(jr(start[0] + dx * t + (j == 2 ? tremor : 0) - w / 2.),
                 jr(start[1] + dy * t - w / 2.), w, w, colors[j]);
      }
  }
  struct PageSlot {
    int key = -1;
    uint64_t age = 0;
  };
  std::array<PageSlot, 256> slots{};
  int detail = -1;
  double horizon = 0;
  bool haveHorizon = false;
  static int pot(int v) {
    int n = 1;
    while (n < v)
      n *= 2;
    return n;
  }
  static void setupTexture(GLuint &id, int w, int h) {
    glGenTextures(1, &id);
    glBindTexture(GL_TEXTURE_2D, id);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, w, h, 0, GL_RGBA, GL_UNSIGNED_BYTE, nullptr);
  }
  void init(World &w, const generation::Planet &planet, Painter &ink) {
    // A new planet must never reuse generated images from a previous identity.
    destroy(ink);
    strata.generate(w, planet);
    atmosphere.generate(planet.options.seed, 480, 270);
    vegetation().nativePlants = planet.plants;
    vegetation().nativeBiomes = planet.biomes;
    vegetation().sterile = planet.sterile;
    vegetation().nativeTrees = planet.trees;
    for (const auto &t : vegetation().nativeTrees)
      vegetation().forestTrees.push_back(planet.biomes[wrapi(t.x / 16, w.cols)] == generation::Template);
    planetType = planet.options.type;
    for (auto &slot : slots)
      slot.key = -1;
    haveHorizon = false;
    detail = -1;
    ink.end();
    setupTexture(terrainAtlas, 1024, 1024);
    // Transition textures are allocated lazily, never a full-frame CPU blend.
    ink.boundTexture = 0;
    if (!terrainAtlas || glGetError() != GL_NO_ERROR)
      throw std::runtime_error("Cannot initialize planet GL resources");
  }
  void drawLava(Painter &ink, const water::Flow &f, double cx, double cy, double width,
                double height, double time) {
    if (f.cells.empty())
      return;
    if (!lavaTexture) {
      auto image = lava::atlas(), halo = lava::glow();
      ink.end();
      setupTexture(lavaTexture, 128, 256);
      glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, 128, 144, GL_RGBA, GL_UNSIGNED_BYTE,
                      image.data.data());
      setupTexture(lavaGlow, 64, 64);
      glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, 64, 64, GL_RGBA, GL_UNSIGNED_BYTE, halo.data.data());
      ink.boundTexture = 0;
    }
    lava::draw(f, cx, cy, width, height, time,
               [&](int sx, int sy, int w, int h, int x, int y, int dw, int dh) {
                 ink.textureQuad(lavaTexture, 128, 256, sx, sy, w, h, x, y, dw, dh);
               });
  }
  void drawLavaGlow(Painter &ink, const water::Flow &f, double cx, double cy, double width,
                    double height, double light) {
    if (!lavaGlow)
      return;
    lava::drawGlow(f, cx, cy, width, height, light, 1., [&](int x, int y, double alpha) {
      ink.textureQuad(lavaGlow, 64, 64, 0, 0, 64, 64, x, y, 64, 64, Color{1, 1, 1, float(alpha)});
    });
  }
  void destroy(Painter &ink) {
    ink.end();
    for (auto &kv : pictures)
      glDeleteTextures(1, &kv.second.id);
    pictures.clear();
    for (auto &kv : horizonPictures)
      glDeleteTextures(1, &kv.second.id);
    horizonPictures.clear();
    for (auto &f : panoramaFrames) {
      if (f.texture)
        glDeleteTextures(1, &f.texture);
      f = PanoramaFrame{};
    }
    panoramaUploads = 0;
    atmosphere.clear();
    vegetation_.reset(); // Never clear the mutable surface through a render-cache teardown.
    planetType.clear();
    if (lavaTexture)
      glDeleteTextures(1, &lavaTexture);
    if (lavaGlow)
      glDeleteTextures(1, &lavaGlow);
    lavaTexture = lavaGlow = 0;
    if (terrainAtlas)
      glDeleteTextures(1, &terrainAtlas);
    if (blendTexture)
      glDeleteTextures(1, &blendTexture);
    for (auto id : shipTextures)
      glDeleteTextures(1, &id);
    shipTextures.clear();
    shipKey.clear();
    shipHeight = 0;
    shipUploads = 0;
    shipBodySource = nullptr;
    if (evaTexture)
      glDeleteTextures(1, &evaTexture);
    if (toolTexture)
      glDeleteTextures(1, &toolTexture);
    if (quarryTexture)
      glDeleteTextures(1, &quarryTexture);
    quarryTexture = 0;
    quarryKey = {{-1, -1, -1}};
    toolTexture = 0;
    toolDegrees = 1000;
    toolPhase = -1;
    toolUploads = 0;
    evaHits = evaBuilds = toolHits = toolBuilds = 0;
    terrainAtlas = blendTexture = evaTexture = 0;
    haveEva = false;
    evaSignature_ = EvaSignature{};
    toolSignature_ = ToolSignature{};
    evaUploads = 0;
  }
  Texture &picture(int id, Painter &ink) {
    // Horizon bands must not compete with foliage in the 48-entry LRU.
    // Otherwise dense forests evict every transition band on every frame.
    bool band = id < 0 && id >= -27;
    auto &store = band ? horizonPictures : pictures;
    auto it = store.find(id);
    if (it != store.end()) {
      it->second.age = ++age;
      return it->second;
    }
    if (!band && pictures.size() >= 48) {
      auto oldest =
          std::min_element(pictures.begin(), pictures.end(), [](const auto &a, const auto &b) {
            return a.second.age < b.second.age;
          });
      ink.end();
      glDeleteTextures(1, &oldest->second.id);
      pictures.erase(oldest);
      ink.boundTexture = 0;
    }
    Texture t;
    if (id <= -1000000) {
      auto k = uint64_t(-int64_t(id) - 1000000), i = k / 2;
      if (i >= vegetation().nativeTrees.size())
        throw std::runtime_error("Invalid generated tree image");
      const auto &tree = vegetation().nativeTrees[i];
      auto art = botany::canopyKind(tree.kind)
                     ? botany::canopy(vegetation().treeLibrary, tree, vegetation().forestTrees[i], k % 2)
                     : botany::fallback(tree);
      t.cpu = std::move(art.image);
      t.ax = art.ax;
      t.ay = art.ay;
    } else if (id <= -1000) {
      auto i = size_t(-int64_t(id) - 1000);
      if (i >= vegetation().nativePlants.size())
        throw std::runtime_error("Invalid generated plant image");
      t.cpu = landscape::plant(vegetation().nativePlants[i]);
    } else if (id < 0 && id >= -27) {
      int k = -id - 1;
      auto band = landscape::horizon(strata.p->seed, strata.p->cols, k / 3, k % 3);
      t.cpu = std::move(band.image);
      t.cycles = band.cycles;
      t.bottom = band.bottom;
    } else {
      throw std::runtime_error("Invalid generated image key");
    }
    t.w = pot(t.cpu.w);
    t.h = pot(t.cpu.h);
    t.age = ++age;
    ink.end();
    setupTexture(t.id, t.w, t.h);
    glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, t.cpu.w, t.cpu.h, GL_RGBA, GL_UNSIGNED_BYTE,
                    t.cpu.data.data());
    ink.boundTexture = 0;
    return store.emplace(id, std::move(t)).first->second;
  }
  void image(int id, double x, double y, Painter &ink, Color color = WHITE) {
    auto &t = picture(id, ink);
    ink.textureQuad(t.id, t.w, t.h, 0, 0, t.cpu.w, t.cpu.h, x, y, t.cpu.w, t.cpu.h, color);
  }
  void reset() {
    strata.reset();
    for (auto &s : slots)
      s.key = -1;
    haveHorizon = false;
  }
  void edit(int tx, int ty) {
    int old = strata.open[wrapi(tx, strata.p->cols)];
    strata.edit(tx, ty);
    int end = std::min(std::max(old, strata.open[wrapi(tx, strata.p->cols)]),
                       strata.top[wrapi(tx, strata.p->cols)] + 7),
        radius = ty <= strata.top[wrapi(tx, strata.p->cols)] + 13 ? 7 : 1;
    int cols = (strata.p->cols + 3) / 4;
    for (int x = tx - radius; x <= tx + radius; x++)
      for (int y = int(std::floor((ty - radius) / 4.));
           y <= int(std::floor((std::max(ty, end) + radius) / 4.)); y++) {
        int key = y * cols + wrapi(x, strata.p->cols) / 4;
        for (auto &s : slots)
          if (s.key == key)
            s.key = -1;
      }
  }
  void updateHorizon(double cameraX, double cameraY, double dt) {
    double sum = 0;
    int n = 0;
    for (int x = 0; x <= vw; x += 32) {
      sum += strata.p->surfaceAt(cameraX + x);
      n++;
    }
    double target = sum / n - cameraY;
    if (!haveHorizon) {
      horizon = target;
      haveHorizon = true;
    } else
      horizon += (target - horizon) * (1 - std::exp(-1.8 * dt));
  }
  static Color color(RGB c, double a = 1) {
    return {c.r / 255.f, c.g / 255.f, c.b / 255.f, float(a)};
  }
  void sky(Painter &ink,double cameraY,BiomeMix m,Daylight day){
    skyRows213.draw(vw,vh,atmosphere,currentStars,[&](double x,double y,double w,double h,RGB c,double a){ink.rect(x,y,w,h,color(c,a));},cameraY,m,day);
  }
  int currentStars=50;
  void sun(Painter &ink,double cameraX,BiomeMix m,double hour,const Quality&q){
    background::sun(vw,vh,[&](double x,double y,double w,double h,RGB c,double a){ink.rect(x,y,w,h,color(c,a));},cameraX,m,hour,q);
  }
  void clouds(Painter &ink,double cameraX,double time,BiomeMix m,const Quality&q){
    background::clouds(vw,atmosphere,[&](double x,double y,double w,double h,RGB c,double a){ink.rect(x,y,w,h,color(c,a));},cameraX,time,m,q);
  }

  void family(Painter &ink, int f, double cameraX, int y, int layers) {
    for (int l = 3 - layers; l < 3; l++) {
      int id = -1 - f * 3 - l;
      auto &b = picture(id, ink);
      int width = b.cpu.w;
      int dx =
          jr((wrap(cameraX, strata.p->width()) / strata.p->width()) * b.cycles * width) % width;
      for (int x = -dx; x < vw; x += width)
        image(id, x, y, ink);
      if (y + 160 < vh)
        ink.rect(0, y + 160, vw, vh - y - 160, color(b.bottom));
    }
  }
  Raster familyPixels(Painter &ink, int f, double cameraX, int y, int layers) {
    Raster out(vw, vh);
    for (int l = 3 - layers; l < 3; l++) {
      const auto &b = picture(-1 - f * 3 - l, ink);
      const auto &src = b.cpu;
      int dx =
          jr((wrap(cameraX, strata.p->width()) / strata.p->width()) * b.cycles * src.w) % src.w;
      for (int j = std::max(0, y); j < std::min(vh, y + src.h); j++)
        for (int x = 0; x < vw; x++) {
          int sx = wrapi(x + dx, src.w), sy = j - y;
          size_t k = (size_t(sy) * src.w + sx) * 4, d = (size_t(j) * vw + x) * 4;
          if (src.data[k + 3])
            std::copy_n(src.data.data() + k, 4, out.data.data() + d);
        }
      if (y + 160 < vh)
        out.rect(0, y + 160, vw, vh - y - 160, b.bottom);
    }
    return out;
  }
  struct PanoramaFrame {
    GLuint texture = 0;
    int family = -1, width = 0, layers = 0;
    std::array<int, 3> shifts{{-1, -1, -1}};
    RGB bottom{};
    Raster cpu;
    std::array<vy::classic::CircularStrip, 3> circular{};
  };
  std::array<PanoramaFrame, 2> panoramaFrames;
  uint64_t panoramaUploads = 0;
  //231 Fase1/EM250 §5.2 paso1-2: contadores de atribución del panorama (coste cero en estado estable).
  vy::classic::ClassicPanoramaStats panoramaStats;
  PanoramaFrame &panoramaFrame(Painter &ink, int slot, int f, double cameraX, int layers) {
    auto &frame = panoramaFrames[slot];
    std::array<int, 3> shifts{{-1, -1, -1}};
    std::array<const Texture *, 3> bands{};
    for (int l = 3 - layers; l < 3; l++) {
      auto &band = picture(-1 - f * 3 - l, ink);
      bands[l] = &band;
      shifts[l] =
          jr((wrap(cameraX, strata.p->width()) / strata.p->width()) * band.cycles * band.cpu.w) %
          band.cpu.w;
    }
    switch (vy::classic::panoramaKeyMatch(frame.family, frame.width, frame.layers, frame.shifts,
                                           f, vw, layers, shifts)) {
      case vy::classic::PanoramaKeyMatch::Same:
        ++panoramaStats.noChange;
        return frame;
      case vy::classic::PanoramaKeyMatch::ShiftOnly:
        ++panoramaStats.shiftOnlyRebuilds;
        break;
      default:
        ++panoramaStats.keyRebuilds;
        break;
    }
    const auto composeBegin = std::chrono::steady_clock::now();
    // Reuse storage; build only the 160-row panorama, not the viewport/sky/ground.
    if (frame.cpu.w != vw)
      frame.cpu = Raster(vw, 160);
    else
      std::fill(frame.cpu.data.begin(), frame.cpu.data.end(), 0);
    //232 §5.2 paso3: composición circular byte-exacta (extensión cíclica por capa,
    // construida sólo si cambia la banda o el ancho interno; la copia es lineal).
    for (int l = 3 - layers; l < 3; l++) {
      const auto &src = bands[l]->cpu;
      auto &strip = frame.circular[l];
      if (strip.bandId != static_cast<const void *>(src.data.data()) || strip.srcWidth != src.w ||
          strip.vw != vw) {
        vy::classic::buildCircularStrip(src.data.data(), src.w, vw, 160, strip.pixels);
        strip.bandId = src.data.data();
        strip.srcWidth = src.w;
        strip.vw = vw;
        ++panoramaStats.circularExtBuilds;
      }
      vy::classic::blitCircularLayer(strip.pixels, src.w, vw, 160, shifts[l],
                                     frame.cpu.data.data(), size_t(vw) * 4);
      frame.bottom = bands[l]->bottom;
    }
    // Premultiplication is essential: straight-alpha interpolation produces dark fringes.
    for (size_t i = 0; i < frame.cpu.data.size(); i += 4) {
      int alpha = frame.cpu.data[i + 3];
      if (alpha != 255)
        for (int c = 0; c < 3; c++)
          frame.cpu.data[i + c] = uint8_t((frame.cpu.data[i + c] * alpha + 127) / 255);
    }
    ++panoramaStats.composes;
    panoramaStats.premulBytes += vy::classic::ClassicPanoramaStats::uploadBytesFor(vw);
    panoramaStats.composeSeconds +=
        std::chrono::duration<double>(std::chrono::steady_clock::now() - composeBegin).count();
    ink.end();
    if (!frame.texture)
      setupTexture(frame.texture, 1024, 256);
    glBindTexture(GL_TEXTURE_2D, frame.texture);
    glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, vw, 160, GL_RGBA, GL_UNSIGNED_BYTE,
                    frame.cpu.data.data());
    panoramaStats.uploadBytes += vy::classic::ClassicPanoramaStats::uploadBytesFor(vw);
    ink.boundTexture = 0;
    frame.family = f;
    frame.width = vw;
    frame.layers = layers;
    frame.shifts = shifts;
    panoramaUploads++;
    return frame;
  }
  void panorama(Painter &ink, double cameraX, BiomeMix m, int layers) {
    if (layers <= 0)
      return;
    int y = jr(clamp(horizon, -30., vh + 16.) - 108),
        a = landscape::familyOfArt(m.a, false, planetType),
        b = landscape::familyOfArt(m.b, false, planetType);
    if (a == b || m.t <= 0) {
      family(ink, a, cameraX, y, layers);
      return;
    }
    if (m.t >= 1) {
      family(ink, b, cameraX, y, layers);
      return;
    }
    if (panoramaFrames[0].family == b && panoramaFrames[1].family == a) {
      std::swap(panoramaFrames[0], panoramaFrames[1]);
      ++panoramaStats.familySlotSwaps;
    }
    auto &first = panoramaFrame(ink, 0, a, cameraX, layers);
    auto &second = panoramaFrame(ink, 1, b, cameraX, layers);
    ink.end();
    glActiveTexture(GL_TEXTURE0);
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, first.texture);
    glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_REPLACE);
    glActiveTexture(GL_TEXTURE1);
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, second.texture);
    glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_COMBINE);
    GLfloat t[4] = {float(m.t), float(m.t), float(m.t), float(m.t)};
    glTexEnvfv(GL_TEXTURE_ENV, GL_TEXTURE_ENV_COLOR, t);
    glTexEnvi(GL_TEXTURE_ENV, GL_COMBINE_RGB, GL_INTERPOLATE);
    glTexEnvi(GL_TEXTURE_ENV, GL_SOURCE0_RGB, GL_TEXTURE);
    glTexEnvi(GL_TEXTURE_ENV, GL_OPERAND0_RGB, GL_SRC_COLOR);
    glTexEnvi(GL_TEXTURE_ENV, GL_SOURCE1_RGB, GL_PREVIOUS);
    glTexEnvi(GL_TEXTURE_ENV, GL_OPERAND1_RGB, GL_SRC_COLOR);
    glTexEnvi(GL_TEXTURE_ENV, GL_SOURCE2_RGB, GL_CONSTANT);
    glTexEnvi(GL_TEXTURE_ENV, GL_OPERAND2_RGB, GL_SRC_ALPHA);
    glTexEnvi(GL_TEXTURE_ENV, GL_COMBINE_ALPHA, GL_INTERPOLATE);
    glTexEnvi(GL_TEXTURE_ENV, GL_SOURCE0_ALPHA, GL_TEXTURE);
    glTexEnvi(GL_TEXTURE_ENV, GL_OPERAND0_ALPHA, GL_SRC_ALPHA);
    glTexEnvi(GL_TEXTURE_ENV, GL_SOURCE1_ALPHA, GL_PREVIOUS);
    glTexEnvi(GL_TEXTURE_ENV, GL_OPERAND1_ALPHA, GL_SRC_ALPHA);
    glTexEnvi(GL_TEXTURE_ENV, GL_SOURCE2_ALPHA, GL_CONSTANT);
    glTexEnvi(GL_TEXTURE_ENV, GL_OPERAND2_ALPHA, GL_SRC_ALPHA);
    glBlendFunc(GL_ONE, GL_ONE_MINUS_SRC_ALPHA);
    glColor4f(1, 1, 1, 1);
    double right = vw / 1024., bottom = 160 / 256.;
    glBegin(GL_QUADS);
    glMultiTexCoord2d(GL_TEXTURE0, 0, 0);
    glMultiTexCoord2d(GL_TEXTURE1, 0, 0);
    glVertex2d(0, y);
    glMultiTexCoord2d(GL_TEXTURE0, right, 0);
    glMultiTexCoord2d(GL_TEXTURE1, right, 0);
    glVertex2d(vw, y);
    glMultiTexCoord2d(GL_TEXTURE0, right, bottom);
    glMultiTexCoord2d(GL_TEXTURE1, right, bottom);
    glVertex2d(vw, y + 160);
    glMultiTexCoord2d(GL_TEXTURE0, 0, bottom);
    glMultiTexCoord2d(GL_TEXTURE1, 0, bottom);
    glVertex2d(0, y + 160);
    glEnd();
    glDisable(GL_TEXTURE_2D);
    glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
    glActiveTexture(GL_TEXTURE0);
    glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    ink.boundTexture = 0;
    ink.mode = -1;
    if (y + 160 < vh) {
      auto lerp = [&](int x, int z) { return uint8_t(jr(x + (z - x) * m.t)); };
      RGB c{lerp(first.bottom.r, second.bottom.r), lerp(first.bottom.g, second.bottom.g),
            lerp(first.bottom.b, second.bottom.b)};
      ink.rect(0, y + 160, vw, vh - y - 160, color(c));
    }
  }
  void terrain(Painter &ink, double cameraX, double cameraY, int newDetail) {
    if (newDetail != detail) {
      for (auto &s : slots)
        s.key = -1;
      detail = newDetail;
    }
    int cols = (strata.p->cols + 3) / 4, bx = jr(cameraX), by = jr(cameraY),
        first = std::max(0, int(std::floor((by) / 64.))),
        last = std::min((strata.p->rows + 3) / 4 - 1, int(std::floor((by + vh - 1) / 64.)));
    for (int i = 0; i < vw;) {
      int wx = wrapi(bx + i, int(strata.p->width())), col = wx / 64, offset = wx - col * 64,
          step = std::min({64 - offset, vw - i, int(strata.p->width()) - wx});
      for (int row = first; row <= last; row++) {
        int key = row * cols + col, slot = -1;
        for (int k = 0; k < 256; k++)
          if (slots[k].key == key) {
            slot = k;
            break;
          }
        if (slot < 0) {
          slot = int(std::min_element(slots.begin(), slots.end(),
                                      [](auto a, auto b) {
                                        return a.key == -1 ? (b.key != -1 || a.age < b.age)
                                                           : b.key != -1 && a.age < b.age;
                                      }) -
                     slots.begin());
          Raster r = strata.bake(col, row, detail);
          ink.end();
          ink.selectTexture(terrainAtlas);
          glTexSubImage2D(GL_TEXTURE_2D, 0, (slot % 16) * 64, (slot / 16) * 64, r.w, r.h, GL_RGBA,
                          GL_UNSIGNED_BYTE, r.data.data());
          slots[slot].key = key;
        }
        slots[slot].age = ++age;
        int height = std::min(64, int(strata.p->height()) - row * 64);
        ink.textureQuad(terrainAtlas, 1024, 1024, (slot % 16) * 64 + offset, (slot / 16) * 64, step,
                        height, i, row * 64 - by, step, height);
      }
      i += step;
    }
  }
  void invalidateTree(Painter &ink, size_t i) {
    ink.end();
    for (int wind = 0; wind < 2; ++wind) {
      auto it = pictures.find(-1000000 - int(i) * 2 - wind);
      if (it != pictures.end()) {
        glDeleteTextures(1, &it->second.id);
        pictures.erase(it);
      }
    }
    ink.boundTexture = 0;
  }
  void resetTreeImages(Painter &ink) {
    ink.end();
    for (auto it = pictures.begin(); it != pictures.end();)
      if (it->first <= -1000000) {
        glDeleteTextures(1, &it->second.id);
        it = pictures.erase(it);
      } else
        ++it;
    ink.boundTexture = 0;
  }
  void roots(Painter &ink, const generation::Tree &tree, int x, int y) {
    botany::roots(*strata.p, tree,
                  [&](int u, int v, RGB c) { ink.rect(x + u, y + v, 1, 1, color(c)); });
  }
  void foliage(Painter &ink, double cameraX, double cameraY, const Quality &q, double time = 0,
               double wind = 0) {
    floraView213.draw(vegetation().nativeTrees,vegetation().nativePlants,strata.p->width(),cameraX,vw,
    [&](size_t i,const generation::Tree&tree,double sx){
      bool canopy = botany::canopyKind(tree.kind);
      if (canopy && q.variants > 1)
        roots(ink, tree, jr(sx), jr(tree.y - cameraY));
      bool windy = canopy && tree.kind != "cactus" && tree.phase != 0 && q.wind &&
                   botany::sway(tree, time, wind);
      int id = -1000000 - int(i) * 2 - int(windy);
      const auto &t = picture(id, ink);
      image(id, jr(sx) - t.ax, jr(tree.y - cameraY) - t.ay, ink);
    },[&](size_t i,const generation::Plant&p,double sx){
      image(-1000 - int(i), jr(sx) - 11, jr(p.y - cameraY) - 15, ink);
    });
  }
};

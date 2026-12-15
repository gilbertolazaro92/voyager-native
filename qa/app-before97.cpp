#include "build_identity.hpp"
#include "assets.hpp"
#include "catalog_json.hpp"
#include "catalog_console.hpp"
#include "catalog_surface_game.hpp"
#include "core.hpp"
#include "drill.hpp"
#include "exposure.hpp"
#include "harvest.hpp"
#include "quality.hpp"
#include "scenery.hpp"
#include "ship_cabin.hpp"
#include "state.hpp"
#include "return_ui.hpp"
#include "patrol_art.hpp"
#include "vegetation_tool.hpp"
#include "weather.hpp"
#include "actor_feedback.hpp"
#include "field_sound.hpp"
#include "world_view.hpp"
#include <SDL2/SDL.h>
#define GL_GLEXT_PROTOTYPES
#include <SDL2/SDL_opengl.h>
#include "journey_host.hpp"
#include "journey_manager.hpp"
// BEGIN86
#include "journey_menu_bridge.hpp"
// END86
#include <array>
#include <chrono>
#include <iostream>
#include <limits>
#include <random>
#include <sstream>

using namespace vy;
constexpr int W = 480, H = 270, ATLAS = 1024;
struct Color {
  float r, g, b, a;
};
constexpr Color WHITE{1, 1, 1, 1}, MINT{.65f, .91f, .82f, 1}, AMBER{1, .77f, .46f, 1};
struct Painter {
  std::filesystem::path assetBase;
  GLuint tex = 0, boundTexture = 0;
  bool drawing = false;
  int mode = -1, viewX = 0, viewY = 0, viewW = 960, viewH = 540;
  // Logical UI remains 480x270; this controls actual rasterization, not window geometry.
  int requestedWidth = 0, requestedHeight = 0, internalWidth = W, internalHeight = H;
  GLuint frameTexture = 0;
  int frameTextureWidth = 0, frameTextureHeight = 0;
  bool internalFrame = false;
  void present(SDL_Window *win) {
    end();
    if (!internalFrame)
      return;
    auto pot = [](int v) {
      int n = 1;
      while (n < v)
        n *= 2;
      return n;
    };
    int tw = pot(internalWidth), th = pot(internalHeight);
    if (!frameTexture)
      glGenTextures(1, &frameTexture);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, frameTexture);
    if (tw != frameTextureWidth || th != frameTextureHeight) {
      glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
      glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
      glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
      glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
      glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, tw, th, 0, GL_RGB, GL_UNSIGNED_BYTE, nullptr);
      frameTextureWidth = tw;
      frameTextureHeight = th;
    }
    // Core GL1.4 backbuffer copy, no FBO/shader/extension requirement.
    glCopyTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, 0, 0, internalWidth, internalHeight);
    int dw, dh;
    SDL_GL_GetDrawableSize(win, &dw, &dh);
    glViewport(0, 0, dw, dh);
    glClearColor(.02f, .03f, .05f, 1);
    glClear(GL_COLOR_BUFFER_BIT);
    glViewport(viewX, viewY, viewW, viewH);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(0, W, H, 0, -1, 1);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    glDisable(GL_BLEND);
    glEnable(GL_TEXTURE_2D);
    glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
    glColor4f(1, 1, 1, 1);
    double r = double(internalWidth) / tw, t = double(internalHeight) / th;
    glBegin(GL_QUADS);
    glTexCoord2d(0, t);
    glVertex2d(0, 0);
    glTexCoord2d(r, t);
    glVertex2d(W, 0);
    glTexCoord2d(r, 0);
    glVertex2d(W, H);
    glTexCoord2d(0, 0);
    glVertex2d(0, H);
    glEnd();
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    boundTexture = 0;
    mode = -1;
    internalFrame = false;
  }
  void destroyFrame() {
    end();
    if (frameTexture)
      glDeleteTextures(1, &frameTexture);
    frameTexture = 0;
    frameTextureWidth = frameTextureHeight = 0;
  }
  void end() {
    if (drawing) {
      glEnd();
      drawing = false;
    }
  }
  void batch(int textured) {
    if (mode != textured) {
      end();
      if (textured)
        glEnable(GL_TEXTURE_2D);
      else
        glDisable(GL_TEXTURE_2D);
      mode = textured;
    }
    if (!drawing) {
      glBegin(GL_QUADS);
      drawing = true;
    }
  }
  void selectTexture(GLuint id) {
    if (boundTexture != id) {
      end();
      glBindTexture(GL_TEXTURE_2D, id);
      boundTexture = id;
    }
  }
  void textureQuad(GLuint id, int tw, int th, int sx, int sy, int sw, int sh, double x, double y,
                   double dw, double dh, Color c = WHITE) {
    selectTexture(id);
    batch(1);
    color(c);
    double l = double(sx) / tw, r = double(sx + sw) / tw, t = double(sy) / th,
           b = double(sy + sh) / th;
    glTexCoord2d(l, t);
    glVertex2d(x, y);
    glTexCoord2d(r, t);
    glVertex2d(x + dw, y);
    glTexCoord2d(r, b);
    glVertex2d(x + dw, y + dh);
    glTexCoord2d(l, b);
    glVertex2d(x, y + dh);
  }
  void color(Color c) {
    glColor4f(c.r, c.g, c.b, c.a);
  }
  void rect(double x, double y, double w, double h, Color c) {
    batch(0);
    color(c);
    glVertex2d(x, y);
    glVertex2d(x + w, y);
    glVertex2d(x + w, y + h);
    glVertex2d(x, y + h);
  }
  void sprite(Sprite s, double x, double y, double scale = 1, bool flip = false, Color c = WHITE) {
    selectTexture(tex);
    batch(1);
    color(c);
    double l = double(s.x) / ATLAS, r = double(s.x + s.w) / ATLAS, t = double(s.y) / ATLAS,
           b = double(s.y + s.h) / ATLAS;
    if (flip)
      std::swap(l, r);
    glTexCoord2d(l, t);
    glVertex2d(x, y);
    glTexCoord2d(r, t);
    glVertex2d(x + s.w * scale, y);
    glTexCoord2d(r, b);
    glVertex2d(x + s.w * scale, y + s.h * scale);
    glTexCoord2d(l, b);
    glVertex2d(x, y + s.h * scale);
  }
  void text(const std::string &str, int x, int y, Color c = WHITE) {
    for (unsigned char ch : str) {
      if (ch >= 'a' && ch <= 'z')
        ch -= 32;
      if (ch >= 32 && ch < 127)
        sprite(glyphs[ch - 32], x, y, 1, false, c);
      x += 6;
    }
  }
  void begin(SDL_Window *win) {
    end();
    int dw, dh;
    SDL_GL_GetDrawableSize(win, &dw, &dh);
    int scale = std::min(dw / W, dh / H);
    if (scale >= 1) {
      viewW = W * scale;
      viewH = H * scale;
    } else {
      double f = std::min(double(dw) / W, double(dh) / H);
      viewW = int(W * f);
      viewH = int(H * f);
    }
    viewX = (dw - viewW) / 2;
    viewY = (dh - viewH) / 2;
    glViewport(0, 0, dw, dh);
    glClearColor(.02f, .03f, .05f, 1);
    glClear(GL_COLOR_BUFFER_BIT);
    internalFrame = requestedWidth > 0 && requestedHeight > 0;
    if (internalFrame) {
      double fit = std::min({1., double(dw) / requestedWidth, double(dh) / requestedHeight});
      internalWidth = std::max(1, int(std::floor(requestedWidth * fit)));
      internalHeight = std::max(1, int(std::floor(requestedHeight * fit)));
      glViewport(0, 0, internalWidth, internalHeight);
    } else
      glViewport(viewX, viewY, viewW, viewH);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(0, W, H, 0, -1, 1);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    mode = -1;
    glBindTexture(GL_TEXTURE_2D, tex);
    boundTexture = tex;
  }
  void init(const std::filesystem::path &base) {
    assetBase=base;
    GLint maxTex = 0;
    glGetIntegerv(GL_MAX_TEXTURE_SIZE, &maxTex);
    if (maxTex < ATLAS)
      throw std::runtime_error("GL_MAX_TEXTURE_SIZE < 1024");
    std::ifstream in(base / "atlas.rgba", std::ios::binary);
    std::vector<uint8_t> data(ATLAS * ATLAS * 4);
    if (!in.read((char *)data.data(), data.size()))
      throw std::runtime_error("Missing/corrupt atlas.rgba");
    glGenTextures(1, &tex);
    glBindTexture(GL_TEXTURE_2D, tex);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, ATLAS, ATLAS, 0, GL_RGBA, GL_UNSIGNED_BYTE,
                 data.data());
    glDisable(GL_DEPTH_TEST);
    glDisable(GL_DITHER);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    if (glGetError() != GL_NO_ERROR)
      throw std::runtime_error("OpenGL initialization failed");
  }
  void capture(SDL_Window *win, const std::string &file) {
    end();
    int w, h;
    SDL_GL_GetDrawableSize(win, &w, &h);
    std::vector<unsigned char> pixels(size_t(w) * h * 4), flipped(pixels.size());
    glReadPixels(0, 0, w, h, GL_RGBA, GL_UNSIGNED_BYTE, pixels.data());
    for (int y = 0; y < h; y++)
      std::copy_n(pixels.data() + size_t(y) * w * 4, w * 4,
                  flipped.data() + size_t(h - 1 - y) * w * 4);
    SDL_Surface *s =
        SDL_CreateRGBSurfaceWithFormatFrom(flipped.data(), w, h, 32, w * 4, SDL_PIXELFORMAT_RGBA32);
    if (!s)
      throw std::runtime_error(SDL_GetError());
    int result = SDL_SaveBMP(s, file.c_str());
    SDL_FreeSurface(s);
    if (result)
      throw std::runtime_error(SDL_GetError());
  }
};
#include "frontend.hpp"
#include "pc_guide.hpp"
#include "pack_ui.hpp"
#include "field_book_ui.hpp"
#include "visual_renderer.hpp"
#include "lighting_renderer.hpp"
#include "cave_relief_renderer.hpp"
#include "prairie_art.hpp"
#include "sail_art.hpp"
#include "action_sound.hpp"
struct Particle {
  double x, y, vx, vy, life;
};
struct App {
  startup::Frontend front;
  pc::Controls controls;
  startup::PCGuide guide;
  survey::Console catalogConsole;
  bool padJump=false, refreshPadFence=false, packCapture=false;
  int pauseIndex=0;
  uint64_t installedInputEpoch=0;
  auto inputContext() const {return std::make_tuple(int(front.nav.page),settings,help,paused,packUI.open,bookUI.open,returnUI.open,catalogConsole.open,rescue.phase,installedInputEpoch);}
  void inputBarrier(){encounter.interrupt();padFireAim.reset();cancelPackPointer();front.holding=0;front.nav.hold=0;controls.raw=front.pads.read();if(controls.raw.device>=0&&controls.raw.device!=controls.sample.device)refreshPadFence=true;controls.requireRelease();padJump=false;drillRun.reset();floraTool.reset();}

  bool gameInitialized = false;
  PlanetIdentity activeIdentity;
  std::optional<catalog::Origin> catalogueOrigin;
  std::string planetName;
  void installPlanet(const generation::Planet &planet, World next, Player eva, const int *items,
                     const SaveMeta &meta) {
    if(meta.origin)catalog::validateOrigin(*meta.origin,identify(planet));
    auto nextOrigin=meta.origin;
    auto nextName=planet.name;
    // Stage inventory, CPU fields and GL resources before touching playable state.
    Inventory nextInventory = meta.inventory.value_or(Inventory{});
    if (!meta.inventory)
      for (int i = 0; i < 5; ++i)
        if (nextInventory.add(bagItemIds[i], items[i]) != items[i])
          throw std::runtime_error("Old counters exceed backpack capacity; start a new game");
    if (!nextInventory.valid() || nextInventory.slots.size() != 16)
      throw std::runtime_error("Invalid EVA backpack");
    Inventory nextCargo = meta.cargoHold.value_or(Inventory(32));
    if (!nextCargo.valid() || nextCargo.slots.size() != 32)
      throw std::runtime_error("Invalid cargo hold");
    book::Field nextBook; nextBook.bind(meta.book.value_or(book::Record{}),nextInventory,nextCargo);
    double nextShipX = meta.surfaceShipX ? *meta.surfaceShipX
                                         : ship::berth(next, planet.trees, next.spawnX + 6 * TILE);
    if (!ship::validX(nextShipX, next))
      throw std::runtime_error("Invalid surface Alondra");
    ship::Passenger nextPassenger;
    static_cast<Player &>(nextPassenger) = eva;
    nextPassenger.fallStartY = eva.y;
    ship::Access nextAccess;
    nextAccess.x = nextShipX;
    nextAccess.y = ship::floor(next, nextShipX);
    if (meta.access) {
      ship::validateAccessPlacement(*meta.access, next, eva, nextShipX);
      nextPassenger = meta.access->passenger(eva);
      nextAccess = meta.access->access;
    }
    uint32_t nextFloraRandom = next.seed ^ 0x25ec0109u;
    if (meta.flora) {
      ecology::validate(*meta.flora, planet);
      nextFloraRandom = meta.flora->random;
    }
    feedback::Trail nextTrail;
    if(meta.trail)nextTrail.load(next,*meta.trail);
    feedback::FX nextFX;nextFX.reset(next.seed);
    sound::Field nextSound;nextSound.reset(next.seed);
    prairie::Life nextPrairie;
    if(meta.prairie)nextPrairie=*meta.prairie;
    sail::Flock nextSails=meta.sails.value_or(sail::Flock{});
    auto nextWater=meta.water.value_or(water::Flow(next,false));nextWater.validate(next);nextWater.frost.validate(nextWater,next,planet);nextWater.frost.sync(nextWater,next);
    auto nextLava=meta.lava.value_or(water::Flow(next,false));nextLava.lava=true;water::validateLiquids(next,nextWater,nextLava);
    auto nextHeat=meta.heat.value_or(heat::Record{});
    auto nextProbes=meta.probes;
    auto nextMeadow=meta.meadow;
    auto nextIolite=meta.iolite;
    if(nextIolite){if(!meta.origin)throw std::runtime_error("Unowned iolite field");io::validate(*nextIolite,planet,*meta.origin,nextShipX,nextHeat);}
    if(nextProbes){if(nextMeadow||!meta.origin||!nextIolite||!meta.combat)throw std::runtime_error("Unowned probe field");probes::validate(*nextProbes,planet,*meta.origin,nextShipX,nextHeat,*nextIolite);probes::checkField(*nextProbes,planet,*meta.origin,nextShipX,*meta.combat);}
    if(nextMeadow){if(!meta.origin||!nextIolite)throw std::runtime_error("Unowned meadow watch");meadow::validate(*nextMeadow,planet,*meta.origin,nextShipX,nextHeat,*nextIolite);}
    auto nextReturns=meta.returns.value_or(std::make_pair(recovery::State{},recovery::Vital{}));nextReturns.first.validate(next.width(),next.height());nextReturns.second.validate();recovery::requirePair(nextReturns.first,nextReturns.second,&nextInventory);
    auto nextCombat=meta.combat.value_or(combat::Field{});nextCombat.validate(next,nextReturns.first.enabled,meta.origin&&meta.origin->recipe==2?40:8);
    if(nextCombat.patrolEnabled){auto roster=meta.origin?catalog::surfaceRoster(planet,nextShipX,*meta.origin):combat::createRoster(planet.world,(planet.options.type=="scorched"||planet.options.type=="frozen")?2:0,ship::foot(planet.world,nextShipX),combat::place(planet,ship::foot(planet.world,nextShipX)));if(nextProbes)roster=probes::roster(planet,*meta.origin,nextShipX);if(nextMeadow)meadow::append(roster,*nextMeadow);if(roster.size()!=nextCombat.robots.size())throw std::runtime_error("Patrol roster mismatch");for(size_t i=0;i<roster.size();++i){auto&a=roster[i];auto&b=nextCombat.robots[i];if(a.id!=b.id||a.wheel!=b.wheel||a.cave!=b.cave||a.base!=b.base||a.floor!=b.floor||a.phase!=b.phase||a.y0!=b.y0)throw std::runtime_error("Patrol site mismatch");}}
    if(nextCombat.enabled){auto expected=nextProbes?probes::place(planet,*meta.origin,nextShipX):meta.origin?std::optional<combat::Post>{}:combat::place(planet,ship::foot(next,nextShipX));if(bool(expected)!=bool(nextCombat.post)||(expected&&(expected->base!=nextCombat.post->base||expected->phase!=nextCombat.post->phase)))throw std::runtime_error("Probe placement mismatch");}
    auto nextCrust=planet.world.surface;
    relief::Field nextRelief;
    nextRelief.build(planet.world,nextCrust,planet.biomes,meta.relief.value_or(false));
    // Shared immutable atlas is staged before any playable state is committed.
    reliefArt.init(ink,ink.assetBase/"relief.rgba.gz");
    weather::Field nextWeather;
    nextWeather.reset(next, view().width(), view().height());
    auto identity = identify(planet);
    SceneArt staged;
    try {
      staged.init(next, planet, ink);
      if (meta.flora)
        ecology::install(*meta.flora, staged.nativeTrees, staged.nativePlants);
      if (meta.garden) {
        cultivation::install(*meta.garden, next, planet, staged.nativeTrees);
        staged.forestTrees.clear();
        for (const auto &t : staged.nativeTrees)
          staged.forestTrees.push_back(planet.biomes[t.x / TILE] == generation::Template);
      }
    } catch (...) {
      staged.destroy(ink);
      throw;
    }
    std::swap(world, next);
    std::swap(art, staged);
    art.strata.p = &world;
    staged.strata.p = &next;
    staged.destroy(ink);
    std::swap(activeIdentity, identity);
    catalogueOrigin=std::move(nextOrigin);
    planetName.swap(nextName);
    floraTool.destroy();
    floraRandom.a = nextFloraRandom;
    front.audio.clearEffects();
    wildlifeSound.reset();accessSound.reset();toolSound.reset(next.seed);
    soundWasOpen=false;
    trail=std::move(nextTrail);actorFX=std::move(nextFX);fieldSound=nextSound;
    weather = nextWeather;
    prairieLife=std::move(nextPrairie);
    probeField=std::move(nextProbes);
    meadowWatch=std::move(nextMeadow);
    ioliteVeins=std::move(nextIolite);
    heatVeins=std::move(nextHeat);surfaceWater=std::move(nextWater);surfaceLava=std::move(nextLava);thermalContact.in=meta.inLava;thermalMarks=meta.scorch.value_or(scorch::Marks{});rescue=std::move(nextReturns.first);vital=nextReturns.second;returnUI={};
    encounter=std::move(nextCombat);padFireAim.reset();
    sailLife=std::move(nextSails);sailHabitat.reset();
    player = nextPassenger;
    access = nextAccess;
    if(!meta.scorch&&thermalContact.in&&!access.aboard()){
      auto m=water::sampleLiquids(world,surfaceWater,surfaceLava,player);if(m.hot){auto pose=scorch::pose(player,m,0);auto rig=eva::plates(pose,.8*player.evaScale);scorch::step(thermalMarks,surfaceLava,player,0,&rig);}
    }

    cabin = ship::CabinCompositor{};
    surfaceShipX = nextShipX;
    inventory.slots.swap(nextInventory.slots);
    cargoHold.slots.swap(nextCargo.slots);
    fieldBook=std::move(nextBook);
    // Slots are swapped rather than inventory objects; epoch baselines must follow them.
    fieldBook.evaEpoch=inventory.stockEpoch;fieldBook.holdEpoch=cargoHold.stockEpoch;
    bookUI.close();
    catalogConsole.reset();
    syncBag();
    packUI.close();
    crust.swap(nextCrust);caveRelief=std::move(nextRelief);lamp=false;lightArt.invalidate();
    clock = meta.clock;
    played = meta.played;
    lightRig.reset(lighting::nightSurface(hour()));
    appliedZoom = config.zoom;
    syncView();
    cameraX = meta.timestamp ? meta.cameraX : player.x - view().width() / 2;
    cameraY = meta.timestamp ? meta.cameraY : player.y - view().followY();
    art.updateHorizon(cameraX, cameraY, 0);
    particles.clear();
    drillRun.reset();
    floraTool.reset();
    bagNoticeCooldown = 0;
    mined = 0;
    gameInitialized = true;
    ++installedInputEpoch;inputBarrier();
    std::cout << "WORLD_GENERATED_NATIVE=1 SEED=" << world.seed << " COLS=" << world.cols
              << " ROWS=" << world.rows << '\n'
              << "TERRAIN_FIELDS_GENERATED_NATIVE=1\nHORIZON_GENERATED_NATIVE=1 "
                 "LOW_PLANTS_GENERATED_NATIVE=1 TREES_GENERATED_NATIVE=1 SCENERY_PACK_READ=0\n"
                 "ATMOSPHERE_GENERATED_NATIVE=1 ATMOSPHERE_EXPORTED_DATA=0\nGAME_INITIALIZED=1\n"
              << "EVA_PROCEDURAL_NATIVE=1 EVA_ATLAS_POSES=0\nFLORA_HARVEST_NATIVE=1 "
                 "FLORA_PLANTING=1 FLORA_GROWTH_NATIVE=1\nWEATHER_NATIVE=1 EXPOSURE_BADGE_NATIVE=1 "
                 "WEATHER_SAVE=reset_like_original\n"
              << "DRILL_TILE_NATIVE=1 TOOL_PROCEDURAL_NATIVE=1 INVENTORY_STACKS_NATIVE=1 "
                 "PACK_UI_PARTIAL=1\nCARGO_DEPOSIT_NATIVE=1 CARGO_WITHDRAW_NATIVE=1 CARGO_SLOTS=32 "
                 "CABIN_PORTED=ground_access\nSHIP_SURFACE_NATIVE=1 SHIP_BOARDING=1 SHIP_FLIGHT=0\n"
              << "PLANET_ID=" << activeIdentity.revision << " BASE=" << activeIdentity.terrain
              << '\n';
  }
  void newGame() {
    generation::Options options;
    options.seed = config.seed;
    if(!validPlanetType(config.planetType))throw std::runtime_error("Invalid planet recipe");
    options.type=config.planetType;
    if(config.planetExtra!=0&&config.planetExtra!=96&&config.planetExtra!=192&&config.planetExtra!=320)throw std::runtime_error("Invalid horizon");
    options.baseWidth=256;options.width=256+config.planetExtra;
    auto origin=config.catalogStart?std::optional<catalog::Origin>{catalog::selectedOrigin(config.seed,config.catalogBody)}:std::nullopt;
    generation::Planet planet=origin?catalog::originPlanet(*origin):generation::Planet(options);
    options=planet.options;
    if (!origin && options.seed == 12345 && options.type=="normal" && !config.planetExtra)
      generation::verifyInitialWorld(planet.world);
    Player eva;
    eva.spawn(planet.world);
    int items[5]{};
    SaveMeta meta;
    meta.origin=origin;
    meta.heat=heat::Record{};
    World next=planet.world;
    if(options.type=="scorched"){
      meta.heat->enabled=true;
      double berth=ship::berth(planet.world,planet.trees,planet.world.spawnX+6*TILE);
      meta.heat->veins=heat::survey(next,planet.heights,berth,planet.options.baseWidth);
    }
    if(origin&&origin->recipe==2&&config.catalogIolite){
      double landing=ship::berth(planet.world,planet.trees,planet.world.spawnX+6*TILE);
      meta.iolite=io::generate(planet,*origin,landing,*meta.heat);io::install(next,*meta.iolite);
    }
    meta.relief=true;
    meta.prairie=prairie::Life{};
    meta.prairie->reset(planet,ship::berth(planet.world,planet.trees,planet.world.spawnX+6*TILE));
    meta.sails=sail::Flock{};meta.sails->reset(planet,*meta.prairie);
    double landing=ship::berth(planet.world,planet.trees,planet.world.spawnX+6*TILE);
    std::vector<std::pair<double,double>> zones{{next.spawnX,14},{landing,14}};
    for(const auto &g:meta.prairie->groups)zones.push_back({g.site.x,9});
    meta.water=options.type=="garden"?water::pools(planet,zones,landing,ship::foot(next,landing)):water::Flow(next,false);
    if(options.type=="garden"||options.type=="frozen"){
      meta.water=water::pools(planet,zones,landing,ship::foot(next,landing),false,true,options.type=="garden"?meta.water:std::nullopt);
      meta.water->frost.attach(*meta.water,planet,false);
    }
    // First expanded visit only, after the real pools/frost. Historical empty life stays empty.
    if(!origin && config.planetExtra && options.type=="garden" && meta.prairie->groups.empty()){
      std::set<int> wet;for(const auto &[k,c]:meta.water->cells){(void)c;wet.insert(k%next.cols);}
      meta.prairie->settle(planet,landing,ship::foot(next,landing),wet);
      meta.sails->reset(planet,*meta.prairie);
    }
    meta.lava=water::Flow(next,false);meta.lava->lava=true;
    if(options.type=="scorched"){
      for(const auto&v:meta.heat->veins)zones.push_back({(v.tx+.5)*TILE,2});
      // Existing native hot gameplay recipe; not expedition fieldLayout or interior generation.
      meta.lava=water::pools(planet,zones,landing,ship::foot(next,landing),false,false,std::nullopt,true);
    }
    meta.scorch=scorch::Marks{};
    recovery::State rs;rs.enabled=true;recovery::Vital vs;vs.enabled=true;vs.fall=eva.y;meta.returns=std::make_pair(rs,vs);
    meta.combat=combat::Field{};meta.combat->enabled=true;meta.combat->post=origin?std::optional<combat::Post>{}:combat::place(planet,ship::foot(next,landing));meta.combat->patrolEnabled=true;meta.combat->robots=origin?catalog::surfaceRoster(planet,landing,*origin):combat::createRoster(next,(planet.options.type=="scorched"||planet.options.type=="frozen")?2:0,ship::foot(next,landing),meta.combat->post);
    if(origin&&meta.iolite&&config.catalogWatch&&meadow::available(*origin)){meta.meadow=meadow::generate(planet,*origin,landing,*meta.heat,*meta.iolite);meadow::append(meta.combat->robots,*meta.meadow);}
    if(origin&&meta.iolite&&config.catalogProbe&&probes::available(*origin)){meta.probes=probes::generate(planet,*origin,landing,*meta.heat,*meta.iolite);meta.combat->post=probes::place(planet,*origin,landing);meta.combat->robots=probes::roster(planet,*origin,landing);}
    installPlanet(planet, std::move(next), eva, items, meta);
  }
  void restoreRecord(const SaveRecord &record) {
    // Decode/regenerate/check placement before changing active world, player, bag or GL identity.
    auto planet = planetForRecord(record);
    World next = planet.world;
    Player eva;
    eva.spawn(next);
    int items[5]{};
    SaveMeta meta;
    applyPrototype(record, next, eva, items, &meta);
    installPlanet(planet, std::move(next), eva, items, meta);
  }
  void initGame() {
    if (!gameInitialized)
      newGame();
  }
  uint32_t freshSeed() {
    std::random_device random;
    return std::uniform_int_distribution<uint32_t>(0, 999999999)(random);
  }

  World world;
  ship::Passenger player;
  ship::Access access;
  ship::CabinCompositor cabin;
  Config config;
  int appliedResolution = -1;
  void applyResolution(bool force = false) {
    int n = clamp(config.resolution, 0, int(internalResolutions.size()) - 1);
    if (!win || (!force && appliedResolution == n))
      return;
    auto res = internalResolutions[n];
    ink.requestedWidth = res.w;
    ink.requestedHeight = res.h;
    appliedResolution = n;
  }
  int bag[5] = {}; // Derived projection retained for existing save API, never storage authority.
  feedback::Trail trail;
  feedback::FX actorFX;
  sound::Field fieldSound;
  bool soundWasOpen=false;
  std::vector<float> crust;
  lighting::Renderer lightArt;
  relief::Field caveRelief;
  prairie::Life prairieLife;
  sail::Flock sailLife;
  sail::Habitat sailHabitat;
  int sailDraws=0;
  sound::Wildlife wildlifeSound;
  sound::AccessSounds accessSound;
  sound::ToolSounds toolSound;
  int prairieDraws=0;
  relief::Renderer reliefArt;
  std::optional<relief::Eye> reliefEye() const {
    if(!caveRelief.enabled||lampArea()!=lighting::Area::Cave)return std::nullopt;
    return relief::Eye{player.x,player.y-player.h*.67,lamp,player.facing};
  }
  lighting::Rig lightRig;
  lighting::Area lampArea() const {return lighting::area(world,crust,player,access.free(),hour());}
  bool lampButtonVisible() const {return lampArea()!=lighting::Area::None && !paused && !help && !settings && !packUI.open && !bookUI.open && !returnUI.open&&!catalogConsole.open && front.nav.visible;}
  void toggleLamp(){lamp=!lamp;front.audio.lampTone(lamp);message(front.nav.es()?(lamp?"FARO ENCENDIDO":"FARO APAGADO"):(lamp?"HEADLAMP ON":"HEADLAMP OFF"));noticeLife=1.35;}
  weather::Field weather;
  ecology::Tool floraTool;
  Rng floraRandom{1};
  Inventory inventory;
  Inventory cargoHold{32};
  double surfaceShipX = 0;
  cargo::Context cargoContext() const {
    return cargo::ground(world, access, player);
  }
  void packCommand(int id) {
    if (id == 301 && !packUI.ship) {
      auto why =
          packUI.actionReason(inventory, cargoHold, cargo::link(cargoContext()), id, access.free());
      if (!why.empty()) {
        packUI.explain(why, front.nav.es());
        front.audio.play("deny");
        return;
      }
      bool ok = cultivation::plant(world, art.nativeBiomes, art.sterile, art.nativeTrees, inventory,
                                   int(player.x / TILE), packUI.selected, access.free());
      packUI.actions = false;
      if(ok)front.audio.tone(660,.08,true,.18);else front.audio.play("deny");
      if (ok) {
        art.resetTreeImages(ink);
        art.forestTrees.clear();
        for (const auto &t : art.nativeTrees)
          art.forestTrees.push_back(art.nativeBiomes[t.x / TILE] == generation::Template);
        drillRun.reset();
        floraTool.destroy();
        syncBag();
      }
      packUI.note = ok ? (front.nav.es() ? "Semilla plantada" : "Seed planted")
                       : (front.nav.es() ? "Aqui no arraiga" : "Cannot grow here");
      return;
    }
    bool wasOpen = packUI.open;
    packUI.commandCargo(inventory, cargoHold, cargoContext(), id, front.nav.es());
    if(!packUI.cue.empty())front.audio.play(packUI.cue,packUI.cue=="mark"?.76:1);
    if (wasOpen && !packUI.open) {
      blockGameInput = true;
      drillRun.reset();
      floraTool.reset();
    }
    syncBag();
  }
  startup::PackUI packUI;
  water::Flow surfaceWater,surfaceLava;lava::Contact thermalContact;scorch::Marks thermalMarks;
  recovery::State rescue;recovery::Vital vital;recovery::UI returnUI;
  combat::Field encounter;std::optional<std::array<double,2>> padFireAim;
  heat::Record heatVeins;
  std::optional<io::Record> ioliteVeins;
  std::optional<meadow::Record> meadowWatch;
  std::optional<probes::Record> probeField;
  book::Field fieldBook;
  startup::BookUI bookUI;
  void syncBag() {
    for (int i = 0; i < 5; ++i)
      bag[i] = inventory.count(bagItemIds[i]);
  }
  int drillYield(int tile) const {
    if(tile==14&&ioliteVeins&&catalogueOrigin)return field::amountOfVein(catalog::originBody(*catalogueOrigin));
    return tileYield(tile, activeIdentity.options.type);
  }

  Painter ink;
  SceneArt art;
  bool environmentOnly = false;
  std::vector<Particle> particles;
  Rng rng{777};
  double cameraX = 0, cameraY = 0, clock = 0, played = 0;
  int mined = 0;
  drill::Run drillRun;
  bool blockGameInput = false;
  int appliedZoom = 100;
  WorldView view() const {
    return WorldView(config.zoom);
  }
  void syncView() {
    if (appliedZoom != config.zoom) {
      WorldView old(appliedZoom);
      cameraX += old.width() / 2 - view().width() / 2;
      cameraY += old.followY() - view().followY();
      appliedZoom = config.zoom;
      art.haveHorizon = false;
    }
    weather.resize(view().width(), view().height());
    art.vw = int(std::ceil(view().width()));
    art.vh = int(std::ceil(view().height()));
  }
  void worldProjection(bool on) {
    ink.end();
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(0, on ? view().width() : W, on ? view().height() : H, 0, -1, 1);
    glMatrixMode(GL_MODELVIEW);
  }
  void drawWorld() {
    syncView();
    worldProjection(true);
    background();
    worldDraw();
    drawReturns();
    worldProjection(false);
  }

  bool running = true, help = false, settings = false, paused = false, night = false, lamp = false,
       fullscreen = false;
  std::string notice;
  double noticeLife = 0, bagNoticeCooldown = 0;
  SDL_Window *win = nullptr;
  SaveMeta snapshot() {
    SaveMeta meta;
    meta.identity = activeIdentity;
    meta.origin = catalogueOrigin;
    meta.inventory = inventory;
    meta.flora = ecology::capture(art.nativeTrees, art.nativePlants, floraRandom.a);
    meta.garden = cultivation::capture(art.nativeTrees);
    meta.trail = trail.save();
    meta.relief = caveRelief.enabled;
    meta.prairie = prairieLife;
    meta.sails = sail::capture(sailLife,art.nativeTrees);
    meta.book = fieldBook.capture(inventory,cargoHold);
    meta.probes=probeField;
    meta.meadow=meadowWatch;
    meta.iolite=ioliteVeins;
    meta.heat=heatVeins;meta.water=surfaceWater;meta.lava=surfaceLava;meta.inLava=thermalContact.in;meta.scorch=thermalMarks;meta.combat=encounter;meta.returns=std::make_pair(rescue,vital);
    meta.cargoHold = cargoHold;
    meta.surfaceShipX = surfaceShipX;
    access.y = ship::floor(world, access.x);
    meta.access = ship::AccessState::capture(access, player);
    meta.timestamp = utcMilliseconds();
    meta.clock = clock;
    meta.played = played;
    meta.cameraX = cameraX;
    meta.cameraY = cameraY;
    ink.begin(win);
    glViewport(0, 0, W, H);
    drawWorld();
    ink.end();
    std::vector<uint8_t> rgba(W * H * 4);
    glReadPixels(0, 0, W, H, GL_RGBA, GL_UNSIGNED_BYTE, rgba.data());
    if (glGetError() != GL_NO_ERROR)
      throw std::runtime_error("Snapshot GL read failed");
    meta.thumb.resize(53 * 30 * 3);
    for (int y = 0; y < 30; y++)
      for (int x = 0; x < 53; x++) {
        int sx = std::min(W - 1, int((x + .5) * W / 53)),
            sy = H - 1 - std::min(H - 1, int((y + .5) * H / 30));
        for (int ch = 0; ch < 3; ch++)
          meta.thumb[(y * 53 + x) * 3 + ch] = rgba[(sy * W + sx) * 4 + ch];
      }
    return meta;
  }
  void message(const std::string &s) {
    notice = s;
    noticeLife = 3;
    std::cout << s << '\n';
  }
  void spawn() {
    player.spawn(world);
    player.evaScale = 1;
    player.fallStartY = player.y;vital.fall=player.y;
    appliedZoom = config.zoom;
    syncView();
    cameraX = player.x - view().width() / 2;
    cameraY = player.y - view().followY();
    art.haveHorizon = false;
    art.updateHorizon(cameraX, cameraY, 0);
  }
  void cancelPackPointer(){packUI.pointer.reset();packCapture=false;SDL_CaptureMouse(SDL_FALSE);}
  std::string packGeometry()const{
    int ww=0,wh=0,dw=0,dh=0;SDL_GetWindowSize(win,&ww,&wh);SDL_GL_GetDrawableSize(win,&dw,&dh);
    return std::to_string(ww)+":"+std::to_string(wh)+":"+std::to_string(dw)+":"+std::to_string(dh)+":"+std::to_string(ink.viewX)+":"+std::to_string(ink.viewY)+":"+std::to_string(ink.viewW)+":"+std::to_string(ink.viewH)+":"+std::to_string(installedInputEpoch);
  }
  pack::Point packPoint(int x,int y)const{
    int ww=0,wh=0,dw=0,dh=0;SDL_GetWindowSize(win,&ww,&wh);SDL_GL_GetDrawableSize(win,&dw,&dh);
    return {(x*double(dw)/std::max(1,ww)-ink.viewX)*W/std::max(1,ink.viewW),(y*double(dh)/std::max(1,wh)-ink.viewY)*H/std::max(1,ink.viewH)};
  }
  bool packEvent(const SDL_Event &e) {
    if (e.type == SDL_WINDOWEVENT && (e.window.event == SDL_WINDOWEVENT_FOCUS_LOST ||
                                      e.window.event == SDL_WINDOWEVENT_MINIMIZED)) {
      packUI.close();
      drillRun.reset();
      floraTool.reset();
      blockGameInput = true;
      return false;
    }
    if (!front.nav.visible)
      return packUI.open;
    if (e.type == SDL_KEYDOWN && !e.key.repeat && e.key.keysym.sym == SDLK_i) {
      if (packUI.open){front.audio.play("packClose");
        packUI.close();}
      else if (!paused){packUI.show();front.audio.setWorld(false);front.audio.tone(620,.06,false,.18);}
      drillRun.reset();
      floraTool.reset();
      blockGameInput = true;
      return true;
    }
    if (!packUI.open)
      return false;
    auto link=cargo::link(cargoContext());
    bool oldShip=packUI.ship;int oldPage=packUI.page;
    packUI.access(link, front.nav.es());
    if(oldShip!=packUI.ship||oldPage!=packUI.page)cancelPackPointer();
    if(e.type==SDL_KEYDOWN)cancelPackPointer();
    if(e.type==SDL_WINDOWEVENT&&(e.window.event==SDL_WINDOWEVENT_SIZE_CHANGED||e.window.event==SDL_WINDOWEVENT_RESIZED||e.window.event==SDL_WINDOWEVENT_HIDDEN))cancelPackPointer();
    if (e.type == SDL_KEYDOWN) {
      int key = e.key.keysym.sym;
      if (key == SDLK_ESCAPE) {
        bool open=packUI.open;packUI.back();if(open&&!packUI.open)front.audio.play("packClose");
        blockGameInput = true;
      } else if (key == SDLK_f && !e.key.repeat) {
        packUI.actions = !packUI.actions;
        packUI.action = 0;
        packUI.note.clear();
      } else if (key == SDLK_h && !e.key.repeat)
        packCommand(200 + (packUI.mode == 3 ? 0 : (packUI.mode + 1) % 3));
      else if (key >= SDLK_1 && key <= SDLK_3)
        packCommand(200 + int(key - SDLK_1));
      else if (key == SDLK_MINUS || key == SDLK_COMMA)
        packCommand(203);
      else if (key == SDLK_EQUALS || key == SDLK_PLUS || key == SDLK_PERIOD)
        packCommand(204);
      else if ((key == SDLK_q || key == SDLK_r) && !e.key.repeat)
        packCommand(key == SDLK_q ? -4 : -5);
      else if (key == SDLK_TAB && !e.key.repeat)
        packCommand(packUI.ship ? -1 : -2);
      else if ((key == SDLK_PAGEUP || key == SDLK_PAGEDOWN) && !e.key.repeat)
        packCommand(-3);
      else if (key == SDLK_RETURN && !e.key.repeat) {
        if (packUI.actions)
          packCommand(300 + packUI.action);
        else
          packCommand(100 + packUI.selected % 16);
      } else if (key == SDLK_LEFT || key == SDLK_RIGHT || key == SDLK_UP || key == SDLK_DOWN) {
        packUI.navigate(key == SDLK_LEFT    ? -1
                        : key == SDLK_RIGHT ? 1
                                            : 0,
                        key == SDLK_UP     ? -1
                        : key == SDLK_DOWN ? 1
                                           : 0);
      }
      syncBag();
    }
    if(e.type==SDL_MOUSEBUTTONDOWN||e.type==SDL_MOUSEBUTTONUP||e.type==SDL_MOUSEMOTION){
      Uint32 owner=e.type==SDL_MOUSEMOTION?e.motion.windowID:e.button.windowID;
      if(owner&&owner!=SDL_GetWindowID(win)){cancelPackPointer();return true;}
      // Controls come from exactly the displayed panel. Rebuild once after opening/view changes.
      if(packUI.controls.empty())packUI.render(inventory,front.nav.es(),&cargoHold,link,access.free());
      auto ui=packUI.pointerLayout(packGeometry());
      auto point=e.type==SDL_MOUSEMOTION?packPoint(e.motion.x,e.motion.y):packPoint(e.button.x,e.button.y);
      if(e.type==SDL_MOUSEBUTTONDOWN&&e.button.button==SDL_BUTTON_LEFT){packUI.pointer.down(0,point,&ui);if(packUI.pointer.hold)packCapture=SDL_CaptureMouse(SDL_TRUE)==0;}
      else if(e.type==SDL_MOUSEMOTION)packUI.pointer.move(0,point,&ui);
      else if(e.type==SDL_MOUSEBUTTONUP&&e.button.button==SDL_BUTTON_LEFT){
        auto result=packUI.pointer.up(0,point,&ui);packCapture=false;SDL_CaptureMouse(SDL_FALSE);
        if(result){
          if(packUI.pointerSlots(inventory,cargoHold,link,*result,front.nav.es())){if(!packUI.cue.empty())front.audio.play(packUI.cue);syncBag();}
          else packCommand(result->key);
        }
      }
    }
    return e.type != SDL_WINDOWEVENT;
  }
  bool bookLive() const { return access.aboard() && access.seated() && !paused && !help && !settings && !packUI.open; }
  bool bookEvent(const SDL_Event&e) {
    // Focus/reveal must reach Frontend even while this modal owns gameplay input.
    if(e.type==SDL_WINDOWEVENT)return false;
    if(!front.nav.visible)return bookUI.open;
    if(!bookUI.open){
      if(!bookLive())return false;
      bool activate=e.type==SDL_KEYDOWN && !e.key.repeat && e.key.keysym.sym==SDLK_k;
      if(e.type==SDL_MOUSEBUTTONDOWN && e.button.button==SDL_BUTTON_LEFT){double x,y;bool held;aim(x,y,held);activate=startup::BookUI::hudRect().contains(x,y);}
      if(!activate)return false;
      bookUI.show(fieldBook);front.audio.setWorld(false);front.audio.play("panel",.60);
    }else if(e.type==SDL_KEYDOWN){
      auto key=e.key.keysym.sym;
      if(key==SDLK_ESCAPE&&!e.key.repeat)bookUI.back();
      else if(key==SDLK_RETURN&&!e.key.repeat)bookUI.choose(fieldBook,bookUI.selected,front.audio);
      else if(key==SDLK_UP)bookUI.move(-1);
      else if(key==SDLK_DOWN)bookUI.move(1);
      else if(key==SDLK_LEFT)bookUI.move(-bookUI.rows);
      else if(key==SDLK_RIGHT)bookUI.move(bookUI.rows);
    }else if(e.type==SDL_MOUSEBUTTONDOWN && e.button.button==SDL_BUTTON_LEFT){double x,y;bool held;aim(x,y,held);for(auto c:bookUI.controls)if(c.box.contains(x,y)){bookUI.command(fieldBook,c.id,front.audio);break;}}
    drillRun.reset();floraTool.reset();blockGameInput=true;
    return e.type!=SDL_WINDOWEVENT;
  }
  void event(const SDL_Event &e) {
    if(e.type==SDL_CONTROLLERDEVICEADDED||e.type==SDL_CONTROLLERDEVICEREMOVED){front.pads.event(e);return;}
    // Poll the selected controller once per fixed step. Raw events never cause a second action.
    if(e.type==SDL_CONTROLLERBUTTONDOWN||e.type==SDL_CONTROLLERBUTTONUP||e.type==SDL_CONTROLLERAXISMOTION)return;
    if(e.type==SDL_FINGERDOWN||e.type==SDL_FINGERUP||e.type==SDL_FINGERMOTION)return;
    if((e.type==SDL_MOUSEMOTION&&e.motion.which==SDL_TOUCH_MOUSEID)||((e.type==SDL_MOUSEBUTTONDOWN||e.type==SDL_MOUSEBUTTONUP)&&e.button.which==SDL_TOUCH_MOUSEID))return;
    if(e.type==SDL_KEYDOWN)controls.activity(pc::Mode::Keys);
    if(e.type==SDL_MOUSEBUTTONDOWN||(e.type==SDL_MOUSEMOTION&&(e.motion.xrel||e.motion.yrel)))controls.activity(pc::Mode::Mouse);
    if(e.type==SDL_WINDOWEVENT&&(e.window.event==SDL_WINDOWEVENT_FOCUS_LOST||e.window.event==SDL_WINDOWEVENT_MINIMIZED||e.window.event==SDL_WINDOWEVENT_FOCUS_GAINED||e.window.event==SDL_WINDOWEVENT_RESTORED)){refreshPadFence=true;inputBarrier();}
    auto before=inputContext();routeEvent(e);if(before!=inputContext())inputBarrier();
  }
  void openGuide() {
    guide.show(controls.mode==pc::Mode::Pad,packUI.open?1:bookUI.open||access.seated()?2:0);
    help=true;
    front.audio.setWorld(false);
    blockGameInput=true;
  }
  bool guideEvent(const SDL_Event &e) {
    if(front.nav.page!=startup::Page::Game || settings)return false;
    if(e.type==SDL_KEYDOWN && !e.key.repeat && e.key.keysym.sym==SDLK_F1 && !help){openGuide();return true;}
    if(!help || e.type==SDL_WINDOWEVENT || e.type==SDL_QUIT)return false;
    if(!front.nav.visible)return true;
    if(e.type==SDL_KEYDOWN){
      auto k=e.key.keysym.sym;
      if(k==SDLK_q && (e.key.keysym.mod&KMOD_CTRL)){running=false;return true;}
      if(e.key.repeat)return true;
      if(k==SDLK_ESCAPE || k==SDLK_F1 || k==SDLK_RETURN)help=false;
      else if(k==SDLK_LEFT || k==SDLK_PAGEUP)guide.move(-1);
      else if(k==SDLK_RIGHT || k==SDLK_PAGEDOWN)guide.move(1);
      else if(k==SDLK_TAB)guide.command(3);
    }else if(e.type==SDL_MOUSEBUTTONDOWN && e.button.button==SDL_BUTTON_LEFT){
      auto p=packPoint(e.button.x,e.button.y);
      for(int i=0;i<4;++i)if(startup::PCGuide::button(i).contains(p.x,p.y)){if(guide.command(i))help=false;break;}
    }
    blockGameInput=true;
    return true;
  }
  bool catalogLive() const {
    return gameInitialized && front.nav.page==startup::Page::Game && front.nav.visible && !paused && !help && !settings && !packUI.open && !bookUI.open && !returnUI.open && !rescue.phase && !blockGameInput && (access.free() || access.seated());
  }
  bool catalogEvent(const SDL_Event &e) {
    if(e.type==SDL_WINDOWEVENT)return false;
    if(e.type==SDL_QUIT || (e.type==SDL_KEYDOWN && (e.key.keysym.sym==SDLK_F11 || (e.key.keysym.sym==SDLK_q && (e.key.keysym.mod&KMOD_CTRL)))))return false;
    if(!front.nav.visible)return catalogConsole.open;
    if(!catalogConsole.open){
      if(!catalogLive())return false;
      bool activate=e.type==SDL_KEYDOWN&&!e.key.repeat&&e.key.keysym.sym==SDLK_m;
      if(e.type==SDL_MOUSEBUTTONDOWN&&e.button.button==SDL_BUTTON_LEFT&&(!e.button.windowID||e.button.windowID==SDL_GetWindowID(win))){auto p=packPoint(e.button.x,e.button.y);activate=survey::Console::hud().contains(p.x,p.y);}
      if(!activate)return false;
      std::vector<std::string> liveUnits;for(auto&r:encounter.robots)liveUnits.push_back(r.id);
      catalogConsole.show(world.seed,catalogueOrigin,liveUnits,encounter.post?(encounter.post->sleeping?survey::ProbeReading::Sleeping:encounter.post->state==2?survey::ProbeReading::Inactive:survey::ProbeReading::Active):survey::ProbeReading::Absent);front.audio.setWorld(false);front.audio.play("panel",.60);
    }else if(e.type==SDL_KEYDOWN){
      auto k=e.key.keysym.sym;
      if((k==SDLK_ESCAPE||k==SDLK_m)&&!e.key.repeat)catalogConsole.command(0);
      else if(k==SDLK_g&&!e.key.repeat)catalogConsole.command(catalogConsole.galaxyView||catalogConsole.remoteView?8:7);
      else if(k==SDLK_c&&!e.key.repeat){auto code=catalogConsole.bearingCode();if(!code.empty())catalogConsole.copyResult(SDL_SetClipboardText(code.c_str())==0,front.nav.es());}
      else if(k==SDLK_r&&!e.key.repeat&&catalogConsole.galaxyView)catalogConsole.command(4);
      else if(k==SDLK_v&&!e.key.repeat&&catalogConsole.galaxyView)catalogConsole.command(5);
      else if(k==SDLK_HOME&&!e.key.repeat&&catalogConsole.galaxyView)catalogConsole.command(10);
      else if(k==SDLK_UP||k==SDLK_LEFT)catalogConsole.command(1);
      else if(k==SDLK_DOWN||k==SDLK_RIGHT)catalogConsole.command(2);
      else if((k==SDLK_RETURN||k==SDLK_TAB)&&!e.key.repeat)catalogConsole.command(3);
      else if(k==SDLK_PAGEUP)catalogConsole.command(4);
      else if(k==SDLK_PAGEDOWN)catalogConsole.command(5);
    }else if(e.type==SDL_MOUSEBUTTONDOWN&&e.button.button==SDL_BUTTON_LEFT){
      if(!e.button.windowID||e.button.windowID==SDL_GetWindowID(win)){auto p=packPoint(e.button.x,e.button.y);if(auto cmd=catalogConsole.hit(p.x,p.y))catalogConsole.command(*cmd);}
    }else if(e.type==SDL_DROPFILE){SDL_free(e.drop.file);
    }else if(e.type==SDL_MOUSEWHEEL)catalogConsole.command(e.wheel.y>0?1:e.wheel.y<0?2:-1);
    drillRun.reset();floraTool.reset();blockGameInput=true;
    return true;
  }
  void routeEvent(const SDL_Event &e) {
    if(e.type==SDL_WINDOWEVENT){if(e.window.event==SDL_WINDOWEVENT_FOCUS_LOST||e.window.event==SDL_WINDOWEVENT_MINIMIZED)front.audio.setVisible(false);else if(e.window.event==SDL_WINDOWEVENT_FOCUS_GAINED||e.window.event==SDL_WINDOWEVENT_RESTORED)front.audio.setVisible(true);}

    if(catalogEvent(e))return;
    if(returnEvent(e))return;
    if(guideEvent(e))return;

    if (front.nav.page == startup::Page::Game && !settings && !help) {
      bool special =
          e.type == SDL_QUIT || (e.type == SDL_KEYDOWN &&
                                 (e.key.keysym.sym == SDLK_F11 ||
                                  (e.key.keysym.sym == SDLK_q && (e.key.keysym.mod & KMOD_CTRL))));
      if (!special && bookEvent(e)) return;
      if (!special && packEvent(e))
        return;
    }
    if(e.type==SDL_MOUSEBUTTONDOWN && e.button.button==SDL_BUTTON_LEFT && front.nav.page==startup::Page::Game && lampButtonVisible()){
      double mx,my;bool held;aim(mx,my,held);
      if(lighting::Button{}.contains(mx,my)){toggleLamp();blockGameInput=true;drillRun.reset();floraTool.reset();return;}
    }
    if(e.type==SDL_MOUSEBUTTONDOWN&&e.button.button==SDL_BUTTON_LEFT&&front.nav.page==startup::Page::Game&&!paused&&!help&&!settings&&!packUI.open&&!bookUI.open&&!returnUI.open&&!catalogConsole.open&&!rescue.phase&&!blockGameInput&&encounter.enabled&&access.free()){
      double x,y;bool h;aim(x,y,h);if(startup::Box{7,78,96,19}.contains(x,y)){toggleWeapon();return;}}
    if(front.nav.page==startup::Page::Game&&paused&&!settings&&!help&&!packUI.open&&!bookUI.open&&!returnUI.open&&!catalogConsole.open){
      if(e.type==SDL_KEYDOWN&&!e.key.repeat){auto k=e.key.keysym.sym;
        if(k==SDLK_UP||k==SDLK_DOWN){pauseIndex=(pauseIndex+(k==SDLK_UP?5:1))%6;return;}
        if(k==SDLK_RETURN){pauseAction(pauseIndex);return;}
      }
      if(e.type==SDL_MOUSEBUTTONDOWN&&e.button.button==SDL_BUTTON_LEFT){double x,y;bool held;aim(x,y,held);for(int i=0;i<6;++i)if(pauseBox(i).contains(x,y)){pauseIndex=i;pauseAction(i);return;}}
    }
    if (front.event(*this, e))
      return;
    if (e.type == SDL_QUIT)
      running = false;
    if (e.type != SDL_KEYDOWN || e.key.repeat)
      return;
    auto key = e.key.keysym.sym;
    if (key == SDLK_q && (e.key.keysym.mod & KMOD_CTRL))
      running = false;
    if (key == SDLK_ESCAPE) {
      if (settings)
        settings = false;
      else if (help)
        help = false;
      else {paused = !paused;if(paused){pauseIndex=0;front.audio.clearEffects();}else front.audio.play("packClose",.56);}
    }
    if (key == SDLK_F1) {
      help = !help;
      settings = false;
    }
    if (key == SDLK_F2) {
      settings = !settings;
      help = false;
    }
    if (key >= SDLK_1 && key <= SDLK_6) {
      config.quality = int(key - SDLK_1);
      saveConfig(config);
      message(std::string("DETALLE: ") + qualities[config.quality].id);
    }
    if (key == SDLK_F6) {
      config.fps = config.fps == 30 ? 60 : 30;
      saveConfig(config);
      message("LIMITE: " + std::to_string(config.fps) + " FPS");
    }
    if (key == SDLK_v && !paused && !help && !settings && !blockGameInput && access.free() && encounter.enabled){toggleWeapon();return;}
    if (key == SDLK_n)
      night = !night;
    if (key == SDLK_t && lampButtonVisible() && !blockGameInput)
      toggleLamp();
    if (key == SDLK_c && !paused && !help && !settings && !blockGameInput) {
      drillRun.reset();
      floraTool.reset();
      if(encounter.enabled&&encounter.post&&encounter.post->atPost(world,player,access.free())){encounter.post->reset(world);encounter.interrupt();blockGameInput=true;message(front.nav.es()?"SONDA REACTIVADA":"PROBE REACTIVATED");}
      else if (access.context(world, player))
        message("ALONDRA: " + access.phase);
      else
        message("ACCESO NO DISPONIBLE / ACCESS UNAVAILABLE");
    }
    if (key == SDLK_r && access.free() && !rescue.phase && !returnUI.open&&!catalogConsole.open) {
      spawn();
      message("EVA RECOLOCADA (CONTROL DE PRUEBA)");
    }
    if (key == SDLK_F11) {
      bool next = !fullscreen;
      if (SDL_SetWindowFullscreen(win, next ? SDL_WINDOW_FULLSCREEN_DESKTOP : 0) == 0) {
        fullscreen = next;
        if (!fullscreen)
          applyResolution(true);
      } else
        message(SDL_GetError());
    }
    if (key == SDLK_F5) {
      try {
        auto meta = snapshot();
        savePrototype(userDir(false) / "slot1.vyn", world, player, bag, &meta);
        message("PROTOTIPO GUARDADO");
      } catch (const std::exception &x) {
        message(x.what());
      }
    }
    if (key == SDLK_F9) {
      try {
        restoreRecord(readPrototype(userDir(false) / "slot1.vyn"));
        message("PROTOTIPO CARGADO");
      } catch (const std::exception &x) {
        message(x.what());
      }
    }
  }
  void aim(double &mx, double &my, bool &held) {
    int x, y, ww, wh, dw, dh;
    Uint32 buttons = SDL_GetMouseState(&x, &y);
    SDL_GetWindowSize(win, &ww, &wh);
    SDL_GL_GetDrawableSize(win, &dw, &dh);
    double dx = x * double(dw) / std::max(1, ww), dy = y * double(dh) / std::max(1, wh);
    mx = (dx - ink.viewX) * W / std::max(1, ink.viewW);
    my = (dy - ink.viewY) * H / std::max(1, ink.viewH);
    held = (buttons & SDL_BUTTON_LMASK) && mx >= 0 && mx < W && my >= 0 && my < H;
  }
  void updateTool(double dt, bool toolHeld, bool pointer, double ax, double ay, double drive) {
    if (!access.free()) {
      drillRun.reset();
      floraTool.reset();
      return;
    }
    if (!toolHeld)
      drillRun.clear();
    auto heatFacet=pointer?heat::facet(world,heatVeins,ax,ay):heat::facet(world,heatVeins,player.x+player.facing*13,player.y-3);
    if(!pointer&&!heatFacet)heatFacet=heat::facet(world,heatVeins,player.x,player.y-2);
    if(!heatFacet&&ioliteVeins){heatFacet=pointer?io::facet(world,*ioliteVeins,ax,ay):io::facet(world,*ioliteVeins,player.x+player.facing*13,player.y-3);if(!pointer&&!heatFacet)heatFacet=io::facet(world,*ioliteVeins,player.x,player.y-2);}
    if(heatFacet)floraTool.reset();
    bool floraOwns = !heatFacet &&
        floraTool.step(world, art.nativeTrees, art.nativePlants, art.forestTrees, art.treeLibrary,
                       player, dt, toolHeld, pointer, ax, ay, drive,
                       !drillRun.target && !drillRun.last && !drillRun.stopped, drillRun.swing);
    if (floraOwns) {
      drillRun.clear();
      toolSound.step(floraTool.firing,dt,front.audio);
      if (floraTool.completed) {
        const auto target = *floraTool.completed;
        auto loot = target.tree ? ecology::chop(art.nativeTrees.at(target.index), inventory,
                                                player.onGround, floraRandom)
                                : ecology::collect(art.nativePlants.at(target.index), inventory);
        if(loot.changed){if(target.tree){front.audio.tone(180,.12,false,.22,false,6);front.audio.tone(120,.16,false,.18,false,6);}else front.audio.tone(520,.06,true,.14,false,6);}
        syncBag();
        if (!loot.changed)
          message("TALA: NECESITAS PISAR SUELO / STAND ON GROUND");
        else if (!(loot.wood + loot.seeds + loot.fiber + loot.crystal))
          message("SIN BOTIN: MOCHILA LLENA / NO LOOT: BACKPACK FULL");
        else
          message("RECOGIDO / COLLECTED: " + std::to_string(loot.wood) + " MADERA, " +
                  std::to_string(loot.seeds) + " SEMILLAS, " + std::to_string(loot.fiber) +
                  " FIBRA, " + std::to_string(loot.crystal) + " CRISTAL");
      }
    } else {
      auto result = drillRun.step(
          world, player, dt, toolHeld, pointer, ax, ay, drive,
          [&](int, int, int tile) { return inventory.room(minedItem(tile)) >= drillYield(tile); }, controls.mode==pc::Mode::Pad,heatFacet);
      toolSound.step(drillRun.firing,dt,front.audio);
      if (toolHeld) {
        if (drillRun.stopped && drillRun.ray &&
            inventory.room(minedItem(drillRun.ray->tile)) < drillYield(drillRun.ray->tile) &&
            bagNoticeCooldown <= 0) {
          message("MOCHILA LLENA / BACKPACK FULL");
          front.audio.play("deny");
          bagNoticeCooldown = 2.5;
        }
      }
      if (result) {
        int tile = mineToInventory(world, inventory, *result, drillYield(result->tile));
        if (tile) {
          int soundItem=minedItem(tile);
          front.audio.play(sound::mineralCue(tile,Inventory::item(soundItem)?items::catalog[soundItem].id:""),.94);
          surfaceWater.frost.terrain(surfaceWater,world,wrapi(result->x,world.cols),result->y);
          water::openedLiquids(world,surfaceWater,surfaceLava,result->y*world.cols+wrapi(result->x,world.cols));surfaceWater.frost.sync(surfaceWater,world);
          art.edit(result->x, result->y);
          ecology::undermine(world, art.nativeTrees, art.nativePlants, inventory, result->x,
                             result->y);
          syncBag();
          mined++;
          const auto &q = qualities[config.quality];
          int n = int(12 * q.particles);
          for (int i = 0; i < n && int(particles.size()) < q.maxParticles; ++i)
            particles.push_back({result->x * 16. + 8, result->y * 16. + 8, (rng.next() - .5) * 45,
                                 -15 - rng.next() * 40, .3 + rng.next() * .4});
        } else
          drillRun.stopped = true;
      }
    }
  }
  static startup::Box pauseBox(int i){return {139,69+i*24,202,23};}
  void pauseAction(int i){
    if(i==0){paused=false;front.audio.play("packClose",.56);}
    else if(i==1)front.openSlots(true,startup::Page::Game);
    else if(i==2)front.openSlots(false,startup::Page::Game);
    else if(i==3)front.openSettings(*this);
    else if(i==4)openGuide();
    else if(i==5){SDL_Event e{};e.type=SDL_KEYDOWN;e.key.keysym.sym=SDLK_F10;routeEvent(e);}
    blockGameInput=true;
  }
  void padKey(SDL_Keycode key){SDL_Event e{};e.type=SDL_KEYDOWN;e.key.keysym.sym=key;routeEvent(e);}
  void padButton(int b,bool down){
    if(front.nav.page!=startup::Page::Game||settings){
      static constexpr int map[17]={SDL_CONTROLLER_BUTTON_A,SDL_CONTROLLER_BUTTON_B,SDL_CONTROLLER_BUTTON_X,SDL_CONTROLLER_BUTTON_Y,SDL_CONTROLLER_BUTTON_LEFTSHOULDER,SDL_CONTROLLER_BUTTON_RIGHTSHOULDER,-1,-1,SDL_CONTROLLER_BUTTON_BACK,SDL_CONTROLLER_BUTTON_START,SDL_CONTROLLER_BUTTON_LEFTSTICK,SDL_CONTROLLER_BUTTON_RIGHTSTICK,SDL_CONTROLLER_BUTTON_DPAD_UP,SDL_CONTROLLER_BUTTON_DPAD_DOWN,SDL_CONTROLLER_BUTTON_DPAD_LEFT,SDL_CONTROLLER_BUTTON_DPAD_RIGHT,SDL_CONTROLLER_BUTTON_GUIDE};
      if(map[b]>=0){SDL_Event e{};e.type=down?SDL_CONTROLLERBUTTONDOWN:SDL_CONTROLLERBUTTONUP;e.cbutton.button=Uint8(map[b]);front.event(*this,e);}return;
    }
    if(!down)return;
    if(catalogConsole.open){if(b==2)padKey(catalogConsole.galaxyView?SDLK_c:SDLK_g);else if(b==8)padKey(SDLK_g);else if(b==0)padKey(SDLK_TAB);else if(b==1||b==3||b==9)padKey(SDLK_ESCAPE);else if(b==4)padKey(SDLK_PAGEUP);else if(b==5)padKey(SDLK_PAGEDOWN);return;}
    if(returnUI.open){if(b==0)padKey(SDLK_RETURN);if(b==1||b==9)padKey(SDLK_ESCAPE);return;}
    if(packUI.open&&b==11){padKey(SDLK_l);return;}
    if(help){if(b==0||b==1||b==9)padKey(SDLK_ESCAPE);else if(b==4)padKey(SDLK_LEFT);else if(b==5)padKey(SDLK_RIGHT);else if(b==3)padKey(SDLK_TAB);return;}
    if(bookUI.open){if(b==0)padKey(SDLK_RETURN);if(b==1||b==9)padKey(SDLK_ESCAPE);return;}
    if(packUI.open){
      if(b==8)padKey(SDLK_i);else if(b==1||b==9)padKey(SDLK_ESCAPE);else if(b==0)padKey(SDLK_RETURN);else if(b==2)padKey(SDLK_f);else if(b==3)padKey(SDLK_h);else if(b==4)padKey(SDLK_q);else if(b==5)padKey(SDLK_r);else if(b==6)padKey(SDLK_COMMA);else if(b==7)padKey(SDLK_PERIOD);return;
    }
    if(paused){if(b==0)padKey(SDLK_RETURN);else if(b==1||b==9)padKey(SDLK_ESCAPE);return;}
    if(b==3){padKey(SDLK_m);return;}
    if(b==9)padKey(SDLK_ESCAPE);else if(b==8)padKey(SDLK_i);else if(b==10)padKey(SDLK_k);
    else if(b==2&&!blockGameInput)padKey(SDLK_c);else if(b==11)padKey(SDLK_t);
    else if(b==0&&!blockGameInput)padJump=true;
    else if(b==4||b==5){config.zoom=clamp(jr(config.zoom*(b==5?1.25:.8)),75,180);saveConfig(config);syncView();}
    else if(b==6&&!blockGameInput)padKey(SDLK_v);
    // Reference catalogue only; orbital navigation and takeoff remain unbound.
  }
  void samplePad(double dt){
    if(packCapture&&(!packUI.pointer.hold||!(SDL_GetWindowFlags(win)&SDL_WINDOW_MOUSE_CAPTURE)))cancelPackPointer();
    auto before=inputContext();controls.begin(front.pads.read(),dt);
    if(!front.nav.visible){controls.requireRelease();return;}
    // SDL may suppress physical state in background: fence again after its first visible poll.
    if(refreshPadFence){refreshPadFence=false;controls.requireRelease();return;}
    if(packUI.pointer.hold&&controls.mode==pc::Mode::Pad)cancelPackPointer();
    if(controls.lost){cancelPackPointer();drillRun.reset();floraTool.reset();padJump=false;front.holding=0;front.nav.hold=0;
      if(front.nav.page==startup::Page::Game&&!settings){if(packUI.open){packUI.pending=packUI.pendingId=-1;packUI.actions=false;}else{bookUI.close();catalogConsole.close();paused=true;pauseIndex=0;front.audio.clearEffects();}}
      message("MANDO DESCONECTADO / CONTROLLER DISCONNECTED");
    }
    bool menu=front.nav.page!=startup::Page::Game||settings||help||paused||packUI.open||bookUI.open||returnUI.open||catalogConsole.open;
    // D-pad and stick share original menuAxis repeat, not duplicate raw button edges.
    if(menu&&controls.nav){int b=controls.nav==-1?14:controls.nav==1?15:controls.nav==-2?12:13;
      if(front.nav.page!=startup::Page::Game||settings)padButton(b,true);else padKey(b==14?SDLK_LEFT:b==15?SDLK_RIGHT:b==12?SDLK_UP:SDLK_DOWN);
    }
    for(int b=0;b<17&&before==inputContext();++b)if(b<12||b==16){if(controls.edges[b])padButton(b,true);if(controls.released[b])padButton(b,false);}
    if(before!=inputContext())inputBarrier();
    if(menu||before!=inputContext())controls.resetJet();
  }
  IceBreak iceBreaker(){return [&](double x,double y,double w,double apex){bool broke=surfaceWater.frost.breakUnder(surfaceWater,world,x,y,w,apex);if(broke)surfaceWater.frost.sync(surfaceWater,world);return broke;};}
  recovery::Context returnContext()const{return {world,surfaceWater,crust,ship::foot(world,access.x),ship::footY(world,access.x),player.h,&surfaceLava};}
  std::vector<uint64_t> nearReturns()const{std::vector<uint64_t>a;for(const auto&q:rescue.rows)if(returnContext().reachable(player,q,access.free()))a.push_back(q.id);return a;}
  void resetRescueInput(){cancelPackPointer();controls.requireRelease();blockGameInput=true;drillRun.reset();floraTool.reset();toolSound.reset(world.seed);padJump=false;front.holding=0;front.audio.driveJet(false,false);}
  void closeReturnUI(){bool back=returnUI.fromPack;returnUI={};if(back)packUI.open=true;resetRescueInput();}
  void returnAction(int action){
    if(action<0){returnUI.nav(rescue,returnContext(),player,action==-1?-1:1);return;}
    if((returnUI.box&&action==1)||(!returnUI.box&&action==2)){closeReturnUI();return;}
    if(!returnUI.box){rescue.selected=action?0:returnUI.id;front.audio.play("detent",.53);return;}
    int result=recovery::collect(rescue,inventory,returnContext(),player,returnUI.id,access.free());if(!result){syncBag();front.audio.play("returnLatch",.66);message(front.nav.es()?"CARGA RECUPERADA":"LOAD RECOVERED");closeReturnUI();}else if(result<0)closeReturnUI();else{returnUI.notice=result;front.audio.play("deny",.5);}
  }
  bool returnEvent(const SDL_Event&e){
    if(front.nav.page!=startup::Page::Game||settings||help||e.type==SDL_WINDOWEVENT)return false;
    if(!front.nav.visible&&e.type!=SDL_QUIT)return false;
    bool special=e.type==SDL_QUIT||(e.type==SDL_KEYDOWN&&(e.key.keysym.sym==SDLK_F5||e.key.keysym.sym==SDLK_F9||e.key.keysym.sym==SDLK_F11||(e.key.keysym.sym==SDLK_q&&(e.key.keysym.mod&KMOD_CTRL))));
    if(returnUI.open){if(special)return false;if(e.type==SDL_KEYDOWN){auto k=e.key.keysym.sym;if(k==SDLK_ESCAPE){closeReturnUI();return true;}if(k==SDLK_LEFT||k==SDLK_RIGHT||k==SDLK_UP||k==SDLK_DOWN)returnUI.nav(rescue,returnContext(),player,k==SDLK_LEFT?-1:k==SDLK_RIGHT?1:k==SDLK_UP?-2:2);if(k==SDLK_RETURN&&!e.key.repeat)returnAction(returnUI.focus);}if(e.type==SDL_MOUSEBUTTONDOWN&&e.button.button==SDL_BUTTON_LEFT){double x,y;bool held;aim(x,y,held);for(auto [id,b]:returnUI.buttons)if(b.contains(x,y)){returnAction(id);break;}}return true;}
    if(rescue.phase&&!special){if(e.type==SDL_KEYDOWN&&e.key.keysym.sym==SDLK_ESCAPE)return false;return true;}
    if(e.type==SDL_KEYDOWN&&!e.key.repeat&&!paused){auto k=e.key.keysym.sym;
      if(k==SDLK_l&&packUI.open&&!packUI.ship&&!rescue.rows.empty()){bool from=true;cancelPackPointer();packUI.close();returnUI.show(rescue,false);returnUI.fromPack=from;resetRescueInput();front.audio.play("panel",.55);return true;}
      if(k==SDLK_c&&!packUI.open&&!bookUI.open&&!blockGameInput){auto rows=nearReturns();if(!rows.empty()){uint64_t id=std::find(rows.begin(),rows.end(),rescue.selected)!=rows.end()?rescue.selected:rows.back();int missing=rows.size()==1?recovery::collect(rescue,inventory,returnContext(),player,id,true):0;if(rows.size()==1&&!missing){syncBag();front.audio.play("returnLatch",.66);resetRescueInput();}else{returnUI.show(rescue,true,rows);returnUI.notice=missing;resetRescueInput();front.audio.play("panel",.58);}return true;}}
    }
    if(e.type==SDL_MOUSEBUTTONDOWN&&e.button.button==SDL_BUTTON_LEFT&&packUI.open&&!rescue.rows.empty()){double x,y;bool h;aim(x,y,h);if(startup::Box{318,7,82,16}.contains(x,y)){cancelPackPointer();packUI.close();returnUI.show(rescue,false);returnUI.fromPack=true;resetRescueInput();return true;}}
    return false;
  }
  void stepRescue(double dt){rescue.time+=dt;if(rescue.phase==1&&rescue.time+1e-9>=1.3){auto c=returnContext();double x=wrap(c.doorX-12,world.width()),y=actorSurface(world,x-8,x+8),level=clamp(c.doorY,access.y-64,access.y+48);if(std::abs(y-level)>40||!c.safe({x,y},true)){auto shore=c.shore({c.doorX,level},true);if(shore)x=shore->x;}
      access.enter("outside");access.pilot=0;access.hatch=access.ramp=1;player.putOnSurface(world,x);thermalContact.in=false;thermalMarks={};encounter.clear();encounter.interrupt();encounter.shield={};vital.health=100;vital.fall=player.y;player.fuel=100;player.vx=player.vy=player.air=player.fly=player.crouch=player.walk=player.impact=player.power=player.prep=player.land=player.buffer=0;player.jetLatch=false;cameraX=wrap(player.x-view().width()/2,world.width());cameraY=player.y-view().followY();art.haveHorizon=false;rescue.phase=2;rescue.time=std::max(0.,rescue.time-1.3);front.audio.play("linkPair",.72);
    }if(rescue.phase==2&&rescue.time+1e-9>=.8){rescue.phase=0;rescue.time=0;vital.grace=3;resetRescueInput();message(front.nav.es()?"SEÑAL RESTABLECIDA / LLAVE EN MOCHILA":"SIGNAL RESTORED / KEY IN BACKPACK");}}
  void drawReturns(){auto rect=[&](double x,double y,double w,double h,const char*c){ink.rect(x,y,w,h,SceneArt::color(startup::rgb(c)));};for(const auto&q:rescue.rows)if(q.anchor){double x=view().width()/2+wrapDelta(cameraX+view().width()/2,q.anchor->x,world.width()),y=q.anchor->y-cameraY;if(x>-16&&x<view().width()+16&&y>-2&&y<view().height()+20)recovery::caseArt(x,y,rect);}if(rescue.echo&&rescue.echo->anchor){auto p=*rescue.echo->anchor;recovery::caseArt(view().width()/2+wrapDelta(cameraX+view().width()/2,p.x,world.width()),p.y-cameraY,[&](double x,double y,double w,double h,const char*c){ink.rect(x,y,w,h,SceneArt::color(startup::rgb(c),1-rescue.echoTime/.62));});}}
  void drawReturnHUD(){
    if(front.nav.page!=startup::Page::Game)return;
    if(vital.enabled){ink.rect(395,45,72,2,SceneArt::color(startup::rgb("#182e39")));ink.rect(395,45,72*vital.health/100,2,SceneArt::color(startup::rgb(vital.health<30?"#db8170":"#9edec8")));ink.text("EVA "+std::to_string(int(std::round(vital.health))),395,34,SceneArt::color(startup::rgb("#e7e1c7")));}
    if(packUI.open&&!rescue.rows.empty()){ink.rect(318,7,82,16,SceneArt::color(startup::rgb("#263b42")));ink.text(front.nav.es()?"L: LLAVES":"L: KEYS",322,12,SceneArt::color(startup::rgb("#a6e2d9")));}
    if(encounter.enabled){
      ink.rect(395,49,72,2,SceneArt::color(startup::rgb("#182e39")));ink.rect(395,49,72*encounter.shield.value/100,2,SceneArt::color(startup::rgb("#9cbfe6")));
      if(access.free()&&!paused&&!help&&!settings&&!packUI.open&&!bookUI.open&&!returnUI.open&&!catalogConsole.open){
        ink.rect(7,78,96,14,Color{.04f,.085f,.11f,.9f});ink.text(encounter.unit.fire?"V / FIRE":"V / DRILL",11,81,SceneArt::color(startup::rgb("#e7e1c7")));
        if(encounter.unit.fire)for(int i=0;i<8;i++)ink.rect(11+i*10,94,8,3,SceneArt::color(startup::rgb(i<encounter.unit.bars()?(encounter.unit.lock?"#e1814c":"#ffd582"):"#374957")));
        if(encounter.post&&encounter.post->state==1)ink.text(front.nav.es()?"SONDA / PULSO":"PROBE / PULSE",180,55,SceneArt::color(startup::rgb("#efb4cf")));
      }
    }
    if(auto q=rescue.get(rescue.selected);q&&!paused&&!returnUI.open&&!catalogConsole.open&&!packUI.open){std::string tag="LR-"+std::to_string(q->id)+" / ";if(q->anchor){double dx=wrapDelta(player.x,q->anchor->x,world.width()),dy=q->anchor->y-player.y;tag+=(dx<-8?"W ":dx>8?"E ":"")+std::to_string(int(std::floor(std::hypot(dx,dy)/16+.5)))+" / "+std::to_string(int(returnContext().depth(*q->anchor)));}else tag+=front.nav.es()?"BUSCANDO APOYO":"SEEKING SUPPORT";ink.rect(8,61,std::min(460,int(tag.size()*6+8)),12,Color{.04f,.085f,.11f,.86f});ink.text(tag,12,64,SceneArt::color(startup::rgb("#99e3db")));}
    if(rescue.phase){ink.rect(0,0,W,H,Color{.04f,.085f,.11f,.65f});ink.rect(130,110,220,45,SceneArt::color(startup::rgb("#102026")));ink.text(rescue.phase==1?(front.nav.es()?"EVA-01 / SEÑAL PERDIDA":"EVA-01 / SIGNAL LOST"):(front.nav.es()?"SINCRONIZANDO EVA":"SYNCING EVA"),142,121,SceneArt::color(startup::rgb("#f1e6c8")));ink.rect(142,144,196*(rescue.phase==1?1-rescue.time/1.3:rescue.time/.8),2,SceneArt::color(startup::rgb("#99e3db")));}
  }

  void growTrees(double dt) {
    for (auto i : cultivation::grow(art.nativeTrees, dt))
      art.invalidateTree(ink, i);
  }
  void toggleWeapon(){encounter.unit.toggle();padFireAim.reset();drillRun.reset();floraTool.reset();front.audio.tone(encounter.unit.fire?665:440,.055,true,.12,false,6);}
  struct FireAim{eva::Point hand,tip;};
  FireAim fireAim(){
    auto medium=water::sampleLiquids(world,surfaceWater,surfaceLava,player,access.aboard());auto pose=scorch::pose(player,medium,0);
    double x=view().width()/2+wrapDelta(cameraX+view().width()/2,player.x,world.width()),y=player.y-cameraY;
    auto grip=eva::grip(pose,x,y);double dx=player.facing,dy=0;
    if(controls.mode==pc::Mode::Pad){double px=controls.sample.axes[2],py=controls.sample.axes[3],n=std::hypot(px,py);if(n>.22)padFireAim=std::array<double,2>{px/n,py/n};if(padFireAim){dx=(*padFireAim)[0];dy=(*padFireAim)[1];}}
    else{padFireAim.reset();double mx,my;bool held;aim(mx,my,held);mx=view().worldX(mx);my=view().worldY(my);dx=mx-x;if(std::abs(dx)>.8)player.facing=combat::sign(dx);pose.direction=player.facing;grip=eva::grip(pose,x,y);dx=(mx-grip[0])*player.facing<0?0:mx-grip[0];dy=my-grip[1];}
    if(std::abs(dx)>.001){player.facing=combat::sign(dx);}
    pose.direction=player.facing;grip=eva::grip(pose,x,y);
    double raw=std::atan2(dy,std::abs(dx));eva::Point hand{wrap(cameraX+grip[0],world.width()),cameraY+grip[1]};
    if(controls.mode==pc::Mode::Pad)raw=combat::aimTargets(raw,player.facing,hand[0],hand[1],encounter,world,{cameraX,cameraY,view().width(),view().height()},ship::foot(world,access.x));
    encounter.unit.angle=combat::barrel(raw);auto tip=tool::tip(tool::weapon(encounter.unit.angle,encounter.unit.appearance()),grip,player.facing);
    return {hand,{wrap(cameraX+tip[0],world.width()),cameraY+tip[1]}};
  }
  void stepCombat(double dt){if(!encounter.enabled)return;
    int pw=encounter.patrolWarnings,dp=encounter.dronePulses,wp=encounter.wheelPulses;
    int warn=encounter.warnings,pulse=encounter.pulses,kill=encounter.kills,hit=encounter.hits,wall=encounter.walls,pick=encounter.pickups;double oldShield=encounter.shield.value;
    encounter.step(world,player,vital,inventory,dt,access.free(),{cameraX,cameraY,view().width(),view().height()},ship::foot(world,access.x));
    if(encounter.warnings-warn>encounter.patrolWarnings-pw)front.audio.tone(768,.15,true,.13,false,6);
    if(encounter.patrolWarnings>pw)front.audio.tone(690,.09,true,.1,false,6);
    if(encounter.pulses-pulse>encounter.dronePulses-dp+encounter.wheelPulses-wp)front.audio.tone(278,.1,false,.13,false,6);
    if(encounter.dronePulses>dp)front.audio.tone(266,.09,false,.12,false,6);
    if(encounter.wheelPulses>wp)front.audio.tone(394,.12,true,.16,false,6);
    if(encounter.kills>kill){message(front.nav.es()?"UNIDAD INACTIVA":"UNIT INACTIVE");front.audio.tone(96,.18,false,.22,false,6);}
    if(encounter.hits>hit)front.audio.tone(530,.07,true,.12,false,6);
    if(encounter.walls>wall)front.audio.tone(390,.05,false,.12,false,6);
    if(encounter.pickups>pick){syncBag();front.audio.tone(535,.08,true,.13,false,6);}
    if(encounter.suitHit)front.audio.tone(oldShield>0?650:175,.1,true,.18,false,6);
    auto&u=encounter.unit;bool armed=access.free()&&u.fire&&vital.health>0;const Uint8*k=SDL_GetKeyboardState(nullptr);bool held=(SDL_GetMouseState(nullptr,nullptr)&SDL_BUTTON_LMASK)||k[SDL_SCANCODE_X]||k[SDL_SCANCODE_L]||controls.sample.buttons[7];
    if(!access.free()){u.interrupt();}
    if(access.free()&&!held)u.waitRelease=false;
    auto aim=armed?fireAim():FireAim{};bool locked=u.lock>0;
    if(u.step(dt,armed&&held&&!u.waitRelease)&&armed){encounter.shoot(world,aim.hand[0],aim.hand[1],aim.tip[0],aim.tip[1],player.facing,u.angle);front.audio.tone(315,.047,true,.16,false,6);if(u.lock)front.audio.tone(157,.12,false,.065,false,6);}
    if(locked&&!u.lock)front.audio.tone(740,.07,true,.15,false,6);
  }
  void step(double dt, bool jump, bool demo) {
    samplePad(dt);
// BEGIN86
    if(front.expeditionRequested)return;
// END86
    bool jumpNow=jump||padJump;padJump=false;
    stepGame(dt,jumpNow,demo);
    if(front.nav.page==startup::Page::Game && front.nav.visible)
      fieldBook.step(inventory,cargoHold,dt,!help&&!settings&&!paused&&!packUI.open&&!bookUI.open&&!returnUI.open&&!catalogConsole.open,front.audio);
  }
  void stepGame(double dt, bool jump, bool demo) {
    front.audio.setVisible(front.nav.visible);
    bool audible=front.nav.page==startup::Page::Game && front.nav.visible &&
       !help && !settings && !paused && !packUI.open && !bookUI.open && !returnUI.open&&!catalogConsole.open && !rescue.phase && !blockGameInput;
    if(!audible){wildlifeSound.reset();accessSound.reset();}
    if(!audible && soundWasOpen)fieldSound.reset(world.seed);
    soundWasOpen=audible;
    front.audio.setWorld(audible);
    if(gameInitialized&&!audible)lightRig.step(lighting::nightSurface(hour()),dt,false,0,0,access.free(),front.audio);
    if (front.nav.page != startup::Page::Game) {
      return;
    }
    if (!front.nav.visible)
      return;
    noticeLife = std::max(0., noticeLife - dt);
    if (help || settings || paused || packUI.open || bookUI.open || returnUI.open || catalogConsole.open) {
      encounter.interrupt();
      drillRun.reset();
      floraTool.reset();
      return;
    }
    syncView();
    if(rescue.phase){clock+=dt;played+=dt;stepRescue(dt);return;}
    if (blockGameInput) {
      const Uint8 *held = SDL_GetKeyboardState(nullptr);
      if (!(SDL_GetMouseState(nullptr, nullptr) & SDL_BUTTON_LMASK) && !held[SDL_SCANCODE_SPACE] &&
          !held[SDL_SCANCODE_E] && !held[SDL_SCANCODE_W] && !held[SDL_SCANCODE_A] &&
          !held[SDL_SCANCODE_D] && !held[SDL_SCANCODE_UP] && !held[SDL_SCANCODE_LEFT] &&
          !held[SDL_SCANCODE_RIGHT] && !held[SDL_SCANCODE_C])
        blockGameInput = false;
      return;
    }
    bagNoticeCooldown = std::max(0., bagNoticeCooldown - dt);
    clock += dt;
    played += dt;
    if(encounter.enabled)encounter.shield.service(dt);
    if(vital.grace>0)vital.grace=std::max(0.,vital.grace-dt);
    const Uint8 *k = SDL_GetKeyboardState(nullptr);
    double drive = (k[SDL_SCANCODE_D] || k[SDL_SCANCODE_RIGHT] ? 1. : 0) -
                   (k[SDL_SCANCODE_A] || k[SDL_SCANCODE_LEFT] ? 1. : 0);
    drive=controls.moveX(drive);
    double thrust=controls.thrust(dt,k[SDL_SCANCODE_W]||k[SDL_SCANCODE_UP],k[SDL_SCANCODE_S]||k[SDL_SCANCODE_DOWN]);
    if (demo) {
      drive = clock < 1 ? 1 : clock < 2 ? -1 : 0;
      thrust = clock > 2 && clock < 2.5;
    }
    double mx, my;
    bool held;
    aim(mx, my, held);
    bool keyboard = k[SDL_SCANCODE_E] && !(SDL_GetMouseState(nullptr, nullptr) & SDL_BUTTON_LMASK);
    bool pointer = !keyboard;
    double ax = pointer ? wrap(cameraX + view().worldX(mx), world.width())
                        : wrap(player.x + player.facing * 1.25 * TILE, world.width());
    double ay = pointer ? cameraY + view().worldY(my) : player.y - TILE * .5;
    if(controls.mode==pc::Mode::Pad){controls.aim(dt,player.facing);pointer=true;ax=wrap(player.x+controls.cursorX,world.width());ay=player.y+controls.cursorY;held=held||controls.sample.buttons[7];}
    else controls.cursor=false;
    trail.step(world,dt);actorFX.step(world,dt);player.events={};
    if (!access.free()) {
      drillRun.reset();
      floraTool.reset();
      access.step(world, player, dt,water::sampleLiquids(world,surfaceWater,surfaceLava,player,access.aboard()),iceBreaker());
    } else {
      if(encounter.enabled&&encounter.unit.fire){drillRun.reset();floraTool.reset();}
      else updateTool(dt, held || keyboard, pointer, ax, ay, drive);
      double axis=-thrust;if(k[SDL_SCANCODE_S]||k[SDL_SCANCODE_DOWN])axis=1;
      if(controls.mode==pc::Mode::Pad){axis=std::abs(controls.sample.axes[1])>.18?controls.sample.axes[1]:0;axis=clamp(axis+controls.sample.buttons[13]-controls.sample.buttons[12],-1.,1.);}
      player.step(world, dt, drive, jump, thrust,std::nullopt,water::sampleLiquids(world,surfaceWater,surfaceLava,player),axis,player.fallStartY,iceBreaker());
      access.clock += dt;
      access.elapsed += dt;
      access.y = ship::floor(world, access.x);
      access.fuel = std::min(100., access.fuel + 20 * dt);
      if (player.onGround)
        player.fallStartY = player.y;
    }
    {
      const auto &e=player.events;
      if(e.iceBreak)front.audio.play("mineIce",.72);
      if(e.jump){if(!water::sampleLiquids(world,surfaceWater,surfaceLava,player).fill)actorFX.dust(player.x,player.y,7,19);front.audio.play("jump",.82);}
      if(e.land){if(!water::sampleLiquids(world,surfaceWater,surfaceLava,player).fill)actorFX.dust(player.x,player.y,6+int(std::floor(player.impact*9)),16+18*player.impact);
        if(!vital.enabled||!recovery::Vital::damage(std::max(0.,player.y-(player.events.fallReset?player.events.fallY:vital.fall))))front.audio.play("land",.39+.60*player.impact);}
      if(e.foot)actorFX.dust(player.x+player.facing*4,player.y,2,9);
      if(e.boot){
        trail.stamp(world,player.x,player.y,player.facing,e.side);
        int tile=0,row=int(std::floor((player.y+.08)/TILE));
        for(int off:{4,0,-5}){tile=world.at(int(std::floor((player.x+off*player.facing)/TILE)),row);if(tile)break;}
        front.audio.play(sound::bootCue(tile),.69,e.side&1?.075:-.075,e.side&1?1.02:.98);
      }
      if(access.free()&&player.power)actorFX.jet(player.x-player.facing*11*.8,player.y-4*.8,player.vx,player.power,dt);
    }
    water::stepLiquids(world,surfaceWater,surfaceLava);surfaceWater.frost.step(surfaceWater,world,&player,access.aboard());surfaceWater.frost.sync(surfaceWater,world);
    auto thermal=water::sampleLiquids(world,surfaceWater,surfaceLava,player,access.aboard());
    if(thermalContact.step(vital,thermal,dt,access.aboard())){message(front.nav.es()?"CONTACTO CON LAVA":"LAVA CONTACT");front.audio.tone(178,.11,true,.26,false,6);}
    auto thermalPose=scorch::pose(player,thermal,access.free()?drillRun.swing:0);auto thermalRig=eva::plates(thermalPose,.8*player.evaScale);
    scorch::step(thermalMarks,surfaceLava,player,dt,thermal.hot?&thermalRig:nullptr,access.aboard());
    stepCombat(dt);
    if(vital.enabled){if(player.events.fallReset)vital.fall=player.events.fallY;
      if(player.events.land){int n=vital.hit(std::max(0.,player.y-vital.fall));if(n&&encounter.enabled&&!vital.grace)encounter.shield.delay=4;if(n)message("EVA / "+std::to_string(n)+(front.nav.es()?" DAÑO POR CAÍDA":" FALL DAMAGE"));}if(player.onGround)vital.fall=player.y;
      if(vital.health<=0&&!access.aboard()){if(recovery::seal(rescue,inventory,returnContext(),player)){syncBag();encounter.clear();encounter.interrupt();resetRescueInput();front.audio.play("radioCut",.68);}}
    }
    recovery::maintain(rescue,returnContext(),dt);
    front.audio.driveJet(access.free()?player.power:0,player.jetLatch);
    // Follow using wrapped horizontal displacement; no jump when crossing the planet seam.
    cameraX +=
        wrapDelta(cameraX + view().width() / 2, player.x, world.width()) * (1 - std::exp(-7 * dt));
    cameraX = wrap(cameraX, world.width());
    cameraY += (player.y - view().followY() - cameraY) * (1 - std::exp(-6 * dt));
    cameraY = clamp(cameraY, 0., world.height() - view().height());
    lightRig.step(lighting::nightSurface(hour()),dt,true,wrapDelta(player.x,access.x,world.width()),player.y-access.y,access.free(),front.audio);
    growTrees(dt);
    weather.step(world, dt, cameraX, cameraY,
                 weather::fromVisual(art.strata.mixAt(access.aboard() ? access.x : player.x)),
                 qualities[config.quality].maxParticles);
    prairieLife.step(world,art.nativeBiomes,art.nativePlants,dt,access.aboard()?access.x:player.x,access.aboard()?access.y:player.y,view().width(),view().height(),access.x,true,
      access.free()?std::optional<prairie::Eye>(prairie::Eye{player.x,player.y-player.h*.45}):std::nullopt,
      prairie::Weather{weather.kind==weather::Rain&&weather.active,weather.kind==weather::Rain?weather.intensity:0},player.power,encounter.unit.flash>0);
    {double left=weather.next-weather.t;bool rain=weather.kind==weather::Rain;
    sailLife.step(world,art.nativeBiomes,art.nativeTrees,sailHabitat,art.treeLibrary,
      sail::Weather{rain&&!weather.active&&left>=0&&left<=4,rain&&weather.active,rain?weather.intensity:0},
      access.free()?std::optional<prairie::Eye>(prairie::Eye{player.x,player.y-player.h*.45}):std::nullopt,
      sail::Base{access.x,true,std::nullopt},dt);}
    if(front.audio.usableWorld()){
      wildlifeSound.step(world,prairieLife,sailLife,access.free(),true,sound::Listener{access.aboard()?access.x:player.x,access.aboard()?access.y:player.y,access.aboard()?0:player.h},front.audio);
      accessSound.update(access,player,front.audio);
    }else{wildlifeSound.reset();accessSound.reset();}
    double crewX=access.aboard()?access.x:player.x,crewY=access.aboard()?access.y:player.y;
    double sky=clamp(1-std::max(0.,crewY-world.surface[int(std::floor(wrap(crewX,world.width())/TILE))]-14)/82,0.,1.)*(access.aboard()?.22:1.);
    double soon=weather.active?clamp(1-weather.t/4,0.,1.):clamp(1-(weather.next-weather.t)/4,0.,1.);
    fieldSound.step(dt,sky,std::abs(weather.wind)/38,std::max(soon,weather.intensity),weather.intensity,
                    weather::blend(weather::fromVisual(art.strata.mixAt(crewX))).kind,front.audio);
    art.updateHorizon(cameraX, cameraY, dt);
    drillRun.finish(dt);
    for (auto &p : particles) {
      p.life -= dt;
      p.vy += 70 * dt;
      p.x += p.vx * dt;
      p.y += p.vy * dt;
    }
    particles.erase(std::remove_if(particles.begin(), particles.end(),
                                   [](const Particle &p) { return p.life <= 0; }),
                    particles.end());
  }
  double hour() const {
    return night ? 0 : wrap(12 + clock / 60, 24.);
  }
  void background() {
    const auto &q = qualities[config.quality];
    auto mix = art.strata.mixAt(player.x);
    auto day = cycle(hour());
    art.currentStars = q.stars;
    art.sky(ink, cameraY, mix, day);
    art.sun(ink, cameraX, mix, hour(), q);
    art.clouds(ink, cameraX, clock, mix, q);
    art.panorama(ink, cameraX, mix, q.ridges);
  }
  void worldDraw() {
    const auto &q = qualities[config.quality];
    art.terrain(ink, cameraX, cameraY, q.variants);
    auto feedbackRect=[&](double x,double y,double w,double h,const char *c,double a){
      ink.rect(x,y,w,h,SceneArt::color(startup::rgb(c),a));};
    if(!environmentOnly)trail.draw(world,cameraX,cameraY,view().width(),view().height(),feedbackRect);
    art.foliage(ink, cameraX, cameraY, q, clock, weather.wind);
    prairieDraws=environmentOnly?0:prairie::draw(prairieLife,world,cameraX,cameraY,view().width(),view().height(),[&](double x,double y,double w,double h,const char*c){
      if(x+w>0&&x<view().width()&&y+h>0&&y<view().height())ink.rect(x,y,w,h,SceneArt::color(startup::rgb(c)));});
    sailDraws=environmentOnly?0:sail::draw(sailLife,world,cameraX,cameraY,view().width(),view().height(),[&](double x,double y,double w,double h,const char*c){if(x+w>0&&x<view().width()&&y+h>0&&y<view().height())ink.rect(x,y,w,h,SceneArt::color(startup::rgb(c)));});
    if(!environmentOnly)water::draw(surfaceWater,cameraX,cameraY,view().width(),view().height(),clock,feedbackRect);
    if(!environmentOnly)art.drawLava(ink,surfaceLava,cameraX,cameraY,view().width(),view().height(),clock);
    if(!environmentOnly)water::drawFrost(surfaceWater,cameraX,cameraY,view().width(),view().height(),[&](double x,double y,double w,double h,const char*c){ink.rect(x,y,w,h,SceneArt::color(startup::rgb(c)));});
    if(!environmentOnly&&ioliteVeins)io::draw(world,*ioliteVeins,cameraX,cameraY,view().width(),view().height(),[&](double x,double y,double w,double h,const char*c){ink.rect(x,y,w,h,SceneArt::color(startup::rgb(c)));});
    if(!environmentOnly)heat::draw(world,heatVeins,cameraX,cameraY,view().width(),view().height(),[&](double x,double y,double w,double h,const char*c){ink.rect(x,y,w,h,SceneArt::color(startup::rgb(c)));});
    weather.draw(world, weather::fromVisual(art.strata.mixAt(player.x)), cameraX, cameraY,
                 [&](double x, double y, double w, double h, RGB c, double alpha) {
                   ink.rect(x, y, w, h, SceneArt::color(c, alpha));
                 });
    if (environmentOnly)
      return;
    reliefArt.draw(ink,caveRelief,world,reliefEye(),cameraX,cameraY,view().width(),view().height());
    // Cave helmet light belongs behind the actors and before the global day tint.
    auto area=lampArea();
    if(lamp && area==lighting::Area::Cave)drawHelmet();
    double shipX =
        view().width() / 2 + wrapDelta(cameraX + view().width() / 2, surfaceShipX, world.width());
    if (shipX > -160 && shipX < view().width() + 160) {
      auto ground = ship::pose(world, surfaceShipX);
      if (access.free())
        art.drawShip(ground, std::sin(access.clock * 2.75) > .65, shipX, ground.y - cameraY, ink);
      else {
        const auto &body = cabin.get(ship::accessCabinPose(access));
        art.drawShip(ground, std::sin(access.clock * 2.75) > .65, shipX, ground.y - cameraY, ink,
                     &body, access.ramp, cabin.revision);
      }
    }
    if(lightRig.travel>0) {
      double sx=view().width()/2+wrapDelta(cameraX+view().width()/2,access.x,world.width());
      if(sx>-200&&sx<view().width()+200){
        for(int dir:{-1,1})lighting::fixture(lighting::lampMount(access.x,ship::floor(world,access.x),dir,lightRig.travel),
          lighting::nightSurface(hour())&&lightRig.travel>.208,[&](double x,double y,double w,double h,const char*c,double a){ink.rect(x+sx-access.x,y-cameraY,w,h,SceneArt::color(startup::rgb(c),a));});
      }
    }
    if(access.free())combat::draw(encounter,world,cameraX,cameraY,clock,[&](double x,double y,double w,double h,RGB c,double a){if(x+w>=0&&x<view().width()&&y+h>=0&&y<view().height())ink.rect(x,y,w,h,Color{c.r/255.f,c.g/255.f,c.b/255.f,float(a)});},1);
    if(access.free())combat::drawPatrol(encounter,world,cameraX,cameraY,view().width(),view().height(),[&](double x,double y,double w,double h,RGB c,double a){if(x+w>=0&&x<view().width()&&y+h>=0&&y<view().height())ink.rect(x,y,w,h,Color{c.r/255.f,c.g/255.f,c.b/255.f,float(a)});});
    double px = view().width() / 2 +
                wrapDelta(cameraX + view().width() / 2, player.x, world.width()),
           py = player.y - cameraY;
    eva::Pose pose;
    pose.time = player.t;
    pose.phase = player.phase;
    pose.walk = player.walk;
    pose.air = player.air;
    pose.fly = player.fly;
    pose.thrust = player.power;
    pose.crouch = player.crouch;
    pose.rise = clamp(-player.vy / (76 * .8 * 1.6), -1., 1.);
    pose.direction = player.facing;
    pose.lamp = area!=lighting::Area::None ? int(lamp) : -1;
    pose.tool = drillRun.swing;pose.swim=water::sampleLiquids(world,surfaceWater,surfaceLava,player,access.aboard()).deep;pose.stroke=player.stroke;
    if (access.visibleEVA()) {
      scorch::View scorchView{world,surfaceWater,surfaceLava,player,thermalContact.in,access.aboard()};
      art.drawEva(pose, px, py, ink, .8 * player.evaScale,access.aboard()||surfaceWater.cells.empty()?nullptr:&surfaceWater,cameraX,cameraY,access.aboard()||surfaceLava.cells.empty()?nullptr:&surfaceLava,access.aboard()||!thermalMarks.any()?nullptr:&thermalMarks,&scorchView);
      if (access.free())
        art.drawTool(pose, px, py, player.t, ink,access.aboard()||surfaceWater.cells.empty()?nullptr:&surfaceWater,cameraX,cameraY,access.aboard()||surfaceLava.cells.empty()?nullptr:&surfaceLava,encounter.enabled&&encounter.unit.fire?&tool::weapon(encounter.unit.angle,encounter.unit.appearance()):nullptr);
    }
    if(access.free())combat::draw(encounter,world,cameraX,cameraY,clock,[&](double x,double y,double w,double h,RGB c,double a){if(x+w>=0&&x<view().width()&&y+h>=0&&y<view().height())ink.rect(x,y,w,h,Color{c.r/255.f,c.g/255.f,c.b/255.f,float(a)});},2);
    if(access.free()&&encounter.enabled&&encounter.unit.fire){
      auto grip=eva::grip(pose,px,py);auto tip=tool::tip(tool::weapon(encounter.unit.angle,encounter.unit.appearance()),grip,player.facing);
      if(encounter.unit.flash>0)combat::muzzle(tip[0],tip[1],encounter.unit.angle,player.facing,[&](double x,double y,double w,double h,RGB c,double a){ink.rect(x,y,w,h,Color{c.r/255.f,c.g/255.f,c.b/255.f,float(a)});});
      if(controls.mode==pc::Mode::Pad&&!paused&&!help&&!settings&&!packUI.open&&!bookUI.open&&!returnUI.open&&!catalogConsole.open){double x=jr(tip[0]+std::cos(encounter.unit.angle)*player.facing*36),y=jr(tip[1]+std::sin(encounter.unit.angle)*36);ink.rect(x-3,y,7,1,MINT);ink.rect(x,y-3,1,7,MINT);}
    }
    actorFX.draw(world,cameraX,cameraY,feedbackRect);
    for (const auto &p : particles)
      ink.rect(view().width() / 2 + wrapDelta(cameraX + view().width() / 2, p.x, world.width()),
               p.y - cameraY, 2, 2, {.8f, .66f, .42f, float(std::min(1., p.life * 3))});
    if (drillRun.ray) {
      const auto &goal = *drillRun.ray;
      double tx = view().width() / 2 +
                  wrapDelta(cameraX + view().width() / 2, (goal.x + .5) * 16, world.width()) - 8,
             ty = goal.y * 16 - cameraY;
      bool near = inMiningRange(world, player.x, player.y, goal.x, goal.y, player.facing);
      if (drillRun.firing) {
        auto grip = eva::grip(pose, px, py);
        auto start = tool::tip(tool::get(drillRun.swing, 0), grip, player.facing);
        SceneArt::drawDrillBeam(start, {tx + 8, ty + 8}, clock, ink);
      }
      art.drawQuarry(near, drillRun.progress, goal.x, goal.y, tx, ty, ink);
    }
    if (floraTool.ray) {
      const auto &q = *floraTool.ray;
      double tx = view().width() / 2 +
                  wrapDelta(cameraX + view().width() / 2, (q.x + .5) * TILE, world.width()),
             ty = (q.y + .5) * TILE - cameraY;
      bool near = inMiningRange(world, player.x, player.y, q.x, q.y, player.facing);
      if (floraTool.firing) {
        auto grip = eva::grip(pose, px, py);
        auto start = tool::tip(tool::get(drillRun.swing, 0), grip, player.facing);
        SceneArt::drawDrillBeam(start, {tx, ty}, clock, ink);
      } else {
        Color col = near ? Color{.494f, .906f, .937f, .55f} : Color{.541f, .576f, .659f, .55f};
        ink.rect(jr(tx - 5), jr(ty - 5), 11, 1, col);
        ink.rect(jr(tx - 5), jr(ty + 5), 11, 1, col);
        ink.rect(jr(tx - 5), jr(ty - 5), 1, 11, col);
        ink.rect(jr(tx + 5), jr(ty - 5), 1, 11, col);
      }
    }
    if(!(encounter.enabled&&encounter.unit.fire)&&controls.cursor&&controls.mode==pc::Mode::Pad&&!paused&&!help&&!settings&&!packUI.open&&!bookUI.open&&!returnUI.open&&!catalogConsole.open&&access.free()){
      double x=jr(view().width()/2+wrapDelta(cameraX+view().width()/2,player.x,world.width())+controls.cursorX),y=jr(player.y-cameraY+controls.cursorY);
      ink.rect(x-5,y-1,11,3,SceneArt::color(startup::rgb("#142637")));ink.rect(x-1,y-5,3,11,SceneArt::color(startup::rgb("#142637")));
      auto col=SceneArt::color(startup::rgb(((drillRun.ray&&inMiningRange(world,player.x,player.y,drillRun.ray->x,drillRun.ray->y,player.facing))||(floraTool.ray&&inMiningRange(world,player.x,player.y,floraTool.ray->x,floraTool.ray->y,player.facing)))?"#b3ffda":"#a5bace"));
      ink.rect(x-5,y,3,1,col);ink.rect(x+3,y,3,1,col);ink.rect(x,y-5,1,3,col);ink.rect(x,y+3,1,3,col);
    }
    auto day = cycle(hour());
    if(day.alpha>.01)ink.rect(0,0,view().width(),view().height(),SceneArt::color(day.tint,day.alpha));
    if(lighting::nightSurface(hour())) {
      double sx=view().width()/2+wrapDelta(cameraX+view().width()/2,access.x,world.width());
      if(sx>-240&&sx<view().width()+240){double amount=clamp((lightRig.travel-.12)/.88,0.,1.);
        for(int dir:{-1,1})lightArt.wash(ink,world,lighting::lampMount(access.x,ship::floor(world,access.x),dir,lightRig.travel),amount,sx-access.x,-cameraY);
      }
      if(lamp&&area==lighting::Area::SurfaceNight)drawHelmet();
    }
    if(!environmentOnly)art.drawLavaGlow(ink,surfaceLava,cameraX,cameraY,view().width(),view().height(),day.light);
  }
  void drawHelmet(){
    eva::Pose pose;pose.time=player.t;pose.phase=player.phase;pose.walk=player.walk;pose.air=player.air;pose.fly=player.fly;pose.thrust=player.power;pose.crouch=player.crouch;pose.rise=clamp(-player.vy/(76*.8*1.6),-1.,1.);pose.direction=player.facing;pose.swim=water::sampleLiquids(world,surfaceWater,surfaceLava,player,access.aboard()).deep;pose.stroke=player.stroke;
    double sx=view().width()/2+wrapDelta(cameraX+view().width()/2,player.x,world.width());
    if(sx<-lighting::REACH||sx>view().width()+lighting::REACH||player.y-cameraY<-lighting::REACH||player.y-cameraY>view().height()+lighting::REACH)return;
    lightArt.helmet(ink,world,eva::lens(pose,player.x,player.y),{player.x,player.y-3},player.facing,sx-player.x,-cameraY);
  }

  void panel(int x, int y, int w, int h, const std::string &title) {
    ink.rect(x + 2, y + 3, w, h, {0, 0, 0, .4f});
    ink.rect(x, y, w, h, {.05f, .105f, .13f, .98f});
    ink.rect(x, y, w, 2, AMBER);
    ink.text(title, x + 12, y + 12, AMBER);
  }
  void render(double fps) {
    ink.begin(win);
    if (front.nav.page != startup::Page::Game) {
      front.draw(ink);
      if (settings)
        front.drawSettings(ink, config);
      ink.end();
      return;
    }
    drawWorld();
    if (environmentOnly) {
      ink.end();
      return;
    }
    ink.rect(0, 0, W, 27, {.025f, .055f, .07f, .94f});
    ink.rect(0, 26, W, 1, {.25f, .41f, .43f, 1});
    ink.text("VOYAGER / NATIVO", 10, 7, MINT);
    ink.text(VY_PORT_VERSION " - BASE " VY_BASE_VERSION " / PARCIAL", 240, 7, AMBER);
    std::ostringstream info;
    info << qualities[config.quality].id << " / ";
    if (fps < 0)
      info << "VALIDACION";
    else
      info << int(fps) << " FPS";
    info << " / F2 AJUSTES";
    ink.text(info.str(), 10, 17, {.69f, .78f, .77f, 1});
    if(catalogueOrigin)ink.text((catalogueOrigin->body+" / "+planetName).substr(0,40),235,17,MINT);
    ink.rect(0, 239, W, 31, {.025f, .055f, .07f, .96f});
    ink.text("JET", 10, 245, MINT);
    ink.rect(37, 245, 53, 5, {.15f, .26f, .28f, 1});
    ink.rect(38, 246, 51 * player.fuel / 100, 3, MINT);
    ink.text("TIERRA " + std::to_string(bag[0]) + "  ROCA " + std::to_string(bag[1]) + "  SACO " +
                 std::to_string(inventory.used()) + "/16",
             108, 245);
    auto hintContext=access.free()?startup::PCGuide::Context::EVA:
      access.seated()?startup::PCGuide::Context::Cabin:
      access.phase=="approach"?startup::PCGuide::Context::Approach:startup::PCGuide::Context::Transit;
    ink.text(startup::PCGuide::hint(hintContext,controls.mode==pc::Mode::Pad,front.nav.es()),
             10,258,{.64f,.75f,.76f,1});
    environment::badge(
        environment::exposure(world, player, access), front.nav.es(), 6, 32,
        [&](int x, int y, int w, int h, RGB c) { ink.rect(x, y, w, h, SceneArt::color(c)); },
        [&](const char *label, int x, int y, RGB c) { ink.text(label, x, y, SceneArt::color(c)); });
    if(lampButtonVisible()) {
      double mx,my;bool held;aim(mx,my,held);lighting::Button b;
      lighting::button(b,lamp,b.contains(mx,my),[&](int x,int y,int w,int h,const char*c){ink.rect(x,y,w,h,SceneArt::color(startup::rgb(c)));},
        [&](const char*label,int x,int y,const char*c){ink.text(label,x-5,y,SceneArt::color(startup::rgb(c)));});
    }
    if (noticeLife > 0) {
      ink.rect(6, 224, 468, 12, {.04f, .08f, .1f, .94f});
      ink.text(notice.substr(0, 75), 11, 226, AMBER);
    }
    // Do not allocate/upload an entirely transparent overlay during ordinary EVA.
    if(!help&&!settings&&!paused&&!packUI.open&&!bookUI.open&&!returnUI.open&&!catalogConsole.open && (bookLive() || fieldBook.message))
      front.drawCanvas(ink,startup::BookUI::hud(fieldBook,bookLive(),front.nav.es(),controls.mode==pc::Mode::Pad));
    drawReturnHUD();
    if(catalogLive()&&!catalogConsole.open){auto b=survey::Console::hud();ink.rect(b.x,b.y,b.w,b.h,Color{.09f,.19f,.23f,1});ink.text(front.nav.es()?"M / Y: CATALOGO":"M / Y: CATALOGUE",b.x+5,b.y+5,MINT);}
    if(returnUI.open)front.drawCanvas(ink,returnUI.render(rescue,returnContext(),player,inventory,front.nav.es()));
    if(bookUI.open)front.drawCanvas(ink,bookUI.render(fieldBook,front.nav.es(),controls.mode==pc::Mode::Pad));
    if (packUI.open) {
      auto link = cargo::link(cargoContext());
      packUI.access(link, front.nav.es());
      front.drawCanvas(ink,
                       packUI.render(inventory, front.nav.es(), &cargoHold, link, access.free(),controls.mode==pc::Mode::Pad));
    }
    if(catalogConsole.open)catalogConsole.draw(front.nav.es(),[&](double x,double y,double w,double h,const char*c){ink.rect(x,y,w,h,SceneArt::color(startup::rgb(c)));},[&](const std::string&t,int x,int y,const char*c){ink.text(t,x,y,SceneArt::color(startup::rgb(c)));},[&](double ax,double ay,double bx,double by,const char*c){int steps=std::max(1,int(std::ceil(std::max(std::abs(bx-ax),std::abs(by-ay)))));for(int i=0;i<=steps;++i){double t=double(i)/steps;ink.rect(jr(ax+(bx-ax)*t),jr(ay+(by-ay)*t),1,1,SceneArt::color(startup::rgb(c)));}});
    if(help)front.drawCanvas(ink,guide.render(front.nav.es()));
    if (settings)
      front.drawSettings(ink, config);
    if(packUI.open)drawReturnHUD();
    if (paused && !help && !settings && !packUI.open && !bookUI.open && !returnUI.open&&!catalogConsole.open) {
      panel(134,43,212,174,front.nav.es()?"PAUSA":"PAUSED");
      const char* es[]={"CONTINUAR","GUARDAR","CARGAR","AJUSTES","AYUDA / MANDO","TITULO / AUTO"};
      const char* en[]={"RESUME","SAVE","LOAD","SETTINGS","HELP / GAMEPAD","TITLE / AUTO"};
      for(int i=0;i<6;++i){auto b=pauseBox(i);ink.rect(b.x,b.y,b.w,b.h,i==pauseIndex?Color{.16,.29,.31,1}:Color{.07,.13,.16,1});ink.text(front.nav.es()?es[i]:en[i],b.x+8,b.y+8,i==pauseIndex?AMBER:WHITE);}
    }
    ink.end();
  }
};
int voyagerAppEntry(int argc, char **argv, bool returnTitle=false) {
  SDL_Window *window = nullptr;
  SDL_GLContext context = nullptr;
  int result = 0;
  try {
    for(int i=1;i<argc;++i)if(std::string(argv[i]).rfind("--journey-",0)==0)return expedition::journeyLaunch(argc,argv);
    bool catalogueQuery=false;
    for(int i=1;i<argc;++i)if(std::string(argv[i]).rfind("--catalog-",0)==0)catalogueQuery=true;
    if(catalogueQuery){
      std::vector<std::string> args;for(int i=1;i<argc;++i)args.push_back(argv[i]);
      std::cout<<web::stringify(catalog::query(args))<<"\n";return 0;
    }
    int frameLimit = 0, qualityArg = -1, zoomArg = -1;
    std::string settingsPage,typeArg;
    bool haveSeedArg = false;
    uint32_t seedArg = 0;
    double focusX = std::numeric_limits<double>::quiet_NaN();
    bool demo = false, night = false, showSettings = false, showHelp = false, startPaused = false,
         environmentOnly = false, freeze = false;
    int extraArg=-1;
    std::string screenshot, startPage, language;
    double introTime = 0, menuTime = 0;
    bool directGame = false;
    std::filesystem::path assets;
    for (int i = 1; i < argc; i++) {
      std::string a = argv[i];
      auto value = [&]() {
        if (++i >= argc)
          throw std::runtime_error("Missing option value");
        return std::string(argv[i]);
      };
      if (a == "--game")
        directGame = true;
      else if (a == "--start-page")
        startPage = value();
      else if (a == "--intro-time")
        introTime = std::stod(value());
      else if (a == "--menu-time")
        menuTime = std::stod(value());
      else if (a == "--language")
        language = value();
      else if (a == "--planet-seed") {
        if (!parseSeed(value(), seedArg))
          throw std::runtime_error("Invalid planet seed");
        haveSeedArg = true;
      } else if(a=="--planet-extra"){
        auto s=value();uint32_t n;
        if(!parseSeed(s,n)||(n!=0&&n!=96&&n!=192&&n!=320))throw std::runtime_error("Invalid test horizon");
        extraArg=int(n);
      } else if(a=="--planet-type"){
        typeArg=value();if(!validPlanetType(typeArg))throw std::runtime_error("Invalid planet type");
      } else if (a == "--frames")
        frameLimit = std::stoi(value());
      else if (a == "--quality") {
        qualityArg = std::stoi(value());
        if (qualityArg < 1 || qualityArg > 6)
          throw std::runtime_error("Quality must be 1..6");
        qualityArg--;
      } else if (a == "--capture")
        screenshot = value();
      else if (a == "--assets")
        assets = value();
      else if (a == "--demo")
        demo = true;
      else if (a == "--focus-x") {
        focusX = std::stod(value());
        if (!std::isfinite(focusX))
          throw std::runtime_error("Invalid focus");
      } else if (a == "--environment-only")
        environmentOnly = true;
      else if (a == "--freeze")
        freeze = true;
      else if (a == "--night")
        night = true;
      else if (a == "--zoom")
        zoomArg = std::stoi(value());
      else if (a == "--settings-page")
        settingsPage = value();
      else if (a == "--show-settings")
        showSettings = true;
      else if (a == "--start-paused")
        startPaused = true;
      else if (a == "--show-help")
        showHelp = true;
      else if (a == "--help") {
        std::cout
            << VY_BUILD_TITLE "\n--catalog-seed UINT32 [--catalog-profile home|K|G|A] [--catalog-port] [--catalog-body ID] (read-only query, no game)\n--frames N --quality 1..6 --capture image.bmp "
               "--assets PATH --demo --night --show-settings --show-help --start-paused\n--settings-page "
               "home|audio|graphics --zoom 75..180\n--freeze "
               "--environment-only --focus-x X (QA only) --planet-extra 0|96|192|320 --planet-seed UINT32 --planet-type normal|garden|desert|barren|scorched|frozen|regolith\n--game --start-page "
               "choose|ready|intro|title|play|credits|save-slots|load-slots|save-imported|"
               "load-imported|import-file|export-select|seed --intro-time T --language es|en\n";
        return 0;
      } else
        throw std::runtime_error("Unknown option: " + a);
    }
    if (!std::isfinite(introTime) || introTime < 0 || introTime > 32 || !std::isfinite(menuTime) ||
        menuTime < 0 || menuTime > 100000 ||
        (!language.empty() && language != "es" && language != "en"))
      throw std::runtime_error("Invalid startup arguments");
    if (qualityArg > 5 || qualityArg < -1 || frameLimit < 0)
      throw std::runtime_error("Invalid option range");
    SDL_SetHint(SDL_HINT_TOUCH_MOUSE_EVENTS,"0");
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_EVENTS | SDL_INIT_TIMER | SDL_INIT_GAMECONTROLLER) != 0)
      throw std::runtime_error(SDL_GetError());
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 1);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 4);
    SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);
    SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE, 0);
    SDL_GL_SetAttribute(SDL_GL_STENCIL_SIZE, 0);
    window = SDL_CreateWindow(VY_BUILD_TITLE, SDL_WINDOWPOS_CENTERED,
                              SDL_WINDOWPOS_CENTERED, 960, 540,
                              SDL_WINDOW_OPENGL | SDL_WINDOW_RESIZABLE);
    if (!window)
      throw std::runtime_error(SDL_GetError());
    SDL_SetWindowMinimumSize(window, 480, 270);
    context = SDL_GL_CreateContext(window);
    if (!context)
      throw std::runtime_error(SDL_GetError());
    SDL_GL_SetSwapInterval(0);
    std::cout << "GL_VERSION=" << glGetString(GL_VERSION)
              << "\nGL_RENDERER=" << glGetString(GL_RENDERER)
              << "\nPOINTER_BITS=" << sizeof(void *) * 8 << '\n';
    if (assets.empty()) {
      char *base = SDL_GetBasePath();
      if (!base)
        throw std::runtime_error(SDL_GetError());
      assets = std::filesystem::path(base) / "../assets";
      SDL_free(base);
    }
    App app;
    app.win = window;
    app.config = loadConfig();
    app.applyResolution();
    if (haveSeedArg)
      app.config.seed = seedArg;
    if(!typeArg.empty())app.config.planetType=typeArg;
    if(extraArg>=0)app.config.planetExtra=extraArg;
    if (qualityArg >= 0)
      app.config.quality = qualityArg;
    if (zoomArg >= 0)
      app.config.zoom = clamp(zoomArg, 75, 180);
    app.night = night;
    app.settings = showSettings;
    app.help = showHelp;
    app.paused = startPaused;
    app.ink.init(assets);
    app.environmentOnly = environmentOnly;
    app.front.init(assets, directGame || (frameLimit > 0 && startPage.empty()));
    app.front.syncSettings(app, false);
    app.front.settingsUI.open();
    if (!settingsPage.empty()) {
      app.settings = true;
      if (settingsPage == "audio")
        app.front.settingsUI.page = startup::SettingsPage::Audio;
      else if (settingsPage == "graphics")
        app.front.settingsUI.page = startup::SettingsPage::Graphics;
      else if (settingsPage != "home")
        throw std::runtime_error("Unknown settings page");
      if (settingsPage == "graphics")
        app.front.settingsUI.focus = app.config.quality + 1;
    }
    if (!startPage.empty()) {
      app.front.diagnostic = true;
      if (startPage == "choose")
        app.front.change(startup::Page::Choose);
      else if (startPage == "ready")
        app.front.change(startup::Page::Ready);
      else if (startPage == "intro") {
        app.front.nav.start(true);
        app.front.nav.time = introTime;
      } else if (startPage == "title")
        app.front.change(startup::Page::Title);
      else if (startPage == "import-file")
        app.front.openTransfer(true);
      else if (startPage == "export-select")
        app.front.openTransfer(false);
      else if (startPage == "save-imported" || startPage == "load-imported") {
        app.front.saving = startPage == "save-imported";
        app.front.importedBank = true;
        app.front.change(startup::Page::Slots);
      } else if (startPage == "save-slots") {
        app.front.saving = true;
        app.front.change(startup::Page::Slots);
      } else if (startPage == "load-slots") {
        app.front.saving = false;
        app.front.change(startup::Page::Slots);
      } else if (startPage == "play")
        app.front.change(startup::Page::Play);
      else if (startPage == "seed") {
        app.front.seedDraft = app.config.seed;
        app.front.typeDraft=planetTypeIndex(app.config.planetType);app.front.setExtraDraft(app.config.planetExtra);
        app.front.change(startup::Page::Seed);
      } else if (startPage == "credits")
        app.front.change(startup::Page::Credits);
      else
        throw std::runtime_error("Unknown start page");
      app.front.nav.titleTime = app.front.nav.signalTime = menuTime;
    }
    if (!language.empty())
      app.front.nav.opening.language = language;
// BEGIN86
    if(returnTitle){app.front.change(startup::Page::Title);app.front.journeyReturnFence=true;app.inputBarrier();}
// END86
    if (app.front.nav.page == startup::Page::Game)
      app.initGame();
    if (std::isfinite(focusX)) {
      app.initGame();
      app.player.x = wrap(focusX, app.world.width());
      app.player.y = app.world.span(app.player.x - 8, app.player.x + 8);
      app.cameraX = app.player.x - app.view().width() / 2;
      app.cameraY = app.player.y - app.view().followY();
      app.art.haveHorizon = false;
      app.art.updateHorizon(app.cameraX, app.cameraY, 0);
    }
    const double frequency = double(SDL_GetPerformanceFrequency());
    double previous = SDL_GetPerformanceCounter() / frequency, accum = 0, nextDraw = previous,
           statsStart = previous;
    int frames = 0, statsFrames = 0;
    double fps = 0;
    bool jump = false;
    while (app.running) {
      SDL_Event e;
      while (SDL_PollEvent(&e)) {
        if (freeze && frameLimit > 0 && e.type == SDL_MOUSEMOTION)
          continue;
        app.event(e);
        if (e.type == SDL_KEYDOWN && !e.key.repeat && e.key.keysym.sym == SDLK_SPACE &&
            !app.settings && !app.blockGameInput && app.front.nav.page == startup::Page::Game)
          jump = true;
      }
// BEGIN86
      if(!app.running)break;
// END86
      double now = SDL_GetPerformanceCounter() / frequency, elapsed = std::min(.1, now - previous);
      double actualElapsed = std::max(0., now - previous);
      previous = now;
      if (!freeze && !app.settings && app.front.nav.page != startup::Page::Game)
        app.front.tick(frameLimit > 0 ? STEP * 2 : actualElapsed);
      accum += elapsed;
      if (frameLimit > 0) {
        accum = STEP * 2;
      } // deterministic batch validation, not a performance measurement.
      int iterations = 0;
      while (accum + 1e-12 >= STEP && iterations < 6) {
        if (!freeze)
          app.step(STEP, jump, demo);
        jump = false;
        accum -= STEP;
        iterations++;
      }
// BEGIN86
      if(!app.running)break;
// END86
      if (now >= nextDraw || frameLimit > 0) {
        app.render(frameLimit > 0 ? -1 : fps);
        app.ink.present(window);
        frames++;
        statsFrames++;
        if (!screenshot.empty() && frameLimit > 0 && frames == frameLimit)
          app.ink.capture(window, screenshot);
        GLenum error = glGetError();
        if (error != GL_NO_ERROR)
          throw std::runtime_error("GL error " + std::to_string(error));
        SDL_GL_SwapWindow(window);
        nextDraw = now + 1. / app.config.fps;
        if (now - statsStart >= .5) {
          fps = statsFrames / (now - statsStart);
          statsStart = now;
          statsFrames = 0;
        }
        if (frameLimit > 0 && frames >= frameLimit)
          app.running = false;
      } else
        SDL_Delay(1);
    }
    std::cout << "INTERNAL_RESOLUTION=" << app.ink.internalWidth << "x" << app.ink.internalHeight
              << " REQUESTED=" << app.ink.requestedWidth << "x" << app.ink.requestedHeight
              << " PANORAMA_UPLOADS=" << app.art.panoramaUploads
              << " HORIZON_BANDS=" << app.art.horizonPictures.size() << "\n";
    if (app.gameInitialized)
      std::cout << "WEATHER_FINAL active=" << app.weather.active
                << " intensity=" << app.weather.intensity << " t=" << app.weather.t
                << " pool=" << app.weather.particles.size() << " exposure="
                << environment::key(environment::exposure(app.world, app.player, app.access))
                << '\n';
    app.front.audio.setWorld(false);
    if(app.front.audio.device)SDL_LockAudioDevice(app.front.audio.device);
    {int active=0,hidden=0;for(const auto&g:app.prairieLife.groups){active+=g.active;for(const auto&a:g.herd)hidden+=a.hidden;}
    std::cout << "PRAIRIE_FINAL groups=" << app.prairieLife.groups.size() << " active=" << active << " hidden=" << hidden << " draws=" << app.prairieDraws << '\n';}
    {int perched=0;for(const auto&g:app.sailLife.pairs)for(const auto&b:g.birds)perched+=b.mode=="posada";
    std::cout<<"SAILS_FINAL enabled="<<app.sailLife.enabled<<" birds="<<app.sailLife.pairs.size()*2<<" perched="<<perched<<" draws="<<app.sailDraws<<'\n';}
    {auto audio=app.front.audio.effectsSnapshot();auto n=[&](const char*id){int k=foley::index(id);return k>=0?audio.started[k]:uint64_t(0);};
    std::cout<<"ACTION_SOUND_FINAL hoof="<<n("hoof")<<" wings="<<n("wingsUp")+n("wingsRest")<<" minerals="<<n("mineSoil")+n("mineStone")+n("mineIce")+n("mineOre")+n("mineCrystal")+n("mineIolite")<<" access="<<n("rampMove")+n("hatchOpen")+n("hatchSeal")+n("bootMetal")<<" pack="<<n("panel")+n("packClose")+n("stack")+n("mark")+n("send")+n("receive")+n("partial")+n("deny")<<" tones="<<audio.toneStarts<<'\n';}
    {auto audio=app.front.audio.effectsSnapshot();std::cout<<"BOOK_FINAL known="<<app.fieldBook.data.known.size()<<" unread="<<app.fieldBook.data.unread.size()<<" open="<<app.bookUI.open<<" logs="<<audio.started[foley::index("logEntry")]<<" pages="<<audio.started[foley::index("pageTurn")]<<'\n';}
    std::cout << "RELIEF_FINAL enabled=" << app.caveRelief.enabled << " anchors=" << app.caveRelief.count << " draws=" << app.reliefArt.draws << " uploads=" << app.reliefArt.uploads << '\n';
    std::cout << "LIGHTING_FINAL lamp=" << app.lamp << " rig=" << app.lightRig.travel << " uploads=" << app.lightArt.uploads << " rebuilds=" << app.lightArt.rebuilds << '\n';
    std::cout << "FEEDBACK_FINAL marks=" << app.trail.marks.size() << " fx=" << app.actorFX.items.size()
              << " sound_starts=" << app.front.audio.world.starts << " jet_grains=" << app.front.audio.world.grains
              << " world_open=" << app.front.audio.world.open << '\n';
    if(app.front.audio.device)SDL_UnlockAudioDevice(app.front.audio.device);
    std::cout << "FRAMES=" << frames << " MINED=" << app.mined << " GL_ERRORS=0\n";
    app.front.autosave(app);
    app.front.destroy(app.ink);
    if (app.gameInitialized)
      app.art.destroy(app.ink);
    app.reliefArt.destroy(app.ink);
    app.lightArt.destroy(app.ink);
    app.ink.destroyFrame();
    glDeleteTextures(1, &app.ink.tex);
// BEGIN86
    if(app.front.expeditionRequested)result=expedition::APP_TO_JOURNEY;
// END86
  } catch (const std::exception &e) {
    std::cerr << "Voyager: " << e.what() << '\n';
    result = 1;
  }
  if (context)
    SDL_GL_DeleteContext(context);
  if (window)
    SDL_DestroyWindow(window);
  SDL_Quit();
  return result;
}

// BEGIN86
int main(int argc,char**argv){
 return expedition::sessionLoop([&](bool returned){return voyagerAppEntry(argc,argv,returned);},[](){
  char program[]="voyager",menu[]="--journey-menu";char*args[]={program,menu};return expedition::journeyMenuEntry(2,args);
 });
}
// END86

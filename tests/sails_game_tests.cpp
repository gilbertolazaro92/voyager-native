#define main voyager_application_entry
#include "../src/main.cpp"
#undef main
#include "sails_fixture.hpp"
using namespace sailsQA;
std::string flockText(const sail::Flock &f) {
  std::ostringstream o;
  o << std::setprecision(17);
  sail::write(o, f);
  return o.str();
}
int main(int argc, char **argv) {
  try {
    auto root =
        std::filesystem::temp_directory_path() / ("voyager-sails-" + std::to_string(getpid()));
    std::filesystem::create_directories(root);
    setenv("XDG_DATA_HOME", root.c_str(), 1);
    setenv("XDG_CONFIG_HOME", root.c_str(), 1);
    if (SDL_Init(SDL_INIT_VIDEO))
      throw std::runtime_error(SDL_GetError());
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 1);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 4);
    auto win = SDL_CreateWindow("Sails QA", 0, 0, 960, 540, SDL_WINDOW_OPENGL | SDL_WINDOW_HIDDEN);
    auto gl = SDL_GL_CreateContext(win);
    check(gl, "actual GL1.4");
    int frames = 0, maxRGB = 0;
    {
      App app;
      app.win = win;
      app.ink.init("assets");
      app.front.init("assets", true);
      app.front.nav.page = startup::Page::Game;
      app.front.nav.visible = true;
      app.config.seed = 27;
      app.config.planetType = "garden";
      app.newGame();
      app.help = false;
      app.blockGameInput = false;
      check(app.sailLife.enabled && app.sailLife.pairs.size() == 1,
            "fresh garden creates two physical birds");
      auto site = app.prairieLife.groups.front().site;
      app.player.putOnSurface(app.world, site.x + 115);
      app.cameraX = site.x - 240;
      app.cameraY = site.y - 182;
      if (argc == 3 && std::string(argv[1]) == "--fixture") {
        auto snap = app.snapshot();
        savePrototype(argv[2], app.world, app.player, app.bag, &snap);
        app.reliefArt.destroy(app.ink);
        app.lightArt.destroy(app.ink);
        app.art.destroy(app.ink);
        app.front.destroy(app.ink);
        SDL_GL_DeleteContext(gl);
        SDL_DestroyWindow(win);
        SDL_Quit();
        std::filesystem::remove_all(root);
        return 0;
      }
      std::ifstream art("reference/sails-1.6.7/art.txt");
      auto rgba = unzip("reference/sails-1.6.7/rgba.gz");
      Bird b;
      int pose = 0;
      while (art >> b.dir >> b.mode >> b.fold >> b.clock >> b.phase) {
        app.ink.begin(win);
        glViewport(0, 0, 96, 64);
        glMatrixMode(GL_PROJECTION);
        glLoadIdentity();
        glOrtho(0, 96, 64, 0, -1, 1);
        glMatrixMode(GL_MODELVIEW);
        glLoadIdentity();
        glClearColor(37 / 255.f, 51 / 255.f, 63 / 255.f, 1);
        glClear(GL_COLOR_BUFFER_BIT);
        velaria(b, 48, 48, [&](double x, double y, double w, double h, const char *c) {
          app.ink.rect(x, y, w, h, SceneArt::color(startup::rgb(c)));
        });
        app.ink.end();
        std::vector<uint8_t> out(96 * 64 * 4);
        glReadPixels(0, 0, 96, 64, GL_RGBA, GL_UNSIGNED_BYTE, out.data());
        int err = 0;
        for (int y = 0; y < 64; ++y)
          for (int x = 0; x < 96; ++x) {
            size_t dst = ((63 - y) * 96 + x) * 4, src = (size_t(pose) * 96 * 64 + y * 96 + x) * 4;
            for (int c = 0; c < 3; ++c) {
              int want = uint8_t(rgba[src + 3]) ? uint8_t(rgba[src + c])
                                                : std::array<int, 3>{37, 51, 63}[c];
              err = std::max(err, std::abs(int(out[dst + c]) - want));
            }
          }
        check(err <= 1, "original896velaria poses GPU");
        maxRGB = std::max(maxRGB, err);
        ++pose;
        ++frames;
      }
      check(pose == 896, "complete pose corpus");
      app.step(1. / 30, false, false);
      auto &bird0 = app.sailLife.pairs[0].birds[0];
      check(bird0.clock > 0 && bird0.course == -1, "production route initialized");
      auto initial = flockText(app.sailLife);
      for (int modal = 0; modal < 6; ++modal) {
        app.paused = modal == 0;
        app.help = modal == 1;
        app.settings = modal == 2;
        app.packUI.open = modal == 3;
        if (modal == 4)
          app.front.nav.page = startup::Page::Title;
        if (modal == 5) {
          app.front.nav.page = startup::Page::Game;
          app.front.nav.visible = false;
        }
        app.step(.1, false, false);
        check(flockText(app.sailLife) == initial, "all modals/focus loss freeze route exactly");
      }
      app.paused = app.help = app.settings = app.packUI.open = false;
      app.front.nav.page = startup::Page::Game;
      app.front.nav.visible = true;
      app.player.putOnSurface(app.world, app.world.spawnX);
      auto before = app.sailLife.pairs[0].birds[0].clock;
      app.step(.1, false, false);
      check(!app.prairieLife.groups[0].active && app.sailLife.pairs[0].birds[0].clock > before,
            "birds advance off camera even when herd dormant");
      app.player.putOnSurface(app.world, site.x + 115);
      auto snap = app.snapshot();
      auto raw = serializePrototype(app.world, app.player, app.bag, &snap);
      auto parsed = parsePrototype(raw);
      check(parsed.version == 24 && parsed.meta.sails, "v15 writes bird continuation");
      initial = flockText(app.sailLife);
      app.restoreRecord(parsed);
      check(flockText(app.sailLife) == initial, "exact application save/load");
      // Bank import/export is the normal native envelope, not a new ad-hoc bird sidecar.
      auto bank = encodeBank({BankEntry{raw, snap.timestamp, 0}}, true);
      auto rows = decodeBank(bank, true);
      check(rows.size() == 1 && flockText(*parsePrototype(rows[0].raw).meta.sails) == initial,
            "native bank preserves bird snapshot");
      auto resumed = app.sailLife;
      Habitat resumedHabitat;
      botany::Library resumedLibrary;
      auto base = regenerate(app.activeIdentity);
      sail::Weather wet; // physical continuation under the same inputs
      for (int i = 0; i < 1800; ++i) {
        wet = {i % 400 < 70, i % 400 >= 70 && i % 400 < 300, i % 400 < 300 ? .8 : 0};
        std::optional<Eye> eye;
        if (i % 270 > 190)
          eye = Eye{app.sailLife.pairs[0].birds[0].x, app.sailLife.pairs[0].birds[0].y - 5};
        Base home{app.access.x, true, std::nullopt};
        app.sailLife.step(app.world, app.art.vegetation().nativeBiomes, app.art.vegetation().nativeTrees, app.sailHabitat,
                          app.art.vegetation().treeLibrary, wet, eye, home, 1. / 30);
        resumed.step(app.world, app.art.vegetation().nativeBiomes, app.art.vegetation().nativeTrees, resumedHabitat,
                     resumedLibrary, wet, eye, home, 1. / 30);
        check(flockText(app.sailLife) == flockText(resumed),
              "deterministic full route continuation");
        if (i % 41 == 0) {
          std::istringstream in(flockText(resumed));
          resumed = sail::read(in, base, app.prairieLife, app.art.vegetation().nativeTrees.size());
          resumedHabitat.reset();
        }
      }
      // Historical v13 gardens must NOT receive birds when opened and subsequently saved as14.
      snap = app.snapshot();
      snap.sails.reset();
      snap.heat.reset();
      snap.water.reset();
      snap.lava.reset(); snap.combat.reset(); snap.scorch.reset();snap.inLava=false;
      snap.book.reset();
      auto legacy = serializePrototype(app.world, app.player, app.bag, &snap);
      check(parsePrototype(legacy).version == 13, "explicit v13 with ground herd only");
      app.restoreRecord(parsePrototype(legacy));
      check(app.prairieLife.groups.size() == 1 && !app.sailLife.enabled &&
                app.sailLife.pairs.empty(),
            "v13 preserves ground family without inserting birds");
      snap = app.snapshot();
      app.restoreRecord(parsePrototype(serializePrototype(app.world, app.player, app.bag, &snap)));
      check(!app.sailLife.enabled && app.sailLife.pairs.empty(),
            "historical optout survives14write/reload");
      app.config.seed = 27;
      app.newGame();
      app.player.putOnSurface(app.world, site.x + 115);
      app.step(.01, false, false);
      snap = app.snapshot();
      raw = serializePrototype(app.world, app.player, app.bag, &snap);
      initial = flockText(app.sailLife);
      auto terrain = app.world.tiles;
      auto begin = raw.find("SAILS14 "), end = raw.find("META2 ", begin);
      std::vector<std::vector<std::string>> fields;
      std::istringstream lines(raw.substr(begin, end - begin));
      std::string line;
      while (std::getline(lines, line)) {
        std::istringstream words(line);
        std::vector<std::string> values;
        std::string v;
        while (words >> v)
          values.push_back(v);
        fields.push_back(values);
      }
      struct Mutation {
        int row, col;
        const char *value;
      };
      for (const auto &m : std::vector<Mutation>{
               {0, 1, "2"},    {0, 1, "0"},    {0, 2, "5"},         {0, 2, "0"},
               {1, 0, "0"},    {2, 0, "0"},    {2, 0, "1.5"},       {2, 1, "1"},
               {2, 2, "9000"}, {2, 3, "nan"},  {2, 3, "-1"},        {2, 4, "inf"},
               {2, 5, "1.1"},  {2, 6, "-1"},   {2, 6, "1e15"},      {2, 7, "2"},
               {2, 8, "1e30"}, {2, 9, "-1"},   {2, 10, "1e9"},      {2, 11, "1e7"},
               {2, 12, "2"},   {2, 13, "nan"}, {2, 14, "teleport"}, {2, 15, "attack"},
               {2, 16, "2"}}) {
        auto f = fields;
        f[m.row][m.col] = m.value;
        std::string block;
        for (const auto &r : f) {
          for (const auto &v : r)
            block += v + " ";
          block += '\n';
        }
        auto bad = raw.substr(0, begin) + block + raw.substr(end);
        bad = bad.substr(0, bad.find("CHECKSUM "));
        bad += "CHECKSUM " + std::to_string(saveChecksum(bad)) + "\n";
        bool reject = false;
        try {
          app.restoreRecord(parsePrototype(bad));
        } catch (...) {
          reject = true;
        }
        check(reject && flockText(app.sailLife) == initial && app.world.tiles == terrain,
              "malformed bird fields fail before changing live world");
      }
      // A cut planted tree is omitted by Garden; live later plant indices compact on reload.
      // Bird references must be remapped without changing the next physical motion.
      auto &trees = app.art.vegetation().nativeTrees;
      size_t nativeCount = trees.size();
      auto removed = trees.front();
      removed.planted = 1;
      removed.cut = 1;
      trees.push_back(removed);
      std::optional<generation::Tree> live;
      for (int x = 0; x < app.world.cols && !live; ++x)
        live = cultivation::candidate(app.world, app.art.vegetation().nativeBiomes, app.art.vegetation().sterile, trees, x);
      check(bool(live), "live planted support candidate");
      trees.push_back(*live);
      check(trees.back().planted == 1, "candidate is planted");
      for (int i = 0; i < 2; ++i) {
        auto &b = app.sailLife.pairs[0].birds[i];
        auto &t = trees[nativeCount + i];
        b.course = b.side;
        b.id = "V/" + std::to_string(site.tx) + (b.side < 0 ? "/a" : "/b");
        b.x = t.x;
        b.y = t.y - 40;
        b.u = wrapDelta(site.x, b.x, app.world.width());
        b.mode = "posada";
        b.reason = "lluvia";
        b.perch = Perch{b.x, b.y, b.u, int(nativeCount + i), true};
        b.avoid = b.perch;
      }
      auto untouched = app.sailLife;
      auto oldTrees = trees;
      snap = app.snapshot();
      auto compactRaw = serializePrototype(app.world, app.player, app.bag, &snap);
      auto compact = parsePrototype(compactRaw);
      check(compact.meta.sails->pairs[0].birds[0].perch->tree == -2 &&
                compact.meta.sails->pairs[0].birds[1].perch->tree == int(nativeCount),
            "snapshot compacts live plant refs and marks omitted dead supports");
      app.restoreRecord(compact);
      check(app.art.vegetation().nativeTrees.size() == nativeCount + 1,
            "cut planted support omitted, live support restored");
      Habitat oldHab;
      botany::Library oldLib;
      for (int i = 0; i < 90; ++i) {
        Base home{app.access.x, true, std::nullopt};
        sail::Weather rain{false, true, .8};
        untouched.step(app.world, app.art.vegetation().nativeBiomes, oldTrees, oldHab, oldLib, rain,
                       std::nullopt, home, 1. / 30);
        app.sailLife.step(app.world, app.art.vegetation().nativeBiomes, app.art.vegetation().nativeTrees, app.sailHabitat,
                          app.art.vegetation().treeLibrary, rain, std::nullopt, home, 1. / 30);
        check(flockText(sail::capture(untouched, oldTrees)) ==
                  flockText(sail::capture(app.sailLife, app.art.vegetation().nativeTrees)),
              "cut/replanted tree save preserves physical continuation");
      }
      // Actual newly mined perch release and proximity release, no synthetic supporting soil.
      auto &b0 = app.sailLife.pairs[0].birds[0];
      double gx = site.x, gy = prairie::ground(app.world, gx);
      b0.x = gx;
      b0.y = gy;
      b0.u = wrapDelta(site.x, gx, app.world.width());
      b0.mode = "posada";
      b0.reason = "lluvia";
      b0.perch = Perch{gx, gy, b0.u, -1, true};
      check(app.world.mine(site.tx, int(gy / TILE)) != 0, "excavate ground support");
      app.sailLife.step(app.world, app.art.vegetation().nativeBiomes, app.art.vegetation().nativeTrees, app.sailHabitat,
                        app.art.vegetation().treeLibrary, sail::Weather{false, true, .8}, std::nullopt,
                        Base{app.access.x, true, std::nullopt}, .01);
      check(!b0.perch && b0.up > 0 && b0.mode == "traslado",
            "mined perch causes physical lift, not teleport");
      // All draw paths retain clocks/physical population; no newly allocated pose textures.
      app.config.seed = 27;
      app.newGame();
      app.player.putOnSurface(app.world, site.x + 115);
      app.step(.01, false, false);
      app.cameraX = site.x - 240;
      app.cameraY = site.y - 182;
      initial = flockText(app.sailLife);
      for (int quality = 0; quality < 6; ++quality)
        for (int res : {0, 3, 6}) {
          app.config.quality = quality;
          app.config.resolution = res;
          app.config.zoom = quality % 2 ? 75 : 125;
          app.applyResolution(true);
          app.syncView();
          app.render(-1);
          check(app.sailDraws > 0 && flockText(app.sailLife) == initial,
                "quality/zoom/resolution draw without changing clocks");
          check(app.art.vegetation().treeLibrary.cache.size() <= 48 && app.art.pictures.size() <= 48,
                "existing botanical/LRU bounds");
          ++frames;
        }
      app.config.resolution = 3;
      app.config.quality = 2;
      app.config.zoom = 100;
      app.applyResolution(true);
      app.syncView();
      app.render(-1);
      app.ink.present(win);
      app.ink.capture(win, "qa/sails-live32.bmp");
      for (const char *type : planetTypes) {
        app.config.planetType = type;
        app.newGame();
        check(app.sailLife.enabled &&
                  (std::string(type) == "garden" ? app.sailLife.pairs.size() == 1
                                                 : app.sailLife.pairs.empty()),
              "birds only in historical primary garden groups");
      }
      app.reliefArt.destroy(app.ink);
      app.lightArt.destroy(app.ink);
      app.art.destroy(app.ink);
      app.front.destroy(app.ink);
    }
    check(glGetError() == GL_NO_ERROR, "GL errors");
    SDL_GL_DeleteContext(gl);
    SDL_DestroyWindow(win);
    SDL_Quit();
    std::filesystem::remove_all(root);
    std::cout
        << "PASS sails game bits=" << sizeof(void *) * 8 << " checks=" << checks
        << " frames=" << frames << " maxRGB=" << maxRGB
        << " offscreen/perches/plant-remap/mining/modal/v14/legacy/bank/transaction GL_ERRORS=0\n";
    return 0;
  } catch (const std::exception &e) {
    std::cerr << "FAIL sails game " << e.what() << '\n';
    SDL_Quit();
    return 1;
  }
}

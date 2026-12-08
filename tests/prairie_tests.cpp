#include "../src/ship_surface.hpp"
#include "prairie_fixture.hpp"
int main() {
  try {
    int sitesN = 0, territories = 0, steps = 0, frames = 0, rays = 0;
    char tag;
    std::istringstream si(unzip("reference/prairie-1.6.7/sites.gz"));
    while (si >> tag) {
      check(tag == 'P', "planet tag");
      generation::Options o;
      int rows, n, sterile;
      double spawnX, spawnY, landing;
      si >> o.seed >> o.type >> o.width >> rows >> o.baseWidth >> spawnX >> spawnY >> landing >>
          sterile >> n;
      where = "sites " + o.type + "/" + std::to_string(o.seed) + "/" + std::to_string(o.width);
      generation::Planet p(o);
      check(p.world.rows == rows && p.sterile == bool(sterile), "world dimensions/sterile");
      near(p.world.spawnX, spawnX, "spawnX");
      near(p.world.spawnY, spawnY, "spawnY");
      for (auto t : p.world.tiles) {
        int v;
        si >> v;
        check(t == v, "original tiles");
      }
      for (auto s : p.world.surface) {
        double v;
        si >> v;
        near(s, v, "surface");
      }
      for (auto h : p.heights) {
        int v;
        si >> v;
        check(h == v, "height");
      }
      for (auto b : p.biomes) {
        int v;
        si >> v;
        check(int(b) == v, "biome");
      }
      size_t nt;
      si >> nt;
      check(p.trees.size() == nt, "trees count");
      for (const auto &t : p.trees) {
        int x, y, alto, ancho;
        double variante;
        std::string kind;
        si >> x >> y >> kind >> alto >> ancho >> variante;
        check(t.x == x && t.y == y && t.kind == kind && t.height == alto && t.width == ancho &&
                  t.variant == variante,
              "tree");
      }
      near(ship::berth(p.world, p.trees, p.world.spawnX + 96), landing,
           "native original ship landing");
      auto qs = sites(p, landing);
      check(qs.size() == size_t(n), "sites count");
      for (auto q : qs) {
        Site e;
        si >> e.tx >> e.x >> e.y >> e.rank >> e.seed;
        for (auto &v : e.ground)
          si >> v;
        check(q.tx == e.tx && q.seed == e.seed && q.ground == e.ground, "site exact identity");
        near(q.x, e.x, "site x");
        near(q.y, e.y, "site y");
        near(q.rank, e.rank, "site rank");
        ++territories;
      }
      check(bool(si), "sites stream");
      ++sitesN;
    }
    std::istringstream hi(unzip("reference/prairie-1.6.7/herd.gz"));
    int scenario = 0;
    while (hi >> tag) {
      check(tag == 'C', "herd case tag");
      int kind, tx;
      Site s;
      double clock;
      hi >> kind >> tx >> s.seed >> clock;
      where = "herd " + std::to_string(scenario);
      World w = fixture(kind);
      s.tx = tx;
      s.x = (tx + .5) * 16;
      s.y = ground(w, s.x);
      for (int j = 0; j < 13; ++j)
        s.ground[j] = ground(w, s.x + (j - 6) * 16);
      Group g = groupAt(w, s);
      near(g.clock, clock, "initial clock");
      for (const auto &a : g.herd)
        animalEq(a, readAnimal(hi));
      std::vector<generation::Biome> b(w.cols, generation::Prairie);
      std::vector<generation::Plant> plants(2);
      plants[0].x = w.cols * 8 + 5;
      plants[1].x = w.cols * 8 - 31;
      for (auto &pl : plants) {
        pl.y = 640;
        pl.kind = "hierba";
      }
      int step = 0;
      while (hi >> tag && tag != 'E') {
        where = "herd " + std::to_string(scenario) + " step " + std::to_string(step);
        check(tag == 'S', "step tag");
        double dt, ex, ey, power;
        int hasEye, gun, rain, cut, nr, ne;
        Weather wet;
        hi >> dt >> hasEye >> ex >> ey >> power >> gun >> rain >> wet.wet >> cut >> nr >> ne;
        wet.rain = rain;
        for (int j = 0; j < ne; ++j) {
          size_t k;
          hi >> k;
          w.tiles[k] = 0;
          w.refresh(k % w.cols);
        }
        std::vector<Patrol> robots(nr);
        for (auto &r : robots)
          hi >> r.x >> r.y >> r.hp >> r.state >> r.beam;
        for (auto &pl : plants)
          pl.cut = cut;
        std::optional<Eye> eye;
        if (hasEye)
          eye = Eye{ex, ey};
        g.clock += dt;
        herdStep(w, b, plants, g, wet, eye, power, gun, robots, dt);
        double ec;
        int close, closed, walking, here, away, hasSent, alarmed;
        uint32_t random;
        Pasture h;
        Sentinel sent;
        hi >> ec >> close >> closed >> random >> h.wait >> h.goal >> walking >> h.deadline >>
            h.scan >> h.interest >> h.fear >> h.turn >> h.recover >> here >> h.separation >>
            h.oldE >> h.look >> away >> h.reason >> hasSent >> sent.x >> sent.d >> alarmed;
        auto &a = *g.pasture;
        near(g.clock, ec, "clock");
        check(g.close == bool(close) && g.closed == bool(closed), "close/closed");
        check(a.rng.a == random, "rng state");
        check(a.walking == bool(walking) && a.here == bool(here) && a.away == away &&
                  a.reason == (h.reason == "-" ? "" : h.reason),
              "pasture discrete");
        near(a.wait, h.wait, "wait");
        near(a.goal, h.goal, "goal");
        near(a.deadline, h.deadline, "deadline");
        near(a.scan, h.scan, "scan");
        near(a.interest, h.interest, "interest");
        near(a.fear, h.fear, "fear");
        near(a.turn, h.turn, "turn");
        near(a.recover, h.recover, "recover");
        near(a.separation, h.separation, "separation");
        near(a.oldE, h.oldE, "oldE");
        near(a.look, h.look, "look");
        check(bool(a.sentinel) == bool(hasSent), "sentinel presence");
        if (a.sentinel) {
          near(a.sentinel->x, sent.x, "sentinel x");
          near(a.sentinel->d, sent.d, "sentinel d");
          check(a.sentinel->alarmed == bool(alarmed), "sentinel alarm");
        }
        for (const auto &q : g.herd)
          animalEq(q, readAnimal(hi));
        check(bool(hi), "herd stream");
        ++step;
        ++steps;
      }
      ++scenario;
    }
    std::istringstream ri(unzip("reference/prairie-1.6.7/rays.gz"));
    int kind;
    double x, y, dx, dy, want;
    while (ri >> kind >> x >> y >> dx >> dy >> want) {
      where = "ray " + std::to_string(rays);
      near(firstWall(fixture(kind), x, y, dx, dy), want, "firstWall");
      ++rays;
    }
    std::ifstream ai("reference/prairie-1.6.7/art.txt");
    auto rgba = unzip("reference/prairie-1.6.7/rgba.gz");
    while (ai >> kind) {
      where = "pose " + std::to_string(frames);
      auto a = readAnimal(ai);
      std::vector<uint8_t> out(128 * 96 * 4);
      tripod(fixture(kind), a, 56, 78, [&](double x, double y, double w, double h, const char *c) {
        unsigned rgb = std::stoul(c + 1, nullptr, 16);
        int l = std::max(0, int(std::floor(x))), t = std::max(0, int(std::floor(y))),
            r = std::min(128, int(std::ceil(x + w))), b = std::min(96, int(std::ceil(y + h)));
        for (int yy = t; yy < b; ++yy)
          for (int xx = l; xx < r; ++xx) {
            auto k = (yy * 128 + xx) * 4;
            out[k] = rgb >> 16;
            out[k + 1] = rgb >> 8;
            out[k + 2] = rgb;
            out[k + 3] = 255;
          }
      });
      check((frames + 1) * out.size() <= rgba.size(), "rgba bounds");
      for (size_t j = 0; j < out.size(); ++j)
        check(out[j] == uint8_t(rgba[frames * out.size() + j]), "RGBA byte " + std::to_string(j));
      ++frames;
    }
    check(sitesN == 119 && territories > 0 && steps == 19200 && rays == 3000 && frames == 512,
          "corpus complete");
    std::cout << "PASS prairie " << sizeof(void *) * 8 << "bit checks=" << checks
              << " sites=" << sitesN << " territories=" << territories << " steps=" << steps
              << " rays=" << rays << " poses=" << frames << " RGBA=exact\n";
  } catch (const std::exception &e) {
    std::cerr << "FAIL prairie " << e.what() << '\n';
    return 1;
  }
}

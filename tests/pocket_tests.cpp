#include "../src/prairie_state.hpp"
#include "../src/sail_state.hpp"
#include <iostream>
#include <map>
#include <zlib.h>
using namespace vy;
int main() {
  try {
    gzFile f = gzopen("reference/pocket-1.6.7/sites.txt.gz", "rb");
    if (!f)
      throw std::runtime_error("Missing pocket corpus");
    std::string all;
    char buf[65536];
    int n;
    while ((n = gzread(f, buf, sizeof buf)) > 0)
      all.append(buf, n);
    gzclose(f);
    std::istringstream in(all);
    int checks = 0, cases = 0, found = 0, savedHits = 0;
    double maxError = 0;
    auto ck = [&](bool ok, const char *s) {
      ++checks;
      if (!ok)
        throw std::runtime_error(s);
    };
    uint32_t seed;
    std::string type;
    int width, base, mode, own, nwet, nreserved, has;
    std::optional<generation::Planet> p;
    uint32_t oldSeed = 0;
    std::string oldType;
    int oldWidth = 0;
    while (in >> seed >> type >> width >> base) {
      double landing, door;
      in >> landing >> door >> mode >> own >> nwet;
      std::set<int> wet;
      for (int i = 0; i < nwet; ++i) {
        int k;
        in >> k;
        wet.insert(k);
      }
      in >> nreserved;
      std::vector<std::pair<double, double>> occupied;
      for (int i = 0; i < nreserved; ++i) {
        double x, r;
        in >> x >> r;
        occupied.push_back({x, r});
      }
      in >> has;
      if (!p || seed != oldSeed || type != oldType || width != oldWidth) {
        generation::Options o;
        o.seed = seed;
        o.type = type;
        o.width = width;
        o.baseWidth = base;
        p.emplace(o);
        oldSeed = seed;
        oldType = type;
        oldWidth = width;
      }
      auto signature = generation::signature(p->world);
      auto q = prairie::pocket(*p, landing, door, occupied, wet,
                               own == -2 ? std::nullopt : std::optional<int>(own));
      ck(bool(q) == bool(has), "Original pocket existence differs");
      if (has) {
        double tx, x, y, rank, qs;
        in >> tx >> x >> y >> rank >> qs;
        ck(q->tx == tx && q->seed == qs && q->compact, "Original identity differs");
        for (auto z :
             std::array<std::pair<double, double>, 3>{{{q->x, x}, {q->y, y}, {q->rank, rank}}}) {
          maxError = std::max(maxError, std::abs(z.first - z.second));
          if (std::abs(z.first - z.second) >= 1e-9)
            std::cerr << std::setprecision(17) << "CASE " << seed << " " << type << " " << width
                      << " mode=" << mode << " own=" << own << " actual=" << z.first
                      << " expected=" << z.second << " landing=" << landing << " door=" << door
                      << " tx=" << q->tx << "\n";
          ck(std::abs(z.first - z.second) < 1e-9, "Original position/rank differs");
        }
        for (double h : q->ground) {
          double expected;
          in >> expected;
          ck(h == expected, "Original footprint differs");
        }
        ++found;
        if (own >= 0)
          ++savedHits;
        if (own == -2 && mode == 0 && prairie::sites(*p, landing).empty()) {
          prairie::Life life;
          life.reset(*p, landing);
          life.settle(*p, landing, door);
          ck(life.pocketTx == q->tx && life.groups.size() == 1, "Life settlement");
          auto &g = life.groups[0];
          ck(g.herd[0].u == -38 && g.herd[1].u == 38 && !g.herd[2].hidden,
             "Three grounded tripods");
          ck(!prairie::floor(p->world, p->biomes, g.site, 54, 3) &&
                 bool(prairie::floor(p->world, p->biomes, g.site, 38, 15)),
             "Compact range");
          sail::Flock birds;
          birds.reset(*p, life);
          ck(birds.pairs.size() == 1, "Two birds");
          std::ostringstream out;
          out << std::setprecision(17);
          prairie::write(out, life);
          std::istringstream back(out.str());
          auto loaded = prairie::read(back, *p);
          ck(loaded.pocketTx == life.pocketTx && loaded.groups[0].site.compact,
             "Compact save roundtrip");
        }
      }
      ck(signature == generation::signature(p->world), "Survey changed terrain");
      ++cases;
    }
    ck(cases > 10000 && found > 100 && savedHits > 10, "Corpus coverage");
    {
      gzFile motion = gzopen("reference/pocket-1.6.7/motion.txt.gz", "rb");
      ck(motion, "Missing compact motion corpus");
      std::string text;
      while ((n = gzread(motion, buf, sizeof buf)) > 0)
        text.append(buf, n);
      gzclose(motion);
      std::istringstream m(text);
      std::string tag;
      std::optional<generation::Planet> planet;
      prairie::Group group;
      int steps = 0;
      auto eq = [&](double a, double b) {
        maxError = std::max(maxError, std::abs(a - b));
        ck(std::abs(a - b) < 1e-7, "Original compact motion differs");
      };
      while (m >> tag) {
        if (tag == "C") {
          generation::Options opts;
          int extra;
          prairie::Site st;
          opts.type = "garden";
          m >> opts.seed >> extra >> st.tx >> st.seed >> st.x >> st.y >> st.rank;
          opts.width = 256 + extra;
          opts.baseWidth = 256;
          planet.emplace(opts);
          for (auto &h : st.ground)
            m >> h;
          st.compact = true;
          group = prairie::groupAt(planet->world, st);
        } else {
          double dt, wet, flash, power, clock, goal, fear;
          int rain, close, closed;
          prairie::Eye eye;
          std::string reason;
          m >> dt >> rain >> wet >> eye.x >> eye.y >> flash >> power >> clock >> close >> closed >>
              goal >> fear >> reason;
          group.clock += dt;
          prairie::herdStep(planet->world, planet->biomes, planet->plants, group, {bool(rain), wet},
                            eye, power, flash > 0, {}, dt);
          eq(group.clock, clock);
          eq(group.close, close);
          eq(group.closed, closed);
          eq(group.pasture->goal, goal);
          eq(group.pasture->fear, fear);
          ck(group.pasture->reason == (reason == "-" ? "" : reason),
             "Original compact fear reason differs");
          for (auto &a : group.herd) {
            double u, x, y, dir, phase, gait, lift, walk, hidden, feed, bite;
            std::string mode, task;
            m >> u >> x >> y >> dir >> phase >> gait >> lift >> walk >> hidden >> mode >> task >>
                feed >> bite;
            eq(a.u, u);
            eq(a.x, x);
            eq(a.y, y);
            eq(a.dir, dir);
            eq(a.phase, phase);
            eq(a.gait, gait);
            eq(a.lift, lift);
            eq(a.walk, walk);
            eq(a.hidden, hidden);
            eq(a.feed, feed);
            eq(a.bite, bite);
            ck(a.mode == mode && a.task == (task == "-" ? "" : task),
               "Original compact task differs");
          }
          ++steps;
        }
      }
      ck(steps == 5400, "Compact motion coverage");
    }
    // Runtime wrapper must pass real shot/patrol data rather than hardcoded false/empty.
    generation::Options o;
    o.seed = 1;
    o.type = "garden";
    generation::Planet garden(o);
    double landing = ship::berth(garden.world, garden.trees, garden.world.spawnX + 96);
    prairie::Life life;
    life.reset(garden, landing);
    life.settle(garden, landing, ship::foot(garden.world, landing));
    // Independent flat geometry fixture exercises wrapper without forcing procedural placement.
    World w;
    w.cols = 128;
    w.rows = 80;
    w.tiles.assign(128 * 80, 0);
    w.surface.assign(128, 640);
    for (int y = 40; y < 80; ++y)
      for (int x = 0; x < 128; ++x)
        w.tiles[y * 128 + x] = 1;
    prairie::Site site;
    site.tx = 64;
    site.x = 1032;
    site.y = 640;
    site.seed = 123;
    site.ground.fill(640);
    std::vector<generation::Biome> b(128, generation::Prairie);
    std::vector<generation::Plant> plants;
    prairie::Life a;
    a.enabled = true;
    a.groups.push_back(prairie::groupAt(w, site));
    auto quiet = a;
    prairie::Eye eye{site.x + 100, 610};
    a.step(w, b, plants, .05, site.x, 640, 480, 270, 0, true, eye, {}, 0, true);
    quiet.step(w, b, plants, .05, site.x, 640, 480, 270, 0, true, eye, {}, 0, false);
    ck(a.groups[0].pasture && a.groups[0].pasture->reason == "disparo" &&
           quiet.groups[0].pasture->reason != "disparo",
       "Shot reaches senses");
    prairie::Life patrol;
    patrol.enabled = true;
    patrol.groups.push_back(prairie::groupAt(w, site));
    patrol.step(w, b, plants, .05, site.x, 640, 480, 270, 0, true, std::nullopt, {}, 0, false,
                {{site.x + 70, 610, 30, 1, "aviso", "D/test"}});
    ck(patrol.groups[0].pasture->reason == "centinela", "Patrol wrapper reaches senses");
    std::cout << "POCKET46_PASS cases=" << cases << " checks=" << checks << " sites=" << found
              << " savedHits=" << savedHits << " maxError=" << maxError << '\n';
  } catch (const std::exception &e) {
    std::cerr << "POCKET46_FAIL " << e.what() << '\n';
    return 1;
  }
}

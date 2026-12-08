#include "../src/sail_state.hpp"
#include "sails_fixture.hpp"
using namespace sailsQA;
int main() {
  try {
    int crowns = 0, steps = 0, poses = 0;
    World w = fixture(0);
    botany::Library library;
    std::ifstream ci("reference/sails-1.6.7/crowns.txt");
    while (ci.peek() != EOF) {
      auto t = tree(ci);
      if (!ci)
        break;
      int bio, n;
      ci >> bio >> n;
      where = "crown " + t.kind + "/" + std::to_string(crowns);
      std::vector<generation::Tree> trees{t};
      std::vector<generation::Biome> biomes(w.cols, generation::Biome(bio));
      Habitat habitat;
      const auto &qs = habitat.crown(w, biomes, trees, 0, library);
      check(qs.count == n, "crown count");
      for (int j = 0; j < n; ++j) {
        double x, y;
        ci >> x >> y;
        near(qs.points[j].x, x, "crown x");
        near(qs.points[j].y, y, "crown y");
      }
      ++crowns;
    }
    std::istringstream in(unzip("reference/sails-1.6.7/routes.gz"));
    char tag;
    while (in >> tag) {
      check(tag == 'C', "case tag");
      int kind, scenario, nt, ng;
      in >> kind >> scenario >> nt >> ng;
      w = fixture(kind);
      std::vector<generation::Biome> biomes(w.cols);
      for (auto &b : biomes) {
        int v;
        in >> v;
        b = generation::Biome(v);
      }
      std::vector<generation::Tree> trees;
      for (int i = 0; i < nt; ++i)
        trees.push_back(tree(in));
      Flock flock;
      flock.enabled = true;
      for (int i = 0; i < ng; ++i) {
        prairie::Site s;
        in >> s.tx >> s.seed;
        s.x = (s.tx + .5) * TILE;
        s.y = ground(w, s.x);
        for (int j = 0; j < 13; ++j)
          s.ground[j] = ground(w, s.x + (j - 6) * TILE);
        auto pair = pairAt(w, trees, s);
        for (const auto &b : pair.birds)
          birdEq(b, bird(in));
        flock.pairs.push_back(pair);
      }
      Habitat habitat;
      int step = 0;
      while (in >> tag && tag != 'E') {
        where = "route " + std::to_string(scenario) + " step " + std::to_string(step);
        check(tag == 'S', "step tag");
        double dt, ex, ey, habX;
        int soon, rain, eye, landed, hab, ne;
        sail::Weather weather;
        Base base;
        in >> dt >> soon >> rain >> weather.wet >> eye >> ex >> ey >> base.shipX >> landed >> hab >>
            habX >> ne;
        weather.soon = soon;
        weather.rain = rain;
        base.landed = landed;
        if (hab)
          base.habX = habX;
        std::optional<prairie::Eye> e;
        if (eye)
          e = prairie::Eye{ex, ey};
        for (int i = 0; i < ne; ++i) {
          std::string event;
          in >> event;
          if (event == "cut") {
            int j;
            in >> j;
            trees.at(j).cut = 1;
          } else if (event == "phase") {
            int j, v;
            in >> j >> v;
            trees.at(j).phase = v;
          } else if (event == "add")
            trees.push_back(tree(in));
          else if (event == "mine") {
            size_t k;
            in >> k;
            w.tiles.at(k) = 0;
            w.refresh(k % w.cols);
          } else
            check(false, "unknown event");
        }
        flock.step(w, biomes, trees, habitat, library, weather, e, base, dt);
        for (const auto &g : flock.pairs)
          for (const auto &b : g.birds)
            birdEq(b, bird(in));
        if (step % 97 == 0) {
          generation::Planet original;
          original.world = w;
          original.biomes = biomes;
          original.trees = trees;
          prairie::Life life;
          life.enabled = true;
          for (const auto &g : flock.pairs) {
            prairie::Group q;
            q.site = g.site;
            life.groups.push_back(q);
          }
          std::ostringstream out;
          out << std::setprecision(17);
          sail::write(out, flock);
          std::istringstream stream(out.str());
          auto resumed = sail::read(stream, original, life, trees.size());
          for (size_t j = 0; j < flock.pairs.size(); ++j)
            for (int k = 0; k < 2; ++k)
              birdEq(resumed.pairs[j].birds[k], flock.pairs[j].birds[k]);
          flock = std::move(resumed);
          habitat.reset();
        }
        check(bool(in), "complete route row");
        ++step;
        ++steps;
      }
    }
    std::ifstream ai("reference/sails-1.6.7/art.txt");
    auto rgba = unzip("reference/sails-1.6.7/rgba.gz");
    Bird b;
    while (ai >> b.dir >> b.mode >> b.fold >> b.clock >> b.phase) {
      where = "pose " + std::to_string(poses);
      std::vector<uint8_t> out(96 * 64 * 4);
      velaria(b, 48, 48, [&](double x, double y, double w, double h, const char *c) {
        unsigned rgb = std::stoul(c + 1, nullptr, 16);
        for (int yy = std::max(0, int(std::floor(y))); yy < std::min(64, int(std::ceil(y + h)));
             ++yy)
          for (int xx = std::max(0, int(std::floor(x))); xx < std::min(96, int(std::ceil(x + w)));
               ++xx) {
            size_t k = (yy * 96 + xx) * 4;
            out[k] = rgb >> 16;
            out[k + 1] = rgb >> 8;
            out[k + 2] = rgb;
            out[k + 3] = 255;
          }
      });
      check((poses + 1) * out.size() <= rgba.size(), "rgba bounds");
      for (size_t j = 0; j < out.size(); ++j)
        check(out[j] == uint8_t(rgba[poses * out.size() + j]),
              "exact velaria RGBA byte " + std::to_string(j));
      ++poses;
    }
    check(crowns == 192 && steps == 28800 && poses == 896, "all original corpus");
    std::cout << "PASS sails " << sizeof(void *) * 8 << "bit checks=" << checks
              << " crowns=" << crowns << " steps=" << steps << " bird_states=" << steps * 4
              << " poses=" << poses << " RGBA=exact\n";
    return 0;
  } catch (const std::exception &e) {
    std::cerr << "FAIL sails " << e.what() << '\n';
    return 1;
  }
}

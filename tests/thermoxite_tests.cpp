#include "../src/harvest.hpp"
#include "../src/thermoxite.hpp"
#include <iostream>
#include <sstream>
using namespace vy;
int main() {
  try {
    int checks = 0, worlds = 0, facets = 0, veins = 0;
    auto check = [&](bool b, const char *s) {
      ++checks;
      if (!b)
        throw std::runtime_error(s);
    };
    std::ifstream f("reference/thermoxite-1.6.7/survey.txt");
    check(bool(f), "oracle");
    std::string tag, type;
    while (f >> tag) {
      check(tag == "W", "world tag");
      uint32_t seed;
      int width, base, reserved, n;
      double berth;
      f >> seed >> type >> width >> base >> berth >> reserved >> n;
      generation::Options o;
      o.seed = seed;
      o.type = type;
      o.width = width;
      o.baseWidth = base;
      generation::Planet p(o);
      World w = p.world;
      auto v = type == "scorched"
                   ? heat::survey(w, p.heights, berth, base,
                                  reserved ? std::vector<int>{1, 50, 150} : std::vector<int>{})
                   : std::vector<heat::Vein>{};
      check(int(v.size()) == n, "survey count");
      heat::Record r{type == "scorched", v};
      for (auto q : v) {
        int tx, ty, top, prior, variant;
        f >> tag >> tx >> ty >> top >> prior >> variant;
        if (q.tx != tx || q.ty != ty || q.top != top || q.prior != prior || q.variant != variant)
          std::cerr << "world " << seed << " " << width << " " << base << " reserved " << reserved
                    << " actual " << q.tx << " " << q.ty << " " << q.top << " " << q.prior
                    << " expected " << tx << " " << ty << " " << top << " " << prior << "\n";
        check(tag == "V" && q.tx == tx && q.ty == ty && q.top == top && q.prior == prior &&
                  q.variant == variant,
              "original placement/order/prior/variant");
        check(w.at(tx, ty) == 15, "installed");
        ++veins;
      }
      for (int j = 0; j < n * 26; ++j) {
        if (j == n * 25)
          for (auto q : v)
            w.mine(q.tx, q.ty);
        double x, y;
        int expected;
        f >> tag >> x >> y >> expected;
        auto a = heat::facet(w, r, x, y);
        check(tag == "F" && (a ? a->x : -1) == expected, "original facet/exposure/wrap/removed");
        ++facets;
      }
      ++worlds;
    }
    struct Rect {
      double x, y, w, h;
      std::string c;
    };
    std::ifstream art("reference/thermoxite-1.6.7/art.txt");
    int rects = 0;
    for (int variant = 0; variant < 3; ++variant) {
      std::vector<Rect> native;
      heat::crystal(variant, 8, 64, [&](double x, double y, double w, double h, const char *c) {
        native.push_back({x, y, w, h, c});
      });
      for (auto a : native) {
        int v;
        Rect b;
        art >> v >> b.x >> b.y >> b.w >> b.h >> b.c;
        if (b.w < 0) {
          b.x += b.w;
          b.w = -b.w;
        }
        check(bool(art) && v == variant && a.x == b.x && a.y == b.y && a.w == b.w && a.h == b.h &&
                  a.c == b.c,
              "original transformed art rect");
        ++rects;
      }
    }
    check(!(art >> tag), "no omitted art");
    generation::Options o;
    o.type = "scorched";
    generation::Planet p(o);
    World w = p.world;
    heat::Record r{true, heat::survey(w, p.heights, w.spawnX + 96, p.options.baseWidth)};
    heat::validate(r, p, w.spawnX + 96);
    check(!r.veins.empty(), "deposits");
    auto q = r.veins.front();
    Inventory bag;
    auto before = w.tiles;
    for (auto &s : bag.slots) {
      s.id = 6;
      s.n = 64;
    }
    check(!mineToInventory(w, bag, {q.tx, q.ty, 15}, 5) && w.tiles == before, "full bag atomic");
    bag.slots[0] = {2, 60, false};
    check(!mineToInventory(w, bag, {q.tx, q.ty, 15}, 5) && w.tiles == before && bag.count(2) == 60,
          "four free units insufficient atomic");
    bag = Inventory{};
    check(mineToInventory(w, bag, {q.tx, q.ty, 15}, tileYield(15, "scorched")) == 15 &&
              bag.count(2) == 5,
          "exact five units");
    check(!mineToInventory(w, bag, {q.tx, q.ty, 15}, 5) && bag.count(2) == 5, "no duplicate");
    int draws = heat::draw(w, r, 0, 0, 0, 0, [](double, double, double, double, const char *) {});
    check(draws == 0, "offscreen");
    auto bad = r;
    bad.veins[0].tx = -1;
    bool rejected = false;
    try {
      heat::validate(bad, p, w.spawnX + 96);
    } catch (...) {
      rejected = true;
    }
    check(rejected, "corrupt deposit rejected");
    std::ostringstream encoded;
    heat::write(encoded, r);
    std::istringstream in(encoded.str());
    auto decoded = heat::read(in);
    heat::validate(decoded, p, w.spawnX + 96);
    check(decoded.veins.size() == r.veins.size(), "record roundtrip");
    for (const char *malformed :
         {"HEAT16 -1 0", "HEAT16 2 0", "HEAT16 1 -1", "HEAT16 1 4097", "HEAT16 1 1 0 1"}) {
      std::istringstream f(malformed);
      bool rejected = false;
      try {
        (void)heat::read(f);
      } catch (...) {
        rejected = true;
      }
      check(rejected, "malformed record rejected");
    }
    bad = r;
    bad.enabled = false;
    rejected = false;
    try {
      heat::validate(bad, p, w.spawnX + 96);
    } catch (...) {
      rejected = true;
    }
    check(rejected, "disabled deposits rejected");
    std::cout << "THERMOXITE_CPU_PASS=1 CHECKS=" << checks << " WORLDS=" << worlds
              << " VEINS=" << veins << " FACETS=" << facets << " ART_RECTS=" << rects << '\n';
  } catch (const std::exception &e) {
    std::cerr << e.what() << '\n';
    return 1;
  }
}

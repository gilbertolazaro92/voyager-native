#include "../src/field_book_ui.hpp"
#include "../src/pc_guide.hpp"
#include <fstream>
#include <iostream>
int main() {
  try {
    int checks = 0;
    auto check = [&](bool b, const char *s) {
      ++checks;
      if (!b)
        throw std::runtime_error(s);
    };
    using namespace vy;
    using namespace vy::startup;
    std::ifstream f("reference/pc-guide-1.6.7/geometry.txt");
    check(bool(f), "original oracle exists");
    for (auto b : PCGuide::silhouette()) {
      int x, y, w, h;
      std::string c;
      check(bool(f >> x >> y >> w >> h >> c), "oracle row");
      check(x == b.x && y == b.y && w == b.w && h == b.h && c == b.color,
            "original rectangle/palette");
    }
    std::string extra;
    check(!(f >> extra), "original rectangle count");
    PCGuide g;
    g.show(false, -5);
    check(g.page == 0 && !g.pad, "show lower clamp");
    g.show(true, 8);
    check(g.page == 3 && g.pad, "show upper clamp");
    for (int p = 0; p < 4; ++p)
      for (bool pad : {false, true})
        for (bool es : {false, true}) {
          g.show(pad, p);
          auto rows = g.rows(es);
          check(rows.size() == 9, "9 supported lines");
          for (auto &s : rows) {
            check(!s.empty() && unicode(s).size() * 6 - 1 <= 250, "readable column bounds");
          }
          auto before = g.render(es).r.data;
          check(before == g.render(es).r.data, "pure deterministic render");
          check(g.page == p && g.pad == pad, "render not mutation");
          // No transparent holes within the opaque original panel; background must stay .94.
          for (int y = 31; y < 239; ++y)
            for (int x = 39; x < 441; ++x)
              check(before[(y * 480 + x) * 4 + 3] == 255, "opaque panel");
          check(before[3] == 240, "original .94 dimming");
          check(!g.command(1) && g.page == (p + 3) % 4, "previous wrap");
          check(!g.command(2) && g.page == p, "next wrap");
          check(!g.command(3) && g.pad != pad, "preview device switch");
          check(g.command(0), "back request");
        }
    for (int p = 0; p < 4; ++p)
      for (bool pad : {false, true})
        for (bool es : {false, true})
          check(unicode(PCGuide::hint(PCGuide::Context(p), pad, es)).size() * 6 <= 460, "HUD fits");
    for (int i = 0; i < 4; ++i) {
      auto b = PCGuide::button(i);
      check(b.contains(b.x, b.y) && !b.contains(b.x + b.w, b.y), "half-open hit region");
      for (int j = i + 1; j < 4; ++j) {
        auto c = PCGuide::button(j);
        check(b.x + b.w <= c.x || c.x + c.w <= b.x, "buttons disjoint");
      }
    }
    Inventory eva, hold(32);
    eva.add(6, 7);
    book::Field field;
    field.bind({}, eva, hold);
    field.data.unread.clear();
    check(BookUI::hud(field, true, true).r.data != BookUI::hud(field, true, true, true).r.data,
          "L3 HUD replaces K");
    PackUI pack;
    pack.show();
    check(pack.render(eva, true, &hold).r.data !=
              pack.render(eva, true, &hold, {}, false, true).r.data,
          "pad backpack legend");
    std::cout << "PC_GUIDE_CPU_PASS checks=" << checks << " panels=16 originalRects=14\n";
  } catch (const std::exception &e) {
    std::cerr << e.what() << '\n';
    return 1;
  }
}

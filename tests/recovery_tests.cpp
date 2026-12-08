#include "../src/foley_audio.hpp"
#include "../src/return_ui.hpp"
#include "../src/state.hpp"
#include <iostream>
#include <zlib.h>
using namespace vy;
int checks = 0;
void check(bool b, const char *s) {
  ++checks;
  if (!b)
    throw std::runtime_error(s);
}
std::string unzip(const char *p) {
  gzFile f = gzopen(p, "rb");
  check(bool(f), p);
  std::string s;
  char b[32768];
  int n;
  while ((n = gzread(f, b, sizeof b)) > 0)
    s.append(b, n);
  check(n == 0, "gzip");
  gzclose(f);
  return s;
}
Inventory readSlots(std::istream &i, int n = 16) {
  Inventory a;
  a.slots.resize(n);
  for (auto &s : a.slots) {
    int fav;
    i >> s.id >> s.n >> fav;
    s.favorite = fav;
  }
  check(bool(i), "slots stream");
  return a;
}
World fixture() {
  World w;
  w.cols = w.rows = 32;
  w.seed = 12345;
  w.tiles.assign(1024, 0);
  w.surface.assign(32, 352);
  for (int y = 22; y < 32; ++y)
    for (int x = 0; x < 32; ++x)
      w.tiles[y * 32 + x] = y == 31 ? 9 : 1;
  w.original = w.tiles;
  return w;
}
int main() {
  try {
    std::istringstream plans(unzip("reference/recovery-1.6.7/plans.txt.gz"));
    int count = 0;
    while (plans.peek() != EOF) {
      auto bag = readSlots(plans), load = readSlots(plans);
      int missing, n;
      plans >> missing >> n;
      auto ref = readSlots(plans, n);
      recovery::Row q;
      q.load = load.slots;
      auto p = recovery::plan(bag, q);
      check(p.missing == missing && p.slots == ref.slots,
            "original returnPlan all slots/favorites");
      for (int id = 0; id < 18; ++id) {
        int actual = 0;
        for (auto a : p.slots)
          if (a.id == id)
            actual += a.n;
        check(actual == bag.count(id) + load.count(id), "proposed merge conserves every resource");
      }
      ++count;
      plans >> std::ws;
    }
    check(count == 2500, "plan count");
    std::ifstream damage("reference/recovery-1.6.7/damage.txt");
    double distance;
    int expected;
    count = 0;
    while (damage >> distance >> expected) {
      check(recovery::Vital::damage(distance) == expected, "original fall damage");
      ++count;
    }
    check(count == 4000, "fall count");
    std::istringstream anchors(unzip("reference/recovery-1.6.7/anchors.txt.gz"));
    int queries = 0;
    for (int sc = 0; sc < 6; ++sc) {
      std::string tag;
      int index;
      anchors >> tag >> index;
      check(tag == "F" && index == sc, "anchor fixture");
      auto w = fixture();
      for (auto &t : w.tiles) {
        int n;
        anchors >> n;
        t = n;
      }
      for (auto &s : w.surface) {
        int n;
        anchors >> n;
        s = n * 16;
      }
      std::vector<float> crust(32, 352);
      water::Flow flow(w);
      if (sc >= 4) {
        for (int y = 18; y < 22; y++)
          for (int x = 0; x < 32; x++)
            flow.put(y * 32 + x, y == 18 ? 7 : 16);
        if (sc == 5) {
          generation::Planet p;
          p.world = w;
          p.heights.assign(32, 22);
          p.biomes.assign(32, generation::Tundra);
          flow.frost.attach(flow, p, false);
          flow.frost.sync(flow, w);
        }
      }
      recovery::Context c{w, flow, crust, 400, 352};
      for (int j = 0; j < 90; ++j) {
        double x, y, d;
        int safe, on;
        anchors >> x >> y >> d >> safe >> on;
        std::optional<recovery::Point> shore, anchor;
        if (on) {
          recovery::Point p;
          anchors >> p.x >> p.y;
          shore = p;
        }
        anchors >> on;
        if (on) {
          recovery::Point p;
          anchors >> p.x >> p.y;
          anchor = p;
        }
        check(bool(anchors), "anchor stream");
        check(c.depth({x, y}) == d, "original depth");
        check(c.safe({x, y}) == bool(safe), "original safe support");
        check(c.shore({x, y}) == shore, "original connected sky shore");
        check(c.anchor({x, y}, d) == anchor, "original connected field anchor");
        ++queries;
      }
    }
    auto w = fixture();
    std::vector<float> crust(32, 352);
    water::Flow flow(w);
    recovery::Context c{w, flow, crust, 400, 352};
    Player p;
    p.x = 120;
    p.y = 352;
    p.onGround = true;
    Inventory bag;
    for (int i = 0; i < 16; ++i)
      bag.slots[i] = {i % 18, 64, i % 2 == 0};
    auto original = bag.slots;
    recovery::State s;
    s.enabled = true;
    check(recovery::seal(s, bag, c, p) && !bag.used() && s.rows.size() == 1 && s.selected == 1,
          "sealed before inventory removed");
    check(!recovery::seal(s, bag, c, p) && s.rows.size() == 1, "no duplicate during lost");
    s.validate(512, 512);
    s.phase = 0;
    bag.slots.assign(16, ItemStack{17, 64, false});
    auto full = bag.slots;
    check(recovery::collect(s, bag, c, p, 1, true) > 0 && bag.slots == full && s.rows.size() == 1,
          "all or nothing no room");
    bag = Inventory{};
    check(recovery::collect(s, bag, c, p, 1, false) < 0 && s.rows.size() == 1,
          "only free EVA reaches");
    check(!recovery::collect(s, bag, c, p, 1, true) && bag.slots == original && s.rows.empty() &&
              !s.selected,
          "whole load exact restoration");
    check(recovery::collect(s, bag, c, p, 1, true) < 0 && bag.slots == original,
          "double collect denied");
    recovery::maintain(s, c, .62);
    check(!s.echo, "echo expires");
    // Multiple rows and null anchors survive persistence; invalid selection, tokens, truncations
    // rejected.
    check(recovery::seal(s, bag, c, p), "second seal");
    s.phase = 0;
    bag.add(1, 32);
    check(recovery::seal(s, bag, c, p), "third seal");
    s.rows[0].anchor.reset();
    recovery::Vital v;
    v.enabled = true;
    v.health = 0;
    v.fall = 50;
    std::ostringstream out;
    out.precision(17);
    recovery::write(out, s, v);
    auto raw = out.str();
    std::istringstream in(raw);
    auto pair = recovery::read(in, w);
    std::ostringstream again;
    again.precision(17);
    recovery::write(again, pair.first, pair.second);
    check(raw == again.str(), "exact sealed/lost roundtrip");
    for (size_t n = 0; n < raw.size(); n += 7) {
      bool bad = false;
      try {
        std::istringstream t(raw.substr(0, n));
        recovery::read(t, w);
      } catch (...) {
        bad = true;
      }
      check(bad, "truncation rejected");
    }
    for (auto bad :
         {"RETURN19 2 0 0 0 0 0\nVITAL19 1 100 0 0", "RETURN19 1 0 5 0 0 0\nVITAL19 1 100 0 0",
          "RETURN19 1 0 0 0 1 1.3\nVITAL19 1 0 0 0", "RETURN19 1 0 0 0 0 0\nVITAL19 0 100 0 0",
          "RETURN19 1 0 0 0 0 0\nVITAL19 1 0 0 0"}) {
      bool rejected = false;
      try {
        std::istringstream t(bad);
        recovery::read(t, w);
      } catch (...) {
        rejected = true;
      }
      check(rejected, "malformed state rejected");
    }
    // Support edited below box triggers relocation without editing terrain or draining fluid.
    auto before = w.tiles;
    auto mass = flow.mass();
    s.phase = 0;
    recovery::maintain(s, c, 0);
    check(s.rows[0].anchor.has_value(), "null anchor retried");
    auto a = *s.rows[0].anchor;
    int k = int(a.y / 16) * 32 + int(a.x / 16);
    w.tiles[k] = 0;
    before = w.tiles;
    recovery::maintain(s, c, .7);
    check(s.rows[0].anchor && c.safe(*s.rows[0].anchor), "unsupported case reanchored");
    check(w.tiles == before && flow.mass() == mass, "search read-only");
    std::ifstream art("reference/recovery-1.6.7/case.txt");
    int rects = 0;
    recovery::caseArt(
        0, 0, [&](double x, double y, double width, double height, const char *color) {
          int a, b, c, d;
          std::string col;
          art >> a >> b >> c >> d >> col;
          check(bool(art) && x == a && y == b && width == c && height == d && color == col,
                "original live case rect");
          ++rects;
        });
    art >> std::ws;
    check(art.peek() == EOF && rects > 20, "all case rects");
    std::istringstream pcm(unzip("reference/recovery-1.6.7/pcm.gz"));
    std::string id, line;
    int cues = 0, samples = 0;
    double maxError = 0;
    while (std::getline(pcm, id)) {
      std::getline(pcm, line);
      int n = std::stoi(line);
      std::vector<float> ref(n);
      pcm.read(reinterpret_cast<char *>(ref.data()), n * 4);
      int ix = foley::index(id);
      check(ix >= 0 && bool(pcm), "Foley cue");
      auto actual = foley::bank()[ix].pcm;
      check(actual.size() == ref.size(), "audio length");
      for (int i = 0; i < n; ++i) {
        double e = std::abs(actual[i] - ref[i]);
        maxError = std::max(maxError, e);
        check(e < 2e-6, "original Foley sample");
      }
      samples += n;
      ++cues;
    }
    check(cues == 3 && foley::bank().size() <= 64, "audio fixed bank");
    recovery::UI ui;
    ui.show(s, false);
    auto canvas = ui.render(s, c, p, bag, true);
    check(ui.open && canvas.r.w == 480 && canvas.r.h == 270, "native key panel");
    ui.nav(s, c, p, 1);
    check(ui.id == s.rows[0].id, "key cycling");
    std::cout << "RECOVERY_CPU_PASS checks=" << checks << " plans=2500 anchors=" << queries
              << " damage=4000 rects=" << rects << " PCM=" << samples << " maxError=" << maxError
              << " bank=" << foley::bank().size() << "\n";
  } catch (const std::exception &e) {
    std::cerr << "RECOVERY_FAIL " << e.what() << " checks=" << checks << "\n";
    return 1;
  }
}

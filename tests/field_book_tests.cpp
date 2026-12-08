#include "../src/field_book_ui.hpp"
#include "../src/foley_audio.hpp"
#include "../src/web_json.hpp"
#include <fstream>
#include <iostream>
#include <zlib.h>
using namespace vy;
uint64_t checks = 0;
void check(bool b, const std::string &s) {
  ++checks;
  if (!b)
    throw std::runtime_error(s);
}
std::string file(const char *p) {
  std::ifstream f(p);
  check(bool(f), p);
  return {std::istreambuf_iterator<char>(f), {}};
}
std::string unzip(const char *p) {
  gzFile f = gzopen(p, "rb");
  check(bool(f), p);
  std::string s;
  char buf[32768];
  int n;
  while ((n = gzread(f, buf, sizeof buf)) > 0)
    s.append(buf, n);
  check(n == 0, "gzip read");
  gzclose(f);
  return s;
}
int item(const web::Json &v) {
  for (int i = 0; i < 18; ++i)
    if (v.is(items::catalog[i].id))
      return i;
  throw std::runtime_error("bad oracle id");
}
std::vector<int> ids(const web::Json &v) {
  std::vector<int> out;
  for (auto &q : v.values)
    out.push_back(item(q));
  return out;
}
struct Bus {
  int count = 0;
  std::string last;
  double level = 0;
  void play(const char *id, double v) {
    ++count;
    last = id;
    level = v;
  }
};
int main() {
  try {
    auto raw = file("reference/field-book-1.6.7/trace.json");
    auto trace = web::Parser{raw}.parse();
    book::Field b;
    Inventory a, hold(32);
    Bus bus;
    b.bind({}, a, hold);
    int steps = 0;
    for (auto &q : trace.values) {
      int i = int(q.get(u"i").number);
      if (i % 41 == 0) {
        book::Record r;
        if (i % 82)
          for (int j = 0; j < 18; ++j) {
            if (j % 2)
              r.known.push_back(j);
            if (j % 4 == 1)
              r.unread.push_back(j);
          }
        b.bind(r, a, hold);
      }
      if (i % 3 == 0)
        (i % 2 ? a : hold).add((i * 7) % 18, 1);
      if (i % 11 == 0)
        (i % 2 ? a : hold).remove((i * 7) % 18, 999);
      auto before = b.capture(a, hold);
      check(before.known == ids(q.get(u"before").get(u"known")), "capture known");
      check(before.unread == ids(q.get(u"before").get(u"unread")), "capture unread");
      check(b.read((i * 11) % 18) == q.get(u"read").boolean, "read known only");
      bus.count = 0;
      b.step(a, hold, .03, i % 7 && i % 13 && i % 17 && i % 19, bus);
      check(b.data.known == ids(q.get(u"known")), "trace known order");
      check(b.data.unread == ids(q.get(u"unread")), "trace unread order");
      check(b.ping == q.get(u"ping").boolean, "deferred ping");
      auto &m = q.get(u"message");
      check(bool(b.message) == (m.type != web::Json::Null), "message presence");
      if (b.message) {
        check(b.message->id == item(m.get(u"id")) && b.message->count == m.get(u"count").number,
              "message count and inventory scan order");
        check(std::abs(b.message->time - m.get(u"t").number) < 1e-10,
              "message lifetime frozen by modal");
      }
      check(bus.count == int(q.get(u"calls").values.size()), "ping once");
      if (bus.count)
        check(bus.last == "logEntry" && bus.level == .68, "original ping parameters");
      ++steps;
    }
    auto data = file("reference/field-book-1.6.7/panels.json");
    auto panels = web::Parser{data}.parse();
    auto pixels = unzip("reference/field-book-1.6.7/panels.gz");
    size_t offset = 0, diff = 0;
    int frames = 0;
    book::Record r;
    for (int i = 0; i < 18; ++i) {
      if (i % 3)
        r.known.push_back(i);
      if (i % 3 == 1)
        r.unread.push_back(i);
    }
    b.bind(r, Inventory{}, Inventory(32));
    startup::BookUI ui;
    for (auto &v : panels.values) {
      ui.selected = int(v.values[1].number);
      ui.sheet = int(v.values[2].number);
      auto c = ui.render(b, v.values[0].is("es"));
      check(offset + c.r.data.size() <= pixels.size(), "frame corpus size");
      for(size_t k=0;k<c.r.data.size();++k)
        if(c.r.data[k]!=uint8_t(pixels[offset+k])) ++diff;
      offset += c.r.data.size();
      check(ui.controls.size() == v.values[3].values.size(), "hitboxes count");
      for (size_t j = 0; j < ui.controls.size(); ++j) {
        auto &z = v.values[3].values[j].values;
        auto box = ui.controls[j].box;
        check(box.x == z[1].number && box.y == z[2].number && box.w == z[3].number &&
                  box.h == z[4].number,
              "original hitbox");
      }
      ++frames;
    }
    check(offset == pixels.size(), "all frames consumed");
    std::cout << "BOOK_PIXEL_DIFF=" << diff << " FRAMES=" << frames << '\n';
    check(diff == 0, "original 60 bilingual panel rasters");
    std::istringstream pcm(unzip("reference/field-book-1.6.7/pcm.gz"));
    std::string id, line;
    int count = 0, samples = 0;
    double maxError = 0;
    while (std::getline(pcm, id)) {
      std::getline(pcm, line);
      int n = std::stoi(line);
      std::vector<float> ref(n);
      pcm.read(reinterpret_cast<char *>(ref.data()), n * 4);
      int index = foley::index(id);
      check(index >= 0 && bool(pcm), "Foley exists");
      auto &actual = foley::bank()[index].pcm;
      check(actual.size() == ref.size(), "PCM length");
      for (int i = 0; i < n; ++i) {
        double e = std::abs(actual[i] - ref[i]);
        maxError = std::max(maxError, e);
        check(e < 2e-6, "original PCM");
      }
      samples += n;
      ++count;
    }
    check(count == 2 && foley::bank().size() <= 64, "finite audio bank fits callback");
    // Successful add dirties even if consumed before step; sampling must not invent a discovery.
    b.bind({}, a = Inventory{}, hold = Inventory(32));
    a.add(0, 1);
    a.remove(0, 1);
    b.step(a, hold, .1, true, bus);
    check(b.data.known.empty(), "consumed stock never discovered");
    a.add(1, 1);
    auto captured = b.capture(a, hold);
    check(captured.unread == std::vector<int>{1} && b.data.known.empty(),
          "save pending stock without mutating live book");
    b.bind(captured, a, hold);
    check(b.data.unread == std::vector<int>{1} && !b.message && !b.ping,
          "reload keeps unread quietly");
    for (const std::string bad :
         {"BOOK15 1 19 0", "BOOK15 1 -1 0", "BOOK15 2 0 0", "BOOK15 1 2 0 1 1", "BOOK15 1 1 1 0 1",
          "BOOK15 1 1 0 18", "BOOK15 1 1 0 -1", "BOOK15 1 1 0"}) {
      bool reject = false;
      try {
        std::istringstream in(bad);
        (void)book::read(in);
      } catch (...) {
        reject = true;
      }
      check(reject, "reject malformed book");
    }
    ui.show(b);
    ui.rows = 7;
    ui.selected = 0;
    ui.move(-7);
    check(ui.selected == 11, "page wrap");
    ui.choose(b, 0, bus);
    check(ui.sheet < 0 && bus.last == "deny", "unknown stays index");
    ui.choose(b, 1, bus);
    check(ui.sheet == 1 && b.data.unread.empty() && bus.last == "pageTurn", "read page");
    ui.move(1);
    check(ui.selected == 1, "sheet no navigation");
    check(ui.back() && ui.open && ui.sheet < 0, "sheet returns index");
    check(!ui.back() && !ui.open, "index closes");
    std::cout << "PASS field book CPU checks=" << checks << " steps=" << steps
              << " panels=" << frames << " PCM=" << samples << " maxError=" << maxError
              << " bank=" << foley::bank().size() << "\n";
  } catch (const std::exception &e) {
    std::cerr << "FAIL field book: " << e.what() << " checks=" << checks << '\n';
    return 1;
  }
}

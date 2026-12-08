#include "../src/actor_feedback.hpp"
#include "../src/field_sound.hpp"
#include "../src/foley_audio.hpp"
#include "cultivation_fixture.hpp"
#include <iostream>
#include <zlib.h>
using namespace vy;
int checks = 0;
double maxPCM = 0;
void check(bool b, const std::string &s) {
  ++checks;
  if (!b)
    throw std::runtime_error(s);
}
void near(double a, double b, const std::string &s, double eps = 2e-7) {
  check(std::isfinite(a) && std::abs(a - b) < eps,
        s + " got=" + std::to_string(a) + " want=" + std::to_string(b));
}
std::string unzip(const char *p) {
  auto f = gzopen(p, "rb");
  check(bool(f), p);
  std::string s;
  char b[32768];
  int n;
  while ((n = gzread(f, b, sizeof b)) > 0)
    s.append(b, n);
  check(n == 0 && gzclose(f) == Z_OK, "gzip");
  return s;
}
struct Draw {
  double x, y, w, h;
  std::string c;
  double a;
};
struct Bus {
  struct Event {
    std::string id;
    double a = 0, p = 0, r = 0;
  };
  std::vector<Event> events;
  void play(const std::string &id, double a, double p, double r) {
    events.push_back({id, a, p, r});
  }
  void stopPrecipitation() {
    events.push_back({"C"});
  }
};
int main() {
  try {
    World w;
    w.seed = 12345;
    w.cols = 32;
    w.rows = 32;
    w.tiles.assign(1024, 0);
    w.surface.assign(32, 256);
    for (int y = 16; y < 32; ++y)
      for (int x = 0; x < 32; ++x)
        w.tiles[y * 32 + x] = 1 + x % 15;
    feedback::Trail trail;
    feedback::FX fx;
    fx.reset(12345);
    std::istringstream in(unzip("reference/feedback-1.6.7/trace.gz"));
    char tag;
    int step = 0;
    while (in >> tag) {
      double dt, x, y, clock, residue;
      int dir, ok, marks, items, rects;
      in >> dt >> x >> y >> dir >> ok >> clock >> marks >> residue >> items >> rects;
      check(tag == 'S', "trace tag");
      check(trail.stamp(w, x, y, dir, step) == bool(ok), "stamp support/tolerance");
      if (step % 113 == 0)
        w.tiles[16 * 32 + step % 32] = 0;
      trail.step(w, dt);
      fx.step(w, dt);
      if (step % 3 == 0)
        fx.dust(x, y, 2 + step % 9, 19);
      fx.jet(x - 8, y - 4, 13, (step % 5) / 4., dt / 30);
      near(trail.clock, clock, "clock");
      near(fx.residue, residue, "jet residue");
      check(trail.marks.size() == size_t(marks), "mark count");
      check(fx.items.size() == size_t(items), "FX count");
      for (const auto &m : trail.marks) {
        int a, b, c, d, e;
        double end;
        in >> a >> b >> c >> d >> e >> end;
        check(m.x == a && m.row == b && m.tile == c && m.dir == d && m.side == e, "mark");
        near(m.end, end, "end");
      }
      for (const auto &q : fx.items) {
        double a, b, c, d, e, f;
        int h;
        in >> a >> b >> c >> d >> e >> f >> h;
        near(q.x, a, "FX x");
        near(q.y, b, "FX y");
        near(q.vx, c, "FX vx");
        near(q.vy, d, "FX vy");
        near(q.life, e, "FX life");
        near(q.max, f, "FX max");
        check(q.hot == bool(h), "FX hot");
      }
      std::vector<Draw> draw;
      auto sink = [&](double a, double b, double c, double d, const char *e, double f) {
        draw.push_back({a, b, c, d, e, f});
      };
      trail.draw(w, 490, 160, 480, 270, sink);
      fx.draw(w, 490, 160, sink);
      check(draw.size() == size_t(rects), "primitive count");
      for (const auto &q : draw) {
        double a, b, c, d, f;
        std::string e;
        in >> a >> b >> c >> d >> e >> f;
        near(q.x, a, "draw x");
        near(q.y, b, "draw y");
        near(q.w, c, "draw w");
        near(q.h, d, "draw h");
        check(q.c == e, "draw color");
        near(q.a, f, "draw alpha");
      }
      ++step;
    }
    check(step == 1200, "complete trace");
    std::istringstream pcm(unzip("reference/feedback-1.6.7/pcm.gz"));
    std::string id;
    int samples = 0, cues = 0;
    while (std::getline(pcm, id)) {
      std::string size;
      std::getline(pcm, size);
      size_t n = std::stoul(size);
      std::vector<float> expected(n);
      pcm.read(reinterpret_cast<char *>(expected.data()), n * sizeof(float));
      check(bool(pcm), "PCM bytes");
      int k = foley::index(id);
      check(k >= 0, "PCM id");
      const auto &actual = foley::bank()[k].pcm;
      check(actual.size() == n, "PCM length " + id);
      for (size_t i = 0; i < n; ++i) {
        double d = std::abs(double(actual[i]) - expected[i]);
        maxPCM = std::max(maxPCM, d);
        check(d < 1e-6, "PCM oracle " + id);
        ++samples;
      }
      ++cues;
    }
    check(cues == 30, "30 original sounds");
    Bus bus;
    sound::Field sound;
    sound.reset(12345);
    std::istringstream sched(unzip("reference/feedback-1.6.7/sound.gz"));
    int ticks = 0;
    while (sched >> tag) {
      int reset, kind, last, count;
      uint32_t rng;
      double dt, sky, amount, wind, front, nw, nd;
      sched >> reset >> dt >> sky >> amount >> kind >> wind >> front >> rng >> nw >> nd >> last >>
          count;
      if (reset)
        sound.reset(12345);
      bus.events.clear();
      sound.step(dt, sky, wind, front, amount, kind, bus);
      check(sound.windSeed == rng, "wind independent RNG");
      near(sound.nextWind, nw, "wind timer");
      near(sound.nextDrop, nd, "drop timer");
      check(sound.lastDrop == last, "no repeated adjacent drops");
      check(bus.events.size() == size_t(count), "sound event count");
      for (const auto &e : bus.events) {
        char t;
        sched >> t;
        if (t == 'C')
          check(e.id == "C", "stop precipitation");
        else {
          std::string id;
          double a, p, r;
          sched >> id >> a >> p >> r;
          check(e.id == id, "original cue id");
          near(e.a, a, "cue amp");
          near(e.p, p, "cue pan");
          near(e.r, r, "cue pitch");
        }
      }
      ++ticks;
    }
    check(ticks == 1800, "scheduler complete");
    // Fixed budgets, support invalidation, persistence, old format migration and rejection.
    w.tiles[16 * 32 + 2] = 3;
    feedback::Trail cap;
    for (int i = 0; i < 250; ++i)
      cap.stamp(w, 40, 256, 1, i);
    check(cap.marks.size() == 160, "trail CAP160");
    feedback::FX full;
    full.reset(1);
    full.dust(5, 240, 200, 10);
    check(full.items.size() == 96, "FX CAP96");
    auto rows = cap.save();
    feedback::Trail restored;
    restored.load(w, rows);
    check(restored.save() == rows, "tenths continuation");
    restored.step(w, 241);
    check(restored.marks.empty(), "expiry");
    w.tiles[16 * 32 + 2] = 0;
    cap.step(w, 0);
    check(cap.marks.empty(), "mining removes unsupported stamps");
    CultivationFixture f;
    auto old = f.raw();
    check(parsePrototype(old).version == 10, "old v10 remains readable");
    feedback::Trail saved;
    saved.stamp(f.planet.world, f.player.x, f.player.y, f.player.facing, 0);
    f.meta.trail = saved.save();
    auto raw = f.raw();
    auto rec = parsePrototype(raw);
    check(rec.version == 11 && rec.meta.trail == f.meta.trail, "v11 boots roundtrip");
    auto world = f.planet.world;
    auto player = f.player;
    SaveMeta meta;
    int bag[5]{};
    applyPrototype(rec, world, player, bag, &meta);
    check(meta.trail == f.meta.trail, "v11 staged application");
    auto bad = rec;
    bad.meta.trail = feedback::Record{{0, 0, 16, 1, 0, 10}};
    bool rejected = false;
    try {
      feedback::Trail temp;
      temp.load(world, *bad.meta.trail);
    } catch (...) {
      rejected = true;
    }
    check(rejected, "invalid mark rejected");
    check(!f.meta.trail->empty(), "persistence fixture has a footprint");
    auto stamp = f.meta.trail->front();
    for (int tenth = 1; tenth <= int(feedback::ink(stamp[2]).life * 10); ++tenth) {
      stamp[5] = tenth;
      feedback::Trail quantized;
      quantized.load(f.planet.world, {stamp});
      check(quantized.save() == feedback::Record{stamp},
            "all remaining tenths stable across paused loads");
    }
    auto bank = decodeBank(encodeBank({{raw, f.meta.timestamp, 0}}, true), true);
    check(bank[0].raw == raw, "v11 export/import bank retains boot bytes");
    auto resign = [](std::string text) {
      text.resize(text.rfind("CHECKSUM "));
      return text + "CHECKSUM " + std::to_string(saveChecksum(text)) + "\n";
    };
    for (const auto &row : feedback::Record{{-1, 0, 1, 1, 0, 10},
                                            {0, 0, 16, 1, 0, 10},
                                            {0, 0, 1, 0, 0, 10},
                                            {0, 0, 1, 1, 2, 10},
                                            {0, 0, 1, 1, 0, 0},
                                            {0, 0, 1, 1, 0, 1001}}) {
      auto bytes = raw;
      size_t pos = bytes.find("BOOTS11 "), end = bytes.find("META2 ", pos);
      std::ostringstream record;
      record << "BOOTS11 1\n";
      for (int v : row)
        record << v << ' ';
      record << '\n';
      bytes.replace(pos, end - pos, record.str());
      bool refused = false;
      try {
        parsePrototype(resign(bytes));
      } catch (...) {
        refused = true;
      }
      check(refused, "re-signed invalid footprint rejected by parser");
    }
    for (auto family : std::array<std::pair<const char *, int>, 4>{
             {{"windPass", 1}, {"rainBeads", 2}, {"jetOn", 4}, {"bootSoil", 5}}}) {
      auto energyOf = [&](double gain) {
        foley::Mixer m;
        m.setOpen(true);
        m.levels.fill(1);
        m.target.fill(1);
        m.levels[family.second] = m.target[family.second] = gain;
        m.play(family.first);
        double sum = 0, l, r;
        for (int n = 0; n < 44100; ++n) {
          m.sample(l, r, 44100);
          sum += l * l + r * r;
        }
        return sum;
      };
      double base = energyOf(1), half = energyOf(.5);
      check(base > 0 && std::abs(half / base - .25) < 1e-9,
            "family gain reaches actual stereo PCM");
    }
    foley::Mixer mix;
    mix.setOpen(true);
    check(mix.play("bootSand"), "mixer boot");
    check(!mix.play("bootSand"), "cooldown");
    double l = 0, r = 0, energy = 0;
    for (int i = 0; i < 22050; ++i) {
      mix.sample(l, r, 22050);
      energy += l * l + r * r;
    }
    check(energy > 0 && !mix.live(), "one-shot terminates");
    for (int i = 0; i < 14; ++i) {
      mix.last.fill(-5);
      mix.play("rainPair");
    }
    check(mix.play("land"), "important landing steals low priority weather");
    mix.driveJet(1, false);
    for (int i = 0; i < 22050; ++i)
      mix.sample(l, r, 22050);
    check(!mix.command && !mix.live() && mix.grains <= 2,
          "heartbeat jet finite after simulation stall");
    mix.driveJet(1, false);
    for (int i = 0; i < 200; ++i)
      mix.sample(l, r, 44100);
    mix.setOpen(false);
    for (int i = 0; i < 1000; ++i)
      mix.sample(l, r, 44100);
    check(!mix.live() && l == 0 && r == 0, "pause clears voices and jet tail <=10ms");
    auto levels = std::array<int, 9>{{100, 25, 100, 100, 0, 0, 100, 100, 100}};
    mix.setOpen(true);
    mix.setLevels(levels, false);
    check(!mix.play("bootSoil") && !mix.play("jetOn"), "family gains admission");
    check(mix.play("rainBeads"), "other family unaffected");
    mix.setLevels(levels, true);
    check(!mix.play("rainSplash"), "global mute");
    std::cout << "PASS feedback CPU checks=" << checks << " trace_steps=" << step
              << " acoustic_steps=" << ticks << " original_cues=" << cues << " samples=" << samples
              << " max_pcm_error=" << maxPCM << " pointer_bits=" << sizeof(void *) * 8 << '\n';
    return 0;
  } catch (const std::exception &e) {
    std::cerr << "FAIL feedback " << e.what() << " checks=" << checks << '\n';
    return 1;
  }
}

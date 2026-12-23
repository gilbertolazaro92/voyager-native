#include "../src/action_sound.hpp"
#include "../src/foley_audio.hpp"
#include "../src/pack_ui.hpp"
#include "sails_fixture.hpp"
using namespace vy;
using namespace sailsQA;
struct Cue {
  std::string id;
  double level, pan, pitch;
};
struct Bus {
  std::vector<Cue> calls;
  void play(const std::string &id, double level = 1, double pan = 0, double pitch = 1) {
    calls.push_back({id, level, pan, pitch});
  }
};
void compare(std::istream &in, const Bus &bus, int n) {
  check(int(bus.calls.size()) == n, "same count as actual original soundscape");
  for (const auto &a : bus.calls) {
    Cue b;
    in >> b.id >> b.level >> b.pan >> b.pitch;
    check(a.id == b.id, "original cue id");
    near(a.level, b.level, "original volume");
    near(a.pan, b.pan, "original pan");
    near(a.pitch, b.pitch, "original pitch");
  }
}
void tick(foley::Mixer &m, double t) {
  double l, r;
  for (int i = 0; i < int(t * 22050); ++i) {
    m.sample(l, r, 22050);
    check(std::isfinite(l) && std::isfinite(r), "finite callback");
  }
}
int main() {
  try {
    double maxPCM = 0;
    int samples = 0, cues = 0;
    std::istringstream pcm(unzip("reference/action-sound-1.6.7/pcm.gz"));
    std::string id, line;
    while (std::getline(pcm, id)) {
      std::getline(pcm, line);
      size_t n = std::stoul(line);
      std::vector<float> ref(n);
      pcm.read(reinterpret_cast<char *>(ref.data()), n * sizeof(float));
      int k = foley::index(id);
      check(k >= 0 && bool(pcm), "original cue exists");
      const auto &actual = foley::bank()[k].pcm;
      check(n == actual.size(), "original PCM length");
      for (size_t i = 0; i < n; ++i) {
        double err = std::abs(actual[i] - ref[i]);
        maxPCM = std::max(maxPCM, err);
        check(err <= 2e-6, "original synthFoley float32 PCM");
        ++samples;
      }
      ++cues;
    }
    check(cues == 21 && foley::bank().size() <= 64, "bank fits fixed callback/serial telemetry");
    std::istringstream trace(unzip("reference/action-sound-1.6.7/wildlife.gz"));
    std::string tag;
    World w;
    w.cols = 128;
    w.rows = 64;
    prairie::Life life;
    sail::Flock flock;
    sound::Wildlife wildlife;
    Bus bus;
    int steps = 0, hoof = 0, wings = 0;
    while (trace >> tag) {
      check(tag == "S", "wildlife input");
      int reset, usable, free, aboard, count;
      double px, py, ph, sx, sy;
      trace >> reset >> usable >> free >> aboard >> px >> py >> ph >> sx >> sy >> count;
      life.groups.resize(count);
      flock.pairs.resize(count);
      if (reset)
        wildlife.reset();
      for (int g = 0; g < count; ++g) {
        int active, tx;
        trace >> tag >> tx >> active;
        check(tag == "G", "group");
        life.groups[g].site.tx = flock.pairs[g].site.tx = tx;
        life.groups[g].active = active;
        for (auto &a : life.groups[g].herd) {
          int hidden, young;
          trace >> tag >> a.gait >> a.x >> a.y >> hidden >> a.walk >> young;
          a.hidden = hidden;
          a.young = young;
          check(tag == "H", "hoof input");
        }
        for (auto &a : flock.pairs[g].birds) {
          trace >> tag >> a.mode >> a.x >> a.y;
          check(tag == "B", "bird input");
        }
      }
      bus.calls.clear();
      wildlife.step(w, life, flock, free, usable,
                    sound::Listener{aboard ? sx : px, aboard ? sy : py, aboard ? 0 : ph}, bus);
      int n;
      trace >> tag >> n;
      check(tag == "E", "events");
      compare(trace, bus, n);
      for (const auto &a : bus.calls) {
        if (a.id == "hoof")
          ++hoof;
        else
          ++wings;
      }
      ++steps;
    }
    check(steps == 2400 && hoof > 100 && wings > 10, "nontrivial actual wildlife source events");
    std::ifstream mineral("reference/action-sound-1.6.7/mineral.txt");
    int tile, mc = 0;
    std::string item, want;
    while (mineral >> tile >> item >> want) {
      check(sound::mineralCue(tile, item) == want, "mineralCue precedence original");
      ++mc;
    }
    check(mc == 144, "all mineral cases");
    std::istringstream access(unzip("reference/action-sound-1.6.7/access.gz"));
    sound::AccessSounds observer;
    ship::Access ship;
    Player p;
    int accesses = 0;
    while (access >> tag) {
      int reset, usable, n;
      access >> reset >> usable >> ship.phase >> ship.ramp >> ship.hatch >> p.phase >> n;
      if (reset || !usable)
        observer.reset();
      bus.calls.clear();
      if (usable)
        observer.update(ship, p, bus);
      compare(access, bus, n);
      ++accesses;
    }
    check(accesses == 1200, "all access inputs");
    // Callback routing, bounded finite voices, UI scope independent of modal world gate.
    foley::Mixer m;
    check(m.play("panel"), "UI works with paused world");
    check(!m.play("mineStone"), "world event gated");
    tick(m, .04);
    check(m.play("deny"), "denial UI");
    tick(m, .1);
    check(!m.play("deny"), "deny210ms gap");
    tick(m, .12);
    check(m.play("deny"), "deny rearmed");
    m.setOpen(true);
    check(m.play("hoof"), "hoof starts");
    tick(m, .04);
    check(!m.play("hoof"), "hoof75ms gap");
    tick(m, .04);
    check(m.play("hoof"), "hoof rearmed");
    check(m.play("mineCrystal"), "mineral starts");
    check(m.tone(120, .16, false, .18, false, 6), "field tone");
    check(m.tone(660, .08, true, .18), "seed UI tone");
    m.setOpen(false);
    bool uiLive = false;
    for (const auto &v : m.voices)
      if (v.id >= 0) {
        if (foley::Mixer::uiCue(foley::bank()[v.id].id))
          uiLive |= v.fade < 0;
        else
          check(v.fade == 0, "closing world fades only world voices");
      }
    check(uiLive, "modal leaves UI tail intact");
    m.setVisible(false);
    check(!m.play("panel") && !m.tone(660, .08, true, .18), "hidden UI/world/tone denied");
    tick(m, .5);
    check(!m.live(), "all scope sources expire when invisible");
    m.setVisible(true);
    m.setOpen(true);
    auto levels = std::array<int, 9>{100, 25, 100, 100, 100, 100, 100, 100, 100};
    for (const auto &s : foley::actionSpecs) {
      m.last.fill(-5);
      levels.fill(100);
      levels[s.family] = 0;
      m.setLevels(levels, false);
      check(!m.play(s.id), "right family control gates cue");
      levels[s.family] = 100;
      m.setLevels(levels, false);
      check(m.play(s.id), "family reenabled");
      m.setLevels(levels, true);
      check(!m.play(s.id), "master mute applies to every new cue");
      m.setLevels(levels, false);
      tick(m, .03);
    }
    for (int i = 0; i < 1500; ++i) {
      m.setOpen(true);
      m.setVisible(true);
      m.last.fill(-5);
      for (auto &s : foley::actionSpecs)
        m.play(s.id);
      m.driveJet(1, false);
      if (i % 9 == 0)
        m.tone(520, .06, true, .14, false, 6);
      tick(m, .002);
      check(m.voices.size() == 16 && m.tones.size() == 8, "bounded callback buffers");
    }
    m.setVisible(false);
    tick(m, 3);
    check(!m.live(), "saturation cannot leak permanent playback");
    struct ToneBus {
      int count = 0;
      //276 ToolSounds intenta primero el clip drillTick; este bus lo rechaza
      //y el tone sintético (pin 1.6.7) queda como respaldo verificado abajo.
      bool play(const char*, double = 1, double = 0, double = 1) { return false; }
      bool tone(double hz, double seconds, bool tri, double volume, bool ui, int family) {
        check(hz >= 620 && hz < 840 && seconds == .03 && !tri && volume == .05 && !ui &&
                  family == 6,
              "original drill tone parameters/range");
        ++count;
        return true;
      }
    } tb;
    sound::ToolSounds tool;
    tool.reset(12345);
    double expected = 0;
    int emitted = 0;
    for (int i = 0; i < 4000; ++i) {
      bool active = i % 31 < 17;
      double dt = std::array<double, 4>{1. / 60, .1, .11, .110001}[i % 4];
      if (active) {
        expected += dt;
        if (expected > .11) {
          expected = 0;
          ++emitted;
        }
      }
      tool.step(active, dt, tb);
      check(tb.count == emitted && tool.clock == expected,
            "strict110ms tool threshold; at most one tick per step; no debt on release");
    }
    tool.reset(12345);
    check(tool.clock == 0 && tool.admitted == 0, "tool audio resets on load");
    // Explicit UI results, not translated note matching or mutation of inventory for sound.
    startup::PackUI ui;
    Inventory inv, hold(32);
    inv.add(8, 10);
    ui.show();
    ui.commandCargo(inv, hold, cargo::Context{}, 100, true);
    check(ui.cue.empty() && ui.pending == 0, "picking origin is silent");
    ui.commandCargo(inv, hold, cargo::Context{}, 101, true);
    check(ui.cue == "stack" && inv.slots[1].n == 10, "actual move returns stack cue");
    ui.commandCargo(inv, hold, cargo::Context{}, 302, true);
    check(ui.cue == "mark" && inv.slots[1].favorite, "favorite cue follows actual command");
    inv.add(9, 1);
    ui.commandCargo(inv, hold, cargo::Context{}, 303, true);
    check(ui.cue == "stack", "sort cue");
    ui.commandCargo(inv, hold, cargo::Context{}, 304, true);
    check(ui.cue == "deny", "blocked transfer denial");
    ui.commandCargo(inv, hold, cargo::Context{}, 0, true);
    check(ui.cue == "packClose" && !ui.open, "explicit close cue");
    std::cout << "PASS action sound bits=" << sizeof(void *) * 8 << " checks=" << checks
              << " PCM=" << samples << " cues=" << cues << " maxPCM=" << maxPCM
              << " wildlife_steps=" << steps << " hoof=" << hoof << " wings=" << wings
              << " access=" << accesses << " mineral=" << mc << " scopes/mixer/tones/UI/bounds\n";
    return 0;
  } catch (const std::exception &e) {
    std::cerr << "FAIL action sound " << e.what() << '\n';
    return 1;
  }
}

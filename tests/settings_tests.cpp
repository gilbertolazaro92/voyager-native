#include "../src/settings_ui.hpp"
#include "../src/startup_audio.hpp"
#include "../src/world_view.hpp"
#include <iostream>
#include <limits>
using namespace vy;
using namespace vy::startup;
int checks = 0;
void check(bool b, const char *msg) {
  checks++;
  if (!b)
    throw std::runtime_error(msg);
}
int main() {
  auto dir =
      std::filesystem::path("qa") / (sizeof(void *) == 4 ? "settings-tests32" : "settings-tests64");
  try {
    std::filesystem::create_directories(dir);
    auto path = dir / "settings.txt";
    Config c;
    check(c.levels == mixDefaults && c.zoom == 100, "Defaults");
    check(c.quality == 1, "Conservative native preset retained");
    std::ifstream oracle("reference/settings-golden.txt");
    check(bool(oracle), "Original oracle available");
    std::string line;
    while (std::getline(oracle, line)) {
      std::istringstream in(line);
      std::string op;
      in >> op;
      if (op == "defaults") {
        for (int v : c.levels) {
          int e;
          in >> e;
          check(e == v, "Mixer defaults match original");
        }
      } else if (op == "percent") {
        double v;
        int e;
        in >> v >> e;
        check(percent(v) == e, "Percent original Math.round clamp");
      } else if (op == "zoom") {
        double v;
        int e;
        in >> v >> e;
        check(int(std::floor(clamp(v * 100, 75., 180.) + .5)) == e, "Original zoom bounds");
      } else if (op == "load") {
        int index;
        in >> index;
        std::string text;
        if (index == 3)
          text = "wind -99\nmaster 50.5\nmusic 230\n";
        if (index == 4)
          text = "wind invalid\nship 10.5\nfield null\nalien 0\n";
        atomicWrite(path, text);
        auto got = loadConfig(path);
        for (int v : got.levels) {
          int e;
          in >> e;
          check(e == v, "Load levels original fallback/clamp");
        }
      }
    }
    check(percent(std::numeric_limits<double>::quiet_NaN(), 25) == 25, "Nonfinite fallback");
    c.quality = 5;
    c.fps = 60;
    c.zoom = 137;
    for (size_t i = 0; i < c.levels.size(); i++)
      c.levels[i] = int(i) * 11;
    saveConfig(c, path);
    auto got = loadConfig(path);
    check(got.levels == c.levels && got.zoom == 137 && got.fps == 60 && got.quality == 5,
          "Preferences roundtrip");
    atomicWrite(path, "quality 2\nfps 60\n");
    got = loadConfig(path);
    check(got.quality == 2 && got.fps == 60 && got.zoom == 100 && got.levels == mixDefaults,
          "0.4 settings migrate without losing quality/fps");
    atomicWrite(path, "zoom 900\nquality -100\nfps 17\nmaster NaN\nwind invalid\nmusic 30\n");
    got = loadConfig(path);
    check(got.zoom == 180 && got.quality == 0 && got.fps == 30 && got.levels[0] == 100 &&
              got.levels[1] == 25 && got.levels[8] == 30,
          "Malformed per-line fields do not discard others");
    for (size_t i = 0; i < internalResolutions.size(); ++i) {
      c.resolution = int(i);
      saveConfig(c, path);
      auto prefs = loadConfig(path);
      check(prefs.resolution == int(i) && prefs.zoom == c.zoom && prefs.levels == c.levels,
            "Resolution roundtrip independent of zoom/mixer");
    }
    for (const auto *bad : {"-1", "7", "2.9", "1e100", "NaN", "invalid"}) {
      atomicWrite(path, std::string("internalResolution ") + bad + "\nzoom 131\nfps 60\n");
      auto prefs = loadConfig(path);
      check(prefs.resolution == defaultResolution && prefs.zoom == 131 && prefs.fps == 60,
            "Invalid resolution retains default without losing next lines");
    }
    atomicWrite(path, "quality 2\nfps 60\nzoom 117\n");
    check(loadConfig(path).resolution == defaultResolution, "Old preferences migrate resolution");
    atomicWrite(path, "resolution 6\nzoom 117\n");
    check(loadConfig(path).resolution == defaultResolution && loadConfig(path).zoom == 117,
          "Legacy window-size index must not change internal resolution");
    SettingsUI ui;
    ui.open();
    check(ui.focus == 1 && ui.controls().size() == 3, "Home controls");
    ui.move(-1);
    check(ui.focus == 0, "Keyboard back button focus");
    ui.move(-1);
    check(ui.focus == 2, "Focus wrap");
    ui.page = SettingsPage::Audio;
    ui.focus = 3;
    check(ui.controls().size() == 13, "Nine mix sliders and four buttons");
    check(ui.adjust(got, -1000) && got.levels[0] == 0, "Master zero");
    ui.adjust(got, 1000);
    check(got.levels[0] == 100, "Master upper bound");
    ui.focus = 1;
    check(!ui.adjust(got, 1), "Button is not a slider");
    ui.drag = 4;
    ui.dragTo(got, -1000);
    check(got.levels[1] == 0, "Slider drag left clamps");
    ui.dragTo(got, 1000);
    check(got.levels[1] == 100, "Slider drag right clamps");
    check(!ui.back() && ui.page == SettingsPage::Home && ui.focus == 1,
          "Audio back focuses prior card");
    check(ui.back(), "Home back closes");
    ui.page = SettingsPage::Graphics;
    ui.focus = 7;
    check(ui.control(9).id == 9 && !ui.control(9).slider, "Resolution is an accessible button");
    ui.move(1);
    check(ui.focus == 9, "Tab from zoom selects resolution");
    ui.move(1);
    check(ui.focus == 8, "Tab from resolution selects FPS");
    ui.focus = 7;
    ui.adjust(got, -1000);
    check(got.zoom == 75, "Zoom lower bound");
    ui.adjust(got, 1000);
    check(got.zoom == 180, "Zoom upper bound");
    check(!ui.back() && ui.focus == 2, "Graphics back preferred card");
    for (int z : {75, 100, 137, 180}) {
      WorldView v(z);
      check(std::abs(v.worldX(480) - v.width()) < 1e-9, "Zoom X inverse");
      check(std::abs(v.worldY(270) - v.height()) < 1e-9, "Zoom Y inverse");
      check(std::abs(v.followY() * v.zoom - 182) < 1e-9, "EVA follow height unaffected on screen");
      check(std::ceil(v.width()) <= 1024 && std::ceil(v.height()) <= 512,
            "GL1.4 POT blend allocation");
    }
    auto wind = windSamples();
    std::ifstream f("reference/wind-golden.f32", std::ios::binary);
    std::vector<float> gold(wind.size());
    check(bool(f.read(reinterpret_cast<char *>(gold.data()), gold.size() * 4)),
          "Original wind PCM");
    double maxError = 0;
    for (size_t i = 0; i < wind.size(); i++)
      maxError = std::max(maxError, std::abs(double(wind[i]) - gold[i]));
    check(maxError < 1e-7, "Wind samples match original tolerance");
    check(wind.front() == 0 && wind.back() == 0 && wind.size() == 41895,
          "Finite gust endpoints and duration");
    std::array<float, 2048> a{}, b{};
    IntroAudio full, scaled;
    full.playing = scaled.playing = true;
    full.sample = scaled.sample = 44100;
    scaled.setLevels(50, 40, 25, false);
    full.samples(a.data(), 1024);
    scaled.samples(b.data(), 1024);
    double energy = 0;
    for (size_t i = 1400; i < a.size(); i++) {
      check(std::abs(b[i] - a[i] * .2) < 1e-7, "Master times music gain after 15ms ramp");
      energy += a[i] * a[i];
    }
    check(energy > 0, "Nonzero score under test");
    scaled.setLevels(100, 100, 25, true);
    scaled.samples(b.data(), 1024);
    scaled.samples(b.data(), 1024);
    check(std::all_of(b.begin(), b.end(), [](float v) { return v == 0; }),
          "Mute exact zero after ramp");
    check(!scaled.previewWind(), "Unavailable device returns false");
    IntroAudio gust;
    gust.wind = wind;
    gust.windPosition = 0;
    gust.samples(a.data(), 1024);
    check(gust.windPosition > 0 && gust.sample == 0, "Preview independent of film clock");
    gust.stopPreview();
    gust.samples(a.data(), 1024);
    check(std::all_of(a.begin(), a.end(), [](float v) { return v == 0; }),
          "Stop preview immediate silence");
    bool muted = true;
    c.levels = mixDefaults;
    check(c.levels == mixDefaults, "Reset mixer defaults");
    for (bool es : {false, true})
      for (auto page : {SettingsPage::Home, SettingsPage::Audio, SettingsPage::Graphics}) {
        ui.page = page;
        ui.focus = 1;
        auto canvas = ui.render(c, muted, es);
        check(canvas.r.data.size() == 480 * 270 * 4, "Native settings render bounded");
      }
    std::filesystem::remove_all(dir);
    std::cout << "PASS " << checks << " settings/audio/view checks, " << sizeof(void *) * 8
              << "-bit; original mixer/zoom vectors; wind PCM max error=" << maxError << " over "
              << wind.size() << " mono samples.\n";
    return 0;
  } catch (const std::exception &e) {
    std::cerr << "Settings test: " << e.what() << '\n';
    return 1;
  }
}

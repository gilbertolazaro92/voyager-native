#include "../src/foley_audio.hpp"
#include "../src/lighting.hpp"
#include "../src/slots_ui.hpp"
#include <iostream>
#include <sstream>
#include <zlib.h>
using namespace vy;
int checks = 0;
void check(bool v, const std::string &s) {
  ++checks;
  if (!v)
    throw std::runtime_error(s);
}
void near(double a, double b, const std::string &s, double eps = 2e-7) {
  check(std::isfinite(a) && std::abs(a - b) < eps,
        s + " native=" + std::to_string(a) + " want=" + std::to_string(b));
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
struct Bus {
  struct E {
    std::string id;
    double amp, pan;
  };
  std::vector<E> events;
  void play(const std::string &id, double a, double p) {
    events.push_back({id, a, p});
  }
};
int main() {
  try {
    World w;
    w.cols = w.rows = 32;
    w.tiles.resize(1024);
    w.surface.resize(32);
    std::vector<float> crust(32);
    for (int x = 0; x < 32; ++x) {
      crust[x] = (10 + x % 5) * 16;
      w.surface[x] = 24 * 16;
      for (int y = 0; y < 32; ++y)
        w.tiles[y * 32 + x] = y >= 24 ? 9 : y >= 7 && (x * 7 + y * 11) % 17 < 4 ? 3 : 0;
    }
    std::istringstream in(unzip("reference/lighting-1.6.7/trace.gz"));
    char tag;
    int walls = 0, apertures = 0, areas = 0, mounts = 0, rigs = 0, buttons = 0;
    lighting::Rig rig;
    Bus bus;
    while (in >> tag) {
      if (tag == 'W') {
        double x, y, dx, dy, angle, limit, wall, pen, catches;
        in >> x >> y >> dx >> dy >> angle >> limit >> wall >> pen >> catches;
        near(lighting::wallRange(&w, x, y, dx, dy, limit), wall, "DDA");
        near(lighting::penumbra(limit / 2, angle), pen,
             "penumbra"); // corner fixture retains source angle, see below
        near(lighting::catchesLight(&w, {x, y}, walls % 2 ? 1 : -1, x + dx * limit / 2,
                                    y + dy * limit / 2),
             catches, "catchesLight");
        ++walls;
      } else if (tag == 'A') {
        double x, y, lo, hi, r, skin;
        int dir, n;
        in >> x >> y >> dir >> lo >> hi >> r >> skin >> n;
        lighting::Aperture a;
        a.build(&w, {x, y}, dir, lo, hi, r, skin);
        check(a.points.size() == size_t(n), "aperture point count");
        for (auto p : a.points) {
          double x, y;
          in >> x >> y;
          near(p[0], x, "aperture X");
          near(p[1], y, "aperture Y");
        }
        check(n < 2048, "bounded visibility mesh");
        ++apertures;
      } else if (tag == 'E') {
        Actor a;
        double hour;
        int free;
        std::string expected;
        in >> a.x >> a.y >> a.h >> hour >> free >> expected;
        auto q = lighting::area(w, crust, a, free, hour);
        std::string name = q == lighting::Area::Cave           ? "cave"
                           : q == lighting::Area::SurfaceNight ? "surfaceNight"
                                                               : "-";
        check(name == expected, "area original crust/chest/free/night");
        ++areas;
      } else if (tag == 'M') {
        double x, y, t, compression, tilt, engine, clock;
        int dir;
        in >> x >> y >> dir >> t >> compression >> tilt >> engine >> clock;
        auto m = lighting::lampMount(x, y, dir, t, compression, tilt, engine, clock);
        for (auto p : {m.pin, m.joint, m.eye}) {
          double a, b;
          in >> a >> b;
          near(p[0], a, "mount X");
          near(p[1], b, "mount Y");
        }
        ++mounts;
      } else if (tag == 'R') {
        double hour, x, y, dt, travel;
        int reset, live, want, quiet, n;
        in >> reset >> hour >> x >> y >> live >> dt >> travel >> want >> quiet >> n;
        if (reset)
          rig = lighting::Rig{};
        bus.events.clear();
        rig.step(lighting::nightSurface(hour), dt, live, wrapDelta(0, x, 512), y, true, bus);
        near(rig.travel, travel, "rig travel");
        check(rig.want == bool(want) && rig.quiet == bool(quiet), "rig want/quiet");
        check(bus.events.size() == size_t(n), "servo edges");
        for (auto &e : bus.events) {
          std::string id;
          double amp, pan;
          in >> id >> amp >> pan;
          check(e.id == id, "servo cue");
          near(e.amp, amp, "servo amp");
          near(e.pan, pan, "servo pan");
        }
        ++rigs;
      } else if (tag == 'B') {
        int on, hot, n;
        in >> on >> hot >> n;
        startup::Canvas expected(40, 23), actual(40, 23);
        for (int i = 0; i < n; ++i) {
          double x, y, w, h;
          std::string c;
          in >> x >> y >> w >> h >> c;
          expected.rect(x, y, w, h, startup::rgb(c.c_str()));
        }
        lighting::button(
            {0, 0, 40, 23}, on, hot,
            [&](int x, int y, int w, int h, const char *c) { actual.R(x, y, w, h, c); },
            [&](const char *t, int x, int y, const char *c) {
              startup::uiText(actual, t, x - 5, y, c);
            });
        check(expected.r.data == actual.r.data, "button original RGBA incl font");
        ++buttons;
      } else
        throw std::runtime_error("bad trace tag");
    }
    check(walls == 6000 && apertures == 160 && areas == 3000 && mounts == 1000 && rigs == 1200 &&
              buttons == 4,
          "complete original corpus");
    std::istringstream mask(unzip("reference/lighting-1.6.7/masks.gz"));
    std::string id;
    int pixels = 0;
    while (std::getline(mask, id)) {
      int w, h;
      mask >> w >> h;
      mask.get();
      auto actual = id == "lens" ? lighting::lensMask() : lighting::floodMask();
      std::vector<uint8_t> expected(size_t(w) * h * 4);
      mask.read(reinterpret_cast<char *>(expected.data()), expected.size());
      check(actual.w == w && actual.h == h, "mask dimensions");
      for (size_t i = 0; i < expected.size(); ++i)
        check(expected[i] == actual.data[i], "original mask byte " + id);
      pixels += w * h;
    }
    std::istringstream pcm(unzip("reference/lighting-1.6.7/pcm.gz"));
    int samples = 0;
    while (std::getline(pcm, id)) {
      int n;
      pcm >> n;
      pcm.get();
      std::vector<float> expected(n);
      pcm.read(reinterpret_cast<char *>(expected.data()), n * sizeof(float));
      int k = foley::index(id);
      check(k >= 0 && foley::bank()[k].family == 3, "ship channel servo");
      const auto &actual = foley::bank()[k].pcm;
      check(actual.size() == size_t(n), "servo PCM length");
      for (int i = 0; i < n; ++i)
        check(std::abs(actual[i] - expected[i]) < 1e-7, "original servo PCM");
      samples += n;
    }
    // Exact vertex crossing must inspect both side cells, even if diagonal cell is air.
    World edge;
    edge.cols = edge.rows = 16;
    edge.tiles.assign(256, 0);
    edge.surface.assign(16, 240);
    edge.tiles[1] = 3;
    near(lighting::wallRange(&edge, 8, 8, std::sqrt(.5), std::sqrt(.5), 100), 8 / std::sqrt(.5),
         "corner side occlusion");
    edge.tiles[1] = 0;
    near(lighting::wallRange(&edge, 8, 8, 0, 0, 100), 100, "zero vector");
    near(lighting::wallRange(nullptr, 8, 8, 0, 0, 100), 100, "no geometry");
    edge.tiles[15] = 3;
    near(lighting::wallRange(&edge, 1, 8, -1, 0, 10), 1, "wrapped seam wall");
    edge.tiles[15] = 0;
    near(lighting::wallRange(&edge, 1, 8, -1, 0, 10), 10, "mined wall opens light");
    check(lighting::area(World{}, {}, Actor{}, true, 0) == lighting::Area::None,
          "uninitialized world has no lamp area");
    check(!lighting::nightSurface(std::numeric_limits<double>::quiet_NaN()), "nonfinite hour");
    std::cout << "PASS lighting CPU checks=" << checks << " walls=" << walls
              << " apertures=" << apertures << " areas=" << areas << " mounts=" << mounts
              << " rig_steps=" << rigs << " buttonsRGBA=" << buttons
              << " original_mask_pixels=" << pixels << " servo_samples=" << samples
              << " bits=" << sizeof(void *) * 8 << '\n';
  } catch (const std::exception &e) {
    std::cerr << "FAIL lighting " << e.what() << " checks=" << checks << '\n';
    return 1;
  }
}

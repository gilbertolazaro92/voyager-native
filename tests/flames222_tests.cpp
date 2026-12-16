//222: equivalencia exacta de la optimización §5.3/§6.2 (flames/roots/cell-cache).
// La referencia implementa el algoritmo ORIGINAL (pre-ronda-222) con air() real;
// se exige igualdad byte a byte de los segmentos generados en un barrido de estados.
#include "../src/scorch_art.hpp"
#include "../src/strata.hpp"
#include "../src/eva_art.hpp"
#include "../src/water.hpp"
#include "../src/core.hpp"
#include "../src/state.hpp"
#include "../src/gl_frame_check.hpp"
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>
#include <random>
#include <iostream>
#include <algorithm>
using namespace vy;
static long checks=0;
static void ck(bool b,const char*s){++checks;if(!b)throw std::runtime_error(s);}

// ===== Referencia: copias literales del algoritmo pre-ronda-222 =====
static std::vector<eva::Point> refRoots(const World &w, const water::Flow &water,
                                        const water::Flow &lava, const Player &a, const scorch::Rig &rig,
                                        bool in, bool aboard) {
  if (!in || aboard || lava.cells.empty())
    return {};
  double crown = INFINITY, l = -a.w / 2, r = a.w / 2;
  for (auto q : rig) {
    crown = std::min(crown, q.y - q.ry);
    l = std::min(l, q.x - q.rx);
    r = std::max(r, q.x + q.rx);
  }
  struct Span {
    double lo, hi, y;
  };
  std::vector<Span> raw, sole;
  double head = a.y + crown;
  scorch::volumes(lava, a, a.x + l, a.x + r, head, a.y,
                  [&](double x0, double x1, double lip, double) {
                    if (lip <= head + scorch::E || !scorch::air(w, water, lava, (x0 + x1) / 2, lip - .01))
                      return;
                    for (auto q : rig) {
                      if (std::abs(a.y + q.y - lip) > q.ry + .7)
                        continue;
                      double lo = std::max(x0, a.x + q.x - q.rx), hi = std::min(x1, a.x + q.x + q.rx);
                      if (hi > lo)
                        raw.push_back({lo, hi, lip});
                    }
                    double lo = std::max(x0, a.x - a.w / 2), hi = std::min(x1, a.x + a.w / 2);
                    if (hi > lo && lip >= a.y - 3)
                      sole.push_back({lo, hi, lip});
                  });
  auto &parts = raw.empty() ? sole : raw;
  if (parts.empty())
    return {};
  std::stable_sort(parts.begin(), parts.end(),
                   [](auto a, auto b) { return a.lo == b.lo ? a.y < b.y : a.lo < b.lo; });
  std::vector<Span> spans;
  for (auto q : parts) {
    if (!spans.empty() && spans.back().y == q.y && spans.back().hi >= q.lo)
      spans.back().hi = std::max(spans.back().hi, q.hi);
    else
      spans.push_back(q);
  }
  double total = 0;
  for (auto q : spans)
    total += q.hi - q.lo;
  std::vector<eva::Point> out;
  for (double fraction : {.12, .82}) {
    double pos = total * fraction;
    bool found = false;
    for (auto q : spans) {
      double width = q.hi - q.lo;
      if (pos <= width) {
        out.push_back({q.lo + pos, q.y});
        found = true;
        break;
      }
      pos -= width;
    }
    if (!found) {
      auto q = spans.back();
      out.push_back({q.hi - scorch::E, q.y});
    }
  }
  return out;
}
static std::vector<std::pair<std::string, double>> refFlames(const scorch::View &v, const eva::Pose &o,
                                                             const scorch::Rig &rig, double x, double y,
                                                             double scale, bool reduced) {
  std::vector<std::pair<std::string, double>> out;
  auto rr = refRoots(v.w, v.water, v.lava, v.a, rig, v.in, v.aboard);
  if (rr.empty())
    return out;
  int frame = reduced ? 0 : int(std::floor(o.time * 9));
  auto run = [&](int px, int py, int width, const char *c) {
    int start = -1;
    for (int i = 0; i <= width; ++i) {
      bool ok = i < width &&
                scorch::air(v.w, v.water, v.lava, v.a.x + px + i + .5 - x, v.a.y + py + .5 - y);
      if (ok && start < 0)
        start = i;
      else if (!ok && start >= 0) {
        char buf[96];
        std::snprintf(buf, sizeof buf, "%d,%d,%d,%d,%s", px + start, py, i - start, 1, c);
        out.push_back({std::string(buf), 1.});
        start = -1;
      }
    }
  };
  double fork = rr[0][1] == rr[1][1] ? std::max(0., 1 - std::abs(rr[1][0] - rr[0][0]) / 5) : 0;
  for (int i = 1; i >= 0; --i) {
    auto p = rr[i];
    int bx = jr(x + p[0] - v.a.x), by = jr(y + p[1] - v.a.y) - 1, side = i ? 1 : -1, f = frame + 7 * i,
        h = std::max(3, jr((i ? 9 : 6) * scale * (.87 + .13 * std::sin(f * .67))));
    for (int j = 0; j < h; ++j) {
      double u = double(j) / h;
      int spread = jr((1 - u) * 2.35 * scale),
          cx = bx + jr(side * (u * (1.1 + .6 * std::sin(f * .46 + u * 4)) + fork * std::sqrt(u) * 3.2));
      run(cx - spread, by - j, 2 * spread + 1, u < .7 ? "#cf4926" : "#f46c31");
      if (j < h * .77)
        run(cx - std::max(0, spread - 1), by - j, std::max(1, 2 * spread - 1), "#ff973f");
      if (j < h * .45)
        run(cx, by - j, 1, "#ffe090");
    }
  }
  return out;
}
static std::vector<std::pair<std::string, double>> optFlames(const scorch::View &v, const eva::Pose &o,
                                                             const scorch::Rig &rig, double x, double y,
                                                             double scale, bool reduced,
                                                             scorch::FlamesProbe *probe) {
  std::vector<std::pair<std::string, double>> out;
  scorch::flames(v, o, rig, x, y, scale,
                 [&](int rx, int ry, int rw, int rh, const char *c, double a) {
                   char buf[96];
                   std::snprintf(buf, sizeof buf, "%d,%d,%d,%d,%s", rx, ry, rw, rh, c);
                   out.push_back({std::string(buf), a});
                 },
                 reduced, probe);
  return out;
}
// Mundo realista: llanura de roca en filas >= 6 con dos fosas abiertas de 2 celdas.
// Fosas: lava cols 28..63 (lip y=72), agua cols 2..14 (lip y=72).
struct Fixture {
  static World makeWorld() {
    World w;
    w.cols = 64;
    w.rows = 10;
    w.tiles.assign(size_t(w.cols) * w.rows, 0);
    for (int row = 6; row < w.rows; ++row)
      for (int col = 0; col < w.cols; ++col) w.tiles[size_t(row) * w.cols + col] = 1;
    for (int row = 4; row <= 5; ++row)
      for (int col = 28; col < 64; ++col) w.tiles[size_t(row) * w.cols + col] = 0;
    for (int row = 4; row <= 5; ++row)
      for (int col = 2; col <= 14; ++col) w.tiles[size_t(row) * w.cols + col] = 0;
    w.original = w.tiles;
    return w;
  }
  World w = makeWorld();
  water::Flow water{w, true}, lava{w, true};
  Fixture() {
    for (int col = 28; col < 64; ++col) {
      lava.put(5 * w.cols + col, 16);
      lava.put(4 * w.cols + col, 8);
    }
    for (int col = 2; col <= 14; ++col) {
      water.put(5 * w.cols + col, 16);
      water.put(4 * w.cols + col, 8);
    }
  }
};
int main() {
  try {
    ck(vy::GL_FRAME_CHECK_STRIDE == 64, "§5.4 stride default conservador");
    ck(vy::glFrameCheckDue(1, false) == false && vy::glFrameCheckDue(63, false) == false,
       "normal build: algunos frames sin glGetError");
    ck(vy::glFrameCheckDue(64, false) == true && vy::glFrameCheckDue(128, false) == true,
       "normal build: cada N frames se comprueba");
    ck(vy::glFrameCheckDue(1, true) == true && vy::glFrameCheckDue(77, true) == true,
       "diagnostics: siempre se comprueba");

    Fixture f;
    eva::Pose o;
    o.time = .37;
    o.phase = 0;
    o.walk = .4;
    o.air = 0;
    o.fly = 0;
    o.thrust = 0;
    o.crouch = 0;
    o.rise = 0;
    o.direction = 1;
    o.tool = 0;
    o.swim = 0;
    o.stroke = 0;
    auto rig = eva::plates(o, .8);

    std::mt19937 rng(20221215);
    uint64_t probeTotalAir = 0, probeTotalMisses = 0, probeFlames = 0, probeRoots = 0;
    int nonEmptyCases = 0;
    for (uint64_t seed = 1; seed <= 120; ++seed) {
      Player a;
      a.w = 28;
      a.h = 42;
      a.vx = a.vy = 0;
      int zone = int(seed % 10);
      std::uniform_real_distribution<double> ux(0., f.w.width() - .001), uy(60., 95.);
      if (zone < 6) {
        a.x = std::uniform_real_distribution<double>(28.5 * 16, 63.5 * 16)(rng);
        a.y = uy(rng);
      } else if (zone < 8) {
        a.x = std::uniform_real_distribution<double>(2.5 * 16, 14.5 * 16)(rng);
        a.y = uy(rng);
      } else {
        a.x = ux(rng);
        a.y = uy(rng);
      }
      a.facing = (seed % 2) ? 1 : -1;
      a.t = std::uniform_real_distribution<double>(0., 4.)(rng);
      a.walk = std::uniform_real_distribution<double>(0., 1.)(rng);
      a.air = 0;
      a.fly = 0;
      a.power = 0;
      a.crouch = 0;
      a.stroke = 0;
      bool inContact = zone < 6;
      scorch::View view{f.w, f.water, f.lava, a, inContact, false};
      eva::Pose pose = o;
      pose.time = a.t;
      pose.direction = a.facing;
      auto rigC = eva::plates(pose, .8);
      scorch::FlamesProbe probe{};
      auto opt = optFlames(view, pose, rigC, a.x, a.y, .8, /*reduced=*/false, &probe);
      auto ref = refFlames(view, pose, rigC, a.x, a.y, .8, /*reduced=*/false);
      if (!ref.empty())
        ++nonEmptyCases;
      ck(opt.size() == ref.size(), "§5.3 mismos segmentos (cantidad)");
      for (size_t i = 0; i < ref.size(); ++i) {
        ck(opt[i].first == ref[i].first, "§5.3 mismos segmentos (coord/color/ancho)");
        ck(opt[i].second == ref[i].second, "§5.3 mismos alfa");
      }
      auto rrOpt = scorch::roots(f.w, f.water, f.lava, a, rigC, inContact, false, &probe);
      probeTotalAir += probe.airEvals;
      probeTotalMisses += probe.cellMisses;
      probeFlames += probe.flamesCalls;
      probeRoots += probe.rootsCalls;
      auto rrRef = refRoots(f.w, f.water, f.lava, a, rigC, inContact, false);
      ck(rrOpt.size() == rrRef.size(), "§6.2 raíces (cantidad)");
      for (size_t i = 0; i < rrRef.size(); ++i)
        ck(rrOpt[i][0] == rrRef[i][0] && rrOpt[i][1] == rrRef[i][1], "§6.2 raíces exactas");
      // Reduced path must match as well (frame 0).
      auto optR = optFlames(view, pose, rigC, a.x, a.y, .8, /*reduced=*/true, nullptr);
      auto refR = refFlames(view, pose, rigC, a.x, a.y, .8, /*reduced=*/true);
      ck(optR.size() == refR.size(), "reduced: mismos segmentos");
      for (size_t i = 0; i < refR.size(); ++i)
        ck(optR[i].first == refR[i].first && optR[i].second == refR[i].second, "reduced exactas");
      (void)probe;
    }
    ck(nonEmptyCases > 5, "casos con llamas reales cubiertos");
    ck(probeTotalAir > probeTotalMisses, "§5.3 la caché por celda evita mapas redundantes");
    ck(probeFlames == 120 && probeRoots == 240, "sondas de contadores optativas (1 flames + 2 roots por semilla)");
    // Explicit sky row (y muy alto) must not crash and must be all-air when lava absent below player feet.
    {
      Player a;
      a.w = 28;
      a.h = 42;
      a.x = 400.;
      a.y = 30.; // por encima del mapa: fila < 0
      scorch::View view{f.w, f.water, f.lava, a, true, false};
      eva::Pose pose = o;
      pose.time = .9;
      auto rigC = eva::plates(pose, .8);
      auto segs = optFlames(view, pose, rigC, a.x, a.y, .8, false, nullptr);
      auto refs = refFlames(view, pose, rigC, a.x, a.y, .8, false);
      ck(segs.size() == refs.size(), "fila de cielo equivalente");
    }
    // Aboard: flames never draw.
    {
      Player a;
      a.w = 28;
      a.h = 42;
      a.x = 400.;
      a.y = 130.;
      scorch::View view{f.w, f.water, f.lava, a, true, true};
      eva::Pose pose = o;
      auto rigC = eva::plates(pose, .8);
      ck(optFlames(view, pose, rigC, a.x, a.y, .8, false, nullptr).empty(), "aboard: sin llamas");
    }
    std::cout << "FLAMES222_CPU_PASS checks=" << checks << " nonEmpty=" << nonEmptyCases
              << " airEvals=" << probeTotalAir << " cellMisses=" << probeTotalMisses
              << " ROOTS_FLAMES_CELLCACHE_EQUIVALENT=1 gl_frame_check=64\n";
    return 0;
  } catch (const std::exception &e) {
    std::cerr << "FLAMES222_CPU_FAIL " << e.what() << '\n';
    return 1;
  }
}

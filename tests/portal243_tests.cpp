// Ronda-243: contratos CPU-only del ExpeditionPortal 1.8.1 (src/game/portal.js +
// portal_art.js) portado a vy::portal. Sin GL: geometría del hueco, reloj/latch,
// y arte del marco de acero (determinista, sellado con hash FNV-1a 64).
// Imprime PORTAL243_CPU_PASS.
#include "../src/portal_transition.hpp"
#include <cstdio>
#include <cmath>
using namespace vy::portal;
static int fails = 0;
#define CHECK(cond, msg) do { if (!(cond)) { std::fprintf(stderr, "FAIL %s\n", msg); ++fails; } } while (0)

static uint64_t fnv1a(const std::vector<unsigned char> &v) {
  uint64_t h = 1469598103934665603ull;
  for (unsigned char b : v) { h ^= b; h *= 1099511628211ull; }
  return h;
}

int main() {
  // ---- geometría del hueco (JS line: max=(max(h,√3w/2+h/2)+6)/.774; r=max·p·(.055+.945p)) ----
  const double maxr = (270 > kRoot3 * 480 / 2. + 270 / 2. ? 270. : kRoot3 * 480 / 2. + 270 / 2.);
  const double M = (maxr + 6) / kBore;
  CHECK(std::abs(M - 719.2405605) < 1e-6, "max radius 480x270 matches JS constant");
  CHECK(holeRadius(480, 270, 0.) == 0.0, "t=0 radius zero");
  CHECK(std::abs(holeRadius(480, 270, 1.) - M) < 1e-9, "t=1 radius covers ultrapanorama");
  double prev = -1; bool monotonic = true;
  for (int i = 0; i <= 100; i++) {
    double r = holeRadius(480, 270, i / 100.);
    if (r < prev) monotonic = false;
    prev = r;
  }
  CHECK(monotonic, "hole radius non-decreasing in t");
  CHECK(holeRadius(480, 270, .5) > 0. && holeRadius(480, 270, .5) < holeRadius(480, 270, .75), "ease-out shape mid < 3/4");
  CHECK(clamp01(1.5) == 1.0 && clamp01(-.5) == 0.0, "clamp01 bounds");

  // ---- triángulo del hueco: ápice arriba, base abajo, hole = radius*(BORE+.010) ----
  Hole h = holeTriangle(480, 270, .5);
  double hole = h.r * (kBore + .010);
  CHECK(std::abs((h.y - h.y0) - hole) < 1e-9, "apex at hole radius");
  CHECK(std::abs((h.x1 - h.x) - kRoot3 * hole / 2.) < 1e-9, "base/2 = √3/2·hole");
  CHECK(std::abs(h.x0 - 240) < 1e-9 && std::abs(h.y1 - (135 + hole / 2)) < 1e-9, "center matches drawPortal (w/2,h/2)");
  CHECK(h.y0 < h.y1 && h.x2 < h.x1, "winding apex-up");

  // ---- reloj del portal: duración, cruce del latch UNA vez, término exacto ----
  Portal p; p.begin(false);
  CHECK(p.duration == 1.0 && p.active && !p.latched && !p.finished, "begin(full) state");
  int latches = 0;
  double now = 0;
  while (true) { // dt=.25: cruza .5 en el segundo paso
    now += .25;
    if (!p.update(.25, [&] { ++latches; return true; })) break;
    if (now > 5) break;
  }
  CHECK(latches == 1 && p.latched && p.sound == "sent", "latch fires exactly once (sound sent)");
  CHECK(p.finished && !p.active && std::abs(p.elapsed - 1.0) < 1e-9, "portal completes at duration");
  CHECK(p.t() == 1.0, "t() saturates at 1");

  Portal pr; pr.begin(true);
  CHECK(pr.duration == .15 && pr.reduced, "reduced motion .15s");

  Portal pm; pm.begin(false); // latch negado hasta pasado el punto medio: reintenta sólo en la ventana
  int calls = 0, denies = 0;
  while (pm.update(.1, [&] { ++calls; if (calls < 4) { ++denies; return false; } return true; })) {}
  CHECK(pm.sound == "sent" && pm.latched, "latch retried until audio available");
  CHECK(calls == 4 && denies == 3, "latch only attempted at/after midpoint (first .5, then .6 .7 denied, .8 sent)");

  Portal pu; pu.begin(false); // audio inutilizable para siempre: nunca sent, termina igualmente
  while (pu.update(.1, [] { return false; })) {}
  CHECK(pu.sound == "muted" && !pu.latched && pu.finished, "unusable audio ends muted, never latched");

  // ---- arte del acero: determinista, anillo opaco + garganta transparente, hash sellado ----
  auto a = paintSteel();
  auto b = paintSteel();
  CHECK(a.size() == size_t(kFrameW) * kFrameH * 4, "steel canvas 360x310");
  bool identical = a == b;
  CHECK(identical, "paintSteel deterministic");
  auto px = [&](int x, int y) { return &a[(size_t(y) * kFrameW + x) * 4]; };
  CHECK(px(kCenterX, kCenterY)[3] == 0, "bore center fully transparent");
  CHECK(px(kCenterX, 9)[3] == 255, "apex steel band opaque just below apex (y=9)");
  CHECK(px(kCenterX, 275)[3] == 0 && px(kCenterX, 285)[3] == 255, "bore/steel boundary at scaled base edge (y~280)");
  // un píxel claramente dentro del anillo (sobre la arista superior izquierda del chaflán)
  size_t opaque = 0; for (size_t i = 3; i < a.size(); i += 4) if (a[i]) ++opaque;
  CHECK(opaque > 15000 && opaque < 30000, "opaque ring area ≈ JS ring (19966)");
  const uint64_t hash = fnv1a(a);
  std::fprintf(stderr, "portal243 steel fnv1a=0x%016llx\n", (unsigned long long)hash);
  CHECK(hash == 0x1504d4d33bb653a1ull, "steel art sealed (fnv1a 64)");

  if (fails) { std::fprintf(stderr, "PORTAL243_FAIL %d\n", fails); return 1; }
  std::printf("PORTAL243_CPU_PASS\n");
  return 0;
}

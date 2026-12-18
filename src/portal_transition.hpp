#pragma once
// 243 — 1.8.1 src/game/portal.js + portal_art.js: cubierta ExpeditionPortal
// título↔partida. Carga par (composited-on-renderer, modo direct de 1.8.1):
// las "fotos" del WebView no existen en el port. INSIDE = escena viva recortada al
// triángulo (GL_CLIP_PLANE0..2, en main.cpp); OUTSIDE = snapshot literal de la
// portada 480x270 capturado en commit (Canvas cpu); marco de acero rasterizado una
// sola vez con las MISMAS constantes/LCG que paintSteel (carga par, AA no incluida:
// los bordes se suavizan con GL_LINEAR al escalar k≈2.8x, ver portalGLDrawRim).
// Módulo CPU-puro y verificable sin GL: ver tests/portal243_tests.cpp.
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <string>
#include <vector>
namespace vy::portal {
inline constexpr double kRoot3 = 1.7320508075688772;
inline constexpr double kRadius = 196, kCenterX = 180, kCenterY = 204;
inline constexpr int kFrameW = 360, kFrameH = 310;
inline constexpr double kBore = .774;
inline double clamp01(double t) { return std::min(1., std::max(0., t)); }
// portalGeometry(w,h,t): radio del HUECO (no del canto exterior); cubre también el caso
// ultrapanorámico porque el diámetro interior supera la esquina más lejana en t=1.
inline double holeRadius(double w, double h, double t) {
  const double maxr = (std::max(h, kRoot3 * w / 2. + h / 2.) + 6) / kBore;
  const double p = clamp01(t);
  return maxr * p * (.055 + .945 * p);
}
// Vértices del triángulo del hueco (ápice arriba). Hole = radius*(BORE+.010).
struct Hole {
  double x = 0, y = 0, r = 0;
  double x0 = 0, y0 = 0, x1 = 0, y1 = 0, x2 = 0, y2 = 0;
};
inline Hole holeTriangle(double w, double h, double t) {
  const double r = holeRadius(w, h, t);
  const double hole = r * (kBore + .010);
  Hole q;
  q.x = w / 2; q.y = h / 2; q.r = r;
  q.x0 = q.x; q.y0 = q.y - hole;
  q.x1 = q.x + kRoot3 * hole / 2; q.y1 = q.y + hole / 2;
  q.x2 = q.x - kRoot3 * hole / 2; q.y2 = q.y + hole / 2;
  return q;
}
// Reloj del portal (1.8.1 ExpeditionPortal.update). Sin asignar salida del lazo.
struct Portal {
  bool active = false, inward = true, reduced = false, latched = false, finished = false;
  double elapsed = 0, duration = 1;
  int frames = 0;
  double last = 0;               // steady_clock::now() en segundos, fijado por el caller
  std::string sound = "waiting"; // sent | muted (1.8.1 diagnostics parity)
  void begin(bool reducedMotion) {
    active = true; inward = true; reduced = reducedMotion; latched = false; finished = false;
    elapsed = 0; duration = reducedMotion ? .15 : 1.0; frames = 0; sound = "waiting";
  }
  double t() const { return duration > 0 ? clamp01(elapsed / duration) : 1.0; }
  void tickFrame() { ++frames; }
  // Avanza; devuelve true mientras sigue cubriendo. El latch suena EXACTAMENTE una vez,
  // en el primer cruce del punto medio (t>=.5); si el canal de audio no existe/falla,
  // sound="muted" y reintenta en los siguientes frames hasta el cruce (1.8.1: nunca tras él).
  template <class PlayLatch> bool update(double dt, PlayLatch &&playLatch) {
    if (!active) return false;
    if (!std::isfinite(dt) || dt < 0) dt = 0;
    elapsed = std::min(duration, elapsed + dt);
    if (!latched && elapsed >= duration * .5 - 1e-8) {
      if (playLatch()) { latched = true; sound = "sent"; }
      else sound = "muted";
    }
    if (elapsed >= duration - 1e-8) { finished = true; active = false; return false; }
    return true;
  }
};
// ---------- rasterizer (scanline edge-function) ----------
struct RGBA { unsigned char r, g, b, a; };
inline uint32_t hexRGB(const char *s) { // "#rrggbb"
  unsigned n = 0;
  for (const char *p = s + 1; *p; ++p) {
    char c = *p;
    n = (n << 4) | unsigned(c <= '9' ? c - '0' : (c | 32) - 'a' + 10);
  }
  return n & 0xffffffu;
}
inline void put(std::vector<unsigned char> &img, int W, int H, int x, int y, uint32_t rgb, unsigned a = 255) {
  if (x < 0 || y < 0 || x >= W || y >= H) return;
  size_t k = (size_t(y) * size_t(W) + size_t(x)) * 4;
  img[k] = (rgb >> 16) & 255; img[k + 1] = (rgb >> 8) & 255; img[k + 2] = rgb & 255; img[k + 3] = (unsigned char)a;
}
inline double edge(double ax, double ay, double bx, double by, double px, double py) {
  return (px - ax) * (by - ay) - (py - ay) * (bx - ax);
}
inline void tri(std::vector<unsigned char> &img, int W, int H, double ax, double ay, double bx, double by,
                double cx, double cy, uint32_t rgb, unsigned a = 255) {
  double minx = std::max(0., std::floor(std::min({ax, bx, cx}))), maxx = std::min(double(W - 1), std::ceil(std::max({ax, bx, cx})));
  double miny = std::max(0., std::floor(std::min({ay, by, cy}))), maxy = std::min(double(H - 1), std::ceil(std::max({ay, by, cy})));
  double d = edge(ax, ay, bx, by, cx, cy);
  if (d == 0) return;
  for (int y = int(miny); y <= int(maxy); y++)
    for (int x = int(minx); x <= int(maxx); x++) {
      double px = x + .5, py = y + .5;
      double w0 = edge(bx, by, cx, cy, px, py), w1 = edge(cx, cy, ax, ay, px, py), w2 = edge(ax, ay, bx, by, px, py);
      bool neg = (w0 < 0 || w1 < 0 || w2 < 0), pos = (w0 > 0 || w1 > 0 || w2 > 0); // interior: all same sign
      if (!(neg && pos)) put(img, W, H, x, y, rgb, a);
    }
}
inline void quad(std::vector<unsigned char> &img, int W, int H, double ax, double ay, double bx, double by,
                 double cx, double cy, double dx, double dy, uint32_t rgb, unsigned a = 255) {
  tri(img, W, H, ax, ay, bx, by, cx, cy, rgb, a);
  tri(img, W, H, ax, ay, cx, cy, dx, dy, rgb, a);
}
inline void rectFill(std::vector<unsigned char> &img, int W, int H, int x, int y, int w, int h, uint32_t rgb) {
  for (int j = y; j < y + h; j++)
    for (int i = x; i < x + w; i++)
      put(img, W, H, i, j, rgb, 255);
}
// Determinismo JS: n = (Math.imul(n,1664525) + 1013904223) >>> 0; rnd = n/4294967296.
struct Lcg {
  uint32_t n = 0x85f13a;
  double next() { n = n * 1664525u + 1013904223u; return double(n) / 4294967296.0; }
};
// paintSteel() — carga par literal de portal_art.js (sin AA; ver cabecera).
inline std::vector<unsigned char> paintSteel() {
  const int W = kFrameW, H = kFrameH;
  const double R = kRadius;
  const double V[3][2] = {{0, -R}, {kRoot3 * R / 2, R / 2}, {-kRoot3 * R / 2, R / 2}};
  const char *steel[3][8] = {
    {"#222b31", "#acb5af", "#778583", "#495b61", "#394750", "#d4c9af", "#625950", "#26343a"},
    {"#20282d", "#c0c1ae", "#9daca3", "#677477", "#53615f", "#86877b", "#56483b", "#202d32"},
    {"#1b282f", "#8b9e9e", "#bdc4b6", "#78888a", "#586b70", "#d4cbaf", "#665a4c", "#233139"},
  };
  const double chamfer[7][3] = {
    {.991, .973, 1},{.974, .951, 2},{.952, .839, 3},{.849, .832, 4},
    {.833, .819, 5},{.819, .798, 6},{.798, .781, 7},
  };
  std::vector<unsigned char> img(size_t(W) * size_t(H) * 4, 0);
  auto at = [&](const double a[2], const double b[2], double s, double f) {
    return std::pair<double, double>{(a[0] + (b[0] - a[0]) * s) * f + kCenterX,
                                     (a[1] + (b[1] - a[1]) * s) * f + kCenterY};
  };
  Lcg rnd;
  for (int i = 0; i < 3; i++) {
    const double *a = V[i], *b = V[(i + 1) % 3];
    uint32_t colors[8];
    for (int j = 0; j < 8; j++) colors[j] = hexRGB(steel[i][j]);
    auto strip = [&](double s, double t, double outer, double inner, uint32_t c) {
      auto p00 = at(a, b, s, outer), p10 = at(a, b, t, outer), p11 = at(a, b, t, inner), p01 = at(a, b, s, inner);
      quad(img, W, H, p00.first, p00.second, p10.first, p10.second, p11.first, p11.second, p01.first, p01.second, c);
    };
    strip(0, 1, 1, kBore, hexRGB("#17242b"));              // silueta base
    for (auto &ch : chamfer)                                // chamfers 1.8.1: strip(0,1,out,inside,colors[col])
      strip(0, 1, ch[0], ch[1], colors[int(ch[2])]);
    for (int j = 0; j < 72; j++) {                                // estrías discontinuas
      double u = .018 + .95 * rnd.next();
      double v = .85 + .095 * rnd.next();
      double uEnd = std::min(.988, u + .002 + .032 * rnd.next());
      double vIn = v - .003 - rnd.next() * .006;
      strip(u, uEnd, v, vIn, hexRGB(rnd.next() < .52 ? "#65777a" : "#485a60"));
    }
    const uint32_t rust[5] = {hexRGB("#563c32"), hexRGB("#714637"), hexRGB("#935338"), hexRGB("#ac6843"), hexRGB("#c18b61")};
    for (double join : {.14, .49, .82}) {                         // juntas + óxido
      double side = rnd.next() < .5 ? -1 : 1;
      strip(join - .004, join + .003, .949, .841, hexRGB("#2c383b"));
      strip(join + .003, join + .007, .948, .849, hexRGB("#919995"));
      for (int j = 0; j < 38; j++) {
        double u = rnd.next();
        u = u * u;
        double v = .853 + .087 * rnd.next();
        double s = join + side * u * .095;
        double sEnd = s + .003 + (1 - u) * rnd.next() * .026;
        double vEnd = v - .005 - (1 - u) * rnd.next() * .047;
        strip(s, sEnd, v, vEnd, rust[size_t(rnd.next() * 5) % 5]);
      }
    }
    for (double u : {.07, .171, .337, .514, .692, .848, .939}) {  // cabezas de remache
      auto p = at(a, b, u, .90);
      int xx = int(std::floor(p.first + .5)), yy = int(std::floor(p.second + .5));
      rectFill(img, W, H, xx - 3, yy - 2, 6, 5, hexRGB("#384244"));
      rectFill(img, W, H, xx - 2, yy + 2, 4, 2, hexRGB("#263138"));
      rectFill(img, W, H, xx - 2, yy - 2, 4, 3, hexRGB("#9daaa5"));
      rectFill(img, W, H, xx - 1, yy,     3, 2, hexRGB("#4a5556"));
      rectFill(img, W, H, xx - 2, yy - 2, 2, 1, hexRGB("#d7d3b9"));
      rectFill(img, W, H, xx - 1, yy,     2, 1, hexRGB("#28373b"));
    }
    for (double u : {.27, .288}) {                                // marcas de ensamblado
      auto p00 = at(a, b, u, .927), p10 = at(a, b, u + .009, .927), p11 = at(a, b, u + .017, .879), p01 = at(a, b, u + .008, .879);
      quad(img, W, H, p00.first, p00.second, p10.first, p10.second, p11.first, p11.second, p01.first, p01.second, hexRGB("#afa285"));
    }
  }
  return img;
}
} // namespace vy::portal

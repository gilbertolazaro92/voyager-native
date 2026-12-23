#pragma once
#include "eva_art.hpp"
#include "ship_flight_art.hpp"
#include "sortie_model.hpp"
#include <map>
#include <unordered_map>
//278 Dibujo del combate espacial de 1.8.4: alcaudon_art.js (AC-01), interceptor_art.js
// (escolta enemiga) y orbital_fx.js (proyectiles, impactos y reactor). Las tablas de
// poligonos salen de esas fuentes por conversion mecanica; el casco es el Alondra que
// ya dibuja ship_flight_art.hpp. Solo lectura: ni simulacion, ni azar, ni guardado.
// Diferencia declarada: el navegador suaviza los bordes de cada fillRect; aqui los
// rectangulos se ajustan al pixel (sin costuras) y las estampas se reducen por area.
namespace vy::orbital {
using Pt = std::array<double, 2>;
using Pts = std::initializer_list<Pt>;
using Tris = std::initializer_list<std::array<double, 3>>;
using Nums = std::initializer_list<double>;
using Tones = std::array<const char *, 4>;

// Contexto 2D minimo: matriz afin, opacidad y recorte rectangular con pila.
struct Pen {
  startup::Canvas &out;
  struct State {
    double a = 1, b = 0, c = 0, d = 1, e = 0, f = 0, alpha = 1, l = 0, t = 0, r = 1e9, w = 1e9;
  } s;
  std::vector<State> stack;
  std::vector<std::array<double, 10>> *log = nullptr;  // solo pruebas: rectangulos emitidos
  explicit Pen(startup::Canvas &canvas) : out(canvas) {}
  void save() { stack.push_back(s); }
  void restore() {
    s = stack.back();
    stack.pop_back();
  }
  void translate(double x, double y) {
    s.e += s.a * x + s.c * y;
    s.f += s.b * x + s.d * y;
  }
  void scale(double x, double y) {
    s.a *= x;
    s.b *= x;
    s.c *= y;
    s.d *= y;
  }
  void rotate(double q) {
    const double co = std::cos(q), si = std::sin(q), a = s.a, b = s.b, c = s.c, d = s.d;
    s.a = a * co + c * si;
    s.b = b * co + d * si;
    s.c = c * co - a * si;
    s.d = d * co - b * si;
  }
  Pt at(double x, double y) const { return {s.a * x + s.c * y + s.e, s.b * x + s.d * y + s.f}; }
  void clip(double x, double y, double w, double h) {
    const auto p = at(x, y), q = at(x + w, y + h);
    s.l = std::max(s.l, std::min(p[0], q[0]));
    s.t = std::max(s.t, std::min(p[1], q[1]));
    s.r = std::min(s.r, std::max(p[0], q[0]));
    s.w = std::min(s.w, std::max(p[1], q[1]));
  }
  void put(int x, int y, RGB q, double alpha) {
    if (x + .5 >= s.l && x + .5 < s.r && y + .5 >= s.t && y + .5 < s.w) out.pixel(x, y, q, alpha);
  }
  void rect(double x, double y, double w, double h, const char *hex) {
    if (!(w > 0) || !(h > 0)) return;
    const RGB q = startup::rgb(hex);
    const auto p0 = at(x, y), p1 = at(x + w, y), p2 = at(x + w, y + h), p3 = at(x, y + h);
    if (log)
      log->push_back({p0[0], p0[1], p1[0], p1[1], p2[0], p2[1], p3[0], p3[1],
                      double(q.r * 65536 + q.g * 256 + q.b), s.alpha});
    if (!s.b && !s.c) {
      const int l = jr(std::min(p0[0], p2[0])), t = jr(std::min(p0[1], p2[1]));
      const int r = std::max(l + 1, int(jr(std::max(p0[0], p2[0])))), b = std::max(t + 1, int(jr(std::max(p0[1], p2[1]))));
      for (int j = std::max(0, t); j < std::min(out.r.h, b); ++j)
        for (int i = std::max(0, l); i < std::min(out.r.w, r); ++i) put(i, j, q, s.alpha);
      return;
    }
    // Girado: centros de pixel dentro del paralelogramo, con media decima de holgura.
    const double det = s.a * s.d - s.b * s.c;
    if (!det) return;
    const int l = int(std::floor(std::min({p0[0], p1[0], p2[0], p3[0]}))), r = int(std::ceil(std::max({p0[0], p1[0], p2[0], p3[0]})));
    const int t = int(std::floor(std::min({p0[1], p1[1], p2[1], p3[1]}))), b = int(std::ceil(std::max({p0[1], p1[1], p2[1], p3[1]})));
    for (int j = std::max(0, t); j < std::min(out.r.h, b); ++j)
      for (int i = std::max(0, l); i < std::min(out.r.w, r); ++i) {
        const double dx = i + .5 - s.e, dy = j + .5 - s.f, u = (s.d * dx - s.c * dy) / det, v = (s.a * dy - s.b * dx) / det;
        if (u >= x - .05 && u < x + w + .05 && v >= y - .05 && v < y + h + .05) put(i, j, q, s.alpha);
      }
  }
  void straight(const Raster &src, double x, double y, double k, double keep);
  // Media por area sobre la huella de cada pixel (alfa premultiplicado). Con escala 1
  // y sin giro equivale a copiar la imagen. `keep` recorta el borde casi transparente.
  void image(const Raster &src, double x, double y, double k = 1, double keep = .22) {
    const double det = s.a * s.d - s.b * s.c;
    if (!det || !src.w || !src.h) return;
    const Pt q[4] = {at(x, y), at(x + src.w * k, y), at(x + src.w * k, y + src.h * k), at(x, y + src.h * k)};
    double l = 1e9, t = 1e9, r = -1e9, b = -1e9;
    for (auto p : q) {
      l = std::min(l, p[0]);
      r = std::max(r, p[0]);
      t = std::min(t, p[1]);
      b = std::max(b, p[1]);
    }
    const double iu = s.d / det / k, iv = -s.c / det / k, ju = -s.b / det / k, jv = s.a / det / k;
    if (!s.b && !s.c) return straight(src, x, y, k, keep);
    const int nx = std::clamp(int(std::ceil(std::abs(iu) + std::abs(iv) - 1e-9)), 1, 8), ny = std::clamp(int(std::ceil(std::abs(ju) + std::abs(jv) - 1e-9)), 1, 8);
    for (int j = std::max(0, int(std::floor(t))); j < std::min(out.r.h, int(std::ceil(b))); ++j)
      for (int i = std::max(0, int(std::floor(l))); i < std::min(out.r.w, int(std::ceil(r))); ++i) {
        double sum[4] = {};
        for (int m = 0; m < ny; ++m)
          for (int n = 0; n < nx; ++n) {
            const double dx = i + (n + .5) / nx - s.e, dy = j + (m + .5) / ny - s.f;
            const int u = int(std::floor(iu * dx + iv * dy - x / k)), v = int(std::floor(ju * dx + jv * dy - y / k));
            if (u < 0 || v < 0 || u >= src.w || v >= src.h) continue;
            const auto *p = src.data.data() + (size_t(v) * src.w + u) * 4;
            for (int z = 0; z < 3; ++z) sum[z] += p[z] * p[3];
            sum[3] += p[3];
          }
        const double cover = sum[3] / (255. * nx * ny);
        if (cover < keep) continue;
        put(i, j, {uint8_t(sum[0] / sum[3] + .5), uint8_t(sum[1] / sum[3] + .5), uint8_t(sum[2] / sum[3] + .5)}, s.alpha * std::min(1., cover * 1.12));
      }
  }
};
// Sin giro las muestras de cada columna y fila son fijas: se calculan una sola vez.
inline void Pen::straight(const Raster &src, double x, double y, double k, double keep) {
  auto axis = [&](double scale, double shift, double from, int size, double lo, double hi, int limit, int &first, int &each) {
    const double p = scale * from + shift, q = scale * (from + size * k) + shift, step = 1 / (scale * k);
    first = std::max({0, int(std::floor(std::min(p, q))), int(std::ceil(std::max(lo, -1e6) - .5))});
    const int last = std::min({limit, int(std::ceil(std::max(p, q))), int(std::ceil(std::min(hi, 1e6) - .5))});
    each = std::clamp(int(std::ceil(std::abs(step) - 1e-9)), 1, 8);
    std::vector<int> at(size_t(std::max(0, last - first) * each));
    for (int i = first, z = 0; i < last; ++i)
      for (int n = 0; n < each; ++n, ++z) {
        const int u = int(std::floor((i + (n + .5) / each - shift) * step - from / k));
        at[size_t(z)] = u < 0 || u >= size ? -1 : u;
      }
    return at;
  };
  int l = 0, t = 0, nx = 1, ny = 1;
  const auto us = axis(s.a, s.e, x, src.w, s.l, s.r, out.r.w, l, nx), vs = axis(s.d, s.f, y, src.h, s.t, s.w, out.r.h, t, ny);
  const int wide = int(us.size()) / nx, tall = int(vs.size()) / ny, full = nx * ny * 255;
  for (int j = 0; j < tall; ++j)
    for (int i = 0; i < wide; ++i) {
      unsigned r = 0, g = 0, b = 0, a = 0;
      for (int m = 0; m < ny; ++m) {
        const int v = vs[size_t(j * ny + m)];
        if (v < 0) continue;
        const auto *row = src.data.data() + size_t(v) * src.w * 4;
        for (int n = 0; n < nx; ++n) {
          const int u = us[size_t(i * nx + n)];
          if (u < 0) continue;
          const auto *p = row + size_t(u) * 4;
          const unsigned q = p[3];
          if (!q) continue;
          r += p[0] * q;
          g += p[1] * q;
          b += p[2] * q;
          a += q;
        }
      }
      if (!a || a < keep * full) continue;
      out.pixel(l + i, t + j, {uint8_t((r + a / 2) / a), uint8_t((g + a / 2) / a), uint8_t((b + a / 2) / a)}, s.alpha * std::min(1., a * 1.12 / full));
    }
}
inline void R(Pen &c, double x, double y, double w, double h, const char *col) { c.rect(jr(x), jr(y), w, h, col); }
template <class List> inline void fan(Pen &c, const List &pts, const char *col) {
  double lo = 1e5, hi = -1e5;
  for (const auto &p : pts) {
    lo = std::min(lo, p[1]);
    hi = std::max(hi, p[1]);
  }
  std::vector<double> xs;
  const auto v = std::data(pts);
  const size_t n = std::size(pts);
  for (int y = int(std::ceil(lo - .5)); y < hi - .5; ++y) {
    xs.clear();
    const double sy = y + .5;
    for (size_t i = 0, j = n - 1; i < n; j = i++)
      if ((v[j][1] > sy) != (v[i][1] > sy)) xs.push_back(v[j][0] + (sy - v[j][1]) * (v[i][0] - v[j][0]) / (v[i][1] - v[j][1]));
    std::sort(xs.begin(), xs.end());
    for (size_t i = 0; i + 1 < xs.size(); i += 2) {
      const int l = int(std::ceil(xs[i] - .5)), r = int(std::ceil(xs[i + 1] - .5));
      if (r > l) c.rect(l, y, r - l, 1, col);
    }
  }
}
inline void P(Pen &c, Pts pts, const char *col) { fan(c, pts, col); }
inline void L(Pen &c, double ax, double ay, double bx, double by, const char *col, int n = 1) {
  int x = jr(ax), y = jr(ay);
  const int xx = jr(bx), yy = jr(by), dx = std::abs(xx - x), sx = x < xx ? 1 : -1, dy = -std::abs(yy - y), sy = y < yy ? 1 : -1;
  for (int err = dx + dy;;) {
    c.rect(x, y, n, n, col);
    if (x == xx && y == yy) return;
    const int e = 2 * err;
    if (e >= dy) {
      err += dy;
      x += sx;
    }
    if (e <= dx) {
      err += dx;
      y += sy;
    }
  }
}
inline void O(Pen &c, double x, double y, double rx, double ry, const char *col) {
  for (int k = -int(std::floor(ry)); k <= ry; ++k) {
    const int s = jr(rx * std::sqrt(std::max(0., 1 - k * k / (ry * ry))));
    c.rect(jr(x) - s, jr(y) + k, 2 * s + 1, 1, col);
  }
}
inline void line(Pen &c, Pts pts, const char *col, int n = 1) {
  for (auto p = pts.begin(), q = p + 1; q != pts.end(); p = q++) L(c, (*p)[0], (*p)[1], (*q)[0], (*q)[1], col, n);
}
struct Stamp {
  Raster image;
  int ox = 0, oy = 0;
  // Sin margenes transparentes: componer la pose cuesta lo que ocupa cada pieza.
  void trim() {
    int l = image.w, t = image.h, r = 0, b = 0;
    for (int y = 0; y < image.h; ++y)
      for (int x = 0; x < image.w; ++x)
        if (image.data[(size_t(y) * image.w + x) * 4 + 3]) {
          l = std::min(l, x);
          t = std::min(t, y);
          r = std::max(r, x + 1);
          b = std::max(b, y + 1);
        }
    if (r <= l) return;
    Raster next(r - l, b - t);
    for (int y = t; y < b; ++y) std::copy_n(image.data.data() + (size_t(y) * image.w + l) * 4, size_t(r - l) * 4, next.data.data() + size_t(y - t) * next.w * 4);
    image = std::move(next);
    ox -= l;
    oy -= t;
  }
};
// Estampas de piezas: se pintan una vez por proceso; por cuadro solo se compone la pose.
template <class Paint> inline const Stamp &cached(const std::string &key, int w, int h, int ox, int oy, Paint paint) {
  static std::unordered_map<std::string, Stamp> memo;
  auto it = memo.find(key);
  if (it == memo.end()) {
    startup::Canvas canvas(w, h);
    Pen pen(canvas);
    pen.translate(ox, oy);
    paint(pen);
    Stamp made{std::move(canvas.r), ox, oy};
    made.trim();
    it = memo.emplace(key, std::move(made)).first;
  }
  return it->second;
}
inline void put(Pen &c, const Stamp &im, double x = 0, double y = 0) { c.image(im.image, jr(x) - im.ox, jr(y) - im.oy); }
inline double bound(double v) { return std::clamp(v, 0., 1.); }

// ===== AC-01 «Alondra afilada» (alcaudon_art.js) =====
namespace fighter {
struct Palette {
  const char *ink = "#202735", *deep = "#2c3949", *dark = "#405363", *steel = "#637985", *mid = "#8e9e9f", *shade = "#b1b8ad", *ivory = "#dcdac5", *sun = "#f9ecd0", *white = "#fff9e0", *copper = "#cb7047", *burn = "#914f40", *flame = "#f5a467", *amber = "#ffd592", *mint = "#a7e9d5", *aqua = "#60c5c6", *glass = "#294b60";
};
inline constexpr Palette C{};
inline constexpr double SCALE = .195;
inline void rivet(Pen &c, double x, double y) {
  R(c, x, y, 2, 2, C.steel);
  R(c, x, y, 1, 1, C.sun);
}
inline void scores(Pen &c, Tris bars) {
  for (auto [x, y, w] : bars) {
    L(c, x, y, x + w, y - 1, C.steel);
    L(c, x, y - 1, x + std::max(1., w - 2), y - 2, C.sun);
  }
}
inline void wing(Pen &c, bool far) {
  c.save();
  c.scale(far ? 0.88 : 1, far ? -1 : 1);
  P(c, {{27, 0},{10, 12},{-34, 41},{-110, 64},{-127, 64},{-105, 44},{-64, 18},{-39, 3},{-24, -2}}, C.ink);
  P(c, {{24, 1},{7, 11},{-37, 38},{-111, 60},{-121, 61},{-100, 42},{-60, 17},{-38, 4}}, far ? C.steel : C.shade);
  P(c, {{-119, 58},{-97, 40},{-54, 15},{-33, 6},{-18, 5},{-47, 24},{-92, 47}}, far ? C.mid : C.ivory);
  P(c, {{-92, 48},{-48, 26},{-20, 6},{12, 3},{-28, 30},{-64, 43},{-104, 54}}, far ? C.shade : C.ivory);
  P(c, {{-113, 57},{-81, 41},{-66, 37},{-97, 53},{-117, 60}}, far ? C.burn : C.copper);
  P(c, {{-109, 58},{-87, 48},{-77, 44},{-84, 50},{-111, 59}}, far ? C.copper : C.flame);
  P(c, {{-119, 60},{-100, 54},{-67, 45},{-34, 31},{7, 9},{-38, 39},{-113, 61}}, far ? C.dark : C.steel);
  line(c, {{-119, 58},{-96, 40},{-58, 18},{-36, 6},{-18, 4}}, far ? C.mid : C.sun);
  line(c, {{-115, 61},{-69, 47},{-38, 35},{-16, 22}}, C.dark);
  line(c, {{-94, 41},{-86, 42},{-84, 48}}, C.steel);
  line(c, {{-71, 27},{-60, 28},{-54, 34}}, C.steel);
  line(c, {{-43, 14},{-39, 19},{-28, 20}}, C.mid);
  line(c, {{-67, 35},{-57, 31},{-36, 17}}, far ? C.shade : C.sun);
  for (int j = 0; j < 5; j++) {
  L(c, -65 + j * 3, 39 - j * 2, -61 + j * 3, 38 - j * 2, C.steel);
  }
  for (auto [x, y] : Pts{{-111, 55},{-91, 44},{-71, 33},{-57, 27},{-40, 17},{-28, 12},{-11, 8}}) rivet(c, x, y);
  if (!far) {
  R(c, -118, 59, 3, 1, C.aqua);
  R(c, -118, 59, 1, 1, C.white);
  scores(c, {{-75, 39, 5},{-48, 26, 4},{-32, 18, 3}});
  }
  c.restore();
}
inline void beak(Pen &c) {
  P(c, {{43, 2},{65, -3},{82, -7},{102, -1},{125, 7},{141, 11},{135, 15},{101, 20},{56, 22},{27, 16}}, C.ink);
  P(c, {{44, 5},{70, 0},{83, -5},{104, 2},{132, 10},{140, 11},{104, 14},{59, 17},{33, 14}}, C.ivory);
  P(c, {{43, 4},{66, 0},{83, -6},{107, 2},{138, 10},{125, 9},{85, -3},{64, 3}}, C.sun);
  P(c, {{43, 14},{74, 11},{93, 6},{115, 10},{101, 13},{65, 18},{38, 17}}, C.shade);
  P(c, {{49, 18},{100, 13},{128, 12},{137, 12},{100, 18},{57, 21}}, C.steel);
  line(c, {{63, 4},{78, 4},{82, 1},{93, 2}}, C.mid);
  line(c, {{101, 5},{102, 9},{95, 12}}, C.mid);
  line(c, {{92, 16},{114, 13},{124, 13}}, C.dark);
  R(c, 113, 11, 7, 1, C.copper);
  R(c, 127, 11, 6, 1, C.white);
  for (int i = 0; i < 5; i++) {
  L(c, 49 + i * 3, 9 - (i % 2), 51 + i * 3, 8 - (i % 2), C.steel);
  }
  for (auto [x, y] : Pts{{67, 7},{84, 0},{96, 5},{109, 9}}) rivet(c, x, y);
}
inline void socket(Pen &c) {
  P(c, {{-60, 0},{-38, -6},{-21, -8},{14, -3},{29, 2},{26, 9},{8, 15},{-27, 19},{-51, 17},{-64, 11}}, C.ink);
  P(c, {{-60, 2},{-32, -4},{-22, -6},{14, -1},{24, 3},{7, 10},{-31, 15},{-50, 12}}, C.ivory);
  P(c, {{-59, 8},{-32, 11},{20, 3},{24, 5},{3, 13},{-29, 17},{-52, 14}}, C.shade);
  P(c, {{-46, 3},{-20, -4},{-11, -3},{-36, 7}}, C.copper);
  P(c, {{-38, 3},{-21, -3},{-15, -3},{-34, 5}}, C.flame);
  O(c, -27, 8, 8, 5, C.ink);
  O(c, -27, 7, 6, 4, C.mid);
  O(c, -27, 7, 3, 2, C.dark);
  R(c, -30, 5, 4, 1, C.sun);
  for (int i = 0; i < 3; i++) {
  L(c, -6 + i * 4, 4, -3 + i * 4, 3, C.dark);
  R(c, -5 + i * 4, 4, 1, 1, C.sun);
  }
  line(c, {{-54, 6},{-48, 9},{-40, 10}}, C.mid);
  R(c, -13, 10, 5, 1, C.steel);
  R(c, 7, 3, 4, 1, C.sun);
  for (auto [x, y] : Pts{{-48, 7},{-35, 0},{-10, -3},{19, 4}}) rivet(c, x, y);
  for (double x : Nums{-52, -43, 12}) rivet(c, x, x < 0 ? 10 : 3);
}
inline void gun(Pen &c, int idx) {
  P(c, {{-63, -16},{-62, -25},{-54, -33},{-35, -36},{-24, -33},{-17, -28},{-19, -18},{-39, -13}}, C.ink);
  P(c, {{-60, -24},{-52, -31},{-34, -34},{-26, -30},{-32, -26},{-58, -21}}, C.ivory);
  P(c, {{-57, -19},{-37, -24},{-24, -24},{-21, -21},{-36, -17},{-54, -16}}, C.steel);
  for (int i = 0; i < 4; i++) L(c, -54 + i * 5, -26, -51 + i * 5, -27, C.dark);
  O(c, -20, -28, 9, 8, C.ink);
  O(c, -20, -28, 7, 6, C.steel);
  O(c, -21, -29, 4, 4, C.mid);
  R(c, -23, -31, 3, 2, C.sun);
  P(c, {{-19, -36},{-9, -37},{1, -34},{7, -31},{67, -30},{81, -29},{81, -21},{64, -21},{2, -23},{-11, -20},{-19, -22}}, C.ink);
  for (int i = 0; i < 4; i++) {
  const double ang = (idx / 8. + i / 4.) * eva::PI * 2;
  const int off = jr(std::sin(ang) * 3);
  L(c, -4, -29 + off, 78, -25 + off, std::cos(ang) > 0 ? C.mid : C.dark, 1);
  if (std::cos(ang) > 0.2) L(c, 17, -29 + off, 65, -26 + off, C.sun);
  }
  for (auto [x, y] : Pts{{8, -29},{48, -27},{70, -26}}) {
  R(c, x, y - 4, 5, 9, C.ink);
  R(c, x, y - 4, 4, 2, C.mid);
  R(c, x + 1, y - 1, 2, 3, C.steel);
  R(c, x + 1, y + 3, 3, 1, C.burn);
  }
  for (int i = 0; i < 6; i++) {
  const int off = (i * 3 + idx) % 16;
  R(c, -15 + off, -33, 1, 9, off < 9 ? C.shade : C.steel);
  }
  R(c, -14, -35, 9, 2, C.copper);
  R(c, 78, -28, 3, 5, C.deep);
  R(c, 79, -26, 2, 2, C.mint);
}
inline void rail(Pen &c) {
  P(c, {{-46, 24},{-34, 23},{-29, 29},{1, 28},{6, 21},{18, 21},{17, 29},{36, 29},{40, 33},{31, 35},{-45, 36},{-52, 32}}, C.ink);
  L(c, -44, 26, -35, 31, C.steel, 2);
  L(c, 9, 23, 5, 30, C.shade, 2);
  L(c, -44, 31, 34, 30, C.shade, 2);
  L(c, -43, 33, 35, 32, C.mid);
  for (double x : Nums{-34, 11}) {
  R(c, x, 32, 6, 5, C.dark);
  R(c, x, 32, 5, 2, C.copper);
  R(c, x + 1, 33, 2, 1, C.amber);
  }
}
inline void rocketBody(Pen &c) {
  P(c, {{-27, -3},{-23, -7},{-12, -4},{8, -4},{22, -2},{29, 0},{26, 2},{10, 4},{-14, 4},{-24, 8},{-23, 3},{-28, 2}}, C.ink);
  P(c, {{-23, -2},{-21, -5},{-12, -3},{8, -3},{21, -1},{27, 0},{14, 1},{-24, 2}}, C.ivory);
  P(c, {{-20, 2},{18, 1},{23, 1},{9, 3},{-14, 3},{-21, 6}}, C.steel);
  R(c, 8, -3, 4, 6, C.copper);
  R(c, 8, -3, 3, 1, C.amber);
  R(c, -18, -2, 2, 5, C.steel);
  L(c, -12, -3, 6, -3, C.sun);
  R(c, 22, -1, 3, 1, C.mint);
  R(c, -25, -1, 3, 3, C.aqua);
}
template <class Paint> inline const Stamp &part(const std::string &key, Paint paint) { return cached("ac-" + key, 310, 182, 153, 89, paint); }
inline void missile(Pen &c, double x, double y, double k, double angle, bool fire, double t) {
  c.save();
  c.translate(jr(x), jr(y));
  c.rotate(angle);
  c.scale(k, k);
  if (fire) {
    const double n = 14 + jr((.5 + .5 * std::sin(t * 38)) * 9);
    P(c, {{-24, -2}, {-32, -3}, {-26 - n, 0}, {-34, 3}, {-24, 2}}, C.copper);
    P(c, {{-24, -1}, {-34, -1}, {-36 - n * .35, 0}, {-32, 1}, {-24, 1}}, C.amber);
    R(c, -30, -1, 6, 2, C.white);
  }
  put(c, cached("ac-rocket", 62, 20, 30, 9, rocketBody));
  c.restore();
}
struct Pose {
  double wing = 0, top = 0, rail = 0, spin = 0, slide = 0;
  bool loaded = false;
};
inline double phase(double x, double a, double b) {
  const double q = bound((x - a) / (b - a));
  return q * q * (3 - 2 * q);
}
inline Pose pose(double progress, double spin, double reload, int rounds) {
  const double p = bound(progress), s = bound(reload);
  Pose o{phase(p, .06, .59), phase(p, .35, .75), phase(p, .54, .91), spin, phase(s, .16, .94), false};
  o.loaded = rounds > 0 && o.rail > .01 && s > .16;
  return o;
}
struct Hull {
  ship::CabinCompositor cabin;
  startup::Canvas buffer{344, 190};
  // Con las alas abiertas el casco solo cambia con el reloj: se guardan sus cuadros.
  std::map<int, Raster> bodies;
};
// paintAfilada, primera mitad: casco tripulado del Alondra, alas, morro y pluma.
inline void body(Pen &b, Hull &hull, double g, double t) {
  b.save();
  b.translate(177, 89);
  if (g > .01) {
    b.save();
    b.translate(-23, -5);
    b.scale(.38 + .62 * g, .06 + .94 * g);
    put(b, part("far", [](Pen &c) { wing(c, true); }));
    b.restore();
  }
  {
    ship::flight_art::Pose o;
    o.time = t;
    o.gear = 0;
    o.engine = o.left = o.right = .18 + .09 * g;
    o.altitude = 75;
    o.cabin.time = t;
    o.cabin.hatch = 0;
    o.cabin.pilot = 1;
    o.cabin.lights = true;
    Stamp vessel{ship::flight_art::render(o, hull.cabin), 143, 128 - int(jr(52 + 9 * g))};
    vessel.trim();
    b.save();
    b.scale(1 + .025 * g, 1 - .39 * g);
    b.image(vessel.image, -vessel.ox, -vessel.oy);
    b.restore();
  }
  if (g > .01) {
    b.save();
    b.translate(57, 4);
    b.scale(.18 + .82 * g, .28 + .72 * g);
    put(b, part("beak", beak), -57, -4);
    b.restore();
    b.save();
    b.translate(-4, 5);
    b.scale(.38 + .62 * g, .06 + .94 * g);
    put(b, part("near", [](Pen &c) { wing(c, false); }));
    b.restore();
    put(b, part("root", socket));
    const double n = jr((12 + 7 * std::sin(t * 14)) * g);
    P(b, {{-97, 0}, {-110, -1}, {-128 - n, 3}, {-106, 5}, {-95, 5}}, "#446572");
    P(b, {{-99, 1}, {-109, 1}, {-117 - n, 3}, {-103, 4}}, "#83c5c2");
    R(b, -109, 2, 9, 1, C.white);
    P(b, {{-100, -3}, {-86, -7}, {-63, -4}, {-66, 4}, {-96, 8}, {-104, 6}}, C.ink);
    P(b, {{-99, -1}, {-85, -5}, {-67, -3}, {-71, 0}, {-100, 4}}, C.mid);
    for (int j = 0; j < 4; j++) L(b, -95 + j * 4, -1, -94 + j * 4, 3, C.dark);
    R(b, -102, 2, 3, 3, C.aqua);
  }
  b.restore();
}
// Segunda mitad: tambor, carril con su buscador y fogonazo.
inline void arms(Pen &b, const Pose &q, double flash) {
  const double d = q.top, v = q.rail;
  b.save();
  b.translate(177, 89);
  if (d > .01) {
    b.save();
    b.translate(-39, -13);
    b.scale(.28 + .72 * d, .09 + .91 * d);
    const int j = ((int(std::floor(q.spin * 8 / (2 * eva::PI))) % 8) + 8) % 8;
    put(b, part("drum" + std::to_string(j), [&](Pen &c) { gun(c, j); }), 39, 13);
    b.restore();
  }
  if (v > .01) {
    b.save();
    b.translate(-12, 22);
    b.scale(.56 + .44 * v, .07 + .93 * v);
    put(b, part("rail", rail), 12, -22);
    if (q.loaded) missile(b, 18 - (1 - q.slide) * 32, 16 + (1 - q.slide) * 9, 1, 0, false, 0);
    b.restore();
  }
  if (flash > 0 && d > .98) {
    const double l = 4 + 12 * bound(flash);
    P(b, {{80, -28}, {87, -28}, {83 + l, -25}, {88, -23}, {80, -24}}, C.aqua);
    P(b, {{80, -26}, {84 + l * .6, -25}, {80, -24}}, C.white);
  }
  b.restore();
}
inline void draw(Pen &c, Hull &hull, double x, double y, double k, const Pose &q, double t, double flash) {
  if (!std::isfinite(x) || !std::isfinite(y) || !std::isfinite(k)) return;
  Pen b(hull.buffer);
  auto fresh = [&] {
    std::fill(hull.buffer.r.data.begin(), hull.buffer.r.data.end(), uint8_t(0));
    body(b, hull, q.wing, t);
  };
  if (q.wing < 1) fresh();
  else {
    const int frame = int(jr(t * 1000));
    auto it = hull.bodies.find(frame);
    if (it == hull.bodies.end()) {
      fresh();
      if (hull.bodies.size() >= 12) hull.bodies.clear();
      hull.bodies.emplace(frame, hull.buffer.r);
    } else
      hull.buffer.r = it->second;
  }
  arms(b, q, flash);
  c.image(hull.buffer.r, jr(x - 177 * k), jr(y - 89 * k), k);
}
}  // namespace fighter

// ===== Escolta enemiga (interceptor_art.js) =====
namespace escort {
struct Palette {
  const char *ink = "#1a1d31", *deep = "#2a293f", *edge = "#4b4358", *shade = "#646075", *slate = "#7d7a8a", *shell = "#a6afa7", *silver = "#c4c9b8", *pearl = "#e5dfc9", *red = "#bf5e63", *rose = "#f38e85", *hot = "#ffce97", *white = "#fff2ce", *jade = "#739e97";
};
inline constexpr Palette E{};
inline constexpr double SCALE = .186;
inline void shell(Pen &c, Pts points, const Tones &tone) {
  const auto p = points.begin();
  const double cx = jr((p[0][0] + p[1][0] + p[2][0] + p[3][0] + p[4][0]) / 5), cy = jr((p[0][1] + p[1][1] + p[2][1] + p[3][1] + p[4][1]) / 5);
  P(c, points, E.ink);
  std::array<Pt, 5> in{};
  for (int i = 0; i < 5; ++i) in[i] = {double(jr(cx + (p[i][0] - cx) * .925)), double(jr(cy + (p[i][1] - cy) * .9))};
  fan(c, in, tone[1]);
  P(c, {in[0], in[1], in[2], {cx + 1, cy}, in[4]}, tone[0]);
  P(c, {in[2], in[3], in[4], {cx + 1, cy}}, tone[2]);
  line(c, {in[0], in[1], in[2]}, tone[3]);
  L(c, in[0][0] + 1, in[0][1] + 1, cx, cy, tone[2]);
  for (int j = 0; j < 5; ++j) {
    const double st = .3 + j * .11, xx = jr(in[1][0] * (1 - st) + in[2][0] * st), yy = jr(in[1][1] * (1 - st) + in[2][1] * st);
    L(c, xx, yy + 2, xx - 2, yy + 5, j % 3 ? tone[1] : tone[2]);
  }
}
inline void plate(Pen &c) {
  const Tones a{E.shell, E.slate, E.shade, E.pearl}, b{E.slate, E.shade, E.edge, E.silver}, v{E.shade, E.edge, E.deep, E.slate};
  shell(c, {{2, -6},{23, -32},{70, -47},{46, -20},{16, 1}}, v);
  shell(c, {{3, 5},{28, 24},{64, 44},{43, 42},{9, 26}}, v);
  shell(c, {{-32, -2},{-14, -19},{33, -30},{18, -11},{-6, 1}}, b);
  shell(c, {{-36, 4},{-9, 5},{35, 27},{20, 28},{-18, 16}}, b);
  P(c, {{-77, 1},{-54, -7},{-27, -8},{-11, -11},{12, -9},{32, -2},{48, 4},{31, 12},{3, 15},{-29, 12},{-49, 9}}, E.ink);
  P(c, {{-73, 1},{-52, -5},{-27, -6},{-9, -9},{14, -6},{29, -1},{46, 4},{21, 8},{-23, 7},{-51, 5}}, E.edge);
  P(c, {{-65, 2},{-44, 0},{-24, -4},{12, -4},{25, 1},{8, 8},{-31, 8}}, E.deep);
  shell(c, {{-59, -4},{-30, -23},{15, -39},{-4, -22},{-29, -10}}, a);
  shell(c, {{-23, -14},{-2, -34},{51, -49},{31, -28},{7, -16}}, b);
  shell(c, {{5, -20},{30, -38},{83, -50},{51, -30},{28, -20}}, a);
  shell(c, {{-53, 7},{-30, 6},{-9, 16},{17, 36},{-18, 23}}, a);
  shell(c, {{-17, 14},{5, 8},{35, 23},{55, 41},{16, 29}}, b);
  shell(c, {{8, 12},{32, 4},{58, 16},{79, 34},{39, 25}}, a);
  shell(c, {{17, -4},{39, -17},{71, -19},{47, -5},{28, 2}}, v);
  shell(c, {{26, 4},{46, -4},{82, 0},{62, 7},{40, 9}}, b);
  line(c, {{-62, 0},{-46, -5},{-34, -6}}, E.rose);
  line(c, {{-48, 8},{-31, 10},{-22, 12}}, E.red);
  line(c, {{1, -25},{16, -32},{32, -35}}, E.jade);
  line(c, {{24, -27},{49, -36},{66, -39}}, E.rose);
  line(c, {{15, 19},{29, 21},{42, 29}}, E.jade);
  for (int j = 0; j < 3; j++) {
  L(c, 3 + j * 5, -28 - j, 5 + j * 5, -31 - j, E.silver);
  R(c, 32 + j * 4, 14 + j, 2, 1, E.pearl);
  }
  P(c, {{-15, -7},{-4, -14},{7, -12},{14, -6},{25, -2},{29, 2},{18, 7},{0, 8},{-14, 5},{-22, 3}}, E.ink);
  P(c, {{-14, -7},{-3, -11},{5, -10},{12, -5},{21, -2},{14, -1},{-3, -2},{-14, 0}}, E.shade);
  P(c, {{-9, 4},{-1, 1},{17, 1},{24, 3},{15, 6},{1, 7}}, E.edge);
  for (int i = 0; i < 5; i++) {
  const double x = -9 + i * 4, y = -3 + (i % 2);
  line(c, {{x, y + 2},{x + 2, y - 3},{x + 4, y - 4}}, i % 2 ? E.slate : E.shell);
  L(c, x + 1, y + 3, x + 3, y + 1, E.deep);
  R(c, x + 2, y - 3, 1, 1, E.silver);
  }
  for (auto [x, y, n] : Tris{{-22, -17, 9},{3, -27, 10},{44, -34, 14},{46, 22, 11},{-22, 12, 7},{41, -7, 8}}) {
  line(c, {{x, y},{x + 5, y - 1},{x + n, y - 4}}, E.shade);
  line(c, {{x + 1, y - 1},{x + 4, y - 2},{x + n - 2, y - 4}}, E.silver);
  for (int j = 0; j < 3; j++) R(c, x + j * 3, y + 1 - j, 1, 1, E.ink);
  }
  for (auto [x, y, j] : Tris{{-11, -12, 1},{12, -22, 1},{34, -27, 1},{-15, 12, -1},{10, 18, -1},{41, 22, -1}}) {
  O(c, x, y, 3, 2, E.ink);
  L(c, x - 2, y, x + 1, y - j, E.jade);
  R(c, x - 1, y - j, 1, 1, E.silver);
  }
  R(c, 11, 6, 4, 1, E.red);
  R(c, 20, 3, 3, 1, E.jade);
}
inline void iris(Pen &c, double t, double charge, bool hit) {
  const int w = jr(12 + 4 * charge);
  const double blink = (std::sin(t * 2) + 1) * 0.5;
  P(c, {{-53, 1},{-39, -7},{-18, -8},{-8, -3},{-14, 5},{-34, 10},{-47, 6}}, E.ink);
  P(c, {{-49, 1},{-38, -5},{-21, -6},{-14, -3},{-18, 3},{-35, 7},{-44, 4}}, E.shade);
  P(c, {{-46, 1},{-38, -3},{-24, -5},{-18, -2},{-21, 3},{-34, 5},{-43, 4}}, E.deep);
  O(c, -33, 0, w, 3 + (charge > 0.5), hit ? E.white : E.red);
  O(c, -34, 0, w - 4, 2, charge > 0.55 ? E.hot : E.rose);
  R(c, -37, -2, 2, 5, charge > 0.1 || blink > 0.65 ? E.white : E.hot);
  R(c, -36, -3, 1, 1, E.white);
  for (int i = 0; i < 4; i++) R(c, -19 + i * 4, -1 - (i % 2), 2, 1, i < charge * 4 ? E.hot : E.slate);
}
inline const Stamp &stamp() { return cached("carapace", 170, 110, 82, 54, plate); }
struct Look {
  double time = 0, charge = 0, hit = 0;
  long long mark = -1;
};
inline void paint(Pen &c, const Look &o) {
  const double t = o.time, charge = bound(o.charge);
  c.save();
  c.translate(86, 58);
  const double n = jr(5 + 4 * std::sin(t * 9));
  for (auto [x, y] : Pts{{51, -3}, {51, 8}}) {
    P(c, {{x, y - 2}, {x + 13, y - 1}, {x + 22 + n, y}, {x + 13, y + 1}, {x, y + 1}}, "#6c697b");
    L(c, x + 4, y, x + 17 + n, y, E.jade);
  }
  put(c, stamp());
  if (o.mark >= 0) {
    L(c, 32, -30, 45, -34, Tones{E.rose, E.silver, E.jade, E.jade}[size_t(o.mark % 3)], 2);
    R(c, 41, -33, 3, 1, E.pearl);
  }
  iris(c, t, charge, o.hit > 0);
  if (o.hit > 0) {
    line(c, {{-52, -6}, {-29, -22}, {-5, -28}}, E.white, 2);
    line(c, {{13, 23}, {38, 34}, {50, 38}}, E.hot);
  }
  c.restore();
}
inline void draw(Pen &c, double x, double y, double k, const Look &o) {
  startup::Canvas buffer(190, 120);
  Pen b(buffer);
  paint(b, o);
  c.image(buffer.r, jr(x - 86 * k), jr(y - 58 * k), k);
  const double charge = bound(o.charge);
  if (charge > .2) {
    const double spread = 4 + 14 * (1 - charge);
    const int width = std::max(1, int(jr(1.4 * k)));
    for (int dy : {-1, 1}) L(c, x - (62 + spread) * k, y + dy * (spread + 6) * k, x - 59 * k, y + dy * spread * k, charge > .73 ? E.hot : E.rose, width);
  }
}
// Un fragmento conserva la estria y el canto del casco: es un recorte, no un cuadrado.
inline constexpr std::array<std::array<int, 4>, 7> CHIPS{{{-34, -16, 32, 14}, {-3, -25, 36, 17}, {42, -34, 46, 17}, {38, 19, 38, 16}, {-4, 18, 27, 14}, {-51, 3, 27, 11}, {48, 1, 32, 12}}};
inline void fragment(Pen &c, int id, double x, double y, double k, double angle) {
  const int j = id % 7;
  const auto [sx, sy, w, h] = CHIPS[size_t(j)];
  const auto &im = cached("frag" + std::to_string(j), w, h, w >> 1, h >> 1, [&, sx = sx, sy = sy, w = w, h = h](Pen &p) {
    startup::Canvas mask(w, h);
    Pen m(mask);
    m.translate(w >> 1, h >> 1);
    P(m, {{-w / 2., -1}, {-w / 3., -h / 2.}, {w / 2., -h / 2. + 1}, {w / 2. - 2, h / 3.}, {0, h / 2.}, {-w / 3., h / 2. - 1}}, "#ffffff");
    const auto &base = stamp();
    for (int yy = 0; yy < h; ++yy)
      for (int xx = 0; xx < w; ++xx) {
        const int u = base.ox + sx - (w >> 1) + xx, v = base.oy + sy - (h >> 1) + yy;
        if (u < 0 || v < 0 || u >= base.image.w || v >= base.image.h || !mask.r.data[(size_t(yy) * w + xx) * 4 + 3]) continue;
        std::copy_n(base.image.data.data() + (size_t(v) * base.image.w + u) * 4, 4, p.out.r.data.data() + (size_t(yy) * w + xx) * 4);
      }
  });
  c.save();
  c.translate(jr(x), jr(y));
  c.rotate(angle);
  c.scale(k, k);
  put(c, im);
  c.restore();
}
}  // namespace escort

// ===== Efectos (orbital_fx.js) =====
namespace fx {
inline constexpr const char *CU = "#ef9a6e", *CREAM = "#fff2ce", *HOT = "#ffd39e", *MINT = "#b8f0d9", *TEAL = "#6dbbba", *VIOLET = "#b58ba4";
inline constexpr double REACTOR_LIFE = .85;
inline void bolt(Pen &c, const sortie::Bolt &b, double t, const std::vector<Pt> *history) {
  const double a = std::atan2(b.vy, b.vx);
  if (b.k == 'm') {
    if (history && history->size() > 1) {
      for (size_t i = 1; i < history->size(); ++i) L(c, (*history)[i - 1][0], (*history)[i - 1][1], (*history)[i][0], (*history)[i][1], i < history->size() * .4 ? "#4b525a" : "#96786e");
    } else
      for (int j = 0; j < 4; ++j) R(c, b.x - std::cos(a) * (8 + j * 3), b.y - std::sin(a) * (8 + j * 3) + (j % 2), 1, 1, j < 2 ? CU : "#756d69");
    const double r = 28 * fighter::SCALE;
    fighter::missile(c, b.x - r * std::cos(a), b.y - r * std::sin(a), fighter::SCALE, a, true, t);
    return;
  }
  c.save();
  c.translate(jr(b.x), jr(b.y));
  c.rotate(a);
  if (b.k == 'l') {
    P(c, {{-10, 0}, {-5, -1}, {-2, -2}, {3, -1}, {5, 0}, {1, 2}, {-5, 1}}, "#42868b");
    P(c, {{-7, 0}, {-2, -1}, {3, -1}, {4, 0}, {1, 1}, {-3, 1}}, TEAL);
    L(c, -4, 0, 3, 0, CREAM);
    R(c, 2, -1, 2, 1, MINT);
    R(c, -12, 0, 2, 1, "#56918e");
  } else {
    P(c, {{6, 0}, {1, -4}, {-5, -3}, {-2, 0}, {-5, 3}, {1, 3}}, "#8e4b62");
    L(c, 1, -3, 5, 0, "#f7ab84");
    L(c, 5, 0, 1, 2, "#f38979");
    L(c, -3, -2, -1, 0, "#eb8c8a");
    R(c, 1, 0, 2, 1, "#ffdb9e");
    R(c, -6, 0, 2, 1, "#c27980");
  }
  c.restore();
}
inline void littleHit(Pen &c, double x, double y, double u) {
  if (u < 0 || u >= 1) return;
  const double n = 2 + u * 6;
  c.save();
  c.translate(jr(x), jr(y));
  for (int j = 0; j < 5; ++j) {
    const double a = 1.5 + j * 1.21;
    L(c, std::cos(a) * n * .5, std::sin(a) * n * .5, std::cos(a) * n, std::sin(a) * n, u < .4 ? CREAM : CU);
  }
  if (u < .32) R(c, -1, -1, 3, 2, CREAM);
  c.restore();
}
inline constexpr std::array<std::array<double, 3>, 7> TRAJ{{{-22, -15, -.8}, {14, -29, 1.8}, {33, -17, 2.6}, {28, 18, -1.7}, {-3, 25, 2.1}, {-29, 6, -2.2}, {29, 1, 1.3}}};
inline void arc(Pen &c, double rx, double tilt, const char *color, bool broken) {
  for (int i = 0; i < 32; ++i) {
    if (broken && (i + 3) % 7 < 2) continue;
    const double a = i * 2 * eva::PI / 32, b = (i + 1) * 2 * eva::PI / 32, ax = std::cos(a) * rx, ay = std::sin(a) * rx * .36, bx = std::cos(b) * rx, by = std::sin(b) * rx * .36;
    L(c, ax, ay + ax * tilt, bx, by + bx * tilt, color);
  }
}
inline void reactor(Pen &c, double x, double y, double age, double k = 1, int seed = 0) {
  const double u = bound(age / REACTOR_LIFE), body = escort::SCALE * k;
  if (u >= 1 || age < 0) return;
  if (u < .16) escort::draw(c, x, y, body, {age, 1, 1, -1});
  c.save();
  c.translate(jr(x), jr(y));
  auto ray = [&](double x1, double y1, double x2, double y2, const char *ink) { L(c, x1 * k, y1 * k, x2 * k, y2 * k, ink, std::max(1, int(jr(k * .38)))); };
  const double core = std::max(0., 1 - u / .59), ring = bound((u - .105) / .78), skew = -.21, bs = body / k;
  if (u > .105) {
    const double f = bound((u - .105) / .895), v = f * (1.43 - .55 * f);
    for (int i = 0; i < 7; ++i) {
      const auto [vx, vy, rot] = TRAJ[size_t((i + seed) % 7)];
      const double ox = escort::CHIPS[size_t(i)][0] * bs + vx * v, oy = escort::CHIPS[size_t(i)][1] * bs + vy * v;
      c.s.alpha = std::min(1., (1 - u) * 3.8);
      escort::fragment(c, i, ox * k, oy * k, body * (1 - .23 * f), rot * f);
      if (f < .57 && i % 2 == 0) ray(ox, oy, ox - vx * .07, oy - vy * .07, f < .25 ? HOT : CU);
    }
    c.s.alpha = 1;
  }
  if (u > .09 && u < .9) {
    const double r = 3 + (1 - (1 - ring) * (1 - ring)) * 28;
    arc(c, r * k, skew, ring < .44 ? HOT : ring < .72 ? "#d894a0" : "#846e86", ring > .4);
    if (u < .39) arc(c, (r - 1.2) * k, skew, CREAM, true);
  }
  if (core > 0) {
    const double a = std::min(1., u / .12), r = (3 + 7 * std::sin(std::min(1., u / .54) * eva::PI)) * std::min(1., core * 2) * a;
    for (int pass = 0; pass < 3; ++pass) {
      const double len = r * (pass == 0 ? 1. : pass == 1 ? .69 : .38);
      std::array<Pt, 12> pts{};
      for (int i = 0; i < 12; ++i) {
        const double ang = i * eva::PI / 6 + .13 * pass, factor = i % 2 == 0 ? (i % 4 == 0 ? 1.6 : 1.1) : .55;
        pts[size_t(i)] = {std::cos(ang) * len * factor * k, std::sin(ang) * len * factor * .85 * k};
      }
      fan(c, pts, pass == 0 ? "#bc6e86" : pass == 1 ? CU : HOT);
    }
    O(c, 0, 0, std::max(1., r * k * .34), std::max(1., r * k * .26), CREAM);
    if (u < .19) {
      ray(-r * 1.5, 0, r * 1.5, -1, CREAM);
      ray(-1, -r, 1, r, HOT);
    }
  }
  if (u > .13) {
    const double f = bound((u - .13) / .87);
    for (int i = 0; i < 19; ++i) {
      const double a = i * 2.39996 + seed * .28, d = 3 + (11 + ((i * 13) % 31)) * f, xx = std::cos(a) * d, yy = std::sin(a) * d * .79;
      if (f > .37 + (i % 5) * .13) continue;
      ray(xx, yy, xx - std::cos(a) * (1 + (i % 4 == 0 ? 2 : 0)), yy - std::sin(a), f < .23 ? CREAM : i % 3 == 0 ? VIOLET : CU);
    }
  }
  c.restore();
}
}  // namespace fx
}  // namespace vy::orbital

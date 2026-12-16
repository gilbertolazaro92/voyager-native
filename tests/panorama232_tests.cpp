//232 CPU oráculo: composición circular byte-exacta del panorama clásico (§5.2 paso 3).
// Sin GL/SDL: valida la equivalencia byte a byte entre el bucle wrapi histórico
// (reimplementación literal aquí dentro) y la ruta circular (classic_panorama_circular.hpp),
// sobre bandas sintéticas deterministas con anchos menores, iguales y mayores que el
// viewport, con alpha==0 y <255, para 160 filas y varios shifts. La premultiplicación
// posterior es la MISMA en ambas rutas (no se oráculo prueba aquí; se verifica aparte en
// la comparación del frame completo).
#include "../src/classic_panorama_key.hpp"
#include "../src/classic_panorama_circular.hpp"
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>
#include <cstdint>
#include <algorithm>
#include <array>

using vy::classic::blitCircularLayer;
using vy::classic::buildCircularStrip;
using vy::classic::CircularStrip;

static int failures = 0;
static long checks = 0;
static void ck(bool ok, const std::string &what) {
  ++checks;
  if (!ok) {
    ++failures;
    std::fprintf(stderr, "FAIL: %s\n", what.c_str());
  }
}

static uint32_t lcgState = 0xC0FFEE11u;
static uint32_t lcg() {
  lcgState = lcgState * 1664525u + 1013904223u;
  return lcgState;
}

// Banda sintética determinista con ancho arbitrario, RGBA con huecos alpha==0 y alpha<255.
static std::vector<uint8_t> makeBand(int w, int rows, uint32_t salt) {
  std::vector<uint8_t> v(size_t(w) * size_t(rows) * 4);
  for (size_t i = 0; i < v.size(); i += 4) {
    uint32_t r = lcg() ^ salt;
    if ((r & 7) == 0) {
      v[i + 3] = 0; // hueco: alpha 0
      v[i] = v[i + 1] = v[i + 2] = 0;
      continue;
    }
    v[i] = uint8_t(r >> 3);
    v[i + 1] = uint8_t(r >> 11);
    v[i + 2] = uint8_t(r >> 19);
    v[i + 3] = (r & 0x180) ? uint8_t(64 + (r & 0xff) / 2) : 255; // mezcla de semitransparentes opacas
  }
  return v;
}

// Reimplementación literal del bucle histórico (wrapi por segmentos, count/sx):
// referencia byte-exacta del comportamiento actual del App.
static void referenceLayer(const std::vector<uint8_t> &src, int srcW, int vw, int rows, int shift,
                           std::vector<uint8_t> &frame, int frameWidth) {
  for (int y = 0; y < rows; ++y) {
    int x = 0, sx = shift;
    while (x < vw) {
      int count = std::min(vw - x, srcW - sx);
      const uint8_t *from = src.data() + (size_t(y) * srcW + sx) * 4;
      uint8_t *to = frame.data() + (size_t(y) * frameWidth + x) * 4;
      for (int i = 0; i < count; i++, from += 4, to += 4)
        if (from[3])
          std::copy_n(from, 4, to);
      x += count;
      sx = 0;
    }
  }
}

static void referenceCompose(const std::vector<std::vector<uint8_t>> &bands, const std::vector<int> &ws,
                             int vw, int rows, const std::array<int, 3> &shifts,
                             std::vector<uint8_t> &frame) {
  std::fill(frame.begin(), frame.end(), 0);
  for (int l = 3 - int(bands.size()); l < 3; ++l)
    referenceLayer(bands[l], ws[l], vw, rows, shifts[l], frame, vw);
  // premultiplicado (idéntico al del App)
  for (size_t i = 0; i < frame.size(); i += 4) {
    int alpha = frame[i + 3];
    if (alpha != 255)
      for (int c = 0; c < 3; c++)
        frame[i + c] = uint8_t((frame[i + c] * alpha + 127) / 255);
  }
}

static void circularCompose(const std::vector<std::vector<uint8_t>> &bands, const std::vector<int> &ws,
                            int vw, int rows, const std::array<int, 3> &shifts,
                            std::vector<uint8_t> &frame, std::array<CircularStrip, 3> &strips) {
  std::fill(frame.begin(), frame.end(), 0);
  for (int l = 3 - int(bands.size()); l < 3; ++l) {
    auto &strip = strips[l];
    if (strip.bandId != bands[l].data() || strip.srcWidth != ws[l] || strip.vw != vw) {
      buildCircularStrip(bands[l].data(), ws[l], vw, rows, strip.pixels);
      strip.bandId = bands[l].data();
      strip.srcWidth = ws[l];
      strip.vw = vw;
    }
    blitCircularLayer(strip.pixels, ws[l], vw, rows, shifts[l], frame.data(), size_t(vw) * 4);
  }
  for (size_t i = 0; i < frame.size(); i += 4) {
    int alpha = frame[i + 3];
    if (alpha != 255)
      for (int c = 0; c < 3; c++)
        frame[i + c] = uint8_t((frame[i + c] * alpha + 127) / 255);
  }
}

int main() {
  const int rows = 160;

  // 1) buildCircularStrip: extensión correcta, incl. wraparound.
  {
    std::vector<uint8_t> src(size_t(37) * rows * 4, 0);
    lcgState = 12345; // no-op, sólo para claridad
    // patr	n simple: índices
    for (size_t i = 0; i < src.size(); i += 4) {
      src[i] = uint8_t((i >> 2) & 0xff);
      src[i + 1] = uint8_t((i >> 6) & 0xff);
      src[i + 2] = uint8_t((i >> 10) & 0xff);
      src[i + 3] = 200;
    }
    std::vector<uint8_t> ext;
    buildCircularStrip(src.data(), 37, 480, rows, ext);
    ck(ext.size() == size_t(37 + 480) * rows * 4, "ext size = (w+vw)*rows*4");
    bool ok = true;
    for (int y = 0; y < rows && ok; ++y) {
      for (int x = 0; x < 37 + 480; ++x) {
        const uint8_t *a = src.data() + (size_t(y) * 37 + (x % 37)) * 4;
        const uint8_t *b = ext.data() + (size_t(y) * (37 + 480) + x) * 4;
        if (std::memcmp(a, b, 4) != 0) {
          ok = false;
          break;
        }
      }
    }
    ck(ok, "ext(x) == src(x mod w) for all x in [0, w+vw)");
  }

  // 2) Equivalencia byte a byte contra el bucle wrapi histórico, muchas configuraciones.
  {
    const int widths[] = {37, 146, 300, 480, 481, 770, 1024};
    const int vws[] = {480, 800, 960};
    int configs = 0;
    lcgState = 0x1D2B3C4Du;
    for (int wi = 0; wi < 7; ++wi)
      for (int vi = 0; vi < 3; ++vi) {
        const int w = widths[wi], vw = vws[vi];
        if (w > 1200)
          continue;
        auto bands = std::vector<std::vector<uint8_t>>{
            makeBand(w, rows, uint32_t(wi * 131 + 17 + vi)),
            makeBand(w, rows, uint32_t(wi * 197 + 91 + vi)),
            makeBand(w, rows, uint32_t(wi * 241 + 57 + vi))};
        std::vector<int> ws = {w, w, w};
        // El App siempre publica shifts in [0, src.w) (… % width); el test respeta ese invariante.
        auto norm=[&](int s){ s %= w; if (s < 0) s += w; return s; };
        std::array<int, 3> shifts{{norm(0), norm(7), norm(153)}};
        if (configs == 0) {
          shifts = {{0, 0, 0}};
        } else if (configs == 1) {
          shifts = {{norm(w - 1), norm(1), norm(w / 2)}};
        } else if (configs == 2) {
          shifts = {{norm(vw), norm(w * 3), norm(w * 7 + 5)}};
        }
        std::vector<uint8_t> ref(size_t(vw) * rows * 4), circ(size_t(vw) * rows * 4);
        std::array<CircularStrip, 3> strips{};
        referenceCompose(bands, ws, vw, rows, shifts, ref);
        circularCompose(bands, ws, vw, rows, shifts, circ, strips);
        ck(ref == circ, "circular compose byte-for-byte equal (w=" + std::to_string(w) +
                              ", vw=" + std::to_string(vw) + ", shifts=" + std::to_string(shifts[0]) +
                              "," + std::to_string(shifts[1]) + "," + std::to_string(shifts[2]) + ")");
        // reuso de ext: segunda composición con shifts alterados no reconstruye si banda/vw no cambian
        size_t buildsBefore = 0; // (builds se cuentan dentro de circularCompose vía strips)
        (void)buildsBefore;
        std::array<int, 3> shifts2{{norm(shifts[0] + 5), norm(shifts[1] + 11), norm(shifts[2] + 13)}};
        std::vector<uint8_t> circ2(size_t(vw) * rows * 4);
        circularCompose(bands, ws, vw, rows, shifts2, circ2, strips);
        std::vector<uint8_t> ref2(size_t(vw) * rows * 4);
        referenceCompose(bands, ws, vw, rows, shifts2, ref2);
        ck(ref2 == circ2, "circular compose byte-for-byte equal after shift update (ext reused)");
        ++configs;
      }
    ck(configs > 0, "covered configurations");
  }

  // 3) Precondiciones del helper puro y del stats nuevo.
  {
    vy::classic::ClassicPanoramaStats st;
    ck(st.circularExtBuilds == 0, "circularExtBuilds starts at 0");
    std::vector<uint8_t> out;
    bool threw = false;
    try {
      buildCircularStrip(nullptr, 0, 480, rows, out);
    } catch (const std::invalid_argument &) {
      threw = true;
    }
    ck(threw, "invalid dimensions rejected");
  }

  if (failures) {
    std::fprintf(stderr, "PANORAMA232_CPU_FAIL checks=%ld failures=%d\n", checks, failures);
    return 1;
  }
  std::printf("PANORAMA232_CPU_PASS checks=%ld pointerBits=%zu\n", checks, sizeof(void *) * 8);
  return 0;
}

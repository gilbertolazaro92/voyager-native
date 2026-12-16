//231 CPU oráculo: atribución pura de la clave del panorama clásico (§5.2 paso 2).
// NO toca GL/SDL: valida las ramas de panoramaKeyMatch y la contabilidad de
// ClassicPanoramaStats (bytes por subida, 160 filas, contadores). La A/B y el resto del
// App se compilan y ejecutan en CI (suit125/eva220 en Mesa/Xvfb).
#include "../src/classic_panorama_key.hpp"
#include <cstdio>
#include <memory>
#include <set>
#include <string>
#include <vector>

using vy::classic::ClassicPanoramaStats;
using vy::classic::PanoramaKeyMatch;
using vy::classic::panoramaKeyMatch;

static int failures = 0;
static long checks = 0;
static void ck(bool ok, const std::string &what) {
  ++checks;
  if (!ok) {
    ++failures;
    std::fprintf(stderr, "FAIL: %s\n", what.c_str());
  }
}

struct FakeFrame {
  int family = -1, width = 0, layers = 0;
  std::array<int, 3> shifts{{-1, -1, -1}};
};

// Simula las decisiones de SceneArt::panoramaFrame() sobre un stream de fotogramas
// mezclando familias, sin procesar píxeles: verifica que la clasificación por llave es
// la del comportamiento de caché del App (mismo family+width+layers => compara shifts).
static int decide(FakeFrame &frame, ClassicPanoramaStats &stats, int family, int width, int layers,
                  const std::array<int, 3> &shifts) {
  switch (panoramaKeyMatch(frame.family, frame.width, frame.layers, frame.shifts, family, width,
                           layers, shifts)) {
    case PanoramaKeyMatch::Same:
      ++stats.noChange;
      return 0;
    case PanoramaKeyMatch::ShiftOnly:
      ++stats.shiftOnlyRebuilds;
      break;
    default:
      ++stats.keyRebuilds;
      break;
  }
  // En un rebuild real se compone y se sube textura; aquí sólo se contabiliza.
  ++stats.composes;
  stats.premulBytes += ClassicPanoramaStats::uploadBytesFor(width);
  stats.uploadBytes += ClassicPanoramaStats::uploadBytesFor(width);
  frame.family = family;
  frame.width = width;
  frame.layers = layers;
  frame.shifts = shifts;
  return 1;
}

int main() {
  // 1) Precondiciones del helper puro.
  ck(ClassicPanoramaStats::kRows == 160, "rows literal 160");
  ck(ClassicPanoramaStats::kBytesPerPixel == 4, "4 bytes per pixel");
  ck(ClassicPanoramaStats::uploadBytesFor(0) == 0, "zero width uploads nothing");
  ck(ClassicPanoramaStats::uploadBytesFor(-1) == 0, "negative width uploads nothing");
  ck(ClassicPanoramaStats::uploadBytesFor(480) == 480ull * 160ull * 4ull,
     "480x160 RGBA = 307200 bytes");
  ck(ClassicPanoramaStats::uploadBytesFor(800) == 800ull * 160ull * 4ull, "800x160");
  ck(ClassicPanoramaStats::uploadBytesFor(960) == 960ull * 160ull * 4ull, "960x160");

  // Cuatro llaves iguales salvo un campo cada vez → exactamente una rama "Different".
  {
    std::array<int, 3> s{{3, -1, -1}};
    ck(panoramaKeyMatch(1, 480, 2, s, 2, 480, 2, s) == PanoramaKeyMatch::Different,
       "family change -> Different");
    ck(panoramaKeyMatch(1, 480, 2, s, 1, 800, 2, s) == PanoramaKeyMatch::Different,
       "width change -> Different");
    ck(panoramaKeyMatch(1, 480, 2, s, 1, 480, 3, s) == PanoramaKeyMatch::Different,
       "layers change -> Different");
    ck(panoramaKeyMatch(1, 480, 2, s, 1, 480, 2, s) == PanoramaKeyMatch::Same,
       "identical key -> Same");
    std::array<int, 3> s2{{4, -1, -1}};
    ck(panoramaKeyMatch(1, 480, 2, s, 1, 480, 2, s2) == PanoramaKeyMatch::ShiftOnly,
       "shift-only change -> ShiftOnly");
    std::array<int, 3> s3{{3, 9, -1}};
    ck(panoramaKeyMatch(1, 480, 2, s, 1, 480, 2, s3) == PanoramaKeyMatch::ShiftOnly,
       "partial shift change -> ShiftOnly");
    std::array<int, 3> s4{{3, -1, -1}}; // layer alta igual, baja igual, tercera -1
    ck(panoramaKeyMatch(1, 480, 1, s4, 1, 480, 1, s4) == PanoramaKeyMatch::Same,
       "unused slot identical -1 -> Same");
  }

  // 2) Barrido de cámara determinista sobre una mezcla simulada: la atribución cuadra.
  {
    ClassicPanoramaStats stats;
    FakeFrame frame;
    std::array<int, 3> shifts{{0, 0, 0}};
    int builds = 0;
    // primer draw ⇒ Different (caché vacía)
    builds += decide(frame, stats, 5, 480, 2, shifts);
    ck(stats.keyRebuilds == 1 && builds == 1, "first frame is a key rebuild");
    // 63 frames con la cámara quieta ⇒ 63 no-change, cero bytes
    for (int i = 0; i < 63; ++i)
      builds += decide(frame, stats, 5, 480, 2, shifts);
    ck(stats.noChange == 63 && builds == 1 && stats.uploadBytes == 307200,
       "static camera uploads exactly once");
    // cámara gris: shifts cambian ~cada 4 frames en 240 pasos => 60 shifts uelitos
    int expectShiftOnly = 0;
    for (int step = 1; step <= 240; ++step) {
      std::array<int, 3> s{{step * 2 % 64, -1, -1}};
      if (s != shifts) {
        ++expectShiftOnly;
        shifts = s;
      }
      builds += decide(frame, stats, 5, 480, 2, shifts);
    }
    ck(stats.shiftOnlyRebuilds == uint64_t(expectShiftOnly), "camera steps attributed to shifts");
    ck(stats.keyRebuilds == 1, "still one key rebuild");
    ck(stats.composes == 1 + uint64_t(expectShiftOnly), "compose count matches rebuilds");
    ck(stats.uploadBytes == uint64_t(1 + expectShiftOnly) * 307200ull, "bytes match rebuilds");
    ck(stats.premulBytes == stats.uploadBytes, "premultiply sweeps the same volume");
    // swap de mezcla: familia del slot cambia a la inversa ⇒ Different otra vez
    builds += decide(frame, stats, 6, 480, 2, shifts);
    ck(stats.keyRebuilds == 2, "biome change is a key rebuild");
    ck(stats.familySlotSwaps == 0, "stats struct does not conflate slots");
  }

  // 3) Determinismo: dos instancias frescas, mismo stream ⇒ mismos contadores.
  {
    ClassicPanoramaStats a, b;
    FakeFrame fa, fb;
    std::array<int, 3> shifts{{0, 0, 0}};
    for (int i = 0; i < 512; ++i) {
      std::array<int, 3> s{{(i * 7) % 64, (i * 5) % 32, -1}};
      decide(fa, a, 3 + (i / 128), 480, 2, s);
      decide(fb, b, 3 + (i / 128), 480, 2, s);
    }
    ck(a.noChange == b.noChange && a.shiftOnlyRebuilds == b.shiftOnlyRebuilds &&
       a.keyRebuilds == b.keyRebuilds && a.composes == b.composes && a.uploadBytes == b.uploadBytes &&
       a.premulBytes == b.premulBytes,
       "identical streams produce identical counters");
  }

  if (failures) {
    std::fprintf(stderr, "PANORAMA231_CPU_FAIL checks=%ld failures=%d\n", checks, failures);
    return 1;
  }
  std::printf("PANORAMA231_CPU_PASS checks=%ld pointerBits=%zu\n", checks, sizeof(void *) * 8);
  return 0;
}

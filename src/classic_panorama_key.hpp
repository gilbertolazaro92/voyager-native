#pragma once
//231 Fase1/EM250 §5.2 paso 1-2 (instrumentación, SIN cambio de ruta):
// atribución pura del coste del panorama clásico (SceneArt::panoramaFrame). La única
// semántica que introduce es "¿la clave de caché es igual / solo cambian los shifts / es
// otra clave?"; NO altera píxeles, shifts, premultiplicación, orden de capas ni GL.
// Sólo contadores: en estado estable cuesta incrementos de enteros.
#include <array>
#include <cstdint>

namespace vy::classic {

enum class PanoramaKeyMatch : int { Same = 0, ShiftOnly = 1, Different = 2 };

struct ClassicPanoramaStats {
  uint64_t noChange = 0;         // clave completa igual; la caché se devuelve intacta
  uint64_t shiftOnlyRebuilds = 0; // familia/ancho/capas iguales, shifts distinto: recomposición por cámara
  uint64_t keyRebuilds = 0;      // familia/ancho/capas distintos (escena o mezcla cambia)
  uint64_t composes = 0;         // veces que se recompones la 160-row CPU raster
  uint64_t uploadBytes = 0;      // bytes pasados a glTexSubImage2D (ancho*160*4 por subida)
  uint64_t premulBytes = 0;      // bytes barridos por la premultiplicación (mismo volumen que el compuesto)
  uint64_t familySlotSwaps = 0;  // intercambios a<->b de los slots al invertir el orden de mezcla
  uint64_t circularExtBuilds = 0; // veces que se reconstruye la extensión cíclica (banda/ANCHO interno cambian)
  double composeSeconds = 0.0;   // CPU real dentro de la rama de recompose (compone + premultiplica)

  static constexpr int kRows = 160;
  static constexpr uint64_t kBytesPerPixel = 4;
  static uint64_t uploadBytesFor(int width) {
    if (width <= 0)
      return 0;
    return uint64_t(width) * uint64_t(kRows) * kBytesPerPixel;
  }
};

inline PanoramaKeyMatch panoramaKeyMatch(int frameFamily, int frameWidth, int frameLayers,
                                         const std::array<int, 3> &frameShifts, int family,
                                         int width, int layers,
                                         const std::array<int, 3> &shifts) {
  if (frameFamily == family && frameWidth == width && frameLayers == layers)
    return frameShifts == shifts ? PanoramaKeyMatch::Same : PanoramaKeyMatch::ShiftOnly;
  return PanoramaKeyMatch::Different;
}

} // namespace vy::classic

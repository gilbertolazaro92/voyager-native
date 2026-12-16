#pragma once
//220 Fase1/§4.1: huella ambiental LOCAL acotada de la región que interseca el
// sprite (agua/lava). Misma aritmética que SceneArt::wetTint; si la huella no
// cambia, los bytes que produce wetTint son idénticos. No recorre el mundo:
// sólo las celdas de la ventana (≤ ~7x7 por flujo en los sprites actuales).
// Sin estado persistente; no retiene punteros; ninguna invalidación depende
// de la mera existencia de wet/hot/marks.
#include "water.hpp"
#include "strata.hpp"  // jr
#include <cstdint>
#include <cmath>
#include <algorithm>
namespace vy {
// left/top: origen jr() del raster en píxeles de mundo (idéntico a wetTint).
// w/h: tamaño del raster. cx/cy: cámara cruda (como en wetTint). dir: dirección
// del espejo del sx (1 = EVA normal; ±1 la herramienta). wet/hot: flujos o
// nullptr. El valor devuelto sólo es comparable por igualdad; 0 está reservado al llamador para "sin ambiental".
inline uint64_t ambientWindow(double left, double top, int w, int h, double cx, double cy,
                              int dir, const water::Flow *wet, const water::Flow *hot) {
  uint64_t hsh = 1469598103934665603ULL;
  auto mix = [&](uint64_t v) {
    hsh ^= v;
    hsh *= 1099511628211ULL;
  };
  const int jrcx = jr(-cx), jrcy = jr(-cy);
  auto colOf = [&](int xp) {
    const double sx = dir == 1 ? left + xp + .5 : left - xp - .5;
    return int(std::floor((sx - jrcx) / 16));
  };
  int colA = colOf(0), colB = colOf(std::max(0, w - 1));
  if (colB < colA)
    std::swap(colA, colB);
  const int rowA = int(std::floor((top + .5 - jrcy) / 16));
  const int rowB = int(std::floor((top + (h - 1) + .5 - jrcy) / 16));
  mix((uint64_t(uint32_t(int(left))) << 32) | uint32_t(int(top)));
  mix((uint64_t(uint32_t(w)) << 32) | uint32_t(h));
  mix((uint64_t(uint32_t(jrcx)) << 32) | uint32_t(jrcy));
  mix(uint64_t(uint32_t(dir)));
  auto flow = [&](const water::Flow *f, uint64_t tag) {
    if (!f || f->w <= 0 || f->h <= 0)
      return;
    mix(tag);
    mix((uint64_t(uint32_t(f->w)) << 32) | uint32_t(f->h));
    const int cols = f->w;
    for (int row = rowA; row <= rowB; ++row) {
      if (row < 0 || row >= f->h)
        continue; // wetTint salta estas filas
      mix(uint64_t(uint32_t(row)));
      mix(uint64_t(uint32_t(jr((row + 1) * 16 - cy)))); // bot, idéntico por fila
      for (int col = colA; col <= colB; ++col) {
        const int k = row * cols + wrapi(col, cols);
        // wetTint aplica frost.locked sólo al flujo húmedo; la lava usa at() cruda.
        const bool locked = tag == 0 && f->frost.locked.count(k);
        mix(uint64_t(uint32_t(locked ? 0xFFFFFFFFu : uint32_t(int(f->at(k))))));
      }
    }
  };
  flow(wet, 0);
  flow(hot, 1);
  return hsh | 1; // 0 reservado: "sin ambiental"
}
} // namespace vy

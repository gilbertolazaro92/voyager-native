#pragma once
//232 Fase1/EM250 §5.2 — composición circular byte-exacta para el panorama clásico.
// Por capa se conserva una **extensión cíclica** de la banda (`ext[i] = src[i mod ancho]`),
// de modo que la composición es una pasada lineal contigua:
//   out(x) = ext(x + shift)  ==  src((x + shift) mod src.w)
// idéntica byte a byte al bucle wrapi histórico, pero sin módulo por segmento ni
// contadores `count`/`sx`: menos trabajo por píxel, resultado exacto.
// Helpers puros (sin GL/SDL): `src` es RGBA plano (vector<uint8_t> del Raster) con stride
// de 4 bytes; `rows` filas; destino con `dstStrideBytes` de stride.
#include <cstdint>
#include <cstring>
#include <stdexcept>
#include <vector>

namespace vy::classic {

struct CircularStrip {
  const void *bandId = nullptr; // identidad de la banda (Texture::cpu.data se repone al evictar)
  int srcWidth = 0;
  int vw = 0;
  std::vector<uint8_t> pixels;  // (srcWidth + vw) * rows * 4 bytes
};

inline void buildCircularStrip(const uint8_t *src, int srcW, int vw, int rows,
                               std::vector<uint8_t> &out) {
  if (srcW <= 0 || vw <= 0 || rows <= 0)
    throw std::invalid_argument("invalid circular strip dimensions");
  const int extInner = srcW + vw;
  const size_t stride = size_t(extInner) * 4;
  out.resize(stride * size_t(rows));
  for (int y = 0; y < rows; ++y) {
    const uint8_t *srow = src + size_t(y) * size_t(srcW) * 4;
    uint8_t *orow = out.data() + size_t(y) * stride;
    for (int base = 0; base < extInner; base += srcW)
      std::memcpy(orow + size_t(base) * 4, srow, size_t(std::min(srcW, extInner - base)) * 4);
  }
}

// out(x) = ext(x + shift) con copia solo cuando alpha != 0 (misma semántica que el bucle
// wrapi original: los píxeles transparentes conservan lo ya producido por capas inferiores).
inline void blitCircularLayer(const std::vector<uint8_t> &ext, int srcW, int vw, int rows,
                              int shift, uint8_t *dst, size_t dstStrideBytes) {
  const size_t extStride = size_t(srcW + vw) * 4;
  for (int y = 0; y < rows; ++y) {
    const uint8_t *from = ext.data() + size_t(y) * extStride + size_t(shift) * 4;
    uint8_t *to = dst + size_t(y) * dstStrideBytes;
    for (int x = 0; x < vw; ++x, from += 4, to += 4)
      if (from[3])
        std::memcpy(to, from, 4);
  }
}

} // namespace vy::classic

#pragma once
//222 §5.4 del informe EM250: glGetError por fotograma detrás de un mecanismo
// con frecuencia controlada. Diagnóstico siempre cada fotograma: VOYAGER_DIAGNOSTICS=1,
// require diagnostics/hardware-report activo. En builds normales: 1 de cada N fotogramas.
// Los checks de creación/subida de recursos y de capturas siguen siendo cada vez (no cambian);
// un error detectado sigue siendo fatal con el mismo mensaje que antes.
#include <cstdint>
#include <cstdlib>
#include <cstring>
namespace vy {
// Cadencia por defecto en builds normales (sin diagnóstico). 64 = ~16x menos llamadas/frame.
constexpr uint64_t GL_FRAME_CHECK_STRIDE = 64;
inline bool glDiagnosticsOn() {
 static const bool v = [](){const char *e = std::getenv("VOYAGER_DIAGNOSTICS"); return e && std::strcmp(e, "1") == 0;}();
 return v;
}
// frame: contador monótono de presentaciones (se incrementa siempre, se comprueba con stride).
inline bool glFrameCheckDue(uint64_t frame, bool diagnostics) {
 if (diagnostics || glDiagnosticsOn())
  return true;
 return frame % GL_FRAME_CHECK_STRIDE == 0;
}
} // namespace vy

#pragma once
// ronda-241 · Observadores de audio aditivos para los call-sites 1.8.1
// (tag v1.8.1) cuyo comportamiento YA existe en el port. Estos tipos no tocan
// simulación, textos ni guardado: son puras máquinas de estado que proyectan
// hechos del owner aceptado a eventos de sonido. Sin asignaciones, sin SDL/GL.
#include <utility>
#include <cmath>
#include <array>
#include <string>
namespace vy::expedition::audio241 {
// [0.07,"struts"] [0.3,"unfold"] [0.64,"pressure"] [1,"habReady"] —
// 1.8.1 soundscape.js (tag v1.8.1): nearSound(s, id, hab.x, hab.y, 1.04, 270)
// Dispara cuando el progreso t del hábitat cruza cada umbral. En la primera
// observación adopta t como base (cargar una partida a medias nunca re-toca).
struct HabitatEdges {
  struct Edge { double at; const char* id; };
  static constexpr std::array<Edge, 4> kEdges{{{0.07, "struts"},
                                               {0.30, "unfold"},
                                               {0.64, "pressure"},
                                               {1.00, "habReady"}}};
  double t = -1;
  // Devuelve bitmask de umbrales cruzados (bit i = kEdges[i]) desde la última muestra.
  unsigned step(double now) {
    if (!std::isfinite(now)) return 0;
    if (t < 0) { t = now; return 0; }
    unsigned crossed = 0;
    for (size_t i = 0; i < kEdges.size(); ++i)
      if (t < kEdges[i].at && now >= kEdges[i].at) crossed |= (1u << i);
    t = now;
    return crossed;
  }
  void reset() { t = -1; }
};
// 1.8.1 sound_events.js RiskChime: lectura estable durante 0.26 s antes de
// sonar. rdSafe→riesgo emite radarRisk; de vuelta a rdSafe (con estable previa)
// emite radarSafe. Cualquier cambio de lectura reinicia el dwell. Adaptable a
// estado entero: 0 = rdSafe, ≥1 = cualquier estado de riesgo (rdRamp/rdBelly/
// rdLeg/rdSlope) — el port no distingue la clase en el canal de audio.
struct RiskDwell {
  enum : int { None = 0, Risk = 1, Calm = 2 }; // qué cue emitió, si toca
  int reading = -1, stable = -1; // -1 = sin lectura válida
  double dwell = 0;
  // valid=false (radar apagado/sin lectura) reinicia por completo (1.8.1: risk.reset()).
  int step(bool valid, int state, double dt) {
    if (!valid) { reading = stable = -1; dwell = 0; return None; }
    int r = state == 0 ? 0 : 1;
    if (r != reading) { reading = r; dwell = 0; }
    dwell += dt;
    if (dwell < 0.26 || r == stable) return None;
    int old = stable; stable = r;
    if (r == 1) return Risk;
    return old == 1 ? Calm : None;
  }
  void reset() { reading = stable = -1; dwell = 0; }
};
// 1.8.1 scene_game.js (lava): entrada a la lava → lavaSplash .88 (pitch .94) y
// lavaBurn .86; mientras se sigue dentro, re-quema cada 0.65 s con pitch alterno
// .93/1.07 y gain .52; al salir se olvida todo.
struct LavaSizzle {
  enum : int { None = 0, Enter = 1, Reburn = 2 };
  bool in = false;
  double clock = 0;
  bool flip = false;
  int step(bool lava, double dt) {
    if (!lava) { in = false; clock = 0; flip = false; return None; }
    if (!in) { in = true; clock = 0.65; flip = false; return Enter; }
    clock -= dt;
    if (clock > 0) return None;
    clock = 0.65;
    flip = !flip;
    return Reburn;
  }
  void reset() { in = false; clock = 0; flip = false; }
};
// 1.8.1 scene_game.js (agua): transición del indicador inWater → splash.
// El 1.8.1 escala gain/pitch con la velocidad vertical (|vy|), dato que el
// port NO expone en TickResult; aquí Enter=gain .42 pitch 1.06 fijo (suelo del
// clamp 1.8.1) y Exit=gain .26 pitch 1.22. El splash de brazadas (swim) no
// existe en el port y no se cablea.
struct WaterEdge {
  enum : int { None = 0, Enter = 1, Exit = 2 };
  bool in = false;
  int step(bool water) {
    if (water == in) return None;
    in = water;
    return water ? Enter : Exit;
  }
  void reset() { in = false; }
};
// 1.8.4 scene_game.js (landfall): la primera observación de touchdown/landed
// en un vuelo dispara chartStamp .36 una sola vez; salir de esas fases (vuelo/
// ignición/...) rearma. Sin tocar guardado: es pura proyección de la fase de
// nave ya existente (la «carta nueva» web no tiene estado porteño que leer).
struct LandfallStamp {
  bool done = false;
  bool step(const std::string& phase) {
    if (phase == "touchdown" || phase == "landed") {
      if (done) return false;
      done = true;
      return true;
    }
    done = false;
    return false;
  }
  void reset() { done = false; }
};
} // namespace vy::expedition::audio241

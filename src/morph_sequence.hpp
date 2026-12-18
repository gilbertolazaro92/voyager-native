#pragma once
// encounter_score.js + flight_rig.js + flight_scene.js 1.8.1 (tag v1.8.1):
// la secuencia Alondra <-> Alcaudón es CINEMÁTICA de la salida de sorteo, no un
// sistema jugable. Este módulo porta la MÁQUINA DE ESTADOS y el cue sheet verbatim;
// no se cablea a ningún sitio: el sorteo (M-02) es una ronda posterior. Añadir un
// disparador artificial aquí (p. ej. instalación del módulo) sería gameplay inventado.
#include <array>
#include <cmath>
namespace vy::alcaudon {
inline constexpr double RIG_TIME = 3.6;             // RIG_TIME verbatim (flight_rig.js)
inline constexpr double SKIP_AFTER = 0.25;          // flight_scene.js: skip sólo tras 0.25 s
struct Beat { double at; const char* id; double level; double pan; };
// [0.25,"morphWings",0.82,0.14] [0.50,"morphDrum",0.72,-0.10] [0.75,"morphRail",0.84,0.08]
// [0.885,"morphLock",0.88,0] verbatim de encounter_score.js (1.8.1).
inline constexpr std::array<Beat,4> MORPH_BEATS{{{0.25,"morphWings",0.82,0.14},
                                                 {0.50,"morphDrum",0.72,-0.10},
                                                 {0.75,"morphRail",0.84,0.08},
                                                 {0.885,"morphLock",0.88,0.0}}};
inline constexpr Beat SEAL_BEAT{0.0,"morphSeal",0.85,0.0};  // al confirmar el brief (changePhase->morph)
inline constexpr Beat FOLD_BEAT{0.0,"morphFold",0.76,0.0};  // al plegar de vuelta (retirarse/finish)
inline constexpr double SKIP_LEVEL = 0.72;                  // skip: play("morphLock",0.72)
// Progreso visual: progress = clamp(age/RIG_TIME,0,1); spin = progress*4π (flight_rig.js).
inline double progress(double age) { return std::min(1., std::max(0., age / RIG_TIME)); }
inline double spin(double age) { return progress(age) * 4. * 3.141592653589793; }
inline bool skipAllowed(bool rigSeen, double age) { return rigSeen && age > SKIP_AFTER; }
// Emite los beats cruzados entre (prev,next]. Sin temporizadores: el borde lo da el dt real.
template <class Bus>
inline void morphBeat(Bus& bus, double prev, double next, double duration = RIG_TIME) {
  for (const auto& b : MORPH_BEATS) {
    const double at = b.at * duration;
    if (prev < at && next >= at) bus.play(b.id, b.level, b.pan);
  }
}
template <class Bus>
inline void morphSkip(Bus& bus) { bus.play("morphLock", SKIP_LEVEL, 0.0); }
} // namespace vy::alcaudon

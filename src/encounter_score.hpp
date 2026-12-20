#pragma once
#include "sortie_model.hpp"
#include <array>
#include <cmath>
#include <string>
// Port verbatim de encounter_score.js 1.6.7 (tablero de cues del encuentro).
// Dos hojas puras, SIN RNG, SIN timers, SIN dependencias de escena/audio:
// reciben el estado YA AVANZADO por flyTick/advance y emiten los bordes
// exactos del original. Quien llama decide si/cómo sonarlos (la costura del
// port es Result::sortieCues → JourneyAudio); aquí NO se reproduce nada.
//   sortieSounds(bus,f,a,l,m,h,sh,down,dt) → acRay/acSeeker/acIncoming/
//                                           reactorBurst/acImpact
//   boardingBeat(bus,prev,next,duration)   → boardClamp/boardTransfer/manifestSeal
namespace vy::sortie {

// Cue de salida con id literal (estable; sin heap). Mismo contrato que Cue de
// la soundscape (id,gain,pan,pitch) pero sin pitch — encounter_score no lo
// usa.
struct OutCue { const char* id; double gain; double pan; };
struct CueList {
  std::array<OutCue, 24> items{};
  size_t size = 0;
  void play(const char* id, double gain = 1.0, double pan = 0.0) {
    if (size < items.size()) items[size++] = {id, gain, pan};
  }
  const OutCue* find(const char* id) const {
    for (size_t i = 0; i < size; ++i)
      if (std::string(items[i].id) == id) return &items[i];
    return nullptr;
  }
};

// Captura pre-tick del asalto (los deltas pre>post son los disparadores).
// ronda-256: + phase (aditivo como los flags fly/boarding; jamás serializado):
// el controlador la usa para detectar la arista alert→morph y planear la
// suite morph (morphSeal al confirmar la transformación; morphBeat durante
// el reloj morph). El cue sheet verbatim vive en el módulo morph (rondas 245/256).
struct Capture {
  int laser = 0, missiles = 0, down = 0;
  double hull = 0, shield = 0, age = 0;
  std::string phase;
  bool fly = false, boarding = false;
};
inline Capture sortieCapture(const Sortie& f) {
  Capture c;
  c.laser = f.stock ? f.stock->laser : 0;
  c.missiles = f.stock ? f.stock->missiles : 0;
  c.hull = f.stock ? f.stock->hull : 0;
  c.shield = f.stock ? f.stock->shield : 0;
  c.down = f.down; c.age = f.age;
  c.phase = f.phase;
  c.fly = (f.phase == "fly"); c.boarding = (f.phase == "boarding");
  return c;
}

// sortieSounds verbatim (encounter_score.js). `a` es f.stock YA tickado por
// flyTick; (l,m,h,sh,down) son los pre-tick; dt el paso del tick.
inline void sortieSounds(CueList& out, const Sortie& f, const Capture& pre, double dt) {
  if (!f.stock || !std::isfinite(dt)) return;
  const Record& a = *f.stock;
  if (pre.laser > a.laser) out.play("acRay", 0.51, -0.32);          // l > a.laser
  if (pre.missiles > a.missiles) out.play("acSeeker", 0.65, -0.24);  // m > a.missiles
  for (const auto& b : f.bolts)
    if (b.k == 'e' && b.age == dt) out.play("acIncoming", 0.39, 0.48); // b.age === dt (nace este tick)
  const int kills = f.down - pre.down;
  if (kills > 0) {
    const size_t from = f.sparks.size() > static_cast<size_t>(kills)
                          ? f.sparks.size() - static_cast<size_t>(kills) : 0;
    for (size_t i = from; i < f.sparks.size(); ++i) {                // slice(-kills)
      double pan = (f.sparks[i].x - 200.0) / 190.0;
      pan = std::max(-0.8, std::min(0.8, pan));                      // clamp verbatim
      out.play("reactorBurst", 0.72, pan);
    }
  }
  if (a.hull < pre.hull || a.shield < pre.shield)
    out.play("acImpact", a.hull < pre.hull ? 0.82 : 0.6, -0.21);     // daño al casco manda
}

// boardingBeat verbatim (encounter_score.js). prev<next son las edades antes/
// después de avanzar la ventana; duration = boardTime(reduceMotion).
inline void boardingBeat(CueList& out, double prev, double next, double duration) {
  struct Hit { double frac, gain, pan; const char* id; };
  constexpr Hit shortHits[] = {{1.0, 0.46, 0.0, "manifestSeal"}};
  constexpr Hit fullHits[] = {{0.38, 0.69, -0.11, "boardClamp"},
                              {0.61, 0.55, 0.18, "boardTransfer"},
                              {1.0, 0.52, 0.0, "manifestSeal"}};
  const bool shortd = duration < 1.0;
  const Hit* hits = shortd ? shortHits : fullHits;
  const size_t n = shortd ? 1 : 3;
  for (size_t i = 0; i < n; ++i) {
    const double at = hits[i].frac * duration;
    if (prev < at && next >= at) out.play(hits[i].id, hits[i].gain, hits[i].pan);
  }
}

} // namespace vy::sortie

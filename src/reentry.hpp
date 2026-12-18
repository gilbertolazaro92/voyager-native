#pragma once
#include <string>
#include <cmath>
#include <algorithm>
// 1.8.1 src/game/reentry.js — Reentry: al caer desde el espacio la nave se envuelve en llamas.
// Modelo PURO de estado (sin dibujo en esta ronda): reproduce fielmente update() de 1.8.1 —
// desdeEspacio se fija en "espacio" y se pierde al tocar tierra; cae exige vy>VEL_MIN,
// altitud<TOP y altitud>BOTTOM; nivel hace aproximación exponencial (tasa 5); por debajo de
// 0.02 se apaga. La campana rumble() reproduce la cadencia .22 s del trueno (tone 52–78 Hz
// sawtooth, vol .05·nivel, 'world'/'ship', cue reentryRumble). Audio de ronda-243.
namespace vy::reentry {
constexpr double VEL_MIN = 95, TOP = 1100, BOTTOM = 30;
inline double objetivo(double vy) {
  return std::min(1., (vy - VEL_MIN) / 190);
}
struct Model {
  bool desdeEspacio = false;
  double nivel = 0, ruido = 0, t = 0;
  void reset() { desdeEspacio = false; nivel = 0; ruido = 0; t = 0; }
  // espejo fiel de Reentry::update(dt); "landed" es la fase landed del vuelo (1.8.1 state landed).
  void update(bool inOrbit, bool landed, double vy, double altitude, double dt) {
    if (!std::isfinite(dt) || dt < 0)
      dt = 0;
    if (!std::isfinite(vy) || !std::isfinite(altitude))
      return;
    t += dt;
    if (inOrbit)
      desdeEspacio = true;
    if (landed)
      desdeEspacio = false;
    const bool cae = desdeEspacio && !landed && vy > VEL_MIN && altitude < TOP && altitude > BOTTOM;
    const double obj = cae ? objetivo(vy) : 0;
    nivel += (obj - nivel) * (1 - std::exp(-5 * dt));
    if (nivel < 0.02)
      nivel = obj > 0 ? nivel : 0;
  }
  // 1.8.1: con nivel>0.25 el trueno cae cada >0.22 s (Math.random 52–78 Hz, vol .05·nivel).
  bool rumble(double dt) {
    if (nivel <= .25) { ruido = 0; return false; }
    if (!std::isfinite(dt) || dt <= 0)
      dt = 1. / 120;
    ruido += dt;
    if (ruido > .22) { ruido = 0; return true; }
    return false;
  }
};
} // namespace vy::reentry

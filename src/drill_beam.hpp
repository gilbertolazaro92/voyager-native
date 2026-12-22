#pragma once
#include "strata.hpp"
#include <algorithm>
#include <cmath>
namespace vy {
//274 Ítem 2: haz de la herramienta (drawRayo, tool.js 1.8.4) sin GL. Emite
//rects vía callback (coordenadas dobles aún sin redondear; el consumidor
//aplica jr como hacía fillRect) para poder contrastarlo en CPU.
//SceneArt::drawDrillBeam (visual_renderer.hpp) lo adapta al Painter clásico.
//fuerte: paleta viva con temblor y pulso de contacto; apagada: paleta gris
//sin temblor. fisura: golpe sobre piedra (la fractura quarry cuenta el
//impacto; el haz no dibuja disco de contacto encima).
struct BeamColor {
  float r = 0, g = 0, b = 0, a = 0;
};
template <class Emit>
void drillBeam(double x0, double y0, double x1, double y1, double time, bool fuerte,
               double progreso, bool fisura, Emit emit) {
  const double dx = x1 - x0, dy = y1 - y0;
  const int pasos = std::max(1, jr(std::hypot(dx, dy) * 2));
  const double temblor = fuerte ? std::sin(time * 47) * .6 : 0.;
  const BeamColor nucleo = fuerte ? BeamColor{1, 1, 1, 1}
                                  : BeamColor{138 / 255.f, 147 / 255.f, 168 / 255.f, 1};
  const BeamColor luz = fuerte ? BeamColor{126 / 255.f, 231 / 255.f, 239 / 255.f, .75f}
                               : BeamColor{92 / 255.f, 100 / 255.f, 128 / 255.f, .75f};
  const BeamColor halo = fuerte ? BeamColor{19 / 255.f, 232 / 255.f, 232 / 255.f, .35f}
                                : BeamColor{58 / 255.f, 65 / 255.f, 89 / 255.f, .35f};
  const struct {
    BeamColor c;
    int w;
  } capas[3] = {{halo, 5}, {luz, 3}, {nucleo, 1}};
  for (int j = 0; j < 3; ++j)
    for (int i = 0; i <= pasos; ++i) {
      const double t = double(i) / pasos;
      emit(x0 + dx * t + (j == 2 ? temblor : 0.) - capas[j].w / 2.,
           y0 + dy * t - capas[j].w / 2., capas[j].w, capas[j].w, capas[j].c);
    }
  if (fisura)
    return;
  // Contacto sobre la vegetación: disco que crece con el progreso.
  const int r = jr(2 + 3 * progreso + (fuerte ? std::sin(time * 33) * .6 : 0.));
  const BeamColor col = fuerte ? BeamColor{1, 1, 1, .9f}
                               : BeamColor{138 / 255.f, 147 / 255.f, 168 / 255.f, .4f};
  for (int dyy = -r; dyy <= r; ++dyy) {
    const int hw = jr(std::sqrt(std::max(0, r * r - dyy * dyy)));
    if (hw < 1)
      continue;
    emit(x1 - hw, y1 + dyy, hw * 2, 1, col);
  }
}
} // namespace vy

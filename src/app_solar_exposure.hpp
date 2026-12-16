#pragma once
#include "catalog_origin.hpp"
#include "journey_solar_light.hpp"
#include <optional>
namespace vy::app {
// App clásico - P02 §8 solar56App: procedencia celeste REAL cuando el guardado
// la trae (catalogue origin, nunca la semilla del terreno); fallback NEUTRAL
// histórico (ningún grado extra) cuando no existe. Misma política de bajo sol
// que Journey (JourneySolarLight::exposure: Screen cuando supera el umbral,
// Multiply cuando no llega); las reglas de cuevas, lampara, interiores y
// fases de nave NO cambian - esta capa sólo añade un grado global.
struct SolarExposure {
  // 0 = sin grado; 1 = Screen (sol muy cercano/brillante); 2 = Multiply (sol lejano/debil).
  int mode=0;double r=0,g=0,b=0,alpha=0;
};
// Convención de coordenadas/fórmula: port directo de Journey solar(); el espacio
// siempre es 0 (el App no tiene espacio); la hora es la del App (cycle()).
inline std::optional<SolarExposure> appSolarExposure(const std::optional<catalog::Origin>&origin,
                                                     expedition::JourneySolarLight&light,
                                                     double hour){
  if(!origin)return std::nullopt;
  const double factor=light.resolve(origin->systemSeed,origin->body,origin->stellar);
  auto e=expedition::JourneySolarLight::exposure(factor,hour,0.);
  if(e.mode==expedition::JourneySolarLight::Exposure::Mode::None)return std::nullopt;
  SolarExposure out;
  out.mode=e.mode==expedition::JourneySolarLight::Exposure::Mode::Screen?1:2;
  out.r=e.color.r/255.;out.g=e.color.g/255.;out.b=e.color.b/255.;out.alpha=e.alpha;
  return out;
}
} // namespace vy::app

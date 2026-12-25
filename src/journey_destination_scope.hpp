#pragma once
#include "star_system.hpp"
namespace vy::expedition {
//126/280/285 Scope read model. Los planetas fortaleza son destino (ticket con
//asedio, 280) y la estación F0 es jugable desde la 285 (aterrizaje tras guns o
//abordaje contextual en órbita limpia); el botón del panel sólo informa.
struct JourneyDestinationScope {
 static bool fortress(const catalog::Celestial&b){return b.kind=="planeta"&&b.fortress.value_or(false);}
 static bool fortress(const catalog::Station&s){return s.fortress;}
 static const char*message(){return "Estacion fortaleza F0: se aborda tras el asedio orbital (aterrizaje tras guns o accion contextual en orbita limpia). Viaje no iniciado desde aqui; sin consumo de recursos.";}
 // Original1.7.37 orbital_climate::classifyBody: hasAtmosphere = !moon.
 // Informational survey, NOT a new atmosphere simulation or terrain recipe.
 static bool hasAtmosphere(const catalog::Celestial&b){return b.kind!="luna";}
 static std::string survey(const catalog::Celestial&b){return b.id+" / "+b.kind+" / "+b.type+" / "+b.zone+" / "+std::to_string(b.temperature)+" C / "+(hasAtmosphere(b)?"Con atmosfera":"Sin atmosfera");}
};
} // namespace vy::expedition

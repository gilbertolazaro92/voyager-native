#pragma once
#include "star_system.hpp"
namespace vy::expedition {
//126 Scope-only read model. Do NOT change catalogue seeds, body ids, origin recipes,
// risk assignment, resources or travel permissions to defer broken fortress systems.
struct JourneyDestinationScope {
 static bool fortress(const catalog::Celestial&b){return b.kind=="planeta"&&b.fortress.value_or(false);}
 static bool fortress(const catalog::Station&s){return s.fortress;}
 static const char*message(){return "No porteado / En construccion: fortalezas, oleadas y estacion fortaleza aplazadas. Viaje no iniciado; sin consumo de recursos.";}
 // Original1.7.37 orbital_climate::classifyBody: hasAtmosphere = !moon.
 // Informational survey, NOT a new atmosphere simulation or terrain recipe.
 static bool hasAtmosphere(const catalog::Celestial&b){return b.kind!="luna";}
 static std::string survey(const catalog::Celestial&b){return b.id+" / "+b.kind+" / "+b.type+" / "+b.zone+" / "+std::to_string(b.temperature)+" C / "+(hasAtmosphere(b)?"Con atmosfera":"Sin atmosfera");}
};
} // namespace vy::expedition

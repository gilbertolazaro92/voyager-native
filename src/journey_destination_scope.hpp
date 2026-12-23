#pragma once
#include "star_system.hpp"
#include "meadow_watch.hpp"
namespace vy::expedition {
//126 Scope-only read model. Do NOT change catalogue seeds, body ids, origin recipes,
// risk assignment, resources or travel permissions to defer broken fortress systems.
struct JourneyDestinationScope {
 static bool fortress(const catalog::Celestial&b){return b.kind=="planeta"&&b.fortress.value_or(false);}
 static bool fortress(const catalog::Station&s){return s.fortress;}
 //277 Paridad 1.8.4: el unico cierre orbital del original es blockadePlan, y ese
 // plan existe SOLO para fortalezas (blockade.js canLand). `danger` nunca cierra
 // un viaje: decide que patrullas esperan en el suelo (patrol.js createRoster).
 // Las fortalezas siguen aplazadas por orden del usuario.
 static bool reachable(const catalog::Celestial&b){return !b.fortress.value_or(false);}
 //277 Lectura de hostiles de la ficha original (atlas_chart.js dossier): frases de
 // texts.js risk0/1/2 y riskMeadow; riskMaybeMeadow dice "posible en claro" porque
 // la fuente de esta interfaz no tiene el signo de apertura. `units` son las
 // patrullas ya registradas de un cuerpo visitado; sin visita, solo la senal.
 struct Risk {int level=0;std::string text;};
 static Risk risk(const catalog::Celestial&b,const std::optional<std::vector<std::string>>&units={}){
  auto meadow=watch::Survey(b).reading(units);
  if(meadow==watch::Reading::Yes)return {2,"Hostiles: alto / Cuevas y claro"};
  if(meadow==watch::Reading::Possible)return {b.danger,"Hostiles: cuevas / posible en claro"};
  int level=std::clamp(b.danger,0,2);
  return {level,level==2?"Hostiles: alto / Cuevas y superficie":level?"Hostiles: bajo / Solo cuevas":"Hostiles / Ninguno"};
 }
 static const char*message(){return "No porteado / En construccion: fortalezas, oleadas y estacion fortaleza aplazadas. Viaje no iniciado; sin consumo de recursos.";}
 // Original1.7.37 orbital_climate::classifyBody: hasAtmosphere = !moon.
 // Informational survey, NOT a new atmosphere simulation or terrain recipe.
 static bool hasAtmosphere(const catalog::Celestial&b){return b.kind!="luna";}
 static std::string survey(const catalog::Celestial&b){return b.id+" / "+b.kind+" / "+b.type+" / "+b.zone+" / "+std::to_string(b.temperature)+" C / "+(hasAtmosphere(b)?"Con atmosfera":"Sin atmosfera");}
};
} // namespace vy::expedition

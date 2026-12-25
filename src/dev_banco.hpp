#pragma once
//254 Dev banco — port de 1.8.2 src/game/banco.js (tag v1.8.2) al menú de
//expediciones nativo. Sólo maestreo/desarrollo: nunca aparece si no se busca
//(cinco pulsaciones sobre la Alondra en la portada, en menos de tres segundos,
//como la 1.6.6→1.8.2 original). Lo marcado se guarda en voyager.banco.v1,
//aparte de cualquier partida, y sólo cuenta para la expedición que se empiece
//o se cargue DESPUÉS: jamás toca una partida en marcha. Las marcas se
//CONSUMEN al entrar («la marca se apaga sola cuando la expedición ya lo tiene
//aplicado» — comentario del autor en banco.js; el 1.8.2 no llega a apagarlas
//de verdad): valen exactamente para la próxima expedición.
//
// Alcance portado (espejo fiel): los trece interruptores de 1.8.2, el archivo
//persistente y su forma, el aviso de entrada y la semilla transitoria que
//aterriza en el primer taller real (la primera estación local). El muelle F0
//en sí mismo llega con el subsistema de la fortaleza (ronda siguiente).
#include "state.hpp"
#include "journey.hpp"
#include <iostream>
#include <optional>
#include <vector>
#include <sstream>
#include <fstream>
#include <iterator>
#include <exception>
#include <array>
#include <string>

namespace vy::dev {

// Orden verbatim de la 1.8.2 (banco.js SWITCHES): ramas EVA en el orden de
//eva_upgrades.js (health..charger, mine), filtros en el de env_gear.js
//(cold, heat, rad) y, por último, ac / ammo / credits.
inline constexpr size_t COUNT = 13;
inline constexpr size_t EVA_COUNT = 7;
inline const char *const SWITCH_ID[COUNT] = {
    "eva:health", "eva:shield", "eva:walk", "eva:flight", "eva:tank",
    "eva:charger", "eva:mine",
    "env:cold", "env:heat", "env:rad",
    "ac", "ammo", "credits",
};
inline constexpr size_t SWITCH_GROUP[COUNT] = {0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 2, 2, 2};

struct Bench {
  std::array<bool, COUNT> flags{};
  //285 «Nueva F0» (startFortressTest de main.js): marca aparte en el mismo archivo;
  //el host la consume al entrar y la expedición aterriza dentro de la fortaleza.
  bool fortressTest = false;
  bool any() const {
    if (fortressTest) return true;
    for (bool v : flags) if (v) return true;
    return false;
  }
  // 1.8.2 fortressTestFlags(): todo encendido («Nueva F0»).
  static Bench all() {
    Bench b;
    b.flags.fill(true);
    return b;
  }
  static Bench none() { return Bench{}; }
  void clearAll() { flags.fill(false); }
};

// El archivo vive junto a settings.txt (misma carpeta que la configuración),
// con el mismo nombre que la web (`voyager.banco.v1`). Contenido: el mismo
// objeto JSON de la web ({"eva:health":true,...}). El cargador es tolerante,
// como la web: claves desconocidas se ignoran, JSON ilegible ⇒ todo apagado.
inline std::filesystem::path bancoPath(const std::filesystem::path &dir) {
  return dir / "voyager.banco.v1";
}

inline Bench load(const std::filesystem::path &dir) {
  Bench b;
  try {
    std::ifstream in(bancoPath(dir), std::ios::binary);
    if (!in) return b;
    std::string body((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
    if (body.size() > 64 * 1024) return b;
    for (size_t n = 0; n < COUNT; ++n) {
      const std::string needle = std::string("\"") + SWITCH_ID[n] + "\":";
      const size_t at = body.find(needle);
      if (at == std::string::npos) continue;
      size_t pos = at + needle.size();
      while (pos < body.size() && (body[pos] == ' ' || body[pos] == '\t' || body[pos] == '\n' || body[pos] == '\r')) ++pos;
      b.flags[n] = body.compare(pos, 4, "true") == 0;
    }
    { //285 · clave "fortressTest" (ausente ⇒ false, saves viejos intactos)
      const std::string needle = "\"fortressTest\":";
      size_t pos = body.find(needle);
      if (pos != std::string::npos) {
        pos += needle.size();
        while (pos < body.size() && (body[pos] == ' ' || body[pos] == '\t' || body[pos] == '\n' || body[pos] == '\r')) ++pos;
        b.fortressTest = body.compare(pos, 4, "true") == 0;
      }
    }
  } catch (const std::exception &) {
    return Bench{}; // almacenamiento ilegible ⇒ nada marcado; nunca una partida rara
  }
  return b;
}
inline Bench load() { return load(userDir(true)); }

// Escritura estable y atómica (mismo patrón que atomicWrite de state.hpp):
// un fallo de escritura nunca deja un JSON a medias.
inline bool save(const Bench &b, const std::filesystem::path &dir) {
  std::ostringstream out;
  out << '{';
  for (size_t n = 0; n < COUNT; ++n) {
    if (n) out << ',';
    out << '"' << SWITCH_ID[n] << "\":" << (b.flags[n] ? "true" : "false");
  }
  if (b.fortressTest) out << ",\"fortressTest\":true"; //285
  out << '}';
  try {
    atomicWrite(bancoPath(dir), out.str());
  } catch (const std::exception &) {
    return false;
  }
  return true;
}
inline bool save(const Bench &b) { return save(b, userDir(true)); }

// Etiquetas cortas (UI nativa 480x270), español por defecto.
inline const char *label(size_t n, bool es) {
  static const char *const esLabels[COUNT] = {
      "EVA Vida",       "EVA Escudo",     "EVA Marcha",
      "EVA Vuelo",      "EVA Autonomía",  "EVA Cargador",
      "EVA Perforación",
      "Filtro Frío",    "Filtro Calor",   "Filtro Radiación",
      "AC-01 Módulo",   "Munición y combustible", "5000 CR de crédito",
  };
  static const char *const enLabels[COUNT] = {
      "EVA Health",     "EVA Shield",     "EVA Walk",
      "EVA Flight",     "EVA Tank",       "EVA Charger",
      "EVA Mining",
      "Cold filter",    "Heat filter",    "Radiation filter",
      "AC-01 Module",   "Ammo and fuel",  "5,000 CR workshop credits",
  };
  return es ? esLabels[n] : enLabels[n];
}
inline const char *groupLabel(size_t group, bool es) {
  static const char *const esGroups[3] = {"TRAJE EVA-01", "FILTROS", "ALCAUDON Y MUNICION"};
  static const char *const enGroups[3] = {"EVA-01 SUIT", "FILTERS", "SHRIKE AND AMMO"};
  return (es ? esGroups : enGroups)[group];
}

// Aviso de entrada (equivalente nativo de bancoNotice).
inline std::string applyNotice(const Bench &b, bool es) {
  std::vector<std::string> names;
  for (size_t n = 0; n < COUNT; ++n) {
    if (!b.flags[n]) continue;
    names.push_back(label(n, es));
  }
  if (names.empty()) return {};
  std::string out = es ? "Banco: " : "Bench: ";
  for (size_t n = 0; n < names.size(); ++n) out += (n ? " · " : "") + names[n];
  return out;
}

// El trabajo a sembrar (taller) cuando la expedición aún no tiene registro:
// el traje inicial vuela base hasta la primera estación; el banco siembra su
// síntesis futura (nunca aparece en disco como tal; muere en el primer uso).
inline workshop::DevSeed devSeed(const Bench &b) {
  workshop::DevSeed seed;
  for (size_t n = 0; n < 6; ++n) if (b.flags[n]) seed.work.levels[n] = workshop::maxUpgradeLevel(workshop::BRANCHES[n]);
  if (b.flags[6]) seed.work.mine = workshop::maxUpgradeLevel("mine");
  for (size_t n = 0; n < 3; ++n) seed.work.env[n] = b.flags[7 + n];
  seed.work.credits = b.flags[12] ? 5000 : 0;
  seed.ac = b.flags[10];
  seed.ammo = b.flags[11];
  return seed;
}
// Aplica lo marcado. Se llama UNA VEZ por entrada a la expedición (empezar o
// cargar), nunca sobre una partida en marcha. Devuelve el aviso para el HUD.
// Las marcas se CONSUMEN al entrar: el llamador apaga el archivo tras aplicar
// («la marca se apaga sola cuando la expedición ya lo tiene aplicado»), de modo
// que sólo cuentan para la próxima expedición, nunca para la siguiente entrada.
inline std::string apply(expedition::Journey &journey, const Bench &b, bool es = true) {
  if (!b.any()) return {};
  journey.devBenchGrant(devSeed(b));
  std::string out = applyNotice(b, es);
  //285 startFortressTest: tras la concesión, la expedición entra en la F0 de prueba
  //(sólo si el aterrizaje se consuma; si no, queda en órbita como en JS).
  if (b.fortressTest && journey.startFortressTest())
    out += (out.empty() ? "" : " \u00b7 ") + std::string(es ? "F0 \u00b7 PRUEBA \u00b7 EVA Y ALCAUD\u00d3N AL M\u00c1XIMO" : "F0 TEST \u00b7 EVA + SHRIKE MAXED");
  return out;
}
inline std::string apply(expedition::Journey &journey, const std::filesystem::path &dir, bool es = true) {
  return apply(journey, load(dir), es);
}
// Consume las marcas tras una aplicación con éxito. Tolerante: un fallo de
// disco se informa por stderr y NO reintenta en bucle (la expedición ya tiene
// sus concesiones en memoria).
inline bool consume(const std::filesystem::path &dir) {
  try {
    return save(Bench::none(), dir);
  } catch (const std::exception &e) {
    std::cerr << "BANCO_ERROR consume " << e.what() << '\n';
    return false;
  }
}
} // namespace vy::dev

#pragma once
#include "alcaudon_model.hpp"
#include <cmath>
#include <cstdint>
#include <string>
#include <vector>
#include <algorithm>
// Motor del sorteo AC-01 (flight_model.js / flight_route.js 1.6.7-1.8.1, tag
// v1.8.1). Modelo puro: sin render, sin entrada, sin persistencia propia. Los
// owners transaccionales (viaje/warp/llegada) son los que emiten el ticket y
// publican el leg; este módulo sólo sabe de la mecánica del asalto.
//
// Alcance de esta ronda (CPU-only):
//   * newSortie/changePhase/TRACK verbatim; perfiles foes nave/satelite/canon
//     (desde la ronda-280 el asedio de fortaleza ships/sats/guns SÍ existe
//     aquí: armSiege fija foe/goal de la fase y guns entra como boss con
//     monturas BOSS_MOUNTS; el contacto suelto sigue sin asedio);
//   * flyTick completo (CPU determinista): núcleo nave, escudo vía
//     alcaudon::shipHit/stepShipShield, misiles buscadores, bajas (down /
//     metalKills), chispas;
//   * legNoise verbatim (mulberry32 + FNV-1a del origen → destino) y tirada de
//     contacto (signal < 0.25) con formation = floor(signal*4096) % 3;
//   * eligibleLeg/canLeg (Alcaudón instalado + cuerpos naturales distintos en
//     el mismo sistema; NADA de asedio/fortaleza en esta ronda);
//   * Frame / snapshot / restoreFrame (readFrame verbatim) para un futuro
//     checkpoint de leg (la serialización al formato de partida va en la
//     ronda de wiring: sin paso de formato en esta);
//   * dryFlight (vuelo en seco ⇒ abordaje).
//
// Deliberadamente NO incluidos (rounds/000246-motor-sorteo.json):
//   * ni wiring ni call-sites: ningún archivo del port referencia este módulo
//     (lo verifica tools/check-sortie246.py);
//   * ni F0 jugable ni oleadas Worm: el interior de fortaleza llega después;
//     aquí sólo el asedio orbital del trayecto (ticket.siege);
//   * ni shareLoot / settleLeg / beginBoarding (requieren inventario
//     transaccional + checkpoint): ronda de wiring;
//   * ni sortieSounds: los cues sortie (acRay/acIncoming/acSeeker/acImpact/
//     reactorBurst + morphWings…) se cablean cuando el sistema exista;
//   * ni el campo `rects` del upstream (render puro).
namespace vy::sortie {

using alcaudon::Record;

// ---------- Constantes (flight_model.js) ----------
inline constexpr int TRACK_W = 400, TRACK_H = 210, TRACK_GOAL = 3;
inline constexpr double TRACK_RELOAD = .82;    // TRACK.reload: recarga del buscador
inline constexpr int MAX_FOES = TRACK_GOAL * 4;  // 12; goalOf acota a esto

struct FoeProfile { double life, shot, drift; bool big; };
// Ante un foe desconocido el original cae al perfil 'nave' (default del ternario).
inline FoeProfile profile(const std::string& foe) {
  if (foe == "satelite") return {5., 1.9, .2, false};
  if (foe == "canon")    return {6., 2.5,  0., true};
  return {4., 2.8, 1., false};
}

inline double clampD(double v, double lo, double hi) { return v < lo ? lo : v > hi ? hi : v; }
// JS `Math.hypot(a,b)||1` no es || en C++ (booleano): uso 1 si el vector es cero.
inline double hyp1(double a, double b) { const double d = std::hypot(a, b); return d > 0. ? d : 1.; }

// ---------- PRNG verbatim (util.js makeRng, mulberry32) ----------
// El upstream expone makeRng(seed) como objeto; aquí sólo necesitamos la
// primera tirada (la que usa legNoise): misma secuencia, misma salida.
inline double rngFirst(uint32_t seed) {
  uint32_t a = seed == 0 ? 1u : seed;         // JS: (seed >>> 0) || 1
  a = a + 0x6d2b79f5u;                           // wrap 32b
  uint32_t t = a;
  t = (t ^ (t >> 15)) * (t | 1u);             // Math.imul(t ^ (t >>> 15), t | 1)
  t ^= t + ((t ^ (t >> 7)) * (t | 61u));      // Math.imul(t ^ (t >>> 7), t | 61)
  return static_cast<double>(t ^ (t >> 14)) / 4294967296.0;
}

// ---------- legNoise (flight_route.js): trayecto → señal [0,1) ----------
inline uint32_t legNoiseBits(uint32_t seed, uint32_t serial, const std::string& from, const std::string& to) {
  uint32_t k = seed ^ (serial * 0x85ebca6bu);           // Math.imul(serial, 0x85ebca6b) >>> 0
  const std::string s = from + ">" + to;                // la dirección importa
  for (unsigned char c : s) k = (k ^ uint32_t(c)) * 16777619u;
  return k;
}
inline double legNoise(uint32_t seed, uint32_t serial, const std::string& from, const std::string& to) {
  return rngFirst(legNoiseBits(seed, serial, from, to) ^ 0x91c34a6fu);
}

// ---------- Tirada de contacto (SIN asedio; fortalezas fuera de alcance) ----------
inline bool naturalBody(const std::string& kind) { return kind == "planeta" || kind == "luna"; }
inline bool canLeg(bool acInstalled, const std::string& fromKind, const std::string& toKind,
                   const std::string& fromId, const std::string& toId, bool sameStar) {
  return acInstalled && naturalBody(fromKind) && naturalBody(toKind) &&
         fromId != toId && sameStar;
}
struct TicketRoll {
  bool eligible = false;   // Alcaudón instalado + cuerpos naturales distintos en el mismo sistema
  bool contact = false;    // señal < 0.25 (azar de pierna normal; sin forzar por fortaleza)
  int formation = 0;       // floor(signal * 4096) % 3
  double signal = 1.0;     // legNoise; NO viaja en el guardado (se recalcula al reanudar)
  uint32_t serial = 0;     // número de trayecto (flightLog.serial + 1)
};
inline TicketRoll rollTicket(uint32_t seed, uint32_t serial, bool acInstalled,
                             const std::string& fromKind, const std::string& toKind,
                             const std::string& fromId, const std::string& toId, bool sameStar) {
  TicketRoll r;
  r.serial = serial;
  if (!canLeg(acInstalled, fromKind, toKind, fromId, toId, sameStar)) return r;
  r.eligible = true;
  r.signal = legNoise(seed, serial, fromId, toId);
  r.contact = r.signal < 0.25;
  r.formation = static_cast<int>(std::floor(r.signal * 4096.0)) % 3;
  return r;
}

// ---------- Estado del sorteo (newSortie / changePhase) ----------
struct Foe {
  long long id = 0;
  std::string foe = "nave";
  double x = 416, y = 0, home = 107, age = 0, shot = 0, life = 4, maxLife = 4, flash = 0;
  bool mounted = false;              // pieza del boss (guns): sigue a la estación
  double mountX = 0, mountY = 0;
};
// BOSS_MOUNTS (flight_model.js): anclajes locales del sprite de estación.
inline constexpr double BOSS_MOUNTS[3][2] = {{40, 28}, {91, 28}, {143, 28}};
struct Bolt {
  char k = 'l';                  // 'l' láser | 'm' buscador | 'e' enemigo
  double x = 0, y = 0, vx = 0, vy = 0, age = 0;
  bool hasId = false;            // los láser viajan sin objetivo (id null upstream)
  long long id = 0;
  bool dead = false;             // consumo interno del tick; jamás se persiste
};
struct Spark {
  double x = 0, y = 0, t = 0;
  bool metal = false;            // !sim: la baja cuenta metal real
};
struct Command { double x = 0, y = 0; bool laser = false, missile = false; };

struct Sortie {
  int v = 1;
  bool sim = true;               // makeContact los arma reales (armForFlight)
  std::string foe = "nave";
  int goal = TRACK_GOAL;         // sin asedio: siempre la cuenta de una pierna normal
  std::string phase = "brief";   // brief | alert | morph | fly | hold | result | boarding
  double age = 0, clock = 0;
  double x = 81, y = 108;
  double laserCD = 0, rail = 0, spin = 0, flash = 0, spawn = .4;
  int issued = 0, down = 0, metalKills = 0;
  std::vector<Foe> foes;
  std::vector<Bolt> bolts;
  std::vector<Spark> sparks;
  double focus = 0;              // reset por changePhase; sin semántica aquí
  bool hasLock = false;
  long long lock = 0;
  bool blocked = true;           // reset por changePhase; la escena lo libera
  std::string result = "";       // "" | won | lost (retired/boarded: el propietario)
  int formation = 0;             // 0..2; viaja en el ticket, no en el frame
  Record* stock = nullptr;       // NO posee: puntero al Récord AC-01 del propietario
  // Asedio orbital (makeContact con ticket.siege; vacíos/sin boss en un contacto suelto).
  std::string siegeBody, siegeKey;   // cuerpo fortaleza y fase (ships|sats|guns)
  bool boss = false;                 // fase guns: la estación entra en pista
  double stationX = 410, stationY = 52, stationApproach = 0;
};

inline Sortie newSortie() { return Sortie{}; }

inline void changePhase(Sortie& f, const char* p) {
  f.phase = p;
  f.age = 0;
  f.focus = 0;
  f.blocked = true;   // rects (render puro) omitido deliberadamente
}

// Pacing nativo de la alarma/transformación (250): el original espera el
// commit del jugador; aquí ambos compases avanzan solos —sin esta red, una
// pierna cuyo piloto no pulsa nada congelaría el trayecto para siempre.
// No son valores verbatim: son el reloj nativo del sorteo durante el leg.
inline constexpr double ALERT_SECONDS = .9;
inline constexpr double MORPH_SECONDS = .9;
// Señal del trayecto (flight_route.js): .55 del trayecto dispara el asalto.
inline constexpr double FLIGHT_CONTACT_AT = .55;

// Arma el contacto real (makeContact sin asedio): sim=false, stock compartido,
// formación del ticket y fase alert.
inline void armForFlight(Sortie& f, Record* stock, int formation) {
  f.sim = false;
  f.stock = stock;
  f.formation = ((formation % 3) + 3) % 3;
  changePhase(f, "alert");
}

// makeContact con fase de asedio (flight_route.js): foe/goal salen del plan
// del cuerpo; la fase guns entra como boss con la estación en X=410.
inline void armSiege(Sortie& f, Record* stock, int formation, const std::string& body,
                     const std::string& key, const std::string& foe, int goal) {
  armForFlight(f, stock, formation);
  f.siegeBody = body; f.siegeKey = key;
  f.foe = foe; f.goal = goal;
  if (key == "guns") { f.boss = true; f.stationX = 410; f.stationY = 52; f.stationApproach = 0; }
}

// ---------- Cuenta del asalto (goalOf) y spawn acompasado ----------
inline int goalOf(const Sortie& f) {
  int g = f.goal == 0 ? TRACK_GOAL : f.goal;   // JS: (f.goal || TRACK.goal)
  return g < 1 ? 1 : (g > MAX_FOES ? MAX_FOES : g);
}
inline void spawn(Sortie& f) {
  const long long i = f.issued++;
  const int rows[3] = {107, 62, 151};
  const int home = rows[int((i + f.formation) % 3)];
  const FoeProfile p = profile(f.foe);
  Foe e;
  e.id = i;
  if (f.boss && f.foe == "canon") {
    const double* m = BOSS_MOUNTS[i % 3];
    e.foe = "canon";
    e.x = f.stationX + m[0] + 4; e.y = f.stationY + m[1] - 15;
    e.home = double(home);
    e.mounted = true; e.mountX = m[0]; e.mountY = m[1];
  } else {
    e.foe = f.foe.empty() ? "nave" : f.foe;
    // Fuera del jefe, las piezas estáticas nacen dentro de pista (drift 0): 350.
    e.x = p.drift == 0 ? 350 : 416; e.y = double(home); e.home = double(home);
  }
  e.life = p.life; e.maxLife = p.life;
  e.age = 0; e.shot = p.shot + double(i) * .45; e.flash = 0;
  f.foes.push_back(e);
  f.spawn = f.boss ? .7 : (f.foe == "canon") ? 1.7 : 1.9;
}

inline void closest(const Sortie& f, double x, double y, bool& found, long long& id) {
  found = false;
  double best = std::numeric_limits<double>::infinity();
  id = 0;
  for (const auto& e : f.foes) {
    if (e.life <= 0) continue;
    const double n = std::fabs(e.y - y) * 3. + std::fabs(e.x - x);
    if (n < best) { best = n; found = true; id = e.id; }
  }
}

// ---------- flyTick: un paso fijo en fase fly (firmas JS verbatim) ----------
// Devuelve el cue lógico de este paso: "laser" | "missile" | "hit" | "break" | "".
// El wiring (sortieSounds) mapea estos bordes a cues en la ronda de wiring.
inline std::string flyTick(Sortie& f, Record& a, double dt, const Command& cmd) {
  if (f.phase != "fly" || !std::isfinite(dt) || dt <= 0) return "";
  f.clock += dt;
  f.age += dt;
  f.flash = std::max(0., f.flash - dt);
  f.rail = std::max(0., f.rail - dt);
  f.laserCD = std::max(0., f.laserCD - dt);
  alcaudon::stepShipShield(a, dt);
  if (f.boss) {
    f.stationApproach = std::min(1., f.stationApproach + dt / 10.5);
    const double p = f.stationApproach, ease = p * p * (3 - 2 * p);
    f.stationX = 410 - 260 * ease;
  }
  const double dx = cmd.x, dy = cmd.y;
  const double len = std::max(1., hyp1(dx, dy));   // JS: Math.max(1, Math.hypot(...)) no cambia
  f.x = clampD(f.x + dx / len * 109. * dt, 31., 158.);
  f.y = clampD(f.y + dy / len * 109. * dt, 39., 182.);
  if ((f.spawn -= dt) <= 0 && f.issued < goalOf(f)) {
    if (f.boss && f.foe == "canon" && f.stationX + BOSS_MOUNTS[f.issued % 3][0] + 24 > 390) f.spawn = .15;
    else spawn(f);
  }
  {
    bool found = false;
    long long id = 0;
    closest(f, f.x, f.y, found, id);
    f.hasLock = found;
    f.lock = found ? id : 0;
  }
  std::string sound;
  if (cmd.laser && a.laser > 0 && f.laserCD <= 0) {
    a.laser--;
    f.laserCD = .18;
    Bolt b;
    b.k = 'l'; b.x = f.x + 16; b.y = f.y - 5; b.vx = 264; b.vy = 0;
    f.bolts.push_back(b);
    sound = "laser";
  }
  f.spin = std::fmod(f.spin + dt * (f.laserCD > 0 ? 24. : 1.7), 6.2832);
  if (cmd.missile && a.missiles > 0 && f.rail <= 0) {
    a.missiles--;
    f.rail = TRACK_RELOAD;
    Bolt b;
    b.k = 'm'; b.x = f.x + 8; b.y = f.y + 8; b.vx = 170; b.vy = 14;
    b.hasId = f.hasLock; b.id = f.lock;
    f.bolts.push_back(b);
    sound = "missile";
  }
  for (auto& e : f.foes) {
    const FoeProfile p = profile(e.foe);
    e.age += dt;
    if (e.mounted) {
      e.x = f.stationX + e.mountX + 4;
      e.y = f.stationY + e.mountY - 15 + std::sin(e.age * 8) * .45;
    } else {
      e.x = std::max(291. + double(e.id % 2) * 42., e.x - 72. * p.drift * dt);
      e.y = e.home + std::sin(e.age * (.85 + double(e.id) * .09) + double(e.id)) * (p.big ? 6. : 12.);
    }
    e.flash = std::max(0., e.flash - dt);
    if ((e.shot -= dt) <= 0) {
      const double vx = f.x - e.x, vy = f.y - e.y;
      const double d = hyp1(vx, vy);
      Bolt b;
      b.k = 'e'; b.x = e.x - 10; b.y = e.y; b.vx = vx / d * 86.; b.vy = vy / d * 86.;
      f.bolts.push_back(b);
      e.shot = (p.big ? 2.9 : 2.3) + double(e.id) * .33;
    }
  }
  for (auto& b : f.bolts) {
    if (b.k == 'm') {
      const Foe* target = nullptr;
      if (b.hasId)
        for (const auto& e : f.foes)
          if (e.id == b.id && e.life > 0) { target = &e; break; }
      if (!target) {
        bool found = false;
        long long nid = 0;
        closest(f, b.x, b.y, found, nid);
        if (found) {
          b.id = nid; b.hasId = true;
          for (const auto& e : f.foes)
            if (e.id == nid) { target = &e; break; }
        } else {
          b.hasId = false;
        }
      }
      if (target) {
        const double vx = target->x - b.x, vy = target->y - b.y;
        const double d = hyp1(vx, vy);
        const double s = std::min(1., dt * 9.);
        b.vx += (vx / d * 189. - b.vx) * s;
        b.vy += (vy / d * 189. - b.vy) * s;
      }
    }
    b.age += dt;
    if (b.age > 8) { b.dead = true; continue; }
    b.x += b.vx * dt;
    b.y += b.vy * dt;
    if (b.k == 'e') {
      if (std::fabs(b.x - f.x) < 13 && std::fabs(b.y - f.y) < 7) {
        alcaudon::shipHit(a, 12.);
        f.flash = .32;
        b.dead = true;
        sound = "hit";
      }
    } else {
      for (auto& e : f.foes) {
        if (e.life > 0 && std::fabs(b.x - e.x) < 12. && std::fabs(b.y - e.y) < 9.) {
          e.life -= b.k == 'm' ? 3. : 1.;
          e.flash = .16;
          b.dead = true;
          if (e.life <= 0) {
            f.down++;
            if (!f.sim) f.metalKills++;
            Spark p;
            p.x = e.x; p.y = e.y; p.t = 0; p.metal = !f.sim;
            f.sparks.push_back(p);
            sound = "break";
          }
          break;
        }
      }
    }
  }
  {
    std::vector<Bolt> kept;
    kept.reserve(f.bolts.size());
    for (const auto& b : f.bolts)
      if (!b.dead && b.x > -15. && b.x < 430. && b.y > -10. && b.y < 225.) kept.push_back(b);
    f.bolts.swap(kept);
  }
  {
    std::vector<Foe> kept;
    kept.reserve(f.foes.size());
    for (const auto& e : f.foes)
      if (e.life > 0) kept.push_back(e);
    f.foes.swap(kept);
  }
  for (auto& p : f.sparks) p.t += dt;
  {
    std::vector<Spark> kept;
    kept.reserve(f.sparks.size());
    for (const auto& p : f.sparks)
      if (p.t < .45) kept.push_back(p);
    f.sparks.swap(kept);
  }
  if (a.hull <= 0 || f.down >= goalOf(f)) {
    f.result = a.hull <= 0 ? "lost" : "won";
    changePhase(f, "result");
  }
  return sound;
}

// Vuelo en seco: sin munición AC y sin disparos propios en vuelo (boarding_ledger.js).
inline bool dryFlight(const Sortie& f) {
  if (f.stock && (f.stock->laser > 0 || f.stock->missiles > 0)) return false;
  for (const auto& b : f.bolts)
    if (b.k == 'l' || b.k == 'm') return false;
  return true;
}

// ---------- Frames (frame/readFrame de flight_route.js) ----------
// Instantánea determinista para un futuro checkpoint de leg. SIN serialización:
// el wiring la traduce al formato de partida. Los tipos aquí son frontera.
struct FrameFoe {
  long long id = 0;
  std::string foe = "nave";
  double x = 0, y = 0, home = 0, age = 0, shot = 0, life = 0, maxLife = 0, flash = 0;
  bool mounted = false;
  double mountX = 0, mountY = 0;
};
struct FrameBolt {
  char k = 'l';
  double x = 0, y = 0, vx = 0, vy = 0, age = 0;
  bool hasId = false;
  long long id = 0;
};
struct FrameSpark {
  double x = 0, y = 0, t = 0;
  bool metal = false;
};
struct Frame {
  std::string phase;             // alert | morph | fly | hold | result | boarding
  double age = 0, clock = 0, x = 81, y = 108, laserCD = 0, rail = 0, spin = 0, flash = 0, spawn = .4;
  int issued = 0, down = 0, metalKills = 0;
  std::vector<FrameFoe> foes;
  std::vector<FrameBolt> bolts;
  std::vector<FrameSpark> sparks;
  bool hasLock = false;
  long long lock = 0;
  std::string result;
  // Asedio/boss (frame() de flight_route.js: sólo viajan si hay siege/boss).
  std::string siegeBody, siegeKey, foe;
  int goal = TRACK_GOAL;
  bool boss = false;
  double stationX = 410, stationY = 52, stationApproach = 0;
};
inline Frame snapshot(const Sortie& f) {
  Frame r;
  r.phase = f.phase;
  r.age = f.age; r.clock = f.clock; r.x = f.x; r.y = f.y;
  r.laserCD = f.laserCD; r.rail = f.rail; r.spin = f.spin; r.flash = f.flash; r.spawn = f.spawn;
  r.issued = f.issued; r.down = f.down; r.metalKills = f.metalKills;
  r.foes.reserve(f.foes.size());
  for (const auto& e : f.foes)
    r.foes.push_back({e.id, e.foe, e.x, e.y, e.home, e.age, e.shot, e.life, e.maxLife, e.flash, e.mounted, e.mountX, e.mountY});
  r.bolts.reserve(f.bolts.size());
  for (const auto& b : f.bolts) r.bolts.push_back({b.k, b.x, b.y, b.vx, b.vy, b.age, b.hasId, b.id});
  r.sparks.reserve(f.sparks.size());
  for (const auto& p : f.sparks) r.sparks.push_back({p.x, p.y, p.t, p.metal});
  r.hasLock = f.hasLock; r.lock = f.lock; r.result = f.result;
  r.siegeBody = f.siegeBody; r.siegeKey = f.siegeKey; r.foe = f.foe; r.goal = f.goal;
  r.boss = f.boss; r.stationX = f.stationX; r.stationY = f.stationY; r.stationApproach = f.stationApproach;
  return r;
}
inline double bounded(double n, double lo, double hi, double def) {
  return std::isfinite(n) ? clampD(n, lo, hi) : def;
}
// readFrame verbatim. Se restaura sobre un sorteo YA armado (armForFlight), que
// conserva el formation del ticket y el puntero stock. Devuelve false SIN tocar
// `f` si el frame es ilegible (upstream devolvía en silencio; aquí es un error
// comprobable y el caller decide).
inline bool restoreFrame(Sortie& f, const Frame& rec, Record& stock) {
  static const char* kPhases[7] = {"alert", "morph", "fly", "hold", "result", "boarding", "stationLanding"};
  bool known = false;
  for (const char* p : kPhases) known = known || rec.phase == p;
  if (!known) return false;

  Sortie n = f;   // se restaura sobre copia: si falla, `f` queda intacto
  n.phase = rec.phase == "fly" ? "hold" : rec.phase;   // cargar no deja al piloto bajo fuego
  n.age = bounded(rec.age, 0., 1e8, 0.);
  n.clock = bounded(rec.clock, 0., 1e8, 0.);
  n.x = bounded(rec.x, 31., 158., 81.);
  n.y = bounded(rec.y, 39., 182., 108.);
  n.laserCD = bounded(rec.laserCD, 0., .18, 0.);
  n.rail = bounded(rec.rail, 0., TRACK_RELOAD, 0.);
  n.spin = bounded(rec.spin, 0., 6.284, 0.);
  n.flash = bounded(rec.flash, 0., .32, 0.);
  n.spawn = bounded(rec.spawn, 0., 2., 0.);
  // El asedio se lee ANTES de contar: la cuenta es la de la fase, no la suelta.
  // El ticket (ya armado en `f`) manda; el frame sólo rellena si venía suelto.
  auto siegeFoeOf = [](const std::string& key) {
    return key == "sats" ? "satelite" : key == "guns" ? "canon" : "nave";
  };
  if (n.siegeKey.empty() && !rec.siegeBody.empty() &&
      (rec.siegeKey == "ships" || rec.siegeKey == "sats" || rec.siegeKey == "guns")) {
    n.siegeBody = rec.siegeBody; n.siegeKey = rec.siegeKey;
    n.foe = rec.foe.empty() ? siegeFoeOf(n.siegeKey) : rec.foe;
    n.goal = rec.goal;
  }
  if (n.siegeKey == "guns") n.boss = true;
  if (n.boss) {
    n.stationX = bounded(rec.stationX, 150., 410., 410.);
    n.stationY = bounded(rec.stationY, 35., 75., 52.);
    n.stationApproach = bounded(rec.stationApproach, 0., 1., 0.);
  }
  const int g = goalOf(n);
  n.issued = std::clamp(rec.issued, 0, g);
  n.down = std::clamp(rec.down, 0, n.issued);
  n.metalKills = std::clamp(rec.metalKills, 0, n.down);
  n.foes.clear();
  n.foes.reserve(std::min<size_t>(rec.foes.size(), size_t(g)));
  for (const auto& e : rec.foes) {
    if (int(n.foes.size()) >= g) break;   // slice(0, goalOf)
    if (!std::isfinite(e.x) || !std::isfinite(e.y) || !std::isfinite(e.home) ||
        !std::isfinite(e.age) || !std::isfinite(e.shot) || !std::isfinite(e.life) ||
        !std::isfinite(e.flash) || !std::isfinite(e.maxLife))
      continue;   // numKeys
    if (e.id < 0 || e.id >= n.issued) continue;
    if (e.life <= 0. || e.life > 6.) continue;  // 1.8.4: cañones (vida 6) sí restauran
    Foe o;
    o.id = e.id; o.foe = e.foe.empty() ? "nave" : e.foe;
    o.x = e.x; o.y = e.y; o.home = e.home; o.age = e.age; o.shot = e.shot;
    o.life = e.life; o.maxLife = e.maxLife; o.flash = e.flash;
    if (n.boss && o.foe == "canon") {
      const double* m = BOSS_MOUNTS[e.id % 3];
      o.mounted = true; o.mountX = m[0]; o.mountY = m[1];
      o.x = n.stationX + m[0] + 4; o.y = n.stationY + m[1] - 15;
    } else {
      if (!n.siegeKey.empty() && !n.foe.empty()) o.foe = n.foe;
      o.mounted = e.mounted; o.mountX = e.mountX; o.mountY = e.mountY;
    }
    n.foes.push_back(o);
  }
  n.bolts.clear();
  n.bolts.reserve(std::min<size_t>(rec.bolts.size(), 64));   // slice(0, 64)
  for (const auto& b : rec.bolts) {
    if (n.bolts.size() >= 64) break;
    if (b.k != 'l' && b.k != 'm' && b.k != 'e') continue;
    if (!std::isfinite(b.x) || !std::isfinite(b.y) || !std::isfinite(b.vx) || !std::isfinite(b.vy))
      continue;   // numKeys
    if (!std::isfinite(b.age)) continue;
    if (b.hasId && (b.id < 0 || b.id > 9007199254740992ll)) continue;
    Bolt o;
    o.k = b.k; o.x = b.x; o.y = b.y; o.vx = b.vx; o.vy = b.vy; o.age = b.age;
    o.hasId = b.hasId; o.id = b.id; o.dead = false;
    n.bolts.push_back(o);
  }
  n.sparks.clear();
  n.sparks.reserve(std::min<size_t>(rec.sparks.size(), 8));   // slice(0, 8)
  for (const auto& p : rec.sparks) {
    if (n.sparks.size() >= 8) break;
    if (!std::isfinite(p.x) || !std::isfinite(p.y) || !std::isfinite(p.t)) continue;
    n.sparks.push_back({p.x, p.y, p.t, p.metal});
  }
  n.hasLock = rec.hasLock && rec.lock >= 0 && rec.lock <= 9007199254740992ll;
  n.lock = n.hasLock ? rec.lock : 0;
  // El resultado se relee del casco AC y de las bajas, como upstream.
  n.result = stock.hull <= 0. ? "lost" : (n.down >= goalOf(n) ? "won" : "");
  if (n.phase == "result" && n.result.empty()) n.phase = "hold";
  if (!n.result.empty() && n.phase != "alert" && n.phase != "stationLanding") n.phase = "result";
  n.focus = 0;
  n.blocked = true;
  n.stock = &stock;
  f = std::move(n);
  return true;
}

} // namespace vy::sortie

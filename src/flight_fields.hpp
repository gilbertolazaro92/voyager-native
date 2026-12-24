#pragma once
// Ronda-248 — Perímetro de persistencia del sorteo AC-01 (CPU puro).
// Port de flight_route.js 1.6.7 (tag v1.8.1; referencia
// reference/original-1.6.7/src/game/flight_route.js): readFlightLog,
// flightFields, frame(air)/readFrame y los chequeos de restoreLeg. SIN owners,
// SIN IO, SIN render ni entrada: sólo traduce modelo CPU <-> JSON acotado.
// El propietario (Journey/JourneyArchive) aplica la semántica observable
// (star/from/serial/elegibilidad, drop silencioso del leg ajeno, markDocked);
// aquí sólo viven estructura, cotas y coerciones verbatim documentadas.
//
// Reglas (verbatim salvo anotación):
//  * leg = {destination, elapsed} + opcional {ticket, air}. destination≡ticket.to,
//    elapsed≡viaje.t (los dos modelos miden 0..1.7 s, YardTransit::DURATION).
//  * ticket = {v:1, star, from, to, serial, contact, formation, settled}
//    + opcional siege {body,key} (fase de asedio del destino, 280) y
//    landFortress:true (sólo «Aterrizar en estación»; restoreLeg lo conserva).
//    settled sólo vale won|retired|lost|boarded; un settled de no-contacto se
//    coacciona a "" (verbatim); formation se recorta a [0,2] (Math.min(2,…)).
//  * air = Frame + opcional board ({pack,hold} de readReceipt) sólo en fase
//    boarding. phase desconocido ⇒ air DESCARTADO (sin excepción, como
//    readFrame→undefined); foes/bolts/sparks se filtran entity-wise
//    (numKeys finitos, ≤12/≤64/≤8, k∈{l,m,e}, life≤6 en 1.8.4) y nunca tiran la partida. El frame lleva siege/foe/goal
//    y boss/station* sólo si el asalto los tiene (frame()).
//  * flightLog = {v:1, serial, lastPort, pending, pendingIron, pendingCopper}.
//    v debe ser 1; contadores = enteros seguros recorte [0,2^53-1] (count());
//    serial recorte [0,2^32-1]; lastPort acepta ^G[0-9][0-9]$ y cae a "G00"
//    (verbatim fallback final de readFlightLog). flightLog AUSENTE ⇒ valores
//    iniciales (undefined→count→0, lastPort G00). Presente pero v≠1 o tipos
//    inválidos ⇒ excepción (la corrupción explícita no se indulta).
//  * board: {pack,hold} con claves de catálogo conocido y cantidades enteras
//    en [1,2048]; entradas ajenas se DESCARTAN (receiptHalf verbatim).
#include <optional>
#include <string>
#include <cmath>
#include <cstdio>
#include <set>
#include <map>
#include <vector>
#include <utility>
#include <stdexcept>
#include "sortie_settlement.hpp"
#include "web_json.hpp"
#include "catalog_json.hpp"

namespace vy::fields {
using J = catalog::J;
using vy::ledger::Boarding;
using vy::ledger::FlightLog;
using vy::ledger::kMaxCount;

// ---------- helpers estructurales (mismos contratos que StationArchive) ----------
inline void need(bool ok) { if (!ok) throw std::runtime_error("Invalid flight fields"); }
inline std::string text(const J& j, size_t max) {
  need(j.type == J::String && j.string.size() <= max);
  auto s = web::narrow(j.string);
  need(s.size() <= max);
  for (unsigned char c : s) need(c >= 0x20 && c != 0x7f);
  return s;
}
inline double number(const J& j, double lo, double hi) {
  need(j.type == J::Number && std::isfinite(j.number) && j.number >= lo && j.number <= hi);
  return j.number;
}
inline uint32_t serial(const J& j) {
  need(j.type == J::Number && std::isfinite(j.number) && j.number == std::floor(j.number) &&
       j.number >= 0 && j.number <= 4294967295.);
  return uint32_t(j.number);
}
// Entero seguro ≥ 0 con recorte 2^53-1 (count() verbatim).
inline int64_t count(const J& j) {
  need(j.type == J::Number && std::isfinite(j.number) && j.number >= 0);
  double n = std::floor(j.number);
  return n > double(kMaxCount) ? kMaxCount : int64_t(n);
}
inline bool bit(const J& j) { need(j.type == J::Bool); return j.boolean; }
inline bool keyShape(const J& j, std::initializer_list<const char*> keys) {
  need(j.type == J::Object && j.keys.size() == j.values.size() && j.keys.size() == keys.size());
  std::set<std::u16string> want;
  for (auto k : keys) want.insert(web::u16(k));
  std::set<std::u16string> have(j.keys.begin(), j.keys.end());
  need(have == want);
  return true;
}
// Opcional permisivo: las claves extra de un objeto se rechazan; la AUSENCIA de
// una clave opcional es legal y se señala por out=nullptr.
inline const J* opt(const J& j, const char* key) {
  auto k = web::u16(key);
  for (size_t i = 0; i < j.keys.size(); ++i)
    if (j.keys[i] == k) return &j.values[i];
  return nullptr;
}

// ---------- Ticket del trayecto (viaje.ticket) ----------
struct Ticket {
  int v = 1;
  std::string star, from, to;
  uint32_t serial = 0;
  bool contact = false;
  int formation = 0;
  std::string settled;  // "" | won | retired | lost | boarded
  // Asedio (issueTicket 1.8.4): fase pendiente del destino fortaleza.
  // siegeKey vacío = trayecto normal; el foe/goal se releen del plan al armar.
  std::string siegeBody, siegeKey;  // key: ships|sats|guns
  bool landFortress = false;        // «Aterrizar en estación» confirmado en result
};
inline J ticketJson(const Ticket& t) {
  auto j = catalog::object();
  catalog::put(j, "v", catalog::json(1));
  catalog::put(j, "star", catalog::json(t.star));
  catalog::put(j, "from", catalog::json(t.from));
  catalog::put(j, "to", catalog::json(t.to));
  catalog::put(j, "serial", catalog::json(uint32_t(t.serial)));
  catalog::put(j, "contact", catalog::json(t.contact));
  catalog::put(j, "formation", catalog::json(int(t.formation)));
  if (t.landFortress) catalog::put(j, "landFortress", catalog::json(true));
  if (!t.siegeKey.empty()) {
    auto sg = catalog::object();
    catalog::put(sg, "body", catalog::json(t.siegeBody));
    catalog::put(sg, "key", catalog::json(t.siegeKey));
    catalog::put(j, "siege", std::move(sg));
  }
  catalog::put(j, "settled", catalog::json(t.settled));
  return j;
}
inline Ticket ticketFromJson(const J& j) {
  // Núcleo estricto + opcionales siege/landFortress (1.8.4): cualquier otra
  // combinación de claves es corrupción, como antes.
  {
    std::set<std::u16string> have(j.keys.begin(), j.keys.end());
    need(j.type == J::Object && j.keys.size() == j.values.size());
    std::set<std::u16string> core{web::u16("v"), web::u16("star"), web::u16("from"), web::u16("to"),
                                   web::u16("serial"), web::u16("contact"), web::u16("formation"), web::u16("settled")};
    for (auto& k : have) need(core.count(k) || k == web::u16("siege") || k == web::u16("landFortress"));
    for (auto& k : core) need(have.count(k));
  }
  need(number(j.get(u"v"), 1, 1) == 1);
  Ticket t;
  t.star = text(j.get(u"star"), 32);
  t.from = text(j.get(u"from"), 64);
  t.to = text(j.get(u"to"), 64);
  need(!t.star.empty() && !t.from.empty() && !t.to.empty());
  t.serial = serial(j.get(u"serial"));
  t.contact = bit(j.get(u"contact"));
  double f = number(j.get(u"formation"), 0, 4294967295.);
  need(f == std::floor(f));
  t.formation = int(f < 2 ? f : 2);  // Math.min(2, count(...)) verbatim
  // landFortress: restoreLeg conserva SOLO el true literal (el resto se cae).
  if (const J* lf = opt(j, "landFortress"))
    t.landFortress = lf->type == J::Bool && lf->boolean;
  // siege: {body,key} estricto; key ∈ ships|sats|guns (restoreLeg lo filtra igual).
  if (const J* sg = opt(j, "siege")) {
    keyShape(*sg, {"body", "key"});
    t.siegeBody = text(sg->get(u"body"), 64);
    t.siegeKey = text(sg->get(u"key"), 16);
    need(!t.siegeBody.empty() &&
         (t.siegeKey == "ships" || t.siegeKey == "sats" || t.siegeKey == "guns"));
  }
  auto s = text(j.get(u"settled"), 16);
  if (t.contact && (s == "won" || s == "retired" || s == "lost" || s == "boarded"))
    t.settled = std::move(s);
  else
    t.settled.clear();  // settled exige contacto (verbatim)
  return t;
}

// ---------- Identificación estelar (G00..G31; G00 = Sol) ----------
inline std::string starId(int star) {
  int i = star < 0 ? 0 : (star > 31 ? 31 : star);
  char buf[4];
  std::snprintf(buf, sizeof buf, "G%02d", i);
  return buf;
}

// ---------- flightLog (s.flightLog) ----------
inline bool validLastPort(const std::string& s) {
  if (s.size() != 3 || s[0] != 'G' || s[1] < '0' || s[1] > '9' || s[2] < '0' || s[2] > '9')
    return false;
  int n = (s[1] - '0') * 10 + (s[2] - '0');
  return n >= 0 && n <= 31;
}
inline J flightLogJson(const FlightLog& l) {
  auto j = catalog::object();
  catalog::put(j, "v", catalog::json(1));
  catalog::put(j, "serial", catalog::json(uint32_t(l.serial)));
  catalog::put(j, "lastPort", catalog::json(l.lastPort.empty() ? "G00" : l.lastPort));
  catalog::put(j, "pending", catalog::json(double(vy::ledger::clampCount(l.pending))));
  catalog::put(j, "pendingIron", catalog::json(double(vy::ledger::clampCount(l.pendingIron))));
  catalog::put(j, "pendingCopper", catalog::json(double(vy::ledger::clampCount(l.pendingCopper))));
  return j;
}
// Presente ⇒ validación estricta de tipos; rangos seguros recorte verbatim
// (count/serial); lastPort inválido ⇒ "G00" (fallback final verbatim).
inline FlightLog flightLogFromJson(const J& j) {
  keyShape(j, {"v", "serial", "lastPort", "pending", "pendingIron", "pendingCopper"});
  need(number(j.get(u"v"), 1, 1) == 1);
  FlightLog l;
  l.serial = serial(j.get(u"serial"));
  auto port = text(j.get(u"lastPort"), 32);
  l.lastPort = validLastPort(port) ? std::move(port) : "G00";
  l.pending = count(j.get(u"pending"));
  l.pendingIron = count(j.get(u"pendingIron"));
  l.pendingCopper = count(j.get(u"pendingCopper"));
  return l;
}
// flightLog AUSENTE ⇒ valores iniciales (saves anteriores al sorteo).
inline FlightLog flightLogSynthesized() { return FlightLog{0, 0, 0, 0, "G00"}; }

// ---------- Recibo de abordaje (f.board) ----------
inline J countMapJson(const std::map<std::string, int>& m) {
  auto j = catalog::object();
  for (const auto& kv : m) catalog::put(j, kv.first.c_str(), catalog::json(kv.second));
  return j;
}
inline std::map<std::string, int> countMapFromJson(const J& j) {
  need(j.type == J::Object && j.keys.size() == j.values.size() && j.keys.size() <= 64);
  std::map<std::string, int> out;
  for (size_t i = 0; i < j.keys.size(); ++i) {
    auto key = web::narrow(j.keys[i]);
    if (out.count(key)) continue;  // clave duplicada: primera gana (tolerante)
    if (!vy::ledger::knownId(key)) continue;  // readReceipt: id desconocido descartado
    const J& raw = j.values[i];
    if (raw.type != J::Number || !std::isfinite(raw.number) || raw.number != std::floor(raw.number) ||
        raw.number < 1 || raw.number > vy::ledger::kReceiptCap)
      continue;  // entero en [1,2048] o nada
    out[key] = int(raw.number);
  }
  return out;
}
inline J boardJson(const Boarding& b) {
  auto j = catalog::object();
  catalog::put(j, "pack", countMapJson(b.pack));
  catalog::put(j, "hold", countMapJson(b.hold));
  return j;
}
inline Boarding boardFromJson(const J& j) {
  keyShape(j, {"pack", "hold"});
  Boarding out;
  out.pack = countMapFromJson(j.get(u"pack"));
  out.hold = countMapFromJson(j.get(u"hold"));
  return out;
}

// ---------- Frame del asalto (frame(f) / readFrame) ----------
inline bool finite(const J& j, double& out) {
  if (j.type != J::Number || !std::isfinite(j.number)) return false;
  out = j.number;
  return true;
}
inline bool fin(const J* j, double& out) { return j && finite(*j, out); }
inline J frameJson(const vy::sortie::Frame& f) {
  auto j = catalog::object();
  catalog::put(j, "phase", catalog::json(f.phase));
  catalog::put(j, "age", catalog::json(f.age));
  catalog::put(j, "clock", catalog::json(f.clock));
  catalog::put(j, "x", catalog::json(f.x));
  catalog::put(j, "y", catalog::json(f.y));
  catalog::put(j, "laserCD", catalog::json(f.laserCD));
  catalog::put(j, "rail", catalog::json(f.rail));
  catalog::put(j, "spin", catalog::json(f.spin));
  catalog::put(j, "flash", catalog::json(f.flash));
  catalog::put(j, "spawn", catalog::json(f.spawn));
  catalog::put(j, "issued", catalog::json(f.issued));
  catalog::put(j, "down", catalog::json(f.down));
  catalog::put(j, "metalKills", catalog::json(f.metalKills));
  if (!f.siegeBody.empty()) {
    auto sg = catalog::object();
    catalog::put(sg, "body", catalog::json(f.siegeBody));
    catalog::put(sg, "key", catalog::json(f.siegeKey));
    // frame(f) upstream guarda {...f.siege} con su foe; aquí el foe vive en Frame.
    catalog::put(sg, "foe", catalog::json(f.foe.empty() ? "nave" : f.foe));
    catalog::put(j, "siege", std::move(sg));
    catalog::put(j, "foe", catalog::json(f.foe));
    catalog::put(j, "goal", catalog::json(f.goal));
  }
  if (f.boss) {
    catalog::put(j, "boss", catalog::json(true));
    catalog::put(j, "stationX", catalog::json(f.stationX));
    catalog::put(j, "stationY", catalog::json(f.stationY));
    catalog::put(j, "stationApproach", catalog::json(f.stationApproach));
  }
  catalog::put(j, "lock", catalog::json(double(f.lock)));
  catalog::put(j, "result", catalog::json(f.result));
  auto foes = catalog::array();
  for (const auto& e : f.foes) {
    auto o = catalog::object();
    catalog::put(o, "id", catalog::json(double(e.id)));
    catalog::put(o, "foe", catalog::json(e.foe));
    catalog::put(o, "x", catalog::json(e.x));
    catalog::put(o, "y", catalog::json(e.y));
    catalog::put(o, "home", catalog::json(e.home));
    catalog::put(o, "age", catalog::json(e.age));
    catalog::put(o, "shot", catalog::json(e.shot));
    catalog::put(o, "life", catalog::json(e.life));
    catalog::put(o, "maxLife", catalog::json(e.maxLife));
    catalog::put(o, "flash", catalog::json(e.flash));
    if (e.mounted) {
      catalog::put(o, "mounted", catalog::json(true));
      catalog::put(o, "mountX", catalog::json(e.mountX));
      catalog::put(o, "mountY", catalog::json(e.mountY));
    }
    foes.values.push_back(std::move(o));
  }
  catalog::put(j, "foes", std::move(foes));
  auto bolts = catalog::array();
  for (const auto& b : f.bolts) {
    auto o = catalog::object();
    catalog::put(o, "k", catalog::json(std::string(1, b.k)));
    catalog::put(o, "x", catalog::json(b.x));
    catalog::put(o, "y", catalog::json(b.y));
    catalog::put(o, "vx", catalog::json(b.vx));
    catalog::put(o, "vy", catalog::json(b.vy));
    catalog::put(o, "age", catalog::json(b.age));
    catalog::put(o, "hasId", catalog::json(b.hasId));
    catalog::put(o, "id", catalog::json(double(b.id)));
    bolts.values.push_back(std::move(o));
  }
  catalog::put(j, "bolts", std::move(bolts));
  auto sparks = catalog::array();
  for (const auto& p : f.sparks) {
    auto o = catalog::object();
    catalog::put(o, "x", catalog::json(p.x));
    catalog::put(o, "y", catalog::json(p.y));
    catalog::put(o, "t", catalog::json(p.t));
    catalog::put(o, "metal", catalog::json(p.metal));
    sparks.values.push_back(std::move(o));
  }
  catalog::put(j, "sparks", std::move(sparks));
  return j;
}
// air = frame + board (sólo boarding). Parsea tolerante 1:1 con readFrame:
// phase desconocido ⇒ nullopt (el propietario descarta el aire, jamás tira la partida).
inline std::optional<std::pair<vy::sortie::Frame, std::optional<Boarding>>> airFromJson(const J& j) {
  if (j.type != J::Object) return std::nullopt;
  static const char* kPhases[7] = {"alert", "morph", "fly", "hold", "result", "boarding", "stationLanding"};
  const J* phase = opt(j, "phase");
  if (!phase || phase->type != J::String) return std::nullopt;
  auto ph = web::narrow(phase->string);
  bool known = false;
  for (const char* p : kPhases) known = known || ph == p;
  if (!known) return std::nullopt;
  vy::sortie::Frame f;
  f.phase = std::move(ph);
  double d;
  if (const J* v = opt(j, "age")) { if (!finite(*v, d)) return std::nullopt; f.age = d; } else return std::nullopt;
  if (const J* v = opt(j, "clock")) { if (!finite(*v, d)) return std::nullopt; f.clock = d; } else return std::nullopt;
  if (const J* v = opt(j, "x")) { if (!finite(*v, d)) return std::nullopt; f.x = d; } else return std::nullopt;
  if (const J* v = opt(j, "y")) { if (!finite(*v, d)) return std::nullopt; f.y = d; } else return std::nullopt;
  if (const J* v = opt(j, "laserCD")) { if (!finite(*v, d)) return std::nullopt; f.laserCD = d; } else return std::nullopt;
  if (const J* v = opt(j, "rail")) { if (!finite(*v, d)) return std::nullopt; f.rail = d; } else return std::nullopt;
  if (const J* v = opt(j, "spin")) { if (!finite(*v, d)) return std::nullopt; f.spin = d; } else return std::nullopt;
  if (const J* v = opt(j, "flash")) { if (!finite(*v, d)) return std::nullopt; f.flash = d; } else return std::nullopt;
  if (const J* v = opt(j, "spawn")) { if (!finite(*v, d)) return std::nullopt; f.spawn = d; } else return std::nullopt;
  auto longOf = [&](const J* v, long long lo, long long hi, long long def, long long& out) {
    if (!v) { out = def; return true; }
    if (v->type != J::Number || !std::isfinite(v->number) || v->number != std::floor(v->number))
      return false;
    double n = v->number;
    out = n < double(lo) ? lo : n > double(hi) ? hi : static_cast<long long>(n);
    return true;
  };
  long long n;
  if (!longOf(opt(j, "issued"), 0, 12, 0, n)) return std::nullopt;
  f.issued = int(n);
  if (!longOf(opt(j, "down"), 0, 12, 0, n)) return std::nullopt;
  f.down = int(n);
  if (!longOf(opt(j, "metalKills"), 0, 12, 0, n)) return std::nullopt;
  f.metalKills = int(n);
  // Asedio/boss del frame (readFrame los lee antes de contar; aquí sólo se
  // transcriben acotados: el propietario re-lee el plan del ticket).
  if (const J* sg = opt(j, "siege")) {
    if (sg->type != J::Object) return std::nullopt;
    const J* bk = opt(*sg, "body");
    const J* kk = opt(*sg, "key");
    if (bk && kk && bk->type == J::String && kk->type == J::String) {
      auto body = web::narrow(bk->string), key = web::narrow(kk->string);
      if (!body.empty() && body.size() <= 64 && (key == "ships" || key == "sats" || key == "guns")) {
        f.siegeBody = std::move(body); f.siegeKey = std::move(key);
        if (const J* fk = opt(*sg, "foe"))
          if (fk->type == J::String) f.foe = text(*fk, 16);
      }
    }
  }
  if (const J* fv = opt(j, "foe")) {
    if (fv->type != J::String) return std::nullopt;
    f.foe = text(*fv, 16);
  }
  if (!longOf(opt(j, "goal"), 0, 12, vy::sortie::TRACK_GOAL, n)) return std::nullopt;
  f.goal = int(n);
  if (const J* bv = opt(j, "boss"))
    f.boss = bv->type == J::Bool && bv->boolean;
  if (const J* v = opt(j, "stationX")) { if (!finite(*v, d)) return std::nullopt; f.stationX = vy::sortie::clampD(d, 150., 410.); }
  if (const J* v = opt(j, "stationY")) { if (!finite(*v, d)) return std::nullopt; f.stationY = vy::sortie::clampD(d, 35., 75.); }
  if (const J* v = opt(j, "stationApproach")) { if (!finite(*v, d)) return std::nullopt; f.stationApproach = vy::sortie::clampD(d, 0., 1.); }
  // lock: entero seguro o nada (verbatim: no-entero ⇒ sin lock)
  f.hasLock = false;
  f.lock = 0;
  if (const J* v = opt(j, "lock")) {
    if (v->type == J::Number && std::isfinite(v->number) && v->number == std::floor(v->number) &&
        v->number >= 0 && v->number <= 9007199254740992.) {
      f.lock = static_cast<long long>(v->number);
      f.hasLock = true;
    }
  }
  if (const J* r = opt(j, "result")) {
    if (r->type != J::String) return std::nullopt;
    f.result = text(*r, 16);
  }
  // foes ≤ doce, numKeys finitos, life ∈ (0,6]; el resto se descarta
  if (const J* v = opt(j, "foes")) {
    if (v->type != J::Array) return std::nullopt;
    for (const auto& e : v->values) {
      if (f.foes.size() >= 12) break;
      if (e.type != J::Object) continue;
      vy::sortie::FrameFoe o;
      if (!longOf(opt(e, "id"), 0, 9007199254740992ll, -1, n) || n < 0) continue;
      o.id = n;
      o.foe = opt(e, "foe") && opt(e, "foe")->type == J::String ? text(*opt(e, "foe"), 16) : std::string("nave");
      if (o.foe.empty()) o.foe = "nave";
      double home;
      if (!(fin(opt(e, "x"), o.x) && fin(opt(e, "y"), o.y) && fin(opt(e, "home"), home) &&
            fin(opt(e, "age"), o.age) && fin(opt(e, "shot"), o.shot) && fin(opt(e, "life"), o.life) &&
            fin(opt(e, "maxLife"), o.maxLife) && fin(opt(e, "flash"), o.flash)))
        continue;
      o.home = home;
      if (o.life <= 0. || o.life > 6.) continue;
      if (const J* mv = opt(e, "mounted"))
        o.mounted = mv->type == J::Bool && mv->boolean;
      double mx, my;
      if (fin(opt(e, "mountX"), mx)) o.mountX = mx;
      if (fin(opt(e, "mountY"), my)) o.mountY = my;
      f.foes.push_back(std::move(o));
    }
  }
  if (const J* v = opt(j, "bolts")) {
    if (v->type != J::Array) return std::nullopt;
    for (const auto& b : v->values) {
      if (f.bolts.size() >= 64) break;
      if (b.type != J::Object) continue;
      const J* k = opt(b, "k");
      if (!k || k->type != J::String || k->string.size() != 1) continue;
      char kind = char(k->string[0]);
      if (kind != 'l' && kind != 'm' && kind != 'e') continue;
      vy::sortie::FrameBolt o;
      o.k = kind;
      if (!(fin(opt(b, "x"), o.x) && fin(opt(b, "y"), o.y) && fin(opt(b, "vx"), o.vx) &&
            fin(opt(b, "vy"), o.vy) && fin(opt(b, "age"), o.age)))
        continue;
      o.hasId = opt(b, "hasId") && opt(b, "hasId")->type == J::Bool && opt(b, "hasId")->boolean;
      if (const J* iv = opt(b, "id")) {
        if (iv->type == J::Number && std::isfinite(iv->number) && iv->number == std::floor(iv->number) &&
            iv->number >= 0 && iv->number <= 9007199254740992.)
          o.id = static_cast<long long>(iv->number);
        else
          o.hasId = false;
      } else o.hasId = false;
      f.bolts.push_back(std::move(o));
    }
  }
  if (const J* v = opt(j, "sparks")) {
    if (v->type != J::Array) return std::nullopt;
    for (const auto& p : v->values) {
      if (f.sparks.size() >= 8) break;
      if (p.type != J::Object) continue;
      vy::sortie::FrameSpark o;
      if (!(fin(opt(p, "x"), o.x) && fin(opt(p, "y"), o.y) && fin(opt(p, "t"), o.t))) continue;
      o.metal = opt(p, "metal") && opt(p, "metal")->type == J::Bool && opt(p, "metal")->boolean;
      f.sparks.push_back(std::move(o));
    }
  }
  std::optional<Boarding> board;
  if (const J* b = opt(j, "board")) board = boardFromJson(*b);
  return std::make_pair(std::move(f), std::move(board));
}
} // namespace vy::fields

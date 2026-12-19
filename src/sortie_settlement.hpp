#pragma once
// Ronda-247: libro de cuentas de la liquidación del sorteo AC-01 (CPU puro).
// Port de boarding_ledger.js (shareLoot/readReceipt/boardTime; dryFlight ya vive
// en sortie_model.hpp desde la ronda-246) y de las partes Puras de
// flight_route.js (heldSalvage/unloadSalvage/settleLeg) y metal_loot.js
// (enemyMetals), tag v1.8.1, ref. reference/original-1.6.7/src/game.
//
// DELIBERADAMENTE NO INCLUIDO (rounds/000247-liquidacion-sorteo.json):
//   * ni wiring ni call-sites: ningún archivo del port referencia este módulo;
//   * ni asedio orbital ni fortaleza ni F0 ni oleadas: EXCLUIDO por orden
//     del usuario (el asedio sigue fuera del port; la liquidación no toca
//     progreso ni registro de fases);
//   * ni serialización al formato de partida (checkpoint real, Frame→JSON,
//     owner de `leg`, migración del save): ronda de wiring;
//   * ni play de cues (boardApproach/boardClamp y los 25 pendientes INTACTOS);
//   * ni flightLog completo (serial/lastPort): el propietario los conserva;
//     aquí viaja sólo lo que mueve botín (pending/pendingIron/pendingCopper);
//   * ni s.air=null ni f.saveError/f.boardRetry: settleLeg/beginBoarding NO
//     sueltan el puntero del vuelo ni marcan flags (material del wiring).
//
// Modelo de transacción: settleLeg/beginBoarding reciben un `checkpoint`
// inyectado (std::function<bool()>) que devuelve true si el autoguardado
// escribió de verdad. El checkpoint REAL (el del controlador de viaje) se
// cablea en la
// ronda de wiring; aquí los tests lo sustituyen por uno determinista. Si el
// checkpoint FALLA, TODOS los efectos se revierten (inventario, bodega,
// flightLog, ticket.settled, viaje.t) y el retorno es CheckpointFailed —
// upstream ponía f.saveError/f.boardRetry; aquí el veredicto lo dice y el
// propietario (wiring) traduce el veredicto a sus flags. Cualquier excepción a
// mitad de camino provoca la misma reversión antes de propagarse.
//
// `Boarding*` no-nulo ⇒ recibo de abordaje presente (upstream: f.board). En
// beginBoarding, `outReceipt` RECIBE el recibo (upstream: f.board =
// {pack, hold}); el propietario lo cuelga del vuelo o del guardado. En
// settleLeg con outcome="boarded" el recibo del propietario se pasa por
// parámetro.
//
// safe-integer: upstream count() recorta a entero seguro ≥ 0; aquí kMaxCount es
// 2^53-1 (9007199254740991) y clampCount lo acota a [0, kMaxCount].
#include <map>
#include <functional>
#include <string>
#include <stdexcept>
#include <cstring>
#include "sortie_model.hpp"
#include "inventory.hpp"

namespace vy::ledger {

inline constexpr int64_t kMaxCount = 9007199254740991LL;  // 2^53-1 (safe integer)
inline constexpr int64_t kPendingPerWin = 3;              // settleLeg won: pending += 3
inline constexpr double kTravelFloor = 0.57;              // v.t = Math.max(0.57, v.t)
inline constexpr int kReceiptCap = 2048;                  // readReceipt: r <= 2048
inline constexpr double kBoardFast = 0.38;                // boardTime con reduceMotion
inline constexpr double kBoardNormal = 2.8;                // boardTime normal

inline int64_t clampCount(int64_t n) { return n < 0 ? 0 : (n > kMaxCount ? kMaxCount : n); }

// ---------- flightLog mínimo (sólo lo que mueve botín) ----------
struct FlightLog {
  uint32_t serial = 0;          // número de pierna (restoreLeg exige r.serial == log.serial)
  int64_t pending = 0;          // chatarra pendiente (nunca se convierte en metal)
  int64_t pendingIron = 0;      // hierro pendiente
  int64_t pendingCopper = 0;    // cobre pendiente
  std::string lastPort;         // nombre del último puerto sabido; "" si no consta
};
inline int64_t heldSalvage(const FlightLog& log) {
  return clampCount(log.pending) + clampCount(log.pendingIron) + clampCount(log.pendingCopper);
}

// ---------- metal_loot.js (enemyMetals; lootText queda con i18n en el wiring) ----------
inline std::pair<int, int> enemyMetals(int kills = 1) {
  const int k = kills > 0 ? kills : 0;
  return {k, k};
}

// ---------- catálogo por id (las claves del recibo viajan como string) ----------
inline int catalogIndex(const char* id) {
  for (int i = 0; i < items::COUNT; ++i)
    if (std::strcmp(items::catalog[i].id, id) == 0) return i;
  return -1;
}
inline bool knownId(const std::string& id) { return catalogIndex(id.c_str()) >= 0; }
// 0 scrap, 1 iron, 2 copper — SALVAGE de flight_route.js.
inline int salvageIndex(int which) {
  static const int ids[3] = {catalogIndex("scrap"), catalogIndex("iron"), catalogIndex("copper")};
  return which >= 0 && which < 3 ? ids[which] : -1;
}

// unloadSalvage verbatim: por TIPO, primero inventario y luego bodega; lo que no
// cabe en NINGUNA de las dos se queda pendiente (nunca se pierde ni convierte).
inline void unloadSalvage(FlightLog& log, Inventory& inv, Inventory& hold) {
  const int idx[3] = {salvageIndex(0), salvageIndex(1), salvageIndex(2)};
  for (int i = 0; i < 3; ++i)
    if (idx[i] < 0) throw std::runtime_error("catálogo sin id de chatarra (scrap/iron/copper)");
  int64_t* dst[3] = {&log.pending, &log.pendingIron, &log.pendingCopper};
  for (int i = 0; i < 3; ++i) {
    int64_t n = clampCount(*dst[i]);
    if (!n) { *dst[i] = 0; continue; }
    int64_t acc = inv.add(idx[i], double(n), /*protect=*/true);
    n -= acc;
    if (n) n -= hold.add(idx[i], double(n), /*protect=*/true);
    *dst[i] = n;
  }
}

// ---------- shareLoot (boarding_ledger.js) ----------
//Mitad por TIPO y contenedor (no por pila). Favoritos NO protegen el reparto
// (Inventory::remove es favorite-agnostic, igual que upstream). El `next`
// conserva tamaño y stockEpoch del banco (upstream reconstruye vía JSON; aquí
// C++ da la misma vuelta con copia directa).
struct LootShare {
  Inventory next;                  // banco tras el reparto
  std::map<std::string, int> take; // lo descontado (recibo {pack|hold})
};
inline LootShare shareLoot(const Inventory& bank) {
  Inventory copy = bank;           // conserva size y stockEpoch
  LootShare out;
  for (int id = 0; id < items::COUNT; ++id) {
    const int n = copy.count(id) / 2;   // Math.floor(count / 2)
    if (n <= 0) continue;
    out.take[items::catalog[id].id] = n;
    copy.remove(id, double(n));
  }
  out.next = std::move(copy);
  return out;
}

// ---------- readReceipt (boarding_ledger.js) ----------
//Filtra entradas: id conocido del catálogo, entero en [1, 2048]. Las claves del
// recibo son ids de catálogo (string). El tipo int garantiza isInteger; 0,
// negativos, >2048 e ids desconocidos se descartan; lo válido se conserva.
struct Receipt {
  std::map<std::string, int> pack;
  std::map<std::string, int> hold;
};
//Recibo de abordaje en vuelo (upstream: f.board = {pack, hold}).
struct Boarding {
  std::map<std::string, int> pack;
  std::map<std::string, int> hold;
};
inline std::map<std::string, int> receiptHalf(const std::map<std::string, int>& raw) {
  std::map<std::string, int> out;
  for (const auto& kv : raw) {
    if (kv.second < 1 || kv.second > kReceiptCap) continue;
    if (!knownId(kv.first)) continue;
    out[kv.first] = kv.second;
  }
  return out;
}
inline Receipt readReceipt(const std::map<std::string, int>& rawPack,
                           const std::map<std::string, int>& rawHold) {
  Receipt out;
  out.pack = receiptHalf(rawPack);
  out.hold = receiptHalf(rawHold);
  return out;
}
//dryFlight (vuelo en seco ⇒ abordaje) ya vive en sortie_model.hpp (ronda-246).
// boardTime: la decisión «portalMotion reduce o el sistema reduce movimiento» la
// toma el propietario; este módulo sólo recibe el booleano.
inline double boardTime(bool reduceMotion) { return reduceMotion ? kBoardFast : kBoardNormal; }

// ---------- viaje mínimo ("viaje" de flight_route.js) ----------
struct LegBook {
  bool contact = false;           // ticket.contact (señal < 0.25; sin asedio)
  std::string settled;            // "" o won|retired|lost|boarded
  double t = 0;                   // viaje.t (0..1.7)
  FlightLog log;                  // flightLog (sólo pending*)
};

// Veredicto tri-estado: Refused (precondición upstream false) | CheckpointFailed
// (autoguardado falló y TODOS los efectos se revirtieron) | Applied (éxito).
enum class LedgerVerdict { Refused = 0, CheckpointFailed = 1, Applied = 2 };

// canSettle: precondiciones verbatim de settleLeg/beginBoarding (sin asedio).
// `board` es el recibo del propietario (nullptr si no hay). boardSeconds ya
// viene calculado por boardTime(reduceMotion).
inline bool canSettle(const vy::sortie::Sortie& f, const LegBook& book, const std::string& outcome,
                      const Boarding* board, double boardSeconds) {
  if (!book.contact || !book.settled.empty() || f.sim) return false;
  if (outcome == "boarded")
    return board && f.phase == "boarding" && f.age >= boardSeconds;
  if (outcome == "retired") {
    if (!(f.phase == "hold" || f.phase == "alert")) return false;
    if (!f.stock) return false;
    return f.stock->laser > 0 || f.stock->missiles > 0 || f.stock->hull <= 0;
  }
  if (outcome == "won" || outcome == "lost")
    return f.phase == "result" && f.result == outcome;
  return false;
}

// settleLeg verbatim (sin s.air=null, sin progreso/asedio, sin f.saveError):
// won ⇒ pending += 3 + enemyMetals(metalKills) + descarga inventario/bodega.
// Después: settled = outcome; t = max(0.57, t); checkpoint INYECTADO.
// Si el checkpoint falla (o lanza), se revierten inv/hold/log/settled/t íntegros.
inline LedgerVerdict settleLeg(vy::sortie::Sortie& f, LegBook& book, Inventory& inv, Inventory& hold,
                               const std::string& outcome, const Boarding* board, bool reduceMotion,
                               const std::function<bool()>& checkpoint) {
  const double boardSeconds = boardTime(reduceMotion);
  if (!canSettle(f, book, outcome, board, boardSeconds)) return LedgerVerdict::Refused;
  const Inventory invBefore = inv, holdBefore = hold;
  const FlightLog logBefore = book.log;
  const std::string settledBefore = book.settled;
  const double tBefore = book.t;
  try {
    if (outcome == "won") {
      book.log.pending = clampCount(book.log.pending) + kPendingPerWin;
      const auto parts = enemyMetals(f.metalKills);
      book.log.pendingIron = clampCount(book.log.pendingIron) + parts.first;
      book.log.pendingCopper = clampCount(book.log.pendingCopper) + parts.second;
      book.log.pending = clampCount(book.log.pending);
      book.log.pendingIron = clampCount(book.log.pendingIron);
      book.log.pendingCopper = clampCount(book.log.pendingCopper);
      unloadSalvage(book.log, inv, hold);
    }
    book.settled = outcome;
    book.t = tBefore < kTravelFloor ? kTravelFloor : tBefore;  // Math.max(0.57, v.t)
  } catch (...) {
    inv = invBefore; hold = holdBefore; book.log = logBefore;
    book.settled = settledBefore; book.t = tBefore;
    throw;
  }
  bool ok = false;
  try { ok = checkpoint && checkpoint(); } catch (...) {
    inv = invBefore; hold = holdBefore; book.log = logBefore;
    book.settled = settledBefore; book.t = tBefore;
    throw;   // el checkpoint que lanza también revierte íntegro (contrato)
  }
  if (ok) return LedgerVerdict::Applied;
  inv = invBefore; hold = holdBefore; book.log = logBefore;
  book.settled = settledBefore; book.t = tBefore;
  return LedgerVerdict::CheckpointFailed;
}

// beginBoarding verbatim (sin f.board: el recibo sale por `outReceipt`; sin
// f.saveError/f.boardRetry; sin boardApproach/boardClamp: audio fuera).
// Preconditions: contacto real no liquidado, fase alert/fly/hold, casco > 0,
// down < goal, seco. Tras aplicar, changePhase(f, "boarding") (age=0).
// Revierte inv/hold/phase/age íntegros si el checkpoint falla o lanza.
inline LedgerVerdict beginBoarding(vy::sortie::Sortie& f, LegBook& book, Inventory& inv, Inventory& hold,
                                   const std::function<bool()>& checkpoint, Boarding& outReceipt) {
  outReceipt = Boarding{};
  if (f.sim || !book.contact || !book.settled.empty()) return LedgerVerdict::Refused;
  if (!(f.phase == "alert" || f.phase == "fly" || f.phase == "hold")) return LedgerVerdict::Refused;
  if (!f.stock || f.stock->hull <= 0) return LedgerVerdict::Refused;
  if (f.down >= vy::sortie::TRACK_GOAL) return LedgerVerdict::Refused;
  if (!vy::sortie::dryFlight(f)) return LedgerVerdict::Refused;
  const Inventory invBefore = inv, holdBefore = hold;
  const std::string phaseBefore = f.phase;
  const double ageBefore = f.age;
  try {
    LootShare a = shareLoot(inv), b = shareLoot(hold);
    inv = std::move(a.next);
    hold = std::move(b.next);
    outReceipt.pack = std::move(a.take);
    outReceipt.hold = std::move(b.take);
    vy::sortie::changePhase(f, "boarding");
  } catch (...) {
    inv = invBefore; hold = holdBefore;
    f.phase = phaseBefore; f.age = ageBefore;
    outReceipt = Boarding{};
    throw;
  }
  bool ok = false;
  try { ok = checkpoint && checkpoint(); } catch (...) {
    inv = invBefore; hold = holdBefore;
    f.phase = phaseBefore; f.age = ageBefore;
    outReceipt = Boarding{};
    throw;   // el checkpoint que lanza también revierte íntegro (contrato)
  }
  if (ok) return LedgerVerdict::Applied;
  inv = invBefore; hold = holdBefore;
  f.phase = phaseBefore; f.age = ageBefore;
  outReceipt = Boarding{};
  return LedgerVerdict::CheckpointFailed;
}
} // namespace vy::ledger

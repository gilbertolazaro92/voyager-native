#pragma once
#include "reactor.hpp"
// alcaudon_model.js 1.8.1 (tag v1.8.1) mecánico del equipo AC-01.
// Modelo puro: sin render, sin entrada, sin persistencia propia. Los owners
// transaccionales (yard/visit/return/journey) son los que compran, instalan y
// publican; los tests ejercitan ese camino real. shipHit es la entrada de daño
// del futuro combate; ningún call site la invoca todavía (igual que upstream).
namespace vy::alcaudon {
using J = catalog::J;
inline constexpr int AC_ITEM = 0, IRON_ITEM = 13, COPPER_ITEM = 12;
// AC = Object.freeze({...}) verbatim del tag 1.8.1.
inline constexpr int CREDITS = 20, IRON = 6, COPPER = 4, HULL = 100, SHIELD = 50,
                   LASER = 90, MISSILES = 12, FIRST_LASER = 18, FIRST_MISSILES = 3,
                   SHIELD_DELAY = 5, SHIELD_RATE = 10;
struct Record {
  bool issued = false, installed = false;
  double hull = HULL, shield = SHIELD, delay = 0;
  int laser = 0, missiles = 0;
};
inline double clampN(double n, double cap, double missing) {
  return std::isfinite(n) ? std::max(0., std::min(cap, n)) : missing;
}
inline int rounds(double n, int cap) {
  // 1e30 me cabe en double pero no en int: recorta antes de estrechar.
  return (std::isfinite(n) && std::floor(n) == n && n >= 0)
      ? std::min(cap, int(std::min(double(cap), n)))
      : 0;
}
// Una carga agotada también vale cero; leer una ranura jamás concede la dotación inicial.
inline Record record(const J& raw) {
  const bool fitted = raw.get(u"installed").type == J::Bool && raw.get(u"installed").boolean;
  const auto& h = raw.get(u"hull");
  const auto& s = raw.get(u"shield");
  const auto& d = raw.get(u"delay");
  const bool wasIssued = raw.get(u"issued").type == J::Bool && raw.get(u"issued").boolean;
  Record r;
  r.issued = fitted || wasIssued;
  r.installed = fitted;
  r.hull = clampN(h.type == J::Number ? h.number : HULL, HULL, HULL);
  r.shield = clampN(s.type == J::Number ? s.number : SHIELD, SHIELD, SHIELD);
  r.delay = clampN(d.type == J::Number ? d.number : 0, SHIELD_DELAY, 0);
  r.laser = fitted ? rounds(raw.get(u"laser").type == J::Number ? raw.get(u"laser").number : -1., LASER) : 0;
  r.missiles = fitted ? rounds(raw.get(u"missiles").type == J::Number ? raw.get(u"missiles").number : -1., MISSILES) : 0;
  return r;
}
inline J json(const Record& r) {
  auto j = catalog::object();
  catalog::put(j, "v", catalog::json(1));
  catalog::put(j, "issued", catalog::json(r.issued));
  catalog::put(j, "installed", catalog::json(r.installed));
  catalog::put(j, "hull", catalog::json(clampN(r.hull, HULL, HULL)));
  catalog::put(j, "shield", catalog::json(clampN(r.shield, SHIELD, SHIELD)));
  catalog::put(j, "delay", catalog::json(clampN(r.delay, SHIELD_DELAY, 0)));
  catalog::put(j, "laser", catalog::json(double(r.installed ? std::clamp(r.laser, 0, LASER) : 0)));
  catalog::put(j, "missiles", catalog::json(double(r.installed ? std::clamp(r.missiles, 0, MISSILES) : 0)));
  return j;
}
struct Quote {
  std::string why;
  std::optional<Inventory> stock;
};
// Compra en M-01 (shipyard + página shrike): la web 1.8.1 exige además walking,
// M-01/coreCradle y ningún modal — ese gate vive en buyAlcaudon (contexto real).
// `cargo` puede ser nullptr (p. ej. pruebas del modelo); en la transacción real siempre viaja.
inline Quote alcaudonQuote(const Inventory& inv, const Inventory* cargo, int64_t credits,
                           bool issued, bool installed, const parts::Sources& storage) {
  if (installed) return {"acFitted", {}};
  if (issued || inv.has(AC_ITEM) || (cargo && cargo->has(AC_ITEM)) || parts::stored(storage, AC_ITEM))
    return {"acIssued", {}};
  if (!safeInteger(double(credits)) || credits < CREDITS ||
      reactor::spendable(inv, IRON_ITEM) < IRON ||
      reactor::spendable(inv, COPPER_ITEM) < COPPER)
    return {"acShort", {}};
  auto trial = inv;
  if (reactor::removeFree(trial, IRON_ITEM, IRON) != IRON ||
      reactor::removeFree(trial, COPPER_ITEM, COPPER) != COPPER ||
      trial.add(AC_ITEM, 1, true) != 1)
    return {"acFull", {}};
  return {"", std::move(trial)};
}
// Instalación en cabina (EVA). No toca láser/misiles salvo la dotación inicial.
inline std::string installReason(const Inventory& eva, const reactor::Cabin& cabin,
                                 const Record& self, double index) {
  if (self.installed) return "acFitted";
  if (!reactor::inCabin(cabin)) return "acCabin";
  if (!safeInteger(index)) return "acSelect";
  int i = int(index);
  if (i < 0 || i >= int(eva.slots.size())) return "acSelect";
  const auto& a = eva.slots[size_t(i)];
  if (!a || a.id != AC_ITEM) return "acSelect";
  return a.favorite ? "acUnstar" : "";
}
// Devuelve "" en éxito y muta `eva`/`self` SÓLO sobre instancias ya ensayadas.
inline std::string installAlcaudon(Inventory& eva, Record& self, const reactor::Cabin& cabin,
                                   double index) {
  auto why = installReason(eva, cabin, self, index);
  if (!why.empty()) return why;
  if (!eva.removeAt(index, AC_ITEM, 1)) return "acSelect";
  self.issued = true;
  self.installed = true;
  self.laser = FIRST_LASER;
  self.missiles = FIRST_MISSILES;
  return "";
}
// Entrada de daño del futuro combate. Ningún viaje, guardián ni evento de EVA la
// llama todavía. Verbatim de alcaudon_model.js 1.8.1.
inline double shipHit(Record& a, double n) {
  if (!a.installed || !std::isfinite(n) || n <= 0 || a.hull <= 0) return 0;
  const double blocked = std::min(n, a.shield);
  const double lost = std::min(n - blocked, a.hull);
  a.shield -= blocked;
  a.hull -= lost;
  a.delay = SHIELD_DELAY;
  return blocked + lost;
}
inline void stepShipShield(Record& a, double dt) {
  if (!a.installed || a.hull <= 0 || !std::isfinite(dt) || dt <= 0) return;
  const double waiting = std::min(dt, a.delay);
  a.delay -= waiting;
  if (a.shield < SHIELD && dt > waiting)
    a.shield = std::min(double(SHIELD), a.shield + (dt - waiting) * SHIELD_RATE);
}
// Resumen para la página AC-01 del taller: nunca introduce stock, sólo lee.
struct Reading {
  bool issued = false, installed = false;
  double hull = HULL, shield = SHIELD;
  int laser = 0, missiles = 0;
};
inline Reading reading(const Record& r) {
  return {r.issued, r.installed, clampN(r.hull, HULL, HULL), clampN(r.shield, SHIELD, SHIELD),
          r.installed ? std::clamp(r.laser, 0, LASER) : 0,
          r.installed ? std::clamp(r.missiles, 0, MISSILES) : 0};
}
} // namespace vy::alcaudon

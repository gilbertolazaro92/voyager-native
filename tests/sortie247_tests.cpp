// Ronda-247: contratos CPU-only del libro de cuentas del sorteo AC-01
// (boarding_ledger.js + las partes Puras de flight_route.js 1.6.7/1.8.1)
// portado a vy::ledger. Sin GL, sin wiring, sin fortalezas/F0/oleadas.
// Imprime SORTIE247_CPU_PASS.
#include "../src/sortie_settlement.hpp"
#include <cstdio>
#include <cstring>
#include <cmath>
#include <map>
using namespace vy;
using vy::ledger::LedgerVerdict;
static int ck_ = 0;
static int fails = 0;
#define CHECK(cond, msg) do { ++ck_; if (!(cond)) { std::fprintf(stderr, "FAIL %s\n", msg); ++fails; } } while (0)
static constexpr int kScrap = 3, kCopper = 12, kIron = 13, kIolite = 4;

static alcaudon::Record freshStock(int laser = 18, int missiles = 3, double hull = 100) {
  alcaudon::Record a;
  a.issued = true; a.installed = true; a.hull = hull; a.shield = 50; a.delay = 0;
  a.laser = laser; a.missiles = missiles;
  return a;
}
static sortie::Sortie dryArmed(alcaudon::Record& stock, int formation = 0) {
  sortie::Sortie f = sortie::newSortie();
  sortie::armForFlight(f, &stock, formation);
  return f;
}
static ledger::LegBook freshBook(int64_t pending = 0, int64_t pendingIron = 0, int64_t pendingCopper = 0) {
  ledger::LegBook book;
  book.contact = true;
  book.t = 0.9;
  book.log.serial = 7;
  book.log.pending = pending;
  book.log.pendingIron = pendingIron;
  book.log.pendingCopper = pendingCopper;
  return book;
}

int main() {
  // ---------- catálogo y clampCount ----------
  {
    CHECK(ledger::catalogIndex("scrap") == kScrap, "catalogIndex scrap");
    CHECK(ledger::catalogIndex("copper") == kCopper, "catalogIndex copper");
    CHECK(ledger::catalogIndex("iron") == kIron, "catalogIndex iron");
    CHECK(ledger::catalogIndex("mithril") == -1, "catalogIndex desconocido");
    CHECK(ledger::knownId("scrap") && !ledger::knownId("mithril"), "knownId");
    CHECK(ledger::heldSalvage(ledger::FlightLog{0, 0, 0, 0}) == 0, "heldSalvage cero");
    CHECK(ledger::heldSalvage(ledger::FlightLog{0, 3, 4, 5}) == 12, "heldSalvage suma");
    ledger::FlightLog neg{0, -5, -1, 7};
    CHECK(ledger::heldSalvage(neg) == 7, "heldSalvage recorta negativos");
  }
  // ---------- enemyMetals (metal_loot.js) ----------
  {
    auto d = ledger::enemyMetals();
    CHECK(d.first == 1 && d.second == 1, "enemyMetals default 1");
    auto e0 = ledger::enemyMetals(0);
    CHECK(e0.first == 0 && e0.second == 0, "enemyMetals 0");
    auto e7 = ledger::enemyMetals(7);
    CHECK(e7.first == 7 && e7.second == 7, "enemyMetals 7");
    auto em = ledger::enemyMetals(-3);
    CHECK(em.first == 0 && em.second == 0, "enemyMetals negativos recortados");
  }
  // ---------- boardTime ----------
  CHECK(ledger::boardTime(true) == 0.38, "boardTime reduce 0.38");
  CHECK(ledger::boardTime(false) == 2.8, "boardTime normal 2.8");
  // ---------- shareLoot: mitad por TIPO y contenedor ----------
  {
    Inventory inv(16);
    inv.add(kScrap, 10);
    inv.add(kIolite, 7);
    auto share = ledger::shareLoot(inv);
    CHECK(share.take["scrap"] == 5, "shareLoot scrap floor(10/2)");
    CHECK(share.take["iolite"] == 3, "shareLoot iolite floor(7/2)");
    CHECK(share.next.count(kScrap) == 5 && share.next.count(kIolite) == 4, "shareLoot next queda mitad");
    CHECK(share.next.stockEpoch == inv.stockEpoch, "shareLoot conserva stockEpoch");
    CHECK(inv.count(kScrap) == 10, "shareLoot no muta el banco original");
  }
  {
    Inventory inv(16);
    inv.add(kScrap, 100);   // dos pilas: 64 + 36
    auto share = ledger::shareLoot(inv);
    CHECK(share.take["scrap"] == 50 && share.next.count(kScrap) == 50, "shareLoot a través de pilas");
  }
  {
    Inventory inv(16);
    auto share = ledger::shareLoot(inv);
    CHECK(share.take.empty() && share.next.total() == 0, "shareLoot banco vacío");
  }
  {
    // favoritos NO protegen el reparto (Inventory::remove favorite-agnostic, como upstream)
    Inventory inv(16);
    inv.add(kScrap, 4);
    inv.favorite(0);        // la única pila es favorita
    auto share = ledger::shareLoot(inv);
    CHECK(share.take["scrap"] == 2 && share.next.count(kScrap) == 2, "shareLoot favorito también reparte");
  }
  // ---------- readReceipt: id conocido + entero en [1, 2048] ----------
  {
    std::map<std::string, int> pk{{"scrap", 5}, {"iron", 0}, {"copper", 2048}, {"iolite", 2049}, {"mithril", 100}};
    std::map<std::string, int> hl{{"copper", -1}, {"scrap", 7}};
    auto r = ledger::readReceipt(pk, hl);
    CHECK(r.pack.size() == 2, "readReceipt pack filtra");
    CHECK(r.pack["scrap"] == 5 && r.pack["copper"] == 2048, "readReceipt pack válidos");
    CHECK(r.pack.count("iron") == 0 && r.pack.count("iolite") == 0 && r.pack.count("mithril") == 0, "readReceipt pack descartados");
    CHECK(r.hold.size() == 1 && r.hold["scrap"] == 7, "readReceipt hold filtra");
  }
  // ---------- unloadSalvage: inventario primero, luego bodega ----------
  {
    ledger::FlightLog log; log.pending = 5;
    Inventory inv(16), hold(32);
    ledger::unloadSalvage(log, inv, hold);
    CHECK(log.pending == 0 && inv.count(kScrap) == 5 && hold.count(kScrap) == 0, "unloadSalvage cabe en inventario");
  }
  {
    ledger::FlightLog log; log.pending = 70;
    Inventory inv(16), hold(32);
    ledger::unloadSalvage(log, inv, hold);
    CHECK(log.pending == 0 && inv.count(kScrap) == 70, "unloadSalvage varias pilas (64+6)");
  }
  {
    // inventario lleno (cobre ×16 pilas de 64) ⇒ el resto pasa a bodega
    ledger::FlightLog log; log.pending = 4; log.pendingIron = 2;
    Inventory inv(16), hold(32);
    inv.add(kCopper, 1024);
    ledger::unloadSalvage(log, inv, hold);
    CHECK(log.pending == 0 && hold.count(kScrap) == 4, "unloadSalvage desborda a bodega");
    CHECK(log.pendingIron == 0 && hold.count(kIron) == 2, "unloadSalvage desborda hierro");
  }
  {
    // ambos llenos ⇒ nada se pierde; se queda pendiente
    ledger::FlightLog log; log.pending = 4; log.pendingIron = 2; log.pendingCopper = 6;
    Inventory inv(16), hold(32);
    inv.add(kCopper, 1024);
    hold.add(kIron, 2048);  // 32 pilas de 64 ⇒ bodega llena
    ledger::unloadSalvage(log, inv, hold);
    CHECK(log.pending == 4 && log.pendingIron == 2 && log.pendingCopper == 6, "unloadSalvage sin hueco: pendiente intacto");
  }
  {
    // restas negativas se normalizan sin tocar pilas
    ledger::FlightLog log; log.pending = -8;
    Inventory inv(16), hold(32);
    ledger::unloadSalvage(log, inv, hold);
    CHECK(log.pending == 0 && inv.total() == 0 && hold.total() == 0, "unloadSalvage negativos recortados");
  }
  // ---------- canSettle: matriz verbatim ----------
  {
    alcaudon::Record dry = freshStock(0, 0);
    sortie::Sortie f = dryArmed(dry);
    ledger::LegBook book = freshBook();
    ledger::Boarding b;
    CHECK(ledger::canSettle(f, book, "won", nullptr, 2.8) == false, "canSettle won en fase alert");
    f.phase = "result"; f.result = "won";
    CHECK(ledger::canSettle(f, book, "won", nullptr, 2.8) == true, "canSettle won fase result");
    CHECK(ledger::canSettle(f, book, "lost", nullptr, 2.8) == false, "canSettle lost contra result won");
    f.result = "lost";
    CHECK(ledger::canSettle(f, book, "lost", nullptr, 2.8) == true, "canSettle lost fase result");
    CHECK(ledger::canSettle(f, book, "retired", nullptr, 2.8) == false, "canSettle retired en fase result");
    CHECK(ledger::canSettle(f, book, "boarded", &b, 2.8) == false, "canSettle boarded sin fase boarding");
    book.settled = "won";
    CHECK(ledger::canSettle(f, book, "lost", nullptr, 2.8) == false, "canSettle con settled previo");
    book = freshBook();
    book.contact = false;
    CHECK(ledger::canSettle(f, book, "lost", nullptr, 2.8) == false, "canSettle sin contacto");
    book = freshBook();
    CHECK(ledger::canSettle(f, book, "mithril", nullptr, 2.8) == false, "canSettle outcome desconocido");
  }
  {
    // retired: hold/alert + (munición o casco a cero)
    alcaudon::Record wet = freshStock(1, 0);
    sortie::Sortie f = dryArmed(wet);
    f.phase = "hold";
    ledger::LegBook book = freshBook();
    CHECK(ledger::canSettle(f, book, "retired", nullptr, 2.8) == true, "retired con munición en hold");
    f.phase = "alert";
    CHECK(ledger::canSettle(f, book, "retired", nullptr, 2.8) == true, "retired con munición en alert");
    f.phase = "fly";
    CHECK(ledger::canSettle(f, book, "retired", nullptr, 2.8) == false, "retired en fly");
    f.phase = "hold";
    alcaudon::Record dry = freshStock(0, 0, /*hull=*/100);
    sortie::Sortie g = dryArmed(dry);
    g.phase = "hold";
    CHECK(ledger::canSettle(g, book, "retired", nullptr, 2.8) == false, "retired en seco con casco > 0");
    alcaudon::Record dead = freshStock(0, 0, /*hull=*/0);
    sortie::Sortie h = dryArmed(dead);
    h.phase = "hold";
    CHECK(ledger::canSettle(h, book, "retired", nullptr, 2.8) == true, "retired en seco con casco a cero");
  }
  {
    // boarded: recibo + fase boarding + age >= boardTime
    alcaudon::Record dry = freshStock(0, 0);
    sortie::Sortie f = dryArmed(dry);
    f.phase = "boarding"; f.age = 2.79;
    ledger::LegBook book = freshBook();
    ledger::Boarding b;
    CHECK(ledger::canSettle(f, book, "boarded", &b, 2.8) == false, "boarded antes de boardTime");
    f.age = 2.8;
    CHECK(ledger::canSettle(f, book, "boarded", &b, 2.8) == true, "boarded en boardTime");
    CHECK(ledger::canSettle(f, book, "boarded", nullptr, 2.8) == false, "boarded sin recibo");
    CHECK(ledger::canSettle(f, book, "boarded", &b, 0.38) == true, "boarded con reduceMotion");
  }
  // ---------- settleLeg: éxito won suma botín y descarga ----------
  {
    alcaudon::Record dry = freshStock(0, 0);
    sortie::Sortie f = dryArmed(dry);
    f.phase = "result"; f.result = "won"; f.metalKills = 2;
    ledger::LegBook book = freshBook(1, 0, 0);
    Inventory inv(16), hold(32);
    inv.add(kScrap, 6);
    int calls = 0;
    auto v = ledger::settleLeg(f, book, inv, hold, "won", nullptr, false, [&]() { ++calls; return true; });
    CHECK(v == LedgerVerdict::Applied, "settleLeg won aplicado");
    CHECK(calls == 1, "settleLeg won checkpoint llamado una vez");
    CHECK(book.settled == "won", "settleLeg marca settled");
    CHECK(book.t == 0.9, "settleLeg t >= 0.57 (max verbatim)");
    // 1 + 3 chatarra + 2 hierro + 2 cobre → todo cabe ⇒ pendiente 0
    CHECK(book.log.pending == 0 && book.log.pendingIron == 0 && book.log.pendingCopper == 0, "settleLeg descarga íntegra");
    CHECK(inv.count(kScrap) == 10 && inv.count(kIron) == 2 && inv.count(kCopper) == 2, "settleLeg botín en inventario");
    CHECK(f.phase == "result", "settleLeg no toca la fase (el wiring suelta air)");
  }
  {
    // settleLeg won con inventario Y bodega llenos ⇒ el pendiente sobrevive; Applied igualmente
    alcaudon::Record dry = freshStock(0, 0);
    sortie::Sortie f = dryArmed(dry);
    f.phase = "result"; f.result = "won"; f.metalKills = 2;
    ledger::LegBook book = freshBook(1, 0, 0);
    Inventory inv(16), hold(32);
    inv.add(kCopper, 1024);
    hold.add(kIron, 2048);
    auto v = ledger::settleLeg(f, book, inv, hold, "won", nullptr, false, []() { return true; });
    CHECK(v == LedgerVerdict::Applied, "settleLeg won con pilas llenas aplicado igualmente");
    CHECK(book.log.pending == 4 && book.log.pendingIron == 2 && book.log.pendingCopper == 2, "settleLeg botín sin hueco se queda pendiente");
  }
  {
    // settleLeg won con metalKills 0 ⇒ enemyMetals(0) = {0,0} (sin off-by-one)
    alcaudon::Record dry = freshStock(0, 0);
    sortie::Sortie f = dryArmed(dry);
    f.phase = "result"; f.result = "won"; f.metalKills = 0;
    ledger::LegBook book = freshBook(0, 0, 0);
    Inventory inv(16), hold(32);
    auto v = ledger::settleLeg(f, book, inv, hold, "won", nullptr, false, []() { return true; });
    CHECK(v == LedgerVerdict::Applied, "settleLeg won 0 bajas aplicado");
    CHECK(book.log.pending == 0 && book.log.pendingIron == 0 && book.log.pendingCopper == 0, "settleLeg won 0 bajas sin metales");
    CHECK(inv.count(kScrap) == 3, "settleLeg won 0 bajas: +3 chatarra");
  }
  // ---------- settleLeg: rollback íntegro si el checkpoint falla ----------
  {
    alcaudon::Record dry = freshStock(0, 0);
    sortie::Sortie f = dryArmed(dry);
    f.phase = "result"; f.result = "won"; f.metalKills = 2;
    ledger::LegBook book = freshBook(1, 5, 6);
    Inventory inv(16), hold(32);
    inv.add(kScrap, 6);
    inv.add(kIron, 1);
    const Inventory invBefore = inv, holdBefore = hold;
    const ledger::FlightLog logBefore = book.log;
    const double tBefore = book.t;
    auto v = ledger::settleLeg(f, book, inv, hold, "won", nullptr, false, []() { return false; });
    CHECK(v == LedgerVerdict::CheckpointFailed, "settleLeg rollback veredicto");
    CHECK(inv == invBefore && hold == holdBefore, "settleLeg rollback pilas exactas");
    CHECK(book.log.pending == logBefore.pending && book.log.pendingIron == logBefore.pendingIron && book.log.pendingCopper == logBefore.pendingCopper, "settleLeg rollback flightLog");
    CHECK(book.settled.empty(), "settleLeg rollback settled");
    CHECK(book.t == tBefore, "settleLeg rollback t");
  }
  {
    // checkpoint vacío ⇒ CheckpointFailed (defensivo; nunca Applied sin escritura)
    alcaudon::Record dry = freshStock(0, 0);
    sortie::Sortie f = dryArmed(dry);
    f.phase = "result"; f.result = "won"; f.metalKills = 1;
    ledger::LegBook book = freshBook(0, 0, 0);
    Inventory inv(16), hold(32);
    std::function<bool()> none;
    auto v = ledger::settleLeg(f, book, inv, hold, "won", nullptr, false, none);
    CHECK(v == LedgerVerdict::CheckpointFailed && book.log.pending == 0, "settleLeg sin checkpoint revierte");
  }
  {
    // settleLeg retired no toca botín; settled=retired
    alcaudon::Record dry = freshStock(0, 0, 0);
    sortie::Sortie f = dryArmed(dry);
    f.phase = "alert";
    ledger::LegBook book = freshBook(9, 8, 7);
    Inventory inv(16), hold(32);
    inv.add(kScrap, 3);
    const Inventory invBefore = inv;
    auto v = ledger::settleLeg(f, book, inv, hold, "retired", nullptr, false, []() { return true; });
    CHECK(v == LedgerVerdict::Applied && book.settled == "retired", "settleLeg retired aplicado");
    CHECK(inv == invBefore && book.log.pending == 9 && book.log.pendingIron == 8, "settleLeg retired no mueve botín");
  }
  {
    // settleLeg lost
    alcaudon::Record dry = freshStock(0, 0, 0);
    sortie::Sortie f = dryArmed(dry);
    f.phase = "result"; f.result = "lost";
    ledger::LegBook book = freshBook(0, 0, 0);
    Inventory inv(16), hold(32);
    auto v = ledger::settleLeg(f, book, inv, hold, "lost", nullptr, false, []() { return true; });
    CHECK(v == LedgerVerdict::Applied && book.settled == "lost", "settleLeg lost aplicado");
  }
  {
    // doble liquidación rechazada
    alcaudon::Record dry = freshStock(0, 0);
    sortie::Sortie f = dryArmed(dry);
    f.phase = "result"; f.result = "won"; f.metalKills = 0;
    ledger::LegBook book = freshBook(0, 0, 0);
    book.settled = "won";
    Inventory inv(16), hold(32);
    auto v = ledger::settleLeg(f, book, inv, hold, "won", nullptr, false, []() { return true; });
    CHECK(v == LedgerVerdict::Refused, "settleLeg doble liquidación rechazada");
  }
  // ---------- beginBoarding: reparte, recibo, boarding ----------
  {
    alcaudon::Record dry = freshStock(0, 0);
    sortie::Sortie f = dryArmed(dry);
    f.phase = "alert"; f.age = 1.234;
    ledger::LegBook book = freshBook(0, 0, 0);
    Inventory inv(16), hold(32);
    inv.add(kScrap, 10);
    hold.add(kIron, 8);
    ledger::Boarding receipt;
    int calls = 0;
    auto v = ledger::beginBoarding(f, book, inv, hold, [&]() { ++calls; return true; }, receipt);
    CHECK(v == LedgerVerdict::Applied, "beginBoarding aplicado");
    CHECK(calls == 1, "beginBoarding checkpoint llamado");
    CHECK(inv.count(kScrap) == 5 && hold.count(kIron) == 4, "beginBoarding mitades cobradas");
    CHECK(receipt.pack["scrap"] == 5 && receipt.hold["iron"] == 4, "beginBoarding recibo");
    CHECK(f.phase == "boarding" && f.age == 0.0, "beginBoarding changePhase boarding");
  }
  {
    // rollback íntegro: pilas, fase, age, recibo
    alcaudon::Record dry = freshStock(0, 0);
    sortie::Sortie f = dryArmed(dry);
    f.phase = "alert"; f.age = 1.234;
    ledger::LegBook book = freshBook(0, 0, 0);
    Inventory inv(16), hold(32);
    inv.add(kScrap, 10);
    hold.add(kIron, 8);
    const Inventory invBefore = inv, holdBefore = hold;
    ledger::Boarding receipt;
    auto v = ledger::beginBoarding(f, book, inv, hold, []() { return false; }, receipt);
    CHECK(v == LedgerVerdict::CheckpointFailed, "beginBoarding rollback veredicto");
    CHECK(inv == invBefore && hold == holdBefore, "beginBoarding rollback pilas exactas");
    CHECK(f.phase == "alert" && f.age == 1.234, "beginBoarding rollback fase/age");
    CHECK(receipt.pack.empty() && receipt.hold.empty(), "beginBoarding rollback recibo borrado");
  }
  {
    // fase fly también puede abordar en seco (upstream)
    alcaudon::Record dry = freshStock(0, 0);
    sortie::Sortie f = dryArmed(dry);
    f.phase = "fly";
    ledger::LegBook book = freshBook();
    Inventory inv(16), hold(32);
    ledger::Boarding receipt;
    auto v = ledger::beginBoarding(f, book, inv, hold, []() { return true; }, receipt);
    CHECK(v == LedgerVerdict::Applied && f.phase == "boarding", "beginBoarding desde fly");
  }
  {
    // rechazados: húmedo, casco a cero, down=goal, fase result, sim, no contacto
    alcaudon::Record wet = freshStock(1, 0);
    sortie::Sortie f = dryArmed(wet);
    ledger::LegBook book = freshBook();
    Inventory inv(16), hold(32);
    ledger::Boarding receipt;
    CHECK(ledger::beginBoarding(f, book, inv, hold, []() { return true; }, receipt) == LedgerVerdict::Refused, "beginBoarding húmedo rechazado");
    CHECK(receipt.pack.empty(), "beginBoarding húmedo sin recibo");
    alcaudon::Record dead = freshStock(0, 0, 0);
    sortie::Sortie f2 = dryArmed(dead);
    CHECK(ledger::beginBoarding(f2, book, inv, hold, []() { return true; }, receipt) == LedgerVerdict::Refused, "beginBoarding casco a cero rechazado");
    alcaudon::Record dry = freshStock(0, 0);
    sortie::Sortie f3 = dryArmed(dry);
    f3.down = sortie::TRACK_GOAL;
    CHECK(ledger::beginBoarding(f3, book, inv, hold, []() { return true; }, receipt) == LedgerVerdict::Refused, "beginBoarding down=goal rechazado");
    sortie::Sortie f4 = dryArmed(dry);
    f4.phase = "result";
    CHECK(ledger::beginBoarding(f4, book, inv, hold, []() { return true; }, receipt) == LedgerVerdict::Refused, "beginBoarding fase result rechazada");
    sortie::Sortie f5 = sortie::newSortie();  // sim, sin armar
    CHECK(ledger::beginBoarding(f5, book, inv, hold, []() { return true; }, receipt) == LedgerVerdict::Refused, "beginBoarding sim rechazado");
    book.contact = false;
    sortie::Sortie f6 = dryArmed(dry);
    CHECK(ledger::beginBoarding(f6, book, inv, hold, []() { return true; }, receipt) == LedgerVerdict::Refused, "beginBoarding sin contacto rechazado");
  }
  // ---------- ida y vuelta: boarding → liquidación "boarded" ----------
  {
    alcaudon::Record dry = freshStock(0, 0);
    sortie::Sortie f = dryArmed(dry);
    ledger::LegBook book = freshBook(0, 0, 0);
    Inventory inv(16), hold(32);
    inv.add(kScrap, 6);
    ledger::Boarding receipt;
    auto v = ledger::beginBoarding(f, book, inv, hold, []() { return true; }, receipt);
    CHECK(v == LedgerVerdict::Applied, "roundtrip beginBoarding");
    f.age = 2.79;
    auto w = ledger::settleLeg(f, book, inv, hold, "boarded", &receipt, false, []() { return true; });
    CHECK(w == LedgerVerdict::Refused, "roundtrip settleLeg antes de boardTime");
    f.age = 2.8;
    auto x = ledger::settleLeg(f, book, inv, hold, "boarded", &receipt, false, []() { return true; });
    CHECK(x == LedgerVerdict::Applied && book.settled == "boarded", "roundtrip settleLeg boarded");
  }
  {
    // boarded con reduceMotion: 0.38 s bastan
    alcaudon::Record dry = freshStock(0, 0);
    sortie::Sortie f = dryArmed(dry);
    ledger::LegBook book = freshBook(0, 0, 0);
    Inventory inv(16), hold(32);
    ledger::Boarding receipt;
    auto v = ledger::beginBoarding(f, book, inv, hold, []() { return true; }, receipt);
    CHECK(v == LedgerVerdict::Applied, "roundtrip reduce beginBoarding");
    f.age = 0.38;
    auto x = ledger::settleLeg(f, book, inv, hold, "boarded", &receipt, true, []() { return true; });
    CHECK(x == LedgerVerdict::Applied && book.settled == "boarded", "roundtrip reduceMotion boarded");
  }

  std::fprintf(stderr, "SORTIE247_CPU_PASS checks=%d\n", ck_);
  if (fails) { std::fprintf(stderr, "SORTIE247_CPU_FAIL fails=%d\n", fails); return 1; }
  return 0;
}

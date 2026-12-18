#include "bench174_support.hpp"
#include "../src/morph_sequence.hpp"
#include <zlib.h>
using Op88=cargo::Operation;
static int ck245n_ = 0;
#define ck245(cond, msg) do { ++ck245n_; if (!(cond)) throw std::runtime_error(std::string("245: ") + msg); } while (0)

namespace {
struct HitBus {
  std::vector<std::pair<std::string, double>> hits;
  void play(const char* id, double level, double) { hits.emplace_back(id, level); }
};
} // namespace

// Borra "<key>" de cualquier objeto JSON (recursivo); los formatos legados carecen de la clave.
static std::string stripKeyEnvelope(const std::string& raw, const std::string& key);
static void walkStrings(web::Json& v, const std::string& key);
static void dropKey(web::Json& v, const std::string& key) {
  if (v.type == web::Json::Object) {
    std::vector<std::u16string> nk; std::vector<web::Json> nv;
    for (size_t i = 0; i < v.keys.size(); ++i) {
      if (v.keys[i] == web::u16(key)) continue;
      nk.push_back(std::move(v.keys[i])); nv.push_back(std::move(v.values[i]));
    }
    v.keys = std::move(nk); v.values = std::move(nv);
  }
  for (auto& child : v.values) dropKey(child, key);
}
// Sólo se tocan cadenas que de verdad llevan la clave: son sobres VY-* embuchados
// (p. ej. el yard session del estado), no archivos VY-NATIVE ni texto corriente.
static std::string maybeStrip(const std::string& s, const std::string& key);
static std::string stripKeyEnvelope(const std::string& raw, const std::string& key) {
  auto nl1 = raw.find('\n');
  auto nl2 = raw.find('\n', nl1 + 1);
  auto nl3 = raw.find('\n', nl2 + 1);
  std::string head = raw.substr(0, nl1 + 1), inner = raw.substr(nl3 + 1);
  web::Parser parser{inner};
  auto j = parser.parse();
  dropKey(j, key);
  walkStrings(j, key);   // niveles anidados (sobre → JSON → sobre → ...)
  std::string body2 = web::stringify(j);
  return head + std::to_string(body2.size()) + "\n" +
    std::to_string(::crc32(0, reinterpret_cast<const Bytef*>(body2.data()), uInt(body2.size()))) + "\n" + body2;
}
// Sólo se tocan cadenas que de verdad llevan la clave: son sobres VY-* embuchados
// (p. ej. el yard session del estado), no archivos VY-NATIVE ni texto corriente.
static std::string maybeStrip(const std::string& s, const std::string& key) {
  if (s.rfind("VY-", 0) != 0 || s.find(key) == std::string::npos) return s;
  try { return stripKeyEnvelope(s, key); } catch (...) { return s; }
}
static void walkStrings(web::Json& v, const std::string& key) {
  if (v.type == web::Json::String) { v.string = web::u16(maybeStrip(web::narrow(v.string), key)); return; }
  if (v.type == web::Json::Object || v.type == web::Json::Array)
    for (auto& child : v.values) walkStrings(child, key);
}

int main() {
  try {
    // ---- Modelo puro --------------------------------------------------
    {
      alcaudon::Record def;
      ck245(!def.issued && !def.installed && def.hull == alcaudon::HULL && def.shield == alcaudon::SHIELD,
            "default record is a not-issued AC-01 with 100/50");
      auto back = alcaudon::record(alcaudon::json(def));
      ck245(!back.issued && !back.installed && back.hull == alcaudon::HULL && back.shield == alcaudon::SHIELD &&
                back.delay == 0 && back.laser == 0 && back.missiles == 0,
            "default record JSON roundtrip");
      alcaudon::Record fitted{true, true, 71.5, 34, 5., 18, 3};
      auto back2 = alcaudon::record(alcaudon::json(fitted));
      ck245(back2.issued && back2.installed && back2.hull == 71.5 && back2.shield == 34 && back2.delay == 5 &&
                back2.laser == 18 && back2.missiles == 3,
            "installed record JSON roundtrip");
      alcaudon::Record spent{true, true, 100, 50, 0, 0, 0};
      auto back3 = alcaudon::record(alcaudon::json(spent));
      ck245(back3.installed && back3.laser == 0 && back3.missiles == 0, "spent dotation roundtrip");
      catalog::J rawIssued = catalog::object();
      catalog::put(rawIssued, "v", catalog::json(1));
      catalog::put(rawIssued, "issued", catalog::json(true));
      catalog::put(rawIssued, "installed", catalog::json(false));
      catalog::put(rawIssued, "hull", catalog::json(100));
      catalog::put(rawIssued, "shield", catalog::json(50));
      catalog::put(rawIssued, "delay", catalog::json(0));
      catalog::put(rawIssued, "laser", catalog::json(77));
      catalog::put(rawIssued, "missiles", catalog::json(9));
      auto back4 = alcaudon::record(rawIssued);
      ck245(back4.issued && !back4.installed && back4.laser == 0 && back4.missiles == 0,
            "uninstalled slot drops stored laser/missiles on read");
      catalog::J rawBad = catalog::object();
      catalog::put(rawBad, "v", catalog::json(1));
      catalog::put(rawBad, "issued", catalog::json(true));
      catalog::put(rawBad, "installed", catalog::json(true));
      catalog::put(rawBad, "hull", catalog::json(-40));
      catalog::put(rawBad, "shield", catalog::json(9999));
      catalog::put(rawBad, "delay", catalog::json(-3));
      catalog::put(rawBad, "laser", catalog::json(1e30));
      catalog::put(rawBad, "missiles", catalog::json(-1));
      auto back5 = alcaudon::record(rawBad);
      ck245(back5.hull == 0 && back5.shield == alcaudon::SHIELD && back5.delay == 0 && back5.laser == alcaudon::LASER &&
                back5.missiles == 0,
            "hostile raw clamps to bounds");
      {
        alcaudon::Record a{true, true, 100, 50, 0, 18, 3};
        ck245(alcaudon::shipHit(a, 30) == 30 && a.shield == 20 && a.hull == 100 && a.delay == alcaudon::SHIELD_DELAY,
              "shipHit absorbed by shield");
        alcaudon::Record b2{true, true, 100, 50, 0, 18, 3};
        ck245(alcaudon::shipHit(b2, 80) == 80 && b2.shield == 0 && b2.hull == 70, "shipHit spills into hull");
        alcaudon::Record c2{true, true, 100, 50, 0, 18, 3};
        ck245(alcaudon::shipHit(c2, 1000) == 150 && c2.hull == 0 && c2.shield == 0, "shipHit caps at total pool");
        alcaudon::Record d2{true, true, 0, 50, 0, 18, 3};
        ck245(alcaudon::shipHit(d2, 5) == 0, "shipHit on destroyed module is inert");
      }
      alcaudon::Record b{true, true, 100, 20, 4.5, 18, 3};
      alcaudon::stepShipShield(b, 1.0);
      ck245(b.delay == 3.5 && b.shield == 20, "shield regen waits for delay");
      alcaudon::stepShipShield(b, 10.0);
      ck245(b.delay == 0 && b.shield == alcaudon::SHIELD, "shield regen clamped at 50");
      ck245(alcaudon::progress(0) == 0 && alcaudon::progress(alcaudon::RIG_TIME * 2) == 1, "progress clamps 0..1");
      ck245(alcaudon::spin(0) == 0 && std::abs(alcaudon::spin(alcaudon::RIG_TIME) - 4 * 3.141592653589793) < 1e-12,
            "spin sweeps exactly two revolutions");
      ck245(alcaudon::skipAllowed(true, 0.3) && !alcaudon::skipAllowed(true, 0.2) && !alcaudon::skipAllowed(false, 1.0),
            "skip needs rigSeen and age>0.25");
      HitBus bus;
      alcaudon::morphBeat(bus, 0.0, alcaudon::RIG_TIME);
      ck245(bus.hits.size() == 4 && bus.hits[0].first == "morphWings" && bus.hits[1].first == "morphDrum" &&
                bus.hits[2].first == "morphRail" && bus.hits[3].first == "morphLock",
            "morph beats fire in upstream order");
      ck245(bus.hits[0].second == 0.82 && bus.hits[3].second == 0.88, "morph beat levels verbatim");
      HitBus bus2;
      alcaudon::morphBeat(bus2, 0.8, 1.0);
      ck245(bus2.hits.size() == 1 && bus2.hits[0].first == "morphWings", "morph slow frame crosses one beat");
      HitBus bus3;
      alcaudon::morphBeat(bus3, 1.0, 1.6);
      ck245(bus3.hits.empty(), "no beat without crossing");
      HitBus bus4;
      alcaudon::morphBeat(bus4, 3.0, alcaudon::RIG_TIME);
      ck245(bus4.hits.size() == 1 && bus4.hits[0].first == "morphLock", "morph lock at 88.5%");
      HitBus bus5;
      alcaudon::morphSkip(bus5);
      ck245(bus5.hits.size() == 1 && bus5.hits[0].first == "morphLock" && bus5.hits[0].second == alcaudon::SKIP_LEVEL,
            "skip plays morphLock at 0.72");
    }
    // ---- Compra y rechazos sobre el owner de campaña puro -------------
    {
      supply::State s;
      s.work.credits = 200;
      s.ctx = {true, "M-01", "coreCradle", "shipyard", "shrike", 0, 0, 12345u, false, false, false, false, false};
      s.eva.slots[0] = {13, 10, false};
      s.eva.slots[1] = {12, 10, false};
      ck245(supply::buyAlcaudon(s).empty(), "245 paid fixture buy");
      ck245(s.eva.count(alcaudon::AC_ITEM) == 1 && s.work.credits == 180, "245 debit 20CR and module to pack");
      ck245(s.alcaudon.issued && !s.alcaudon.installed, "245 buy marks issued, not installed");
      bool favorite = false;
      for (auto& q : s.eva.slots) if (q && q.id == alcaudon::AC_ITEM) favorite = q.favorite;
      ck245(!favorite, "245 bought module stack is not auto-favorited (upstream add protect semantics)");
      ck245(supply::buyAlcaudon(s) == "acIssued", "245 second buy refused");
      auto bench245 = [] {
        supply::State q;
        q.work.credits = 200;
        q.ctx = {true, "M-01", "coreCradle", "shipyard", "shrike", 0, 0, 12345u, false, false, false, false, false};
        q.eva.slots[0] = {13, 10, false};
        q.eva.slots[1] = {12, 10, false};
        return q;
      };
      {
        auto poor = bench245();
        poor.work.credits = 10;
        ck245(supply::buyAlcaudon(poor) == "acShort", "245 poor funds refused");
      }
      {
        auto noIron = bench245();
        noIron.eva.slots[0] = {13, 5, false};
        ck245(supply::buyAlcaudon(noIron) == "acShort", "245 short iron refused");
      }
      {
        auto reactorPage = bench245();
        reactorPage.ctx.page = "reactor";
        ck245(supply::buyAlcaudon(reactorPage) == "acAtBench", "245 reactor page refused");
      }
      {
        auto wrongRoom = bench245();
        wrongRoom.ctx.node = "M-02";
        ck245(supply::buyAlcaudon(wrongRoom) == "acAtBench", "245 wrong room refused");
      }
      {
        auto still = bench245();
        still.ctx.walk = false;
        ck245(supply::buyAlcaudon(still) == "acAtBench", "245 not walking refused");
      }
      {
        auto invOpen = bench245();
        invOpen.ctx.invOpen = true;
        ck245(supply::buyAlcaudon(invOpen) == "acAtBench", "245 open inventory refused");
      }
      // mochila llena: débito calculado sobre candidato, sin espacio para el módulo
      supply::State full = bench245();
      int fi = 0;
      for (auto& q : full.eva.slots) { q = ItemStack{fi++ % 2 ? 12 : 13, 64, false}; }
      ck245(supply::buyAlcaudon(full) == "acFull", "245 full-pack refused with acFull");
      ck245(full.work.credits == 200 && !full.alcaudon.issued, "245 full-pack refusal leaves economy untouched");
    }
    // ---- Owner real: estación → banco → partida → cabina → persistencia --
    {
      auto j = station174();
      Adapter88 walk{*j};
      enter(walk, "M-01");
      ck245(j->shipyardPage(true), "245 AC-01 tab selected");
      ck245(j->buyAlcaudon().empty(), "245 actual paid M-01 buy");
      ck245(j->evaStock().count(alcaudon::AC_ITEM) == 1, "245 pack holds the module");
      int slot = -1;
      for (int i = 0; i < 16; ++i)
        if (j->evaStock().slots[size_t(i)] && j->evaStock().slots[size_t(i)].id == alcaudon::AC_ITEM) slot = i;
      ck245(slot >= 0, "245 module slot located");
      ck245(j->alcaudonReason(slot) == "service", "245 install refused while yard bench open");
      {
        auto before = Ar88::encode(*j);
        auto d = B174::project(*j);
        ck245(d.view == V174::Shrike, "245 bench projects Shrike view after AC tab");
        ck245(d.ac.issued && !d.ac.installed, "245 projection shows issued module");
        ck245(!d.confirm, "245 acquired module cannot be bought again");
        ck245(Ar88::encode(*j) == before, "245 projection byte-pure");
        ck245(j->shipyardPage(false), "245 switch back to reactor page");
        auto d3 = B174::project(*j);
        ck245(d3.view == V174::Core, "245 reactor page restored");
        ck245(Ar88::encode(*j) == before, "245 page toggle not serialized");
        ck245(j->shipyardPage(true), "245 shrike page again");
      }
      enter(walk, "D0");
      ck245(j->alcaudonReason(slot) == "acCabin", "245 install refused while walking on deck");
      release(walk);
      ck245(j->acceptDeparture() && j->beginReturn(), "245 settled paid Return");
      j->stepFlight(1); j->stepFlight(1);
      ck245(j->orbit() && j->primary(), "245 braking to fit core in stable cabin");
      for (int n = 0; n < 4000 && !j->returning().trajectory().ship().seated(); ++n) j->stepFlight(.025);
      for (int n = 0; n < 100 && !j->returning().cabinReady(); ++n) j->stepFlight(.025);
      ck245(j->returning().cabinReady(), "245 landed cabin ready");
      ck245(!j->evaStock().slots[size_t(slot)].favorite, "245 freshly bought module is not favorite");
      ck245(j->cargoChange(Op88::FavoriteEva, slot, 1).changed, "245 favorite through real cargo path");
      ck245(j->alcaudonReason(slot) == "acUnstar", "245 favorite blocks install until unmarked");
      ck245(j->cargoChange(Op88::FavoriteEva, slot, 1).changed, "245 unstar through real cargo path");
      ck245(j->alcaudonReason(slot) == "", "245 install permitted in cabin");
      auto chg = j->alcaudonChange(slot);
      ck245(chg.changed && chg.n == 1, "245 cabin install publishes module");
      auto& rec = j->returning().resources().state().alcaudon;
      ck245(rec.installed && rec.laser == alcaudon::FIRST_LASER && rec.missiles == alcaudon::FIRST_MISSILES,
            "245 installed record carries 18 laser / 3 missiles");
      ck245(j->alcaudonReason(slot) == "acFitted", "245 second install refused");
      ck245(j->evaStock().count(alcaudon::AC_ITEM) == 0, "245 module consumed from pack");
      auto bytes = Ar88::encode(*j);
      auto restored = Ar88::decode(bytes);
      ck245(restored && Ar88::encode(*restored) == bytes, "245 full archive roundtrip with AC-01 installed");
      // ---- Guardado legado (sin clave alcaudon) carga con el módulo ausente -
      {
        auto nl1 = bytes.find('\n');
        auto nl2 = bytes.find('\n', nl1 + 1);
        auto nl3 = bytes.find('\n', nl2 + 1);
        std::string header = bytes.substr(0, nl1 + 1), body = bytes.substr(nl3 + 1);
        web::Parser parser{body};
        auto parsed = parser.parse();
        dropKey(parsed, "alcaudon");
        walkStrings(parsed, "alcaudon");
        std::string body2 = web::stringify(parsed);
        std::string legacyRaw = header + std::to_string(body2.size()) + "\n" +
          std::to_string(::crc32(0, reinterpret_cast<const Bytef*>(body2.data()), uInt(body2.size()))) + "\n" + body2;
        auto legacy = Ar88::decode(legacyRaw);
        ck245(legacy, "245 legacy archive without alcaudon decodes");
        ck245(!legacy->returning().resources().state().alcaudon.issued &&
                  !legacy->returning().resources().state().alcaudon.installed,
              "245 legacy archive loads with a fresh, never-issued record");
      }
    }
    // ---- Morph: rig y cue sheet CPU puros (sin sorteo todavía) -----------
    ck245(alcaudon::RIG_TIME == 3.6 && alcaudon::MORPH_BEATS.size() == 4, "245 rig constants present");
    ck245(std::string(alcaudon::SEAL_BEAT.id) == "morphSeal" && std::string(alcaudon::FOLD_BEAT.id) == "morphFold",
          "245 seal/fold beats named verbatim");
    std::cout << "ALCAUDON245_CPU_PASS checks=" << ck245n_ << "\n";
    return 0;
  } catch (const std::exception& e) {
    std::cerr << "ALCAUDON245_CPU_FAIL " << e.what() << "\n";
    return 1;
  }
}

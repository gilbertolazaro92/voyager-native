// fort278 — oráculo 1x1 de la fortaleza/F0 (fort_inside.js) y del bloqueo orbital
// (blockade.js) contra el JS 1.8.4 real, más fortress.js/fort_ground.js.
// Vectores volcados por node desde el tag v1.8.4 (ver rounds/000278-*.json).
// También: forceFire (screw::Unit), cuota de superficie y el ciclo completo
// abrir/tomar/cerrar de un cofre F0 con persistencia parcial (nativo).
#include "fortress_inside.hpp"
#include "blockade.hpp"
#include "screw_unit.hpp"
#include "star_system.hpp"
#include "expedition_field.hpp"
#include "fort278_vectors.hpp"
#include <cmath>
#include <iostream>
using namespace vy;
using J = catalog::J;
namespace f = vy::fort;
namespace bl = vy::blockade;
static long checks = 0;
static std::string where;
static void ck(bool b, const std::string &s) { ++checks; if (!b) throw std::runtime_error(where + ": " + s); }
static J decode(J v);
static void sameImpl(const J &a, const J &b, const std::string &path = "");
static void same(const J &a, const J &b, const std::string &path = "") { sameImpl(decode(a), decode(b), path); }
static void sameImpl(const J &a, const J &b, const std::string &path) {
  ck(a.type == b.type, path + " type");
  if (a.type == J::Object) {
    ck(a.keys.size() == b.keys.size(), path + " key count");
    for (size_t i = 0; i < a.keys.size(); ++i) { ck(b.has(a.keys[i]), path + " missing " + web::narrow(a.keys[i])); sameImpl(a.values[i], b.get(a.keys[i]), path + "/" + web::narrow(a.keys[i])); }
  } else if (a.type == J::Array) {
    ck(a.values.size() == b.values.size(), path + " array length");
    for (size_t i = 0; i < a.values.size(); ++i) sameImpl(a.values[i], b.values[i], path + "/" + std::to_string(i));
  } else if (a.type == J::String) {
    ck(a.string == b.string, path + " text: " + web::narrow(a.string) + " != " + web::narrow(b.string));
  } else if (a.type == J::Bool) {
    ck(a.boolean == b.boolean, path + " bool");
  } else if (a.type == J::Number) {
    if (std::isnan(a.number) || std::isnan(b.number)) { ck(std::isnan(a.number) && std::isnan(b.number), path + " NaN"); return; }
    if (std::isinf(a.number) || std::isinf(b.number)) { ck(a.number == b.number, path + " inf"); return; }
    double d = std::abs(a.number - b.number);
    ck(std::isfinite(d) && d < 2e-8, path + " number " + std::to_string(a.number) + " != " + std::to_string(b.number));
    if (std::floor(b.number) == b.number) ck(a.number == b.number, path + " integer");
  }
}
static J parse(const char *s) { return web::Parser{s}.parse(); }
// Decodifica las sentinelas numéricas del volcado ($NaN$/$Inf$/$-Inf$ -> números reales).
static J decode(J v) {
  if (v.type == J::String) {
    auto s = web::narrow(v.string);
    if (s == "$NaN$") return catalog::json(NAN);
    if (s == "$Inf$") return catalog::json(INFINITY);
    if (s == "$-Inf$") return catalog::json(-INFINITY);
    return v;
  }
  if (v.type == J::Array) { for (auto &x : v.values) x = decode(x); return v; }
  if (v.type == J::Object) { for (auto &x : v.values) x = decode(x); return v; }
  return v;
}
static std::optional<catalog::Station> defFromJ(const J &dj) {
  if (dj.type == J::Null) return {};
  catalog::Station st;
  st.fortress = dj.get(u"fortress").truth();
  auto seedJ = dj.get(u"seed");
  st.seed = seedJ.type == J::Number && std::isfinite(seedJ.number) ? uint32js(seedJ.number) : 0;
  for (auto &v : dj.get(u"rooms").values) if (v.type == J::String) st.rooms.push_back(web::narrow(v.string));
  auto &nodes = dj.get(u"nodes");
  if (nodes.type == J::Object) for (size_t i = 0; i < nodes.keys.size(); ++i) {
    auto &nv = nodes.values[i];
    catalog::Node nd; nd.id = web::narrow(nodes.keys[i]);
    nd.width = nv.get(u"width").type == J::Number ? int(nv.get(u"width").number) : 0;
    nd.height = nv.get(u"height").type == J::Number ? int(nv.get(u"height").number) : 0;
    for (auto &a : nv.get(u"anchors").values) { catalog::Anchor z; z.kind = a.get(u"kind").type == J::String ? web::narrow(a.get(u"kind").string) : ""; z.x = a.get(u"x").type == J::Number ? int(a.get(u"x").number) : 0; nd.anchors.push_back(z); }
    st.nodes.push_back(nd);
  }
  return st;
}
static J toJGuards(const std::optional<f::Guards> &g) {
  if (!g) return J{};
  auto j = catalog::object(), a = catalog::object();
  catalog::put(j, "v", catalog::json(1));
  for (auto &s : g->guards) { auto k = catalog::object(); catalog::put(k, "room", catalog::json(s.room)); catalog::put(k, "kind", catalog::json(s.kind)); catalog::put(k, "max", catalog::json(double(s.max))); catalog::put(k, "hp", catalog::json(double(s.hp))); catalog::put(k, "n", catalog::json(double(s.n))); a.put(web::u16(s.room), k); }
  catalog::put(j, "guards", a); catalog::put(j, "roll", catalog::json(g->roll)); return j;
}
static J toJBox(const f::Box &c, bool placed) {
  auto j = catalog::object();
  catalog::put(j, "key", catalog::json(c.key)); catalog::put(j, "material", catalog::json(c.material));
  catalog::put(j, "n", catalog::json(double(c.n))); catalog::put(j, "rare", catalog::json(c.rare)); catalog::put(j, "m", catalog::json(double(c.m)));
  if (placed) { catalog::put(j, "ix", catalog::json(c.ix)); catalog::put(j, "room", catalog::json(c.room)); catalog::put(j, "x", catalog::json(c.x)); }
  return j;
}
static J toJChests(const std::optional<std::vector<f::Box>> &g) {
  if (!g) return J{};
  auto j = catalog::array(); for (auto &c : *g) j.values.push_back(toJBox(c, true)); return j;
}
static J toJDrop(const f::FloorLoot &c) {
  auto j = catalog::object();
  catalog::put(j, "key", catalog::json(c.key)); catalog::put(j, "kind", catalog::json(c.kind));
  catalog::put(j, "n", catalog::json(double(c.n))); catalog::put(j, "x", catalog::json(c.x));
  catalog::put(j, "y", catalog::json(c.y)); catalog::put(j, "vy", catalog::json(c.vy)); return j;
}
static J toJPlan(const std::optional<bl::Plan> &p) {
  if (!p) return J{};
  auto j = catalog::object(), ph = catalog::array();
  catalog::put(j, "v", catalog::json(1)); catalog::put(j, "body", catalog::json(p->body));
  for (int i = 0; i < 3; ++i) { auto o = catalog::object(); catalog::put(o, "key", catalog::json(bl::PHASES[i].key)); catalog::put(o, "foe", catalog::json(bl::PHASES[i].foe)); catalog::put(o, "count", catalog::json(double(p->counts.at(i)))); ph.values.push_back(o); }
  catalog::put(j, "phases", ph); catalog::put(j, "total", catalog::json(double(p->total))); return j;
}
static void sameStrVec(const std::vector<std::string> &a, const J &b) {
  auto j = catalog::array(); for (auto &s : a) j.values.push_back(catalog::json(s)); same(j, b);
}
static void sameNumVec(const std::vector<double> &a, const J &b) {
  auto j = catalog::array(); for (double v : a) j.values.push_back(catalog::json(v)); same(j, b);
}
static void sameStr(const std::string &a, const J &b) { ck(web::u16(a) == b.string, "string: " + a + " != " + web::narrow(b.string)); }
static uint32_t sysOf(const J &c) {
  auto &s = c.get(u"sys");
  if (s.type == J::String) return 0; // $undef$
  return s.type == J::Number && std::isfinite(s.number) ? uint32js(s.number) : 0;
}
int main() {
  try {
    long cases = 0;
    // policies
    for (auto *raw : kFort278Policies) {
      auto c = parse(raw); where = "policies#" + std::to_string(cases);
      auto body = decode(c.get(u"body"));
      ck(f::guardCount(body) == int(c.get(u"expectCount").number), "guardCount");
      ck(f::fortSeed(body, sysOf(c)) == uint32_t(uint64_t(c.get(u"expectSeed").number)), "fortSeed");
      ck(f::fortOf(body) == c.get(u"expectFort").boolean, "fortOf");
      for (auto &h : c.get(u"hpCases").values) {
        auto n = decode(h.get(u"n"));
        ck(f::safeHp(n, h.get(u"max").number) == h.get(u"expect").number, "safeHp");
      }
      ++cases;
    }
    // plans
    for (auto *raw : kFort278Plans) {
      auto c = parse(raw); where = "plans#" + std::to_string(cases);
      auto def = defFromJ(c.get(u"def")); auto body = decode(c.get(u"body"));
      const catalog::Station *dp = def ? &*def : nullptr;
      sameStrVec(f::fortGuardRooms(dp), c.get(u"expectRooms"));
      same(toJGuards(f::fortGuards(dp, body)), c.get(u"expectGuards"));
      same(toJChests(f::fortChests(dp, body)), c.get(u"expectChests"));
      same(toJBox(f::fortBox(dp, body, decode(c.get(u"boxIx"))), false), c.get(u"expectBox"));
      ++cases;
    }
    // drops (room/index/x sin decodificar sentinelas de texto: $undef$ lo interpreta el header;
    // $NaN$ como cadena no es número finito, igual que NaN en el JS para x/isInteger)
    for (auto *raw : kFort278Drops) {
      auto c = parse(raw); where = "drops#" + std::to_string(cases);
      auto def = defFromJ(c.get(u"def")); auto body = decode(c.get(u"body"));
      const catalog::Station *dp = def ? &*def : nullptr;
      same(toJDrop(f::rollFortLoot(dp, body, c.get(u"room"), c.get(u"index"), c.get(u"x"))), c.get(u"expect"));
      ++cases;
    }
    // records
    for (auto *raw : kFort278Records) {
      auto c = parse(raw); where = "records#" + std::to_string(cases);
      auto def = defFromJ(c.get(u"def")); auto record = decode(c.get(u"record"));
      auto bodyId = web::narrow(c.get(u"body").string);
      const catalog::Station *dp = def ? &*def : nullptr;
      sameStrVec(f::cleanedRooms(record, bodyId, dp), c.get(u"expectCleaned"));
      sameStrVec(f::cleanedRooms(record, bodyId, nullptr), c.get(u"expectCleanedNoDef"));
      sameNumVec(f::openedBoxes(record, bodyId, 4), c.get(u"opened4"));
      sameNumVec(f::openedBoxes(record, bodyId, 64), c.get(u"opened64"));
      ck(f::fortCleared(record, bodyId, dp) == c.get(u"expectCleared").boolean, "fortCleared");
      sameStr(f::fortLine(record, bodyId, dp, false), c.get(u"lineEs"));
      sameStr(f::fortLine(record, bodyId, dp, true), c.get(u"lineEn"));
      same(f::passcodeAnswers(record, bodyId, dp), c.get(u"expectAnswers"));
      ++cases;
    }
    // marks
    for (auto *raw : kFort278Marks) {
      auto c = parse(raw); where = "marks#" + std::to_string(cases);
      auto record = decode(c.get(u"record")); auto bodyId = web::narrow(c.get(u"body").string);
      same(f::markInside(record, bodyId, decode(c.get(u"patch"))), c.get(u"expect"));
      ++cases;
    }
    // loot
    for (auto *raw : kFort278Loot) {
      auto c = parse(raw); where = "loot#" + std::to_string(cases);
      auto def = defFromJ(c.get(u"def")); auto record = decode(c.get(u"record"));
      auto src = decode(c.get(u"src")); auto bodyId = web::narrow(c.get(u"body").string);
      const catalog::Station *dp = def ? &*def : nullptr;
      auto rec2 = catalog::object(); auto inside2 = catalog::object(); catalog::put(inside2, "loot", src);
      auto perBody = catalog::object(); catalog::put(perBody, "inside", inside2); rec2.put(web::u16(bodyId), perBody);
      same(f::safeFortLoot(src, dp), c.get(u"expectSafe"));
      same(f::saveFortLoot(record, bodyId, src, dp), c.get(u"expectSaved"));
      same(f::fortLootOf(record, bodyId, dp), c.get(u"expectFromRecord"));
      (void)rec2;
      ++cases;
    }
    // guardHp
    for (auto *raw : kFort278GuardHp) {
      auto c = parse(raw); where = "guardHp#" + std::to_string(cases);
      auto def = defFromJ(c.get(u"def")); auto body = decode(c.get(u"body"));
      auto record = decode(c.get(u"record")); auto src = decode(c.get(u"src"));
      auto bodyId = web::narrow(c.get(u"bodyId").string);
      const catalog::Station *dp = def ? &*def : nullptr;
      same(f::cleanFortGuardHpJ(src, dp, body), c.get(u"expectClean"));
      same(f::fortGuardHealthOf(record, bodyId, dp, body), c.get(u"expectFromRecord"));
      same(f::saveFortGuardHealth(record, bodyId, src, dp, body), c.get(u"expectSaved"));
      ++cases;
    }
    // boxRem
    for (auto *raw : kFort278BoxRem) {
      auto c = parse(raw); where = "boxRem#" + std::to_string(cases);
      auto record = decode(c.get(u"record")); auto bodyId = web::narrow(c.get(u"body").string);
      double ix = c.get(u"ix").number;
      auto rem = f::fortBoxRemaining(record, bodyId, ix);
      if (c.get(u"expect").type == J::Null) ck(!rem, "fortBoxRemaining null");
      else { ck(rem.has_value(), "fortBoxRemaining present"); same(*rem, c.get(u"expect")); }
      same(f::saveFortBoxRemaining(record, bodyId, ix, decode(c.get(u"left"))), c.get(u"expectSaved"));
      ++cases;
    }
    // board
    for (auto *raw : kFort278Board) {
      auto c = parse(raw); where = "board#" + std::to_string(cases);
      auto &s = c.get(u"s");
      f::BoardFlags fl;
      fl.plan = c.get(u"plan").truth(); fl.canLandNow = c.get(u"canLandNow").truth();
      auto &ship = s.get(u"ship");
      fl.ship = ship.type == J::Object; fl.space = fl.ship && ship.get(u"state").is("space");
      fl.yard = s.get(u"yard").truth(); fl.travel = s.get(u"viaje").truth(); fl.air = s.get(u"air").truth();
      fl.paused = s.get(u"paused").truth(); fl.invOpen = s.get(u"invOpen").truth(); fl.mapOpen = s.get(u"mapaAbierto").truth();
      ck(f::canBoardFort(fl) == c.get(u"expect").boolean, "canBoardFort");
      ++cases;
    }
    // blockade
    for (auto *raw : kFort278Blockade) {
      auto c = parse(raw); where = "blockade#" + std::to_string(cases);
      auto body = decode(c.get(u"body")); auto record = decode(c.get(u"record"));
      uint32_t sys = uint32js(c.get(u"sys").number);
      auto plan = bl::blockadePlan(body, sys);
      same(toJPlan(plan), c.get(u"expectPlan"));
      auto bodyId = vestiges::stringValue(f::jget(body, "id"));
      sameStrVec(bl::clearedPhases(record, bodyId), c.get(u"expectCleared"));
      auto nxt = bl::nextPhase(record, plan);
      if (c.get(u"expectNext").type == J::Null) ck(!nxt, "nextPhase null");
      else ck(nxt && nxt->key == std::string(c.get(u"expectNext").string.begin(), c.get(u"expectNext").string.end()) || (nxt && web::u16(nxt->key) == c.get(u"expectNext").string), "nextPhase");
      ck(bl::canLand(record, plan) == c.get(u"expectCanLand").boolean, "canLand");
      sameStr(bl::blockadeLine(record, plan, false), c.get(u"lineEs"));
      sameStr(bl::blockadeLine(record, plan, true), c.get(u"lineEn"));
      same(bl::markPhase(record, plan, web::narrow(c.get(u"markKey").string)), c.get(u"expectMarked"));
      ++cases;
    }
    // assign (fortress.js)
    for (auto *raw : kFort278Assign) {
      auto c = parse(raw); where = "assign#" + std::to_string(cases);
      std::vector<catalog::Celestial> bodies;
      for (auto &b : c.get(u"bodies").values) { catalog::Celestial ce; ce.id = web::narrow(b.get(u"id").string); ce.kind = web::narrow(b.get(u"kind").string); bodies.push_back(ce); }
      auto out = catalog::assignFortress(bodies, web::narrow(c.get(u"inicio").string), uint32js(c.get(u"seed").number));
      sameStrVec(out, c.get(u"expect"));
      for (size_t i = 0; i < bodies.size(); ++i) ck(bodies[i].fortress.value_or(false) == c.get(u"expectFlags").values[i].boolean, "assign flags");
      ++cases;
    }
    // quota (fort_ground.js)
    for (auto *raw : kFort278Quota) {
      auto c = parse(raw); where = "quota#" + std::to_string(cases);
      bool fort = c.get(u"fortress").boolean;
      auto baseJ = decode(c.get(u"base"));
      int base = 0;
      if (baseJ.type == J::Number && std::isfinite(baseJ.number)) base = int(std::trunc(baseJ.number));
      auto zoneJ = c.get(u"zone");
      std::string zone = zoneJ.type == J::String ? web::narrow(zoneJ.string) : "";
      ck(field::fortQuota(fort, zone, base) == int(c.get(u"expectQuota").number), "fortQuota");
      ck(field::fortSiteBudget(fort, base) == int(c.get(u"expectBudget").number), "fortSiteBudget");
      sameStr(field::fortGroundLine(fort, false), c.get(u"lineEs"));
      sameStr(field::fortGroundLine(fort, true), c.get(u"lineEn"));
      ++cases;
    }
    // forceFire (screw::Unit) + nativos de cofre/stepFort
    where = "native";
    {
      screw::Unit u;
      ck(!u.fire() && !u.forceFire() == false, "forceFire cambia desde broca");
      ck(u.fire() && u.waitRelease(), "forceFire aplica fuego e interrumpe");
      u.release();
      ck(!u.forceFire() && u.fire() && !u.waitRelease(), "forceFire sin cambio no interrumpe");
    }
    {
      auto def = catalog::makeFortress(42, "P0", "TEST", 4);
      f::Visit y; y.def = &def;
      y.body = catalog::object(); catalog::put(y.body, "id", catalog::json("P0"));
      auto chests = f::fortChests(&def, y.body);
      ck(chests && !chests->empty(), "makeFortress tiene cofres");
      auto c0 = (*chests)[0];
      y.node = c0.room; y.walk = true; y.stage = "walk";
      J progress = catalog::object();
      std::optional<f::OpenBox> live; f::BoxModal modal; watchroom::Events ev;
      ck(f::openFortBox(y, c0.ix, progress, live, modal, ev), "openFortBox fresco");
      ck(live && live->left.size() == 2 && !live->left[0].ac && live->left[0].id == c0.material && live->left[0].n == c0.n
         && live->left[1].id == c0.rare && live->left[1].n == c0.m, "contenido de materiales 1.8.4");
      auto bag = chests::loadBag(catalog::object(), 16);
      f::Ammo ammo;
      int got = f::takeFort(y, live, modal, bag, ammo, progress, 1);
      ck(got == 1, "takeFort parcial");
      auto rem = f::fortBoxRemaining(progress, "P0", c0.ix);
      ck(rem.has_value(), "restante parcial persistido");
      if (c0.n > 1) ck(rem->values.size() == 2 && int(rem->values[0].get(u"n").number) == c0.n - 1, "parcial conserva el resto");
      else ck(rem->values.size() == 1, "parcial conserva la pila rara");
      std::optional<f::OpenBox> live2; f::BoxModal modal2;
      ck(f::openFortBox(y, c0.ix, progress, live2, modal2, ev), "reabrir devuelve el restante");
      ck(live2 && live && live2->left.size() == live->left.size(), "restante reabierto");
      // drenar
      int guard = 0;
      while (live && !live->left.empty() && guard++ < 50) f::takeFort(y, live, modal, bag, ammo, progress, 99);
      ck(live && live->done, "cofre drenado");
      auto opened = f::openedBoxes(progress, "P0", 64);
      ck(std::find(opened.begin(), opened.end(), c0.ix) != opened.end(), "cofre marcado abierto");
      ck(!f::fortBoxRemaining(progress, "P0", c0.ix), "sin restante tras drenar");
      std::optional<f::OpenBox> live3; f::BoxModal modal3;
      ck(!f::openFortBox(y, c0.ix, progress, live3, modal3, ev), "cofre abierto no reabre");
      // migración legada: munición -> material (visita nueva: registro local limpio)
      y.progresoRecord = catalog::object();
      auto pj = parse(("{\"P0\":{\"inside\":{\"boxLoot\":{\"" + std::to_string(int(c0.ix)) + "\":[{\"id\":\"laser\",\"n\":5,\"ac\":true},{\"id\":\"iron\",\"n\":2,\"ac\":false}]}}}}").c_str());
      J progress2 = pj;
      std::optional<f::OpenBox> live4; f::BoxModal modal4;
      ck(f::openFortBox(y, c0.ix, progress2, live4, modal4, ev), "openFortBox con legado");
      ck(live4 && live4->left.size() == 2 && live4->left[0].id == c0.material && live4->left[0].n == 5 && !live4->left[0].ac, "migración laser->material");
      auto rem2 = f::fortBoxRemaining(progress2, "P0", c0.ix);
      ck(rem2 && rem2->values.size() == 2 && rem2->values[0].get(u"ac").boolean == false, "migración persistida");
      // dt inválido: rechaza antes de mutar
      watchroom::Tool tool; watchroom::Suit suit; J prog3 = catalog::object();
      bool threw = false;
      try { f::stepFort(y, tool, suit, prog3, NAN, true); } catch (const std::exception &) { threw = true; }
      ck(threw, "stepFort rechaza dt no finito");
    }
    std::cout << "FORT278_CPU_PASS checks=" << checks << " cases=" << cases << "\n";
  } catch (const std::exception &e) {
    std::cerr << "FORT278_FAIL " << where << ": " << e.what() << "\n";
    return 1;
  }
}

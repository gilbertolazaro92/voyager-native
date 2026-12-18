// Ronda-246: contratos CPU-only del motor del sorteo AC-01 (flight_model.js +
// flight_route.js 1.6.7-1.8.1, tag v1.8.1) portado a vy::sortie. Sin GL, sin
// staging de wiring: sólo el modelo, la tirada de contacto, flyTick completo,
// restore tolerante y determinismo. Sin fortalezas/F0/oleadas.
// Imprime SORTIE246_CPU_PASS.
#include "../src/sortie_model.hpp"
#include <cstdio>
#include <cstring>
#include <cmath>
#include <limits>
using namespace vy::sortie;
static int ck_=0;
#define CHECK(cond, msg) do { ++ck_; if (!(cond)) { std::fprintf(stderr, "FAIL %s\n", msg); ++fails; } } while (0)
static int fails = 0;
static bool near(double a, double b, double eps = 1e-9) { return std::fabs(a - b) <= eps; }
static Record freshStock(int laser = 18, int missiles = 3) {
  Record a;
  a.issued = true; a.installed = true; a.hull = 100; a.shield = 50; a.delay = 0;
  a.laser = laser; a.missiles = missiles;
  return a;
}
int main() {
  // ---------- newSortie: defaults verbatim ----------
  {
    Sortie s = newSortie();
    CHECK(s.v == 1 && s.sim && s.foe == "nave" && s.goal == TRACK_GOAL, "newSortie defaults");
    CHECK(s.phase == "brief" && s.issued == 0 && s.down == 0 && s.metalKills == 0, "newSortie fases/contadores");
    CHECK(s.x == 81 && s.y == 108 && s.spawn == .4 && s.result.empty(), "newSortie posicion/spawn/resultado");
    CHECK(s.blocked && s.focus == 0 && !s.hasLock && s.stock == nullptr, "newSortie bloqueo/foco/puntero");
    CHECK(goalOf(s) == 3, "goalOf default");
  }
  {
    Sortie s = newSortie();
    s.goal = 0;  CHECK(goalOf(s) == 3, "goalOf JS falsy 0 -> 3");
    s.goal = 99; CHECK(goalOf(s) == 12, "goalOf clamp superior 12");
    s.goal = -2; CHECK(goalOf(s) == 1, "goalOf clamp inferior 1");
    s.goal = 5;  CHECK(goalOf(s) == 5, "goalOf intermedio");
  }
  // ---------- perfiles de foe verbatim ----------
  {
    auto pv = profile("nave");
    auto ps = profile("satelite");
    auto pc = profile("canon");
    auto pu = profile("incognita");
    CHECK(pv.life == 4 && pv.shot == 2.8 && pv.drift == 1 && !pv.big, "perfil nave");
    CHECK(ps.life == 5 && ps.shot == 1.9 && ps.drift == .2 && !ps.big, "perfil satelite");
    CHECK(pc.life == 6 && pc.shot == 2.5 && pc.drift == 0 && pc.big, "perfil canon");
    CHECK(pu.life == 4 && pu.shot == 2.8, "foe desconocido cae a nave");
  }
  // ---------- legNoise: vectores de referencia calculados con node (util.js) ----------
  {
    CHECK(near(legNoise(12648430u, 1, "G00", "G01"), 0.6394731502514333, 1e-15), "legNoise v1");
    CHECK(near(legNoise(12648430u, 2, "G00", "G01"), 0.41207279777154326, 1e-15), "legNoise v2");
    CHECK(near(legNoise(13371337u, 1, "G00", "G01"), 0.2943604211322963, 1e-15), "legNoise v3");
    CHECK(near(legNoise(13371337u, 7, "G00", "G02"), 0.18847911339253187, 1e-15), "legNoise v4");
    CHECK(near(legNoise(0u, 5, "G00", "G01"), 0.8004759522154927, 1e-15), "legNoise seed 0");
    CHECK(near(legNoise(305419896u, 99, "P3", "M12"), 0.20745432563126087, 1e-15), "legNoise v6");
    CHECK(near(legNoise(12648430u, 1, "G01", "G00"), 0.9731830498203635, 1e-15), "legNoise direccional");
    CHECK(legNoise(13371337u, 7, "G00", "G02") < 0.25, "contacto esperado v4");
    CHECK(legNoise(12648430u, 1, "G00", "G01") >= 0.25, "sin contacto esperado v1");
    // proporción de contacto sobre 20000 piernas ≈ 25 %
    long hits = 0;
    for (uint32_t s = 1; s <= 20000; ++s) if (legNoise(0xC0FFEEu, s, "G00", "G01") < 0.25) ++hits;
    CHECK(hits > 4600 && hits < 5400, "tasa de contacto cercana al 25%");
    // formación ∈ [0,2] para cualquier par/serial
    for (uint32_t s = 1; s <= 100; ++s) {
      double sig = legNoise(0xC0FFEEu, s, "A0", "B0");
      CHECK(sig >= 0.0 && sig < 1.0, "signal en [0,1)");
      int f = int(std::floor(sig * 4096.0)) % 3;
      CHECK(f >= 0 && f <= 2, "formation en [0,2]");
    }
  }
  // ---------- rollTicket: elegibilidad (sin fortalezas) ----------
  {
    auto roll = rollTicket(13371337u, 7, false, "planeta", "luna", "G00", "G02", true);
    CHECK(!roll.eligible && !roll.contact && roll.signal == 1.0 && roll.serial == 7, "sin alcaución instalado: no elegible");
    roll = rollTicket(13371337u, 7, true, "planeta", "luna", "G00", "G02", true);
    CHECK(roll.eligible && roll.contact && roll.formation == 1, "contacto con alcaución instalado");
    CHECK(near(roll.signal, 0.18847911339253187, 1e-12), "signal verbatim del vector node");
    roll = rollTicket(12648430u, 1, true, "luna", "planeta", "G01", "G00", true);
    CHECK(roll.eligible && !roll.contact && roll.formation == 2, "sin contacto (v1 invertido)");
    roll = rollTicket(0xC0FFEEu, 1, true, "estrella", "planeta", "G00", "G02", true);
    CHECK(!roll.eligible, "estrella no es cuerpo natural elegible");
    roll = rollTicket(0xC0FFEEu, 1, true, "estacion", "planeta", "G00", "G02", true);
    CHECK(!roll.eligible, "estación fuera de elegibilidad");
    roll = rollTicket(0xC0FFEEu, 1, true, "planeta", "planeta", "G00", "G00", true);
    CHECK(!roll.eligible, "mismo cuerpo no es elegible");
    roll = rollTicket(0xC0FFEEu, 1, true, "planeta", "luna", "G00", "G02", false);
    CHECK(!roll.eligible, "otro sistema no es elegible");
    CHECK(naturalBody("planeta") && naturalBody("luna") && !naturalBody("puerta"), "naturalBody verbatim");
  }
  // ---------- armForFlight: sim=false, fase alert, formación normalizada ----------
  {
    Record a = freshStock();
    Sortie s = newSortie();
    armForFlight(s, &a, -1);
    CHECK(!s.sim && s.phase == "alert" && s.formation == 2 && s.stock == &a, "armForFlight normaliza formación negativa");
    armForFlight(s, &a, 5);
    CHECK(s.formation == 2, "armForFlight normaliza formación positiva");
    armForFlight(s, &a, 7);
    CHECK(s.formation == 1, "formación 7 % 3 = 1");
  }
  // ---------- flyTick: barreras de fase y movimiento ----------
  {
    Record a = freshStock();
    Sortie s = newSortie();
    armForFlight(s, &a, 0);
    CHECK(flyTick(s, a, 1.0, {}) == "", "fase no fly no avanza");
    CHECK(s.clock == 0 && s.foes.empty(), "sin efectos colaterales fuera de fly");
    s.phase = "fly";
    Command cmd;
    cmd.x = 1; cmd.y = 0;
    for (int i = 0; i < 4; ++i) flyTick(s, a, .5, cmd);  // x: 81 + 109*2 = 299 -> clamp 158
    CHECK(s.x == 158, "clamp superior x");
    cmd.x = -1;
    for (int i = 0; i < 6; ++i) flyTick(s, a, .5, cmd);  // x: 158 - 109*3 -> clamp 31
    CHECK(s.x == 31, "clamp inferior x");
    cmd.y = 1; cmd.x = 0;
    for (int i = 0; i < 6; ++i) flyTick(s, a, .5, cmd);
    CHECK(s.y == 182, "clamp superior y");
    cmd.y = -1;
    for (int i = 0; i < 6; ++i) flyTick(s, a, .5, cmd);
    CHECK(s.y == 39, "clamp inferior y");
    CHECK(flyTick(s, a, 0., cmd) == "", "dt<=0 no avanza");
    CHECK(flyTick(s, a, std::numeric_limits<double>::quiet_NaN(), cmd) == "", "dt NaN no avanza");
  }
  // ---------- flyTick: spawn acompasado y perfiles ----------
  {
    Record a = freshStock();
    Sortie s = newSortie();
    s.sim = true;
    s.stock = &a;
    s.phase = "fly";
    Command cmd;
    flyTick(s, a, 2.0, cmd);             // .4 - 2 <= 0 ⇒ primer spawn
    CHECK(s.issued == 1 && s.foes.size() == 1, "primer spawn tras consumir .4");
    CHECK(s.foes[0].id == 0, "primer spawn id 0");
    CHECK(near(s.foes[0].shot, 0.8, 1e-12), "el foe ya envejece en el mismo tick (2.8-2.0)");
    CHECK(s.foes[0].x == 291., "nave clamp mínimo 291 en el primer tick");
    CHECK(s.spawn == 1.9, "intervalo spawn nave");
    s.formation = 1;
    flyTick(s, a, .5, cmd);              // descarta: no toca issued porque spawn quedó en 1.9-...
    flyTick(s, a, 2.0, cmd);             // agota el timer y lanza el segundo
    CHECK(s.issued == 2, "segundo spawn");
    CHECK(s.foes.size() >= 1, "foes filtrados sólo al morir");
    Sortie c = newSortie();
    c.stock = &a; c.foe = "canon"; c.phase = "fly";
    flyTick(c, a, 2.0, cmd);
    CHECK(c.foes[0].life == 6 && c.spawn == 1.7, "spawn canon: life 6, intervalo 1.7");
    Sortie sat = newSortie();
    sat.stock = &a; sat.foe = "satelite"; sat.phase = "fly";
    flyTick(sat, a, 2.0, cmd);
    CHECK(sat.foes[0].life == 5 && sat.spawn == 1.9, "spawn satelite: life 5, intervalo 1.9");
    // goal acota el número de salidas
    Sortie g = newSortie();
    g.stock = &a; g.phase = "fly"; g.goal = 1;
    flyTick(g, a, 2.0, cmd); flyTick(g, a, 5.0, cmd); flyTick(g, a, 5.0, cmd);
    CHECK(g.issued == 1, "goal acota spawns");
  }
  // ---------- flyTick: disparo láser (cooldown .18) y misil buscador ----------
  {
    Record a = freshStock(18, 3);
    Sortie s = newSortie();
    s.stock = &a; s.phase = "fly";
    Command cmd; cmd.x = 0; cmd.y = 0; cmd.laser = true;
    std::string snd = flyTick(s, a, 1.0 / 60.0, cmd);
    CHECK(snd == "laser" && a.laser == 17 && near(s.laserCD, .18, 1e-12), "láser dispara, consume 1, CD .18");
    CHECK(s.bolts.size() == 1 && s.bolts[0].k == 'l' && s.bolts[0].vx == 264 && s.bolts[0].y == s.y - 5, "bolt láser verbatim");
    flyTick(s, a, 1.0 / 60.0, cmd);   // CD aún vivo
    CHECK(a.laser == 17 && s.bolts.size() == 1, "sin fuego durante cooldown");
    Command mcmd; mcmd.x = 0; mcmd.y = 0; mcmd.missile = true;
    Foe lk; lk.id = 42; lk.foe = "nave"; lk.x = 300.; lk.y = 100.; lk.home = 100.; lk.life = 4.; lk.maxLife = 4.; lk.shot = 99.; lk.age = 0.; lk.flash = 0.;
    s.foes.push_back(lk);               // el objetivo existe: el buscador hereda el lock
    s.hasLock = true; s.lock = 42;
    snd = flyTick(s, a, 1.0 / 60.0, mcmd);
    CHECK(snd == "missile" && a.missiles == 2 && near(s.rail, .82, 1e-12), "misil consume, rail .82");
    CHECK(s.bolts.back().k == 'm' && s.bolts.back().hasId && s.bolts.back().id == 42, "misil hereda lock");
    snd = flyTick(s, a, 1.0 / 60.0, mcmd);
    CHECK(a.missiles == 2, "misil bloqueado por rail");
  }
  // ---------- flyTick: buscadel steering y bajas ----------
  {
    Record a = freshStock(18, 3);
    Sortie s = newSortie();
    s.stock = &a; s.phase = "fly"; s.sim = false;
    Foe e; e.id = 7; e.foe = "nave"; e.x = 300; e.y = 100; e.home = 100; e.life = 4; e.maxLife = 4; e.shot = 99; e.age = 0; e.flash = 0;
    s.foes.push_back(e);
    s.bolts.push_back({'m', 100., 100., 170., 14., 0., true, 7, false});
    flyTick(s, a, .5, {});
    // el misil gira hacia el objetivo: vx no decrece sin target; vy corrige hacia arriba
    const Bolt& mb = s.bolts[0];
    CHECK(mb.hasId && mb.id == 7, "misil retiene objetivo");
    CHECK(mb.vy < 14., "misil corrige vy hacia el objetivo");
    // destrucción con láser
    Sortie k = newSortie();
    k.stock = &a; k.phase = "fly"; k.sim = false; k.goal = 1;
    Foe e2; e2.id = 0; e2.foe = "nave"; e2.x = 291; e2.y = 100; e2.home = 100; e2.life = 1; e2.maxLife = 4; e2.shot = 99; e2.age = 0; e2.flash = 0;
    k.foes.push_back(e2);
    k.bolts.push_back({'l', 291., 100., 0., 0., 0., false, 0, false});
    std::string snd = flyTick(k, a, 1.0 / 60.0, {});
    CHECK(snd == "break" && k.down == 1 && k.metalKills == 1, "baja: down=1 metalKills=1");
    CHECK(k.foes.empty(), "foe muerto retirado del tick");
    CHECK(k.sparks.size() == 1 && k.sparks[0].metal, "chispa metal en sorteo real");
    CHECK(k.phase == "result" && k.result == "won", "goal=1 ⇒ fase result/won");
  }
  // ---------- flyTick: daño recibido, escudo y resultado lost ----------
  {
    Record a = freshStock(18, 3);
    a.shield = 0; a.hull = 12; a.delay = 5;   // retardo fresco: sin regeneración en este tick
    Sortie s = newSortie();
    s.stock = &a; s.phase = "fly"; s.sim = false;
    s.bolts.push_back({'e', s.x, s.y - 3., 10., 0., 0., false, 0, false});
    std::string snd = flyTick(s, a, 1.0 / 60.0, {});
    CHECK(snd == "hit" && a.hull == 0, "impacto enemigo lleva el casco a 0");
    CHECK(s.result == "lost" && s.phase == "result", "casco a cero ⇒ lost");
  }
  // ---------- escudo: absorción primero y retardo/regeneración ----------
  {
    Record a = freshStock(18, 3);
    Sortie s = newSortie();
    s.stock = &a; s.phase = "fly"; s.sim = false;
    s.bolts.push_back({'e', s.x, s.y - 3., 0., 0., 0., false, 0, false});
    flyTick(s, a, 1.0 / 60.0, {});      // shipHit(12): shield 50→38, hull 100
    CHECK(near(a.shield, 38., 1e-9) && a.hull == 100 && near(a.delay, 5., 1e-9), "escudo absorbe primero");
    const double sh0 = a.shield;
    s.spawn = 1e9;   // sin nuevos spawns durante el tramo
    for (int i = 0; i < 20; ++i) flyTick(s, a, .5, {});   // 10 s
    CHECK(a.shield > sh0 && a.delay == 0, "escudo regenera tras el retardo");
  }
  // ---------- bolt > 8 s se descarta ----------
  {
    Record a = freshStock(0, 0);
    Sortie s = newSortie();
    s.stock = &a; s.phase = "fly";
    s.bolts.push_back({'e', 100., 100., 0., 0., 8.05, false, 0, false});
    flyTick(s, a, .1, {});
    CHECK(s.bolts.empty(), "bolt con edad > 8 s se elimina");
  }
  // ---------- dryFlight: comparte puntero con el Record ----------
  {
    Record a = freshStock(18, 3);
    Sortie s = newSortie();
    s.stock = &a;
    CHECK(!dryFlight(s), "con munición no está en seco");
    a.laser = 0; a.missiles = 0;
    CHECK(dryFlight(s), "sin munición ni disparos: en seco");
    s.bolts.push_back({'l', 0., 0., 264., 0., 0., false, 0, false});
    CHECK(!dryFlight(s), "un láser en vuelo impide el seco");
    s.bolts.clear();
    CHECK(dryFlight(s), "seco de nuevo sin disparos propios");
  }
  // ---------- snapshot/restore: round-trip byte-estable ----------
  {
    Record a = freshStock(18, 3);
    Sortie s = newSortie();
    armForFlight(s, &a, 2);
    s.phase = "fly";
    Command cmd; cmd.x = 1; cmd.y = 0; cmd.laser = true;
    flyTick(s, a, 2.0, cmd);
    Frame fr = snapshot(s);
    Sortie r = newSortie();
    armForFlight(r, &a, 2);
    r.phase = "morph";
    Record b = a;  // copia para el restore (el original indica casco/olas)
    bool ok = restoreFrame(r, fr, b);
    CHECK(ok, "restoreFrame acepta fase válida");
    CHECK(r.phase == "hold", "fly se restaura como hold (nadie bajo fuego al cargar)");
    CHECK(r.issued == s.issued && r.down == s.down && r.metalKills == s.metalKills, "contadores round-trip");
    CHECK(r.foes.size() == s.foes.size() && r.bolts.size() == s.bolts.size() && r.sparks.size() == s.sparks.size(), "colecciones round-trip");
    CHECK(near(r.x, s.x, 1e-12) && near(r.y, s.y, 1e-12) && near(r.clock, s.clock, 1e-12), "posición round-trip");
    CHECK(r.blocked && r.focus == 0, "restore bloquea y resetea foco");
    // fase desconocida ⇒ false y sorteo intacto
    Sortie bad = newSortie();
    armForFlight(bad, &a, 0);
    Frame fb = fr; fb.phase = "hyperspace";
    const std::string before = bad.phase;
    CHECK(!restoreFrame(bad, fb, b), "fase desconocida rechazada");
    CHECK(bad.phase == before, "restore rechazado no toca el sorteo");
    // resultado recalculado desde el casco/bajas (marco válido: down <= issued)
    Frame fg = fr; fg.phase = "hold"; fg.issued = 3; fg.down = 3;
    Sortie rg = newSortie(); armForFlight(rg, &a, 1);
    Record g = a; g.hull = 100; g.shield = 50;
    CHECK(restoreFrame(rg, fg, g), "restore con bajas suficientes");
    CHECK(rg.phase == "result" && rg.result == "won", "result=won recomputado");
    Frame fl = fr; fl.phase = "fly"; fl.down = 0;
    Sortie rl = newSortie(); armForFlight(rl, &a, 1);
    Record l = a; l.hull = 0; l.shield = 0;
    CHECK(restoreFrame(rl, fl, l), "restore con casco a cero");
    CHECK(rl.phase == "result" && rl.result == "lost", "result=lost recomputado");
    // recortes y saneo: foes/bolts/sparks tolerantes
    Frame fx = fr;
    fx.foes.clear();
    for (int i = 0; i < 20; ++i) {   // más allá de goal(3)
      FrameFoe ff; ff.id = i; ff.foe = "nave"; ff.x = 300; ff.y = 100; ff.home = 100; ff.age = 0; ff.shot = 1; ff.life = 4; ff.maxLife = 4; ff.flash = 0;
      fx.foes.push_back(ff);
    }
    Sortie rx = newSortie(); armForFlight(rx, &a, 1);
    fx.issued = 99;   // > goalOf ⇒ se recorta a 3
    CHECK(restoreFrame(rx, fx, b), "restore con sobrantes");
    CHECK(int(rx.issued) <= 3 && rx.foes.size() <= 3, "issued/foes recortados a goalOf");
    Frame fi = fr;
    fi.phase = "hold"; fi.foes.clear();
    FrameFoe zombie; zombie.id = 0; zombie.foe = "nave"; zombie.x = 0; zombie.y = 0; zombie.home = 0;
    zombie.age = 0; zombie.shot = 0; zombie.life = 9.; zombie.maxLife = 9.; zombie.flash = 0;  // life>4 rechazado
    fi.foes.push_back(zombie);
    Sortie ri = newSortie(); armForFlight(ri, &a, 1); ri.issued = 1;
    CHECK(restoreFrame(ri, fi, b), "restore con foe invasor");
    CHECK(ri.foes.empty(), "foe con life>4 filtrado (como upstream)");
    // NaN/inf en contadores dobles
    Frame fn = fr; fn.phase = "hold";
    fn.age = std::numeric_limits<double>::quiet_NaN();
    fn.clock = std::numeric_limits<double>::infinity();
    Sortie rn = newSortie(); armForFlight(rn, &a, 1);
    CHECK(restoreFrame(rn, fn, b), "restore con doble no finito");
    CHECK(rn.age == 0. && rn.clock == 0., "valores no finitos sustituidos por def (lo)");
    // lock ilegible
    Frame fl2 = fr; fl2.phase = "hold"; fl2.hasLock = true; fl2.lock = -5;
    Sortie rl2 = newSortie(); armForFlight(rl2, &a, 1);
    CHECK(restoreFrame(rl2, fl2, b), "restore con lock ilegible");
    CHECK(!rl2.hasLock, "lock negativo descartado");
    // result vacío + fase result ⇒ hold
    Frame fr2 = fr; fr2.phase = "result"; fr2.down = 0; fr2.result = "won";
    Sortie rr2 = newSortie(); armForFlight(rr2, &a, 1);
    Record h100 = a; h100.hull = 100; h100.shield = 50;
    rr2.down = 0;
    // el restore recomputa result desde h100/bajas: 0 bajas < goal(3) ⇒ result="" ⇒ hold
    CHECK(restoreFrame(rr2, fr2, h100), "restore fase result sin resultado");
    CHECK(rr2.phase == "hold" && rr2.result.empty(), "result vacío en fase result ⇒ hold");
  }
  // ---------- determinismo: misma secuencia, mismo resultado ----------
  {
    Record a1 = freshStock(), a2 = freshStock();
    auto run = [&](Record& a) {
      Sortie s = newSortie();
      armForFlight(s, &a, 1);
      s.phase = "fly";
      Command cmd; cmd.x = .3; cmd.y = .7; cmd.laser = true; cmd.missile = true;
      double acc = 0;
      for (int i = 0; i < 90; ++i) { Command c = cmd; if (i > 30) { c.laser = false; c.missile = false; } acc += std::fabs(std::sin(1.0 * i) + s.x * 1e-6); flyTick(s, a, 1.0 / 60.0, c); }
      return std::string(s.phase) + "|" + s.result + "|" + std::to_string(s.x) + "|" + std::to_string(s.down) + "|" + std::to_string(a.laser) + "|" + std::to_string(a.missiles) + "|" + std::to_string(acc);
    };
    CHECK(run(a1) == run(a2), "sim bit a bit determinista");
  }
  if (fails == 0) {
    std::printf("SORTIE246_CPU_PASS checks=%d\n", ck_);
    return 0;
  }
  std::fprintf(stderr, "SORTIE246_CPU_FAIL fails=%d\n", fails);
  return 1;
}

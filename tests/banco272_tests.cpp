//272 Dev banco — garantías CPU del menú de pruebas del desarrollador (port de
//1.8.2 src/game/banco.js). Sin SDL/GL: flags, semilla, avisos, archivo
//voyager.banco.v1, concesión sobre el registro vivo del taller y la semilla
//transitoria de la síntesis del primer taller.
#include "../src/surface_new_game.hpp"
#include "../src/journey_archive.hpp"
#include "../src/dev_banco.hpp"
#include <iostream>
#include <cstdio>
#include <unistd.h>
using namespace vy;
namespace fs = std::filesystem;
int checks = 0;
static void ck(bool b, const char *msg) {
  ++checks;
  if (!b) throw std::runtime_error(std::string("banco272 falló: ") + msg + " (check " + std::to_string(checks) + ")");
}
static void benchFlags() {
  auto all = dev::Bench::all();
  ck(all.any(), "all() enciende");
  ck(!dev::Bench::none().any(), "none() no enciende");
  int on = 0;
  for (bool v : all.flags) on += v ? 1 : 0;
  ck(on == 13, "los 13 interruptores");
  ck(std::string(dev::SWITCH_ID[0]) == "eva:health" && std::string(dev::SWITCH_ID[6]) == "eva:mine", "orden EVA como banco.js");
  ck(std::string(dev::SWITCH_ID[7]) == "env:cold" && std::string(dev::SWITCH_ID[9]) == "env:rad", "orden filtros como banco.js");
  ck(std::string(dev::SWITCH_ID[10]) == "ac" && std::string(dev::SWITCH_ID[11]) == "ammo" && std::string(dev::SWITCH_ID[12]) == "credits", "cola ac/ammo/credits verbatim");
  ck(std::string(vy::dev::label(12, true)) == "5000 CR de crédito" && std::string(vy::dev::label(12, false)) == "5,000 CR workshop credits", "etiquetas es/en de créditos");
  ck(dev::COUNT == 13, "13 interruptores contados");
}
static void benchNotice() {
  auto all = dev::applyNotice(dev::Bench::all(), true);
  ck(all.rfind("Banco: ", 0) == 0, "aviso prefija «Banco: »");
  ck(all.find("5000 CR") != std::string::npos && all.find("AC-01") != std::string::npos && all.find("EVA Vida") != std::string::npos, "aviso cubre todo lo marcado");
  auto en = dev::applyNotice(dev::Bench::all(), false);
  ck(en.rfind("Bench: ", 0) == 0, "aviso inglés prefija «Bench: »");
  dev::Bench only;
  only.flags[12] = true;
  ck(dev::applyNotice(only, true) == "Banco: 5000 CR de crédito", "aviso parcial sólo lo marcado");
  ck(dev::applyNotice(dev::Bench::none(), true).empty(), "aviso vacío sin marcas");
  auto seed = dev::devSeed(dev::Bench::all());
  ck(seed.work.credits == 5000 && seed.work.mine == 2, "semilla: 5000 CR y perforación tope");
  for (int i = 0; i < 6; ++i) ck(seed.work.levels[i] == workshop::maxUpgradeLevel(workshop::BRANCHES[i]), "semilla: ramas al tope");
  ck(seed.work.env[0] && seed.work.env[1] && seed.work.env[2] && seed.ac && seed.ammo, "semilla: filtros y AC/ammo");
  dev::Bench ammoBench;
  ammoBench.flags[11] = true;
  auto amin = dev::devSeed(ammoBench);
  ck(amin.ammo && !amin.ac && amin.work.credits == 0 && amin.work.mine == 0, "ammo no arrastra nada más");
}
static void benchFile() {
  auto root = fs::temp_directory_path() / ("banco272-" + std::to_string(::getpid()));
  fs::create_directory(root);
  auto all = dev::Bench::all();
  ck(vy::dev::save(all, root), "save all escribe");
  auto back = vy::dev::load(root);
  ck(back.any(), "reload con marcas");
  for (size_t n = 0; n < vy::dev::COUNT; ++n) ck(back.flags[n], "cada marca sobrevive al disco");
  {
    std::ifstream in(root / "voyager.banco.v1", std::ios::binary);
    std::string body((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
    ck(body.find("\"eva:health\":true") != std::string::npos, "clave verbatim eva:health");
    ck(body.find("\"credits\":true") != std::string::npos, "clave verbatim credits");
  }
  ck(vy::dev::consume(root), "consume apaga las marcas");
  ck(!vy::dev::load(root).any(), "consumido: nada queda marcado");
  { // archivo ilegible ⇒ nada marcado (tolerancia de la web)
    std::ofstream o(root / "voyager.banco.v1", std::ios::binary);
    o << "{ corrupto";
  }
  ck(!vy::dev::load(root).any(), "JSON ilegible ⇒ todo apagado");
  { // claves desconocidas se ignoran; sólo true marca
    std::ofstream o(root / "voyager.banco.v1", std::ios::binary);
    o << "{\"eva:health\":true,\"bogus\":true,\"credits\":true}";
  }
  auto partial = vy::dev::load(root);
  ck(partial.flags[0] && !partial.flags[1] && partial.flags[12], "parseo parcial + claves ajenas ignoradas");
  ck(!vy::dev::save(all, root / "no-existe-esta-carpeta"), "save a ruta inexistente ⇒ false, sin explosión");
  ck(!vy::dev::save(all, root / "no-existe-esta-carpeta"), "fallo de save no envenena: reintentar da lo mismo");
  fs::remove_all(root);
  ck(!fs::exists(root), "carpeta temporal limpia");
}
static void benchWorkshop() {
  vy::supply::State s;
  auto seed = dev::devSeed(dev::Bench::all());
  vy::supply::devBenchGrantState(s, seed);
  ck(s.work.credits == 5000, "crédito al tope del taller");
  for (int i = 0; i < 6; ++i) ck(s.work.levels[i] == 3, "EVA al máximo (health…charger)");
  ck(s.work.mine == 2, "perforación al máximo");
  ck(s.work.env[0] && s.work.env[1] && s.work.env[2], "filtros al máximo");
  ck(s.stats.maxHealth == workshop::statusValue("health", 3) && s.stats.maxHealth == 160, "maxHealth 160 (1.8.2)");
  ck(s.alcaudon.issued && s.alcaudon.installed, "AC-01 emitido e instalado");
  ck(s.alcaudon.laser == alcaudon::LASER && s.alcaudon.missiles == alcaudon::MISSILES && s.alcaudon.hull == alcaudon::HULL && s.alcaudon.shield == alcaudon::SHIELD && s.alcaudon.delay == 0, "AC-01 sin bloqueo ni desgaste");
  vy::supply::State rico;
  rico.work.credits = 7000;
  vy::supply::devBenchGrantState(rico, seed);
  ck(rico.work.credits == 7000, "créditos jamás bajan por el banco");
  vy::supply::State sin;
  dev::Bench ammoBench;
  ammoBench.flags[11] = true;
  vy::supply::devBenchGrantState(sin, dev::devSeed(ammoBench));
  ck(!sin.alcaudon.installed && sin.work.credits == 0, "ammo sin AC no fabrica el módulo");
}
static void benchSession() {
  vy::supply::State s;
  s.work.credits = 120; // crédito previo de la partida
  workshop::J tool = catalog::object();
  catalog::put(tool, "v", catalog::json(1));
  catalog::put(tool, "mode", catalog::json("fuego"));
  catalog::put(tool, "heat", catalog::json(9.));
  catalog::put(tool, "lock", catalog::json(3.));
  catalog::put(tool, "delay", catalog::json(2.));
  vy::yard::Session sess(7u, s, 100., tool);
  auto seed = dev::devSeed(dev::Bench::all());
  sess.devGrant(seed);
  ck(sess.tool()->heat() == 0.0 && sess.tool()->lock() == 0.0 && sess.tool()->delay() == 0.0, "herramienta sin bloqueo");
  ck(sess.tool()->cap() == workshop::shotLimit(sess.yard().state().work), "cargador recalculo del cargador vivo");
  ck(sess.yard().state().work.credits == 5000, "crédito previo elevado al tope del banco");
  ck(sess.yard().state().alcaudon.installed, "taller vivo recibe el AC-01");
}
static void benchFreshJourney() {
  vy::Config c;
  auto raw = vy::surface::freshNative(c);
  auto j = expedition::Journey::openInitialSurface(raw);
  ck(j->phase() == expedition::Journey::Phase::Flight, "partida nueva abre en Flight");
  auto notice = dev::apply(*j, dev::Bench::all(), true);
  ck(notice.rfind("Banco: ", 0) == 0, "aviso de entrada devuelto");
  ck(j->devBenchSeed().has_value(), "semilla transitoria sembrada");
  ck(j->devBenchSeed()->work.credits == 5000, "semilla con tope de créditos");
  auto j2 = expedition::Journey::openInitialSurface(raw);
  auto empty = dev::apply(*j2, dev::Bench::none(), true);
  ck(empty.empty() && !j2->devBenchSeed().has_value(), "none() es un no-op total");
}
int main() {
  try {
    benchFlags();
    benchNotice();
    benchFile();
    benchWorkshop();
    benchSession();
    benchFreshJourney();
    std::cout << "BANCO272_CPU_PASS checks=" << checks << '\n';
    return 0;
  } catch (const std::exception &e) {
    std::cerr << "BANCO272_CPU_FAIL " << e.what() << '\n';
    return 1;
  }
}

//278 Dibujo del combate espacial. Dos partes, sin SDL ni GL:
//  A piezas: cada rectangulo que emite el port es el mismo, en orden, posicion, color y
//    opacidad, que el del dibujo original 1.8.4 ejecutado en JavaScript. Los resumenes
//    los genera tools/orbital-art-golden.mjs sobre el tag v1.8.4.
//  B escena: un combate completo pasa por SortieView sin tocar el modelo, con los textos
//    dentro de la pantalla, glifos existentes, memoria acotada y pausa visual.
#include "../src/core.hpp"
#include "../src/sortie_view.hpp"
#include <iostream>
#include <set>
using namespace vy;
using namespace vy::orbital;
struct Golden {
  const char *name;
  size_t rects;
  uint32_t digest;
};
struct PoseGolden {
  double wing, top, rail, slide;
  bool loaded;
};
static const Golden GOLDEN[] = {
 {"ala lejana", 647, 2232313400u},
 {"ala cercana", 673, 914703192u},
 {"morro", 200, 2445752224u},
 {"encastre", 157, 2364632215u},
 {"tambor 0", 521, 2906370020u},
 {"tambor 1", 570, 3912704716u},
 {"tambor 2", 521, 2105932465u},
 {"tambor 3", 570, 3754529913u},
 {"tambor 4", 521, 1820371429u},
 {"tambor 5", 570, 2173975876u},
 {"tambor 6", 521, 3604587580u},
 {"tambor 7", 570, 788984628u},
 {"carril", 203, 822716050u},
 {"buscador", 51, 2626620033u},
 {"caparazon", 3100, 717431668u},
 {"iris 0", 59, 1305408739u},
 {"iris 1", 59, 1850361866u},
 {"iris 2", 61, 946618823u},
 {"iris 3", 61, 42690661u},
 {"buscador en vuelo 0", 9, 3990089313u},
 {"buscador en vuelo 1", 9, 2857688264u},
 {"buscador en vuelo 2", 9, 1287670517u},
 {"buscador en vuelo 3", 9, 649486450u},
 {"buscador en vuelo 4", 9, 4023921693u},
 {"buscador en vuelo 5", 9, 1496344272u},
 {"disparo l0", 16, 318929455u},
 {"disparo l1", 16, 2501481274u},
 {"disparo l2", 16, 513948777u},
 {"disparo l3", 16, 3703883688u},
 {"disparo e0", 22, 2619333999u},
 {"disparo e1", 22, 3343285010u},
 {"disparo e2", 22, 401314855u},
 {"disparo e3", 22, 2751083002u},
 {"impacto 0", 10, 36936177u},
 {"impacto 1", 11, 910215166u},
 {"impacto 2", 16, 3449384205u},
 {"impacto 3", 17, 955052162u},
 {"impacto 4", 21, 169956442u},
 {"reactor 0", 13, 165842217u},
 {"reactor 1", 260, 4178562u},
 {"reactor 2", 191, 2339957929u},
 {"reactor 3", 281, 907036194u},
 {"reactor 4", 108, 608581078u},
 {"reactor 5", 130, 2745051850u},
 {"reactor 6", 92, 45537138u},
 {"reactor 7", 126, 3579913818u},
 {"reactor 8", 0, 2166136261u},
 {"puntas 0", 0, 2166136261u},
 {"puntas 1", 20, 2885825229u},
 {"puntas 2", 8, 1804167325u},
 {"puntas 3", 14, 2870865997u},
 {"puntas 4", 4, 3493539077u}};
static const PoseGolden POSES[] = {
 {0, 0, 0, 0, false},
 {0.17246451768909907, 0, 0, 0.007619818270705849, false},
 {0.9232856653479046, 0.3164062500000001, 0, 0.404372966503144, false},
 {1, 0.9570312499999999, 0.39926559137662104, 0.7742375967228038, true},
 {1, 1, 0.9978481037648312, 0.9923801817292941, true},
 {1, 1, 1, 1, true}};
static int checks = 0;
static void ck(bool ok, const std::string &what) {
  ++checks;
  if (!ok) throw std::runtime_error("278 " + what);
}
using Log = std::vector<std::array<double, 10>>;
static uint32_t digest(const Log &log) {
  uint32_t h = 2166136261u;
  for (const auto &r : log)
    for (size_t i = 0; i < r.size(); ++i) {
      uint32_t n = i == 8 ? uint32_t(r[i]) : uint32_t(int32_t(std::floor(r[i] * 100 + .5 + 1e-6)));
      for (int k = 0; k < 4; ++k, n >>= 8) h = (h ^ (n & 255)) * 16777619u;
    }
  return h;
}
static void pieces() {
  size_t at = 0;
  auto run = [&](const std::string &name, auto paint) {
    startup::Canvas canvas(1, 1);
    Pen pen(canvas);
    Log log;
    pen.log = &log;
    paint(pen);
    ck(at < std::size(GOLDEN) && name == GOLDEN[at].name, "orden de piezas: " + name);
    ck(log.size() == GOLDEN[at].rects, name + ": rectangulos " + std::to_string(log.size()) + " en vez de " + std::to_string(GOLDEN[at].rects));
    ck(digest(log) == GOLDEN[at].digest, name + ": difiere del original");
    ++at;
  };
  run("ala lejana", [](Pen &c) { fighter::wing(c, true); });
  run("ala cercana", [](Pen &c) { fighter::wing(c, false); });
  run("morro", fighter::beak);
  run("encastre", fighter::socket);
  for (int i = 0; i < 8; ++i) run("tambor " + std::to_string(i), [&](Pen &c) { fighter::gun(c, i); });
  run("carril", fighter::rail);
  run("buscador", fighter::rocketBody);
  run("caparazon", escort::plate);
  const double iris[4][3] = {{0, 0, 0}, {.4, .3, 0}, {1.1, .6, 0}, {2.3, 1, 1}};
  for (int i = 0; i < 4; ++i) run("iris " + std::to_string(i), [&](Pen &c) { escort::iris(c, iris[i][0], iris[i][1], iris[i][2] > 0); });
  for (int i = 0; i < 6; ++i) run("buscador en vuelo " + std::to_string(i), [&](Pen &c) { fighter::missile(c, 40 + i * 3, 50, .195, i * .7 - 1.4, true, i * .21); });
  for (char k : {'l', 'e'})
    for (int i = 0; i < 4; ++i)
      run(std::string("disparo ") + k + std::to_string(i), [&](Pen &c) {
        sortie::Bolt b;
        b.k = k, b.x = 60.4, b.y = 40.6, b.vx = 86 * std::cos(double(i)), b.vy = 86 * std::sin(double(i));
        fx::bolt(c, b, 0, nullptr);
      });
  for (int i = 0; i < 5; ++i) run("impacto " + std::to_string(i), [&](Pen &c) { fx::littleHit(c, 30, 30, i * .22); });
  for (int i = 0; i < 9; ++i) run("reactor " + std::to_string(i), [&](Pen &c) { fx::reactor(c, 100, 80, .03 + i * .1, i % 2 ? 1 : .6, i); });
  for (int i = 0; i < 5; ++i) run("puntas " + std::to_string(i), [&](Pen &c) { escort::draw(c, 200, 90, i % 2 ? .51 : .186, {double(i), i * .24, i > 3 ? 1. : 0., i}); });
  ck(at == std::size(GOLDEN), "todas las piezas comparadas");
  const double steps[] = {0, .2, .5, .7, .9, 1};
  for (size_t i = 0; i < std::size(POSES); ++i) {
    const auto q = fighter::pose(steps[i], steps[i] * 9, steps[i], 2);
    const auto &g = POSES[i];
    ck(std::abs(q.wing - g.wing) + std::abs(q.top - g.top) + std::abs(q.rail - g.rail) + std::abs(q.slide - g.slide) < 1e-12 && q.loaded == g.loaded, "pose del despliegue " + std::to_string(i));
  }
}
static bool same(const sortie::Frame &a, const sortie::Frame &b) {
  auto foes = [](const sortie::FrameFoe &x, const sortie::FrameFoe &y) { return x.id == y.id && x.x == y.x && x.y == y.y && x.age == y.age && x.shot == y.shot && x.life == y.life && x.flash == y.flash; };
  auto bolts = [](const sortie::FrameBolt &x, const sortie::FrameBolt &y) { return x.k == y.k && x.x == y.x && x.y == y.y && x.vx == y.vx && x.vy == y.vy && x.age == y.age && x.id == y.id; };
  auto sparks = [](const sortie::FrameSpark &x, const sortie::FrameSpark &y) { return x.x == y.x && x.y == y.y && x.t == y.t && x.metal == y.metal; };
  return a.phase == b.phase && a.age == b.age && a.clock == b.clock && a.x == b.x && a.y == b.y && a.laserCD == b.laserCD && a.rail == b.rail && a.spin == b.spin && a.flash == b.flash && a.spawn == b.spawn && a.issued == b.issued && a.down == b.down && a.metalKills == b.metalKills && a.hasLock == b.hasLock && a.lock == b.lock && a.result == b.result &&
         a.foes.size() == b.foes.size() && std::equal(a.foes.begin(), a.foes.end(), b.foes.begin(), foes) && a.bolts.size() == b.bolts.size() && std::equal(a.bolts.begin(), a.bolts.end(), b.bolts.begin(), bolts) && a.sparks.size() == b.sparks.size() && std::equal(a.sparks.begin(), a.sparks.end(), b.sparks.begin(), sparks);
}
struct Stage {
  SortieView view;
  SortieInfo info;
  std::set<std::string> seen;
  Raster paint(const sortie::Sortie &f) {
    const auto before = sortie::snapshot(f);
    const auto stock = f.stock ? std::array<double, 4>{f.stock->hull, f.stock->shield, double(f.stock->laser), double(f.stock->missiles)} : std::array<double, 4>{};
    const Raster out = view.render(f, info);
    ck(same(before, sortie::snapshot(f)) && (!f.stock || stock == std::array<double, 4>{f.stock->hull, f.stock->shield, double(f.stock->laser), double(f.stock->missiles)}), "dibujar no cambia el combate");
    ck(out.w == 480 && out.h == 270, "pantalla logica 480x270");
    for (size_t i = 3; i < out.data.size(); i += 4)
      if (out.data[i] != 255) ck(false, "la escena cubre toda la pantalla");
    for (const auto &l : view.labels) {
      ck(l.x >= 0 && l.y >= 0 && l.x + l.width <= 480 && l.y + 7 * l.size <= 270, "texto fuera de pantalla: " + l.text);
      for (auto ch : startup::unicode(l.text)) ck(ch == ' ' || startup::glyph(ch, true), "glifo inexistente en: " + l.text);
      seen.insert(l.text);
    }
    return out;
  }
  bool shows(const std::string &part) const {
    return std::any_of(view.labels.begin(), view.labels.end(), [&](const SortieView::Label &l) { return l.text.find(part) != std::string::npos; });
  }
};
static int differ(const Raster &a, const Raster &b, int x, int y, int w, int h) {
  int n = 0;
  for (int j = std::max(0, y); j < std::min(a.h, y + h); ++j)
    for (int i = std::max(0, x); i < std::min(a.w, x + w); ++i)
      n += !std::equal(a.data.begin() + (size_t(j) * a.w + i) * 4, a.data.begin() + (size_t(j) * a.w + i) * 4 + 3, b.data.begin() + (size_t(j) * a.w + i) * 4);
  return n;
}
static void scene() {
  alcaudon::Record stock;
  stock.hull = 100, stock.shield = 50, stock.laser = 60, stock.missiles = 6;
  auto f = sortie::newSortie();
  sortie::armForFlight(f, &stock, 0);
  Stage s;
  s.info.to = SortieView::plain("Estación Ñandú");
  ck(s.info.to == "Estacion Nandu", "nombres sin tilde para la fuente");
  s.info.serial = 7;
  s.paint(f);
  ck(s.shows("Contacto en ruta") && s.shows("R 07") && s.shows("Estacion Nandu") && s.shows("3 / Evitar combate"), "aviso de contacto");
  const auto calm = s.paint(f);
  ck(differ(calm, s.paint(f), 0, 0, 480, 270) == 0, "sin reloj no se mueve nada");
  s.info.seconds += .7;
  ck(differ(calm, s.paint(f), 0, 0, 480, 270) > 0, "el radar barre con el reloj visual");
  sortie::changePhase(f, "morph");
  Raster last;
  for (int i = 0; i < 9; ++i) {
    f.age = i * .1;
    const auto now = s.paint(f);
    if (i) ck(differ(last, now, 100, 60, 300, 150) > 200, "el despliegue se ve avanzar " + std::to_string(i));
    last = now;
  }
  ck(s.shows("04 / Armar soporte"), "cuatro movimientos del despliegue");
  sortie::changePhase(f, "fly");
  const auto open = s.paint(f);
  int frames = 0, foeFrames = 0, boom = 0;
  size_t trails = 0, reactors = 0;
  for (; f.phase == "fly" && frames < 4000; ++frames) {
    sortie::Command c;
    c.laser = frames % 3 == 0, c.missile = frames % 110 == 60;
    double ty = 108;
    for (const auto &e : f.foes)
      if (e.life > 0) {
        ty = e.y + 5;
        break;
      }
    c.y = f.y < ty - 2 ? 1 : f.y > ty + 2 ? -1 : 0;
    sortie::flyTick(f, stock, 1 / 60., c);
    s.info.seconds += 1 / 60.;
    const auto now = s.paint(f);
    if (f.phase != "fly") break;
    ck(s.shows(std::to_string(f.down) + " / 3") && s.shows("ESPACIO LASER " + std::to_string(stock.laser)) && s.shows("E MISIL " + std::to_string(stock.missiles)), "marcador igual al modelo");
    for (const auto &e : f.foes)
      if (e.x < 380) {
        ck(differ(open, now, int(e.x * 1.2) - 12, int(e.y * 270 / 210) - 8, 24, 16) > 60, "el enemigo se dibuja donde esta");
        ++foeFrames;
      }
    boom += !s.view.reactors().empty();
    trails = std::max(trails, s.view.trails());
    reactors = std::max(reactors, s.view.reactors().size());
  }
  ck(f.result == "won" && foeFrames > 50 && boom > 40, "combate ganado con enemigos y explosiones a la vista");
  ck(trails >= 1 && trails <= 6 && reactors >= 1 && reactors <= 3, "estelas y reactores acotados");
  s.paint(f);
  ck(s.shows("Ruta despejada") && s.shows("3 chatarras / 3 Fe / 3 Cu") && s.shows("INTRO / Recoger y seguir") && !s.shows("+3"), "victoria con la ultima explosion");
  s.info.seconds += 1.2;
  s.paint(f);
  ck(s.view.reactors().empty() && s.shows("+3"), "despues de la explosion, el recuento");
  // Otro combate empieza limpio aunque reutilice el mismo objeto.
  auto g = sortie::newSortie();
  sortie::armForFlight(g, &stock, 1);
  sortie::changePhase(g, "fly");
  g.clock = 3;
  g.sparks.push_back({200, 80, .1, true});
  g.down = 1;
  s.paint(g);
  ck(s.view.reactors().size() == 1 && s.shows("+1 Fe"), "la baja muestra su metal");
  f = sortie::newSortie();
  sortie::armForFlight(f, &stock, 1);
  s.paint(f);
  ck(s.view.reactors().empty() && s.view.trails() == 0, "sin restos del combate anterior");
  // Sin municion, derrota, pausa y abordaje.
  sortie::changePhase(f, "fly");
  stock.laser = stock.missiles = 0;
  s.paint(f);
  ck(s.shows("Sin municion / INTRO: abordaje"), "aviso de municion agotada");
  f.bolts.push_back({});
  s.paint(f);
  ck(s.shows("ultima salva"), "ultima salva antes del abordaje");
  f.bolts.clear();
  sortie::changePhase(f, "alert");
  s.paint(f);
  ck(s.shows("INTRO / Abordaje") && !s.shows("Evitar"), "la alarma en seco solo ofrece lo que el modelo acepta");
  sortie::changePhase(f, "hold");
  s.paint(f);
  ck(s.shows("INTRO / Abordaje"), "pausa en seco");
  stock.laser = 5;
  s.paint(f);
  ck(s.shows("3 / Dejar el combate"), "pausa con municion");
  f.result = "lost";
  stock.hull = 0;
  sortie::changePhase(f, "result");
  s.paint(f);
  ck(s.shows("Casco a cero") && s.shows("AC-01 fuera de servicio.") && s.shows("INTRO / Seguir el viaje"), "derrota");
  sortie::changePhase(f, "boarding");
  ledger::Boarding board;
  for (int i = 0; i < int(std::size(items::catalog)); ++i) board.pack[items::catalog[i].id] = i % 3 + 1, board.hold[items::catalog[i].id] = 2048;
  s.info.board = &board;
  for (double age : {.2, 1.2, 2.2}) f.age = age, s.paint(f);
  ck(s.seen.count("Intercepcion") && s.seen.count("Esclusas acopladas") && s.seen.count("Transfiriendo carga"), "tres tiempos del abordaje");
  f.age = 3;
  std::set<std::string> rows;
  for (int i = 0; i < 12; ++i, s.info.seconds += 4) {
    s.paint(f);
    ck(s.shows("Total perdido") && s.shows("INTRO / Seguir el viaje"), "recibo del abordaje");
    for (const auto &l : s.view.labels) rows.insert(l.text);
  }
  for (const auto &item : items::catalog) {
    const auto name = SortieView::plain(item.es);
    ck(std::any_of(rows.begin(), rows.end(), [&](const std::string &r) { return r == name || (r.size() > 3 && r.compare(r.size() - 2, 2, "..") == 0 && name.compare(0, r.size() - 2, r, 0, r.size() - 2) == 0); }), "perdida listada: " + name);
  }
  board.pack.clear();
  board.hold.clear();
  s.paint(f);
  ck(s.shows("No se llevaron ninguna unidad."), "abordaje sin perdidas");
  // El cartel nunca promete lo que el port no hace (volver al origen o remolque).
  for (const auto &t : s.seen) ck(t.find("origen") == std::string::npos && t.find("emolque") == std::string::npos, "promesa falsa: " + t);
}
int main() {
  try {
    pieces();
    scene();
    std::cout << "COMBAT278_ART_PASS checks=" << checks << " pieces=" << std::size(GOLDEN) << " ORIGINAL184_RECTANGLES_MODEL_READ_ONLY_NOT_SDL_GL=1\n";
    return 0;
  } catch (const std::exception &e) {
    std::cerr << "COMBAT278_ART_FAIL " << e.what() << '\n';
    return 1;
  }
}

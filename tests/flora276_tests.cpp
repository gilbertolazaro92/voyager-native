//276 · Flora por alcance (ítem de la lista del usuario): plantInReach y
//treeInReach de vegetation.js/world.js 1.8.4 sobre el índice espacial del
//port, y el gesto tap sin puntero (toolTapPressed && !aim → chopTree ||
//recogerPlanta, con drillRun stopped si cosecha) en surface::tool.
//Semántica replicada EXACTA del JS:
//  * plantInReach: d <= mejorD desde mejorD=alcance (borde inclusivo; el
//    empate lo gana el ÚLTIMO candidato en orden original).
//  * treeNear: d < mejorD estricto (el borde exacto a `alcance` NO entra
//    con mejor=null); el empate lo gana el índice MENOR.
//  * chopTree exige onGround (vía ecology::chop); recogerPlanta no.
//  * talado (cut) y planta sin drop se ignoran en ambos.
//El índice solo aporta rendimiento: se demuestra por fuerza bruta que el
//resultado con índice == escaneo lineal de referencia en miles de consultas.
#include "../src/surface_state.hpp"
#include "../src/surface_new_game.hpp"
#include <cmath>
#include <cstdio>
#include <iostream>
using namespace vy;
static int checks = 0;
#define CHECK(cond, msg)                                                                  \
  do {                                                                                    \
    ++checks;                                                                             \
    if (!(cond)) {                                                                        \
      std::printf("FAIL %s (line %d)\n", msg, __LINE__);                                  \
      return 1;                                                                           \
    }                                                                                     \
  } while (0)

static generation::Plant mkPlant(int x, const char*drop = "fiber", int cut = 0) {
  generation::Plant p;
  p.x = x; p.y = 400; p.kind = "hierba"; p.drop = drop; p.cut = cut;
  return p;
}
static generation::Tree mkTree(int x, int cut = 0) {
  generation::Tree t;
  t.x = x; t.y = 400; t.kind = "roble"; t.height = 40; t.width = 10; t.blocks = 2; t.cut = cut;
  return t;
}
// Referencia lineal independiente (la semántica JS escrita otra vez).
static int refPlant(const std::vector<generation::Plant>&ps, double width, double px, double range) {
  int best = -1;
  double bestD = range;
  for (size_t i = 0; i < ps.size(); ++i) {
    if (ps[i].cut || ps[i].drop.empty()) continue;
    double d = std::abs(wrapDelta(px, ps[i].x, width));
    if (d <= bestD) { bestD = d; best = int(i); }
  }
  return best;
}
static int refTree(const std::vector<generation::Tree>&ts, double width, double px, double range) {
  int best = -1;
  double bestD = range;
  size_t bestI = SIZE_MAX;
  for (size_t i = 0; i < ts.size(); ++i) {
    if (ts[i].cut) continue;
    double d = std::abs(wrapDelta(px, ts[i].x, width));
    if (d < bestD || (best >= 0 && d == bestD && i < bestI)) { bestD = d; bestI = i; best = int(i); }
  }
  return best;
}

int main() {
  const double W = 4096; // 256 tiles
  ecology::Tool tool;

  // --- plantInReach: casos dirigidos ---
  {
    std::vector<generation::Plant> ps{mkPlant(1010)};
    auto r = tool.plantInReach(ps, W, 1000, 20);
    CHECK(r && !r->tree && r->index == 0, "276 plant at +10 found");
    CHECK(tool.plantInReach(ps, W, 990, 20).has_value(), "276 plant at exactly +20 edge inclusive");
    CHECK(!tool.plantInReach(ps, W, 988, 20), "276 plant at +22 out of range");
    ps[0].cut = 1;
    CHECK(!tool.plantInReach(ps, W, 1005, 20), "276 cut plant ignored");
    ps[0].cut = 0; ps[0].drop = "";
    CHECK(!tool.plantInReach(ps, W, 1005, 20), "276 dropless plant ignored");
    ps[0].drop = "fiber";
    // empate a igual distancia: gana el último en orden original
    ps.push_back(mkPlant(990));
    auto e = tool.plantInReach(ps, W, 1000, 20);
    CHECK(e && e->index == 1, "276 plant tie keeps last candidate");
    // wrap circular cerca del borde
    std::vector<generation::Plant> pw{mkPlant(5)};
    auto wr = tool.plantInReach(pw, W, W - 8, 20);
    CHECK(wr && wr->index == 0, "276 plant wrap across seam");
  }
  // --- treeInReach: casos dirigidos ---
  {
    std::vector<generation::Tree> ts{mkTree(1015)};
    auto r = tool.treeInReach(ts, W, 1000, 20);
    CHECK(r && r->tree && r->index == 0, "276 tree at +15 found");
    CHECK(tool.treeInReach(ts, W, 994, 22).has_value(), "276 tree at +21 within 22");
    CHECK(!tool.treeInReach(ts, W, 993, 22), "276 tree at exactly +22 edge excluded (treeNear strict)");
    ts[0].cut = 1;
    CHECK(!tool.treeInReach(ts, W, 1005, 22), "276 cut tree ignored");
    ts[0].cut = 0;
    ts.push_back(mkTree(985));
    auto e = tool.treeInReach(ts, W, 1000, 22);
    CHECK(e && e->index == 0, "276 tree tie keeps lowest index");
    std::vector<generation::Tree> tw{mkTree(4)};
    auto wr = tool.treeInReach(tw, W, W - 6, 22);
    CHECK(wr && wr->index == 0, "276 tree wrap across seam");
  }
  // --- consistencia índice vs escaneo lineal (referencia independiente) ---
  {
    Rng rng{12345};
    std::vector<generation::Plant> ps;
    std::vector<generation::Tree> ts;
    for (int i = 0; i < 600; ++i) {
      int x = int(rng.next() * W);
      ps.push_back(mkPlant(x, rng.next() < .15 ? "" : "fiber", rng.next() < .2 ? 1 : 0));
      ts.push_back(mkTree(int(rng.next() * W), rng.next() < .2 ? 1 : 0));
    }
    ecology::Tool t2;
    for (int q = 0; q < 3000; ++q) {
      double px = rng.next() * W;
      double range = q % 3 == 0 ? 20 : q % 3 == 1 ? 22 : 7;
      auto gp = t2.plantInReach(ps, W, px, range);
      int ep = refPlant(ps, W, px, range);
      CHECK((gp ? int(gp->index) : -1) == ep, "276 plant index == linear reference");
      auto gt = t2.treeInReach(ts, W, px, range);
      int et = refTree(ts, W, px, range);
      CHECK((gt ? int(gt->index) : -1) == et, "276 tree index == linear reference");
      if (checks > 4000) break;
    }
    CHECK(t2.plantIndex207.stats().hits + t2.plantIndex207.stats().builds > 0, "276 plant index actually built");
  }
  // --- gesto tap en surface::tool (State real) ---
  {
    auto s = surface::State::open(surface::FreshOrigin{12345, {}}.native());
    s.access.phase = "outside";
    auto pose = [&](double x, bool ground) {
      s.player.x = x; s.player.y = 400; s.player.vx = s.player.vy = 0;
      s.player.onGround = ground; s.vital.fall = 400;
    };
    auto resetFlora = [&] {
      s.vegetation->nativeTrees.clear();
      s.vegetation->nativePlants.clear();
      s.vegetation->forestTrees.clear();
      s.floraTool.destroy(); s.drillRun.reset();
    };
    auto tapInput = [] {
      surface::ToolInput i{.016, true, false, 0, 0, 0, false, true, true};
      return i;
    };
    // árbol al alcance, en suelo → tala instantánea, drill parado
    resetFlora();
    s.vegetation->nativeTrees.push_back(mkTree(2010));
    s.vegetation->forestTrees.push_back(false);
    pose(2000, true);
    auto out = surface::tool(s.toolView(), tapInput(), [](int) { return 1; });
    CHECK(out.floraOwned && out.harvest && out.harvest->tree, "276 tap harvests tree by reach");
    CHECK(out.loot.changed && out.loot.wood == 2, "276 tap tree gives wood");
    CHECK(s.vegetation->nativeTrees[0].cut == 1, "276 tap tree cut flag");
    CHECK(s.drillRun.stopped, "276 tap stops drill chain (stopped)");
    // planta al alcance sin árbol → recogida (fiber)
    resetFlora();
    s.vegetation->nativePlants.push_back(mkPlant(2008));
    pose(2000, true);
    out = surface::tool(s.toolView(), tapInput(), [](int) { return 1; });
    CHECK(out.floraOwned && out.harvest && !out.harvest->tree, "276 tap harvests plant by reach");
    CHECK(out.loot.changed && out.loot.fiber == 1, "276 tap plant gives fiber");
    CHECK(s.vegetation->nativePlants[0].cut == 1, "276 tap plant cut flag");
    // precedencia: árbol antes que planta
    resetFlora();
    s.vegetation->nativeTrees.push_back(mkTree(2006));
    s.vegetation->forestTrees.push_back(false);
    s.vegetation->nativePlants.push_back(mkPlant(1994));
    pose(2000, true);
    out = surface::tool(s.toolView(), tapInput(), [](int) { return 1; });
    CHECK(out.harvest && out.harvest->tree, "276 tap prefers tree over plant");
    // sin nada al alcance → sin cosecha
    resetFlora();
    s.vegetation->nativeTrees.push_back(mkTree(2100));
    s.vegetation->forestTrees.push_back(false);
    pose(2000, true);
    out = surface::tool(s.toolView(), tapInput(), [](int) { return 1; });
    CHECK(!out.floraOwned && !out.harvest, "276 tap with nothing in reach does nothing");
    // árbol al alcance pero en el aire → no tala (denied con feedback)
    resetFlora();
    s.vegetation->nativeTrees.push_back(mkTree(2010));
    s.vegetation->forestTrees.push_back(false);
    pose(2000, false);
    out = surface::tool(s.toolView(), tapInput(), [](int) { return 1; });
    CHECK(out.floraOwned && out.harvest && out.harvest->tree && !out.loot.changed, "276 tap airborne tree denied");
    CHECK(s.vegetation->nativeTrees[0].cut == 0, "276 airborne tree intact");
    CHECK(!s.drillRun.stopped, "276 denied tap does not stop drill");
    // mochila llena → bloqueado, árbol intacto, sin stopped
    resetFlora();
    s.vegetation->nativeTrees.push_back(mkTree(2010));
    s.vegetation->forestTrees.push_back(false);
    for (auto&slot : s.inventory.slots) slot = {7, 64, true};
    pose(2000, true);
    out = surface::tool(s.toolView(), tapInput(), [](int) { return 1; });
    CHECK(out.floraOwned && out.loot.blocked && !out.loot.changed, "276 tap full bag blocked");
    CHECK(s.vegetation->nativeTrees[0].cut == 0, "276 blocked tree intact");
    CHECK(!s.drillRun.stopped, "276 blocked tap does not stop drill");
    // con puntero el tap no cosecha por alcance (manda el gesto mantenido)
    resetFlora();
    s.vegetation->nativeTrees.push_back(mkTree(2010));
    s.vegetation->forestTrees.push_back(false);
    pose(2000, true);
    surface::ToolInput pi{.016, false, true, 0, 0, 0, false, true, true};
    out = surface::tool(s.toolView(), pi, [](int) { return 1; });
    CHECK(!out.harvest, "276 tap with pointer does not instant-harvest");
    CHECK(s.vegetation->nativeTrees[0].cut == 0, "276 pointer tap tree intact");
  }

  std::printf("FLORA276_CPU_PASS checks=%d\n", checks);
  return 0;
}

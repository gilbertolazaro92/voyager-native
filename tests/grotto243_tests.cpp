// Ronda-243: contratos CPU-only del plan de gruta 1.8.1 portado.
// El plan corre UNA vez en prepareFresh sobre el mundo natural (garden/frozen/scorched).
// En carga no se replantea: sólo se reinstala el labio STONE built (installRim).
// Imprime GROTTO243_CPU_PASS.
#include "../src/grotto_field.hpp"
#include "../src/world_generation.hpp"
#include <cstdio>
#include <climits>
using namespace vy;
using namespace vy::grotto;
static int fails = 0;
#define CHECK(cond, msg) do { if (!(cond)) { std::fprintf(stderr, "FAIL %s\n", msg); ++fails; } } while (0)

struct Case {
  generation::Planet planet;
  std::vector<float> crust;
  World edited;
  water::Flow water;
  Case(uint32_t seed, const char *type) : planet([&]{
    generation::Options o; o.seed = seed; o.type = type; return o; }()),
    crust(planet.world.surface), edited(planet.world), water(edited, true) {}
};

static bool makeCase(uint32_t seed, const char *type, std::unique_ptr<Case> &out) {
  out = std::make_unique<Case>(seed, type);
  return true;
}

static void runPlan(Case &c, Output &out) {
  Env e(c.planet, c.edited);
  e.crust = c.crust;
  e.water = &c.water;
  e.spawnX = c.planet.world.spawnX;
  e.shipX = c.planet.world.spawnX + 64;
  e.doorFoot = c.planet.world.spawnX + 24;
  out = plan(e);
}

int main() {
  // Tipos ajenos no planifican.
  {
    std::unique_ptr<Case> c;
    makeCase(7770001, "normal", c);
    Output o; runPlan(*c, o);
    CHECK(!o.record, "normal no planifica");
  }
  // Determinismo y coherencia de registro en jardines.
  size_t withRecord = 0;
  uint32_t recSeeds[64]; int nRec = 0;
  for (uint32_t seed = 900000; seed < 900000 + 24; ++seed) {
    std::unique_ptr<Case> a, b;
    makeCase(seed, "garden", a);
    makeCase(seed, "garden", b);
    Output oa, ob;
    runPlan(*a, oa);
    runPlan(*b, ob);
    CHECK(oa.record.has_value() == ob.record.has_value(), "determinismo record has_value");
    if (oa.record) {
      ++withRecord;
      recSeeds[nRec++] = seed;
      const Record &ra = *oa.record, &rb = *ob.record;
      CHECK(ra.seed == seed && rb.seed == seed, "seed del registro");
      CHECK(ra.w == 256 && ra.h == a->planet.world.rows && rb.w == ra.w, "dims del registro");
      CHECK(ra.beds.size() == rb.beds.size() && ra.forms.size() == rb.forms.size() &&
                ra.lips.size() == rb.lips.size(),
            "deteminismo de tamaños");
      for (size_t i = 0; i < ra.beds.size(); i++)
        CHECK(ra.beds[i].x == rb.beds[i].x && ra.beds[i].y == rb.beds[i].y && ra.beds[i].n == rb.beds[i].n,
              "determinismo de camas");
      for (size_t i = 0; i < ra.forms.size(); i++)
        CHECK(int(ra.forms[i].kind) == int(rb.forms[i].kind) && ra.forms[i].x == rb.forms[i].x &&
                  ra.forms[i].a == rb.forms[i].a && ra.forms[i].b == rb.forms[i].b && ra.forms[i].v == rb.forms[i].v,
              "determinismo de formas");
      // Cotas y sanitización
      CHECK(ra.beds.size() <= 4, "≤4 camas");
      CHECK(ra.forms.size() <= 48, "≤48 formas");
      CHECK(ra.lips.size() <= 1, "≤1 labio");
      CHECK(ra.t == 0, "reloj de goteo en 0 al nacer");
      size_t drips = 0;
      for (const auto &f : ra.forms) {
        CHECK(int(f.kind) >= 0 && int(f.kind) < 10, "kind válido");
        CHECK(f.x >= 0 && f.x < ra.w && f.a >= 0 && f.b > f.a && f.b <= ra.h, "cotas de forma");
        CHECK(f.v >= 0 && f.v < 240, "v en [0,240)");
        if (f.kind == Drip) ++drips;
        if (f.kind == Roots) CHECK(f.depth >= 4 && f.depth <= 8, "depth raíces en [4,8]");
        if (f.kind == Fold) CHECK((f.d == 1 || f.d == -1) && (f.step == 1 || f.step == -1), "fold d/step ±1");
      }
      CHECK(drips >= ra.beds.size(), "cada cama trae una forma drip");
      // Labio built ⇒ celda STONE en el mundo editado
      if (!ra.lips.empty() && ra.lips[0].built) {
        int lx = ra.lips[0].x, ly = ra.lips[0].y;
        CHECK(a->edited.at(lx, ly) == STONE, "labio built: celda STONE en mundo editado");
        CHECK(a->planet.world.at(lx, ly) != STONE, "el natural no se muta");
      }
      // Las camas escriben WATER_FULL/11 celdas en la capa de agua
      size_t full = 0, lip = 0;
      for (const auto &cell : a->water.cells) {
        if (cell.second == int(WATER_FULL)) ++full;
        if (cell.second == int(WATER_LIP)) ++lip;
      }
      CHECK(lip >= ra.beds.size(), "celdas labio (11) ≥ camas");
      CHECK(full + lip >= ra.beds.size(), "hay agua instalada");
    }
  }
  // Al menos una semilla del lote produce gruta (si no, el plan no está vivo).
  CHECK(withRecord > 0, "al menos un jardín produce gruta (semillas 900000..900023)");
  // installRim: celdas built se reponen en una reconstrucción natural.
  int rimCases = 0;
  for (int si = 0; si < nRec; si++) {
    uint32_t seed = recSeeds[si];
    std::unique_ptr<Case> a, b;
    makeCase(seed, "garden", a);
    Output o; runPlan(*a, o);
    if (!o.record || o.record->lips.empty() || !o.record->lips[0].built) continue;
    ++rimCases;
    const Lip &q = o.record->lips[0];
    makeCase(seed, "garden", b); // mundo natural fresco (sin plan)
    CHECK(installRim(b->edited, *o.record), "installRim repone el labio");
    CHECK(b->edited.at(q.x, q.y) == STONE, "installRim escribe STONE");
  }
  // Frozen/scorched: no cuelgan; con registro, solo formas válidas (burbuja/tubo).
  for (uint32_t seed = 910000; seed < 910000 + 12; ++seed) {
    std::unique_ptr<Case> c;
    makeCase(seed, "frozen", c);
    Output o; runPlan(*c, o);
    if (o.record)
      for (const auto &f : o.record->forms)
        CHECK(f.kind == Bubbles, "frozen solo burbujas");
    makeCase(seed, "scorched", c);
    Output o2; runPlan(*c, o2);
    if (o2.record)
      for (const auto &f : o2.record->forms)
        CHECK(f.kind == Tube, "scorched solo tubos");
  }
  // Reloj de goteo: periodo/fase/tips monótonos dentro de cotas.
  {
    Formation q; q.a = 10; q.b = 14; q.v = 3;
    CHECK(tipLength(q) >= 1 && tipLength(q) <= 26, "tipLength acotado");
    CHECK(beadX(q) >= 7 && beadX(q) <= 9, "beadX acotado");
    CHECK(dripPeriod(q) == 96 || dripPeriod(q) == 120 || dripPeriod(q) == 144 || dripPeriod(q) == 180, "periodo válido");
    for (int t = 0; t < 1440; ++t) {
      int ph = dripPhase(q, t);
      CHECK(ph >= 0 && ph < dripPeriod(q), "fase en [0,periodo)");
    }
  }
  if (fails) { std::fprintf(stderr, "GROTTO243_CPU_FAIL fails=%d\n", fails); return 1; }
  std::printf("GROTTO243_CPU_PASS seeds_with_record=%zu rim_cases=%d\n", withRecord, rimCases);
  return 0;
}

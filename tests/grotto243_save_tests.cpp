// Ronda-243: contratos CPU-only del envoltorio v43 del save para el ledger de gruta.
// Espejo de la mecánica SELENE42 (v42): el wrapper externo versiona el Native completo
// (3..42) y viaja SOBRE él; en carga no se replantea nada: sólo se verifica el registro
// (validate-on-parse) y se reinstala el labio STONE built antes del ledger de roturas.
// tree_art/eva_art se incluyen ANTES que scenery/zlib como en main.cpp (zlib define `far`).
#include "../src/tree_art.hpp"
#include "../src/eva_art.hpp"
#include "../src/surface_new_game.hpp"
#include <cstdio>
#include <sstream>
using namespace vy;
using namespace vy::grotto;
static int fails = 0;
#define CHECK(cond, msg) do { if (!(cond)) { std::fprintf(stderr, "FAIL %s\n", msg); ++fails; } } while (0)

static std::string repack(const std::string &raw, const std::string &grottoBody) {
  const std::string header = raw.substr(0, 28);
  auto end = raw.find("\nNATIVE_BYTES ");
  std::string inner = raw.substr(raw.find('\n', end + 1) + 1);
  return header + grottoBody + "NATIVE_BYTES " + std::to_string(inner.size()) + " " +
         std::to_string(saveChecksum(header + grottoBody + inner)) + "\n" + inner;
}

int main() {
  // Round-trip de un jardín con labio built (900006) y uno sin labio (900000).
  for (uint32_t seed : {900000u, 900006u, 900036u, 900050u}) {
    Config c; c.seed = seed; c.planetType = "garden";
    auto p = surface::prepareFresh(c);
    bool has = p.meta.grotto.has_value();
    auto raw = surface::freshNative(c);
    CHECK(raw.rfind("VOYAGER-NATIVE-PROTOTYPE 43\n", 0) == 0, "fresh garden save usa envoltorio v43");
    auto rec = parsePrototype(raw);
    CHECK(rec.version == 43 && rec.grottoLayout >= 3 && rec.grottoLayout <= 42,
          "parse devuelve v43 con layout interno en [3,42] (applyPrototype lo desenvuelve)");
    CHECK(rec.meta.grotto.has_value() == has, "el parse conserva el ledger de gruta");
    auto s = surface::State::open(raw);
    CHECK(s.grotto.has_value() == has, "State::open conserva el ledger de gruta");
    if (has && s.grotto) {
      CHECK(grotto201::same(*p.meta.grotto, *s.grotto), "ledger idéntico tras round-trip");
      if (!s.grotto->lips.empty() && s.grotto->lips[0].built) {
        const auto &q = s.grotto->lips[0];
        CHECK(s.world.at(q.x, q.y) == 3, "labio STONE presente en el mundo restaurado");
      }
    }
  }
  // Planeta legacy (sin gruta): jamás usa v43.
  {
    Config n; n.seed = 900006; n.planetType = "normal";
    auto rawN = surface::freshNative(n);
    CHECK(rawN.rfind("VOYAGER-NATIVE-PROTOTYPE 43\n", 0) != 0, "legacy normal save must not use v43");
    auto rec = parsePrototype(rawN);
    CHECK(!rec.meta.grotto, "legacy normal save carries no grotto ledger");
  }
  // Excavar el labio y guardar: el ledger de roturas conserva la excavación al recargar.
  {
    Config c; c.seed = 900006; c.planetType = "garden";
    auto raw = surface::freshNative(c);
    auto s = surface::State::open(raw);
    const auto &g = *s.grotto;
    int lx = g.lips[0].x, ly = g.lips[0].y;
    s.world.tiles[size_t(ly) * s.world.cols + lx] = 0;
    auto drilled = s.save(true, 1);
    CHECK(drilled.rfind("VOYAGER-NATIVE-PROTOTYPE 43\n", 0) == 0, "drilled save keeps v43");
    auto s2 = surface::State::open(drilled);
    CHECK(s2.world.at(lx, ly) == 0, "labio excavado sigue excavado tras recargar");
  }
  // Tampering: todo registro alterado ha de ser rechazado.
  {
    Config c; c.seed = 900006; c.planetType = "garden";
    auto raw = surface::freshNative(c);
    auto end = raw.find("\nNATIVE_BYTES ");
    std::string ext = raw.substr(28, end - 28);
    std::string badCount = ext;
    size_t pos = badCount.find("FORMS ");
    badCount[pos + 6] = (badCount[pos + 6] == '1' ? '2' : '1');
    bool threw = false;
    try { parsePrototype(repack(raw, badCount)); } catch (const std::exception &) { threw = true; }
    CHECK(threw, "contador FORMS alterado ha de fallar");
    std::string badDeep = ext;
    size_t bed = badDeep.find("\n183 167");
    if (bed != std::string::npos) badDeep.replace(bed + 1, 7, "183 20 8");
    threw = false;
    try { parsePrototype(repack(raw, badDeep)); } catch (const std::exception &) { threw = true; }
    CHECK(threw, "cama por encima del suelo ha de fallar");
    threw = false;
    try { parsePrototype(repack(raw, ext + "X\n")); } catch (const std::exception &) { threw = true; }
    CHECK(threw, "bytes sobrantes en la extensión ha de fallar");
    std::string badCrc = raw;
    size_t nb = badCrc.rfind("NATIVE_BYTES ");
    badCrc[nb + 20] = badCrc[nb + 20] == '0' ? '1' : '0';
    threw = false;
    try { parsePrototype(badCrc); } catch (const std::exception &) { threw = true; }
    CHECK(threw, "checksum alterado ha de fallar");
  }
  if (fails) { std::fprintf(stderr, "GROTTO243_SAVE_FAIL fails=%d\n", fails); return 1; }
  std::printf("GROTTO243_SAVE_PASS\n");
  return 0;
}

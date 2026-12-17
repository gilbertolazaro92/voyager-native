// Ronda-242: contratos CPU-only del plumb drillBeam/robotBeam 1.8.1 (sin SDL/GL).
// Bed loop de la broca SIA (bed("drillBeam",...): level .36, rate .90+.28·progreso, pan al tile)
// con cintura de heartbeat (lease .19 s como el jet) y cableado de robotBeam (pulso del rover de
// ruedas, 1.8.1 patrol·138) sobre el canal field bus 6. Imprime AUDIO242_CPU_PASS.
#include "foley_audio.hpp"
#include "recorded_music.hpp"
#include <cmath>
#include <cstdio>
#include <string>

static int fails = 0;
#define CHECK(cond, msg) do { if (!(cond)) { std::fprintf(stderr, "FAIL %s\n", msg); ++fails; } } while (0)

int main(int argc, char **argv) {
  const char *root = argc > 1 ? argv[1] : "assets";

  auto st = vy::recorded::setRoot(root);
  CHECK(st.decoded == 146, "decoded==146");
  CHECK(st.failed == 0 && st.missing == 0, "sin fallos ni ausentes");

  const auto &bank = vy::foley::bank();
  CHECK(bank.size() <= vy::foley::CUE_CAPACITY, "bank <= CUE_CAPACITY");
  CHECK(vy::foley::index("drillBeam") >= 0, "drillBeam resuelve en el bank");
  CHECK(vy::foley::index("robotBeam") >= 0, "robotBeam resuelve en el bank");
  CHECK(bank[size_t(vy::foley::index("drillBeam"))].family == 6, "drillBeam canal field (6) 1.8.1");
  CHECK(bank[size_t(vy::foley::index("robotBeam"))].family == 6, "robotBeam canal field (6) 1.8.1");

  // Bed de la broca: bucle persistente con heartbeat; liberación limpia.
  {
    vy::foley::Mixer m;
    m.open = true;
    m.visible = true;
    m.driveDrill(.36, 1.04, .3);
    CHECK(m.drillCommand, "driveDrill inicia el bed");
    CHECK(std::abs(m.drillLevel - .36) < 1e-12, "nivel .36 (llamada 1.8.1)");
    CHECK(std::abs(m.drillRate - 1.04) < 1e-12, "rate 1.04 (.90+.28·progreso)");
    double l = 0, r = 0;
    bool anyDrillVoice = false;
    for (int f = 0; f < 30; ++f) { // ~0.5 s a 60 Hz (el host toca driveDrill cada tick)
      m.driveDrill(.36, 1.04, .3);
      for (int i = 0; i < vy::foley::RATE / 60; ++i) {
        m.sample(l, r, vy::foley::RATE);
        for (const auto &v : m.voices)
          if (v.id >= 0 && v.drill)
            anyDrillVoice = true;
      }
    }
    CHECK(m.drillGrains >= 3, "grano emitido con cadencia .1 s");
    CHECK(anyDrillVoice, "voz drill dedicada activa durante el bed");
    // pan/rate en cotas pedidas por la llamada 1.8.1
    m.driveDrill(.36, 5.0, -9.0);
    CHECK(m.drillRate == 1.9, "rate clampleado a 1.9");
    CHECK(m.drillPan == -1.0, "pan clampleado a -1");
    // soltar: libera el bed y apaga las voces drill
    m.driveDrill(0, 1, 0);
    CHECK(!m.drillCommand, "driveDrill(0) libera el bed");
    CHECK(m.drillLevel == 0, "nivel a 0 tras liberar");
    for (int i = 0; i < vy::foley::RATE / 10; ++i)
      m.sample(l, r, vy::foley::RATE);
    int active = 0;
    for (const auto &v : m.voices)
      if (v.id >= 0 && v.drill)++active;
    CHECK(active == 0, "voces drill apagadas tras la liberación");
  }
  // Heartbeat: sin toques de sim, el lease .19 s suelta el bed (como el jet).
  {
    vy::foley::Mixer m;
    m.open = true;
    m.visible = true;
    m.driveDrill(.36, 1.0, 0);
    double l = 0, r = 0;
    for (int i = 0; i < vy::foley::RATE * 3 / 10; ++i)
      m.sample(l, r, vy::foley::RATE);
    CHECK(!m.drillCommand, "lease .19 s suelta un bed sin mantenimiento");
  }
  // Nivel bajo .002 libera (semántica bed() 1.8.1, level<0.002 ⇒ release).
  {
    vy::foley::Mixer m;
    m.open = true;
    m.visible = true;
    m.driveDrill(.001, 1.0, 0);
    CHECK(!m.drillCommand, "level<.002 no inicia el bed");
  }
  // El bed no alimenta los slots del jet ni los de play(): grano drill sólo en 16/17.
  {
    vy::foley::Mixer m;
    m.open = true;
    m.visible = true;
    m.driveJet(0.6, false);
    m.driveDrill(.36, 1.0, 0);
    double l = 0, r = 0;
    for (int f = 0; f < 30; ++f) {
      m.driveJet(0.6, false);
      m.driveDrill(.36, 1.0, 0);
      for (int i = 0; i < vy::foley::RATE / 60; ++i)
        m.sample(l, r, vy::foley::RATE);
    }
    CHECK(m.grains > 0 && m.drillGrains > 0, "jet y drill beds conviven en slots dedicados");
  }
  if (fails) { std::fprintf(stderr, "AUDIO242_CPU_FAIL fails=%d\n", fails); return 1; }
  std::printf("AUDIO242_CPU_PASS decoded=%d bank=%zu wires=2\n", st.decoded, bank.size());
  return 0;
}

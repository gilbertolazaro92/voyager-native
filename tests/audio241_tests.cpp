// Ronda-241: contratos CPU-only del audio cableado 1.8.1 (sin SDL/GL).
// Verifica el bank recorded con los cues cableados en la ronda, las familias
// de canal 1.8.1 (field bus → canal 6), las máquinas de estado puras de
// src/audio241.hpp y el decode completo del bank 146. Imprime AUDIO241_CPU_PASS.
#include "foley_audio.hpp"
#include "recorded_music.hpp"
#include "mineral_cue.hpp"
#include "audio241.hpp"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <string>

static int fails = 0;
#define CHECK(cond, msg) do { if (!(cond)) { std::fprintf(stderr, "FAIL %s\n", msg); ++fails; } } while (0)

int main(int argc, char **argv) {
  const char *root = argc > 1 ? argv[1] : "assets"; // ruta al directorio assets

  auto st = vy::recorded::setRoot(root);
  CHECK(st.decoded == 146, "decoded==146");
  CHECK(st.failed == 0, "failed==0");
  CHECK(st.missing == 0, "missing==0");

  const auto &bank = vy::foley::bank();
  CHECK(bank.size() == 146, "bank sigue conteniendo los 146 clips");
  CHECK(bank.size() <= vy::foley::CUE_CAPACITY, "bank <= CUE_CAPACITY");
  for (const auto &s : bank) CHECK(s.family >= 1 && s.family <= 8, ("family en rango: " + s.id).c_str());

  // Todos los ids cableados en la ronda-241 resuelven en el bank.
  const char *wired241[] = {
      "struts", "unfold", "pressure", "habReady",          // hábitat (bordes 0.07/0.3/0.64/1)
      "treeChop", "minePlant", "mineCrystal",              // flora (árbol, planta)
      "toolShot", "toolLock", "toolReady", "toolSwitch",   // screw / SIA
      "robotAlert", "robotShot", "robotBurst",             // encuentro (aviso, disparo, derribo)
      "pursuitServo", "wall", "shieldHit", "shieldBreak", "suitHit",
      "pickupItem", "pickupHeart",                          // loot
      "fallHit", "lavaSplash", "lavaBurn", "waterSplash",
      "kitMotor", "orePress", "bayCraft", "jumpLaunch", "switchOn",
      "radarRisk", "radarSafe", "dry", "reserve",
  };
  for (const char *id : wired241) CHECK(vy::foley::index(id) >= 0, ("index>=0: " + std::string(id)).c_str());

  // Canales 1.8.1 (field bus) cableados por recordedFamily → canal 6 (herramientas/combate).
  const char *chan6[] = {"toolShot", "toolLock", "toolSwitch", "robotAlert",
                         "robotShot", "robotBurst", "pursuitServo", "wall",
                         "shieldHit", "shieldBreak", "suitHit", "treeChop", "fallHit"};
  for (const char *id : chan6) {
    int k = vy::foley::index(id);
    CHECK(k >= 0 && bank[size_t(k)].family == 6, ("canal 6: " + std::string(id)).c_str());
  }
  // Kit/escritorio ORBE sigue en su canal UI (7); salto sigue en nave (4).
  CHECK(bank[size_t(vy::foley::index("kitMotor"))].family == 4, "kitMotor canal 4");
  CHECK(bank[size_t(vy::foley::index("jumpLaunch"))].family == 4, "jumpLaunch canal 4");
  CHECK(bank[size_t(vy::foley::index("switchOn"))].family == 7, "switchOn canal 7");
  CHECK(bank[size_t(vy::foley::index("radarRisk"))].family == 7 &&
            bank[size_t(vy::foley::index("radarSafe"))].family == 7,
        "radar canal 7");
  CHECK(bank[size_t(vy::foley::index("struts"))].family == 3 &&
            bank[size_t(vy::foley::index("unfold"))].family == 3,
        "hábitat struts/unfold canal 3 (mapa 240 intacto)");
  CHECK(bank[size_t(vy::foley::index("pressure"))].family == 4 &&
            bank[size_t(vy::foley::index("habReady"))].family == 7,
        "hábitat pressure canal 4 / habReady canal 7 (mapa 240 intacto)");
  CHECK(bank[size_t(vy::foley::index("toolReady"))].family == 7, "toolReady canal 7 (synth interior 240)");
  CHECK(bank[size_t(vy::foley::index("waterSplash"))].family == 5 &&
            bank[size_t(vy::foley::index("lavaSplash"))].family == 5,
        "agua/lava canal 5");

  // Máquinas de estado puras (src/audio241.hpp): bordes de hábitat.
  {
    vy::expedition::audio241::HabitatEdges h;
    CHECK(h.step(0.5) == 0, "hábitat: primera observación fija la base");
    CHECK(h.step(0.04) == 0, "hábitat: antes del primer borde no cruza");
    CHECK(h.step(0.07) == 0b0001, "hábitat: cruza 0.07→struts");
    CHECK(h.step(0.30) == 0b0010, "hábitat: cruza 0.3→unfold");
    CHECK(h.step(0.64) == 0b0100, "hábitat: cruza 0.64→pressure");
    CHECK(h.step(0.99) == 0, "hábitat: sin doble 1.0");
    CHECK(h.step(1.0) == 0b1000, "hábitat: cruza 1.0→habReady");
    vy::expedition::audio241::HabitatEdges h2;
    CHECK(h2.step(0.66) == 0, "hábitat: carga a medio construir fija base sin sonar");
    CHECK(h2.step(1.0) == 0b1000, "hábitat: desde base previa solo salta el 1.0");
    CHECK(h2.step(1.0) == 0, "hábitat: no repite bordes ya cruzados");
  }
  // Risk dwell (1.8.1 RiskChime: 0.26 s estable; rdSafe→riesgo y vuelta).
  {
    vy::expedition::audio241::RiskDwell r;
    CHECK(r.step(false, -1, 1.0) == vy::expedition::audio241::RiskDwell::None, "riesgo: radar apagado reinicia");
    CHECK(r.step(true, 1, 0.1) == vy::expedition::audio241::RiskDwell::None, "riesgo: cambio de lectura sin dwell no suena");
    CHECK(r.step(true, 1, 0.15) == vy::expedition::audio241::RiskDwell::None, "riesgo: dwell acumulado 0.25<0.26");
    CHECK(r.step(true, 1, 0.02) == vy::expedition::audio241::RiskDwell::Risk, "riesgo: dwell 0.27 cumplido emite risk");
    CHECK(r.step(true, 1, 0.5) == vy::expedition::audio241::RiskDwell::None, "riesgo: estable no repite");
    CHECK(r.step(true, 0, 0.1) == vy::expedition::audio241::RiskDwell::None, "riesgo: cambio a safe reinicia dwell");
    CHECK(r.step(true, 0, 0.2) == vy::expedition::audio241::RiskDwell::Calm, "riesgo: vuelta a safe emite safe");
    CHECK(r.step(true, 0, 0.5) == vy::expedition::audio241::RiskDwell::None, "riesgo: safe estable no repite");
    CHECK(r.step(false, -1, 1.0) == vy::expedition::audio241::RiskDwell::None, "riesgo: apagar reinicia por completo");
    CHECK(r.step(true, 1, 0.05) == vy::expedition::audio241::RiskDwell::None, "riesgo: tras reset la lectura vuelve a contar desde cero");
  }
  // Lava: entrada + orquestado de quemado 0.65 s con pitch alterno.
  {
    vy::expedition::audio241::LavaSizzle l;
    CHECK(l.step(false, 0.016) == vy::expedition::audio241::LavaSizzle::None, "lava: fuera no suena");
    CHECK(l.step(true, 0.016) == vy::expedition::audio241::LavaSizzle::Enter, "lava: Enter");
    CHECK(l.step(true, 0.1) == vy::expedition::audio241::LavaSizzle::None, "lava: re-quemado aún no");
    CHECK(l.step(true, 0.6) == vy::expedition::audio241::LavaSizzle::Reburn, "lava: re-quemado tras 0.65");
    CHECK(l.flip, "lava: alterna pitch");
    CHECK(l.step(true, 0.7) == vy::expedition::audio241::LavaSizzle::Reburn, "lava: segundo re-quemado");
    CHECK(!l.flip, "lava: pitch alterna de vuelta");
    CHECK(l.step(false, 0.016) == vy::expedition::audio241::LavaSizzle::None, "lava: salir no suena");
    CHECK(l.step(true, 0.016) == vy::expedition::audio241::LavaSizzle::Enter, "lava: re-entrada tras salir = Enter");
  }
  // Agua: Enter/Exit por flancos.
  {
    vy::expedition::audio241::WaterEdge w;
    CHECK(w.step(false) == vy::expedition::audio241::WaterEdge::None, "agua: fuera nada");
    CHECK(w.step(true) == vy::expedition::audio241::WaterEdge::Enter, "agua: Enter");
    CHECK(w.step(true) == vy::expedition::audio241::WaterEdge::None, "agua: estable no repite");
    CHECK(w.step(false) == vy::expedition::audio241::WaterEdge::Exit, "agua: Exit");
  }
  if (fails) { std::fprintf(stderr, "AUDIO241_CPU_FAIL fails=%d\n", fails); return 1; }
  std::printf("AUDIO241_CPU_PASS decoded=%d bank=%zu wires=%zu\n", st.decoded, bank.size(),
              sizeof(wired241) / sizeof(wired241[0]));
  return 0;
}

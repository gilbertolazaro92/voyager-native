// Ronda-243: contratos CPU-only de la reentrada 1.8.1 (modelo puro + cue grabada).
// Espejo fiel de src/game/reentry.js: desdeEspacio sólo en "espacio", perdido al tocar tierra;
// cae exige vy>VEL_MIN(95), altitude<1100 y altitude>30; nivel→objetivo con constante 5; rumble
// con cadencia .22 s y nivel>.25. Imprime REENTRY243_CPU_PASS.
#include "reentry.hpp"
#include "foley_audio.hpp"
#include "recorded_music.hpp"
#include <cstdio>
#include <cmath>
#include <string>

static int fails = 0;
#define CHECK(cond, msg) do { if (!(cond)) { std::fprintf(stderr, "FAIL %s\n", msg); ++fails; } } while (0)

int main(int argc, char **argv) {
  const char *root = argc > 1 ? argv[1] : "assets";

  // El grabado reentryRumble existe en el bank y vive en el canal 3 (ship) 1.8.1.
  auto st = vy::recorded::setRoot(root);
  CHECK(st.decoded == 146 && st.failed == 0 && st.missing == 0, "decoded==146");
  int k = vy::foley::index("reentryRumble");
  CHECK(k >= 0, "reentryRumble resuelve en el bank");
  CHECK(k >= 0 && vy::foley::bank()[size_t(k)].family == 3, "reentryRumble canal 3 (ship)");

  using vy::reentry::Model;
  // Arranque: sin órbita no arde.
  {
    Model m;
    CHECK(m.nivel == 0 && !m.desdeEspacio, "arranque apagado");
    m.update(false, false, 150, 800, 1. / 60);
    CHECK(m.nivel == 0, "sin haber estado en órbita no se calienta");
    for (int i = 0; i < 600; ++i)
      m.update(false, false, 150, 800, 1. / 60);
    CHECK(m.nivel == 0, "sin órbita previa sigue apagado");
  }
  // Órbita fija desdeEspacio; al salir con vy alto y altitud acotada arde.
  {
    Model m;
    for (int i = 0; i < 30; ++i)
      m.update(true, false, 0, 1150, 1. / 60);
    CHECK(m.desdeEspacio, "la órbita fija desdeEspacio");
    for (int i = 0; i < 240; ++i)
      m.update(false, false, 150, 800, 1. / 60); // cae rápido: objetivo (150-95)/190
    CHECK(m.nivel > .25, "cae desde órbita: nivel sube por encima del umbral de trueno");
    CHECK(m.nivel <= 1.0, "nivel acotado a 1");
    // objetivo(150) = .2895; aproximación exponencial con tasa 5 debe acercarse
    CHECK(m.nivel > .2 && m.nivel < .32, "nivel converge al objetivo (vy-95)/190");
  }
  // vy bajo: no arde aunque venga de órbita.
  {
    Model m;
    for (int i = 0; i < 30; ++i)
      m.update(true, false, 0, 1150, 1. / 60);
    for (int i = 0; i < 600; ++i)
      m.update(false, false, 90, 800, 1. / 60);
    CHECK(m.nivel < .02, "vy<=95 no arde");
  }
  // Altitud demasiado alta o demasiado baja: sin burn.
  {
    Model m;
    for (int i = 0; i < 10; ++i)
      m.update(true, false, 0, 1150, 1. / 60);
    for (int i = 0; i < 120; ++i)
      m.update(false, false, 150, 1150, 1. / 60); // altitude>TOP
    CHECK(m.nivel < .02, "fuera de altitud alta no arde");
    for (int i = 0; i < 120; ++i)
      m.update(false, false, 150, 25, 1. / 60); // altitude<BOTTOM
    CHECK(m.nivel < .02, "rozando el suelo no arde");
  }
  // Tocar tierra pierde desdeEspacio y el nivel decae a 0.
  {
    Model m;
    for (int i = 0; i < 30; ++i)
      m.update(true, false, 0, 1150, 1. / 60);
    for (int i = 0; i < 480; ++i)
      m.update(false, false, 150, 800, 1. / 60);
    CHECK(m.nivel > .2, "ardía en la caída");
    m.update(false, true, 0, 10, 1. / 60); // landed: pierde desdeEspacio
    CHECK(!m.desdeEspacio, "al aterrizar pierde desdeEspacio");
    for (int i = 0; i < 600; ++i)
      m.update(false, false, 0, 800, 1. / 60); // objetivo 0: apaga
    CHECK(m.nivel == 0, "nivel cae a cero tras el aterrizaje");
  }
  // El rumble sólo en nivel>.25 y con cadencia >.22 s.
  {
    Model m;
    for (int i = 0; i < 30; ++i)
      m.update(true, false, 0, 1150, 1. / 60);
    for (int i = 0; i < 480; ++i)
      m.update(false, false, 150, 800, 1. / 60);
    CHECK(m.nivel > .25, "nivel>.25 listo");
    int shots = 0;
    for (int i = 0; i < 600; ++i) { // 10 s a 60 Hz
      m.update(false, false, 150, 800, 1. / 60);
      if (m.rumble(1. / 60))
        ++shots;
    }
    CHECK(shots >= 35 && shots <= 50, "cadencia ~.22 s (45/10 s) con jitter de ticks");
    Model cool;
    CHECK(!cool.rumble(1. / 60), "apagado no suena");
  }
  // dt muy grande se limita internamente; NaN no envenena el estado.
  {
    Model m;
    m.update(true, false, 0, 1150, std::nan(""));
    CHECK(m.t == 0 && m.nivel == 0, "NaN no altera el estado");
  }
  if (fails) { std::fprintf(stderr, "REENTRY243_CPU_FAIL fails=%d\n", fails); return 1; }
  std::printf("REENTRY243_CPU_PASS decoded=%d wires=1\n", st.decoded);
  return 0;
}

//276 · Los 4 cues pendientes del inventario central (chartStamp, drillTick,
//hazardBurn, mineOre) cableados sobre comportamiento existente:
//  * drillTick — pulso grabado de ToolSounds (clásico) sustituyendo el tone
//    sintético cuando el bus admite el clip; el tone queda de respaldo.
//  * chartStamp — LandfallStamp (audio241): una vez al entrar en
//    touchdown/landed (landfall web 1.8.4: play('chartStamp',.36)).
//  * hazardBurn — companion de LavaSizzle: suena en cada reburn (gemelo de
//    lavaBurn .4, pitch alterno .93/1.07), nunca fuera de la lava.
//  * mineOre — variante mineral junto a mineralCue en tile 3 (journey_soundscape
//    y toolFeedback clásico); aquí se verifican las tablas de enrutado.
//La lógica fina del soundscape journey se verifica estáticamente en
//tools/check-ci276.py (call-sites + gains); este contrato cubre los
//observadores templados del clásico con buses simulados.
#include "../src/action_sound.hpp"
#include "../src/audio241.hpp"
#include "../src/foley_audio.hpp"
#include <cmath>
#include <cstdio>
#include <vector>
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

struct RecBus {
  struct Call { std::string id; double gain, pan, pitch; };
  std::vector<Call> plays;
  int tones = 0;
  bool admitPlay = true, admitTone = true;
  bool play(const char* id, double gain = 1, double pan = 0, double pitch = 1) {
    if (!admitPlay) return false;
    plays.push_back({id, gain, pan, pitch});
    return true;
  }
  bool tone(double, double, bool, double, bool, int) {
    if (!admitTone) return false;
    ++tones;
    return true;
  }
  int count(const char* id) const {
    int n = 0;
    for (auto& c : plays) if (c.id == id) ++n;
    return n;
  }
};

int main() {
  using namespace expedition::audio241;

  // --- drillTick: ToolSounds emite el clip grabado en su cadencia .11 s ---
  {
    sound::ToolSounds ts;
    ts.reset(7);
    RecBus bus;
    for (int i = 0; i < 40; ++i) ts.step(true, 1.0 / 60, bus);
    CHECK(bus.count("drillTick") >= 3, "276 drillTick pulse repeats while firing");
    CHECK(bus.tones == 0, "276 recorded drillTick replaces synthetic tone when admitted");
    CHECK(ts.admitted >= 3, "276 ToolSounds admitted counts drillTick pulses");
    for (auto& c : bus.plays)
      if (c.id == "drillTick") CHECK(std::abs(c.gain - .18) < 1e-9, "276 drillTick gain .18");
    // Sin clip admitido, el tone sintético histórico sigue como respaldo.
    RecBus bus2;
    bus2.admitPlay = false;
    sound::ToolSounds ts2;
    ts2.reset(7);
    for (int i = 0; i < 40; ++i) ts2.step(true, 1.0 / 60, bus2);
    CHECK(bus2.count("drillTick") == 0 && bus2.tones >= 3, "276 tone fallback when clip refused");
    // Sin disparar, silencio.
    RecBus bus3;
    sound::ToolSounds ts3;
    ts3.reset(7);
    for (int i = 0; i < 40; ++i) ts3.step(false, 1.0 / 60, bus3);
    CHECK(bus3.plays.empty() && bus3.tones == 0, "276 no drillTick while idle");
  }

  // --- chartStamp: LandfallStamp (audio241), una vez por vuelo en
  // touchdown/landed; se rearma al salir de esas fases. Lo consumen el
  // soundscape journey y el clásico (main.cpp); AccessSounds conserva su
  // pin dorado 1.6.7 intacto.
  {
    LandfallStamp lf;
    CHECK(!lf.step("descent"), "276 no chartStamp in descent");
    CHECK(lf.step("touchdown"), "276 chartStamp on first touchdown (landfall web)");
    CHECK(!lf.step("touchdown"), "276 chartStamp once per flight");
    CHECK(!lf.step("landed"), "276 chartStamp not repeated at landed");
    CHECK(!lf.step("opening"), "276 no chartStamp leaving ground phases");
    CHECK(lf.step("landed"), "276 chartStamp re-arms for the next flight");
    lf.reset();
    CHECK(lf.step("landed"), "276 reset re-arms stamp");
  }

  // --- hazardBurn companion: LavaSizzle reburn ⇒ gemelo .4 con pitch alterno ---
  {
    LavaSizzle lz;
    // Entrada: lavaSplash+lavaBurn; hazardBurn NO suena en la entrada (companion es de reburn).
    CHECK(lz.step(true, 1.0 / 60) == LavaSizzle::Enter, "276 lava enter edge");
    double lastPitch = 0;
    int reburns = 0;
    for (int i = 0; i < 300; ++i) {
      int e = lz.step(true, 1.0 / 60);
      if (e == LavaSizzle::Reburn) {
        ++reburns;
        double pitch = lz.flip ? .93 : 1.07; // companion en el soundscape (flip=!flip ya aplicado)
        CHECK(pitch != lastPitch, "276 hazardBurn pitch alternates .93/1.07");
        lastPitch = pitch;
      }
    }
    CHECK(reburns >= 4, "276 reburn cadence .65 s produces companions");
    // Fuera de la lava: None y estado limpio.
    CHECK(lz.step(false, 1.0 / 60) == LavaSizzle::None, "276 lava exit silent");
    CHECK(lz.step(false, 1.0 / 60) == LavaSizzle::None, "276 hazardBurn never outside lava");
    lz.reset();
  }

  // --- enrutado de bus (familia 6 field) de los 4 ids ---
  {
    CHECK(foley::recordedFamily("drillTick") == 6, "276 drillTick family 6");
    CHECK(foley::recordedFamily("hazardBurn") == 6, "276 hazardBurn family 6");
    CHECK(foley::recordedFamily("chartStamp") == 7, "276 chartStamp family 7 (effects por defecto)");
    CHECK(foley::recordedFamily("mineOre") == 6, "276 mineOre family 6 (prefijo mine)");
  }

  std::printf("CUES276_CPU_PASS checks=%d\n", checks);
  return 0;
}

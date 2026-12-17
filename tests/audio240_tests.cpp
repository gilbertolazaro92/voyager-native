// Ronda-240: contratos CPU-only del bus de audio grabado 1.8.1 (sin SDL/GL).
// Decodifica assets/audio con vy::recorded::setRoot, verifica el bank foley completo
// (146 clips, ninguno vacío), la tabla mineralCue 1.8.1 y la carga de los 13 MIDI
// en el motor TinySoundFont. Imprime AUDIO240_CPU_PASS y sale 0 si todo cuadra.
#include "foley_audio.hpp"
#include "recorded_music.hpp"
#include "mineral_cue.hpp"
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
  CHECK(bank.size() == 146, "bank contiene los 146 clips");
  CHECK(bank.size() <= vy::foley::CUE_CAPACITY, "bank <= CUE_CAPACITY");
  size_t nonzero = 0;
  for (const auto &s : bank) {
    CHECK(s.family >= 1 && s.family <= 8, ("family en rango: " + s.id).c_str());
    bool nz = false;
    for (float f : s.pcm) if (f != 0.f) { nz = true; break; }
    if (nz) ++nonzero; else std::fprintf(stderr, "FAIL clip silencioso: %s\n", s.id.c_str()), ++fails;
  }
  CHECK(nonzero == 146, "los 146 clips tienen señal");

  // Los clips que antes eran silencio (no había synth twin): ahora resuelven.
  CHECK(vy::foley::index("acRay") >= 0, "acRay en bank");
  CHECK(vy::foley::index("mineGold") >= 0, "mineGold en bank");
  CHECK(vy::foley::index("warpTravel") >= 0, "warpTravel en bank");
  CHECK(vy::foley::index("warpArrive") >= 0, "warpArrive en bank");
  CHECK(vy::foley::index("kitDrop") >= 0, "kitDrop en bank");
  CHECK(vy::foley::index("orePress") >= 0, "orePress en bank");
  CHECK(vy::foley::index("turbine") >= 0 && vy::foley::index("room") >= 0, "beds en bank");
  // Canales documentados para clips recorded-only
  CHECK(bank[size_t(vy::foley::index("acRay"))].family == 6, "acRay canal 6 (combate)");
  CHECK(bank[size_t(vy::foley::index("mineGold"))].family == 6, "mineGold canal 6 (herramientas)");
  CHECK(bank[size_t(vy::foley::index("warpTravel"))].family == 3, "warpTravel canal 3 (nave)");
  CHECK(bank[size_t(vy::foley::index("uiTick"))].family == 7, "uiTick canal 7 (interfaz)");
  CHECK(bank[size_t(vy::foley::index("drillBeam"))].family == 6, "drillBeam canal 6 (herramientas)");
  CHECK(bank[size_t(vy::foley::index("jumpLaunch"))].family == 4, "jumpLaunch canal 4 (jetpack)");

  // Tabla mineralCue 1.8.1 (world.js, tag v1.8.1)
  using vy::sound::mineralCue;
  CHECK(std::strcmp(mineralCue(14, ""), "mineIolite") == 0, "iolite");
  CHECK(std::strcmp(mineralCue(15, ""), "mineThermoxite") == 0, "termoxita");
  CHECK(std::strcmp(mineralCue(16, ""), "mineVesperite") == 0, "vesperita");
  CHECK(std::strcmp(mineralCue(13, ""), "mineCrystal") == 0, "cristal");
  CHECK(std::strcmp(mineralCue(10, ""), "mineCopper") == 0, "cobre");
  CHECK(std::strcmp(mineralCue(11, ""), "mineIron") == 0, "hierro");
  CHECK(std::strcmp(mineralCue(12, ""), "mineGold") == 0, "oro");
  CHECK(std::strcmp(mineralCue(6, ""), "mineSnow") == 0, "nieve");
  CHECK(std::strcmp(mineralCue(7, ""), "mineIce") == 0, "hielo");
  CHECK(std::strcmp(mineralCue(4, ""), "mineSand") == 0, "arena");
  CHECK(std::strcmp(mineralCue(8, ""), "mineAsh") == 0, "ceniza");
  CHECK(std::strcmp(mineralCue(5, ""), "mineSandstone") == 0, "arenisca");
  CHECK(std::strcmp(mineralCue(1, ""), "mineSoil") == 0, "hierba→suelo");
  CHECK(std::strcmp(mineralCue(2, ""), "mineSoil") == 0, "tierra→suelo");
  CHECK(std::strcmp(mineralCue(3, ""), "mineStone") == 0, "piedra→stone");
  CHECK(std::strcmp(mineralCue(0, "termoxita"), "mineThermoxite") == 0, "item prevalece");

  // Motor MIDI (TinySoundFont + SF3): los 13 tracks cargan; el motor renderiza señal.
  vy::music181::Engine eng;
  CHECK(eng.open(std::string(root) + "/audio/runtime/music"), "MIDI open");
  CHECK(eng.ready(), "MIDI ready");
  for (int i = 0; i < vy::music181::kTracks; ++i)
    CHECK(eng.hasTrack(i), vy::music181::kTrackName[i]);
  CHECK(eng.seconds[vy::music181::kCombat] > 25.0 && eng.seconds[vy::music181::kCombat] < 26.0, "combat ~25.6s");
  CHECK(eng.seconds[vy::music181::kIntro] > 31.0 && eng.seconds[vy::music181::kIntro] < 33.0, "intro ~32s");
  eng.select(0, 0.02);
  double acc = 0;
  for (int i = 0; i < 22050 / 2; ++i) acc += std::fabs(eng.nextFrame());
  CHECK(acc > 100.0, "el motor renderiza señal no nula en el primer 0.5s de template");

  if (fails) { std::fprintf(stderr, "AUDIO240_CPU_FAIL fails=%d\n", fails); return 1; }
  std::printf("AUDIO240_CPU_PASS decoded=%d bank=%zu tracks=%d\n", st.decoded, bank.size(), vy::music181::kTracks);
  return 0;
}

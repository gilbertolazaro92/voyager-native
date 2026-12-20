//257: COMBAT orbital (combat.mid) como música del asalto AC-01 del trayecto
//pagado — la pista que faltaba del lote 1.8.1 (13 MIDI, verificados en
//ronda-240) y que ninguna costura del port reproducía hasta esta ronda.
//
//Contratos CPU (sin SDL/GL; el seam de JourneyAudio se verifica por CI y por
//tools/check-combat257.py):
//  (1) hoja de constantes verbatim: kTracks==13; kCombat==11; kIntro==12;
//      gain COMBAT == 1.25 (soundscape.js), biomes 1.05, INTRO 1.55;
//      combat en loop; INTRO one-shot; nombres verbatim de kTrackName.
//  (2) el banco COMBAT carga desde assets/: hasTrack, seconds[11] en
//      (25.0, 26.5) (25,60 s documentados), señal no nula al sonar.
//  (3) el loop envuelve solo: tras 27 s de render (> seconds[11]) el motor
//      sigue en kCombat, pos envuelto y señal viva tras la costura.
//  (4) conmutación por costuras (la ruta que usa sync(): select por-frame):
//      select() idempotente — llamarlo cada frame NO reinicia el track ni
//      congela el playhead; y select A→B con track activo se estanca en
//      pending y aterriza en el nuevo track tras el fade-out 1.5 s.
#include "recorded_music.hpp"
#include <cmath>
#include <cstdio>
#include <cstring>
#include <string>

static int fails = 0;
static int checks_ = 0;
#define CK(cond, msg) do { ++checks_; if (!(cond)) { std::fprintf(stderr, "FAIL %s\n", msg); ++fails; } } while (0)

int main(int argc, char **argv) {
  const char *root = argc > 1 ? argv[1] : "assets";

  // --- (1) hoja de constantes verbatim ---
  CK(vy::music181::kTracks == 13, "kTracks==13");
  CK(vy::music181::kCombat == 11, "kCombat==11");
  CK(vy::music181::kIntro == 12, "kIntro==12");
  CK(std::strcmp(vy::music181::kTrackName[vy::music181::kCombat], "combat") == 0, "kTrackName[11]==combat");
  CK(std::strcmp(vy::music181::kTrackName[vy::music181::kIntro], "intro") == 0, "kTrackName[12]==intro");
  CK(vy::music181::kTrackGain[vy::music181::kCombat] == 1.25f, "gain COMBAT == 1.25 (soundscape.js)");
  CK(vy::music181::kTrackGain[vy::music181::kIntro] == 1.55f, "gain INTRO == 1.55");
  for (int i = 0; i < 11; ++i)
    CK(vy::music181::kTrackGain[i] == 1.05f, "gain biome == 1.05");
  CK(vy::music181::kTrackLoop[vy::music181::kCombat] == true, "COMBAT en loop");
  CK(vy::music181::kTrackLoop[vy::music181::kIntro] == false, "INTRO one-shot");
  for (int i = 0; i < 11; ++i)
    CK(vy::music181::kTrackLoop[i] == true, "biomes en loop");

  // --- (2) banco COMBAT carga y suena ---
  vy::music181::Engine eng;
  CK(eng.open(std::string(root) + "/audio/runtime/music"), "MIDI open");
  CK(eng.ready(), "MIDI ready");
  CK(eng.hasTrack(vy::music181::kCombat), "hasTrack(kCombat)");
  CK(!eng.hasTrack(13), "hasTrack rechaza índice 13");
  CK(eng.seconds[vy::music181::kCombat] > 25.0 && eng.seconds[vy::music181::kCombat] < 26.5, "combat ~25.6 s");
  eng.select(vy::music181::kCombat, 0.02);
  CK(eng.track == vy::music181::kCombat, "select(kCombat) directo con motor en silencio");
  double acc = 0.0;
  for (int i = 0; i < int(vy::music181::kRate / 2); ++i)
    acc += std::fabs(eng.nextFrame());
  CK(acc > 50.0, "COMBAT renderiza señal no nula en el primer 0.5 s");
  CK(eng.gain > 1.0, "envelope alcanza ~1.25 tras el fade-in");

  // --- (3) el loop envuelve solo bajo la costura de sync() ---
  const double total = 27.0; // > seconds[11] ≈ 25.6
  const int frames = int(total * vy::music181::kRate);
  double wrapAcc = 0.0, tailAcc = 0.0;
  bool trackStayed = true;
  for (int i = 0; i < frames; ++i) {
    float f = eng.nextFrame();
    if (eng.track != vy::music181::kCombat) trackStayed = false;
    wrapAcc += std::fabs(f);
    if (i >= frames - int(vy::music181::kRate)) tailAcc += std::fabs(f); // último segundo (post-wrap)
  }
  CK(trackStayed, "el motor sigue en kCombat tras la costura del loop");
  CK(eng.pos < eng.seconds[vy::music181::kCombat], "pos envuelto tras 27 s (loop)");
  CK(eng.pos > 0.5, "el wrap reinició el playhead desde ~0");
  CK(tailAcc > 50.0, "señal viva tras la costura del loop");
  CK(wrapAcc > 1000.0, "27 s de COMBAT acumulan señal");

  // --- (4a) select() idempotente por-frame (la ruta per-frame de sync()) ---
  const double posBefore = eng.pos;
  for (int i = 0; i < 120; ++i) { // 2 s de llamadas select() por-frame
    eng.select(vy::music181::kCombat, 3.0);
    float f = eng.nextFrame();
    (void)f;
    CK(eng.track == vy::music181::kCombat, "select por-frame no desaloja el track");
  }
  CK(std::fabs(eng.pos - posBefore) < 120.0 / vy::music181::kRate + 0.001, "select por-frame no reinicia el playhead");

  // --- (4b) conmutación staged A→B aterriza tras el fade-out ---
  eng.select(0, 0.02); // template; motor debe estar en kCombat → stagea pending=0
  CK(eng.pending == 0, "select A con track activo estanca pending");
  const int fadeFrames = int(2.0 * vy::music181::kRate); // fade-out 1.5 s + margen
  for (int i = 0; i < fadeFrames; ++i) eng.nextFrame();
  CK(eng.track == 0, "tras el fade-out aterriza en el track staged");
  eng.select(vy::music181::kCombat, 0.05); // combate de vuelta (conmuta igual que sync(): stagea y espera el fade-out)
  for (int i = 0; i < int(2.0 * vy::music181::kRate); ++i) eng.nextFrame(); // fade-out 1.5 s + margen
  CK(eng.track == vy::music181::kCombat, "re-entrada a COMBAT tras la conmutación");

  if (fails) { std::fprintf(stderr, "COMBAT257_CPU_FAIL fails=%d\n", fails); return 1; }
  std::printf("COMBAT257_CPU_PASS checks=%d\n", checks_);
  return 0;
}

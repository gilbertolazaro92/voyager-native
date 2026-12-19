#include "../src/recorded_music.hpp"
#include <array>
#include <cmath>
#include <filesystem>
#include <iostream>
using namespace vy;
int checks = 0;
void check(bool b, const char *msg) {
  checks++;
  if (!b)
    throw std::runtime_error(msg);
}
// 1.8.2 (intro_score.js / ronda-254): la película prefiere el MIDI INTRO sobre
// la partitura procedural; ante cualquier fallo (banco ausente, track ausente,
// motor inutilizable) el camino procedural sigue siendo usable y nada lanza
// excepciones. Estas comprobaciones ejercitan el motor real; la mezcla SDL
// vive en startup_audio.hpp y la verifica CI (SDL headers ausentes en este
// sandbox — ver ronda-254 en el informe).
int main() {
  try {
    // 1) Banco ausente: fallo limpio, nunca lanza
    vy::music181::Engine missing;
    check(!missing.open(std::filesystem::path("/nonexistent/voyager-assets")),
          "open without bank fails");
    check(!missing.hasTrack(vy::music181::kIntro), "no intro track without bank");
    missing.startAt(vy::music181::kIntro, 0.0, 0.04); // sin motor: no-op, no crash
    check(missing.nextFrame() == 0.0f, "unloaded engine renders silence");
    check(!missing.audible(), "unloaded engine is not audible");

    // 2) Banco real del árbol (si está presente): la pista INTRO de ~32 s existe,
    // suena y termina; el salto a mitad de película (film seek) arranca a mitad.
    const auto dir = std::filesystem::path("assets/audio/runtime/music");
    const bool assetsPresent = std::filesystem::exists(dir / "voyager-gm.sf3") &&
                               std::filesystem::exists(dir / "intro.mid");
    if (assetsPresent) {
      vy::music181::Engine intro;
      check(intro.open(dir), "recorded music bank opens (SF3 + track info)");
      check(intro.hasTrack(vy::music181::kIntro), "INTRO track present and decodable");
      intro.startAt(vy::music181::kIntro, 0.0, 0.04); // mismo arranque que la película (film seek a 0)
      check(vy::music181::kTrackLoop[vy::music181::kIntro] == false,
            "INTRO is a one-shot (32 s film), not a loop");
      check(vy::music181::kTrackGain[vy::music181::kIntro] == 1.55f,
            "reference intro gain 1.55 (midi_music.js)");
      double peak = 0.0, acc = 0.0;
      long n = 0;
      for (long i = 0; i < 22050L * 6; i++) { // 6 s del MIDI INTRO (mono 22050 Hz)
        float v = intro.nextFrame();
        peak = std::max(peak, double(std::fabs((double)v)));
        acc += double(v) * v;
        n++;
      }
      check(peak > 0.05, "INTRO renders non-silent PCM");
      check(std::isfinite(acc) && acc > 0.0, "INTRO PCM finite and energetic");
      check(intro.audible(), "INTRO still serving at 6 s");
      vy::music181::Engine seek;
      check(seek.open(dir), "seek engine opens");
      seek.startAt(vy::music181::kIntro, 10.0, 0.04);
      float f = seek.nextFrame();
      check(std::isfinite(f) && seek.audible(), "startAt mid-film resumes the track and serves");
      long framesDone = 0;
      while (seek.audible() && framesDone < 22050L * 40) {
        seek.nextFrame();
        framesDone++;
      }
      check(!seek.audible(), "one-shot INTRO reaches its end and stops serving");
    } else {
      std::cout << "SKIP recorded bank checks (assets/audio/runtime/music absent)\n";
    }
    std::cout << "PASS " << checks << " intro-music 1.8.2 checks (MIDI path + procedural fallback)\n";
    return 0;
  } catch (const std::exception &e) {
    std::cerr << "Intro music test: " << e.what() << '\n';
    return 1;
  }
}

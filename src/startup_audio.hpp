#pragma once
#include "foley_audio.hpp"
#include "startup_data.hpp"
#include "wind_audio.hpp"
#include "recorded_audio.hpp"
#include "recorded_music.hpp"
#include <SDL2/SDL.h>
#include <array>
#include <cmath>
#include <iostream>
namespace vy::startup {
// Intro score, oscillator patches, gain envelopes and stereo panning from 1.6.7.
// Bandlimited Web Audio triangle equivalence is NOT claimed; native wavetable synthesis.
struct IntroAudio {
  // La película del prólogo dura 32 s en la web (intro_film.js). El MIDI INTRO
  // (1.8.4) y el respaldo procedural se funden a cero en los últimos 0,65 s.
  static constexpr double kFilmSeconds = 32.0, kIntroFadeSeconds = 0.65;
  SDL_AudioDeviceID device = 0;
  foley::Mixer world;
  double uiTime = -1, uiHz = 650;
  uint64_t uiTones = 0;
  // 1.8.2 intro_score.js: prefer the INTRO MIDI (13 MIDI bank, voyager-gm.sf3,
  // 1.8.1/1.8.2 semantics); on any failure the procedural 32 s score below keeps
  // the presentation exactly where it is — the film always advances.
  vy::music181::Engine midi;
  bool midiAttempted = false, midiFailed = false, midiOwns = false;
  void tryIntroMidiOpen() { // SF3 parse outside the device lock; one shot only
    if (midiAttempted)
      return;
    midiAttempted = true;
    midiFailed = !midi.open(recorded::musicDir());
    if (!midiFailed)
      midiFailed = !midi.hasTrack(music181::kIntro);
  }
  void lampTone(bool on) {
    if (!device)
      return;
    SDL_LockAudioDevice(device);
    if (!world.muted && world.target[0] > 0 && world.target[7] > 0) {
      uiTime = 0;
      uiHz = on ? 650 : 405;
      ++uiTones;
    }
    SDL_UnlockAudioDevice(device);
    SDL_PauseAudioDevice(device, 0);
  }
  void worldLevels(const std::array<int, 9> &levels, bool muted) {
    if (device)
      SDL_LockAudioDevice(device);
    world.setLevels(levels, muted);
    if (device)
      SDL_UnlockAudioDevice(device);
  }
  void setWorld(bool active) {
    if (active)
      (void)foley::bank(); // Prepare outside audio lock and callback.
    if (device)
      SDL_LockAudioDevice(device);
    world.setOpen(active);
    bool audible = active || playing || windPosition >= 0 || world.live() || uiTime >= 0;
    if (device)
      SDL_UnlockAudioDevice(device);
    if (device)
      SDL_PauseAudioDevice(device, audible ? 0 : 1);
  }
  bool midiOwnsMusic() const {
    return midiOwns && !midiFailed;
  }
  bool play(const std::string &id, double amp = 1, double pan = 0, double pitch = 1) {
    if (!device)
      return false;
    (void)foley::bank();
    SDL_LockAudioDevice(device);
    bool ok = world.play(id, amp, pan, pitch);
    SDL_UnlockAudioDevice(device);
    if (ok)
      SDL_PauseAudioDevice(device, 0);
    return ok;
  }
  foley::Mixer effectsSnapshot() {
    if (device)
      SDL_LockAudioDevice(device);
    auto copy = world;
    if (device)
      SDL_UnlockAudioDevice(device);
    return copy;
  }
  bool usableWorld() {
    if (!device)
      return false;
    SDL_LockAudioDevice(device);
    bool ok = world.visible && world.open && !world.muted && world.target[0] > 0;
    SDL_UnlockAudioDevice(device);
    return ok;
  }
  void setVisible(bool v) {
    if (device)
      SDL_LockAudioDevice(device);
    world.setVisible(v);
    if (!v)
      uiTime = -1;
    if (device)
      SDL_UnlockAudioDevice(device);
  }
  void clearEffects() {
    if (device)
      SDL_LockAudioDevice(device);
    world.setOpen(false);
    for (auto &v : world.voices)
      if (v.id >= 0)
        v.fade = 0;
    for (auto &t : world.tones)
      if (t.hz)
        t.fade = 0;
    uiTime = -1;
    if (device)
      SDL_UnlockAudioDevice(device);
  }
  bool tone(double hz, double seconds, bool triangle, double volume, bool ui = true,
            int family = 7) {
    if (!device)
      return false;
    SDL_LockAudioDevice(device);
    bool ok = world.tone(hz, seconds, triangle, volume, ui, family);
    SDL_UnlockAudioDevice(device);
    if (ok)
      SDL_PauseAudioDevice(device, 0);
    return ok;
  }
  void stopPrecipitation() {
    if (device)
      SDL_LockAudioDevice(device);
    world.clearFamily(2);
    if (device)
      SDL_UnlockAudioDevice(device);
  }
  void driveJet(double power, bool dry) {
    if (device)
      SDL_LockAudioDevice(device);
    world.driveJet(power, dry);
    if (device)
      SDL_UnlockAudioDevice(device);
  }
  int rate = 44100;
  uint64_t sample = 0;
  bool playing = false;
  std::vector<float> wind;
  double windPosition = -1;
  std::array<double, 3> gain{{1, 1, .25}}, targetGain{{1, 1, .25}};
  int rampRemaining = 0;
  void setLevels(int master, int music, int windLevel, bool muted) {
    if (device)
      SDL_LockAudioDevice(device);
    targetGain = {{muted ? 0. : master / 100., music / 100., windLevel / 100.}};
    rampRemaining = std::max(1, int(rate * .015));
    if (device)
      SDL_UnlockAudioDevice(device);
  }
  void stopPreview() {
    if (device)
      SDL_LockAudioDevice(device);
    bool stopped = windPosition >= 0;
    windPosition = -1;
    bool keepAlive = playing || world.open || world.live() || uiTime >= 0;
    if (device)
      SDL_UnlockAudioDevice(device);
    if (stopped)
      std::cout << "WIND_PREVIEW_STOPPED=1\n";
    if (device && !keepAlive)
      SDL_PauseAudioDevice(device, 1);
  }
  bool previewWind() {
    if (!device)
      return false;
    std::vector<float> pcm;
    if (wind.empty()) {
      if (const auto *r = recorded::find("windPass"))
        pcm = *r;
      else
        pcm = windSamples();
    }
    SDL_LockAudioDevice(device);
    bool audible = targetGain[0] > 0 && targetGain[2] > 0;
    if (audible) {
      if (wind.empty())
        wind = std::move(pcm);
      windPosition = 0;
    }
    SDL_UnlockAudioDevice(device);
    if (audible)
      SDL_PauseAudioDevice(device, 0);
    return audible;
  }
  std::array<double, 4096> sine{}, triangle{};
  IntroAudio() {
    constexpr double pi = 3.14159265358979323846;
    for (size_t i = 0; i < sine.size(); i++) {
      double phase = double(i) / sine.size();
      sine[i] = std::sin(2 * pi * phase);
      triangle[i] = 2 / std::acos(-1.) * std::asin(sine[i]);
    }
  }
  static double envelope(const Note &n, double t) {
    const auto &p = patches[n.kind];
    double a = std::min(n.duration * .18, p.attack),
           e = n.duration - std::min(n.duration * .36, p.release);
    std::array<std::array<double, 2>, 5> s{};
    int count = 0;
    if (n.kind == 2) {
      s = {{{0, 0}, {a, 1}, {n.duration * .32, .37}, {e, .14}, {n.duration, 0}}};
      count = 5;
    } else {
      s = {{{0, 0}, {a, 1}, {e, .76}, {n.duration, 0}, {0, 0}}};
      count = 4;
    }
    for (int i = 1; i < count; i++)
      if (t <= s[i][0])
        return s[i - 1][1] +
               (s[i][1] - s[i - 1][1]) *
                   std::min(1., std::max(0., (t - s[i - 1][0]) / (s[i][0] - s[i - 1][0])));
    return 0;
  }
  double oscillator(double phase, bool tri) const {
    phase -= std::floor(phase);
    double x = phase * sine.size();
    int i = int(x), j = (i + 1) % int(sine.size());
    auto &table = tri ? triangle : sine;
    return table[i] + (table[j] - table[i]) * (x - i);
  }
  void samples(float *out, int frames) {
    std::fill(out, out + frames * 2, 0.f);

    constexpr double pi = 3.14159265358979323846;
    double from = double(sample) / rate;
    if (playing && midiOwnsMusic()) {
      // 1.8.4 (midi_music.js startIntro): fundido del INTRO a cero durante
      // los últimos 0,65 s de la película (32 s), como ya hacía el respaldo
      // procedural con su master. El arranque (startAt) rearma target/gain,
      // así que al repetir la película el fundido se rearma solo.
      if (from >= kFilmSeconds - kIntroFadeSeconds && midi.target > 0) {
        midi.target = 0;
        midi.fadeOutSeconds = std::max(0.05, kFilmSeconds - from);
      }
      for (int i = 0; i < frames; i++) {
        float f = midi.nextFrame(); // posición del MIDI = reloj de la película
        out[i * 2] += f;
        out[i * 2 + 1] += f;
      }
    }
    if (playing && !midiOwnsMusic())
      for (auto &n : notes) {
        double end = from + double(frames) / rate;
        if (n.beat >= end || n.beat + n.duration < from)
          continue;
        const auto &p = patches[n.kind];
        double volume = p.level * std::pow(n.velocity / 100., 1.45),
               left = std::cos((n.pan + 1) * pi / 4), right = std::sin((n.pan + 1) * pi / 4);
        int begin = std::max(0, int(std::ceil((n.beat - from) * rate))),
            stop = std::min(frames, int(std::ceil((n.beat + n.duration - from) * rate)));
        for (int layer = 0; layer < p.count; layer++) {
          auto l = p.layers[layer];
          double hz = 440 * std::pow(2., (n.midi - 69) / 12.) * l.ratio *
                      std::pow(2., l.detune / 1200.),
                 phase = (from + double(begin) / rate - n.beat) * hz, step = hz / rate;
          for (int i = begin; i < stop; i++) {
            double t = from + double(i) / rate,
                   nativeMaster = .66 * std::min(1., std::max(0., t / .025)) *
                                  std::min(1., std::max(0., (kFilmSeconds - t) / kIntroFadeSeconds));
            double value = oscillator(phase, l.triangle) * envelope(n, t - n.beat) * volume *
                           l.amp * nativeMaster;
            out[i * 2] += float(value * left);
            out[i * 2 + 1] += float(value * right);
            phase += step;
          }
        }
      }
    for (int i = 0; i < frames; i++) {
      if (rampRemaining > 0) {
        for (size_t k = 0; k < gain.size(); k++)
          gain[k] += (targetGain[k] - gain[k]) / rampRemaining;
        rampRemaining--;
      }
      double gust = 0;
      if (windPosition >= 0 && !wind.empty()) {
        size_t a = size_t(windPosition), b = std::min(a + 1, wind.size() - 1);
        if (a < wind.size()) {
          double f = windPosition - a;
          gust = (wind[a] * (1 - f) + wind[b] * f) * .038 * .47 * gain[2] * .7071067811865476;
          windPosition += 22050. / rate;
        }
        if (windPosition >= wind.size())
          windPosition = -1;
      }
      double wl = 0, wr = 0;
      world.sample(wl, wr, rate);
      if (uiTime >= 0) {
        double peak = .18 * .11 / .62,
               envelope = uiTime < .008 ? .0001 * std::pow(peak / .0001, uiTime / .008)
                                        : peak * std::pow(.0001 / peak, (uiTime - .008) / .027);
        double v =
            oscillator(uiTime * uiHz, true) * envelope * .47 * world.levels[0] * world.levels[7];
        wl += v;
        wr += v;
        uiTime += 1. / rate;
        if (uiTime >= .035)
          uiTime = -1;
      }
      out[i * 2] = float(std::max(-1., std::min(1., (out[i * 2] * gain[1] + gust) * gain[0] + wl)));
      out[i * 2 + 1] =
          float(std::max(-1., std::min(1., (out[i * 2 + 1] * gain[1] + gust) * gain[0] + wr)));
    }
    if (playing)
      sample += frames;
  }
  static void callback(void *u, Uint8 *data, int len) {
    static_cast<IntroAudio *>(u)->samples(reinterpret_cast<float *>(data),
                                          len / (2 * int(sizeof(float))));
  }
  void init() {
    if (SDL_InitSubSystem(SDL_INIT_AUDIO)) {
      std::cerr << "AUDIO unavailable: " << SDL_GetError() << '\n';
      return;
    }
    SDL_AudioSpec wanted{}, got{};
    wanted.freq = rate;
    wanted.format = AUDIO_F32SYS;
    wanted.channels = 2;
    wanted.samples = 1024;
    wanted.callback = callback;
    wanted.userdata = this;
    device = SDL_OpenAudioDevice(nullptr, 0, &wanted, &got, 0);
    if (!device)
      std::cerr << "AUDIO unavailable: " << SDL_GetError() << '\n';
  }
  void set(bool active, double t = 0, bool seek = false) {
    if (!device)
      return;
    if (active && (seek || active != playing))
      tryIntroMidiOpen();
    SDL_LockAudioDevice(device);
    if (seek || active != playing) {
      sample = uint64_t(std::max(0., t) * rate);
      if (active && !midiFailed) {
        midi.startAt(music181::kIntro, std::max(0., t), 1.0 / 25.0); // ~40 ms, como el lead de 0.015 s
        midiOwns = true;
      }
      if (!active && midiOwns) {
        midi.stop(0.0);
        midiOwns = false;
      }
      playing = active;
    }
    bool audible = active || windPosition >= 0 || world.open || world.live() || uiTime >= 0;
    SDL_UnlockAudioDevice(device);
    SDL_PauseAudioDevice(device, audible ? 0 : 1);
  }
  void close() {
    if (device) {
      SDL_CloseAudioDevice(device);
      device = 0;
    }
  }
  ~IntroAudio() {
    close();
  }
};
} // namespace vy::startup

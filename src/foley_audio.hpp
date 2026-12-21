#pragma once
#include "action_audio_data.hpp"
#include "field_book_audio_data.hpp"
#include "recovery_audio_data.hpp"
#include "core.hpp"
#include "gate_audio_data.hpp"
#include "interior_audio_data.hpp"
#include "foley_data.hpp"
#include "lighting_audio_data.hpp"
#include "wind_audio.hpp"
#include "recorded_audio.hpp"
#include <array>
#include <unordered_set>
namespace vy::foley {
constexpr int RATE = 22050;
inline constexpr size_t CUE_CAPACITY=160; //146 licensed 1.8.1 clips max + slack; checked during main-thread bank warmup.
constexpr double TAU = 6.283185307179586;
struct Noise {
  uint32_t s = 16777619;
  explicit Noise(const std::string &id) {
    for (unsigned char c : id)
      s = (s ^ c) * 16777619u;
  }
  double next() {
    s ^= s << 13;
    s ^= s >> 17;
    s ^= s << 5;
    return double(s) / 2147483648. - 1;
  }
};
inline double coef(double f) {
  return 1 - std::exp(-TAU * f / RATE);
}
inline std::vector<float> synth(const Spec &s) {
  double end = 0;
  for (auto &l : s.layers)
    end = std::max(end, l.at + l.dt);
  std::vector<float> out(size_t(std::ceil((end + .006) * RATE)));
  Noise noise(s.id);
  for (auto &l : s.layers) {
    int n = int(std::floor(l.dt * RATE + .5)), base = int(std::floor(l.at * RATE + .5));
    double high = coef(l.hi ? l.hi : 1), low = coef(l.lo ? l.lo : 1), p = 0, x = 0, y = 0;
    for (int j = 0; j < n; ++j) {
      double u = double(j) / n, t = double(j) / RATE;
      double env =
                 std::min(1., t / l.attack) * std::exp(-3.65 * u) * std::min(1., (l.dt - t) / .012),
             v;
      if (l.shape) {
        p += TAU * (l.a + (l.b - l.a) * u) / RATE;
        v = std::sin(p);
        if (l.shape == 2)
          v = .75 * v + .19 * std::sin(p * 2) + .1 * std::sin(p * 3);
        if (l.shape == 3)
          v = .72 * v + .28 * std::sin(p * 2.67);
      } else {
        x += high * (noise.next() - x);
        y += low * (x - y);
        v = 1.65 * (x - y) * (l.flutter ? .73 + .27 * std::sin(TAU * l.flutter * t) : 1);
      }
      out[size_t(base + j)] = float(out[size_t(base + j)] + v * env * l.v);
    }
  }
  return out;
}
inline std::vector<float> jetPCM() {
  int n = 2 * RATE, seam = 1024;
  std::vector<float> out(n);
  Noise rand("jet");
  double x = 0, y = 0, a = coef(3730), b = coef(220);
  for (int j = 0; j < n + seam; ++j) {
    double t = double(j) / RATE, ph = TAU * t, white = rand.next();
    x += a * (white - x);
    y += b * (x - y);
    double flutter = .82 + .18 * std::sin(ph * 32);
    double v =
        1.85 * (x - y) * .86 * flutter * (.8 + .12 * std::sin(ph * 1.5) + .08 * std::cos(ph * 2));
    double k = ph * 115;
    v += .35 *
         (.49 * std::sin(k) + .26 * std::sin(2 * k) + .17 * std::sin(3 * k) +
          .08 * std::sin(5 * k)) *
         (.91 + .09 * std::sin(ph * 3.5));
    if (j < n)
      out[j] = float(v);
    else {
      int i = j - n;
      double k = double(i) / seam;
      out[i] = float(out[i] * k + v * (1 - k));
    }
  }
  return out;
}
struct Sample {
  std::string id;
  int family;
  std::vector<float> pcm;
};
// Channel map for licensed 1.8.1 clips with no synth twin (see AUDIO-CREDITS):
// 1 wind · 2 rain/storms · 3 ship · 4 jetpack · 5 footsteps/wildlife ·
// 6 tools/combat · 7 interface/alerts (documented default). Explicit table, not inference.
inline int recordedFamily(const std::string &id) {
  if (id == "windPass")
    return 1;
  if (id == "turbine" || id == "room" || id == "warpTravel" || id == "warpArrive" ||
      id == "unfold" || id == "kitDrop" || id == "kitLatch" || id == "struts" || id == "skids" ||
      id == "dock" || id == "gearUp" || id == "gearDown" || id == "reentryRumble" ||
      id.compare(0, 5, "morph") == 0)
    return 3;
  if (id == "ignition" || id == "pressure" || id == "kitMotor" || id == "jumpCharge" ||
      id == "jumpLaunch" || id == "jet" || id == "jetOn" || id == "jetOff" || id == "jetDry")
    return 4;
  if (id == "waterSplash" || id == "lavaSplash")
    return 5;
  if (id == "caveTap" || id == "cavePlink")
    return 2;
  if (id.compare(0, 4, "mine") == 0 || id.compare(0, 5, "robot") == 0 ||
      id.compare(0, 2, "ac") == 0 || id == "drillBeam" || id == "drillTick" ||
      id == "reactorBurst" || id == "treeChop" || id == "fallHit" || id == "hazardBurn" ||
      id == "toolShot" || id == "toolLock" || id == "toolSwitch" || id == "lavaBurn" ||
      //241 1.8.1 field bus (channel 'field'): combate/traje/herramienta → canal 6.
      id == "pursuitServo" || id == "wall" || id == "shieldHit" || id == "shieldBreak" ||
      id == "suitHit" || id == "toolReady" || id == "robotBeam")
    return 6;
  //252 beaconPing travels the 1.8.2 'field' bus (ice_beacon.js: tone ... "world",
  //"field", "beaconPing"); the recorded clip is decoded, family 6 like toolReady.
  if (id == "beaconPing") return 6;
  return 7; // interface/alerts (documented default for anything unmapped)
}
inline const std::vector<Sample> &bank() {
  static const auto all = []() {
    std::vector<Sample> a;
    for (auto &s : specs)
      a.push_back({s.id, s.family, synth(s)});
    for (auto &s : lightingSpecs)
      a.push_back({s.id, s.family, synth(s)});
    for (auto &s : actionSpecs)
      a.push_back({s.id, s.family, synth(s)});
    for (auto &s : bookSpecs) a.push_back({s.id, s.family, synth(s)});
    for(auto&s:recoverySpecs)a.push_back({s.id,s.family,synth(s)});
    for(auto&s:gateSpecs)a.push_back({s.id,s.family,synth(s)});
    for(auto&s:interiorSpecs)a.push_back({s.id,s.family,synth(s)});
    a.push_back({"jet", 4, jetPCM()});
    a.push_back({"windPass", 1, (recorded::enabled() && recorded::find("windPass")) ? std::vector<float>{} : startup::windSamples()});
    if (recorded::enabled()) {
      // 1.8.1 licensed asset wins over the synth when available (reference bus semantics).
      // Note: pcm is copied, not moved — journey_audio/interior/startup also hold refs via find().
      for (auto &cue : a)
        if (const auto *pcm = recorded::find(cue.id))
          cue.pcm = *pcm;
      // The manifest carries licensed clips with no synth twin (ac*, robot*, mine*
      // differentiated, morph*, UI tones…). They need a bank slot or index() returns
      // -1 and play() is a silent no-op. Append them with a documented channel map.
      std::unordered_set<std::string> present;
      present.reserve(a.size());
      for (const auto &cue : a)
        present.insert(cue.id);
      for (const auto &e : recorded::manifest())
        if (present.insert(e.id).second)
          if (const auto *pcm = recorded::find(e.id))
            a.push_back({e.id, recordedFamily(e.id), *pcm});
    }
    if(a.size()>CUE_CAPACITY)throw std::runtime_error("Foley bank exceeds fixed callback capacity");
    return a;
  }();
  return all;
}
inline int index(const std::string &id) {
  const auto &b = bank();
  for (size_t i = 0; i < b.size(); ++i)
    if (b[i].id == id)
      return int(i);
  return -1;
}
// Fixed voices, no allocation, locking, synthesis or file IO in the SDL callback.
// Native linear resampling/equal-power pan; no claim of WebAudio compressor equivalence.
struct Mixer {
  struct Voice {
    int id = -1, rank = 0;
    double pos = 0, speed = 1, amp = 0, left = 1, right = 1, age = 0, fade = -1;
    bool grain = false, burn = false, drill = false;
  };
  // 14/15 = jet grain seats; 16/17 = drill (drillBeam bed) grain seats. play() never allocates either.
  std::array<Voice, 18> voices{};
  std::array<double, CUE_CAPACITY> last{};
  std::array<double, 9> levels{{1, .25, 1, 1, 1, 1, 1, 1, 1}}, target = levels;
  bool open = false, muted = false, command = false, visible = true;
  uint32_t serial = 0;
  double clock = 0, power = 0, lease = 0, nextGrain = 0, offset = 0;
  uint64_t starts = 0, dropped = 0, grains = 0, toneStarts = 0;
  // 1.8.1 drill beam bed (game.audio.bed("drillBeam",...)): persistent loop while the SIA drill
  // fires, released on stop; heartbeat lease mirrors the jet so a stalled sim cannot strand a loop.
  bool drillCommand = false;
  double drillLevel = 0, drillRate = 1, drillPan = 0, drillLease = 0, nextDrill = 0, drillOffset = 0;
  uint64_t drillGrains = 0;
  struct Tone {
    double hz = 0, time = 0, duration = 0, volume = 0, phase = 0, fade = -1;
    int family = 6;
    bool triangle = false, ui = false;
  };
  std::array<Tone, 8> tones{};
  std::array<uint64_t, CUE_CAPACITY> started{};
  static bool uiCue(const std::string &id) {
    return interiorUICue(id);
  }
  void setVisible(bool value) {
    visible = value;
    if (!value) {
      for (auto &v : voices)
        if (v.id >= 0)
          v.fade = 0;
      for (auto &t : tones)
        if (t.hz)
          t.fade = 0;
      driveJet(0, false);
      driveDrill(0, 1, 0);
    }
  }
  bool tone(double hz, double seconds, bool triangle, double volume, bool ui = true,
            int family = 7) {
    if (family < 1 || family > 8 || !std::isfinite(seconds) || !std::isfinite(volume))
      return false;
    if (!visible || (!open && !ui) || muted || target[0] <= 0 || target[family] <= 0 ||
        !std::isfinite(hz) || hz <= 0 || hz > 12000 || seconds <= .008 || seconds > 2 ||
        volume <= 0)
      return false;
    size_t seat = 0;
    for (size_t i = 0; i < tones.size(); ++i)
      if (!tones[i].hz) {
        seat = i;
        break;
      } else if (tones[i].time > tones[seat].time)
        seat = i;
    tones[seat] = {hz, 0, seconds, volume, 0, -1, family, triangle, ui};
    ++toneStarts;
    return true;
  }
  Mixer() {
    last.fill(-5);
  }
  void setLevels(const std::array<int, 9> &l, bool mute) {
    if (mute && !muted) {
      for (auto &v : voices)
        if (v.id >= 0)
          v.fade = 0;
      for (auto &t : tones)
        if (t.hz)
          t.fade = 0;
      command = false;
      power = lease = offset = 0;
      drillCommand = false;
      drillLevel = drillLease = drillOffset = 0;
      for (auto &v : voices)
        if (v.id >= 0 && v.drill)
          v.fade = 0;
    }
    muted = mute;
    for (size_t i = 0; i < 9; ++i)
      target[i] = (i == 0 && mute) ? 0 : l[i] / 100.;
  }
  void clearFamily(int family) {
    for (auto &v : voices)
      if (v.id >= 0 && bank()[v.id].family == family)
        v.fade = 0;
  }
  void setOpen(bool active) {
    if (active == open)
      return;
    open = active;
    if (!open) {
      for (auto &v : voices)
        if (v.id >= 0 && !uiCue(bank()[v.id].id))
          v.fade = 0;
      for (auto &t : tones)
        if (t.hz && !t.ui)
          t.fade = 0;
      command = false;
      power = lease = offset = 0;
      drillCommand = false;
      drillLevel = drillLease = drillOffset = 0;
      for (auto &v : voices)
        if (v.id >= 0 && v.drill)
          v.fade = 0;
      last.fill(-5);
    }
  }
  bool usable(int family) const {
    return visible && open && !muted && target[0] > 0 && target[family] > 0;
  }
  bool play(const std::string &id, double amp = 1, double pan = 0, double pitch = 1,bool overlay = false) {
    int k = index(id);
    if (k < 0)
      return false;
    const auto &s = bank()[k];
    bool ui = uiCue(id)||overlay;
    double gap = id == "deny" ? .21 : id == "hoof" ? .075 : .028;
    if (!visible || (!open && !ui) || muted || target[0] <= 0 || target[s.family] <= 0 ||
        !std::isfinite(amp) || !std::isfinite(pan) || !std::isfinite(pitch) || amp <= .007 ||
        clock - last[k] < gap)
      return false;
    int rank = s.family == 2                                                  ? -1
               : interiorAlarmCue(id) ? 3
               : ui                                                           ? 2
               : id.rfind("boot", 0) == 0 || id == "hoof" || id == "windPass" ? 0
                                                                              : 1;
    int seat = -1, count = 0;
    for (int i = 0; i < 14; ++i) {
      if (voices[i].id < 0) {
        if (seat < 0)
          seat = i;
      } else
        ++count;
    }
    if (count == 14) {
      seat = 0;
      for (int i = 1; i < 14; ++i)
        if (voices[i].rank < voices[seat].rank)
          seat = i;
      if (voices[seat].rank > rank) {
        ++dropped;
        return false;
      }
    }
    if (s.family != 2)
      ++serial;
    double variation = s.family == 2 || ui || interiorAlarmCue(id) ? 1 : 1 + (int((serial * 7u) % 13u) - 6) * .004;
    pan = clamp(pan, -1., 1.);
    voices[seat] = {k,
                    rank,
                    0,
                    clamp(pitch * variation, .6, 1.65),
                    clamp(amp, 0., 1.3),
                    std::cos((pan + 1) * TAU / 8),
                    std::sin((pan + 1) * TAU / 8),
                    0,
                    -1,
                    false,
                    id == "jetOn",
                    false};
    last[k] = clock;
    ++starts;
    ++started[k];
    return true;
  }
  void driveJet(double p, bool dry) {
    if (!(p > 0) || !usable(4)) {
      bool was = command;
      command = false;
      power = lease = 0;
      offset = 0;
      if (was) {
        for (auto &v : voices)
          if (v.id >= 0 && v.burn)
            v.fade = 0;
        if (open)
          play(dry ? "jetDry" : "jetOff", .65);
      }
      return;
    }
    if (!command) {
      command = true;
      nextGrain = clock;
      offset = 0;
      play("jetOn", .78);
    }
    power = p;
    lease = .19; // heartbeat: a stalled simulation cannot leave a permanent jet loop.
  }
  // 1.8.1 bed(slot="drillBeam", id="drillBeam", level=.36, rate=.90+.28*progress, pan):
  // level is fixed by the reference call; rate tracks mining progress in [.9,1.18]; pan
  // points at the drilled tile. Salt: 0.115 s windows at 0.1 s cadence (same geometry as
  // the jet) prevent clicks between windows and keep the callback allocation-free.
  void driveDrill(double level, double rate, double pan) {
    if (!(level > .002) || !usable(6)) {
      bool was = drillCommand;
      drillCommand = false;
      drillLevel = drillLease = drillOffset = 0;
      if (was)
        for (auto &v : voices)
          if (v.id >= 0 && v.drill)
            v.fade = 0;
      return;
    }
    drillCommand = true;
    drillLease = .19;
    drillLevel = clamp(level, 0., 1.);
    drillRate = clamp(rate, .45, 1.9);
    drillPan = clamp(pan, -1., 1.);
  }
  void sample(double &left, double &right, int rate) {
    double dt = 1. / rate;
    for (size_t i = 0; i < 9; ++i)
      levels[i] += (target[i] - levels[i]) * std::min(1., dt / .015);
    if (command) {
      lease -= dt;
      if (lease <= 0) {
        command = false;
        power = 0;
        for (auto &v : voices)
          if (v.id >= 0 && v.burn)
            v.fade = 0;
      }
    }
    if (drillCommand) {
      drillLease -= dt;
      if (drillLease <= 0) {
        drillCommand = false;
        drillLevel = 0;
        for (auto &v : voices)
          if (v.id >= 0 && v.drill)
            v.fade = 0;
      }
    }
    if (command && clock >= nextGrain) {
      int k = index("jet"), seat = voices[14].id < 0 ? 14 : 15;
      double speed = .77 + .42 * power;
      if (offset + .115 * speed >= 2)
        offset = 0;
      voices[seat] = {
          k, 0,  offset * RATE, speed, .58 * power, .7071067811865476, .7071067811865476,
          0, -1, true,          true,             false};
      offset += .1 * speed;
      nextGrain = clock + .1;
      ++grains;
    }
    if (drillCommand && clock >= nextDrill) {
      int k = index("drillBeam"), seat = voices[16].id < 0 ? 16 : 17;
      double dur = 0;
      if (k >= 0) {
        const auto &pcm = bank()[size_t(k)].pcm;
        dur = pcm.empty() ? 0 : double(pcm.size()) / double(RATE);
      }
      if (k < 0 || dur <= 0) {
        drillCommand = false;
        drillLevel = 0;
      } else {
        if (drillOffset + .115 * drillRate >= dur)
          drillOffset = 0;
        double angle = (drillPan + 1) * TAU / 8;
        voices[seat] = {k, 0, drillOffset * RATE, drillRate, drillLevel, std::cos(angle),
                        std::sin(angle), 0, -1, true, false, true};
        drillOffset += .1 * drillRate;
        nextDrill = clock + .1;
        ++drillGrains;
      }
    }
    left = right = 0;
    for (auto &v : voices) {
      if (v.id < 0)
        continue;
      auto &s = bank()[v.id];
      size_t a = size_t(v.pos);
      if (a >= s.pcm.size() || (v.grain && v.age >= .115) || (v.fade >= .01)) {
        v.id = -1;
        continue;
      }
      double f = v.pos - a,
             value = s.pcm[a] * (1 - f) + s.pcm[std::min(a + 1, s.pcm.size() - 1)] * f;
      double env = v.grain ? std::min(1., v.age / .015) * std::min(1., (.115 - v.age) / .015) : 1;
      if (v.fade >= 0) {
        env *= std::max(0., 1 - v.fade / .01);
        v.fade += dt;
      }
      value *= v.amp * env * levels[s.family] * levels[0] * .47;
      left += value * v.left;
      right += value * v.right;
      v.pos += v.speed * RATE / rate;
      v.age += dt;
    }
    for (auto &t : tones) {
      if (!t.hz)
        continue;
      if (t.time >= t.duration + .01 || t.fade >= .01) {
        t.hz = 0;
        continue;
      }
      double peak = std::max(.00011, t.volume / .62),
             env = t.time < .008
                       ? .0001 * std::pow(peak / .0001, t.time / .008)
                       : peak * std::pow(.0001 / peak, (t.time - .008) / (t.duration - .008));
      if (t.fade >= 0) {
        env *= std::max(0., 1 - t.fade / .01);
        t.fade += dt;
      }
      double v = (t.triangle ? 2 / std::acos(-1.) * std::asin(std::sin(t.phase * TAU))
                             : (t.phase < .5 ? 1. : -1.)) *
                 env * .18 * levels[0] * levels[t.family];
      left += v;
      right += v;
      t.phase = std::fmod(t.phase + t.hz / rate, 1.);
      t.time += dt;
    }
    clock += dt;
  }
  bool live() const {
    if (command)
      return true;
    for (const auto &t : tones)
      if (t.hz)
        return true;
    for (auto &v : voices)
      if (v.id >= 0)
        return true;
    return false;
  }
};
} // namespace vy::foley

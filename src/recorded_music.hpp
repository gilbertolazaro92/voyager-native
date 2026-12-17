#pragma once
// Recorded 1.8.1 music: the 13 original MIDI scores on the 1.8.1 trimmed SoundFont
// (voyager-gm.sf3, FluidR3 GM, MIT) rendered with TinySoundFont (MIT) and
// TinyMidiLoader (MIT), with stb_vorbis (public domain) providing SF3 sample decode.
// The reference 1.8.1 prefers the MIDI engine and falls back to the procedural
// score; this engine does the same — when the font or a track cannot load,
// `serving()` stays false and callers keep the existing music134/startup synths.
// All state lives on the main thread except `nextFrame()`, which the SDL callback
// calls under the device mutex (or with the callback paused); there is no I/O,
// allocation or soundfont parsing on the audio path.
#include <array>
#include <cmath>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <string>
#include <vector>
#define STB_VORBIS_STATIC
#include "vendor/stb_vorbis.c"
#define TSF_STATIC
#define TSF_IMPLEMENTATION
#include "vendor/tsf.h"
#define TML_STATIC
#define TML_IMPLEMENTATION
#include "vendor/tml.h"
// stb_vorbis defines ~47 plain macros (R, L, C, CHECK, DECODE, MAX_BLOCKSIZE…) that
// would leak into every TU including this header and break unrelated identifiers
// (e.g. strata.hpp's local `R`). TSF already consumed them; strip them here so the
// rest of the TU sees a clean surface. TSF_/TML_-prefixed macros are namespaced and stay.
#undef C
#undef CHECK
#undef CODEBOOK_ELEMENT
#undef CODEBOOK_ELEMENT_BASE
#undef CODEBOOK_ELEMENT_FAST
#undef CODEBOOK_LIMIT
#undef CRC32_POLY
#undef DECODE
#undef DECODE_RAW
#undef EOP
#undef FALSE
#undef FAST_HUFFMAN_TABLE_MASK
#undef FAST_HUFFMAN_TABLE_SIZE
#undef INVALID_BITS
#undef L
#undef LIBVORBIS_MDCT
#undef LINE_OP
#undef MAX_BLOCKSIZE
#undef MAX_BLOCKSIZE_LOG
#undef NO_CODE
#undef PAGEFLAG_continued_packet
#undef PAGEFLAG_first_page
#undef PAGEFLAG_last_page
#undef PLAYBACK_LEFT
#undef PLAYBACK_MONO
#undef PLAYBACK_RIGHT
#undef R
#undef SAMPLE_unknown
#undef STBV_CDECL
#undef STBV_NOTUSED
#undef STB_VORBIS_FAST_HUFFMAN_LENGTH
#undef STB_VORBIS_FAST_HUFFMAN_SHORT
#undef STB_VORBIS_MAX_CHANNELS
#undef STB_VORBIS_PUSHDATA_CRC_COUNT
#undef TRUE
#undef array_size_required
#undef temp_alloc
#undef temp_alloc_restore
#undef temp_alloc_save
#undef temp_block_array
#undef temp_free
namespace vy::music181 {
// Order matches journey_music.hpp's Theme enum (Template..Cave), then COMBAT, INTRO.
inline constexpr int kTracks = 13;
inline constexpr const char* kTrackName[kTracks] = {
    "template", "desert", "tundra", "volcanic", "crystal", "barren", "prairie",
    "hot_waste", "ice_waste", "regolith", "cave", "combat", "intro"};
inline constexpr int kCombat = 11, kIntro = 12;
// Reference gains: biome 1.05 (midi_music.js), combat 1.25 (soundscape.js), intro 1.55.
inline constexpr float kTrackGain[kTracks] = {1.05f, 1.05f, 1.05f, 1.05f, 1.05f, 1.05f, 1.05f,
                                              1.05f, 1.05f, 1.05f, 1.05f, 1.25f, 1.55f};
inline constexpr bool kTrackLoop[kTracks] = {true, true, true, true, true, true, true,
                                             true, true, true, true, true, false};
constexpr double kRate = 22050.0;
struct Engine {
  tsf* font = nullptr;
  std::array<tml_message*, kTracks> base{};
  std::array<double, kTracks> seconds{};
  tml_message* cursor = nullptr; // events of the active track not yet applied
  int track = -1;                // active track index, or -1 when silent
  int pending = -1;              // track staged behind a fade-out, or -2 to stop
  double pos = 0;                // seconds into the active track
  double gain = 0;               // current linear gain (fade envelope), pre-level
  double target = 0;             // envelope target
  double fadeInSeconds = 3.0, fadeOutSeconds = 1.5;
  bool readyFlag = false;

  Engine() = default;
  Engine(const Engine&) = delete;
  Engine& operator=(const Engine&) = delete;
  ~Engine() { close(); }

  static bool readFile(const std::filesystem::path& p, std::vector<char>& out) {
    std::ifstream in(p, std::ios::binary | std::ios::ate);
    if (!in)
      return false;
    std::streamsize n = in.tellg();
    if (n <= 0)
      return false;
    out.resize(size_t(n));
    in.seekg(0);
    return bool(in.read(out.data(), n));
  }

  bool open(const std::filesystem::path& musicDir) {
    close();
    std::vector<char> sf;
    if (!readFile(musicDir / "voyager-gm.sf3", sf) || sf.size() < 12)
      return false;
    font = tsf_load_memory(sf.data(), int(sf.size()));
    if (!font)
      return false;
    tsf_set_output(font, TSF_MONO, int(kRate), 0.0f);
    for (int i = 0; i < kTracks; ++i) {
      std::vector<char> bytes;
      if (!readFile(musicDir / (std::string(kTrackName[i]) + ".mid"), bytes))
        continue; // track stays unavailable; others still serve
      tml_message* seq = tml_load_memory(bytes.data(), int(bytes.size()));
      if (!seq)
        continue;
      unsigned int lenMs = 0;
      if (tml_get_info(seq, nullptr, nullptr, nullptr, nullptr, &lenMs))
        seconds[i] = double(lenMs) / 1000.0;
      if (seconds[i] <= 0) { // fall back to event scan
        double last = 0;
        for (tml_message* m = seq; m; m = m->next)
          last = std::max(last, double(m->time) / 1000.0);
        seconds[i] = last + 2.0;
      }
      base[i] = seq;
    }
    readyFlag = true;
    return true;
  }

  void close() {
    for (auto*& b : base)
      if (b) {
        tml_free(b);
        b = nullptr;
      }
    seconds.fill(0);
    cursor = nullptr;
    track = pending = -1;
    pos = 0;
    gain = target = 0;
    if (font) {
      tsf_close(font);
      font = nullptr;
    }
    readyFlag = false;
  }

  bool ready() const { return readyFlag; }
  bool hasTrack(int i) const { return readyFlag && i >= 0 && i < kTracks && base[i] != nullptr; }
  // True while the engine owns the music slot (playing or fading out a previous track).
  bool serving() const { return readyFlag && (track >= 0 || pending >= 0); }
  bool audible() const { return track >= 0; }

  void beginLocked(int index, double fadeIn) {
    track = index;
    cursor = base[index];
    pos = 0;
    gain = 0;
    target = kTrackGain[index];
    fadeInSeconds = fadeIn;
    tsf_reset(font);
  }

  // Same semantics as the reference's playBiome: fade-out first, then start the new
  // track, fade-in follows. No overlap. Safe to call under the device lock.
  void select(int index, double fadeIn = 3.0) {
    if (!hasTrack(index)) {
      stop(0.25);
      return;
    }
    if (pending == -1 && track == index)
      return; // already on this track
    if (pending == index)
      return; // switch already staged
    if (track >= 0 || pending >= 0) {
      pending = index;
      target = 0;
      fadeOutSeconds = 1.5;
      return;
    }
    beginLocked(index, fadeIn);
  }

  void stop(double fadeSeconds = 0.22) {
    if (track < 0 && pending < 0)
      return;
    pending = -2;
    target = 0;
    fadeOutSeconds = std::max(0.01, fadeSeconds);
  }

  // Jump into the middle of INTRO (film seek). Events before t are applied
  // silently except note-ons, which the reference skips as well.
  void startAt(int index, double startSeconds, double fadeIn = 0.04) {
    if (!hasTrack(index))
      return;
    beginLocked(index, fadeIn);
    double limit = std::max(0.0, startSeconds);
    while (cursor && double(cursor->time) / 1000.0 < limit) {
      apply(*cursor, /*silent=*/true);
      cursor = cursor->next;
    }
    pos = limit;
  }

  void apply(const tml_message& m, bool silent) {
    switch (m.type) {
    case TML_NOTE_ON:
      if (!silent)
        tsf_channel_note_on(font, m.channel, m.key, float(m.velocity) / 127.0f);
      break;
    case TML_NOTE_OFF:
      if (!silent)
        tsf_channel_note_off(font, m.channel, m.key);
      break;
    case TML_PROGRAM_CHANGE:
      tsf_channel_set_presetnumber(font, m.channel, m.program, 0);
      break;
    case TML_CONTROL_CHANGE:
      tsf_channel_midi_control(font, m.channel, m.control, m.control_value);
      break;
    case TML_PITCH_BEND:
      tsf_channel_set_pitchwheel(font, m.channel, int(m.pitch_bend));
      break;
    case TML_SET_TEMPO:
    default:
      break; // tml already converted times through the tempo map
    }
  }

  // One mono frame, advance the envelope/playhead. Called by the audio path only.
  float nextFrame() {
    if (track < 0) {
      if (pending >= 0 || pending == -2) {
        if (gain > 0) { // fade-out in progress before any track was active
          gain = std::max(0.0, gain - 1.0 / (fadeOutSeconds * kRate));
          return 0.f;
        }
        finishSwitch();
      }
      return 0.f;
    }
    // Exponential-free envelope: linear ramps like the reference's linearRampToValueAtTime.
    const double stepIn = 1.0 / (fadeInSeconds * kRate), stepOut = 1.0 / (fadeOutSeconds * kRate);
    if (gain < target)
      gain = std::min(target, gain + stepIn);
    else if (gain > target)
      gain = std::max(target, gain - stepOut);
    if (pending != -1 && gain <= 0.0009 && target == 0) {
      finishSwitch();
      if (track < 0)
        return 0.f;
    }
    while (cursor && double(cursor->time) / 1000.0 <= pos) {
      apply(*cursor, false);
      cursor = cursor->next;
    }
    if (!cursor && pos >= seconds[track]) {
      if (kTrackLoop[track]) {
        cursor = base[track];
        pos = 0;
        tsf_note_off_all(font); // dropped note-offs must not ring across the wrap
      } else {
        tsf_reset(font);
        track = -1;
        pending = -1;
        gain = target = 0;
        return 0.f;
      }
    }
    float frame = 0.0f;
    tsf_render_float(font, &frame, 1, 0);
    pos += 1.0 / kRate;
    return frame * float(gain);
  }

  void finishSwitch() {
    tsf_reset(font); // stop voices and clear channel state from the outgoing track
    if (pending >= 0) {
      const int next = pending;
      pending = -1;
      beginLocked(next, 3.0);
    } else { // pending == -2: stop requested
      track = -1;
      pending = -1;
      gain = target = 0;
      pos = 0;
    }
  }
};
} // namespace vy::music181

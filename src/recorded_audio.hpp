#pragma once
// Recorded 1.8.1 audio assets (146 clips: CC0 1.0 / public domain, plus the
// single CC-BY 4.0 windPass). The synth bank stays as-is for headless tests
// and as a fallback: a clip only replaces its synthesized counterpart when
// setRoot() was called with a readable assets/audio tree and decoding worked.
// This mirrors the reference 1.8.1 bus, where the licensed asset wins and the
// procedural synth is the fallback. Decoding happens once, on the main thread,
// before any audio bank warm-up; the SDL callback never touches the disk.
#include "recorded_data.hpp"
#include <cmath>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <string>
#include <unordered_map>
#include <vector>
#define MINIMP3_IMPLEMENTATION
#include "vendor/minimp3/minimp3_ex.h"
namespace vy::recorded {
// Decoded clips are mono at the port's mixer rate.
constexpr int RATE = 22050;
struct Stats {
  int decoded = 0;
  int failed = 0;
  int missing = 0;
  bool attempted = false;
};
namespace detail {
struct Registry {
  std::filesystem::path root;
  std::unordered_map<std::string, std::vector<float>> clips;
  Stats stats;
  bool enabled = false;
};
inline Registry& registry() {
  static Registry r;
  return r;
}
inline std::vector<float> toMonoFloat(const float* interleaved, size_t frames, int channels) {
  std::vector<float> mono(frames);
  if (channels <= 1) {
    std::memcpy(mono.data(), interleaved, frames * sizeof(float));
    return mono;
  }
  float inv = 1.f / float(channels);
  for (size_t i = 0; i < frames; ++i) {
    double acc = 0;
    for (int c = 0; c < channels; ++c)
      acc += interleaved[i * size_t(channels) + size_t(c)];
    mono[i] = float(acc * inv);
  }
  return mono;
}
inline std::vector<float> resampleTo22050(std::vector<float> mono, int srcRate) {
  if (srcRate == RATE)
    return mono;
  double ratio = double(srcRate) / double(RATE);
  size_t outN = size_t(std::floor(double(mono.size()) / ratio));
  std::vector<float> out(outN);
  if (outN == 0)
    return out;
  for (size_t i = 0; i < outN; ++i) {
    double pos = double(i) * ratio;
    size_t i0 = size_t(pos);
    size_t i1 = std::min(i0 + 1, mono.size() - 1);
    double f = pos - double(i0);
    out[i] = float(mono[i0] * (1.0 - f) + mono[i1] * f);
  }
  return out;
}
inline bool decodeMp3(const std::filesystem::path& path, Stats& st, std::vector<float>& out) {
  out.clear();
  mp3dec_ex_t dec{};
  if (mp3dec_ex_open(&dec, path.string().c_str(), MP3D_DO_NOT_SCAN) != 0) {
    ++st.failed;
    return false;
  }
  size_t capacity = 0;
  std::vector<int16_t> pcm;
  pcm.reserve(size_t(dec.info.channels) * (size_t(dec.samples ? dec.samples : dec.info.hz) * 30) + 4096);
  int16_t chunk[4096];
  size_t read = 0;
  while ((read = mp3dec_ex_read(&dec, chunk, 4096)) > 0)
    pcm.insert(pcm.end(), chunk, chunk + read);
  const int channels = dec.info.channels;
  const int hz = dec.info.hz;
  mp3dec_ex_close(&dec);
  if (pcm.empty() || channels < 1 || channels > 2 || hz <= 0) {
    ++st.failed;
    return false;
  }
  std::vector<float> mono(pcm.size() / size_t(channels));
  double inv = 1.0 / (32768.0 * double(channels));
  for (size_t i = 0; i < mono.size(); ++i) {
    double acc = 0;
    for (int c = 0; c < channels; ++c)
      acc += pcm[i * size_t(channels) + size_t(c)];
    mono[i] = float(acc * inv);
  }
  out = resampleTo22050(std::move(mono), hz);
  (void)capacity;
  return !out.empty();
}
inline bool decodeWav(const std::filesystem::path& path, Stats& st, std::vector<float>& out) {
  out.clear();
  std::ifstream in(path, std::ios::binary);
  if (!in) {
    ++st.failed;
    return false;
  }
  std::vector<char> buf((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
  if (buf.size() < 44 || std::memcmp(buf.data(), "RIFF", 4) != 0 ||
      std::memcmp(buf.data() + 8, "WAVE", 4) != 0) {
    ++st.failed;
    return false;
  }
  size_t p = 12, dataOff = 0, dataSize = 0;
  uint16_t format = 0, channels = 0, bits = 0;
  uint32_t rate = 0;
  bool haveFmt = false;
  while (p + 8 <= buf.size()) {
    uint32_t sz = uint32_t(uint8_t(buf[p + 4])) | (uint32_t(uint8_t(buf[p + 5])) << 8) |
                  (uint32_t(uint8_t(buf[p + 6])) << 16) | (uint32_t(uint8_t(buf[p + 7])) << 24);
    const char* id = buf.data() + p;
    if (std::memcmp(id, "fmt ", 4) == 0 && sz >= 16 && p + 8 + sz <= buf.size()) {
      format = uint16_t(uint8_t(buf[p + 8])) | (uint16_t(uint8_t(buf[p + 9])) << 8);
      channels = uint16_t(uint8_t(buf[p + 10])) | (uint16_t(uint8_t(buf[p + 11])) << 8);
      rate = uint32_t(uint8_t(buf[p + 12])) | (uint32_t(uint8_t(buf[p + 13])) << 8) |
             (uint32_t(uint8_t(buf[p + 14])) << 16) | (uint32_t(uint8_t(buf[p + 15])) << 24);
      bits = uint16_t(uint8_t(buf[p + 22])) | (uint16_t(uint8_t(buf[p + 23])) << 8);
      haveFmt = true;
    } else if (std::memcmp(id, "data", 4) == 0) {
      dataOff = p + 8;
      dataSize = std::min<size_t>(sz, buf.size() - dataOff);
    }
    p += 8 + sz + (sz & 1);
  }
  if (!haveFmt || dataOff == 0 || (format != 1 && format != 3) || channels < 1 || channels > 2) {
    ++st.failed;
    return false;
  }
  if (format == 3 && bits != 32) {
    ++st.failed;
    return false;
  }
  if (format == 1 && bits != 8 && bits != 16 && bits != 24 && bits != 32) {
    ++st.failed;
    return false;
  }
  const int bytesPer = int(bits / 8);
  const size_t frames = dataSize / (size_t(channels) * size_t(bytesPer));
  std::vector<float> mono(frames);
  const unsigned char* d = reinterpret_cast<const unsigned char*>(buf.data() + dataOff);
  for (size_t i = 0; i < frames; ++i) {
    double acc = 0;
    for (int c = 0; c < int(channels); ++c) {
      const unsigned char* s = d + (i * size_t(channels) + size_t(c)) * size_t(bytesPer);
      double v = 0;
      if (format == 3) {
        float f;
        std::memcpy(&f, s, 4);
        v = f;
      } else if (bits == 8) {
        v = (double(*s) - 128.0) / 128.0;
      } else if (bits == 16) {
        int16_t x = int16_t(uint16_t(s[0]) | (uint16_t(s[1]) << 8));
        v = double(x) / 32768.0;
      } else if (bits == 24) {
        int32_t x = int32_t(uint32_t(s[0]) | (uint32_t(s[1]) << 8) | (uint32_t(s[2]) << 16));
        if (x & 0x800000)
          x |= ~0xFFFFFF;
        v = double(x) / 8388608.0;
      } else {
        int32_t x = int32_t(uint32_t(s[0]) | (uint32_t(s[1]) << 8) | (uint32_t(s[2]) << 16) | (uint32_t(s[3]) << 24));
        v = double(x) / 2147483648.0;
      }
      acc += v;
    }
    mono[i] = float(acc / double(channels));
  }
  out = resampleTo22050(std::move(mono), int(rate));
  return !out.empty();
}
} // namespace detail
// Decode every manifest clip once. Failures are counted, never thrown: the synth
// bank remains a working fallback, exactly like the reference's synthFoley path.
inline const Stats& setRoot(const std::filesystem::path& assetsRoot) {
  auto& r = detail::registry();
  r.root = assetsRoot / "audio";
  r.clips.clear();
  r.stats = Stats{};
  r.stats.attempted = true;
  for (const auto& e : manifest()) {
    const std::filesystem::path p = r.root / e.relpath;
    if (!std::filesystem::is_regular_file(p)) {
      ++r.stats.missing;
      continue;
    }
    std::vector<float> pcm;
    bool ok = false;
    if (p.extension() == ".mp3")
      ok = detail::decodeMp3(p, r.stats, pcm);
    else if (p.extension() == ".wav")
      ok = detail::decodeWav(p, r.stats, pcm);
    else
      ++r.stats.failed;
    if (ok) {
      r.clips.emplace(e.id, std::move(pcm));
      ++r.stats.decoded;
    }
  }
  r.enabled = !r.clips.empty();
  return r.stats;
}
inline bool enabled() {
  return detail::registry().enabled;
}
// assets/audio once setRoot() ran, otherwise an empty path (engine stays closed).
inline std::filesystem::path audioDir() {
  return detail::registry().root;
}
inline std::filesystem::path musicDir() {
  auto root = detail::registry().root;
  return root.empty() ? std::filesystem::path{} : root / "runtime" / "music";
}
inline const Stats& stats() {
  return detail::registry().stats;
}
// nullptr when the clip is unavailable or decoding failed (caller falls back to synth).
inline const std::vector<float>* find(const std::string& id) {
  auto& r = detail::registry();
  auto it = r.clips.find(id);
  return it == r.clips.end() ? nullptr : &it->second;
}
// Blend the tail of `pcm` into its head so a hard loop point is inaudible.
inline std::vector<float> crossfadeSeam(std::vector<float> pcm, size_t seam = 1024) {
  if (pcm.size() <= seam * 2)
    return pcm;
  std::vector<float> out = pcm;
  const double inv = 1.0 / double(seam);
  for (size_t i = 0; i < seam; ++i) {
    double u = double(i) * inv;
    out[i] = float(pcm[i] * u + pcm[pcm.size() - seam + i] * (1.0 - u));
  }
  return out;
}
} // namespace vy::recorded

#pragma once
#include "scenery.hpp"
#include "startup_data.hpp"
#include <filesystem>
#include <unordered_map>
namespace vy::startup {
inline double ease(double a, double b, double x) {
  double t = clamp((x - a) / (b - a), 0., 1.);
  return t * t * (3 - 2 * t);
}
inline RGB rgb(const char *s) {
  auto n = [](char c) { return c <= '9' ? c - '0' : (c | 32) - 'a' + 10; };
  return {uint8_t(n(s[1]) * 16 + n(s[2])), uint8_t(n(s[3]) * 16 + n(s[4])),
          uint8_t(n(s[5]) * 16 + n(s[6]))};
}
struct Canvas {
  Raster r;
  double alpha = 1;
  Canvas(int w, int h) : r(w, h) {}
  void pixel(int x, int y, RGB c, double a) {
    if (x < 0 || y < 0 || x >= r.w || y >= r.h || a <= 0)
      return;
    auto k = (size_t(y) * r.w + x) * 4;
    a = std::min(1., a);
    if (a >= 1) {
      r.data[k] = c.r;
      r.data[k + 1] = c.g;
      r.data[k + 2] = c.b;
      r.data[k + 3] = 255;
      return;
    }
    // All terms are nonnegative; conversion after +.5 equals Math.round here.
    // Opaque destination makes source-over output alpha exactly 1 (no divisions).
    if (r.data[k + 3] == 255) {
      double inv = 1 - a;
      r.data[k] = uint8_t(int(c.r * a + r.data[k] * inv + .5));
      r.data[k + 1] = uint8_t(int(c.g * a + r.data[k + 1] * inv + .5));
      r.data[k + 2] = uint8_t(int(c.b * a + r.data[k + 2] * inv + .5));
      return;
    }
    double old = r.data[k + 3] / 255., out = a + old * (1 - a);
    if (out <= 0)
      return;
    uint8_t col[] = {c.r, c.g, c.b};
    for (int j = 0; j < 3; j++)
      r.data[k + j] =
          uint8_t(clamp(jr((col[j] * a + r.data[k + j] * old * (1 - a)) / out), 0, 255));
    r.data[k + 3] = uint8_t(jr(out * 255));
  }
  void rect(double x, double y, double w, double h, RGB c) {
    if (w < 0) {
      x += w;
      w = -w;
    }
    if (h < 0) {
      y += h;
      h = -h;
    }
    if (alpha >= 1 && x == std::floor(x) && y == std::floor(y) && w == std::floor(w) &&
        h == std::floor(h)) {
      int left = std::max(0, int(x)), right = std::min(r.w, int(x + w));
      if (left >= right)
        return;
      for (int j = std::max(0, int(y)); j < std::min(r.h, int(y + h)); ++j) {
        auto *dst = r.data.data() + (size_t(j) * r.w + left) * 4;
        for (int i = left; i < right; ++i, dst += 4) {
          dst[0] = c.r;
          dst[1] = c.g;
          dst[2] = c.b;
          dst[3] = 255;
        }
      }
      return;
    }
    for (int j = std::max(0, int(std::floor(y))); j < std::min(r.h, int(std::ceil(y + h))); j++)
      for (int i = std::max(0, int(std::floor(x))); i < std::min(r.w, int(std::ceil(x + w))); i++) {
        double coverage = (std::min(x + w, i + 1.) - std::max(x, double(i))) *
                          (std::min(y + h, j + 1.) - std::max(y, double(j)));
        pixel(i, j, c, alpha * coverage);
      }
  }
  void R(double x, double y, double w, double h, const char *c) {
    rect(jr(x), jr(y), w, h, rgb(c));
  }
  void O(double x, double y, double rx, double ry, const char *c) {
    for (int k = -int(std::floor(ry)); k <= ry; k++) {
      int s = jr(rx * std::sqrt(std::max(0., 1 - k * k / (ry * ry))));
      rect(jr(x) - s, jr(y) + k, 2 * s + 1, 1, rgb(c));
    }
  }
  void L(double x0, double y0, double x1, double y1, const char *c, int n = 1) {
    int x = jr(x0), y = jr(y0), xx = jr(x1), yy = jr(y1), dx = std::abs(xx - x),
        sx = x < xx ? 1 : -1, dy = -std::abs(yy - y), sy = y < yy ? 1 : -1, err = dx + dy;
    for (;;) {
      rect(x, y, n, n, rgb(c));
      if (x == xx && y == yy)
        break;
      int e = 2 * err;
      if (e >= dy) {
        err += dy;
        x += sx;
      }
      if (e <= dx) {
        err += dx;
        y += sy;
      }
    }
  }
  void P(std::initializer_list<std::array<double, 2>> list, const char *col) {
    std::vector<std::array<double, 2>> pts(list);
    double lo = 1e5, hi = -1e5;
    for (auto p : pts) {
      lo = std::min(lo, p[1]);
      hi = std::max(hi, p[1]);
    }
    RGB c = rgb(col);
    for (int y = std::max(0, int(std::ceil(lo - .5))); y < std::min(double(r.h), hi - .5); y++) {
      std::vector<double> xs;
      for (size_t i = 0, j = pts.size() - 1; i < pts.size(); j = i++) {
        auto a = pts[j], b = pts[i];
        if ((a[1] > y + .5) != (b[1] > y + .5))
          xs.push_back(a[0] + ((y + .5 - a[1]) * (b[0] - a[0])) / (b[1] - a[1]));
      }
      std::sort(xs.begin(), xs.end());
      for (size_t i = 0; i + 1 < xs.size(); i += 2) {
        int l = int(std::ceil(xs[i] - .5)), rr = int(std::ceil(xs[i + 1] - .5));
        rect(l, y, rr - l, 1, c);
      }
    }
  }
  void image(const Raster &src, int x, int y, int w = -1, int h = -1) {
    if (w < 0)
      w = src.w;
    if (h < 0)
      h = src.h;
    if (w < 1 || h < 1)
      return;
    // Sampling preserves the original double arithmetic (including boundary ties).
    // Compute X once per column, Y once per row; skip transparent runs, copy opaque texels.
    int left = std::max(0, x), right = std::min(r.w, x + w);
    if (left >= right || alpha <= 0)
      return;
    std::vector<size_t> columns(size_t(right - left));
    for (int i = left; i < right; ++i)
      columns[size_t(i - left)] = size_t(std::min(src.w - 1, int((i - x + .5) * src.w / w))) * 4;
    for (int j = std::max(0, y); j < std::min(r.h, y + h); ++j) {
      int sy = std::min(src.h - 1, int((j - y + .5) * src.h / h));
      const auto *row = src.data.data() + size_t(sy) * src.w * 4;
      auto *dst = r.data.data() + (size_t(j) * r.w + left) * 4;
      for (int i = left; i < right; ++i, dst += 4) {
        const auto *q = row + columns[size_t(i - left)];
        if (!q[3])
          continue;
        if (q[3] == 255 && alpha >= 1) {
          std::memcpy(dst, q, 4);
          continue;
        }
        pixel(i, j, {q[0], q[1], q[2]}, alpha * q[3] / 255.);
      }
    }
  }
};
struct Pack {
  std::vector<PackedImage> entries;
  struct Cached {
    Raster image;
    uint64_t used = 0;
  };
  std::map<int, Cached> cache;
  uint64_t age = 0;
  std::unordered_map<std::string, int> ids;
  void load(const std::filesystem::path &p) {
    std::ifstream in(p, std::ios::binary);
    char m[4];
    if (!in.read(m, 4) || std::memcmp(m, "VYP2", 4) || readU32(in) != std::size(defs))
      throw std::runtime_error("Invalid startup pack");
    for (auto d : defs) {
      int w = int(readU32(in)), h = int(readU32(in));
      size_t n = readU32(in);
      if (w != d.w || h != d.h || w < 1 || w > 1024 || h < 1 || h > 1024 || n > 4194304)
        throw std::runtime_error("Invalid startup image");
      PackedImage e{w, h, {}};
      e.compressed.resize(n);
      if (!in.read((char *)e.compressed.data(), n))
        throw std::runtime_error("Truncated startup pack");
      entries.push_back(std::move(e));
    }
    for (auto a : named)
      ids.emplace(a.name, a.id);
  }
  const Raster &get(int id) {
    auto it = cache.find(id);
    if (it != cache.end()) {
      it->second.used = ++age;
      return it->second.image;
    }
    if (cache.size() >= 64) {
      auto victim = std::min_element(cache.begin(), cache.end(), [](auto &a, auto &b) {
        return a.second.used < b.second.used;
      });
      cache.erase(victim);
    }
    auto &e = entries.at(size_t(id));
    Raster r(e.w, e.h);
    uLongf n = r.data.size();
    if (uncompress(r.data.data(), &n, e.compressed.data(), e.compressed.size()) != Z_OK ||
        n != r.data.size())
      throw std::runtime_error("Corrupt startup texture");
    return cache.emplace(id, Cached{std::move(r), ++age}).first->second.image;
  }
  int id(const std::string &n) const {
    auto it = ids.find(n);
    if (it == ids.end())
      throw std::runtime_error("Missing startup asset: " + n);
    return it->second;
  }
  void draw(Canvas &c, const std::string &n, int x = 0, int y = 0, int w = -1, int h = -1,
            bool offset = false) {
    int i = id(n);
    auto d = defs[i];
    c.image(get(i), x + (offset ? d.x : 0), y + (offset ? d.y : 0), w, h);
  }
};
inline std::vector<uint32_t> unicode(const std::string &s) {
  std::vector<uint32_t> a;
  for (size_t i = 0; i < s.size();) {
    uint32_t c = uint8_t(s[i++]);
    if (c >= 192) {
      int n = c < 224 ? 1 : c < 240 ? 2 : 3;
      c &= n == 1 ? 31 : n == 2 ? 15 : 7;
      while (n-- && i < s.size())
        c = (c << 6) | (uint8_t(s[i++]) & 63);
    }
    a.push_back(c);
  }
  return a;
}
inline const Glyph *glyph(uint32_t ch, bool ui = false) {
  if (ui) {
    if (ch >= 'a' && ch <= 'z')
      ch -= 32;
    for (auto &g : uiGlyphs)
      if (g.ch == ch)
        return &g;
  } else
    for (auto &g : glyphs)
      if (g.ch == ch)
        return &g;
  return nullptr;
}
inline int width(const std::string &s, int k = 1) {
  int n = 0;
  for (auto ch : unicode(s)) {
    auto *g = glyph(ch);
    n += (g ? g->w : 2) + 1;
  }
  return std::max(0, n - 1) * k;
}
inline void text(Canvas &c, const std::string &s, int x, int y, int k, const char *col,
                 bool shadow = true, bool ui = false) {
  auto run = [&](int dx, int dy, const char *ink) {
    int u = x + dx;
    for (auto ch : unicode(s)) {
      auto *g = glyph(ch, ui);
      if (g)
        for (int j = 0; j < g->count; j++) {
          auto sp = (ui ? uiSpans : spans)[g->offset + j];
          c.R(u + k * sp.x, y + k * sp.y + dy, k * sp.w, k, ink);
        }
      u += (ui ? 6 : (g ? g->w : 2) + 1) * k;
    }
  };
  if (shadow)
    run(1, std::max(1, int(std::floor(k * .48))), "#14232a");
  run(0, 0, col);
}
} // namespace vy::startup

#pragma once
#include "core.hpp"
#include "visual_data.hpp"
#include <array>
#include <map>
#include <utility>
namespace vy {
inline int jr(double x) {
  return int(std::floor(x + .5));
}
inline double artHash(int x, int y, uint32_t n = 0) {
  uint32_t q = uint32_t(x) * 0x27d4eb2du ^ uint32_t(y) * 0x165667b1u ^ n * 0x9e3779b9u;
  q = (q ^ (q >> 15)) * 0x85ebca6bu;
  q = (q ^ (q >> 13)) * 0xc2b2ae35u;
  return double(q ^ (q >> 16)) / 4294967296.;
}
inline double artNoise(double x, double y, uint32_t n) {
  int i = int(std::floor(x)), j = int(std::floor(y));
  double u = fade(x - i), v = fade(y - j);
  auto lerp = [](double a, double b, double t) { return a + (b - a) * t; };
  return lerp(lerp(artHash(i, j, n), artHash(i + 1, j, n), u),
              lerp(artHash(i, j + 1, n), artHash(i + 1, j + 1, n), u), v);
}
struct ArtRng {
  uint32_t x;
  explicit ArtRng(uint32_t n) : x(n) {}
  double next() {
    x = x * 1664525u + 1013904223u;
    return double(x) / 4294967296.;
  }
};
struct Raster {
  int w = 0, h = 0;
  std::vector<uint8_t> data;
  Raster() = default;
  Raster(int width, int height) : w(width), h(height), data(size_t(w) * h * 4) {}
  void rect(int x, int y, int width, int height, RGB c) {
    for (int j = std::max(0, y); j < std::min(h, y + height); j++)
      for (int i = std::max(0, x); i < std::min(w, x + width); i++) {
        auto k = (size_t(j) * w + i) * 4;
        data[k] = c.r;
        data[k + 1] = c.g;
        data[k + 2] = c.b;
        data[k + 3] = 255;
      }
  }
  void line(int x0, int y0, int x1, int y1, RGB c) {
    int dx = std::abs(x1 - x0), sx = x0 < x1 ? 1 : -1, dy = -std::abs(y1 - y0),
        sy = y0 < y1 ? 1 : -1, err = dx + dy;
    for (;;) {
      rect(x0, y0, 1, 1, c);
      if (x0 == x1 && y0 == y1)
        break;
      int e = 2 * err;
      if (e >= dy) {
        err += dy;
        x0 += sx;
      }
      if (e <= dx) {
        err += dx;
        y0 += sy;
      }
    }
  }
  void poly(std::initializer_list<std::array<double, 2>> p, RGB c) {
    std::vector<std::array<double, 2>> pts(p);
    double lo = 1e5, hi = -1e5;
    for (auto a : pts) {
      lo = std::min(lo, a[1]);
      hi = std::max(hi, a[1]);
    }
    for (int y = int(std::ceil(lo - .5)); y < hi - .5; y++) {
      std::vector<double> xs;
      double sy = y + .5;
      for (size_t i = 0, j = pts.size() - 1; i < pts.size(); j = i++) {
        auto a = pts[j], b = pts[i];
        if ((a[1] > sy) != (b[1] > sy))
          xs.push_back(a[0] + ((sy - a[1]) * (b[0] - a[0])) / (b[1] - a[1]));
      }
      std::sort(xs.begin(), xs.end());
      for (size_t i = 0; i + 1 < xs.size(); i += 2) {
        int l = int(std::ceil(xs[i] - .5)), r = int(std::ceil(xs[i + 1] - .5));
        if (r > l)
          rect(l, y, r - l, 1, c);
      }
    }
  }
};
} // namespace vy
#include "strata_fields.hpp"
#include "world_generation.hpp"
namespace vy {
struct BiomeMix {
  int a = 0, b = 0;
  double t = 0;
};
struct Strata {
  const World *p = nullptr; //121 read-only geometry, including the shared presentation consumers.
  std::vector<int> top, bound, open;
  std::vector<uint8_t> biomes, fields, folio, wallPalettes;
  void generate(World &world, const generation::Planet &planet) {
    if (world.cols != planet.world.cols || world.rows != planet.world.rows ||
        world.seed != planet.world.seed || world.original != planet.world.original)
      throw std::runtime_error("Art fields require matching pristine planet");
    p = &world;
    top.assign(planet.heights.begin(), planet.heights.end());
    bound.resize(p->cols);
    biomes.resize(p->cols);
    constexpr uint8_t ids[] = {BIO_TEMPLATE,  BIO_DESERT,  BIO_TUNDRA,  BIO_VOLCANIC,
                               BIO_CRYSTAL,   BIO_BARREN,  BIO_PRAIRIE, BIO_HOT_WASTE,
                               BIO_ICE_WASTE, BIO_REGOLITH};
    for (int x = 0; x < p->cols; x++) {
      biomes[x] = ids[planet.biomes[x]];
      int k = top[x];
      while (k < p->rows) {
        int t = p->original[size_t(k) * p->cols + x];
        if (t != 1 && t != 2)
          break;
        k++;
      }
      bound[x] = k * 16;
    }
    // Master ink is universal, generated once; all other fields depend on this planet.
    static const std::vector<uint8_t> master = terrain::inks();
    fields = master;
    folio = terrain::caveFolio(p->seed);
    wallPalettes.resize(size_t(p->cols) * 16 * 30);
    for (int x = 0; x < int(p->width()); x++) {
      auto m = mixAt(x, 5);
      int a = terrain::paletteOf(m.a), b = terrain::paletteOf(m.b), t = jr(m.t * 32);
      for (int k = 0; k < 10; k++)
        for (int c = 0; c < 3; c++) {
          int v = terrain::cavePalettes[a][k][c];
          if (a != b && m.t >= .02)
            v = jr(v + ((int(terrain::cavePalettes[b][k][c]) - v) * t) / 32.);
          wallPalettes[size_t(x) * 30 + k * 3 + c] = uint8_t(v);
        }
    }
    reset();
  }
  void load(World &world, const std::string &file) {
    p = &world;
    std::ifstream in(file, std::ios::binary);
    char magic[4];
    if (!in.read(magic, 4) || std::memcmp(magic, "VYS2", 4) || int(readU32(in)) != p->cols ||
        int(readU32(in)) != p->rows)
      throw std::runtime_error("Invalid terrain fields");
    top.resize(p->cols);
    bound.resize(p->cols);
    for (auto &v : top)
      v = int(readU32(in));
    for (auto &v : bound)
      v = int(readU32(in));
    auto bytes = [&](std::vector<uint8_t> &v, size_t n) {
      v.resize(n);
      if (!in.read((char *)v.data(), n))
        throw std::runtime_error("Truncated terrain fields");
    };
    bytes(biomes, p->cols);
    bytes(fields, 8 * 256 * 128);
    bytes(folio, 512 * 256);
    bytes(wallPalettes, size_t(p->cols) * 16 * 30);
    reset();
  }
  void reset() {
    open = top;
    for (int x = 0; x < p->cols; x++)
      while (open[x] < p->rows && !p->at(x, open[x]))
        open[x]++;
  }
  void edit(int tx, int ty) {
    tx = wrapi(tx, p->cols);
    if (ty <= open[tx]) {
      int row = std::min(open[tx], ty);
      while (row < p->rows && !p->at(tx, row))
        row++;
      open[tx] = row;
    }
  }
  BiomeMix mixAt(double px, int radius = 8) const {
    double width = p->width(), x = wrap(px, width), R = radius * 16.;
    // 1.8.4 (commit 97433c2f, "Optimiza texto, biomas y consultas de flora"):
    // selección de los dos máximos en una pasada O(n) sin vector temporal ni
    // ordenación completa. Los empates conservan la primera inserción, como
    // hacía el stable_sort por peso desc; BIOME_COUNT acota los distintos.
    std::array<std::pair<int, double>, BIOME_COUNT> weights{};
    size_t count = 0;
    for (int i = int(std::floor((x - R) / 16)); i <= int(std::floor((x + R) / 16)); i++) {
      int c = wrapi(i, p->cols);
      double d = std::abs((c + .5) * 16 - x);
      if (d > width / 2)
        d = width - d;
      if (d >= R)
        continue;
      int b = biomes[c];
      size_t j = 0;
      while (j < count && weights[j].first != b)
        j++;
      if (j == count)
        weights[count++] = {b, 1 - d / R};
      else
        weights[j].second += 1 - d / R;
    }
    size_t iFirst = SIZE_MAX, iSecond = SIZE_MAX;
    for (size_t i = 0; i < count; i++) {
      if (iFirst == SIZE_MAX || weights[i].second > weights[iFirst].second) {
        iSecond = iFirst;
        iFirst = i;
      } else if (iSecond == SIZE_MAX || weights[i].second > weights[iSecond].second)
        iSecond = i;
    }
    int a = iFirst == SIZE_MAX ? biomes[0] : weights[iFirst].first,
        b = iSecond == SIZE_MAX ? a : weights[iSecond].first;
    double t = iSecond == SIZE_MAX
                   ? 0.
                   : clamp(weights[iSecond].second / (weights[iFirst].second + weights[iSecond].second), 0., .5);
    return {a, b, t};
  }
  std::array<int8_t, 324> patch(int x0, int y0) const {
    std::array<int8_t, 324> light{};
    for (int j = 0; j < 18; j++)
      for (int i = 0; i < 18; i++) {
        int x = wrapi(x0 + i - 7, p->cols), y = y0 + j - 7;
        light[j * 18 + i] = p->at(x, y)   ? -1
                            : y < open[x] ? clamp(6 - std::max(0, y - top[x]), 0, 6)
                                          : 0;
      }
    for (int level = 6; level > 1; level--)
      for (int j = 1; j < 17; j++)
        for (int i = 1; i < 17; i++) {
          int k = j * 18 + i;
          if (light[k] != level)
            continue;
          for (int off : {-1, 1, -18, 18})
            if (light[k + off] >= 0 && light[k + off] < level - 1)
              light[k + off] = int8_t(level - 1);
        }
    return light;
  }
  static std::array<double, 4> corners(const std::array<int8_t, 324> &grid, int col, int row) {
    int k = (row + 7) * 18 + col + 7, v = grid[k];
    auto get = [&](int o) { return grid[k + o] < 0 ? v : int(grid[k + o]); };
    auto corner = [&](int a, int b) {
      return (v + get(a) + get(b) + (grid[k + a] < 0 || grid[k + b] < 0 ? v : get(a + b))) * .25;
    };
    return {corner(-1, -18), corner(1, -18), corner(-1, 18), corner(1, 18)};
  }
  int fx(int field, int key) const {
    return fields[field * 32768 + key];
  }
  void inclusions(Raster &c, int tx, int ty, int t, int px, int py, int detail) const {
    ArtRng r(uint32_t(tx + 13) * 67399u ^ uint32_t(ty + 7) * 89381u ^ p->seed);
    if (hasGrain[t]) {
      RGB a = grainColors[t][0], b = grainColors[t][1], e = grainColors[t][2];
      for (int k = 0; k < 3; k++) {
        double x = px + 3 + std::floor(r.next() * 9), y = py + 4 + std::floor(r.next() * 9),
               w = k ? 2 : 3, h = t == 13 || t == 15 || t==16 ? 3 : 1;
        c.poly({{x - w, y}, {x - 1, y - h - 1}, {x + w, y - 1}, {x + w, y + 1}, {x, y + 2}}, a);
        c.line(int(x - w + 1), int(y), int(x), int(y - h), b);
        c.rect(int(x), int(y - h), 2, 1, e);
      }
      return;
    }
    if (detail < 2)
      return;
    if ((t == 2 || t == 1) && r.next() < .63) {
      double x = px + 5 + std::floor(r.next() * 6), y = py + 7 + std::floor(r.next() * 6),
             w = 2 + std::floor(r.next() * 3);
      c.poly({{x - w, y},
              {x - w + 1, y - 2},
              {x + 1, y - 3},
              {x + w, y - 1},
              {x + w - 1, y + 1},
              {x - 1, y + 1}},
             {105, 93, 75});
      c.poly({{x - w, y}, {x - w + 1, y - 2}, {x + 1, y - 3}, {x + w - 1, y - 1}, {x, y}},
             {149, 129, 106});
      if (w > 2)
        c.rect(int(x - 1), int(y - 2), 2, 1, {173, 153, 121});
    }
    if ((t == 4 || t == 8) && r.next() < .61) {
      int x = px + 3 + int(std::floor(r.next() * 8)), y = py + 2 + int(std::floor(r.next() * 12));
      c.rect(x, y, 2, 1, t == 4 ? RGB{174, 144, 108} : RGB{116, 112, 106});
      c.rect(x + 3, y - 1, 1, 1, t == 4 ? RGB{222, 201, 145} : RGB{138, 129, 119});
    }
  }
  Raster bake(int cx, int cy, int det) const {
    int x0 = cx * 64, y0 = cy * 64, w = std::min(64, int(p->width()) - x0),
        h = std::min(64, int(p->height()) - y0), ox = p->seed & 511, oy = (p->seed >> 10) & 255;
    Raster c(w, h);
    auto light = patch(cx * 4, cy * 4);
    for (int col = 0; col < w / 16; col++) {
      int tx = cx * 4 + col, surf = top[tx] * 16, bd = bound[tx], biome = biomes[tx];
      bool lunar = biome == BIO_REGOLITH;
      if (surf > y0 + h + 2)
        continue;
      for (int row = 0; row < h / 16; row++) {
        int ty = cy * 4 + row, t = p->at(tx, ty), above = p->at(tx, ty - 1),
            below = p->at(tx, ty + 1), left = p->at(tx - 1, ty), right = p->at(tx + 1, ty),
            sx = col * 16, sy = row * 16;
        bool direct = ty < open[tx];
        int depTile = ty - top[tx];
        if (!t && (depTile < 0 || (direct && depTile == 0)))
          continue;
        auto rays = corners(light, col, row);
        int diag = p->at(tx - 1, ty - 1);
        bool frozenCap = t == 6 && (biome == BIO_ICE_WASTE || biome == BIO_TUNDRA);
        int matrix = frozenCap ? 7 : t;
        bool contacts = det > 1 && (matrix == 7 || matrix == 4 || matrix == 5 || matrix == 3);
        std::array<int, 9> strata = {diag,
                                     above,
                                     p->at(tx + 1, ty - 1),
                                     left,
                                     t,
                                     right,
                                     p->at(tx - 1, ty + 1),
                                     below,
                                     p->at(tx + 1, ty + 1)};
        int tex = t == 1 || t == 2 ? 0 : t == 4 ? 2 : t == 5 ? 3 : t == 7 ? 4 : t == 0 ? 5 : 1;
        for (int u = 0; u < 16; u++) {
          int X = x0 + sx + u, idx = (X + ox) & 255,
              offset = oy + jr(7 * std::sin(((2 * 3.141592653589793 * X) / p->width()) * 5));
          int near = bound[wrapi(tx + (u < 8 ? -1 : 1), p->cols)];
          double mix = clamp((std::abs(u - 7.5) - 2) / 12, 0., .45),
                 edge = bd + (near - bd) * mix + 4 * (artNoise(X / 18., 4, p->seed) - .5);
          int cover = 3 + int(std::floor(2.7 * artNoise(X / 11., 18, p->seed)));
          double z = (u + .5) / 16, topRay = !t ? rays[0] + (rays[1] - rays[0]) * z : 0,
                 botRay = !t ? rays[2] + (rays[3] - rays[2]) * z : 0;
          int wallX = wrapi(
                  int(std::floor((X / p->width()) * std::max(1, jr(p->width() / 512)) * 512)) + ox,
                  512),
              shear = jr(7 * std::sin((2 * 3.141592653589793 * wallX) / 512));
          for (int v = 0; v < 16; v++) {
            int Y = y0 + sy + v, key = ((Y + offset) & 127) * 256 + idx, dep = Y - surf,
                mat = matrix, ink = fx(tex, key);
            const RGB *palet = materialColors[matrix];
            int alpha = 0;
            RGB wall[10];
            if (!t) {
              for (int n = 0; n < 10; n++) {
                size_t k = size_t(X) * 30 + n * 3;
                wall[n] = {wallPalettes[k], wallPalettes[k + 1], wallPalettes[k + 2]};
              }
              int panel = folio[((Y + oy + shear) & 255) * 512 + wallX];
              double penetration = topRay + ((botRay - topRay) * (v + .5)) / 16;
              int tone = det == 1 ? 1 + (panel >> 1) : panel;
              if (above) {
                int reach = 5 + fx(5, key) + jr(2 * z);
                tone -= v < 2 ? 4 : v < reach ? 3 : v < reach + 4 ? 1 : 0;
              } else if (diag && u < 7 && v < 9 && u + v < 11)
                tone -= 2;
              if (left && u < 3 && (!above || v > 3))
                tone -= u == 0 ? 2 : 1;
              if (right && u >= 14)
                tone--;
              if (below && v > 13)
                tone--;
              palet = wall;
              ink = clamp(tone + jr(penetration * .62), 0, 9);
              if (direct && dep < 56)
                alpha = clamp(jr(((dep - 15) * 255) / 40.), 0, 255);
            } else {
              if (det > 1 && biome != BIO_ICE_WASTE && biome != BIO_HOT_WASTE && !lunar &&
                  (t == 1 || t == 2 || t == 3) && std::abs(Y - bd) < 9 && std::abs(Y - edge) < 10) {
                mat = Y < edge ? 2 : 3;
                ink = fx(mat == 2 ? 0 : 1, key);
                palet = materialColors[mat];
              }
              if (contacts) {
                int cc = int(std::floor((u + fx(6, key) - 6) / 16.)),
                    rr = int(std::floor((v + fx(7, key) - 6) / 16.));
                if (cc || rr) {
                  int other = strata[(rr + 1) * 3 + cc + 1];
                  if (other == 6 && (biome == BIO_ICE_WASTE || biome == BIO_TUNDRA))
                    other = 7;
                  if (other != matrix && (other == 7 || other == 4 || other == 5 || other == 3)) {
                    mat = other;
                    palet = materialColors[other];
                    ink = fx(other == 7 ? 4 : other == 4 ? 2 : other == 5 ? 3 : 1, key);
                  }
                }
              }
              if (mat == 3 && lunar)
                palet = dustColors;
              if (t == 1 || t == 2) {
                if (dep < 8)
                  ink = std::max(0, ink - 2);
                if (std::abs(Y - edge) < 1.7)
                  ink = std::max(0, ink - 1);
              }
              if (!above && t == 1 && v < cover) {
                palet = turfColors;
                ink = v == 0 ? 4 : v == 1 ? 3 : v == cover - 1 ? 0 : 2;
              } else if (!above && t == 6 && v < cover + 3) {
                palet = snowColors;
                ink = clamp(3 + (v < 2 ? 2 : 0) + (ink > 3 ? 1 : 0) - (v >= cover ? 1 : 0), 0, 6);
              } else if (!above && v == 0)
                ink = std::min(6, ink + 2);
              if (dep >= 16 && det > 1) {
                int rag = fx(5, key);
                if (!above && v > 0 && v <= 1 + (rag > 1 ? 1 : 0))
                  ink = std::min(6, ink + 1);
                if (!below && v >= 13 + (rag & 1))
                  ink = std::max(0, ink - 1);
                if (!left && u == 1 && rag > 1 && v < 14)
                  ink = std::min(6, ink + 1);
              }
              if ((u == 15 && !right) || (v == 15 && !below))
                ink = std::max(0, ink - 2);
              else if (u == 0 && !left)
                ink = std::min(6, ink + 1);
            }
            if (t || !direct || dep >= 56)
              alpha = 255;
            auto color = palet[ink];
            size_t i = (size_t(sy + v) * w + sx + u) * 4;
            c.data[i] = color.r;
            c.data[i + 1] = color.g;
            c.data[i + 2] = color.b;
            c.data[i + 3] = uint8_t(alpha);
          }
        }
      }
    }
    for (int y = 0; y < h / 16; y++)
      for (int x = 0; x < w / 16; x++) {
        int tx = cx * 4 + x, ty = cy * 4 + y, t = p->at(tx, ty);
        if (t)
          inclusions(c, tx, ty, t, x * 16, y * 16, det);
        if (t == 1 && det > 1 && !p->at(tx, ty - 1)) {
          ArtRng r(uint32_t(tx) * 7487u ^ p->seed);
          for (int b = 0; b < 4; b++) {
            int xx = x * 16 + b * 4 + int(std::floor(r.next() * 2)),
                ww = 1 + int(std::floor(r.next() * 2));
            RGB color = r.next() > .5 ? RGB{179, 171, 102} : RGB{113, 131, 73};
            c.rect(xx, y * 16, ww, 1, color);
            if (r.next() > .6)
              c.line(xx, y * 16 + 4, xx + 1, y * 16 + 6, {116, 99, 70});
          }
        }
      }
    for (size_t k = 0; k < c.data.size(); k += 4)
      if (c.data[k + 3] == 0)
        c.data[k] = c.data[k + 1] = c.data[k + 2] = 0;
    return c;
  }
};
} // namespace vy

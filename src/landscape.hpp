#pragma once
#include "strata.hpp"
#include <functional>
namespace vy::landscape {
using Point = std::array<double, 2>;
struct Ink {
  Raster image;
  explicit Ink(int w, int h) : image(w, h) {}
  static RGB rgb(const char *s) {
    unsigned n = unsigned(std::stoul(s + 1, nullptr, 16));
    return {uint8_t(n >> 16), uint8_t(n >> 8), uint8_t(n)};
  }
  // Canvas-aligned fractional fillRect for the few non-integer extents used by pixel().
  void fill(double x, double y, double w, double h, RGB c) {
    if (w < 0) {
      x += w;
      w = -w;
    }
    if (h < 0) {
      y += h;
      h = -h;
    }
    for (int j = std::max(0, int(std::floor(y))); j < std::min(image.h, int(std::ceil(y + h))); j++)
      for (int i = std::max(0, int(std::floor(x))); i < std::min(image.w, int(std::ceil(x + w)));
           i++) {
        double area = std::max(0., std::min(double(i + 1), x + w) - std::max(double(i), x)) *
                      std::max(0., std::min(double(j + 1), y + h) - std::max(double(j), y));
        if (area <= 0)
          continue;
        size_t k = (size_t(j) * image.w + i) * 4;
        double a = jr(area * 255) / 255., old = image.data[k + 3] / 255., out = a + old * (1 - a);
        uint8_t col[] = {c.r, c.g, c.b};
        for (int n = 0; n < 3; n++)
          image.data[k + n] =
              out ? uint8_t(jr((col[n] * a + image.data[k + n] * old * (1 - a)) / out)) : 0;
        image.data[k + 3] = uint8_t(jr(out * 255));
      }
  }
  void pixel(double x, double y, double w, double h, RGB c) {
    fill(jr(x), jr(y), w, h, c);
  }
  void pixel(double x, double y, double w, double h, const char *c) {
    pixel(x, y, w, h, rgb(c));
  }
  void line(double x, double y, double xx, double yy, RGB c) {
    image.line(jr(x), jr(y), jr(xx), jr(yy), c);
  }
  void line(double x, double y, double xx, double yy, const char *c) {
    line(x, y, xx, yy, rgb(c));
  }
  void poly(const std::vector<Point> &points, RGB c) {
    double lo = 1e5, hi = -1e5;
    for (auto p : points) {
      lo = std::min(lo, p[1]);
      hi = std::max(hi, p[1]);
    }
    for (int y = int(std::ceil(lo - .5)); y < hi - .5; y++) {
      double sy = y + .5;
      std::vector<double> xs;
      for (size_t i = 0, j = points.size() - 1; i < points.size(); j = i++) {
        auto a = points[j], b = points[i];
        if ((a[1] > sy) != (b[1] > sy))
          xs.push_back(a[0] + ((sy - a[1]) * (b[0] - a[0])) / (b[1] - a[1]));
      }
      std::sort(xs.begin(), xs.end());
      for (size_t i = 0; i + 1 < xs.size(); i += 2) {
        int l = int(std::ceil(xs[i] - .5)), r = int(std::ceil(xs[i + 1] - .5));
        if (r > l)
          image.rect(l, y, r - l, 1, c);
      }
    }
  }
  void poly(const std::vector<Point> &p, const char *c) {
    poly(p, rgb(c));
  }
  void oval(double x, double y, double rx, double ry, RGB c) {
    for (int k = -int(std::floor(ry)); k <= ry; k++) {
      int s = jr(rx * std::sqrt(std::max(0., 1 - (k * k) / (ry * ry))));
      image.rect(jr(x) - s, jr(y) + k, 2 * s + 1, 1, c);
    }
  }
  void oval(double x, double y, double rx, double ry, const char *c) {
    oval(x, y, rx, ry, rgb(c));
  }
};
inline void leaf(Ink &c, double x, double y, double dx, double dy, double th, const char *shadow,
                 const char *light) {
  double len = std::hypot(dx, dy);
  if (!len)
    len = 1;
  double nx = (-dy / len) * th, ny = (dx / len) * th;
  Point tip = {x + dx, y + dy}, l = {x + dx * .46 + nx, y + dy * .46 + ny},
        r = {x + dx * .55 - nx, y + dy * .55 - ny};
  c.poly({{x, y}, l, tip, r}, shadow);
  c.poly({{x, y}, l, tip, {x + dx * .48, y + dy * .48}}, light);
}
inline Raster plant(const generation::Plant &t) {
  Ink c(23, 17);
  double x = 11, y = 15;
  ArtRng q(uint32js(jr(t.x * 7 + t.variant * 119)));
  if (t.kind == "hierba") {
    double h = 5 + q.next() * 3;
    for (int i = 0; i < 10; i++) {
      double a = (i - 4.5) / 4.5, d = (.55 + .45 * q.next()) * h * (1 - .26 * std::abs(a)),
             b = x + a * 2.9, tip = b + a * (2.3 + q.next() * 2);
      c.poly({{b - 1, y}, {b, y - 2}, {tip, y - d}, {b + 1, y - 3}, {b + 1, y}},
             i % 4 == 2 ? "#a8ac62"
             : i % 2    ? "#728049"
                        : "#566947");
    }
    if (t.variant > .5) {
      c.line(x + 1, y - 2, x + 4, y - h - 2, "#9c9759");
      c.pixel(x + 4, y - h - 3, 2, 1, "#bdac73");
    }
  } else if (t.kind == "matorral") {
    for (int i = -2; i <= 2; i++) {
      double dx = i * 3, dy = 3 + q.next() * 5;
      c.line(x, y, x + dx, y - dy, "#666548");
      leaf(c, x + dx * .6, y - dy * .6, dx * .7 - 1, -3, 1.5, "#69784c", "#a0a06a");
    }
  } else if (t.kind == "liquen") {
    for (int j = 0; j < 8; j++) {
      double u = x - 5 + q.next() * 9, v = y - 1 - q.next() * 2;
      double radius = 2 + q.next() * 2;
      c.oval(u, v, radius, 1.5, "#65776a");
      c.pixel(u - 1, v - 1, 2, 1, j % 2 ? "#a7b396" : "#8d9d84");
    }
  } else {
    double v = t.variant ? t.variant : .5;
    if (t.kind == "hongo") {
      int h = jr(8 * (.7 + v * .5));
      c.pixel(x, y - h + 2, 2, h - 2, "#f0d9c0");
      c.pixel(x - 3, y - h, 7, 3, "#c46b6b");
      c.pixel(x - 1, y - h, 2, 1, "#f0d9c0");
    } else if (t.kind == "cristalillo") {
      int h = jr(11 * (.6 + v * .7));
      for (int dy = 0; dy < h; dy++) {
        int hw = std::max(1, jr((1 - double(dy) / h) * 2.5));
        c.pixel(x - hw, y - h + dy, hw * 2, 1, dy < h * .3 ? "#e6d6ff" : "#b58ad8");
      }
    } else if (t.kind == "hueso") {
      int w = jr(4 + v * 4);
      c.pixel(jr(x - w / 2.), y - 2, w, 2, "#d8d2c0");
      c.pixel(jr(x - w / 2.), y - 2, w, 1, "#f0ece0");
      c.pixel(jr(x - w / 2.), y - 4, 1, 2, "#d8d2c0");
      c.pixel(jr(x + w / 2. - 1), y - 4, 1, 2, "#d8d2c0");
    } else
      throw std::runtime_error("Unsupported native plant art");
  }
  return std::move(c.image);
}
inline bool plantHit(const Raster &r, double dx, double dy) {
  int x = int(std::floor(dx + 11)), y = int(std::floor(dy + 15));
  return x >= 0 && y >= 0 && x < r.w && y < r.h && r.data[(size_t(y) * r.w + x) * 4 + 3] != 0;
}
inline constexpr const char *families[] = {"meadow",  "woods",    "dunes",  "mesa",  "taiga",
                                           "glacier", "regolith", "regHot", "regIce"};
inline constexpr const char *palettes[9][9] = {
    {"#9cbcc8", "#89acbd", "#aac5cb", "#84a2a7", "#759394", "#8ca89d", "#799589", "#627f74",
     "#97a385"},
    {"#92b1b6", "#819fa8", "#a7bfc1", "#718f8a", "#64827e", "#8ba491", "#607c68", "#526d5d",
     "#839374"},
    {"#d5b78d", "#bfa081", "#e4cba3", "#c5a27c", "#b28c69", "#d6b48a", "#ae8965", "#93745b",
     "#cdab78"},
    {"#c69d88", "#b18779", "#d4b09a", "#ac826d", "#936d61", "#bd9478", "#957255", "#795c4d",
     "#b08e68"},
    {"#b2c7d4", "#94aebf", "#d1dcd9", "#8ca7b1", "#78969c", "#b2c1bc", "#778e89", "#677f7e",
     "#9daea0"},
    {"#b7cbd9", "#9aafc3", "#d4e1e4", "#99b2c1", "#839cad", "#bdced4", "#829ba9", "#6a8595",
     "#aec1c6"},
    {"#b2a9aa", "#9a939d", "#c4bdba", "#a0979b", "#867d88", "#b7ada8", "#898186", "#6e6976",
     "#aaa09c"},
    {"#c4a18b", "#ac8b82", "#cfb7a0", "#a78979", "#917368", "#b49a86", "#937a68", "#79625a",
     "#b0997c"},
    {"#acbac9", "#95a5b5", "#c6d2d9", "#97a5b0", "#828d9b", "#adbbc6", "#7f8c99", "#687583",
     "#a3b1b9"}};
inline int familyOf(generation::Biome b, bool moon, const std::string &type) {
  if (moon)
    return type == "scorched" ? 7 : type == "frozen" ? 8 : 6;
  constexpr int map[] = {1, 2, 4, 3, 5, 6, 0, 3, 5, 6};
  return map[b];
}
// Strata/palette IDs follow Object.keys(BIOMES), NOT generation::Biome's enum order.
inline int familyOfArt(int biome, bool moon, const std::string &type) {
  switch (biome) {
  case BIO_PRAIRIE:
    return familyOf(generation::Prairie, moon, type);
  case BIO_HOT_WASTE:
    return familyOf(generation::HotWaste, moon, type);
  case BIO_ICE_WASTE:
    return familyOf(generation::IceWaste, moon, type);
  case BIO_REGOLITH:
    return familyOf(generation::Regolith, moon, type);
  case BIO_TEMPLATE:
    return familyOf(generation::Template, moon, type);
  case BIO_DESERT:
    return familyOf(generation::Desert, moon, type);
  case BIO_TUNDRA:
    return familyOf(generation::Tundra, moon, type);
  case BIO_VOLCANIC:
    return familyOf(generation::Volcanic, moon, type);
  case BIO_CRYSTAL:
    return familyOf(generation::Crystal, moon, type);
  case BIO_BARREN:
    return familyOf(generation::Barren, moon, type);
  default:
    throw std::runtime_error("Invalid horizon biome ID");
  }
}
inline double continuous(double x, int w, int n, double seed) {
  double a = (x * n) / w, i = std::floor(a), t = a - i;
  t = t * t * (3 - 2 * t);
  return artHash(int(wrap(i, n)), 0, uint32js(seed)) * (1 - t) +
         artHash(int(wrap(i + 1, n)), 0, uint32js(seed)) * t;
}
struct Band {
  Raster image;
  RGB bottom{};
  int cycles = 0;
};
inline Band horizon(uint32_t seed, int widthTiles, int f, int l) {
  if (widthTiles < 16 || widthTiles > 2048 || f < 0 || f >= 9 || l < 0 || l > 2)
    throw std::runtime_error("Unsupported horizon dimensions/family/layer");
  constexpr double par[] = {.16, .31, .47};
  double ideal = widthTiles * 16 * par[l];
  int cycles = std::max(1, jr(ideal / 720)), w = std::max(146, jr(ideal / cycles));
  Ink c(w, 160);
  RGB base = Ink::rgb(palettes[f][l * 3]), shade = Ink::rgb(palettes[f][l * 3 + 1]),
      lit = Ink::rgb(palettes[f][l * 3 + 2]);
  double s = double(seed) + 251 * l;
  // Original stores s as signed32; bit pattern and additions must preserve that arithmetic.
  int32_t signedSeed;
  uint32_t bits = uint32js(s);
  std::memcpy(&signedSeed, &bits, 4);
  s = signedSeed;
  bool lunar = f >= 6, cold = f == 4 || f == 5, green = f == 0 || f == 1, dune = f == 2,
       mesa = f == 3;
  auto n = [&](double x, double freq, int tag) {
    return continuous(x, w, std::max(2, jr(w / freq)), s + tag);
  };
  auto profile = [&](double x) {
    constexpr int ybase[] = {82, 89, 100}, a[] = {12, 13, 9}, b[] = {5, 8, 4}, d[] = {2, 2, 1};
    return ybase[l] - a[l] * n(x, 94, 19) - b[l] * n(x, 42, 59) - d[l] * n(x, 12, 291);
  };
  auto fill = [&](auto fn, RGB color) {
    for (int x = 0; x < w; x++) {
      int y = jr(fn(x));
      c.image.rect(x, y, 1, 160 - y, color);
    }
  };
  auto scatter = [&](double span, int tag, auto draw) {
    int count = std::max(2, jr(w / span));
    double cw = double(w) / count;
    for (int j = -2; j <= count + 1; j++) {
      ArtRng r(uint32_t(wrapi(j, count)) * 85669u ^ uint32js(s + tag) * 52711u);
      double x = (j + .2 + .6 * r.next()) * cw;
      draw(x, r, cw);
    }
  };
  fill(profile, base);
  if ((green && l == 0) || cold || mesa || lunar) {
    scatter(mesa    ? (l ? 73 : 120)
            : lunar ? 100
            : green ? 130
                    : 105,
            l * 109 + 47, [&](double x, ArtRng &r, double cell) {
              double foot = profile(x) + 5, span = cell * (.57 + r.next() * .42);
              constexpr int lh[] = {13, 9, 5}, mh[] = {43, 25, 9}, ch[] = {50, 26, 10},
                            gh[] = {54, 19, 7};
              double high = (lunar  ? lh
                             : mesa ? mh
                             : cold ? ch
                                    : gh)[l] *
                            (.46 + .55 * r.next()),
                     Y = foot - high;
              if (mesa) {
                double sl = x - span * (.41 + .18 * r.next()),
                       sr = x + span * (.12 + .28 * r.next()), level = Y + 1 + jr(r.next() * 2);
                std::vector<Point> pts = {{x - span, foot + 2},
                                          {sl - span * .12, foot - high * .34},
                                          {sl - span * .06, foot - high * .36},
                                          {sl, Y + 3},
                                          {sl + 2, Y},
                                          {sr, Y},
                                          {sr + 1, level + 4},
                                          {sr + span * .14, level + 7},
                                          {sr + span * .18, foot - high * .28},
                                          {x + span, foot + 4}};
                c.poly(pts, base);
                c.poly({{sr - span * .23, Y + 1},
                        {sr, Y},
                        {sr + 1, level + 4},
                        pts[7],
                        pts[8],
                        pts[9],
                        {x + span * .31, foot + 4}},
                       shade);
                c.line(sl + 2, Y, sr - 2, Y, lit);
                for (int j = 0; j < 3; j++) {
                  double yy = Y + 4 + j * 3;
                  if (yy > foot)
                    break;
                  c.line(sl, yy, sl + span * (.16 + .25 * r.next()), yy, lit);
                }
              } else if (lunar) {
                double v = x - span * .08;
                c.poly({{x - span, foot},
                        {x - span * .68, foot - high * .42},
                        {x - span * .4, Y + 1},
                        {x - span * .24, Y},
                        {v, foot - high * .34},
                        {x + span * .25, foot - high * .22},
                        {x + span * .48, Y + 2},
                        {x + span * .63, Y + 3},
                        {x + span, foot + 2}},
                       base);
                c.poly({{x - span * .24, Y},
                        {v, foot - high * .34},
                        {x + span * .25, foot - high * .22},
                        {x + span * .46, Y + 4},
                        {x + span * .26, foot},
                        {x - span * .17, foot - 1}},
                       shade);
                c.line(x - span * .48, Y + 3, x - span * .27, Y, lit);
              } else {
                double peak = x + (r.next() - .5) * span * .24, Y1 = Y + r.next() * 3,
                       ledge = peak + span * (.17 + .1 * r.next());
                c.poly({{x - span, foot + 2},
                        {x - span * .71, foot - high * .24},
                        {x - span * .49, foot - high * .32},
                        {peak - span * .19, Y + high * .17},
                        {peak, Y},
                        {peak + 3, Y1},
                        {ledge, Y + high * .32},
                        {ledge + span * .1, Y + high * .35},
                        {x + span, foot + 2}},
                       base);
                c.poly({{peak, Y},
                        {peak + 3, Y1},
                        {ledge, Y + high * .32},
                        {ledge + span * .1, Y + high * .35},
                        {x + span, foot + 2},
                        {x + span * .4, foot},
                        {peak + span * .12, foot - high * .53},
                        {peak + span * .16, Y + high * .32}},
                       shade);
                c.poly({{peak - 1, Y},
                        {peak - span * .18, Y + high * .16},
                        {peak - span * .49, foot - high * .34},
                        {peak - span * .29, foot - high * .49},
                        {peak - span * .16, Y + high * .24}},
                       lit);
                if (green || cold)
                  for (int k = 0; k < 3; k++) {
                    double u = .15 + .12 * k + r.next() * .08, xx = peak + span * u,
                           yy = Y + high * (u + .17 + r.next() * .07),
                           z = span * (.08 + .1 * r.next());
                    c.poly({{xx, yy},
                            {xx + z * .35, yy + 1},
                            {xx + z, yy + z * .38},
                            {xx + z * .39, yy + z * .26}},
                           cold ? base : Ink::rgb("#93b4bf"));
                  }
                if (cold)
                  c.poly({{peak, Y},
                          {ledge, Y + high * .32},
                          {peak + span * .11, Y + high * .25},
                          {peak + span * .03, Y + high * .42},
                          {peak - span * .05, Y + high * .16},
                          {peak - span * .14, Y + high * .28},
                          {peak - span * .2, Y + high * .25}},
                         lit);
              }
            });
  }
  if (dune || (mesa && l == 2)) {
    auto crest = [&](double x) {
      constexpr int a[] = {15, 12, 8};
      return profile(x) - a[l] * n(x, 130, 351) - 7 * n(x, 57, 761);
    };
    fill(crest, lit);
    fill([&](double x) { return crest(x) + 1 + 9 * n(x, 73, 305); }, base);
    scatter(65, 51, [&](double x, ArtRng &r, double cell) {
      double y = crest(x) + 3, dx = cell * (.35 + .34 * r.next());
      c.poly({{x, y},
              {x + dx * .35, y - 1},
              {x + dx, y + 2},
              {x + dx * .52, y + 2},
              {x + dx * .28, y + 1}},
             shade);
    });
  }
  if (l > 0 && (green || f == 4)) {
    bool dense = f == 1, taiga = f == 4;
    auto soil = [&](double x) { return profile(x) + 2; };
    scatter(dense ? 4.5 : 5.9, 81, [&](double x, ArtRng &r, double) {
      double mass = n(x, 67, 211);
      if (mass < (dense ? .16 : .4) || r.next() > (dense ? .97 : .78))
        return;
      double y = soil(x), hi = (2 + r.next() * (dense ? 9 : 6)) * (.42 + mass),
             rad = hi * (.55 + .3 * r.next());
      if (taiga)
        c.poly({{x - rad * .75, y},
                {x - rad * .4, y - hi * .35},
                {x - rad * .58, y - hi * .34},
                {x, y - hi * 1.85},
                {x + rad * .49, y - hi * .52},
                {x + rad * .32, y - hi * .54},
                {x + rad * .7, y}},
               shade);
      else {
        c.pixel(x, y - hi, 1, hi + 1, shade);
        for (int j = 0; j < 3; j++) {
          double yy = y - hi * (.72 + r.next() * .46);
          c.oval(x + (j - 1) * rad * .65, yy, std::max(1., rad * .69), std::max(1., hi * .6),
                 shade);
        }
        if (l == 2 && r.next() > .65)
          c.pixel(x - rad, y - hi * 1.55, 2, 1, base);
      }
    });
    if (l == 2) {
      auto meadow = [&](double x) { return soil(x) + 4 + 8 * n(x, 52, 303); };
      fill(meadow, lit);
      fill([&](double x) { return meadow(x) + 8 + 6 * n(x, 78, 145); }, base);
    }
  }
  if (l == 2) {
    scatter(
        lunar  ? 34
        : cold ? 29
               : 19,
        93, [&](double x, ArtRng &r, double cell) {
          double y = profile(x) + 5 + r.next() * 24, dx = cell * (.2 + .6 * r.next());
          if (lunar) {
            double ry = std::max(1., dx * .12);
            c.oval(x, y, dx * .7, ry + 1, lit);
            c.oval(x, y - 1, dx * .71, ry, shade);
            c.pixel(x - dx * .49, y - ry, dx * .39, 1, base);
          } else if (cold) {
            c.poly(
                {{x, y}, {x + dx * .4, y - 3}, {x + dx, y - 4}, {x + dx * .63, y}, {x + 2, y + 1}},
                lit);
            c.line(x + dx * .3, y + 1, x + dx * .7, y - 1, shade);
          } else {
            double yy = y - 1 - r.next() * 2;
            RGB color = r.next() > .5 ? lit : shade;
            c.poly({{x, y}, {x + dx * .4, yy}, {x + dx, y - 1}, {x + dx * .4, y + 1}}, color);
          }
        });
    fill([&](double x) { return profile(x) + 30 + n(x, 64, 196) * 9; }, shade);
  }
  return {std::move(c.image), l == 2 ? shade : base, cycles};
}
} // namespace vy::landscape

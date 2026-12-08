#pragma once
// Included by strata.hpp after the native ink primitives. Data-only procedural fields.
namespace vy::terrain {
inline std::vector<uint8_t> inks() {
  constexpr int N = 256, H = 128, pad = 20, wide = N + pad;
  std::vector<uint8_t> raw(size_t(8) * wide * (H + pad)), out(8 * N * H);
  auto n = [](double x, double y, int k) { return artNoise(x, y, uint32_t(k) + 123666264u); };
  for (int j = -pad; j < H; j++)
    for (int i = -pad; i < N; i++) {
      double x = i + 5312, y = j + 2432;
      int k = (j + pad) * wide + i + pad;
      auto put = [&](int field, int value) {
        raw[size_t(field) * wide * (H + pad) + k] = uint8_t(value);
      };
      double warp = 13 * (n(x / 85, y / 58, 4) - .5) + 5 * (n(x / 23, y / 36, 9) - .5),
             z = y + warp + 4 * n(x / 35, y / 27, 76);
      double a = .49 * n(x / 51, z / 8.6, 31) + .31 * n((x + z * .6) / 15, z / 4.6, 34) +
                 .2 * n(x / 7, z / 2.5, 38),
             band = (y + .06 * x + 6 * n(x / 71, y / 44, 33) + 2 * n(x / 19, y / 24, 119)) / 15.7,
             fr = band - std::floor(band), lens = n(x / 35, y / 19, 315);
      put(0, clamp(int(std::floor((a - .15) * 7.8)) + (fr < .1 && lens > .46    ? -1
                                                       : fr < .17 && lens > .58 ? 1
                                                                                : 0),
                   0, 6));
      double zz = y + warp + .105 * x + 3 * n(x / 18, y / 30, 22), v = n(x / 85, zz / 12, 125),
             sc = n((x - zz * .9) / 24, zz / 5.5, 128),
             u = x * .027 + zz * .044 + 1.9 * n(x / 66, y / 49, 909),
             v2 = zz * .05 + 1.2 * n(x / 60, y / 40, 15), fu = u - std::floor(u),
             fv = v2 - std::floor(v2);
      double base = (.47 * v + .38 * sc + .15 * n(x / 8, y / 5, 27)) * 7.3 - .65;
      int crack = fu < .041 && sc > .46 && v > .34 ? -2 : fu < .067 && sc > .54 ? 1 : 0;
      put(1, clamp(int(std::floor(base)) + crack +
                       (fv < .066 && sc > .52 && fu > .25 ? -2
                        : fv < .105 && sc > .63           ? 1
                                                          : 0),
                   0, 6));
      double crest = (z + x * .04 + 3.1 * n(x / 37, y / 23, 10)) / 10.3,
             t = crest - std::floor(crest);
      put(2, clamp(jr(2.3 + 2 * lens + (t < .15 ? -1 : t < .23 ? 1 : 0) + .55 * (a - .5)), 1, 6));
      put(3, clamp(jr(1.2 + a * 4.2 + (t < .11 ? -1 : t < .2 ? 1 : 0)), 0, 6));
      put(4, clamp(jr(1 + v * 2.3 + sc * 1.5 +
                      (fu < .033 && v > .38   ? 2
                       : fu < .095 && v > .38 ? -1
                                              : 0) +
                      (fv < .043 && sc > .6 ? 1 : 0)),
                   0, 6));
      put(5, clamp(int(std::floor((.73 * v + .27 * sc) * 4)), 0, 3));
      put(6, 6 + clamp(jr(11 * (n(x / 23, y / 19, 714) - .5) + 3 * (n(x / 9, y / 13, 816) - .5)),
                       -6, 6));
      put(7, 6 + clamp(jr(10 * (n(x / 29, y / 22, 815) - .5) + 3 * (n(x / 10, y / 9, 691) - .5)),
                       -6, 6));
    }
  for (int j = 0; j < H; j++)
    for (int i = 0; i < N; i++) {
      double x = std::max(0., double(i - N + pad + 1) / pad),
             y = std::max(0., double(j - H + pad + 1) / pad);
      int k = (j + pad) * wide + i + pad;
      for (int b = 0; b < 8; b++) {
        auto s = raw.data() + size_t(b) * wide * (H + pad);
        double top = s[k] + (x ? x * (int(s[k - N]) - s[k]) : 0),
               bottom =
                   y ? s[k - H * wide] + (x ? x * (int(s[k - H * wide - N]) - s[k - H * wide]) : 0)
                     : top;
        out[size_t(b) * N * H + j * N + i] = uint8_t(jr(top + (bottom - top) * y));
      }
    }
  return out;
}
struct IndexSheet {
  using Pt = std::array<double, 2>;
  std::vector<uint8_t> bits = std::vector<uint8_t>(512 * 256, 3);
  void rect(int x, int y, int w, int h, uint8_t color) {
    for (int j = y; j < y + h; j++)
      for (int i = x; i < x + w; i++)
        bits[(j & 255) * 512 + (i & 511)] = color;
  }
  void poly(const std::vector<Pt> &pts, uint8_t color) {
    double lo = 1e5, hi = -1e5;
    for (auto p : pts) {
      lo = std::min(lo, p[1]);
      hi = std::max(hi, p[1]);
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
          rect(l, y, r - l, 1, color);
      }
    }
  }
  void line(Pt a, Pt b, uint8_t color) {
    int x0 = jr(a[0]), y0 = jr(a[1]), x1 = jr(b[0]), y1 = jr(b[1]), dx = std::abs(x1 - x0),
        sx = x0 < x1 ? 1 : -1, dy = -std::abs(y1 - y0), sy = y0 < y1 ? 1 : -1, err = dx + dy;
    for (;;) {
      rect(x0, y0, 1, 1, color);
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
};
inline std::vector<uint8_t> caveFolio(uint32_t seed) {
  IndexSheet c;
  ArtRng r(seed ^ 585932u);
  const double pi = std::acos(-1.);
  double ph = r.next() * pi;
  auto drift = [&](double x) {
    return 7 * std::sin((x * 2 * pi) / 512 + ph) + 4 * std::sin((x * 6 * pi) / 512 - ph);
  };
  for (int j = 0; j < 12; j++) {
    double x = r.next() * 512, y = r.next() * 256, w = 25 + r.next() * 43, h = 28 + r.next() * 74,
           dx = w * (.28 + .35 * r.next());
    std::vector<IndexSheet::Pt> face = {
        {{x - w * .48, y + h}},        {{x - w * .3, y + h * .81}},   {{x + dx * .11, y + h * .64}},
        {{x + dx * .24, y + h * .47}}, {{x + dx * .63, y + h * .35}}, {{x + dx, y}},
        {{x + w * .77, y - h * .04}},  {{x + w * .58, y + h * .27}},  {{x + w * .32, y + h * .43}},
        {{x + w * .3, y + h * .58}},   {{x - w * .13, y + h * .92}}};
    c.poly(face, 2);
    c.poly({face[2],
            face[3],
            face[4],
            face[5],
            face[6],
            {x + dx * .79, y + h * .28},
            {x + dx * .51, y + h * .42}},
           4);
  }
  for (int j = 0; j < 5; j++) {
    double y = j * 256. / 5;
    std::vector<IndexSheet::Pt> ridge, underside;
    for (int i = 0; i <= 16; i++) {
      double x = i * 512. / 16, z = y + drift(x) * .47 +
                                    (6 + 3 * artHash(j, 3, seed)) *
                                        std::sin((x * 2 * pi) / 512 + 9 * artHash(j, 4, seed)) +
                                    5 * artHash(i % 16, j, seed);
      ridge.push_back({x, z});
      underside.push_back({x, z + 8 + 6 * artHash(i % 16, j + 1, seed)});
    }
    ridge.insert(ridge.end(), underside.rbegin(), underside.rend());
    c.poly(ridge, 2);
  }
  for (int j = 0; j < 29; j++) {
    double x = r.next() * 512, y = r.next() * 256, w = 21 + 54 * r.next(), h = 3 + 10 * r.next(),
           d = 1 + r.next() * 6, dir = r.next() > .35 ? 1 : -1;
    auto pt = [&](double u, double v) -> IndexSheet::Pt { return {x + dir * w * u, y + v * h}; };
    std::vector<IndexSheet::Pt> ridge = {pt(-.72, .52), pt(-.42, .11), pt(-.15, -.03), pt(.4, -.55),
                                         pt(.84, -.56)};
    auto fore = pt(.58, -.26), knot = pt(.04, .38);
    auto color = r.next() > .44 ? 2 : 4;
    c.poly({ridge[0], ridge[1], ridge[2], ridge[3], ridge[4], pt(.95, -.35), pt(.43, .07),
            pt(.05, .72), pt(-.39, 1.01), pt(-.83, .8)},
           uint8_t(color));
    c.poly({ridge[0], ridge[1], ridge[2], ridge[3], fore, knot, pt(-.28, .46)}, 4);
    if (w > 40)
      c.poly({ridge[2], ridge[3], ridge[4], pt(.64, -.47), pt(.11, -.07)}, 5);
    if (j % 3 == 0) {
      auto q = pt(.64, -.14);
      c.line(fore, q, 2);
      c.line(q, {q[0] + dir * d, q[1] + h * .55}, 2);
    }
  }
  return std::move(c.bits);
}
inline constexpr uint8_t cavePalettes[3][10][3] = {{{16, 24, 33},
                                                    {21, 30, 41},
                                                    {26, 37, 46},
                                                    {32, 44, 54},
                                                    {37, 50, 60},
                                                    {43, 56, 65},
                                                    {48, 61, 70},
                                                    {55, 69, 76},
                                                    {61, 75, 81},
                                                    {68, 82, 87}},
                                                   {{17, 25, 37},
                                                    {22, 33, 46},
                                                    {29, 40, 54},
                                                    {35, 47, 61},
                                                    {41, 55, 69},
                                                    {48, 61, 76},
                                                    {54, 69, 81},
                                                    {59, 76, 88},
                                                    {66, 83, 95},
                                                    {73, 91, 101}},
                                                   {{29, 25, 30},
                                                    {37, 32, 38},
                                                    {42, 37, 43},
                                                    {50, 45, 49},
                                                    {57, 51, 54},
                                                    {64, 57, 58},
                                                    {70, 63, 62},
                                                    {76, 69, 65},
                                                    {84, 76, 70},
                                                    {90, 81, 74}}};
inline int paletteOf(int biome) {
  return biome == BIO_ICE_WASTE || biome == BIO_TUNDRA   ? 1
         : biome == BIO_HOT_WASTE || biome == BIO_DESERT ? 2
                                                         : 0;
}
} // namespace vy::terrain

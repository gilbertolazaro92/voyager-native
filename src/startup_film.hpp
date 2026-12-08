#pragma once
#include "startup_canvas.hpp"
namespace vy::startup {
// Absolute-time translation of intro_land.js / intro_film.js 1.6.7.
// Static artwork and actor pose sprites are original build-time resources.
struct Film {
  Pack *p;
  explicit Film(Pack &pack) : p(&pack) {}
  static int ground(double x, int id) {
    return jr(170 + 9 * std::sin(x * .009 + id * 1.3) + 4 * std::sin(x * .024 + id) +
              1.5 * std::sin(x * .071));
  }
  static void light(Canvas &c, double x, double y, double r, double op, const char *col) {
    double a = c.alpha;
    for (int i = 3; i > 0; i--) {
      c.alpha = op * (4 - i) * .13;
      c.O(x, y, r * i / 3, r * i / 3, col);
    }
    c.alpha = a;
  }
  static void shadow(Canvas &c, double x, double y, double r) {
    double a = c.alpha;
    c.alpha = .27;
    c.O(x + 1, y + 1, r, std::max(1., r * .11), "#18262c");
    c.alpha = a;
  }
  void clouds(Canvas &c, int id, double t) {
    ArtRng r(192 + id * 71);
    for (int i = 0; i < 12; i++) {
      double a = r.next(), b = r.next();
      double x = wrap(a * (398 + 140) - t * (1 + b * 2), 538.) - 70, y = 22 + r.next() * 76,
             len = 12 + r.next() * 66;
      c.alpha = .15 + r.next() * .14;
      double ry = 1.4 + r.next() * 1.7;
      c.O(x, y, len, ry, grades[id][8]);
      c.O(x + len * .29, y - 3, len * .51, 1.3, grades[id][8]);
    }
    c.alpha = 1;
  }
  void reeds(Canvas &c, double t, double d) {
    ArtRng r(8085);
    for (int j = 0; j < int(std::ceil(398. / 7)) + 18; j++) {
      double x = wrap(r.next() * 463 - d * 1.6, 463.) - 24, y = 227 + r.next() * 9,
             len = 9 + r.next() * 37, side = (r.next() - .45) * .56,
             wind = std::sin(t * .75 + j * .27) * 2, dx = side * len + wind;
      const char *ink = j % 4 ? "#324b43" : "#55644a";
      c.L(x, y, x + dx * .4, y - len * .49, ink, 2);
      c.L(x + dx * .4, y - len * .49, x + dx, y - len, ink);
      if (j % 4 == 0) {
        c.L(x + dx, y - len, x + dx * 1.1 + 1, y - len - 4, "#775e47", 2);
        c.R(x + dx + 1, y - len - 4, 1, 2, "#b99864");
      }
      if (j % 3 == 0)
        c.P({{{x, y}}, {{x - 2, y - 6}}, {{x - 9 + wind, y - len * .55}}, {{x - 4, y - len * .4}}},
            ink);
    }
  }
  Canvas frame(int id, double t) {
    constexpr int w = 398;
    Canvas c(w, 224);
    const double starts[] = {0, 12, 16, 20};
    double u = t - starts[id];
    int d = jr(11 + std::max(0., u) * (id == 0 ? 4.2 : 2.1));
    p->draw(c, "sky" + std::to_string(id));
    if (id == 3)
      p->draw(c, "host", jr(w * .78 + 6 * std::sin(u * .06) - 55.5), jr(52 - u * .45 - 55.5), 111,
              111);
    else {
      double x = w * (id == 0   ? .71
                      : id == 1 ? .85
                                : .65) -
                 d * .08,
             y = id == 0   ? 98 - ease(0, 11, t) * 28
                 : id == 1 ? 65
                           : 63,
             r = id == 1   ? 13
                 : id == 0 ? 11
                           : 7;
      light(c, x, y, r * 2.9, id == 2 ? .45 : .78, id == 2 ? "#e4eee3" : "#ffd79a");
      c.O(x, y, r, r, id == 1 ? "#ffce8f" : id == 2 ? "#e9e9ca" : "#ffe3a5");
      c.O(x, y - 1, r - 2, r - 2, id == 2 ? "#f8f1d8" : "#ffefbb");
      clouds(c, id, t);
    }
    for (int k = 0; k < 3; k++) {
      std::string n = "band" + std::to_string(id) + "_" + std::to_string(k);
      int bw = defs[p->id(n)].w, bh = defs[p->id(n)].h, y = (k == 2 ? 37 : 36) + (id == 3 ? 11 : 0);
      double speed[] = {.17, .34, .62};
      int shift = jr(49 + id * 69 + d * speed[k]) % bw;
      for (int x = -shift; x < w; x += bw)
        p->draw(c, n, x, y);
      c.R(0, y + bh, w, std::max(0, 224 - y - bh), bottoms[id][k]);
    }
    p->draw(c, "ground" + std::to_string(id), -d, 0);
    auto at = [&](double x) { return ground(x + d, id); };
    if (id == 0) {
      int x = jr(w * .85 - d * .3), y = at(x);
      p->draw(c, std::sin(t * .89) > .65 ? "oakWind" : "oak", x - 57, y - 69, 117, 72);
      for (int j = 0; j < 2; j++) {
        double rise = ease(8 + j * .24, 10.5 + j * .25, t), v = std::max(0., t - 8),
               bx = x - 22 + j * 26 + rise * (12 + j * 5) + v * (j ? 5 : -4),
               by = y - 69 + 12 + j * 5 - rise * (33 + j * 6) + std::sin(v * 1.5 + j) * rise * 4;
        int f = clamp(jr(t * 30), 0, 390);
        p->draw(c, "bird" + std::to_string(j) + "_" + std::to_string(f), jr(bx) - 35, jr(by) - 35,
                -1, -1, true);
      }
      double mist = .35 + .65 * ease(8.5, 11.8, t);
      ArtRng mr(351);
      for (int j = 0; j < 14; j++) {
        double mx = wrap(mr.next() * 518 - t * 2.6, 518.) - 60, my = 138 + mr.next() * 39;
        for (int k = 2; k >= 0; k--) {
          c.alpha = mist * (.025 + .012 * (2 - k));
          c.O(mx, my, 31 + (j % 5) * 8 + k * 7, 2 + k * 1.4, "#e8d9bb");
        }
      }
      c.alpha = .32 * (1 - ease(0, 4, t));
      c.R(0, 0, w, 224, "#19233b");
      c.alpha = 1;
      reeds(c, t, d);
    } else if (id == 1) {
      int x = jr(w * .79 - u * 1.4), y = at(x) - 16, ex = jr(w * .58 + u * 1.5), ey = at(ex),
          f = clamp(jr(u * 30), 0, 150);
      shadow(c, x, y + 16, 14);
      shadow(c, ex, ey, 8);
      p->draw(c, "mesaEva" + std::to_string(f), ex - 80, ey - 90, -1, -1, true);
      p->draw(c, "wheel" + std::to_string(f), x - 60, y - 60, -1, -1, true);
      if (u > 1.8) {
        c.alpha = .7 * ease(1.8, 2.3, u);
        for (double f = .12; f < .9; f += .095)
          c.R(x + (ex - x) * f, y - 10 + (ey - 26 - y + 10) * f, 2, 1, "#ffb788");
        c.alpha = 1;
      }
      ArtRng r(318);
      for (int k = 0; k < 33; k++) {
        double a = r.next(), b = r.next(), xx = wrap(a * w + u * (6 + b * 9), double(w)),
               yy = 124 + r.next() * 82 + std::sin(u + k) * 2;
        c.alpha = .15 + .19 * r.next();
        double ww = 2 + r.next() * 12;
        c.R(xx, yy, ww, 1, "#edbf91");
      }
      c.alpha = 1;
    } else if (id == 2) {
      int x = jr(w * .78 - d * .28), y = at(x) - 8, ex = x - 65, ey = at(ex),
          f = clamp(jr(u * 30), 0, 150);
      shadow(c, x, y + 7, 51);
      shadow(c, ex, ey, 7);
      p->draw(c, "hab" + std::to_string(f), 0, 0, -1, -1, true);
      p->draw(c, "habEva" + std::to_string(f), ex - 80, ey - 90, -1, -1, true);
      if (ease(.15, 3.2, u) > .95) {
        light(c, x - 41, y - 37, 5, ease(2.7, 3.4, u), "#ffc67c");
        c.R(x - 44, y - 37, 6, 1, "#ffcf83");
      }
      ArtRng r(731);
      for (int j = 0; j < 67; j++) {
        double speed = 8 + r.next() * 13,
               xx = wrap(r.next() * w + u * speed * .34 + std::sin(j + u * .37) * 2, double(w)),
               yy = wrap(r.next() * 224 + u * speed, 224.);
        c.alpha = .25 + .46 * r.next();
        c.R(xx, yy, j % 7 == 0 ? 2 : 1, 1, "#fff5de");
      }
      c.alpha = 1;
    } else {
      int x = jr(w * .63 - d * .22), base = at(x + 40);
      double s = .86, cx = x + 4, cy = base - 49, lit = ease(21, 21.36, t);
      for (int k : {6, 18, 44, 79, 96}) {
        int xx = x + jr(k * s);
        c.R(xx - 1, base - 10, 3, std::max(3, at(xx) - base + 11), "#545364");
      }
      p->draw(c, "relay", x, base - jr(47 * s), jr(128 * s), jr(48 * s));
      c.L(cx + 4, cy + 14, cx, cy, "#aaa4aa", 2);
      c.R(cx - 2, cy - 1, 4, 3, lit > .3 ? "#c9f5d6" : "#565968");
      if (lit) {
        light(c, cx, cy, 9, .9 * lit, "#b0f4cf");
        double rad = wrap(t - 21, 2.8) / 2.8;
        for (int side : {-1, 1}) {
          c.alpha = lit * (1 - rad) * .75;
          for (int j = -7; j <= 7; j++) {
            double a = j * .075;
            c.R(cx + side * (5 + rad * 27) * std::cos(a), cy + (5 + rad * 27) * std::sin(a), 1, 1,
                "#b3e8d6");
          }
        }
        c.alpha = 1;
        c.R(x + 46, base - 14, 8, 2, "#f4bb7c");
      }
    }
    return c;
  }
  void intertitle(Canvas &c, double t, bool es) {
    const char *a[2][7] = {
        {"Welcome,", "traveler", "The most amazing journey of your life begins here:", "explore",
         "fight", "build", "discover!"},
        {"Bienvenido,", "viajero", "Aquí comienza el viaje más asombroso de tu vida:", "explora",
         "combate", "construye", "encuentra!"}};
    if (t >= 24)
      return;
    int x = 30, y = jr(270 * .245), k = 2, large = 4;
    auto words = a[es ? 1 : 0];
    if (t < 4) {
      c.alpha = .33 + .67 * ease(0, .55, t);
      text(c, words[0], x, y, k, "#fff2cf");
      if (t >= 1) {
        c.alpha = ease(1, 1.4, t);
        int s = std::min(large + 1, int(std::floor(480 * .67 / width(words[1]))));
        text(c, words[1], x, y + 9 * k + 4, std::max(2, s), "#ffb379");
      }
    } else if (t < 8) {
      std::istringstream in(words[2]);
      std::string word, line;
      int row = 0;
      c.alpha = .42 + .58 * ease(4, 4.32, t);
      while (in >> word) {
        std::string q = line.empty() ? word : line + " " + word;
        if (!line.empty() && width(q, k) > 480 * .57) {
          text(c, line, x, y + row++ * 10 * k, k, "#fff2cf");
          q = word;
        }
        line = q;
      }
      if (!line.empty())
        text(c, line, x, y + row * 10 * k, k, "#fff2cf");
    } else {
      int index = t < 12   ? 3
                  : t < 16 ? 4
                  : t < 20 ? 5
                           : 6,
          s = std::max(2, std::min(large, int(std::floor(480 * .64 / width(words[index])))));
      c.alpha = .45 + .55 * ease(t - std::fmod(t, 4), t - std::fmod(t, 4) + .32, t);
      text(c, words[index], x, y + jr(270 * .075), s, "#ffb379");
    }
    c.alpha = 1;
  }
  Canvas render(double t, bool es, int index, bool muted, double hold, Canvas *menu = nullptr) {
    Canvas c(480, 270);
    int id = t < 12 ? 0 : t < 16 ? 1 : t < 20 ? 2 : 3;
    const double starts[] = {0, 12, 16, 20};
    double trans = id > 0 ? ease(starts[id], starts[id] + 1, t) : 1;
    if (trans < 1) {
      auto a = frame(id - 1, t);
      c.image(a.r, 0, 0, 480, 270);
    }
    auto b = frame(id, t);
    c.alpha = trans;
    c.image(b.r, 0, 0, 480, 270);
    c.alpha = 1;
    p->draw(c, "shade");
    intertitle(c, t, es);
    if (t >= 24) {
      c.alpha = ease(24, 27.5, t) * .68;
      c.R(0, 0, 480, 270, "#10182a");
      c.alpha = ease(24, 28.35, t);
      int lw = jr(std::min({480 * .69, 270 * 1.47, 365.})), lh = jr(lw * 67. / 272);
      p->draw(c, "logo", jr((480 - lw) / 2.), jr((270 - lh) / 2.), lw, lh);
      c.alpha = 1;
    }
    p->draw(c,
            std::string("filmKeys_") + (es ? "es" : "en") + "_" + std::to_string(index) + "_" +
                std::to_string(int(muted)),
            0, 0, -1, -1, true);
    auto skip = es ? skip_es : skip_en;
    c.alpha = hold ? .94 : .81;
    c.R(skip.x + 3, skip.y + skip.h - 3, jr((skip.w - 6) * hold), 2, "#f5ad74");
    c.alpha = 1;
    if (t >= 30 && menu) {
      double scale = std::min({480 * .6 / 240, 270 * .68 / 127, 1.8});
      int sw = jr(240 * scale), sh = jr(127 * scale),
          px = jr(-sw + (480 + sw) * std::min(1., (t - 30) * .5)), py = jr(270 * .5 - sh * .46);
      for (int y = 0; y < 270; y++) {
        int row = clamp(int(std::floor((y - py) / scale)), 0, 126),
            edge = clamp(px + jr(scale * aft[row]), 0, 480);
        size_t k = size_t(y) * 480 * 4;
        std::memcpy(c.r.data.data() + k, menu->r.data.data() + k, size_t(edge) * 4);
      }
      p->draw(c, "pass", px, py, sw, sh);
    }
    return c;
  }
};
} // namespace vy::startup

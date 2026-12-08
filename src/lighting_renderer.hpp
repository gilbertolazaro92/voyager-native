#pragma once
#include "lighting.hpp"
#include <SDL2/SDL_opengl.h>
namespace vy::lighting {
template <class Sink> inline void fixture(const Mount &m, bool lit, Sink rect) {
  auto block = [&](double x, double y, double w, double h, const char *c) {
    rect(jr(x), jr(y), jr(w), jr(h), c, 1.);
  };
  auto line = [&](Point a, Point b, const char *c, int n) {
    int x = jr(a[0]), y = jr(a[1]), xx = jr(b[0]), yy = jr(b[1]), dx = std::abs(xx - x),
        sx = x < xx ? 1 : -1, dy = -std::abs(yy - y), sy = y < yy ? 1 : -1, err = dx + dy;
    for (;;) {
      rect(x, y, n, n, c, 1.);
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
  };
  auto a = m.pin, b = m.joint, e = m.eye;
  int d = m.dir;
  line(a, b, "#1d2731", 4);
  line(b, e, "#26313a", 4);
  line({a[0], a[1] - 1}, {b[0], b[1] - 1}, "#c1bda7", 2);
  line(b, e, "#d18e63", 2);
  block(a[0] - 2, a[1] - 2, 4, 4, "#435664");
  block(a[0] - 1, a[1] - 2, 2, 1, "#e7d5ae");
  block(e[0] - 4, e[1] - 2, 8, 5, "#172833");
  block(e[0] - 3, e[1] - 2, 6, 2, "#9eabac");
  block(e[0] + (d > 0 ? -1 : -3), e[1], 5, 2, lit ? "#fff2c9" : "#829491");
  if (lit)
    block(e[0] + (d > 0 ? 1 : -3), e[1], 2, 1, "#fffbe5");
}
struct Renderer {
  struct Texture {
    GLuint id = 0;
    int w = 0, h = 0, tw = 0, th = 0;
    double left = 0, top = 0;
  };
  std::array<Texture, 3> textures{};
  struct Cache {
    Aperture aperture;
    std::vector<uint8_t> previous, scratch;
    Point origin{};
    int dir = 0;
    double lo = 0, hi = 0, r = 0, skin = 0;
    bool valid = false;
    Cache() {
      previous.reserve(1024);
      scratch.reserve(1024);
    }
  };
  std::array<Cache, 4> caches;
  uint64_t uploads = 0, rebuilds = 0, draws = 0;
  size_t lastVertices = 0;
  void invalidate() {
    for (auto &c : caches)
      c.valid = false;
  }
  template <class Painter> void destroy(Painter &ink) {
    ink.end();
    for (auto &t : textures) {
      if (t.id)
        glDeleteTextures(1, &t.id);
      t = {};
    }
    ink.boundTexture = 0;
    ink.mode = -1;
    invalidate();
  }
  template <class Painter> void init(Painter &ink) {
    if (textures[0].id)
      return;
    ink.end();
    std::array<Raster, 3> raw{{lensMask(), bootMask(), floodMask()}};
    try {
      for (size_t k = 0; k < 3; ++k) {
        auto &s = raw[k];
        auto &t = textures[k];
        t.w = s.w;
        t.h = s.h;
        t.tw = t.th = 1;
        while (t.tw < t.w)
          t.tw *= 2;
        while (t.th < t.h)
          t.th *= 2;
        t.left = k == 0 ? 0 : k == 1 ? -31 : -80;
        t.top = k == 0 ? -154 : k == 1 ? -31 : -80;
        std::vector<uint8_t> data(size_t(t.tw) * t.th * 4);
        for (int y = 0; y < t.h; ++y)
          for (int x = 0; x < t.w; ++x) {
            size_t a = (size_t(y) * t.w + x) * 4, b = (size_t(y) * t.tw + x) * 4;
            for (int c = 0; c < 3; ++c)
              data[b + c] = uint8_t((int(s.data[a + c]) * s.data[a + 3] + 127) / 255);
            data[b + 3] = s.data[a + 3];
          }
        glGenTextures(1, &t.id);
        glBindTexture(GL_TEXTURE_2D, t.id);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, t.tw, t.th, 0, GL_RGBA, GL_UNSIGNED_BYTE,
                     data.data());
        ++uploads;
      }
      if (glGetError() != GL_NO_ERROR)
        throw std::runtime_error("Lighting texture initialization failed");
    } catch (...) {
      destroy(ink);
      throw;
    }
    ink.boundTexture = 0;
    ink.mode = -1;
  }
  const Aperture &mesh(int slot, const World *w, Point o, int dir, double lo, double hi, double r,
                       double skin) {
    auto &c = caches[slot];
    c.scratch.clear();
    if (w)
      for (int y = int(std::floor((o[1] - r) / 16)) - 1; y <= int(std::floor((o[1] + r) / 16)) + 1;
           ++y)
        for (int x = int(std::floor((o[0] - r) / 16)) - 1;
             x <= int(std::floor((o[0] + r) / 16)) + 1; ++x)
          c.scratch.push_back(w->at(x, y));
    if (!c.valid || c.origin != o || c.dir != dir || c.lo != lo || c.hi != hi || c.r != r ||
        c.skin != skin || c.previous != c.scratch) {
      c.aperture.build(w, o, dir, lo, hi, r, skin);
      c.previous.swap(c.scratch);
      c.origin = o;
      c.dir = dir;
      c.lo = lo;
      c.hi = hi;
      c.r = r;
      c.skin = skin;
      c.valid = true;
      ++rebuilds;
    }
    return c.aperture;
  }
  // Screen blend uses premultiplied source: C = S + D*(1-S). Alpha is not a stencil.
  template <class Painter>
  void beam(Painter &ink, int texture, int slot, const World *w, Point o, int dir, double lo,
            double hi, double r, double skin, double ox, double oy, double amount = 1) {
    init(ink);
    const auto &a = mesh(slot, w, o, dir, lo, hi, r, skin);
    const auto &t = textures[texture];
    ink.end();
    glActiveTexture(GL_TEXTURE0);
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, t.id);
    glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
    glBlendFunc(GL_ONE, GL_ONE_MINUS_SRC_COLOR);
    glColor4d(amount, amount, amount, amount);
    auto vertex = [&](Point p) {
      glTexCoord2d(((p[0] - o[0]) * dir - t.left) / t.tw, (p[1] - o[1] - t.top) / t.th);
      glVertex2d(p[0] + ox, p[1] + oy);
    };
    glBegin(GL_TRIANGLE_FAN);
    vertex(o);
    for (auto p : a.points)
      vertex(p);
    if (hi - lo > 6.28 && !a.points.empty())
      vertex(a.points.front());
    glEnd();
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    ink.boundTexture = 0;
    ink.mode = -1;
    ++draws;
    lastVertices = a.points.size() + 1;
  }
  template <class Painter>
  void helmet(Painter &ink, const World &w, Point lens, Point boots, int dir, double ox,
              double oy) {
    beam(ink, 1, 0, &w, boots, 1, -PI, PI, 31, .85, ox, oy);
    beam(ink, 0, 1, &w, lens, dir, TILT - SPREAD, TILT + SPREAD, REACH, .85, ox, oy);
  }
  template <class Painter>
  void wash(Painter &ink, const World &w, const Mount &m, double amount, double ox, double oy) {
    auto o = m.eye;
    if (amount <= 0 || w.at(int(std::floor(o[0] / 16)), int(std::floor(o[1] / 16))))
      return;
    beam(ink, 2, m.dir < 0 ? 2 : 3, &w, o, m.dir, -.24, 2.38, FLOOD, 2.2, ox, oy, amount);
    ink.end();
    glBlendFunc(GL_ONE, GL_ONE_MINUS_SRC_COLOR);
    auto rect = [&](double x, double y, double width, double height, const char *hex,
                    double alpha) {
      auto c = startup::rgb(hex);
      ink.rect(
          x + ox, y + oy, width, height,
          {float(c.r / 255. * alpha), float(c.g / 255. * alpha), float(c.b / 255. * alpha), 1});
    };
    for (double x = std::ceil((o[0] - FLOOD) / 2) * 2; x <= o[0] + FLOOD - 2; x += 2) {
      double top = w.surfaceAt(x + 1), dx = x + 1 - o[0], dy = top - .3 - o[1],
             k = floodInk(m.dir * dx, dy), d = std::hypot(dx, dy);
      if (k < .018 || d < 1 || d + 2 >= FLOOD ||
          wallRange(&w, o[0], o[1], dx / d, dy / d, d) < d - .01)
        continue;
      rect(x, top, 2, 1, "#ffe3a6", .74 * amount * k);
      rect(x, top + 1, 2, 1, "#e9be82", .35 * amount * k);
    }
    rect(o[0] + (m.dir > 0 ? 0 : -2), o[1], 3, 2, "#fff2cc", amount);
    rect(o[0] + (m.dir > 0 ? 1 : -2), o[1], 2, 1, "#fffee6", amount);
    ink.end();
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    ink.mode = -1;
  }
};
} // namespace vy::lighting

//274: contratos CPU de los ítems 1–4.
//Ítem 1: drawSpace de journey_background contra el drawSpace real de
//render.js 1.8.4 ejecutado en node con ctx simulado (fondo, filas del arco
//y limbo con mezcla DESERT pura y DESERT/TUNDRA; la paleta JS es la de
//SKY_STOPS vía cieloDe, la del port skyColors por índice BIO_*).
//Ítem 2: drillBeam contra drawRayo (tool.js 1.8.4) en node: capas,
//versión apagada y disco de contacto. Ítem 3: tool::quarry contra
//quarryMark (land_strata.js) en node (hash FNV sobre la imagen 16×16).
//Ítem 4: relief::Session (build/ojo/visible) sobre un mundo sintético.
//Stub GL mínimo: solo para incluir cave_relief_session.hpp sin GPU; los
//templates GL de Renderer (attach/draw/destroy) no se instancian aquí.
typedef unsigned int GLuint;
constexpr unsigned int VAULT_GL_TEXTURE_2D = 0x0DE1, VAULT_GL_TEXTURE_MIN_FILTER = 0x2800,
                       VAULT_GL_TEXTURE_MAG_FILTER = 0x2801, VAULT_GL_NEAREST = 0x2600,
                       VAULT_GL_TEXTURE_WRAP_S = 0x2802, VAULT_GL_TEXTURE_WRAP_T = 0x2803,
                       VAULT_GL_CLAMP_TO_EDGE = 0x812F, VAULT_GL_RGBA = 0x1908,
                       VAULT_GL_UNSIGNED_BYTE = 0x1401, VAULT_GL_NO_ERROR = 0;
#define GL_TEXTURE_2D VAULT_GL_TEXTURE_2D
#define GL_TEXTURE_MIN_FILTER VAULT_GL_TEXTURE_MIN_FILTER
#define GL_TEXTURE_MAG_FILTER VAULT_GL_TEXTURE_MAG_FILTER
#define GL_NEAREST VAULT_GL_NEAREST
#define GL_TEXTURE_WRAP_S VAULT_GL_TEXTURE_WRAP_S
#define GL_TEXTURE_WRAP_T VAULT_GL_TEXTURE_WRAP_T
#define GL_CLAMP_TO_EDGE VAULT_GL_CLAMP_TO_EDGE
#define GL_RGBA VAULT_GL_RGBA
#define GL_UNSIGNED_BYTE VAULT_GL_UNSIGNED_BYTE
#define GL_NO_ERROR VAULT_GL_NO_ERROR
void glGenTextures(int, GLuint *);
void glTexParameteri(unsigned int, unsigned int, int);
void glTexImage2D(unsigned int, int, int, int, int, int, unsigned int, unsigned int,
                  const void *);
unsigned int glGetError();
void glDeleteTextures(int, const GLuint *);

#include "journey_background.hpp"
#include "journey_sky.hpp"
#include "drill_beam.hpp"
#include "tool_art.hpp"
#include "cave_relief_session.hpp"
#include <cmath>
#include <cstdio>
#include <cstdlib>
using namespace vy;
using namespace vy::expedition;

static int checks = 0;
#define CHECK(cond, msg)                                                                  \
  do {                                                                                    \
    ++checks;                                                                             \
    if (!(cond)) {                                                                        \
      std::printf("FAIL %s (line %d)\n", msg, __LINE__);                                  \
      return 1;                                                                           \
    }                                                                                     \
  } while (0)

struct Rec {
  double x, y, w, h;
  uint32_t c;
};
struct Sink {
  std::vector<Rec> *v;
  void operator()(double x, double y, double w, double h, uint32_t c) const {
    v->push_back({x, y, w, h, c});
  }
};
static uint32_t argb(int r, int g, int b, int a) {
  return uint32_t(r) << 24 | uint32_t(g) << 16 | uint32_t(b) << 8 | uint32_t(a);
}
static bool near3(const Rec &r, double x, double y, double w) {
  return jr(r.x) == jr(x) && jr(r.y) == jr(y) && jr(r.w) == jr(w);
}
static bool hasRect(const std::vector<Rec> &v, double x, double y, double w, double h,
                    uint32_t c) {
  for (const auto &r : v)
    if (near3(r, x, y, w) && jr(r.h) == jr(h) && r.c == c)
      return true;
  return false;
}
static World makeWorld(int cols, int rows, uint32_t seed) {
  World w;
  w.seed = seed;
  w.cols = cols;
  w.rows = rows;
  w.surface.assign(size_t(cols), 500.f);
  w.tiles.assign(size_t(cols) * size_t(rows), 0);
  w.original = w.tiles;
  return w;
}

struct ArcCase {
  double altitude, y1, x1, w1;
  uint32_t c1;
  double y2, x2, w2;
  uint32_t c2;
  double y3, x3, w3;
  uint32_t c3;
  double ly1, lx1, lw1;
  uint32_t lc1;
  double ly2, lx2, lw2;
  uint32_t lc2;
};
static void arcChecks(const std::vector<Rec> &v, const ArcCase &a, const char *tag) {
  char buf[96];
  auto fail = [&](const char *what) {
    std::printf("FAIL %s %s\n", tag, what);
  };
  struct Want {
    double y, x, w;
    uint32_t c;
    const char *what;
  };
  const uint32_t LIMBO_A = uint32_t(jr(.45 * 255));
  const Want wants[] = {{a.y1, a.x1, a.w1, a.c1, "arcFirst"},
                        {a.y2, a.x2, a.w2, a.c2, "arcMid"},
                        {a.y3, a.x3, a.w3, a.c3, "arcLast"}};
  for (const auto &t : wants) {
    ++checks;
    if (!hasRect(v, t.x, t.y, t.w, 1, t.c)) {
      fail(t.what);
      std::exit(1);
    }
  }
  const Want limbos[] = {{a.ly1, a.lx1, a.lw1, a.lc1, "limbo0"}, {a.ly2, a.lx2, a.lw2, a.lc2, "limbo1"}};
  for (const auto &t : limbos) {
    ++checks;
    bool ok = false;
    for (const auto &r : v)
      if (near3(r, t.x, t.y, t.w) && jr(r.h) == 1 && (r.c & 255) == LIMBO_A &&
          (r.c & 0xffffff00u) == (t.c & 0xffffff00u))
        ok = true;
    if (!ok) {
      fail(t.what);
      std::exit(1);
    }
  }
  (void)buf;
}

int main() {
  // ---------- Ítem 1: drawSpace (arco, limbo, fondo) ----------
  {
    World w = makeWorld(128, 32, 4242);
    std::vector<generation::Biome> desert(size_t(w.cols), generation::Desert);
    auto run = [&](double altitude, const std::vector<generation::Biome> &biomes,
                   JourneySky *sky) {
      JourneyBackground bg;
      std::vector<Rec> v;
      Sink sink{&v};
      bg.draw(w, biomes, 7.5, 1234.5, 0, 0, 1, 1, sink, sky, altitude, 1);
      return v;
    };
    auto v1150 = run(1150, desert, nullptr);
    CHECK(hasRect(v1150, 0, 0, 674, 445, argb(5, 6, 15, 255)), "fondo #05060f");
    arcChecks(v1150,
              {1150, 259, 295, 84, argb(0x86, 0x7b, 0x63, 255), 352, 0, 674,
               argb(0x58, 0x52, 0x46, 255), 444, 0, 674, argb(0x48, 0x43, 0x3b, 255), 259, 295,
               85, argb(0xf4, 0xe1, 0xb3, 0), 260, 277, 120, argb(0xf2, 0xdd, 0xa9, 0)},
              "1150");
    auto v1600 = run(1600, desert, nullptr);
    arcChecks(v1600,
              {1600, 290, 302, 70, argb(0x82, 0x77, 0x61, 255), 367, 33, 608,
               argb(0x66, 0x5e, 0x4f, 255), 444, 0, 674, argb(0x48, 0x43, 0x3b, 255), 290, 302,
               71, argb(0xf4, 0xe1, 0xb3, 0), 291, 287, 100, argb(0xf2, 0xdd, 0xa9, 0)},
              "1600");
    auto v2050 = run(2050, desert, nullptr);
    arcChecks(v2050,
              {2050, 321, 310, 54, argb(0x77, 0x6e, 0x5b, 255), 383, 134, 406,
               argb(0x68, 0x60, 0x4f, 255), 444, 65, 544, argb(0x48, 0x43, 0x3b, 255), 321, 310,
               54, argb(0xf4, 0xe1, 0xb3, 0), 322, 299, 76, argb(0xf2, 0xdd, 0xa9, 0)},
              "2050");
    // Estrellas de drawSpace tras el fondo: near (offset 0, α .9) y far
    // (offsetY shipX*.01, α .5) sobre el Field del propio fondo.
    atmosphere::Field field;
    field.generate(w.seed, 480, 270);
    const int starCount = renderQuality(1, nullptr).stars;
    size_t fi = size_t(-1);
    for (size_t i = 0; i < v1150.size(); ++i)
      if (v1150[i].c == argb(5, 6, 15, 255) && jr(v1150[i].h) == 445)
        fi = i;
    CHECK(fi != size_t(-1) && fi + 1 < v1150.size(), "índice del fondo drawSpace");
    const int nn = std::min(int(field.nearStars.size()), jr(double(starCount) * 1.));
    const int nf = std::min(int(field.farStars.size()), jr(double(starCount) * .6));
    CHECK(int(v1150.size()) > int(fi) + 1 + nn + nf, "estrellas drawSpace presentes");
    for (int i = 0; i < nn; ++i) {
      const auto &s = field.nearStars[size_t(i)];
      const Rec &r = v1150[fi + 1 + size_t(i)];
      CHECK(jr(r.x) == s.x && jr(r.y) == jr(wrap(double(s.y), 445.)) && jr(r.w) == s.size &&
                r.c == argb(s.color.r, s.color.g, s.color.b, jr(.9 * 255)),
            "estrella near drawSpace");
    }
    for (int i = 0; i < nf; ++i) {
      const auto &s = field.farStars[size_t(i)];
      const Rec &r = v1150[fi + 1 + nn + size_t(i)];
      int y = jr(wrap(s.y - 1234.5 * .01, 445.));
      CHECK(jr(r.x) == s.x && jr(r.y) == y && jr(r.w) == s.size &&
                r.c == argb(s.color.r, s.color.g, s.color.b, jr(.5 * 255)),
            "estrella far drawSpace");
    }
    // Mezcla DESERT/TUNDRA (frontera en la columna 80): t exacto del port.
    std::vector<generation::Biome> mixed(size_t(w.cols));
    for (int c = 0; c < w.cols; ++c)
      mixed[size_t(c)] = c < 80 ? generation::Desert : generation::Tundra;
    auto m = JourneyBiomeContext::sample(w, mixed, 1234.5);
    CHECK(m.a == 5 && m.b == 6 && m.t == 0.20751953125, "mezcla del caso mix");
    auto vmix = run(1150, mixed, nullptr);
    arcChecks(vmix,
              {1150, 259, 295, 84, argb(0x80, 0x7a, 0x6b, 255), 352, 0, 674,
               argb(0x54, 0x51, 0x4c, 255), 444, 0, 674, argb(0x45, 0x43, 0x3f, 255), 259, 295,
               85, argb(0xec, 0xe0, 0xbf, 0), 260, 277, 120, argb(0xe9, 0xdb, 0xb7, 0)},
              "mix");
    // space=0: sin vista orbital (el fondo #05060f no aparece).
    {
      JourneyBackground bg;
      std::vector<Rec> v;
      Sink sink{&v};
      bg.draw(w, desert, 7.5, 1234.5, 0, 0, 0, 1, sink, nullptr, 2050, 1);
      CHECK(!hasRect(v, 0, 0, 674, 445, argb(5, 6, 15, 255)), "sin drawSpace con space=0");
    }
    // Celestial con fortaleza y luna (sistema semilla 1: P0, fortress, 1 luna).
    {
      JourneySky sky;
      sky.resolve(1, "P0");
      CHECK(sky.fortress, "P0 es fortaleza");
      CHECK(sky.moons.size() == 1, "P0 tiene una luna");
      auto vsky = run(2050, desert, &sky);
      CHECK(vsky.size() > v2050.size(), "el celestial dibuja cuerpos/fortaleza");
      bool hull = false, win = false;
      for (const auto &r : vsky) {
        if ((r.c & 0xffffff00u) == (argb(64, 87, 98, 0) & 0xffffff00u) &&
            (r.c & 255) == uint32_t(jr(.92 * 255)))
          hull = true;
        if ((r.c & 0xffffff00u) == (argb(255, 200, 120, 0) & 0xffffff00u) &&
            (r.c & 255) == uint32_t(jr(.7 * 255)))
          win = true;
      }
      CHECK(hull, "fortaleza: casco #405762 α.92");
      CHECK(win, "fortaleza: ventanas #ffc878 α.7");
      // Pose orbital lunar: espejo de drawMoon (constantes .025/25/1.25/.42).
      // Se barre el tiempo hasta que la luna entre en el margen ±60 (fuera de
      // ahí drawMoon también la descarta: recorte paritario).
      const auto &moon = sky.moons[0];
      double tt = -1;
      std::optional<std::array<double, 3>> p;
      for (double cand : {0., 7.5, 20., 40., 80., 160., 320., 640.}) {
        p = JourneySky::moonOrbitPose(moon, cand, sky.solar ? sky.solar->r : 0, 360, 320);
        if (p) {
          tt = cand;
          break;
        }
      }
      CHECK(p.has_value(), "pose orbital dentro de la vista");
      double sp = moon.speed != 0 && std::isfinite(moon.speed) ? moon.speed : 1.;
      double ang = moon.ang + tt * sp * .025;
      double orbit = clamp((moon.dist - double(sky.solar->r)) / 25, .55, 1.);
      double ex = 337 + std::cos(ang) * 360 * 1.25 * orbit;
      double ey = 320 + 360 * .55 + std::sin(ang) * 360 * 1.25 * orbit * .42;
      CHECK(std::fabs((*p)[0] - ex) < 1e-9 && std::fabs((*p)[1] - ey) < 1e-9 &&
                std::fabs((*p)[2] - clamp(4 + moon.r * .55, 5., 7.)) < 1e-12,
            "pose orbital espejo de drawMoon");
    }
  }

  // ---------- Ítem 2: haz con disco de contacto ----------
  {
    struct BRec {
      int x, y, w, h;
      float r, g, b, a;
    };
    auto beam = [&](bool fuerte, double prog, bool fisura) {
      std::vector<BRec> v;
      drillBeam(100.3, 80.7, 180.9, 140.2, 1.23, fuerte, prog, fisura,
                [&](double x, double y, int w, int h, BeamColor c) {
                  v.push_back({jr(x), jr(y), w, h, c.r, c.g, c.b, c.a});
                });
      return v;
    };
    auto colEq = [](const BRec &r, float R, float G, float B, float A) {
      return std::fabs(r.r - R) < 1e-6 && std::fabs(r.g - G) < 1e-6 &&
             std::fabs(r.b - B) < 1e-6 && std::fabs(r.a - A) < 1e-6;
    };
    auto fis = beam(true, .5, true);
    CHECK(fis.size() == 603, "fisura: 3 capas sin disco");
    CHECK(fis[0].x == 98 && fis[0].y == 78 && fis[0].w == 5 && fis[0].h == 5 &&
              colEq(fis[0], 19 / 255.f, 232 / 255.f, 232 / 255.f, .35f),
          "halo fuerte inicial");
    CHECK(fis[201].x == 99 && fis[201].y == 79 && fis[201].w == 3 &&
              colEq(fis[201], 126 / 255.f, 231 / 255.f, 239 / 255.f, .75f),
          "luz fuerte inicial");
    CHECK(fis[402].x == 100 && fis[402].y == 80 && fis[402].w == 1 &&
              colEq(fis[402], 1, 1, 1, 1),
          "núcleo fuerte inicial");
    CHECK(fis[502].x == 141 && fis[502].y == 110 && fis[502].w == 1, "núcleo fuerte medio");
    auto fue = beam(true, .5, false);
    CHECK(fue.size() == 610, "fuerte: capas + disco");
    const int discoF[][4] = {{178, 137, 6, 1}, {178, 138, 6, 1}, {177, 139, 8, 1},
                             {177, 140, 8, 1}, {177, 141, 8, 1}, {178, 142, 6, 1},
                             {178, 143, 6, 1}};
    for (int i = 0; i < 7; ++i) {
      const auto &r = fue[size_t(603 + i)];
      CHECK(r.x == discoF[i][0] && r.y == discoF[i][1] && r.w == discoF[i][2] &&
                r.h == discoF[i][3] && colEq(r, 1, 1, 1, .9f),
            "disco fuerte");
    }
    auto apa = beam(false, .25, false);
    CHECK(apa.size() == 608, "apagado: capas + disco");
    CHECK(colEq(apa[0], 58 / 255.f, 65 / 255.f, 89 / 255.f, .35f), "halo apagado");
    CHECK(colEq(apa[201], 92 / 255.f, 100 / 255.f, 128 / 255.f, .75f), "luz apagada");
    CHECK(colEq(apa[402], 138 / 255.f, 147 / 255.f, 168 / 255.f, 1), "núcleo apagado");
    CHECK(apa[502].x == 140 && apa[502].y == 110, "núcleo apagado sin temblor");
    const int discoA[][4] = {{179, 138, 4, 1}, {178, 139, 6, 1}, {178, 140, 6, 1},
                             {178, 141, 6, 1}, {179, 142, 4, 1}};
    for (int i = 0; i < 5; ++i) {
      const auto &r = apa[size_t(603 + i)];
      CHECK(r.x == discoA[i][0] && r.y == discoA[i][1] && r.w == discoA[i][2] &&
                r.h == discoA[i][3] &&
                colEq(r, 138 / 255.f, 147 / 255.f, 168 / 255.f, .4f),
            "disco apagado");
    }
  }

  // ---------- Ítem 3: tool::quarry contra quarryMark ----------
  {
    auto fnv = [](const Raster &img) {
      uint64_t h = 14695981039346656037ull; // 0xcbf29ce484222325
      for (int i = 0; i < img.w * img.h; ++i) {
        size_t k = size_t(i) * 4;
        uint8_t px[4] = {img.data[k + 3] ? img.data[k] : uint8_t(0),
                         img.data[k + 3] ? img.data[k + 1] : uint8_t(0),
                         img.data[k + 3] ? img.data[k + 2] : uint8_t(0), img.data[k + 3]};
        for (uint8_t byte : px) {
          h ^= byte;
          h *= 1099511628211ull;
        }
      }
      return h;
    };
    auto count = [](const Raster &img) {
      int n = 0;
      for (int i = 0; i < img.w * img.h; ++i)
        if (img.data[size_t(i) * 4 + 3])
          ++n;
      return n;
    };
    auto px = [](const Raster &img, int x, int y) {
      size_t k = (size_t(y) * size_t(img.w) + size_t(x)) * 4;
      return argb(img.data[k], img.data[k + 1], img.data[k + 2], img.data[k + 3]);
    };
    Raster q0 = tool::quarry(true, 0, 10, 20);
    CHECK(q0.w == 16 && q0.h == 16, "quarry 16x16");
    CHECK(fnv(q0) == 0x5d7e170f2fffdd0dull && count(q0) == 48, "quarry near sin grietas");
    CHECK(px(q0, 0, 0) == argb(0xd9, 0xea, 0xd3, 255) && px(q0, 15, 15) == argb(0xd9, 0xea, 0xd3, 255),
          "quarry near esquinas");
    Raster q5 = tool::quarry(true, .5, 11, 20);
    CHECK(fnv(q5) == 0x39d47af4321e3ac5ull && count(q5) == 61, "quarry near con grietas");
    CHECK(px(q5, 7, 8) == argb(0x35, 0x43, 0x45, 255), "quarry grieta en (7,8)");
    Raster qf = tool::quarry(false, 0, 10, 21);
    CHECK(fnv(qf) == 0x6359aac8d8f658fdull && count(qf) == 48, "quarry lejos");
    CHECK(px(qf, 0, 0) == argb(0x93, 0xa1, 0xac, 255), "quarry lejos tono");
  }

  // ---------- Ítem 4: sesión de relieve ----------
  {
    World w = makeWorld(48, 20, 7);
    auto set = [&](int x, int y, uint8_t t) {
      w.tiles[size_t(y) * size_t(w.cols) + size_t(x)] = t;
      w.original[size_t(y) * size_t(w.cols) + size_t(x)] = t;
    };
    for (int y = 12; y < 20; ++y)
      for (int x = 0; x < w.cols; ++x)
        set(x, y, 1); // suelo sólido (host)
    for (int y = 14; y <= 16; ++y)
      for (int x = 20; x <= 27; ++x)
        set(x, y, 0); // cueva excavada
    std::vector<float> crust(size_t(w.cols), 192.f);
    std::vector<generation::Biome> biomes(size_t(w.cols), generation::Desert);
    relief::Session s;
    s.build(w, crust, biomes, true);
    CHECK(s.enabled() && s.count() > 0, "sesión construida con anclas");
    auto eye = s.eyeFor(392, 280, 40, true, 1, true);
    CHECK(eye.has_value() && eye->x == 392 && std::fabs(eye->y - (280 - 40 * .67)) < 1e-9 &&
              eye->lamp && eye->dir == 1,
          "ojo en cueva");
    CHECK(!s.eyeFor(392, 280, 40, true, 1, false).has_value(), "sin ojo fuera de cueva");
    int emitted = 0;
    int shown = s.field.visible(w, eye, 200, 100, 674, 445,
                                [&](const relief::Part &) { ++emitted; });
    CHECK(shown > 0 && emitted == shown, "visible emite partes en la cueva");
    relief::Session off;
    off.build(w, crust, biomes, false);
    CHECK(!off.enabled() && off.count() == 0 &&
              !off.eyeFor(392, 280, 40, true, 1, true).has_value(),
          "sesión apagada sin ojo");
  }

  std::printf("SPACE274_CPU_PASS checks=%d\n", checks);
  return 0;
}

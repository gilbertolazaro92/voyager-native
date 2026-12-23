//276 · Relieve de cueva en expedición (ítem 4 de la lista del usuario):
//el clásico lo tuvo desde la 274 (relief::Session en main.cpp); la expedición
//(journey) no. Esta ronda lo cablea en journey_host con el MISMO Field y el
//MISMO atlas (celdas CPU por spans), sin tocar el camino clásico.
//Contrato CPU:
//  * Session/Field sobre un mundo sintético con cueva: build(allow) enciende
//    con anclas; eyeFor solo en cueva (y-offset -h*.67 como el clásico);
//    visible() emite partes con slots de atlas en [0,1024) y alpha en (0,1].
//  * build(!allow) ⇒ apagado total (sin ojo, sin partes).
//  * readAtlas: ida y vuelta exacta sobre un .gz sintético; truncado ⇒ error.
//  * Recorte de celda 16×16 por slot (la misma aritmética del host: 32 columnas).
//  * El flag de relieve viaja en meta (State::reliefEnabled): partida nueva
//    ⇒ true; save(false) ⇒ false tras reabrir (capture() no cambia de formato).
//El dibujo GL del host se verifica en CI (sin SDL en el sandbox).
//Stub GL mínimo (patrón space274): solo para incluir cave_relief_session.hpp
//sin GPU; los templates GL de Renderer no se instancian aquí.
typedef unsigned int GLuint;
constexpr unsigned int R276_GL_TEXTURE_2D = 0x0DE1, R276_GL_TEXTURE_MIN_FILTER = 0x2800,
                       R276_GL_TEXTURE_MAG_FILTER = 0x2801, R276_GL_NEAREST = 0x2600,
                       R276_GL_TEXTURE_WRAP_S = 0x2802, R276_GL_TEXTURE_WRAP_T = 0x2803,
                       R276_GL_CLAMP_TO_EDGE = 0x812F, R276_GL_RGBA = 0x1908,
                       R276_GL_UNSIGNED_BYTE = 0x1401, R276_GL_NO_ERROR = 0;
#define GL_TEXTURE_2D R276_GL_TEXTURE_2D
#define GL_TEXTURE_MIN_FILTER R276_GL_TEXTURE_MIN_FILTER
#define GL_TEXTURE_MAG_FILTER R276_GL_TEXTURE_MAG_FILTER
#define GL_NEAREST R276_GL_NEAREST
#define GL_TEXTURE_WRAP_S R276_GL_TEXTURE_WRAP_S
#define GL_TEXTURE_WRAP_T R276_GL_TEXTURE_WRAP_T
#define GL_CLAMP_TO_EDGE R276_GL_CLAMP_TO_EDGE
#define GL_RGBA R276_GL_RGBA
#define GL_UNSIGNED_BYTE R276_GL_UNSIGNED_BYTE
#define GL_NO_ERROR R276_GL_NO_ERROR
void glGenTextures(int, GLuint*);
void glTexParameteri(unsigned int, unsigned int, int);
void glTexImage2D(unsigned int, int, int, int, int, int, unsigned int, unsigned int, const void*);
unsigned int glGetError();
void glDeleteTextures(int, const GLuint*);

#include "../src/surface_state.hpp"
#include "../src/surface_new_game.hpp"
#include "../src/cave_relief_session.hpp"
#include <zlib.h>
#include <cmath>
#include <cstdio>
#include <filesystem>
using namespace vy;
static int checks = 0;
#define CHECK(cond, msg)                                                                  \
  do {                                                                                    \
    ++checks;                                                                             \
    if (!(cond)) {                                                                        \
      std::printf("FAIL %s (line %d)\n", msg, __LINE__);                                  \
      return 1;                                                                           \
    }                                                                                     \
  } while (0)

static World caveWorld276() {
  World w;
  w.seed = 276276;
  w.cols = 48;
  w.rows = 32;
  w.tiles.assign(size_t(w.cols) * w.rows, 0);
  w.original = w.tiles;
  auto set = [&](int x, int y, uint8_t t) {
    w.tiles[size_t(y) * size_t(w.cols) + size_t(x)] = t;
    w.original[size_t(y) * size_t(w.cols) + size_t(x)] = t;
  };
  for (int y = 12; y < 20; ++y)
    for (int x = 0; x < w.cols; ++x) set(x, y, 1); // suelo sólido (host)
  for (int y = 14; y <= 16; ++y)
    for (int x = 20; x <= 27; ++x) set(x, y, 0); // cueva excavada
  return w;
}

int main() {
  auto w = caveWorld276();
  std::vector<float> crust(size_t(w.cols), 192.f);
  std::vector<generation::Biome> biomes(size_t(w.cols), generation::Desert);

  // --- Field/Session: encendido, ojo en cueva, partes válidas ---
  {
    relief::Session s;
    s.build(w, crust, biomes, true);
    CHECK(s.enabled() && s.count() > 0, "276 relief field builds anchors underground");
    auto eye = s.eyeFor(392, 280, 40, true, 1, true);
    CHECK(eye && eye->x == 392 && std::fabs(eye->y - (280 - 40 * .67)) < 1e-9 && eye->lamp && eye->dir == 1,
          "276 eye matches classic (y-h*.67, lamp, facing)");
    CHECK(!s.eyeFor(392, 280, 40, true, 1, false), "276 no eye outside cave");
    int emitted = 0, badSlot = 0, badAlpha = 0;
    int shown = s.field.visible(w, eye, 200, 100, 674, 445, [&](const relief::Part& p) {
      ++emitted;
      int slot = relief::atlasSlot(p.anchor, p.part);
      if (slot < 0 || slot >= 1024) ++badSlot;
      if (!(p.alpha > 0 && p.alpha <= 1)) ++badAlpha;
    });
    CHECK(shown > 0 && emitted == shown, "276 visible emits cave parts for the eye");
    CHECK(badSlot == 0, "276 every atlas slot in [0,1024)");
    CHECK(badAlpha == 0, "276 every part alpha in (0,1]");
  }
  // --- Apagado total sin flag ---
  {
    relief::Session off;
    off.build(w, crust, biomes, false);
    CHECK(!off.enabled() && off.count() == 0, "276 relief off without allow");
    CHECK(!off.eyeFor(392, 280, 40, true, 1, true), "276 no eye when relief off");
    int shown = off.field.visible(w, relief::Eye{392, 253, true, 1}, 200, 100, 674, 445,
                                  [](const relief::Part&) {});
    CHECK(shown == 0, "276 no parts when relief off");
  }
  // --- Atlas: ida y vuelta exacta; truncado se rechaza ---
  {
    namespace fs = std::filesystem;
    auto path = fs::temp_directory_path() / "relief276_atlas_fx.gz";
    std::vector<uint8_t> pixels(size_t(512) * 512 * 4);
    for (size_t i = 0; i < pixels.size(); ++i) pixels[i] = uint8_t((i * 31 + 7) & 255);
    {
      gzFile f = gzopen(path.c_str(), "wb");
      CHECK(f != nullptr, "276 atlas fixture gzopen");
      CHECK(gzwrite(f, pixels.data(), unsigned(pixels.size())) == int(pixels.size()), "276 atlas fixture gzwrite");
      CHECK(gzclose(f) == Z_OK, "276 atlas fixture gzclose");
    }
    auto back = relief::readAtlas(path);
    CHECK(back == pixels, "276 readAtlas returns exact 512x512 RGBA");
    // Recorte de celda por slot (misma aritmética que reliefCell276 del host).
    auto cellByte = [&](int slot, int i, int j, int k) {
      int sx = (slot % 32) * 16, sy = (slot / 32) * 16;
      return back[(size_t(sy + j) * 512 + (sx + i)) * 4 + k];
    };
    CHECK(cellByte(719, 3, 5, 2) == pixels[(size_t(22 * 16 + 5) * 512 + (15 * 16 + 3)) * 4 + 2],
          "276 cell cut slot 719 maps to atlas (15,22)*16+(3,5)");
    CHECK(cellByte(0, 0, 0, 0) == pixels[0], "276 cell cut slot 0 origin");
    {
      gzFile f = gzopen(path.c_str(), "wb");
      gzwrite(f, pixels.data(), 4096); // truncado a propósito
      gzclose(f);
    }
    bool threw = false;
    try { (void)relief::readAtlas(path); } catch (const std::exception&) { threw = true; }
    CHECK(threw, "276 truncated atlas rejected");
    std::error_code ec;
    fs::remove(path, ec);
  }
  // --- El flag viaja en meta y sobrevive al guardado ---
  {
    auto s = surface::State::open(surface::FreshOrigin{98765, {}}.native());
    CHECK(s.reliefEnabled, "276 new world reliefEnabled=true (meta.relief)");
    auto raw = s.save(true, 1);
    auto reopened = surface::State::open(raw);
    CHECK(reopened.reliefEnabled, "276 reliefEnabled survives save(true)/open");
    CHECK(reopened.save(true, 1) == raw, "276 save bytes unchanged by runtime flag");
    auto off = surface::State::open(s.save(false, 1));
    CHECK(!off.reliefEnabled, "276 reliefEnabled=false after save(false)/open");
  }

  std::printf("RELIEF276_CPU_PASS checks=%d\n", checks);
  return 0;
}

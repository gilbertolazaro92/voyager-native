// Ronda-244/252/273: contratos CPU-only del visor NOVEDADES 1.8.x (menú Créditos).
// Sin SDL/GL: ejercita changelog_data.hpp (verbatim saneado + estructura) y el
// rasterizador startup (SecondaryUI::changelog) con la fuente 5x7 del juego.
// Imprime CHANGELOG244_CPU_PASS.
#include "secondary_ui.hpp"
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>

static int fails = 0;
#define CHECK(cond, msg) do { if (!(cond)) { std::fprintf(stderr, "FAIL %s\n", msg); ++fails; } } while (0)

static size_t lit(const std::string &s, const char *needle) {
  size_t n = 0, at = 0;
  while ((at = s.find(needle, at)) != std::string::npos) { ++n; ++at; }
  return n;
}

int main() {
  using namespace vy;
  using Canvas = vy::startup::Canvas;
  // --- estructura y verbatim saneado ---
  for (int esv = 0; esv < 2; ++esv) {
    bool es = esv == 0;
    auto v = changelog::lines(es);
    CHECK(v.size() >= 10, "al menos 10 líneas de contenido");
    auto all = std::string();
    for (auto &l : v) all += l + "\n";
    // 1.8.4 … 1.8.0 presentes, en orden (más nueva primero)
    auto p184 = all.find("1.8.4 · ");
    auto p183 = all.find("1.8.3 · ");
    auto p182 = all.find("1.8.2 · ");
    auto p181 = all.find("1.8.1 · ");
    auto p180 = all.find("1.8.0 · ");
    CHECK(p184 != std::string::npos, "línea de versión 1.8.4 presente");
    CHECK(p183 != std::string::npos, "línea de versión 1.8.3 presente");
    CHECK(p182 != std::string::npos, "línea de versión 1.8.2 presente");
    CHECK(p181 != std::string::npos, "línea de versión 1.8.1 presente");
    CHECK(p180 != std::string::npos, "línea de versión 1.8.0 presente");
    CHECK(p184 < p183 && p183 < p182 && p182 < p181 && p181 < p180, "orden 1.8.4 > 1.8.3 > 1.8.2 > 1.8.1 > 1.8.0");
    // nombres verbatim (ya saneados; nombres ES no llevan '&')
    CHECK(all.find(es ? "Optimización de texto, biomas y consultas de flora" : "Text, Biome and Flora Query Optimization") != std::string::npos, "nombre 1.8.4 verbatim");
    CHECK(all.find(es ? "Robustez MIDI, pruebas web y documentación" : "MIDI Robustness, Web Tests and Documentation") != std::string::npos, "nombre 1.8.3 verbatim");
    CHECK(all.find(es ? "Correcciones de botín" : "Harvest, Save and Intro Fixes") != std::string::npos, "nombre 1.8.2 verbatim");
    CHECK(all.find(es ? "Audio de jugabilidad" : "Gameplay Audio") != std::string::npos, "nombre 1.8.1 verbatim");
    CHECK(all.find(es ? "Audio y música offline" : "Offline Audio") != std::string::npos, "nombre 1.8.0 verbatim");
    // el port NO añade contenido suelto fuera del PORT: y 1.8.x
    CHECK(changelog::lineCount(es) == v.size(), "lineCount == lines().size()");
    // mapa de saneo aplicado en todo el texto
    CHECK(all.find("↔") == std::string::npos, "sin U+2194 ↔ (saneado a <->)");
    CHECK(all.find("−") == std::string::npos, "sin U+2212 − (saneado a -)");
    CHECK(all.find("&") == std::string::npos, "sin '&' (saneado a 'and' en nombres EN)");
    CHECK(all.find("Port parcial") == std::string::npos, "port no se autodenomina 'parcial' inline");
    CHECK(lit(all, "PORT:") == 1, "nota PORT: exactamente una vez al final");
    // fechas del fuente
    CHECK(lit(all, "16 Dec 2026") == 4, "date del fuente 16 Dec 2026 en cuatro entradas (1.8.4/1.8.2/1.8.1/1.8.0)");
    CHECK(lit(all, "21 Dec 2026") == 1, "date del fuente 21 Dec 2026 en la entrada 1.8.3");
  }
  // entries() es estable
  CHECK(std::string(changelog::entries(true)[0].version) == "1.8.4", "entries(es)[0] es 1.8.4");
  CHECK(std::string(changelog::entries(true)[4].version) == "1.8.0", "entries(es)[4] es 1.8.0");
  CHECK(std::string(changelog::entries(false)[1].version) == "1.8.3", "entries(en)[1] es 1.8.3");

  // --- rasterizador startup (Canvas CPU) ---
  auto &startup_ns = startup::SecondaryUI::changelog; // alias para claridad
  Canvas a = startup_ns(true, 0);
  Canvas b = startup_ns(true, 0);
  Canvas c = startup_ns(false, 0);
  CHECK(a.r.w == 480 && a.r.h == 270, "canvas 480x270");
  CHECK(a.r.data.size() == size_t(480) * 270 * 4, "raster 4 canales");
  CHECK(a.r.data == b.r.data, "render doble byte-idéntico (determinista)");
  CHECK(a.r.data != c.r.data, "es != en (contenido localizado)");
  auto nz = [](const Canvas &cv) {
    size_t n = 0;
    for (size_t i = 0; i < cv.r.data.size(); i += 4)
      if (cv.r.data[i] || cv.r.data[i + 1] || cv.r.data[i + 2]) ++n;
    return n;
  };
  CHECK(nz(a) > 400, "el visor pinta contenido real (no en blanco)");
  Canvas z = startup_ns(true, 9999);  // clamp interno: no OOB, no crash
  Canvas m = startup_ns(true, 3);
  CHECK(m.r.data != a.r.data, "scroll desplaza el contenido visible");
  CHECK(z.r.data.size() == a.r.data.size(), "scroll extremo no rompe ni lanza");

  if (fails) {
    std::fprintf(stderr, "CHANGELOG244_CPU_FAIL %d\n", fails);
    return 1;
  }
  std::printf("CHANGELOG244_CPU_PASS entries=5 lines_es=%zu lines_en=%zu\n",
              changelog::lines(true).size(), changelog::lines(false).size());
  return 0;
}

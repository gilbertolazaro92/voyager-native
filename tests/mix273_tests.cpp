// Ronda-273: equivalencia del biomeBlend 1.8.4 portado a Strata::mixAt y a
// JourneyBiomeContext::calculate. La web (commit 97433c2f) sustituyó el
// stable_sort por selección de dos máximos en una pasada O(n). Este contrato
// fija que ambas implementaciones nativas (array acotado, sin heap, sin
// ordenación) producen BIT-A-BIT el mismo (a, b, t) que los algoritmos
// previos (peso desc, stable sort / insertion sort), en miles de casos
// sintéticos y en empates exactos (los pesos son múltiplos de 1/R*16,
// fracciones binarias exactas: los empates aparecen con frecuencia).
// Imprime MIX273_CPU_PASS.
#include "../src/strata.hpp"
#include "../src/journey_background_cache.hpp"
#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <random>
#include <vector>
using namespace vy;
using namespace vy::expedition;

static int fails = 0;
static size_t checks = 0;
#define CHECK(cond, msg) do { ++checks; if (!(cond)) { std::fprintf(stderr, "FAIL %s\n", msg); ++fails; } } while (0)

// Implementación previa a la ronda-273 (verbatim del código conocido):
// vector de pesos + stable_sort por peso desc; desempate por primera inserción.
static BiomeMix referenceMixAt(const World &w, const std::vector<uint8_t> &biomes, double px,
                               int radius) {
  double width = w.width(), x = wrap(px, width), R = radius * 16.;
  std::vector<std::pair<int, double>> weights;
  for (int i = int(std::floor((x - R) / 16)); i <= int(std::floor((x + R) / 16)); i++) {
    int c = wrapi(i, w.cols);
    double d = std::abs((c + .5) * 16 - x);
    if (d > width / 2)
      d = width - d;
    if (d >= R)
      continue;
    int b = biomes[c];
    auto it = std::find_if(weights.begin(), weights.end(), [&](auto v) { return v.first == b; });
    if (it == weights.end())
      weights.push_back({b, 1 - d / R});
    else
      it->second += 1 - d / R;
  }
  std::stable_sort(weights.begin(), weights.end(),
                   [](auto a, auto b) { return a.second > b.second; });
  int a = weights.empty() ? biomes[0] : weights[0].first,
      b = weights.size() > 1 ? weights[1].first : a;
  double t = weights.size() > 1
                 ? clamp(weights[1].second / (weights[0].second + weights[1].second), 0., .5)
                 : 0;
  return {a, b, t};
}

static World synthWorld(int cols) {
  World w;
  w.seed = 4242;
  w.cols = cols;
  w.rows = 8;
  w.tiles.assign(size_t(cols) * w.rows, 1);
  w.original = w.tiles;
  w.surface.assign(cols, 60.f);
  return w;
}

static Strata withBiomes(const World &w, const std::vector<uint8_t> &b) {
  Strata s;
  s.p = &w;
  s.biomes = b;
  return s;
}

// Entorno equivalente para JourneyBiomeContext (enum generation::Biome).
static std::vector<generation::Biome> toGenBiomes(const std::vector<uint8_t> &b) {
  std::vector<generation::Biome> out;
  out.reserve(b.size());
  for (uint8_t v : b) out.push_back(generation::Biome(int(v)));
  return out;
}

// Algoritmo previo a la ronda-273 para el contexto de fondo (verbatim del
// código conocido): vector de pesos + insertion sort por peso desc; desempate
// por primera inserción. Misma fórmula y la misma tabla ids[] del código.
static BiomeMix referenceCalculate(const World &w, const std::vector<generation::Biome> &biomes,
                                   double px) {
  constexpr uint8_t ids[] = {BIO_TEMPLATE, BIO_DESERT,  BIO_TUNDRA, BIO_VOLCANIC, BIO_CRYSTAL,
                             BIO_BARREN,   BIO_PRAIRIE, BIO_HOT_WASTE, BIO_ICE_WASTE, BIO_REGOLITH};
  double width = w.width(), x = wrap(px, width), R = 8 * 16.;
  std::vector<std::pair<int, double>> weights;
  for (int i = int(std::floor((x - R) / 16)); i <= int(std::floor((x + R) / 16)); i++) {
    int c = wrapi(i, w.cols);
    double d = std::abs((c + .5) * 16 - x);
    if (d > width / 2) d = width - d;
    if (d >= R) continue;
    int b = ids[int(biomes[c])];
    auto it = std::find_if(weights.begin(), weights.end(), [&](auto v) { return v.first == b; });
    if (it == weights.end()) weights.push_back({b, 1 - d / R});
    else it->second += 1 - d / R;
  }
  for (size_t i = 1; i < weights.size(); i++) {
    auto v = weights[i];
    size_t j = i;
    while (j && weights[j - 1].second < v.second) { weights[j] = weights[j - 1]; --j; }
    weights[j] = v;
  }
  int a = !weights.empty() ? weights[0].first : ids[int(biomes[0])],
      b = weights.size() > 1 ? weights[1].first : a;
  double t = weights.size() > 1
                 ? clamp(weights[1].second / (weights[0].second + weights[1].second), 0., .5)
                 : 0;
  return {a, b, t};
}

static void expectBitEqualCalculate(const World &w, const std::vector<generation::Biome> &b,
                                    double px, const char *tag) {
  BiomeMix got = JourneyBiomeContext::sample(w, b, px), want = referenceCalculate(w, b, px);
  ++checks;
  if (got.a != want.a || got.b != want.b || std::memcmp(&got.t, &want.t, sizeof(double)) != 0) {
    std::fprintf(stderr, "FAIL %s: sample(%.3f) -> {%d,%d,%.17g} != ref {%d,%d,%.17g}\n", tag, px,
                 got.a, got.b, got.t, want.a, want.b, want.t);
    ++fails;
  }
}

static void expectBitEqual(const World &w, const std::vector<uint8_t> &b, double px, int radius,
                           const char *tag) {
  Strata s = withBiomes(w, b);
  BiomeMix got = s.mixAt(px, radius), want = referenceMixAt(w, b, px, radius);
  ++checks;
  if (got.a != want.a || got.b != want.b || std::memcmp(&got.t, &want.t, sizeof(double)) != 0) {
    std::fprintf(stderr, "FAIL %s: mixAt(%.3f,%d) -> {%d,%d,%.17g} != ref {%d,%d,%.17g}\n", tag, px,
                 radius, got.a, got.b, got.t, want.a, want.b, want.t);
    ++fails;
  }
}

int main() {
  // --- casos dirigidos ---
  {
    World w = synthWorld(64);          // 1024 px de ancho; x=104 centra la columna 6
    std::vector<uint8_t> b(64, BIO_PRAIRIE);
    Strata s = withBiomes(w, b);
    BiomeMix only = s.mixAt(104., 2);
    CHECK(only.a == BIO_PRAIRIE && only.b == BIO_PRAIRIE && only.t == 0., "bioma único: a==b, t==0");
  }
  {
    World w = synthWorld(64);
    // r=2 (R=32): sólo columnas 5,6,7 (d=16,0,16); c4/c8 con d==R quedan excluidas
    std::vector<uint8_t> b(64, BIO_PRAIRIE);
    b[5] = BIO_DESERT; b[6] = BIO_TUNDRA; b[7] = BIO_DESERT; // 0.5, 1.0, 0.5
    Strata s = withBiomes(w, b);
    BiomeMix m2 = s.mixAt(104., 2);   // DESERT=1.0 vs TUNDRA=1.0: empate exacto
    CHECK(m2.a == BIO_DESERT && m2.b == BIO_TUNDRA && m2.t == 0.5,
          "empate exacto por la cabeza: gana la primera inserción (c5)");
    // r=3 (R=48): entran c4..c8 (c3/c9 con d==48 excluidas)
    std::vector<uint8_t> c2(64, BIO_PRAIRIE);
    c2[4] = BIO_VOLCANIC; // 1/3
    c2[5] = BIO_DESERT;   // 2/3
    c2[6] = BIO_TUNDRA;   // 1.0
    c2[7] = BIO_CRYSTAL;  // 2/3
    c2[8] = BIO_BARREN;   // 1/3
    Strata t2 = withBiomes(w, c2);
    BiomeMix tm = t2.mixAt(104., 3);
    CHECK(tm.a == BIO_TUNDRA, "r=3: la columna central domina");
    CHECK(tm.b == BIO_DESERT, "empate 2/3: la segunda posición gana la primera inserción (c5)");
    CHECK(tm.t > .39 && tm.t < .41, "t = (2/3)/(5/3) = 0.4");
    std::vector<uint8_t> c3 = c2;
    c3[5] = BIO_CRYSTAL; c3[7] = BIO_DESERT; // el empate 2/3 cambia de lado
    Strata t3 = withBiomes(w, c3);
    BiomeMix tm3 = t3.mixAt(104., 3);
    CHECK(tm3.b == BIO_CRYSTAL, "empate 2/3: sigue ganando la columna c5 (primera inserción)");
    // suma por bioma supera a candidaturas sueltas
    std::vector<uint8_t> c4(64, BIO_PRAIRIE);
    for (int k : {3, 4, 5, 7, 8, 9}) c4[k] = BIO_VOLCANIC; // .25+.5+.75+.75+.5+.25 = 3.0
    c4[6] = BIO_TUNDRA;                                     // 1.0
    Strata t4 = withBiomes(w, c4);
    BiomeMix tm4 = t4.mixAt(104., 4);   // R=64: c3..c9 entran (c2/c10 d==64 excluidas)
    CHECK(tm4.a == BIO_VOLCANIC && tm4.b == BIO_TUNDRA && tm4.t > .24 && tm4.t < .26,
          "la suma del mismo bioma gana a la suma distinta");
  }
  {
    // d == R excluye la columna exactamente (no contribuye ni al máximo ni al empate)
    World w = synthWorld(64);
    std::vector<uint8_t> b(64, BIO_PRAIRIE);
    b[4] = BIO_VOLCANIC; b[8] = BIO_VOLCANIC; b[6] = BIO_TUNDRA;
    Strata s = withBiomes(w, b);
    BiomeMix m5 = s.mixAt(104., 2);   // r=2: c4/c8 con d==32==R excluidas
    CHECK(m5.a == BIO_PRAIRIE && m5.b == BIO_TUNDRA && m5.t == 0.5,
          "columnas en d==R no influyen (incluirlas movería la segunda posición a VOLCANIC)");
  }
  {
    // wrap-around en los bordes del anillo, x=0 exacto
    World w = synthWorld(64);
    std::vector<uint8_t> b(64, BIO_TEMPLATE);
    b[0] = BIO_ICE_WASTE; b[63] = BIO_ICE_WASTE; b[1] = BIO_BARREN; b[62] = BIO_BARREN;
    Strata s = withBiomes(w, b);
    BiomeMix edge = s.mixAt(0., 4);    // ICE_WASTE=1.75, BARREN=1.25, TEMPLATE=1.0
    CHECK(edge.a == BIO_ICE_WASTE && edge.b == BIO_BARREN && edge.t > .41 && edge.t < .42,
          "wrap-around con suma correcta (t = 1.25/3 = 0.4167)");
  }
  // --- fuzz de equivalencia bit a bit ---
  {
    std::mt19937_64 rng(20261222);
    const int widths[] = {48, 64, 130, 257};
    const int radii[] = {2, 5, 8};
    size_t fuzz = 0;
    for (int w0 = 0; w0 < 4; ++w0) {
      int cols = widths[w0];
      World w = synthWorld(cols);
      for (int iter = 0; iter < 1200; ++iter) {
        std::vector<uint8_t> b(cols);
        // biomas correlacionados en bandas para simular fronteras reales
        size_t i = 0;
        while (i < b.size()) {
          uint8_t v = uint8_t(rng() % BIOME_COUNT);
          size_t run = 1 + rng() % 24;
          for (size_t k = 0; k < run && i < b.size(); ++k, ++i) b[i] = v;
        }
        double xMax = w.width();
        std::uniform_real_distribution<double> xd(0., xMax);
        for (int rep = 0; rep < 12; ++rep) {
          double px = rep == 0 ? 0. : (rep == 1 ? xMax - 1. : xd(rng));
          for (int r0 = 0; r0 < 3; ++r0) expectBitEqual(w, b, px, radii[r0], "fuzz bandas");
        }
        ++fuzz;
      }
    }
    std::fprintf(stderr, "fuzz cubierto: %zu escenarios x 36 muestras\n", fuzz);
  }
  {
    // fuzz de biomas independientes (más ruido, más empates exactos)
    std::mt19937_64 rng(977331);
    World w = synthWorld(160);
    for (int iter = 0; iter < 1500; ++iter) {
      std::vector<uint8_t> b(160);
      for (auto &v : b) v = uint8_t(rng() % BIOME_COUNT);
      double px = (rng() % 160) * 16. + (rng() % 16);
      for (int radius : {5, 8}) expectBitEqual(w, b, px, radius, "fuzz ruido");
    }
  }
  {
    // --- equivalencia bit a bit para JourneyBiomeContext::calculate ---
    // (JourneyBiomeContext::sample fija el mismo radio 8 que mixAt; aquí no hay
    // parámetro de radio, así que el fuzz cubre anchos, bandas y ruido puro)
    std::mt19937_64 rng(31337);
    const int widths[] = {16, 48, 64, 130, 257};
    size_t fuzz = 0;
    for (int w0 = 0; w0 < 5; ++w0) {
      int cols = widths[w0];
      World w = synthWorld(cols);
      for (int iter = 0; iter < 900; ++iter) {
        std::vector<uint8_t> b(cols);
        // mitad en bandas correlacionadas (fronteras), mitad ruido puro
        if (iter % 2 == 0) {
          size_t i = 0;
          while (i < b.size()) {
            uint8_t v = uint8_t(rng() % BIOME_COUNT);
            size_t run = 1 + rng() % 12;
            for (size_t k = 0; k < run && i < b.size(); ++k, ++i) b[i] = v;
          }
        } else {
          for (auto &v : b) v = uint8_t(rng() % BIOME_COUNT);
        }
        std::vector<generation::Biome> gb = toGenBiomes(b);
        double xMax = w.width();
        std::uniform_real_distribution<double> xd(0., xMax);
        for (int rep = 0; rep < 6; ++rep) {
          double px = rep == 0 ? 0. : (rep == 1 ? xMax + 13. : xd(rng));
          expectBitEqualCalculate(w, gb, px, "journey bandas/ruido");
        }
        ++fuzz;
      }
    }
    std::fprintf(stderr, "journey fuzz cubierto: %zu escenarios x 6 muestras\n", fuzz);
    // radio fijo 8: sólo las columnas 0..13 contribuyen (c14 con d==128 y las
    // envueltas c46/c47 con d==128/112... verificadas por el fuzz). Aquí se fija
    // la agregación por bioma y la segunda posición cuando domina PRAIRIE.
    World w = synthWorld(48);
    std::vector<generation::Biome> b(48, generation::Prairie);
    b[5] = generation::Desert; b[6] = generation::Tundra; b[7] = generation::Desert;
    BiomeMix m2 = JourneyBiomeContext::sample(w, b, 104.);  // DESERT=1.75, TUNDRA=1.0, PRAIRIE=5.125
    CHECK(m2.a == BIO_PRAIRIE && m2.b == BIO_DESERT && m2.t >= .24 && m2.t <= .26,  // t == 0.25 exacto
          "journey: PRAIRIE domina; segunda posición agrega DESERT (1.75/(5.125+1.75)=0.2545)");
    std::vector<generation::Biome> one(48, generation::Prairie);
    BiomeMix single = JourneyBiomeContext::sample(w, one, 104.);
    CHECK(single.a == BIO_PRAIRIE && single.b == BIO_PRAIRIE && single.t == 0.,
          "journey: bioma único: a==b, t==0");
  }
  if (fails) {
    std::fprintf(stderr, "MIX273_CPU_FAIL %d\n", fails);
    return 1;
  }
  std::printf("MIX273_CPU_PASS checks=%zu\n", checks);
  return 0;
}

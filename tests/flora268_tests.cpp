// ronda-268 · Ecología 1.8.2 (scene_game.js / inventory.js / vegetation.js /
// mining.js VERBATIM): floraPlan, applyFloraPlan, derribarSinSuelo, chopTree,
// recogerPlanta — paridad 1×1 contra src/ecology.hpp.
//
// Vectores en tests/flora268_vectors.hpp (hipótesis de entrada y salida JUNTOS,
// volcados del código real 1.8.2, tag v1.8.2):
//   kFlora     — floraPlan: drops ("id:n;…" ordenado por id), índices árbol/planta
//   kApply     — applyFloraPlan: marcas talado tras aplicar la reserva
//   kUndermine — derribarSinSuelo (prepared=null, dropsReserved=false):
//                rechazo atómico (!blocked⇔ok), bolsa post-operación EXACTA, marcas
//   kChop      — chopTree: resultado aceptado (ok⇔changed), bolsa exacta, marca cut;
//                semilla mulberry32 ≡ vy::Rng (misma recurrencia demostrada)
//   kCollect   — recogerPlanta: ok⇔changed, bolsa exacta, marca cut
//
// Notas de alcance (verificables):
//   * JS Math.random() sustituido por mulberry32(seed) — la ÚNICA dependencia
//     del casino es la comparación `r < 0.65` de semillas; ambos lados ven el
//     mismo r (recurrencia idéntica ⇒ doble idéntico, incluida la unidad
//     4294967296 exacta en binario).
//   * blocked flag: el JS NO distingue «bolsa llena» de «no aplica» (devuelve
//     false en ambos). La paridad se demuestra contra !blocked / changed,
//     no contra el matiz.
//   * floraPlan con FloraSpatialIndex: NO vectorizado en esta ronda (los vectores
//     usan nullptr en ambos lados; el índex del JS (treesInColumn) ES el código
//     usado al volcar — el mismo módulo de spatail del juego).
//   * breakFx / soltarFlyer / sonidos (presentación): no forman parte del contrato.
#include "../src/harvest.hpp"
#include "../src/ecology.hpp"
#include "flora268_vectors.hpp"
#include <cstdint>
#include <cstdlib>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <vector>
using namespace vy;
int checks = 0, fails = 0;
void check(bool b, const std::string &message) {
  checks++;
  if (!b) {
    fails++;
    if (fails <= 25)
      std::cerr << "FALLO: " << message << std::endl;
  }
}
namespace {
std::vector<std::string> split(const std::string &s, char d) {
  std::vector<std::string> out;
  size_t pos = 0;
  while (true) {
    size_t next = s.find(d, pos);
    if (next == std::string::npos) { out.push_back(s.substr(pos)); break; }
    out.push_back(s.substr(pos, next - pos));
    pos = next + 1;
  }
  return out;
}
bool isDigits(const std::string &s) {
  if (s.empty()) return false;
  for (char c : s) if (c < '0' || c > '9') return false;
  return true;
}
Inventory fromSpec(const std::string &spec) {
  Inventory inv(16);
  if (spec.empty()) return inv;
  auto toks = split(spec, ',');
  std::vector<ItemStack> slots;
  for (const auto &tok : toks) {
    if (tok == ".") { slots.push_back({}); continue; }
    auto p = split(tok, ':');
    ItemStack s;
    s.id = std::stoi(p[0]);
    s.n = std::stoi(p[1]);
    if (p.size() >= 3 && p[2] == "f") s.favorite = true;
    slots.push_back(s);
  }
  inv.slots = std::move(slots);
  return inv;
}
std::string encodeBag(const Inventory &inv) {
  std::string out;
  for (size_t i = 0; i < inv.slots.size(); i++) {
    if (i) out += ',';
    const auto &s = inv.slots[i];
    if (!s) { out += '.'; continue; }
    out += std::to_string(s.id) + ':' + std::to_string(s.n);
    if (s.favorite) out += ":f";
  }
  return out;
}
generation::Tree treeFromSpec(const std::string &tok) {
  auto p = split(tok, ':');
  generation::Tree t;
  t.x = std::stoi(p[0]);
  t.y = std::stoi(p[1]);
  t.kind = p[2];
  t.blocks = std::stoi(p[3]);
  t.cut = p.size() >= 5 ? std::stoi(p[4]) : 0;
  t.height = 48;
  t.width = 24;
  t.planted = 0;
  return t;
}
generation::Plant plantFromSpec(const std::string &tok) {
  auto p = split(tok, ':');
  generation::Plant pl;
  pl.x = std::stoi(p[0]);
  pl.y = std::stoi(p[1]);
  pl.kind = p[2];
  pl.drop = p.size() >= 4 ? p[3] : "";
  pl.cut = p.size() >= 5 ? std::stoi(p[4]) : 0;
  return pl;
}
std::vector<generation::Tree> parseTrees(const std::string &spec) {
  std::vector<generation::Tree> out;
  if (spec.empty()) return out;
  for (const auto &tok : split(spec, ';')) out.push_back(treeFromSpec(tok));
  return out;
}
std::vector<generation::Plant> parsePlants(const std::string &spec) {
  std::vector<generation::Plant> out;
  if (spec.empty()) return out;
  for (const auto &tok : split(spec, ';')) out.push_back(plantFromSpec(tok));
  return out;
}
World flatWorld(int cols) {
  World w;
  w.cols = cols;
  w.rows = 16;
  w.tiles.assign(size_t(cols) * w.rows, 3);
  w.original = w.tiles;
  w.surface.resize(size_t(cols));
  for (int x = 0; x < cols; ++x) w.refresh(x);
  return w;
}
std::string dropsString(const std::vector<Drop> &drops) {
  std::map<int, int> agg;
  for (const auto &d : drops) agg[d.id] += d.n;
  std::string out;
  bool first = true;
  for (auto &kv : agg) {
    if (!first) out += ';';
    first = false;
    out += std::to_string(kv.first) + ':' + std::to_string(kv.second);
  }
  return out;
}
std::string cutIndexList(const std::vector<generation::Tree> &v) {
  std::string out;
  bool first = true;
  for (size_t i = 0; i < v.size(); ++i) {
    if (v[i].cut) { if (!first) out += ','; first = false; out += std::to_string(i); }
  }
  return out;
}
std::string cutIndexList(const std::vector<generation::Plant> &v) {
  std::string out;
  bool first = true;
  for (size_t i = 0; i < v.size(); ++i) {
    if (v[i].cut) { if (!first) out += ','; first = false; out += std::to_string(i); }
  }
  return out;
}
std::string indexList(const std::vector<size_t> &v) {
  std::string out;
  bool first = true;
  for (size_t i : v) { if (!first) out += ','; first = false; out += std::to_string(i); }
  return out;
}
} // namespace

int main() {
  for (int i = 0; i < oracle268::kFloraCount; i++) {
    const auto &v = oracle268::kFlora[i];
    World w = flatWorld(v.widthTiles);
    auto trees = parseTrees(v.trees);
    auto plants = parsePlants(v.plants);
    auto plan = ecology::floraPlan(w, trees, plants, v.tx, v.ty);
    check(indexList(plan.trees) == v.planTrees, "flora plan trees #" + std::to_string(i));
    check(indexList(plan.plants) == v.planPlants, "flora plan plants #" + std::to_string(i));
    check(dropsString(plan.drops) == v.drops, "flora drops #" + std::to_string(i));
  }
  for (int i = 0; i < oracle268::kApplyCount; i++) {
    const auto &v = oracle268::kApply[i];
    World w = flatWorld(v.widthTiles);
    auto trees = parseTrees(v.trees);
    auto plants = parsePlants(v.plants);
    auto plan = ecology::floraPlan(w, trees, plants, v.tx, v.ty);
    ecology::applyFloraPlan(plan, trees, plants);
    check(cutIndexList(trees) == v.cutTrees, "apply marcas árbol #" + std::to_string(i));
    check(cutIndexList(plants) == v.cutPlants, "apply marcas planta #" + std::to_string(i));
  }
  for (int i = 0; i < oracle268::kUndermineCount; i++) {
    const auto &v = oracle268::kUndermine[i];
    World w = flatWorld(v.widthTiles);
    auto trees = parseTrees(v.trees);
    auto plants = parsePlants(v.plants);
    auto bag = fromSpec(v.bag);
    auto out = ecology::undermine(w, trees, plants, bag, v.tx, v.ty);
    check(!out.blocked == (v.applied == 1), "undermine aceptación #" + std::to_string(i));
    check(encodeBag(bag) == v.bagPost, "undermine bolsa #" + std::to_string(i));
    check(cutIndexList(trees) == v.cutTrees, "undermine marca árbol #" + std::to_string(i));
    check(cutIndexList(plants) == v.cutPlants, "undermine marca planta #" + std::to_string(i));
  }
  for (int i = 0; i < oracle268::kChopCount; i++) {
    const auto &v = oracle268::kChop[i];
    generation::Tree t;
    t.kind = v.kind;
    t.blocks = v.blocks;
    t.height = 48;
    t.width = 24;
    t.x = 8;
    t.y = 96;
    t.cut = v.cutBefore;
    auto bag = fromSpec(v.bag);
    Rng rng(v.seed);
    auto out = ecology::chop(t, bag, v.grounded != 0, rng);
    check(out.changed == (v.applied == 1), "chop aceptación #" + std::to_string(i));
    check(encodeBag(bag) == v.bagPost, "chop bolsa #" + std::to_string(i));
    check(t.cut == v.cut, "chop marca #" + std::to_string(i));
  }
  for (int i = 0; i < oracle268::kCollectCount; i++) {
    const auto &v = oracle268::kCollect[i];
    generation::Plant p;
    p.x = 8;
    p.y = 32;
    p.kind = "hierba";
    p.drop = v.drop;
    p.cut = v.cutBefore;
    auto bag = fromSpec(v.bag);
    auto out = ecology::collect(p, bag);
    check(out.changed == (v.applied == 1), "collect aceptación #" + std::to_string(i));
    check(encodeBag(bag) == v.bagPost, "collect bolsa #" + std::to_string(i));
    check(p.cut == v.cut, "collect marca #" + std::to_string(i));
  }
  const int vectors = oracle268::kFloraCount + oracle268::kApplyCount + oracle268::kUndermineCount +
                      oracle268::kChopCount + oracle268::kCollectCount;
  if (fails) {
    std::cerr << "FLORA268_CPU_FAIL vectors=" << vectors << " checks=" << checks << " fails=" << fails << std::endl;
    return 1;
  }
  std::cout << "FLORA268_CPU_PASS vectors=" << vectors << " checks=" << checks << std::endl;
  return 0;
}

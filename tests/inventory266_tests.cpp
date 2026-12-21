// ronda-266 · Inventario 1.8.2 (inventory.js): paridad 1×1 con el oráculo
// 1.8.2 (ejecutado VERBATIM desde el código real con node v22) contra
// src/inventory.hpp / src/inventory_data.hpp.
//
// Vectores en tests/inventory266_vectors.hpp (11 tablas, 2145 vectores):
//   kAdds       — add(id, qty, protect): qty aceptada + bolsa resultante exacta
//   kRooms      — room(id, protect): sitio disponible (sin mutar)
//   kMetas      — total()/usados()/estaLleno()
//   kFavs       — favorite(i): toggle + bolsa resultante
//   kRemoveAts  — removeAt(i, id, n): resultado + bolsa resultante
//   kMoves      — move(from, to, qty): unidades movidas + bolsa resultante
//   kTransfers  — transferAt(i, to, qty): dos contenedores (8/16/32), res + ambas bolsas
//   kRemoves    — remove(id, n): resultado + bolsa resultante
//   kCanAlls    — canAddAll(drops, protect): la reserva compartida de huecos (núcleo 1.8.2)
//   kAddAlls    — addAll(drops, protect): entrega entera o nada + bolsa resultante
//   kOrgs       — organize(english): orden por categoría y nombre localizado
//
// La comparación de bolsas es EXACTA: orden de huecos, id, unidades y bandera
// favorite hueco a hueco. Ids desconocidos (19/25/99/-1) ejercen la compuerta
// del catálogo; cantidades fraccionarias/negativas/no seguras ejercen safeInteger.
//
// Desviación DOCUMENTADA del oráculo: canAddAll/addAll rechazan en el port
// lotes de más de 65 drops SIN simularlos (guarda de src/inventory.hpp contra
// DoS); el 1.8.2 no tiene ese límite pero sólo puede colocar ≤1024 unidades.
// Los vectores usan ≤6 drops; la rama no es alcanzable aquí (y menos útil).
#include "../src/inventory.hpp"
#include "inventory266_vectors.hpp"
#include <cstdlib>
#include <iostream>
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
std::vector<std::string> split(const std::string &s, char delim) {
  std::vector<std::string> out;
  size_t pos = 0;
  while (true) {
    size_t next = s.find(delim, pos);
    if (next == std::string::npos) {
      out.push_back(s.substr(pos));
      break;
    }
    out.push_back(s.substr(pos, next - pos));
    pos = next + 1;
  }
  return out;
}
std::vector<ItemStack> parseBag(const std::string &spec) {
  std::vector<ItemStack> out;
  for (const auto &tok : split(spec, ',')) {
    if (tok == ".") {
      out.push_back({});
      continue;
    }
    auto parts = split(tok, ':');
    ItemStack s;
    s.id = std::stoi(parts[0]);
    s.n = std::stoi(parts[1]);
    if (parts.size() >= 3 && parts[2] == "f")
      s.favorite = true;
    out.push_back(s);
  }
  return out;
}
Inventory fromSpec(const std::string &spec) {
  auto slots = parseBag(spec);
  Inventory inv(int(slots.size()));
  inv.slots = std::move(slots);
  return inv;
}
std::string encode(const Inventory &inv) {
  std::string out;
  for (size_t i = 0; i < inv.slots.size(); i++) {
    if (i)
      out += ',';
    const auto &s = inv.slots[i];
    if (!s) {
      out += '.';
      continue;
    }
    out += std::to_string(s.id) + ':' + std::to_string(s.n);
    if (s.favorite)
      out += ":f";
  }
  return out;
}
std::vector<Drop> parseDrops(const std::string &spec) {
  std::vector<Drop> out;
  if (spec.empty())
    return out;
  for (const auto &tok : split(spec, ';')) {
    auto parts = split(tok, ':');
    Drop d;
    d.id = std::stoi(parts[0]);
    d.n = std::stoi(parts[1]);
    out.push_back(d);
  }
  return out;
}
bool hasInvalidDrop(const std::string &spec) { // token con n > INT_MAX (solo defensa; el emisor no los genera)
  for (const auto &tok : split(spec, ';')) {
    auto parts = split(tok, ':');
    try {
      long long n = std::stoll(parts[1]);
      if (n < 0 || n > 2147483647LL)
        return true;
    } catch (...) {
      return true;
    }
  }
  return false;
}
} // namespace

int main() {
  for (int i = 0; i < oracle266::kAddsCount; i++) {
    const auto &v = oracle266::kAdds[i];
    auto inv = fromSpec(v.start);
    check(inv.add(v.id, v.qty, v.protect) == v.accepted, "add aceptó #" + std::to_string(i));
    check(encode(inv) == v.post, "add bolsa #" + std::to_string(i));
  }
  for (int i = 0; i < oracle266::kRoomsCount; i++) {
    const auto &v = oracle266::kRooms[i];
    auto inv = fromSpec(v.start);
    check(inv.room(v.id, v.protect) == v.room, "room #" + std::to_string(i));
  }
  for (int i = 0; i < oracle266::kMetasCount; i++) {
    const auto &v = oracle266::kMetas[i];
    auto inv = fromSpec(v.start);
    check(inv.total() == v.total, "meta total #" + std::to_string(i));
    check(inv.used() == v.used, "meta usados #" + std::to_string(i));
    check(inv.full() == v.full, "meta full #" + std::to_string(i));
  }
  for (int i = 0; i < oracle266::kFavsCount; i++) {
    const auto &v = oracle266::kFavs[i];
    auto inv = fromSpec(v.start);
    check(inv.favorite(v.i) == v.res, "favorite #" + std::to_string(i));
    check(encode(inv) == v.post, "favorite bolsa #" + std::to_string(i));
  }
  for (int i = 0; i < oracle266::kRemoveAtsCount; i++) {
    const auto &v = oracle266::kRemoveAts[i];
    auto inv = fromSpec(v.start);
    check(inv.removeAt(v.i, v.id, v.n) == v.res, "removeAt #" + std::to_string(i));
    check(encode(inv) == v.post, "removeAt bolsa #" + std::to_string(i));
  }
  for (int i = 0; i < oracle266::kMovesCount; i++) {
    const auto &v = oracle266::kMoves[i];
    auto inv = fromSpec(v.start);
    check(inv.move(v.from, v.to, v.qty) == v.res, "move #" + std::to_string(i));
    check(encode(inv) == v.post, "move bolsa #" + std::to_string(i));
  }
  for (int i = 0; i < oracle266::kTransfersCount; i++) {
    const auto &v = oracle266::kTransfers[i];
    auto inv = fromSpec(v.startA);
    auto to = fromSpec(v.startB);
    check(int(to.slots.size()) == v.sizeB, "transfer sizeB #" + std::to_string(i));
    check(inv.transferAt(v.from, to, v.qty) == v.res, "transfer #" + std::to_string(i));
    check(encode(inv) == v.postA, "transfer origen #" + std::to_string(i));
    check(encode(to) == v.postB, "transfer destino #" + std::to_string(i));
  }
  for (int i = 0; i < oracle266::kRemovesCount; i++) {
    const auto &v = oracle266::kRemoves[i];
    auto inv = fromSpec(v.start);
    check(inv.remove(v.id, v.n) == v.res, "remove #" + std::to_string(i));
    check(encode(inv) == v.post, "remove bolsa #" + std::to_string(i));
  }
  for (int i = 0; i < oracle266::kCanAllsCount; i++) {
    const auto &v = oracle266::kCanAlls[i];
    auto inv = fromSpec(v.start);
    if (hasInvalidDrop(v.drops)) { // inalcanzable con el emisor actual
      check(!v.res, "canAddAll drops no representables #" + std::to_string(i));
      continue;
    }
    check(inv.canAddAll(parseDrops(v.drops), v.protect) == v.res, "canAddAll #" + std::to_string(i));
  }
  for (int i = 0; i < oracle266::kAddAllsCount; i++) {
    const auto &v = oracle266::kAddAlls[i];
    auto inv = fromSpec(v.start);
    if (hasInvalidDrop(v.drops)) { // inalcanzable con el emisor actual
      check(!v.res && encode(inv) == v.start, "addAll drops no representables #" + std::to_string(i));
      continue;
    }
    check(inv.addAll(parseDrops(v.drops), v.protect) == v.res, "addAll #" + std::to_string(i));
    check(encode(inv) == v.post, "addAll bolsa #" + std::to_string(i));
  }
  for (int i = 0; i < oracle266::kOrgsCount; i++) {
    const auto &v = oracle266::kOrgs[i];
    auto inv = fromSpec(v.start);
    inv.organize(v.english);
    check(encode(inv) == v.post, "organize #" + std::to_string(i));
  }
  const int vectors = oracle266::kAddsCount + oracle266::kRoomsCount + oracle266::kMetasCount +
                      oracle266::kFavsCount + oracle266::kRemoveAtsCount + oracle266::kMovesCount +
                      oracle266::kTransfersCount + oracle266::kRemovesCount + oracle266::kCanAllsCount +
                      oracle266::kAddAllsCount + oracle266::kOrgsCount;
  if (fails) {
    std::cerr << "INVENTORY266_CPU_FAIL vectors=" << vectors << " checks=" << checks << " fails=" << fails << std::endl;
    return 1;
  }
  std::cout << "INVENTORY266_CPU_PASS vectors=" << vectors << " checks=" << checks << std::endl;
  return 0;
}

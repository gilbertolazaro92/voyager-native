// ronda-261 · «Continuar» (selección de guardado con desempate ORDER2): paridad 1×1
// contra el oráculo 1.8.2. Los 1500 vectores de kVecs salen del código real del
// juego (reference/base182 … saves.js resumeRecord()/nextOrder() ejecutado con
// node v22); este test reproduce la misma matriz de decisiones sobre
// SaveRepository::newest()/nextOrder() del port nativo.
// Elegibilidad: el port no lleva campo de edición en el formato .vyn — lo único
// que puede rechazar es la versión de formato (parse falla ⇒ valid=false). En la
// tabla, un registro «future»/«invalid» de edición se traduce a valid=false
// (mismo efecto: nunca gana la selección). Ver rounds/000261-continuar-order2.json.
#include "../src/save_repository.hpp"
#include "save_order261_vectors.hpp"
#include <iostream>
using namespace vy;
int checks = 0, fails = 0;
void check(bool b, const std::string &message) {
  checks++;
  if (!b) {
    fails++;
    std::cerr << "FALLO: " << message << std::endl;
  }
}
int main() {
  for (int vi = 0; vi < oracle261::kCount; vi++) {
    const oracle261::Vec &v = oracle261::kVecs[vi];
    SaveRepository repo;  // sin disco: newest()/nextOrder() sólo leen slots[]/imports[]
    auto slot = [&](int i, const oracle261::VecRec &r) {
      auto &s = repo.slots[i];
      if (r.mode == 0) { s = {}; return; }
      s.present = true;
      s.valid = (r.mode == 1 || r.mode == 2);  // same|old ⇒ resumible; si no, el port no lo selecciona
      s.timestamp = r.ts;
      s.saveOrder = r.order;
      s.seed = 12345;
    };
    for (int i = 0; i < 3; i++) slot(i, v.locals[i]);
    slot(3, v.auto_);
    for (int j = 0; j < 3; j++) slot(4 + j, v.imports[j]);
    for (int j = 0; j < 3; j++) {
      repo.imports[j] = {};
      if (v.imports[j].mode != 0) repo.imports[j] = {"vector", v.imports[j].ts, v.played[j]};
    }
    int got = repo.newest();
    check(got == v.expected, "vector " + std::to_string(vi) + ": newest()=" + std::to_string(got) +
                                 " esperado=" + std::to_string(v.expected));
    if (v.nextOrder >= 0)
      check(repo.nextOrder() == v.nextOrder, "vector " + std::to_string(vi) +
                                                 ": nextOrder()=" + std::to_string(repo.nextOrder()) +
                                                 " esperado=" + std::to_string(v.nextOrder));
  }
  std::cout << "SAVE_ORDER261_CPU_PASS vectors=" << oracle261::kCount << " checks=" << checks
            << (fails ? " FALLOS=" + std::to_string(fails) : "") << std::endl;
  return fails ? 1 : 0;
}

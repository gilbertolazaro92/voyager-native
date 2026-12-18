#pragma once
// 1.8.1 src/game/grotto_field.js — serialización del registro de gruta.
// El wrapper v43 del save (espejo de SELENE42/v42) viaja alrededor de un
// Native interno completo (≤42). NUNCA regenera: validate-on-parse + reinstalar
// el labio STONE built (installRim) antes de las roturas. Módulo CPU-puro.
#include "grotto_field.hpp"
namespace vy::grotto201 {
using namespace vy::grotto;
inline bool eligible(const Record &g) {
  return g.v == 1 && g.beds.size() <= 4 && g.lips.size() <= 1 && g.forms.size() <= 48;
}
// Coordenadas en bloques; `p` es el planeta NATURAL regenerado (base sin editar).
inline bool deep(const generation::Planet &p, int x, int y) {
  const World &w = p.world;
  if (x < 0 || x >= w.cols || y < 0 || y >= w.rows)
    return false;
  int ground = int(std::floor(w.surface[size_t(x)] / TILE_));
  return y >= std::max(0, ground) + 4 && y < w.rows - 2;
}
inline void shape(const Record &g, const generation::Planet &p) {
  const World &w = p.world;
  auto err = [](const char *what) -> void { throw std::runtime_error(what); };
  if (g.v != 1)
    err("Invalid grotto revision");
  if (g.seed != uint32_t(w.seed) || g.w != w.cols || g.h != w.rows)
    err("Grotto planet fixture mismatch");
  if (!eligible(g))
    err("Invalid grotto shape");
  if (g.t < 0 || g.t > 1439)
    err("Invalid grotto clock");
  for (const Bed &q : g.beds) {
    if (q.x < 0 || q.x >= w.cols || q.y < 0 || q.y >= w.rows - 3 || !deep(p, q.x, q.y) || q.n < 2 ||
        q.n > 13)
      err("Invalid grotto bed");
  }
  for (const Lip &q : g.lips) {
    if (q.x < 0 || q.x >= w.cols || q.y < 0 || q.y >= w.rows - 3 || !deep(p, q.x, q.y))
      err("Invalid grotto lip");
  }
  for (const Formation &q : g.forms) {
    if (q.x < 0 || q.x >= w.cols || q.a < 0 || q.a >= w.rows - 4 || !deep(p, q.x, q.a) || q.b < q.a + 2 ||
        q.b > w.rows - 2 || q.v < 0 || q.v > 239)
      err("Invalid grotto formation");
    if (q.kind == Roots) {
      if (q.depth < 4 || q.depth > 8)
        err("Invalid grotto roots depth");
    } else if (q.depth != 0)
      err("Unexpected grotto depth");
    if (q.kind == Fold) {
      if (!((q.d == 1 || q.d == -1) && (q.step == 1 || q.step == -1)))
        err("Invalid grotto fold ledger");
    } else if (q.d != 0 || q.step != 0)
      err("Unexpected grotto fold ledger");
  }
  if (!g.lips.empty() && g.lips[0].built) {
    if (g.beds.empty())
      err("Built grotto lip without bed");
    const Bed &u = g.beds[0];
    const Lip &q = g.lips[0];
    int uw = (u.x % w.cols + w.cols) % w.cols;
    int left = (uw - 1 + w.cols) % w.cols, right = (uw + u.n) % w.cols;
    if (q.y != u.y || (q.x != left && q.x != right))
      err("Built grotto lip does not bind the bed rim");
  }
}
inline void validate(const Record &g, const generation::Planet &p) { shape(g, p); }
inline bool same(const Record &a, const Record &b) {
  if (a.v != b.v || a.seed != b.seed || a.w != b.w || a.h != b.h || a.t != b.t)
    return false;
  if (a.beds.size() != b.beds.size() || a.forms.size() != b.forms.size() || a.lips.size() != b.lips.size())
    return false;
  for (size_t i = 0; i < a.beds.size(); i++)
    if (a.beds[i].x != b.beds[i].x || a.beds[i].y != b.beds[i].y || a.beds[i].n != b.beds[i].n)
      return false;
  for (size_t i = 0; i < a.forms.size(); i++) {
    const auto &x = a.forms[i], &y = b.forms[i];
    if (x.kind != y.kind || x.x != y.x || x.a != y.a || x.b != y.b || x.v != y.v || x.depth != y.depth ||
        x.d != y.d || x.step != y.step)
      return false;
  }
  for (size_t i = 0; i < a.lips.size(); i++)
    if (a.lips[i].x != b.lips[i].x || a.lips[i].y != b.lips[i].y || a.lips[i].built != b.lips[i].built)
      return false;
  return true;
}
inline bool same(const std::optional<Record> &a, const std::optional<Record> &b) {
  return bool(a) == bool(b) && (!a || same(*a, *b));
}
inline void write(std::ostream &out, const Record &g, uint32_t seed) {
  if (g.seed != seed)
    throw std::runtime_error("Grotto seed mismatch");
  out << "GROTTO43 1 " << seed << ' ' << g.w << ' ' << g.h << ' ' << g.t << ' ' << g.beds.size() << '\n';
  for (const Bed &q : g.beds)
    out << q.x << ' ' << q.y << ' ' << q.n << '\n';
  out << "FORMS " << g.forms.size() << '\n';
  for (const Formation &q : g.forms)
    out << kNames[int(q.kind)] << ' ' << q.x << ' ' << q.a << ' ' << q.b << ' ' << q.v << ' ' << q.depth
        << ' ' << q.d << ' ' << q.step << '\n';
  out << "LIPS " << g.lips.size() << '\n';
  for (const Lip &q : g.lips)
    out << q.x << ' ' << q.y << ' ' << int(q.built) << '\n';
}
// Lectura estructural: cota natural del registro contra sí mismo. La coherencia
// con el mundo (dims, deep, labio-cubeta) se exige en validate() contra el
// planeta regenerado; el orden de parse exige leer la extensión ANTES que el
// Native interno.
inline Record read(std::istream &in) {
  Record g;
  std::string tag;
  uint64_t saved;
  size_t nb, nf, nl;
  if (!(in >> tag >> g.v >> saved >> g.w >> g.h >> g.t >> nb) || tag != "GROTTO43" || g.v != 1)
    throw std::runtime_error("Invalid grotto header");
  g.seed = uint32_t(saved);
  if (g.w < 16 || g.h < 16 || g.t < 0 || g.t > 1439 || nb > 4)
    throw std::runtime_error("Invalid grotto dimensions");
  for (size_t i = 0; i < nb; i++) {
    Bed q;
    if (!(in >> q.x >> q.y >> q.n) || q.x < 0 || q.y < 0 || q.n < 2 || q.n > 13)
      throw std::runtime_error("Invalid grotto bed row");
    g.beds.push_back(q);
  }
  if (!(in >> tag >> nf) || tag != "FORMS" || nf > 48)
    throw std::runtime_error("Invalid grotto forms header");
  for (size_t i = 0; i < nf; i++) {
    std::string name;
    Formation q;
    if (!(in >> name >> q.x >> q.a >> q.b >> q.v >> q.depth >> q.d >> q.step))
      throw std::runtime_error("Invalid grotto form row");
    bool known = false;
    for (int k = 0; k < 10; k++)
      if (name == kNames[k]) {
        q.kind = kKinds[k];
        known = true;
        break;
      }
    if (!known || q.x < 0 || q.a < 0 || q.b < q.a + 2 || q.v < 0 || q.v > 239)
      throw std::runtime_error("Invalid grotto form row");
    if (q.kind == Roots) {
      if (q.depth < 4 || q.depth > 8)
        throw std::runtime_error("Invalid grotto roots depth");
    } else if (q.depth != 0)
      throw std::runtime_error("Unexpected grotto depth");
    if (q.kind == Fold) {
      if (!((q.d == 1 || q.d == -1) && (q.step == 1 || q.step == -1)))
        throw std::runtime_error("Invalid grotto fold ledger");
    } else if (q.d != 0 || q.step != 0)
      throw std::runtime_error("Unexpected grotto fold ledger");
    g.forms.push_back(q);
  }
  if (!(in >> tag >> nl) || tag != "LIPS" || nl > 1)
    throw std::runtime_error("Invalid grotto lips header");
  for (size_t i = 0; i < nl; i++) {
    Lip q;
    int built;
    if (!(in >> q.x >> q.y >> built) || (built != 0 && built != 1) || q.x < 0 || q.y < 0)
      throw std::runtime_error("Invalid grotto lip row");
    q.built = bool(built);
    g.lips.push_back(q);
  }
  return g;
}
} // namespace vy::grotto201

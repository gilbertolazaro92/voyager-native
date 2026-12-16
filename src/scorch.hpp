#pragma once
#include "eva_art.hpp"
#include "water.hpp"
namespace vy::scorch {
constexpr double SOOT = 2.4, SEAM = 1.15, E = 1e-7;
using Rig = std::array<eva::Plate, 14>;
//222 §5.3: instrumentación optativa (mismos campos que el patrón Stats de 005).
// flames()/roots() no cambian de comportamiento por ella; nullptr = sin contadores.
struct FlamesProbe {
 uint64_t flamesCalls = 0;
 uint64_t rootsCalls = 0;
 uint64_t airEvals = 0;
 uint64_t cellMisses = 0;
};
struct Marks {
  std::array<double, 14> p{};
  bool any() const {
    for (auto v : p)
      if (v > 0)
        return true;
    return false;
  }
  void validate() const {
    for (auto v : p)
      if (!std::isfinite(v) || v < 0 || v > SOOT)
        throw std::runtime_error("Invalid scorch memory");
  }
  bool operator==(const Marks &o) const {
    return p == o.p;
  }
};
inline eva::Pose pose(const Player &p, const Medium &m, double tool) {
  eva::Pose o;
  o.time = p.t;
  o.phase = p.phase;
  o.walk = p.walk;
  o.air = p.air;
  o.fly = p.fly;
  o.thrust = p.power;
  o.crouch = p.crouch;
  o.rise = clamp(-p.vy / (76 * .8 * 1.6), -1., 1.);
  o.direction = p.facing;
  o.tool = tool;
  o.swim = m.deep;
  o.stroke = p.stroke;
  return o;
}
template <class Visit>
void volumes(const water::Flow &f, const Player &a, double x0, double x1, double y0, double y1,
             Visit visit) {
  if (f.cells.empty())
    return;
  int first = std::max(0, int(std::floor(y0 / 16))),
      last = std::min(f.h - 1, int(std::floor((y1 + E) / 16)));
  for (int i = int(std::floor(x0 / 16)); i <= int(std::floor((x1 - E) / 16)); ++i)
    for (int j = first; j <= last; ++j) {
      if (!f.rows[j])
        continue;
      int n = f.at(j * f.w + wrapi(i, f.w));
      if (!n)
        continue;
      double bottom = (j + 1) * 16, top = bottom - n;
      if (top > y1 + E || bottom <= y0)
        continue;
      visit(i * 16., (i + 1) * 16., top, bottom);
    }
  (void)a;
}
inline unsigned wet(const water::Flow &f, const Player &a, const Rig &rig) {
  double half = a.w / 2, head = a.y - a.h, l = -half, r = half, t = -a.h, b = 0, best = INFINITY;
  unsigned mask = 0;
  int closest = -1;
  for (auto q : rig) {
    l = std::min(l, q.x - q.rx);
    r = std::max(r, q.x + q.rx);
    t = std::min(t, q.y - q.ry);
    b = std::max(b, q.y + q.ry);
  }
  auto gap = [](double a, double b, double lo, double hi) {
    return std::max({0., lo - b, a - hi});
  };
  volumes(f, a, a.x + l, a.x + r, a.y + t, a.y + b,
          [&](double x0, double x1, double y0, double y1) {
            bool body = x1 > a.x - half && x0 < a.x + half && y1 > head && y0 <= a.y + E;
            for (int i = 0; i < 14; ++i) {
              auto q = rig[i];
              double x = a.x + q.x, y = a.y + q.y, dx = gap(x - q.rx, x + q.rx, x0, x1),
                     dy = gap(y - q.ry, y + q.ry, y0, y1);
              if (!dx && !dy)
                mask |= 1u << i;
              double d = dx * dx + dy * dy;
              if (body && d < best) {
                best = d;
                closest = i;
              }
            }
          });
  return mask ? mask : closest < 0 ? 0 : 1u << closest;
}
inline void step(Marks &m, const water::Flow &f, const Player &a, double dt, const Rig *rig,
                 bool aboard = false) {
  if (aboard) {
    m = {};
    return;
  }
  unsigned hit = rig ? wet(f, a, *rig) : 0;
  for (int i = 0; i < 14; ++i) {
    double v = hit & (1u << i) ? SOOT : m.p[i] - dt;
    m.p[i] = v > 1e-8 ? v : 0;
  }
}
inline bool air(const World &w, const water::Flow &water, const water::Flow &lava, double x,
                double y) {
  int col = wrapi(int(std::floor(x / 16)), w.cols), row = int(std::floor(y / 16));
  if (w.at(col, row))
    return false;
  if (row < 0)
    return true;
  int k = row * w.cols + col;
  double below = (row + 1) * 16 - y;
  return lava.at(k) < below && water.at(k) < below;
}
inline std::vector<eva::Point> roots(const World &w, const water::Flow &water,
                                     const water::Flow &lava, const Player &a, const Rig &rig,
                                     bool in, bool aboard = false, FlamesProbe *probe = nullptr) {
  if (probe)
    ++probe->rootsCalls;
  if (!in || aboard || lava.cells.empty())
    return {};
  double crown = INFINITY, l = -a.w / 2, r = a.w / 2;
  for (auto q : rig) {
    crown = std::min(crown, q.y - q.ry);
    l = std::min(l, q.x - q.rx);
    r = std::max(r, q.x + q.rx);
  }
  struct Span {
    double lo, hi, y;
  };
  //222 §6.2: buffers locales reutilizados (consulta por fotograma cuando hay
  // contacto térmico). thread_local para no compartir estado entre hilos.
  static thread_local std::vector<Span> raw, sole, spans;
  raw.clear();
  sole.clear();
  spans.clear();
  double head = a.y + crown;
  volumes(lava, a, a.x + l, a.x + r, head, a.y, [&](double x0, double x1, double lip, double) {
    if (lip <= head + E || !air(w, water, lava, (x0 + x1) / 2, lip - .01))
      return;
    for (auto q : rig) {
      if (std::abs(a.y + q.y - lip) > q.ry + .7)
        continue;
      double lo = std::max(x0, a.x + q.x - q.rx), hi = std::min(x1, a.x + q.x + q.rx);
      if (hi > lo)
        raw.push_back({lo, hi, lip});
    }
    double lo = std::max(x0, a.x - a.w / 2), hi = std::min(x1, a.x + a.w / 2);
    if (hi > lo && lip >= a.y - 3)
      sole.push_back({lo, hi, lip});
  });
  auto &parts = raw.empty() ? sole : raw;
  if (parts.empty())
    return {};
  std::stable_sort(parts.begin(), parts.end(),
                   [](auto a, auto b) { return a.lo == b.lo ? a.y < b.y : a.lo < b.lo; });
  for (auto q : parts) {
    if (!spans.empty() && spans.back().y == q.y && spans.back().hi >= q.lo)
      spans.back().hi = std::max(spans.back().hi, q.hi);
    else
      spans.push_back(q);
  }
  double total = 0;
  for (auto q : spans)
    total += q.hi - q.lo;
  std::vector<eva::Point> out;
  for (double fraction : {.12, .82}) {
    double pos = total * fraction;
    bool found = false;
    for (auto q : spans) {
      double width = q.hi - q.lo;
      if (pos <= width) {
        out.push_back({q.lo + pos, q.y});
        found = true;
        break;
      }
      pos -= width;
    }
    if (!found) {
      auto q = spans.back();
      out.push_back({q.hi - E, q.y});
    }
  }
  return out;
}
inline void write(std::ostream &o, const Marks &m) {
  m.validate();
  o << "SCORCH21";
  for (auto v : m.p)
    o << ' ' << v;
  o << '\n';
}
inline Marks read(std::istream &i) {
  std::string tag;
  Marks m;
  if (!(i >> tag) || tag != "SCORCH21")
    throw std::runtime_error("Missing scorch continuation");
  for (auto &v : m.p)
    if (!(i >> v))
      throw std::runtime_error("Invalid scorch value");
  m.validate();
  return m;
}
} // namespace vy::scorch

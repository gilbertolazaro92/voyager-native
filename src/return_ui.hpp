#pragma once
#include "field_book_ui.hpp"
#include "recovery.hpp"
namespace vy::recovery {
template <class R> void caseArt(double x, double y, R rect) {
  x = std::floor(x + .5);
  y = std::floor(y + .5);
  auto r = [&](int a, int b, int w, int h, const char *c) { rect(x + a, y + b, w, h, c); };
  auto cut = [&](int a, int b, int w, int h, const char *c, int n) {
    r(a + n, b, w - 2 * n, h, c);
    r(a, b + n, n, h - 2 * n, c);
    r(a + w - n, b + n, n, h - 2 * n, c);
    for (int k = 1; k < n; ++k) {
      r(a + n - k, b + k, 1, h - 2 * k, c);
      r(a + w - n + k - 1, b + k, 1, h - 2 * k, c);
    }
  };
  r(-10, -1, 21, 2, "#102026");
  r(-8, -2, 4, 2, "#41565d");
  r(4, -2, 4, 2, "#41565d");
  cut(-10, -13, 21, 12, "#102026", 2);
  r(-9, -11, 19, 8, "#41565d");
  r(-7, -16, 15, 2, "#102026");
  r(-8, -14, 17, 3, "#819193");
  r(-7, -13, 15, 2, "#5d7175");
  r(-9, -10, 19, 2, "#22363c");
  r(-4, -7, 9, 4, "#22363c");
  r(-2, -6, 5, 2, "#ae8755");
  r(-1, -6, 3, 1, "#f1e6c8");
  for (int dx : {-7, 6}) {
    r(dx - 1, -13, 3, 10, "#102026");
    r(dx, -13, 2, 5, "#c6bda0");
    r(dx, -8, 2, 2, "#92694a");
    r(dx, -4, 2, 2, "#102026");
    r(dx, -4, 1, 1, "#819193");
  }
  r(-3, -16, 7, 2, "#644c35");
  r(-2, -16, 5, 1, "#ffc56d");
  r(-1, -16, 3, 1, "#f1e6c8");
}
struct UI {
  bool open = false, box = false, fromPack = false;
  uint64_t id = 0;
  int focus = 0, notice = 0;
  std::vector<std::pair<int, startup::Box>> buttons;
  void show(const State &s, bool physical, const std::vector<uint64_t> &near = {}) {
    open = true;
    box = physical;
    focus = notice = 0;
    id = s.selected;
    if (physical) {
      if (std::find(near.begin(), near.end(), id) == near.end())
        id = near.empty() ? 0 : near.back();
    } else if (!s.get(id))
      id = s.rows.empty() ? 0 : s.rows.back().id;
  }
  std::vector<uint64_t> ids(const State &s, const Context &c, const Player &p,
                            bool free = true) const {
    std::vector<uint64_t> a;
    for (auto i = s.rows.rbegin(); i != s.rows.rend(); ++i)
      if (!box || c.reachable(p, *i, free))
        a.push_back(i->id);
    return a;
  }
  void nav(const State &s, const Context &c, const Player &p, int axis) {
    auto a = ids(s, c, p);
    if (a.empty()) {
      open = false;
      return;
    }
    if (std::abs(axis) == 1) {
      auto i = std::find(a.begin(), a.end(), id);
      int n = i == a.end() ? 0 : int(i - a.begin());
      id = a[(n + (axis < 0 ? -1 : 1) + a.size()) % a.size()];
      notice = 0;
    } else if (axis)
      focus = (focus + (axis < 0 ? -1 : 1) + (box ? 2 : 3)) % (box ? 2 : 3);
  }
  startup::Canvas render(const State &s, const Context &c, const Player &p, const Inventory &bag,
                         bool es) {
    startup::Canvas out(480, 270);
    auto r = ids(s, c, p);
    auto q = s.get(id);
    if (!q && !r.empty())
      q = s.get(id = r[0]);
    if (!q) {
      open = false;
      return out;
    }
    using U = startup::BookUI;
    U::plate(out, {52, 39, 376, 192}, "#12232c", "#50656b");
    out.R(54, 41, 372, 18, "#263b42");
    out.R(55, 42, 3, 15, box ? "#ffd08b" : "#a6e2d9");
    startup::uiText(out,
                    box ? (es ? "CAJA DE RECUPERACIÓN" : "RECOVERY CASE")
                        : (es ? "LLAVES DE RETORNO" : "RETURN KEYS"),
                    63, 47, "#f2e7ce");
    startup::uiText(out, "LR / " + std::to_string(q->id), 67, 70, "#ffd08b");
    startup::uiText(
        out, s.selected == q->id ? (es ? "GUIANDO" : "GUIDING") : (es ? "GUARDADA" : "STORED"), 318,
        70, "#a6e2d9");
    int used = 0, total = 0;
    for (auto a : q->load)
      if (a) {
        ++used;
        total += a.n;
      }
    startup::uiText(
        out, std::to_string(used) + (es ? " PILAS / " : " STACKS / ") + std::to_string(total), 67,
        85, "#b4c4bf");
    startup::uiText(out,
                    (es ? "CAÍDA / PROFUNDIDAD " : "FALL / DEPTH ") + std::to_string(int(q->depth)),
                    67, 99, "#b4c4bf");
    startup::uiText(out,
                    q->anchor
                        ? (es ? "APOYO SEGURO LOCALIZADO" : "SAFE SUPPORT LOCATED")
                        : (es ? "BUSCANDO APOYO; CARGA A SALVO" : "SEEKING SUPPORT; LOAD KEPT"),
                    67, 113, "#a6e2d9");
    int x = 69;
    for (auto a : q->load) {
      if (a) {
        out.image(startup::PackUI::icon(a.id), x, 130);
        startup::uiText(out, std::to_string(a.n), x, 145, a.favorite ? "#ffd08b" : "#f2e7ce");
      }
      x += 21;
    }
    int missing = box ? plan(bag, *q).missing : 0;
    if (missing || notice > 0)
      startup::uiText(out,
                      (es ? "FALTAN HUECOS: " : "MISSING SLOTS: ") +
                          std::to_string(std::max(missing, notice)),
                      67, 162, "#ffd08b");
    else
      startup::uiText(
          out, es ? "IZQ/DER: FICHA   ARR/ABAJO: ACCIÓN" : "LEFT/RIGHT: CASE   UP/DOWN: ACTION", 67,
          162, "#b4c4bf");
    buttons.clear();
    for (int i = 0; i < (box ? 2 : 3); ++i) {
      startup::Box b{66 + i * (box ? 176 : 116), 183, box ? 164 : 108, 22};
      U::plate(out, b, i == focus ? "#314d4d" : "#12232c", i == focus ? "#a4e1c9" : "#576a6b");
      startup::uiText(out,
                      box ? (i ? (es ? "VOLVER" : "BACK") : (es ? "RECOGER" : "COLLECT"))
                          : (i == 0   ? (es ? "GUIAR" : "GUIDE")
                             : i == 1 ? (es ? "APAGAR" : "OFF")
                                      : (es ? "VOLVER" : "BACK")),
                      b.x + 8, b.y + 7, "#f2e7ce");
      buttons.push_back({i, b});
    }
    startup::uiText(out, "<  " + std::to_string(r.size()) + (es ? " LLAVES  >" : " KEYS  >"), 67,
                    216, "#9cb9b6");
    buttons.push_back({-1, {318, 211, 40, 16}});
    buttons.push_back({-2, {368, 211, 40, 16}});
    return out;
  }
};
} // namespace vy::recovery

#pragma once
#include "cargo.hpp"
#include "inventory.hpp"
#include "pack_pointer.hpp"
#include "slots_ui.hpp"
#include "startup_console.hpp"
namespace vy::startup {
// Partial inv_ui.js/pack_ops.js: EVA and seated ground cargo operations; equipment pending.
// No multiplayer controls are included. PC mouse release/drag036, keyboard and pad035; touch
// excluded.
struct PackUI {
  pack::Pointer pointer;
  bool open = false, actions = false, ship = false;
  int page = 0;
  int selected = 0, pending = -1, pendingId = -1, mode = 0, exact = 1, action = 0;
  std::string note;
  std::string cue; // Transient result of an explicit user action, never inferred by drawing.
  struct Control {
    int id;
    Box box;
    bool enabled;
  };
  std::vector<Control> controls;
  pack::Layout pointerLayout(const std::string &geometry) const {
    pack::Layout out;
    out.stamp = geometry + ":" + std::to_string(int(open)) + ":" + std::to_string(int(ship)) + ":" +
                std::to_string(page);
    if (open)
      for (const auto &c : controls) {
        auto b = c.box;
        out.targets.push_back({c.id >= 100 && c.id < 116 ? c.id + page * 16 : c.id, double(b.x),
                               double(b.y), double(b.w), double(b.h)});
      }
    return out;
  }
  // Returns true for an inventory event; non-slot commands remain App-owned (plant/audio/etc.).
  bool pointerSlots(Inventory &eva, Inventory &hold, const cargo::Link &link, const pack::Event &e,
                    bool es) {
    if (!pack::slot(e.key))
      return false;
    cue.clear();
    auto &inv = ship ? hold : eva;
    int dest = e.key - 100;
    if (!inv.index(dest) || dest / 16 != page)
      return true;
    if (e.from) {
      if (ship && !link.withdraw) {
        explain("cabin", es);
        cue = "deny";
        return true;
      }
      int src = *e.from - 100;
      pending = pendingId = -1;
      actions = false;
      if (!inv.index(src) || src / 16 != page || !inv.slots[src])
        return true;
      int previousSelection = selected;
      selected = src;
      pending = src;
      pendingId = inv.slots[src].id;
      int before = inv.total();
      choose(inv, dest, true);
      // A failed drag does not create a new click-to-place transaction in the original.
      if (cue != "stack") {
        pending = pendingId = -1;
        selected = previousSelection;
      }
      if (inv.total() != before)
        throw std::runtime_error("Pack move violated conservation");
    } else if (ship && !link.withdraw && pending >= 0) {
      explain("cabin", es);
      cue = "deny";
    } else
      choose(inv, dest, false); // Pointer click selects; Enter/Move explicitly picks up.
    return true;
  }
  void close() {
    pointer.reset();
    controls.clear();
    ship = false;
    page = 0;
    open = false;
    actions = false;
    selected = 0;
    pending = pendingId = -1;
    mode = 0;
    exact = 1;
    action = 0;
    note.clear();
  }
  void show() {
    close();
    open = true;
  }
  int amount(const Inventory &inv) const {
    int index = pending >= 0 ? pending : selected;
    if (!inv.index(index))
      return 0;
    auto &s = inv.slots[index];
    return !s          ? 0
           : mode == 1 ? (s.n + 1) / 2
           : mode == 2 ? 1
           : mode == 3 ? std::min(s.n, exact)
                       : s.n;
  }
  void navigate(int dx, int dy) {
    if (actions)
      action = (action + dx + 2 * dy + (ship ? 5 : 6)) % (ship ? 5 : 6);
    else
      selected = page * 16 + (((selected % 16) / 4 + dy + 4) % 4) * 4 + (selected % 4 + dx + 4) % 4;
    note.clear();
  }
  void adjust(const Inventory &inv, int delta) {
    int n = amount(inv);
    int index = pending >= 0 ? pending : selected;
    if (!inv.index(index) || !inv.slots[index])
      return;
    auto &s = inv.slots[index];
    note.clear();
    exact = std::max(1, std::min(s ? s.n : 1, n + delta));
    mode = 3;
  }
  bool back() {
    if (pending >= 0) {
      pending = pendingId = -1;
      actions = false;
      note.clear();
      return true;
    }
    if (actions) {
      actions = false;
      return true;
    }
    close();
    return false;
  }
  void choose(Inventory &inv, int i, bool activate) {
    if (i < 0 || i >= int(inv.slots.size()))
      return;
    note.clear();
    actions = false;
    if (pending >= 0) {
      if (i == pending) {
        pending = pendingId = -1;
        selected = i;
        return;
      }
      if (!inv.index(pending)) {
        pending = pendingId = -1;
        return;
      }
      auto &s = inv.slots[pending];
      if (!s || s.id != pendingId) {
        pending = pendingId = -1;
        return;
      }
      int n = inv.move(pending, i, amount(inv));
      if (n) {
        cue = "stack";
        pending = pendingId = -1;
        selected = i;
      } else {
        cue = "deny";
        note = "DESTINO NO VÁLIDO / INVALID DESTINATION";
      }
    } else {
      selected = i;
      if (activate && inv.slots[i]) {
        pending = i;
        pendingId = inv.slots[i].id;
      }
    }
  }
  void command(Inventory &inv, int id, bool es) {
    if (id == 0) {
      cue = "packClose";
      close();
      return;
    }
    if (id >= 100 && id < 116) {
      choose(inv, id - 100, true);
      return;
    }
    if (id >= 200 && id <= 202) {
      mode = id - 200;
      note.clear();
      return;
    }
    if (id == 203 || id == 204) {
      adjust(inv, id == 203 ? -1 : 1);
      return;
    }
    if (id == 300) {
      actions = false;
      if (pending >= 0) {
        pending = pendingId = -1;
      } else if (inv.slots[selected]) {
        pending = selected;
        pendingId = inv.slots[selected].id;
      }
      return;
    }
    if (pending >= 0)
      return;
    if (id == 302)
      inv.favorite(selected);
    if (id == 303)
      inv.organize(!es);
  }
  void explain(const std::string &why, bool es) {
    if (why == "cabin")
      note =
          es ? "Retira u organiza la bodega en cabina." : "Withdraw or arrange cargo in the cabin.";
    else if (why == "ramp")
      note =
          es ? "Espera a que termine la entrada o salida." : "Wait for boarding or exit to finish.";
    else if (why == "placing")
      note = es ? "Coloca o cancela primero la pila." : "Place or cancel the pending stack first.";
    else if (why == "empty")
      note = es ? "Selecciona una pila." : "Select a stack.";
    else if (why == "favorite")
      note = es ? "Desmarca el favorito antes de transferirlo."
                : "Unmark favorite before transferring.";
    else if (why == "full")
      note = es ? "Sin espacio libre para ese material." : "No free space for this material.";
    else if (why == "noMatch")
      note = es ? "Sin coincidencias sin marcar." : "No unmarked matching stacks.";
    else if (why == "far")
      note =
          es ? "Enlace: máximo 10 bloques desde la rampa." : "Link: within 10 tiles of ramp foot.";
    else
      note = es ? "Acción no disponible." : "Action unavailable.";
  }
  std::string actionReason(const Inventory &eva, const Inventory &hold, const cargo::Link &l,
                           int id, bool canPlant = false) const {
    if (id < 300 || id >= (ship ? 305 : 306))
      return "unavailable";
    if (id == 300 && pending >= 0)
      return "";
    if (pending >= 0)
      return "placing";
    const auto &inv = ship ? hold : eva;
    if (!inv.index(selected))
      return "empty";
    if ((!ship && (id == 304 || id == 305)) || (ship && id == 301))
      return cargo::reason(eva, hold,
                           ship        ? "withdraw"
                           : id == 304 ? "send"
                                       : "match",
                           selected, l);
    if (ship && !l.withdraw)
      return "cabin";
    if (!ship && id == 301)
      return inv.slots[selected] && inv.slots[selected].id == 11 && canPlant ? "" : "unavailable";
    if (ship && id == 304)
      return "unavailable"; // Ship systems remain unimplemented.
    if (id == 303)
      return std::any_of(inv.slots.begin(), inv.slots.end(),
                         [](const auto &s) { return bool(s) && !s.favorite; })
                 ? ""
                 : "unavailable";
    return inv.slots[selected] ? "" : "empty";
  }
  void view(bool hold, int p, const cargo::Link &l, bool es) {
    pointer.reset();
    controls.clear();
    if (hold && (p < 0 || p > 1)) {
      explain("unavailable", es);
      return;
    }
    if (hold && !l.deposit) {
      explain(l.kind == "ramp" ? "ramp" : "far", es);
      return;
    }
    if (ship != hold)
      pending = pendingId = -1;
    actions = false;
    action = 0;
    note.clear();
    selected = (hold ? p * 16 : 0) + selected % 16;
    ship = hold;
    page = hold ? p : 0;
  }
  void access(const cargo::Link &l, bool es) {
    if (ship && !l.deposit) {
      view(false, 0, l, es);
      explain(l.kind == "ramp" ? "ramp" : "far", es);
    }
    if (ship && !l.withdraw) {
      pending = pendingId = -1;
    }
  }
  void commandCargo(Inventory &eva, Inventory &hold, const cargo::Context &ctx, int id, bool es) {
    cue.clear();
    auto l = cargo::link(ctx);
    bool wasShip = ship;
    access(l, es);
    if (wasShip && !ship && id >= 100)
      return;
    auto &inv = ship ? hold : eva;
    if (id == -1 || id == -2) {
      view(id == -2, 0, l, es);
      return;
    }
    if (id == -4 || id == -5) {
      int current = ship ? 1 + page : 0;
      int next = (current + (id == -4 ? 2 : 1)) % 3;
      view(next != 0, next == 2 ? 1 : 0, l, es);
      return;
    }
    if (id == -3) {
      if (ship)
        view(true, 1 - page, l, es);
      return;
    }
    if (id >= 100 && id < 116) {
      choose(inv, page * 16 + id - 100, !ship || l.withdraw);
      return;
    }
    if (id >= 300) {
      auto why = actionReason(eva, hold, l, id);
      if (!why.empty()) {
        explain(why, es);
        cue = "deny";
        return;
      }
      std::string op = !ship && id == 304   ? "send"
                       : !ship && id == 305 ? "match"
                       : ship && id == 301  ? "withdraw"
                                            : "";
      if (!op.empty()) {
        auto r = cargo::execute(eva, hold, ctx, op, selected, amount(inv));
        if (!r.why.empty()) {
          explain(r.why, es);
          cue = "deny";
        } else {
          cue = r.n < r.asked ? "partial" : op == "withdraw" ? "receive" : "send";
          note = (op == "withdraw" ? (es ? "A mochila: " : "To pack: ")
                  : op == "send"   ? (es ? "A bodega: " : "To hold: ")
                                   : (es ? "Coincidencias: " : "Matches: ")) +
                 std::to_string(r.n);
          if (r.n < r.asked)
            note += (es ? ". Pendientes: " : ". Remaining: ") +
                    std::to_string(op == "match" ? r.asked - r.n : inv.slots[selected].n);
        }
        return;
      }
    }
    command(inv, id, es);
    if (id == 302) {
      cue = "mark";
      note = inv.slots[selected].favorite ? (es ? "Favorito protegido." : "Favorite protected.")
                                          : (es ? "Protección quitada." : "Protection removed.");
    }
    if (id == 303) {
      cue = "stack";
      note = es ? "Ordenado. Favoritos intactos." : "Sorted. Favorites kept in place.";
    }
  }
  static Raster icon(int id) {
    Raster r(12, 12);
    if (!Inventory::item(id))
      return r;
    for (int y = 0; y < 12; ++y) {
      std::string s = items::patterns[id][y];
      for (size_t x = 0; x < s.size() && x < 12; ++x)
        if (s[x] >= '1' && s[x] <= '4') {
          auto c = rgb(items::palettes[id][s[x] - '1']);
          size_t k = ((y + 1) * 12 + x) * 4;
          if (y + 1 < 12) {
            r.data[k] = c.r;
            r.data[k + 1] = c.g;
            r.data[k + 2] = c.b;
            r.data[k + 3] = 255;
          }
        }
    }
    return r;
  }
  static Raster scaledIcon(int id) {
    auto src = icon(id);
    Raster dst(18, 18);
    for (int y = 0; y < 18; ++y)
      for (int x = 0; x < 18; ++x) {
        int sx = ((2 * x + 1) * 12 - 1) / 36, sy = ((2 * y + 1) * 12 - 1) / 36;
        for (int c = 0; c < 4; ++c)
          dst.data[(y * 18 + x) * 4 + c] = src.data[(sy * 12 + sx) * 4 + c];
      }
    return dst;
  }
  Canvas render(const Inventory &eva, bool es, const Inventory *cargoHold = nullptr,
                cargo::Link link = {}, bool canPlant = false, bool pad = false) {
    static const Inventory emptyHold(32);
    const auto &hold = cargoHold ? *cargoHold : emptyHold;
    const auto &inv = ship ? hold : eva;
    Canvas c(480, 270);
    controls.clear();
    constexpr const char *INK = "#ddebf0", *MINT = "#95dfbb", *GOLD = "#ffd082", *DIM = "#9badbd",
                         *LINE = "#395466", *DARK = "#101e2f";
    auto box = [&](int x, int y, int w, int h, const char *col) { c.R(x, y, w, h, col); };
    auto text = [&](const std::string &s, int x, int y, const char *col = "#ddebf0",
                    int align = 0) { uiText(c, s, x, y, col, align); };
    auto btn = [&](int id, int x, int y, int w, int h, const std::string &label, bool sel = false,
                   bool enabled = true) {
      controls.push_back({id, {x, y, w, h}, enabled});
      box(x, y, w, h, sel ? MINT : enabled ? LINE : "#2a3b49");
      box(x + 1, y + 1, w - 2, h - 2, sel ? "#25443e" : enabled ? "#203447" : "#172533");
      text(StartupConsole::shorten(label,w-6), x + w / 2, y + (h - 7) / 2, enabled ? (sel ? "#d5f9de" : INK) : "#85919c", 1);
    };
    c.alpha = .8;
    c.R(0, 0, 480, 270, "#040913");
    c.alpha = 1;
    constexpr int x = 34, y = 28, W = 412, H = 214, gx = 43, gy = 70, cs = 31, gap = 2, dx = 185,
                  dw = 252;
    box(x, y, W, H, LINE);
    box(x + 1, y + 1, W - 2, H - 2, "#0e1b2a");
    box(x + 1, y + 1, W - 2, 18, "#1b3041");
    box(x + 1, y + 1, 3, 18, MINT);
    text(es ? "MOCHILA" : "INVENTORY", x + 9, y + 6);
    std::string signal = link.kind=="ramp" ? (es?"ESCLUSA":"AIRLOCK") : (es ? "SIN ENLACE" : "OUT OF RANGE");
    if (link.withdraw)
      signal = es ? "EN CABINA" : "IN CABIN";
    else if (link.deposit) {
      std::ostringstream d;
      d << std::ceil((link.distance - 1e-11) * 10) / 10;
      signal = (es ? "RAMPA " : "RAMP ") + d.str() + " / 10";
    }
    text(signal, x + W - 38, y + 6, link.deposit ? MINT : GOLD, 2);
    btn(0, x + W - 29, y + 2, 24, 15, "X");
    btn(-1, x + 9, y + 22, 43, 16, "EVA", !ship);
    btn(-2, x + 55, y + 22, 67, 16, "ALONDRA", ship, link.deposit);
    if (ship)
      btn(-3, x + 126, y + 22, 53, 16, std::to_string(page + 1) + " / 2 >");
    text((es ? "HUECOS " : "SLOTS ") + std::to_string(inv.used()) + "/" +
             std::to_string(inv.slots.size()),
         x + W - 9, y + 27, DIM, 2);
    box(dx - 7, gy, 1, 4 * cs + 6, "#2f4354");
    for (int i = 0; i < 16; ++i) {
      int xx = gx + (i % 4) * (cs + gap), yy = gy + (i / 4) * (cs + gap);
      int index = page * 16 + i;
      auto &q = inv.slots[index];
      bool src = pending == index ||
                 (pointer.hold && pointer.hold->drag && pointer.hold->key == 100 + index),
           sel = selected == index || (pointer.hold && pointer.hold->over == 100 + index);
      controls.push_back({100 + i, {xx, yy, cs, cs}, true});
      box(xx, yy, cs, cs, src ? GOLD : sel ? MINT : LINE);
      box(xx + 1, yy + 1, cs - 2, cs - 2, src ? "#423a2b" : sel ? "#223e43" : DARK);
      if (q) {
        c.image(scaledIcon(q.id), xx + (cs - 18) / 2, yy + 2);
        text(std::to_string(q.n), xx + cs - 2, yy + cs - 9, INK, 2);
        if (q.favorite) {
          box(xx + 2, yy + 2, 5, 6, "#533f2c");
          box(xx + 2, yy + 2, 5, 3, GOLD);
          box(xx + 2, yy + 5, 2, 2, GOLD);
          box(xx + 5, yy + 5, 2, 2, GOLD);
        }
      } else
        box(xx + (cs >> 1) - 1, yy + (cs >> 1), 3, 1, "#2a3d4c");
    }
    auto &shown = inv.slots[pending >= 0 ? pending : selected];
    auto *def = shown ? &items::catalog[shown.id] : nullptr;
    text(StartupConsole::shorten(def ? (es ? def->es : def->en) : es ? "HUECO VACÍO" : "EMPTY SLOT",dw-StartupConsole::width(shown?std::to_string(shown.n)+" / 64":"--")-8),
         dx, gy + 1, def ? GOLD : INK);
    text(shown ? std::to_string(shown.n) + " / 64" : "--", x + W - 10, gy + 1, DIM, 2);
    const char *cats_es[] = {"ORGÁNICO", "MINERAL", "TÉCNICO"},
               *cats_en[] = {"ORGANIC", "MINERAL", "TECH"};
    text(def ? std::string(es ? cats_es[def->category] : cats_en[def->category]) +
                   (shown.favorite ? " / FAV" : "")
         : es ? "SIN OBJETOS"
              : "NO ITEMS",
         dx, gy + 13, shown.favorite ? GOLD : DIM);
    int qty = amount(inv);
    if (shown)
      text((es ? "CANT. " : "QTY ") + std::to_string(qty), x + W - 10, gy + 13,
           mode == 3 ? GOLD : MINT, 2);
    constexpr int qy = 98, bh = 18, sm = 22, qx = 209, qw = 204, sw = 66;
    btn(203, dx, qy, sm, bh, "-", false, qty > 1);
    btn(204, dx + dw - sm, qy, sm, bh, "+", false, shown && qty < shown.n);
    const char *qes[] = {"Pila", "Mitad", "Una"}, *qen[] = {"Stack", "Half", "One"};
    for (int i = 0; i < 3; ++i) {
      int xx = qx + i * (sw + 2);
      btn(200 + i, xx, qy, i == 2 ? qx + qw - xx : sw, bh, es ? qes[i] : qen[i], mode == i);
    }
    const char *aes[] = {"Mover", "Plantar", "Favorito", "Ordenar", "A bodega", "Coincidencias"},
               *aen[] = {"Move", "Plant", "Favorite", "Sort", "To hold", "Matches"};
    for (int i = 0; i < (ship ? 5 : 6); ++i) {
      std::string label = es ? aes[i] : aen[i];
      if (i == 0 && pending >= 0)
        label = es ? "Cancelar" : "Cancel";
      if (i == 2 && inv.slots[selected].favorite)
        label = es ? "Desmarcar" : "Unmark";
      if (ship && i == 1)
        label = es ? "Retirar" : "Withdraw";
      if (ship && i == 4)
        label = es ? "Sistemas" : "Systems";
      bool enabled = actionReason(eva, hold, link, 300 + i, canPlant).empty();
      btn(300 + i, dx + (i % 2) * 127, 120 + (i / 2) * 20,
          ship && i == 4 ? dw
          : i % 2        ? 125
                         : 124,
          18, label, actions && action == i, enabled);
    }
    // Original wrapping of catalogue description, within the remaining reading area.
    if (def) {
      std::istringstream words(es ? def->desc_es : def->desc_en);
      std::string word, line;
      int row = 186;
      while (words >> word) {
        if (!line.empty() && (unicode(line).size() + 1 + unicode(word).size()) * 6 > dw) {
          if (row + 7 < 215)
            text(line, dx, row, DIM);
          row += 10;
          line.clear();
        }
        if (!line.empty())
          line += ' ';
        line += word;
      }
      if (row + 7 < 215)
        text(line, dx, row, DIM);
    }
    box(x + 8, 215, W - 16, 1, "#314b5b");
    std::string msg = note;
    if (msg.empty()) {
      if (pending >= 0)
        msg = (es ? "Destino: " : "Destination: ") + std::to_string(qty) +
              (es ? " / origen pág. " : " / source page ") + std::to_string(pending / 16 + 1);
      else if (link.kind == "ramp")
        msg =
            es ? "Entrada/salida: enlace de carga bloqueado." : "Boarding/exit: cargo link locked.";
      else if (link.withdraw)
        msg = es ? "Cabina: retirar, mover, favoritos y ordenar."
                 : "Cabin: withdraw, move, favorites and sort.";
      else if (link.deposit)
        msg = es ? "Superficie: depósito. Retira sentado en Alondra."
                 : "Surface: deposit. Board Alondra to withdraw.";
      else
        msg = es ? "Clic: selecciona. Arrastra: mueve al soltar."
                 : "Click: select. Drag: move on release.";
    }
    text(StartupConsole::shorten(msg,W-18), x + 9, 218, pending >= 0 ? GOLD : MINT);
    text(StartupConsole::shorten(pad ? (es ? "A: TOMAR/PONER  B: VOLVER  X: ACC.  Y: CANT.  LB/RB: VISTAS"
                       : "A: PICK/PLACE  B: BACK  X: ACT.  Y: QTY  LB/RB: VIEWS")
            : es ? "TAB: BODEGA  Q/R: VISTAS  PGUP/DN: PÁG.  F: ACC.  H: CANT."
            : "TAB: HOLD  Q/R: VIEWS  PGUP/DN: PAGE  F: ACTIONS  H: QTY",W-18),
         x + 9, 230, DIM);
    // Same 33x15 ghost geometry/offset/clamps as inv_ui.js; never removes source art/stock.
    if (pointer.hold && pointer.hold->drag && pointer.hold->moved &&
        pack::slot(pointer.hold->key) && (!ship || link.withdraw)) {
      int i = pointer.hold->key - 100;
      if (inv.index(i) && inv.slots[i]) {
        const auto &q = inv.slots[i];
        int px = clamp(jr(pointer.hold->p.x + 6), 0, 445),
            py = clamp(jr(pointer.hold->p.y - 17), 0, 255);
        box(px, py, 33, 15, "#816f50");
        box(px + 1, py + 1, 31, 13, DARK);
        c.image(icon(q.id), px + 1, py + 1);
        int count = mode == 1   ? (q.n + 1) / 2
                    : mode == 2 ? 1
                    : mode == 3 ? std::min(q.n, exact)
                                : q.n;
        text(std::to_string(count), px + 30, py + 4, GOLD, 2);
      }
    }
    return c;
  }
};
} // namespace vy::startup

#include "../src/pack_ui.hpp"
#include <iostream>
#include <sstream>
#include <zlib.h>
using namespace vy;
uint64_t checks = 0;
void check(bool b, const char *s) {
  ++checks;
  if (!b)
    throw std::runtime_error(s);
}
void near(double a, double b) {
  check(std::isfinite(a) && std::abs(a - b) < 2e-9, "original point coordinate");
}
std::string unzip(const char *p) {
  auto f = gzopen(p, "rb");
  check(bool(f), p);
  std::string out;
  char b[32768];
  int n;
  while ((n = gzread(f, b, sizeof b)) > 0)
    out.append(b, n);
  check(n == 0, "complete gzip");
  gzclose(f);
  return out;
}
int main() {
  try {
    pack::Pointer p;
    pack::Layout ui;
    ui.targets = {{100, 40, 70, 31, 31},   {101, 73, 70, 31, 31}, {115, 139, 169, 31, 31},
                  {116, 173, 169, 31, 31}, {0, 420, 30, 24, 15},  {300, 185, 120, 124, 18}};
    std::istringstream in(unzip("reference/pack-pointer-1.6.7/pointer.gz"));
    int kind, steps = 0;
    while (in >> kind) {
      int id, button, enabled, held, key, over, drag, moved, event, dest, from;
      double x, y, sx, sy, px, py, ax, ay;
      in >> id >> button >> enabled >> ui.stamp >> x >> y >> held >> key >> over >> drag >> sx >>
          sy >> px >> py >> moved >> event >> dest >> from >> ax >> ay;
      check(bool(in), "complete pointer row");
      auto *l = enabled ? &ui : nullptr;
      std::optional<pack::Event> ev;
      if (kind == 0)
        p.down(id, {x, y}, l, button);
      if (kind == 1)
        p.move(id, {x, y}, l);
      if (kind == 2)
        ev = p.up(id, {x, y}, l);
      if (kind == 3)
        p.reset();
      check(bool(p.hold) == bool(held), "original hold lifetime");
      if (p.hold) {
        auto &h = *p.hold;
        check(h.key == key && h.over.value_or(9999) == over && h.drag == bool(drag) &&
                  h.moved == bool(moved),
              "original hold state");
        near(h.start.x, sx);
        near(h.start.y, sy);
        if (moved) {
          near(h.p.x, px);
          near(h.p.y, py);
        }
      }
      check(bool(ev) == bool(event), "original event admission");
      if (ev) {
        check(ev->key == dest && ev->from.value_or(9999) == from, "original click/drag event");
        near(ev->at.x, ax);
        near(ev->at.y, ay);
        check(ev->stamp == ui.stamp, "same layout stamp");
      }
      ++steps;
    }
    check(steps == 24000, "pointer trace count");
    std::istringstream moves(unzip("reference/pack-pointer-1.6.7/moves.gz"));
    int size, records = 0;
    while (moves >> size) {
      int from, to, mode, exact, n;
      moves >> from >> to >> mode >> exact >> n;
      Inventory inv(size), hold(32);
      for (auto &s : inv.slots)
        moves >> s.id >> s.n >> s.favorite;
      check(inv.valid(), "valid original input inventory");
      auto expected = inv.slots;
      for (auto &s : expected)
        moves >> s.id >> s.n >> s.favorite;
      check(bool(moves), "complete move row");
      startup::PackUI panel;
      panel.show();
      panel.ship = size == 32;
      panel.page = to / 16;
      panel.mode = mode;
      panel.exact = exact;
      panel.selected = 3;
      auto before = inv.total();
      // Original pointer only drags within a displayed page. Cross-page moves exercise the base
      // Inventory directly.
      if (from / 16 == to / 16) {
        pack::Event e{100 + to, 100 + from, "x", {}};
        cargo::Link link{"cabin", 0, true, true, true};
        if (size == 32)
          panel.pointerSlots(hold, inv, link, e, true);
        else
          panel.pointerSlots(inv, hold, link, e, true);
        check(panel.pending < 0, "drag never leaves a pending debit");
        if (n)
          check(panel.selected == to, "successful drop selects destination");
      } else {
        auto &a = inv.slots[from];
        int qty = !a          ? 0
                  : mode == 1 ? (a.n + 1) / 2
                  : mode == 2 ? 1
                  : mode == 3 ? std::min(a.n, exact)
                              : a.n;
        check(inv.move(from, to, qty) == n, "original cross-page move primitive");
      }
      check(inv.total() == before && inv.valid(), "per-operation conservation and valid stacks");
      for (size_t j = 0; j < inv.slots.size(); ++j)
        check(inv.slots[j] == expected[j], "exact original slots/favorites/quantity/swap");
      ++records;
    }
    check(records == 8000, "original inventory move count");
    // Boundary gestures: exactly4px is a click; 4+epsilon marks drag even if returned to origin.
    pack::Layout layout{"a", {{100, 0, 0, 31, 31}, {101, 33, 0, 31, 31}}};
    p.down(0, {2, 2}, &layout);
    p.move(0, {6, 2}, &layout);
    check(p.up(0, {2, 2}, &layout).has_value(), "4px not drag");
    p.down(0, {2, 2}, &layout);
    p.move(0, {6.0001, 2}, &layout);
    check(!p.up(0, {2, 2}, &layout), "drag back to same slot is noop");
    p.down(0, {2, 2}, &layout);
    layout.stamp = "b";
    check(!p.up(0, {35, 2}, &layout), "layout stamp discards stale drop");
    p.down(0, {2, 2}, &layout);
    check(!p.up(0, {NAN, 2}, &layout), "invalid point cannot commit");
    startup::PackUI panel;
    Inventory eva, hold(32);
    panel.show();
    eva.slots[0] = {6, 17, true};
    panel.choose(eva, 0, false);
    check(panel.selected == 0 && panel.pending < 0, "pointer click only selects");
    panel.choose(eva, 0, true);
    check(panel.pending == 0, "Enter/Move keeps explicit pick/place");
    panel.pointerSlots(eva, hold, {}, pack::Event{101, 100, "", {}}, true);
    check(eva.slots[1].n == 17 && eva.slots[1].favorite, "favorite preserved in EVA drag");
    panel.ship = true;
    panel.pending = -1;
    hold.slots[0] = {7, 8, false};
    auto saved = hold.slots;
    panel.pointerSlots(eva, hold, {}, pack::Event{101, 100, "", {}}, true);
    check(hold.slots == saved && panel.cue == "deny", "deposit-only cannot rearrange hold");
    std::cout << "PASS pack pointer CPU bits=" << sizeof(void *) * 8 << " checks=" << checks
              << " original_pointer_steps=" << steps << " original_moves=" << records << "\n";
  } catch (const std::exception &e) {
    std::cerr << "FAIL pack pointer checks=" << checks << ": " << e.what() << '\n';
    return 1;
  }
}

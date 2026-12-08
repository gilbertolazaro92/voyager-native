#pragma once
#include "field_book.hpp"
#include "field_book_data.hpp"
#include "pack_ui.hpp"
namespace vy::startup {
struct BookUI {
  bool open = false;
  int selected = 0, sheet = -1, rows = 5;
  struct Control {
    int id;
    Box box;
  };
  std::vector<Control> controls;
  static constexpr const char *gold = "#f0c47a", *mint = "#9edec8", *paper = "#e7e1c7",
                              *muted = "#9aaeb1", *ink = "#0c1c27";
  static void cut(Canvas &c, Box b, const char *col) {
    int n = std::max(0, std::min({2, (b.h - 1) / 2, (b.w - 1) / 2}));
    c.R(b.x + n, b.y, b.w - 2 * n, b.h, col);
    c.R(b.x, b.y + n, n, b.h - 2 * n, col);
    c.R(b.x + b.w - n, b.y + n, n, b.h - 2 * n, col);
    if (n > 1) {
      c.R(b.x + 1, b.y + 1, n - 1, b.h - 2, col);
      c.R(b.x + b.w - n, b.y + 1, n - 1, b.h - 2, col);
    }
  }
  static void plate(Canvas &c, Box b, const char *fill, const char *rim) {
    cut(c, b, "#122128");
    cut(c, {b.x + 1, b.y + 1, b.w - 2, b.h - 2}, fill);
    c.R(b.x + 3, b.y + 1, b.w - 6, 1, rim);
    c.R(b.x + 3, b.y + b.h - 2, b.w - 6, 1, "#15272e");
  }
  static Raster sheetIcon(int id) {
    auto src = PackUI::icon(id);
    Raster dst(30, 30);
    for (int y = 0; y < 30; ++y)
      for (int x = 0; x < 30; ++x) {
        int sx = ((2 * x + 1) * 12 - 1) / 60, sy = ((2 * y + 1) * 12 - 1) / 60;
        for (int k = 0; k < 4; ++k)
          dst.data[(y * 30 + x) * 4 + k] = src.data[(sy * 12 + sx) * 4 + k];
      }
    return dst;
  }
  static int width(const std::string &s) {
    return s.empty() ? 0 : int(unicode(s).size()) * 6 - 1;
  }
  static std::string shortText(const std::string &s, int w) {
    if (width(s) <= w)
      return s;
    auto chars = unicode(s);
    int n = std::max(0, (w + 1) / 6); // Catalogue names fit; truncate only at UTF8 boundaries.
    std::string out;
    for (int i = 0; i < std::min(int(chars.size()), n < 3 ? n : n - 2); ++i) {
      uint32_t ch = chars[i];
      if (ch < 128)
        out += char(ch);
      else if (ch < 2048) {
        out += char(192 | (ch >> 6));
        out += char(128 | (ch & 63));
      } else {
        out += char(224 | (ch >> 12));
        out += char(128 | ((ch >> 6) & 63));
        out += char(128 | (ch & 63));
      }
    }
    return out + (n < 3 ? "" : "..");
  }
  static std::vector<std::string> words(const std::string &s, int w) {
    std::istringstream input(s);
    std::string word, row;
    std::vector<std::string> v;
    while (input >> word) {
      if (!row.empty() && width(row + " " + word) > w) {
        v.push_back(row);
        row.clear();
      }
      if (width(word) >
          w) { // All original use texts fit individual words at the supported viewport.
        while (width(word) > w) {
          size_t n = std::max(1, (w + 1) / 6);
          v.push_back(word.substr(0, n));
          word.erase(0, n);
        }
        row = word;
      } else
        row += (row.empty() ? "" : " ") + word;
    }
    if (!row.empty())
      v.push_back(row);
    return v;
  }
  void close() {
    open = false;
    selected = 0;
    sheet = -1;
    rows = 5;
    controls.clear();
  }
  void show(book::Field &b) {
    close();
    open = true;
    selected = !b.data.unread.empty()  ? b.data.unread[0]
               : !b.data.known.empty() ? b.data.known[0]
                                       : 0;
    b.message.reset();
  }
  template <class Bus> void choose(book::Field &b, int id, Bus &bus) {
    if (sheet >= 0)
      return;
    selected = id;
    if (b.read(id)) {
      sheet = id;
      bus.play("pageTurn", .64);
    } else
      bus.play("deny", .4);
  }
  void move(int delta) {
    if (sheet < 0)
      selected = (selected + delta + items::COUNT) % items::COUNT;
  }
  bool back() {
    if (sheet >= 0) {
      sheet = -1;
      return true;
    }
    close();
    return false;
  }
  template <class Bus> void command(book::Field &b, int id, Bus &bus) {
    if (id == -3) {
      back();
      return;
    }
    if (sheet >= 0)
      return;
    if (id == -1)
      move(-rows);
    else if (id == -2)
      move(rows);
    else if (Inventory::item(id))
      choose(b, id, bus);
  }
  Canvas render(const book::Field &b, bool es, bool pad = false) {
    Canvas c(480, 270);
    controls.clear();
    rows = 7;
    const int W = 416, x = 32;
    auto text = [&](const std::string &s, int xx, int y, const char *col, int align = 0) {
      uiText(c, s, xx, y, col, align);
    };
    auto button = [&](int id, Box r, const std::string &s) {
      controls.push_back({id, r});
      plate(c, r, "#12232c", "#9ba699");
      text(s, r.x + r.w / 2, r.y + (r.h - 7) / 2, "#e1d8ba", 1);
    };
    c.R(0, 0, 480, 270, ink);
    c.R(x, 5, W, 2, mint);
    text(es ? "ALONDRA  /  WIKI DE CAMPO" : "ALONDRA  /  FIELD LIBRARY", x + 5, 12, paper);
    text(std::to_string(b.data.known.size()) + "/" + std::to_string(items::COUNT), x + W - 5, 12, gold, 2);
    if (sheet < 0) {
      text(es ? "CATÁLOGO" : "CATALOGUE", x + 5, 27, muted);
      text((es ? "Sin leer: " : "Unread: ") + std::to_string(b.data.unread.size()), x + W - 5, 27,
           mint, 2);
      int page = selected / rows;
      for (int j = 0; j < rows; ++j) {
        int i = page * rows + j;
        if (i >= items::COUNT)
          break;
        int y = 39 + j * 18;
        bool known = book::contains(b.data.known, i), hot = selected == i;
        Box r{x, y, W, 17};
        controls.push_back({i, r});
        plate(c, r, hot ? "#253e49" : "#152c36", hot ? gold : "#304954");
        text((i < 9 ? "0" : "") + std::to_string(i + 1), x + 7, y + 5, muted);
        text(known ? (es ? items::catalog[i].es : items::catalog[i].en) : "???", x + 34, y + 5,
             known ? paper : muted);
        if (book::contains(b.data.unread, i))
          text(es ? "NUEVO" : "NEW", x + W - 7, y + 5, gold, 2);
      }
      button(-1, {x, 246, 35, 19}, "<");
      button(-2, {x + 39, 246, 35, 19}, ">");
      text(std::to_string(page + 1) + " / " + std::to_string((items::COUNT+rows-1)/rows), x + 84, 252, muted);
    } else {
      const auto &it = items::catalog[sheet];
      plate(c, {x, 27, W, 213}, "#172e38", "#496168");
      c.image(sheetIcon(sheet), x + 10, 33);
      text(es ? it.es : it.en, x + 49, 36, paper);
      text((es ? "FICHA " : "FILE ") + std::string(sheet < 9 ? "0" : "") +
               std::to_string(sheet + 1),
           x + 49, 51, mint);
      text(es ? "USO EN EXPEDICIÓN" : "FIELD USE", x + 10, 69, gold);
      int y = 85;
      for (auto &row : words(es ? book::uses[sheet][0] : book::uses[sheet][1], W - 24)) {
        text(row, x + 10, y, paper);
        y += 12;
      }
    }
    if(pad)text(sheet>=0 ? (es ? "B: ÍNDICE" : "B: INDEX") : (es ? "A: ABRIR  B: VOLVER" : "A: OPEN  B: BACK"), 247, 252, mint, 1);
    button(-3, {x + W - 78, 246, 78, 19},
           sheet >= 0 ? (es ? "Índice" : "Index") : (es ? "Cerrar" : "Close"));
    return c;
  }
  static Box hudRect() {
    return {216, 22, 49, 21};
  }
  static Canvas hud(const book::Field &b, bool cabin, bool es, bool pad = false) {
    Canvas c(480, 270);
    if (cabin) {
      auto r = hudRect();
      plate(c, r, ink, b.data.unread.empty() ? muted : gold);
      int x = r.x + 5, y = r.y + 5;
      c.R(x, y, 7, 9, "#8baba9");
      c.R(x + 8, y, 7, 9, paper);
      c.R(x + 7, y + 1, 1, 9, mint);
      c.R(x + 10, y + 2, 3, 1, "#718384");
      c.R(x + 2, y + 2, 3, 1, "#566e74");
      uiText(c, b.data.unread.empty() ? (pad ? "L3" : "K") : "+" + std::to_string(b.data.unread.size()), x + 20,
             y + 1, b.data.unread.empty() ? mint : gold);
    }
    if (b.message) {
      const auto &m = *b.message;
      int w = 296, x = 92, y = 219;
      plate(c, {x, y, w, 24}, ink, gold);
      std::string msg = (es ? "Nuevo: " : "New: ") +
                        std::string(es ? items::catalog[m.id].es : items::catalog[m.id].en) +
                        (m.count > 1 ? " +" + std::to_string(m.count - 1) : "");
      uiText(c, shortText(msg, w - 14), x + 7, y + 3, gold);
      uiText(c, es ? "Consulta el libro a bordo de Alondra." : "Open the book aboard Alondra.",
             x + 7, y + 13, paper);
    }
    return c;
  }
};
} // namespace vy::startup

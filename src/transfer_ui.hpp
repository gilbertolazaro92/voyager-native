#pragma once
#include "slots_ui.hpp"
namespace vy::startup {
inline std::string tailText(const std::string &s, size_t max) {
  if (unicode(s).size() <= max)
    return s;
  auto chars = unicode(s);
  std::string out;
  for (size_t i = chars.size() - max; i < chars.size(); i++) {
    uint32_t c = chars[i];
    if (c < 128)
      out += char(c);
    else if (c < 2048) {
      out += char(192 | (c >> 6));
      out += char(128 | (c & 63));
    } else if (c < 65536) {
      out += char(224 | (c >> 12));
      out += char(128 | ((c >> 6) & 63));
      out += char(128 | (c & 63));
    } else {
      out += char(240 | (c >> 18));
      out += char(128 | ((c >> 12) & 63));
      out += char(128 | ((c >> 6) & 63));
      out += char(128 | (c & 63));
    }
  }
  return out;
}
struct TransferUI {
  bool importing = true, selectedAll = true;
  std::string path, error, expectedBank;
  size_t caret = 0;
  std::array<bool, 7> chosen{};
  std::vector<BankEntry> entries;
  void setPath(const std::string &value) {
    path = value;
    caret = path.size();
    selectedAll = true;
    error.clear();
  }
  bool insert(const std::string &text) {
    for (unsigned char c : text)
      if (c < 32 || c == 127)
        return false;
    if (text.size() + (selectedAll ? 0 : path.size()) > 4096)
      return false;
    if (selectedAll) {
      path.clear();
      caret = 0;
      selectedAll = false;
    }
    path.insert(caret, text);
    caret += text.size();
    error.clear();
    return true;
  }
  void left() {
    selectedAll = false;
    if (caret) {
      caret--;
      while (caret && (uint8_t(path[caret]) & 192) == 128)
        caret--;
    }
  }
  void right() {
    selectedAll = false;
    if (caret < path.size()) {
      caret++;
      while (caret < path.size() && (uint8_t(path[caret]) & 192) == 128)
        caret++;
    }
  }
  void erase(bool backward) {
    if (selectedAll) {
      path.clear();
      caret = 0;
      selectedAll = false;
      return;
    }
    if (backward && caret) {
      size_t end = caret;
      left();
      path.erase(caret, end - caret);
    } else if (!backward && caret < path.size()) {
      size_t at = caret;
      right();
      path.erase(at, caret - at);
      caret = at;
    }
  }
  static Box selectRow(int i) {
    return {18, 52 + i * 27, 444, 23};
  }
  static constexpr Box pathBox{14, 66, 452, 28}, cancelBox{122, 225, 112, 22},
      nextBox{246, 225, 112, 22};
  void notice(Canvas &c, const std::string &s, int y, const char *color = "#ff8f6b") const {
    std::istringstream in(s);
    std::string word, line;
    int n = 0;
    while (in >> word) {
      if (line.size() + word.size() > 70) {
        uiText(c, line, 20, y + n++ * 10, color);
        line.clear();
        if (n == 6)
          return;
      }
      if (!line.empty())
        line += ' ';
      line += word;
    }
    if (!line.empty())
      uiText(c, line, 20, y + n * 10, color);
  }
  Canvas renderSelect(const SaveRepository &repo, int index, bool es) const {
    Canvas c(480, 270);
    c.R(0, 0, 480, 270, "#05070f");
    uiText(c, es ? "EXPORTAR PARTIDAS NATIVAS" : "EXPORT NATIVE SAVES", 240, 12, "#ffcf6b", 1);
    uiText(c,
           es ? "Elige de 1 a 3. El auto no se exporta."
              : "Choose 1 to 3. Autosave is not exported.",
           240, 32, "#cfe3ff", 1);
    for (int row = 0; row < 6; row++) {
      int id = row < 3 ? row : row + 1;
      auto b = selectRow(row);
      c.R(b.x, b.y, b.w, b.h, index == row ? "#294742" : "#141a2c");
      if (index == row)
        outline(c, b, "#7ee7ef");
      std::string label = chosen[id] ? "[X] " : "[ ] ";
      label += (row < 3 ? (es ? "LOCAL " : "LOCAL ") : (es ? "IMPORTADA " : "IMPORTED ")) +
               std::to_string(row % 3 + 1);
      label += " / " + (repo.slots[id].valid ? saveDate(repo.slots[id].timestamp)
                                             : (es ? "LIBRE / INVALIDA" : "EMPTY / INVALID"));
      uiText(c, label, b.x + 8, b.y + 8, repo.slots[id].valid ? "#cfe3ff" : "#7f8db0");
    }
    c.R(nextBox.x, nextBox.y, nextBox.w, nextBox.h, "#182a30");
    if (index == 6)
      outline(c, nextBox, "#7ee7ef");
    uiText(c, es ? "Continuar" : "Continue", 302, 233, "#cfe3ff", 1);
    uiText(c, "ESC: " + slotLabel(es, "back"), 20, 237, "#9bd6be");
    if (!error.empty())
      notice(c, error, 252);
    return c;
  }
  Canvas renderPath(int index, bool es) const {
    Canvas c(480, 270);
    c.R(0, 0, 480, 270, "#05070f");
    uiText(c,
           importing ? (es ? "IMPORTAR / REVISAR ARCHIVO" : "IMPORT / REVIEW FILE")
                     : (es ? "EXPORTAR A ARCHIVO NUEVO" : "EXPORT TO NEW FILE"),
           240, 15, "#ffcf6b", 1);
    uiText(c, es ? "Ruta del archivo (Ctrl+A / Ctrl+V)" : "File path (Ctrl+A / Ctrl+V)", 16, 47,
           "#9bd6be");
    c.R(pathBox.x, pathBox.y, pathBox.w, pathBox.h,
        index == 0 && selectedAll ? "#294742" : "#141a2c");
    outline(c, pathBox, index == 0 ? "#7ee7ef" : "#47605c");
    auto before = tailText(path.substr(0, caret), 68);
    if (unicode(path.substr(0, caret)).size() > 68)
      before = "..." + tailText(before, 65);
    uiText(c, before + (index == 0 ? "|" : "") + tailText(path.substr(caret), 3), 20, 76,
           "#ffffff");
    notice(c,
           importing ? (es ? "Importa .vyn/.vnbank nativos. JSON web: solo validacion; conversion "
                             "pendiente. "
                             "Puedes arrastrar un archivo a esta ventana."
                           : "Imports native .vyn/.vnbank. Web JSON: validation only; conversion "
                             "pending. You "
                             "can drop a file on this window.")
                     : (es ? "Se crea un archivo nuevo. Nunca se reemplaza un archivo existente. "
                             "Las partidas originales no cambian."
                           : "Creates a NEW file. Never replaces an existing file. Original save "
                             "slots are unchanged."),
           111, "#7f8db0");
    if (!error.empty())
      notice(c, error, 161);
    for (int j = 1; j <= 2; j++) {
      auto b = j == 1 ? cancelBox : nextBox;
      c.R(b.x, b.y, b.w, b.h, "#182a30");
      outline(c, b, index == j ? "#7ee7ef" : "#47605c");
      uiText(c, j == 1 ? slotLabel(es, "cancel") : (es ? "Revisar" : "Review"), b.x + b.w / 2,
             b.y + 8, "#cfe3ff", 1);
    }
    uiText(c, "TAB / ENTER / ESC", 240, 256, "#9bd6be", 1);
    return c;
  }
  Canvas renderConfirm(int index, bool es) const {
    Canvas c(480, 270);
    c.R(0, 0, 480, 270, "#05070f");
    uiText(c, es ? "CONFIRMAR COPIA NATIVA" : "CONFIRM NATIVE COPY", 240, 30, "#ffcf6b", 1);
    notice(c, tailText(path, 70), 62, "#cfe3ff");
    notice(c, std::to_string(entries.size()) + (es ? " partida(s)." : " save(s)."), 96, "#9bd6be");
    notice(c,
           importing ? (es ? "Se ocupan espacios IMPORTADOS libres. No se borran locales, auto ni "
                             "el archivo de origen."
                           : "Uses empty IMPORTED slots. Local saves, autosave and the source file "
                             "are not changed.")
                     : (es ? "Se exporta la copia revisada. El destino debe ser un nombre nuevo."
                           : "Exports the reviewed snapshot. Destination must be a new filename."),
           124, "#7f8db0");
    for (int j = 0; j < 2; j++) {
      auto b = j ? nextBox : cancelBox;
      c.R(b.x, b.y, b.w, b.h, "#182a30");
      outline(c, b, index == j ? "#7ee7ef" : "#47605c");
      uiText(c,
             j ? (importing ? (es ? "Importar" : "Import") : (es ? "Exportar" : "Export"))
               : slotLabel(es, "cancel"),
             b.x + b.w / 2, b.y + 8, "#cfe3ff", 1);
    }
    return c;
  }
};
} // namespace vy::startup

#pragma once
#include "save_repository.hpp"
#include "startup_canvas.hpp"
#include <ctime>
namespace vy::startup {
inline std::string slotLabel(bool es, const std::string &key) {
  for (auto a : slotLabels)
    if (key == a.key)
      return es ? a.es : a.en;
  return key;
}
// Original 5x7 UI font, alignment and Spanish accent marks from assets.js.
inline void uiText(Canvas &c, const std::string &s, int x, int y, const char *ink = "#cfe3ff",
                   int align = 0, bool shadow = false) {
  auto chars = unicode(s);
  int width = chars.empty() ? 0 : int(chars.size()) * 6 - 1;
  if (align == 1)
    x = jr(x - width / 2.);
  if (align == 2)
    x -= width;
  auto run = [&](int ox, int oy, const char *col) {
    int u = x + ox;
    for (auto ch : chars) {
      uint32_t base = ch;
      int accent = 0;
      switch (ch) {
      case 0xe1:
      case 0xc1:
        base = 'A';
        accent = 1;
        break;
      case 0xe9:
      case 0xc9:
        base = 'E';
        accent = 1;
        break;
      case 0xed:
      case 0xcd:
        base = 'I';
        accent = 1;
        break;
      case 0xf3:
      case 0xd3:
        base = 'O';
        accent = 1;
        break;
      case 0xfa:
      case 0xda:
        base = 'U';
        accent = 1;
        break;
      case 0xf1:
      case 0xd1:
        base = 'N';
        accent = 2;
        break;
      case 0xfc:
      case 0xdc:
        base = 'U';
        accent = 3;
        break;
      }
      auto *g = glyph(base, true);
      if (g)
        for (int i = 0; i < g->count; i++) {
          auto sp = uiSpans[g->offset + i];
          c.R(u + sp.x, y + oy + sp.y, sp.w, 1, col);
        }
      if (accent == 1) {
        c.R(u + 1, y + oy, 1, 1, col);
        c.R(u + 2, y + oy - 1, 1, 1, col);
      }
      if (accent == 2) {
        c.R(u + 1, y + oy, 1, 1, col);
        c.R(u + 2, y + oy, 1, 1, col);
        c.R(u + 3, y + oy - 1, 1, 1, col);
      }
      if (accent == 3) {
        c.R(u + 1, y + oy, 1, 1, col);
        c.R(u + 3, y + oy, 1, 1, col);
      }
      u += 6;
    }
  };
  if (shadow)
    run(1, 1, "#08060f");
  run(0, 0, ink);
}
inline void overlay(Canvas &c, int x, int y, int w, int h, const char *col, double alpha) {
  double a = c.alpha;
  c.alpha = alpha;
  c.R(x, y, w, h, col);
  c.alpha = a;
}
inline void outline(Canvas &c, Box b, const char *col, double alpha = 1) {
  overlay(c, b.x, b.y, b.w, 1, col, alpha);
  overlay(c, b.x, b.y + b.h - 1, b.w, 1, col, alpha);
  overlay(c, b.x, b.y, 1, b.h, col, alpha);
  overlay(c, b.x + b.w - 1, b.y, 1, b.h, col, alpha);
}
inline std::string saveDate(int64_t ms, bool time = true) {
  if (ms <= 0)
    return "";
  std::time_t t = std::time_t(ms / 1000);
  std::tm tm{};
  localtime_r(&t, &tm);
  char b[32];
  std::strftime(b, sizeof(b), time ? "%Y-%m-%d  %H:%M" : "%Y-%m-%d", &tm);
  return b;
}
inline Box slotRow(int i) {
  return {10, 42 + i * 38, 460, 34};
}
inline Box slotRowDelete(int row) {
  return {416, 46 + row * 38, 49, 25};
}
inline constexpr Box slotBack{6, 4, 56, 14}, slotDelete{418, 4, 56, 14}, bankLocal{10, 22, 228, 16},
    bankImported{241, 22, 228, 16};
inline Box confirmBox(bool yes, bool deleting) {
  int h = deleting ? 92 : 80, y = jr((270 - h) / 2.);
  return {yes ? 244 : 152, y + h - (deleting ? 34 : 26), 84, 18};
}
// Bounded by UI glyph count, never by bytes. Legacy picker metadata only;
// geometry, confirmations and repository ownership remain unchanged.
inline std::string slotFit(const std::string&s,int w){
 auto v=unicode(s);int n=std::max(0,(w+1)/6);if(int(v.size())<=n)return s;bool dots=n>=3;v.resize(std::max(0,n-(dots?2:0)));std::string out;
 for(auto c:v){if(c<128)out+=char(c);else if(c<2048){out+=char(192|(c>>6));out+=char(128|(c&63));}else if(c<65536){out+=char(224|(c>>12));out+=char(128|((c>>6)&63));out+=char(128|(c&63));}else{out+=char(240|(c>>18));out+=char(128|((c>>12)&63));out+=char(128|((c>>6)&63));out+=char(128|(c&63));}}return out+(dots?"..":"");
}
inline void slotText(Canvas&c,const std::string&s,int x,int y,const char*color="#cfe3ff",int align=0,bool shadow=false,int w=440){uiText(c,slotFit(s,w),x,y,color,align,shadow);}
inline void drawSlotPicker(Canvas &c, const SaveRepository &repo, int index, bool saving, bool es,
                           bool imported = false) {
  overlay(c, 0, 0, 480, 270, "#05070f", .9);
  slotText(c,
         imported ? (es ? "Partidas importadas" : "Imported saves")
                  : slotLabel(es, saving ? "saveGame" : "loadGame"),
         240, 7, "#ffcf6b", 1, true);
  for (int j = 0; j < 2; j++) {
    auto b = j ? bankImported : bankLocal;
    bool active = bool(j) == imported;
    c.R(b.x, b.y, b.w, b.h, active ? "#294742" : "#182a30");
    c.R(b.x, b.y + b.h - 2, b.w, 2, active ? "#9bd6be" : "#47605c");
    slotText(c, slotLabel(es, j ? "importBank" : "localBank"), b.x + b.w / 2, b.y + 4,
           active ? "#e6efe1" : "#cfe3ff", 1);
  }
  for (int i = 0; i < 3; i++) {
    auto row = slotRow(i);
    bool sel = i == index;
    overlay(c, row.x, row.y, row.w, row.h, sel ? "#7ee7ef" : "#141a2c", sel ? .16 : .55);
    if (sel)
      c.R(10, row.y, 2, row.h, "#7ee7ef");
    int bx = 16, by = row.y + 2;
    c.R(bx, by, 53, 30, "#0b1020");
    auto &s = repo.slots[imported ? 4 + i : i];
    if (s.valid && s.thumb.size()==53*30*3) {
      Raster thumb(53, 30);
      for (size_t k = 0; k < 53 * 30; k++) {
        for (int ch = 0; ch < 3; ch++)
          thumb.data[k * 4 + ch] = s.thumb[k * 3 + ch];
        thumb.data[k * 4 + 3] = 255;
      }
      c.image(thumb, bx, by);
    } else
      slotText(c, "-", bx + 24, by + 12, "#7f8db0", 0);
    outline(c, {bx, by, 53, 30}, "#7ee7ef", .5);
    slotText(c,
           (imported ? (es ? "IMPORTADA" : "IMPORTED") : slotLabel(es, "slot")) + " " +
               std::to_string(i + 1),
           79, by + 2, sel ? "#ffffff" : "#cfe3ff");
    if (imported && s.present) {
      auto b = slotRowDelete(i);
      c.R(b.x, b.y, b.w, b.h, "#29363b");
      c.R(b.x, b.y, b.w, 1, "#7e8179");
      slotText(c, slotLabel(es, "deleteSlot"), b.x + b.w / 2, b.y + 9, "#cfe3ff", 1);
    }
    if (s.valid) {
      slotText(c, saveDate(s.timestamp), 79, by + 14);
      slotText(c, s.planetName + " / " + std::to_string(s.changes) + (es ? " bloques" : " blocks"),
             79, by + 24, "#7f8db0",0,false,imported&&s.present?331:381);
    } else
      slotText(c, s.present ? (es ? "Archivo no valido" : "Invalid file") : slotLabel(es, "empty"),
             79, by + 14, s.present ? "#ff8f6b" : "#7f8db0");
  }
  if (!saving) {
    auto b = slotRow(3);
    bool sel = index == 3;
    overlay(c, b.x, b.y, b.w, b.h, sel ? "#7ee7ef" : "#141a2c", sel ? .16 : .55);
    if (sel)
      c.R(10, b.y, 2, b.h, "#7ee7ef");
    slotText(c, slotLabel(es, "autoSlot"), 16, b.y + 4, sel ? "#ffffff" : "#cfe3ff");
    auto &s = repo.slots[3];
    if (s.valid) {
      slotText(c, saveDate(s.timestamp), 16, b.y + 15);
      slotText(c, s.planetName + " / " + std::to_string(s.changes) + (es ? " bloques" : " blocks"),
             16, b.y + 25, "#7f8db0");
    } else
      slotText(c, s.present ? (es ? "Archivo no valido" : "Invalid file") : slotLabel(es, "empty"),
             16, b.y + 15, s.present ? "#ff8f6b" : "#7f8db0");
  }
  for (int j = 0; j < 2; j++) {
    bool on = j == 0 || repo.slots[index == 3 ? 3 : imported ? 4 + index : index].present;
    Box b = j ? slotDelete : slotBack;
    overlay(c, b.x, b.y, b.w, b.h, "#141a2c", on ? .85 : .4);
    outline(c, b, "#7ee7ef", on ? .55 : .2);
    slotText(c, slotLabel(es, j ? "deleteSlot" : "back"), b.x + b.w / 2, b.y + 4,
           on ? "#7ee7ef" : "#7f8db0", 1);
  }
  slotText(c, slotLabel(es, saving ? "hintSlots" : "hintSlotsLoad"), 240, 258, "#ffcf6b", 1);
  if (!repo.storageError.empty() || (imported && !repo.bankError.empty()))
    slotText(c, slotLabel(es, "noStorage"), 240, 244, "#ff8f6b", 1);
}
inline void drawSlotConfirm(Canvas &c, const SaveRepository &repo, int slot, bool deleting,
                            int choice, bool es) {
  int h = deleting ? 92 : 80, y = jr((270 - h) / 2.);
  overlay(c, 130, y, 220, h, "#05070f", .96);
  outline(c, {130, y, 220, h}, "#ffcf6b", .55);
  slotText(c, slotLabel(es, deleting ? "askErase" : "overwriteTitle"), 240, y + 10, "#ffcf6b", 1,
         true);
  std::string ask = slotLabel(es, deleting ? "eraseWhich" : "overwriteAsk"),
              name = slot == 3   ? slotLabel(es, "autoSlot")
                     : slot >= 4 ? (es ? "IMPORTADA " : "IMPORTED ") + std::to_string(slot - 3)
                                 : std::to_string(slot + 1);
  auto at = ask.find("{n}");
  if (at != std::string::npos)
    ask.replace(at, 3, name);
  slotText(c, ask, 240, y + 26, "#cfe3ff", 1,false,200);
  auto &s = repo.slots[slot];
  if (s.valid)
    slotText(c, saveDate(s.timestamp, false) + "  " + s.planetName, 240, y + 38, "#7f8db0", 1,false,200);
  for (int i = 0; i < 2; i++) {
    auto b = confirmBox(i, deleting);
    bool on = i == choice;
    overlay(c, b.x, b.y, b.w, b.h, on ? "#7ee7ef" : "#141a2c", on ? .22 : .85);
    outline(c, b, "#7ee7ef", on ? 1 : .45);
    slotText(c, slotLabel(es, i ? (deleting ? "deleteSlot" : "overwrite") : "cancel"), b.x + b.w / 2,
           b.y + 6, on ? "#ffffff" : "#cfe3ff", 1);
  }
  if (deleting)
    slotText(c, slotLabel(es, "overwriteHint"), 240, y + h - 10, "#ffcf6b", 1);
}
} // namespace vy::startup

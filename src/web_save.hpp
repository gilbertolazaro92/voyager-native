#pragma once
#include "web_items.hpp"
#include "web_json.hpp"
#include <array>
#include <optional>
namespace vy::web {
constexpr size_t MAX_WEB_SAVE = 8 * 1024 * 1024;
inline std::optional<std::array<int, 5>> edition(const Json &v) {
  if (v.type != Json::String || v.string.size() > 20)
    return {};
  std::string s = narrow(v.string);
  std::array<int, 5> k{};
  auto component = [](const std::string &s, bool positive) -> int {
    if (s.empty() || s.size() > 6 || (s.size() > 1 && s[0] == '0'))
      return -1;
    int n = 0;
    for (char c : s) {
      if (c < '0' || c > '9')
        return -1;
      n = n * 10 + c - '0';
    }
    return positive && n == 0 ? -1 : n;
  };
  if (s == "pre-1.0")
    return std::array<int, 5>{1, 0, 0, 0, 0};
  if (s.rfind("pre-1.0.", 0) == 0) {
    int n = component(s.substr(8), true);
    if (n < 0)
      return {};
    return std::array<int, 5>{1, 0, 0, 0, n};
  }
  if (s.rfind("1.0.0-alpha.", 0) == 0) {
    int n = component(s.substr(12), true);
    if (n < 0)
      return {};
    return std::array<int, 5>{1, 0, 0, 1, n};
  }
  size_t at = 0;
  for (int i = 0; i < 3; i++) {
    auto end = s.find('.', at);
    if ((i < 2 && end == std::string::npos) || (i == 2 && end != std::string::npos))
      return {};
    int n = component(s.substr(at, end == std::string::npos ? end : end - at), false);
    if (n < 0)
      return {};
    k[i] = n;
    at = end + 1;
  }
  k[3] = 2;
  return k;
}
inline Json stringValue(const std::string &s) {
  Json j;
  j.type = Json::String;
  j.string = u16(s);
  return j;
}
inline int compare(const Json &a, const Json &b) {
  auto x = edition(a), y = edition(b);
  if (!x || !y)
    return 2;
  return *x < *y ? -1 : *x > *y ? 1 : 0;
}
inline bool finite(const Json &j) {
  return j.type == Json::Number && std::isfinite(j.number);
}
inline bool integer(const Json &j) {
  return finite(j) && std::trunc(j.number) == j.number;
}
inline bool id(const Json &j) {
  return integer(j) && j.number > 0 && j.number < 9007199254740991.0;
}
inline bool sized(const Json &j, size_t n) {
  return j.type == Json::String && !j.string.empty() && j.string.size() <= n;
}
inline bool point(const Json &j) {
  return finite(j.get(u"x")) && finite(j.get(u"y")) && std::abs(j.get(u"x").number) < 1e7 &&
         std::abs(j.get(u"y").number) < 1e7;
}
inline bool member(const Json &j, std::initializer_list<const char *> names) {
  for (auto s : names)
    if (j.is(s))
      return true;
  return false;
}
inline bool validReturns(const Json &r) {
  if (!r.truth() || r.get(u"v").type != Json::Number || r.get(u"v").number != 1 ||
      !id(r.get(u"serial")))
    return false;
  auto &rows = r.get(u"rows");
  if (rows.type != Json::Array || rows.values.empty())
    return false;
  double prev = 0;
  bool selected = r.get(u"selected").type == Json::Null && r.has(u"selected");
  for (auto &q : rows.values) {
    auto &qid = q.get(u"id");
    if (!id(qid) || qid.number <= prev || qid.number > r.get(u"serial").number ||
        !sized(q.get(u"star"), 12) || !sized(q.get(u"body"), 40) || !sized(q.get(u"world"), 100))
      return false;
    prev = qid.number;
    if (r.get(u"selected").type == Json::Number && r.get(u"selected").number == qid.number)
      selected = true;
    if (q.get(u"room").is("")) {
      if (!q.get(u"site").is(""))
        return false;
    } else if (!member(q.get(u"room"),
                       {"lab", "dome", "collar", "loom", "spool", "lock", "bunk"}) ||
               !sized(q.get(u"site"), 120))
      return false;
    auto &f = q.get(u"fall");
    if (!point(f) || !finite(f.get(u"depth")) ||
        !member(f.get(u"kind"), {"deck", "cave", "surface", "air", "lava", "water"}))
      return false;
    if (!q.has(u"anchor") || (q.get(u"anchor").type != Json::Null && !point(q.get(u"anchor"))))
      return false;
    auto &load = q.get(u"load");
    if (load.type != Json::Array || load.values.size() != 16)
      return false;
    bool any = false;
    for (auto &slot : load.values) {
      if (slot.type == Json::Null)
        continue;
      any = true;
      auto &item = slot.get(u"id");
      bool found = false;
      if (item.type == Json::String)
        for (auto name : ITEM_IDS)
          if (item.is(name))
            found = true;
      auto &n = slot.get(u"n");
      auto &fav = slot.get(u"fav");
      if (!found || !integer(n) || n.number < 1 || n.number > 64 ||
          (fav.type != Json::Null && (fav.type != Json::Bool || !fav.boolean)))
        return false;
    }
    if (!any)
      return false;
  }
  return selected;
}
inline void tree(const Json &j, size_t depth, size_t &nodes) {
  if (++nodes > 600000 || depth > 48)
    fail("invalid");
  if (j.type == Json::Number && (!finite(j) || std::abs(j.number) > 9007199254740991.0))
    fail("invalid");
  for (auto &k : j.keys)
    if (k == u"__proto__" || k == u"prototype" || k == u"constructor" || k.size() > 160)
      fail("invalid");
  for (auto &v : j.values)
    tree(v, depth + 1, nodes);
}
inline std::vector<unsigned char> base64prefix(const std::u16string &s) {
  std::vector<unsigned char> out;
  unsigned acc = 0;
  int bits = 0;
  bool padding = false;
  for (size_t i = 22; i < s.size(); i++) {
    auto c = s[i];
    if (c == '=') {
      padding = true;
      continue;
    }
    int n = c >= 'A' && c <= 'Z'   ? c - 'A'
            : c >= 'a' && c <= 'z' ? c - 'a' + 26
            : c >= '0' && c <= '9' ? c - '0' + 52
            : c == '+'             ? 62
            : c == '/'             ? 63
                                   : -1;
    if (n < 0 || padding)
      fail("invalid");
    if (i < 66) {
      acc = (acc << 6) | unsigned(n);
      bits += 6;
      if (bits >= 8) {
        bits -= 8;
        out.push_back((acc >> bits) & 255);
      }
    }
  }
  return out;
}
inline void thumbnail(const Json &j) {
  if (j.type == Json::Null)
    return;
  if (j.type != Json::String || j.string.size() > 300000 ||
      j.string.rfind(u"data:image/png;base64,", 0) != 0 || j.string.size() <= 22)
    fail("invalid");
  auto b = base64prefix(j.string); // Match original prefix-only check, NOT a complete PNG decoder.
  size_t n = std::min(size_t(44), j.string.size() - 22);
  std::string prefix = narrow(j.string.substr(22, n));
  size_t pad = 0;
  while (pad < prefix.size() && prefix[prefix.size() - 1 - pad] == '=')
    pad++;
  size_t chars = prefix.size() - pad;
  if ((pad && (prefix.size() % 4 != 0 || pad > 2)) || chars % 4 == 1)
    fail("invalid");
  if (b.size() < 24 || b[1] != 'P' || b[2] != 'N' || b[3] != 'G' || b[12] != 'I' || b[13] != 'H' ||
      b[14] != 'D' || b[15] != 'R')
    fail("invalid");
  auto dim = [&](size_t i) {
    return (uint32_t(b[i]) << 24) | (uint32_t(b[i + 1]) << 16) | (uint32_t(b[i + 2]) << 8) |
           b[i + 3];
  };
  if (dim(16) < 1 || dim(16) > 512 || dim(20) < 1 || dim(20) > 512)
    fail("invalid");
}
inline std::string age(const Json &r, const Json &now) {
  auto &origin = r.has(u"createdWith") ? r.get(u"createdWith") : r.get(u"version");
  auto &writer = r.get(u"version");
  int a = origin.type == Json::Null ? -1 : compare(origin, now),
      b = writer.type == Json::Null ? -1 : compare(writer, now);
  if (a == 2 || b == 2)
    return "invalid";
  if (a == 1 || b == 1)
    return "future";
  return a == -1 || b == -1 ? "old" : "same";
}
inline void record(const Json &r, const Json &now) {
  auto &seed = r.get(u"seed");
  if (r.type != Json::Object || !integer(seed) || std::abs(seed.number) > 4294967295.0 ||
      r.get(u"player").type != Json::Object || r.get(u"ship").type != Json::Object)
    fail("invalid");
  auto a = age(r, now);
  if (a == "invalid")
    fail("invalid");
  if (a == "future")
    fail("future");
  if (r.get(u"returns").type != Json::Null && !validReturns(r.get(u"returns")))
    fail("invalid");
  thumbnail(r.get(u"thumb"));
  for (auto key : {u"cuerpo", u"planetName", u"planetType", u"date", u"time"}) {
    auto &j = r.get(key);
    if (j.type != Json::Null && (j.type != Json::String || j.string.size() > 160))
      fail("invalid");
  }
  for (auto key : {u"galaxy", u"progreso", u"yard", u"leg", u"equipo"}) {
    auto &j = r.get(key);
    if (j.type != Json::Null && j.type != Json::Object)
      fail("invalid");
  }
  for (auto body : {u"player", u"ship"})
    for (auto key : {u"x", u"y", u"vx", u"vy"}) {
      auto &j = r.get(body).get(key);
      if (j.type != Json::Null && (!finite(j) || std::abs(j.number) > 1e7))
        fail("invalid");
    }
}
inline std::string crc32(const std::string &s) {
  uint32_t v = 0xffffffff;
  for (unsigned char c : s) {
    v ^= c;
    for (int i = 0; i < 8; i++)
      v = (v >> 1) ^ ((v & 1) ? 0xedb88320u : 0);
  }
  v ^= 0xffffffff;
  std::string out(8, '0');
  const char *hex = "0123456789abcdef";
  for (int i = 7; i >= 0; i--) {
    out[i] = hex[v & 15];
    v >>= 4;
  }
  return out;
}
struct WebInspection {
  size_t count = 0;
  std::string exportedWith;
  std::vector<std::string> ages;
};
inline WebInspection inspect(const std::string &s, const std::string &current = "1.6.7") {
  auto now = stringValue(current);
  if (!edition(now))
    fail("invalid");
  if (s.size() > MAX_WEB_SAVE)
    fail("large");
  auto e = Parser{s}.parse();
  if (e.type != Json::Object || !e.get(u"game").is("Voyager/save-bank") ||
      !integer(e.get(u"format")))
    fail("invalid");
  if (e.get(u"format").number > 1)
    fail("future");
  if (e.get(u"format").number != 1 || !edition(e.get(u"exportedWith")))
    fail("invalid");
  if (compare(e.get(u"exportedWith"), now) > 0)
    fail("future");
  auto &saves = e.get(u"saves");
  if (saves.type != Json::Array || saves.values.empty() || saves.values.size() > 3)
    fail("count");
  size_t nodes = 0;
  tree(saves, 0, nodes);
  for (auto &r : saves.values)
    record(r, now);
  Json body;
  body.type = Json::Object;
  body.put(u"game", stringValue("Voyager/save-bank"));
  Json format;
  format.type = Json::Number;
  format.number = 1;
  body.put(u"format", format);
  body.put(u"exportedWith", e.get(u"exportedWith"));
  body.put(u"saves", saves);
  if (!e.get(u"crc32").is(crc32(stringify(body)).c_str()))
    fail("checksum");
  WebInspection result;
  result.count = saves.values.size();
  result.exportedWith = narrow(e.get(u"exportedWith").string);
  for (auto &r : saves.values)
    result.ages.push_back(age(r, now));
  return result;
}
inline bool looksJson(const std::string &s) {
  size_t i = s.compare(0, 3, "\xef\xbb\xbf") == 0 ? 3 : 0;
  while (i < s.size() && (s[i] == ' ' || s[i] == '\n' || s[i] == '\t' || s[i] == '\r'))
    i++;
  return i < s.size() && (s[i] == '{' || s[i] == '[');
}
inline std::string diagnostic(const std::string &s, bool es) {
  try {
    auto r = inspect(s);
    return es ? "JSON web valido: " + std::to_string(r.count) + " partida(s), edicion " +
                    r.exportedWith + ". Conversion jugable pendiente; no se ha importado nada."
              : "Valid web JSON: " + std::to_string(r.count) + " save(s), edition " +
                    r.exportedWith + ". Playable conversion pending; nothing imported.";
  } catch (const std::exception &e) {
    std::string c = e.what();
    if (c == "future")
      return es ? "JSON web de una edicion o formato futuro. No se ha importado nada."
                : "Future web edition or format. Nothing imported.";
    if (c == "checksum")
      return es ? "JSON web: checksum CRC32 incorrecto. No se ha importado nada."
                : "Web JSON: incorrect CRC32 checksum. Nothing imported.";
    if (c == "count")
      return es ? "JSON web: se requieren de 1 a 3 partidas. No se ha importado nada."
                : "Web JSON: requires 1 to 3 saves. Nothing imported.";
    return es ? "JSON web invalido o fuera de limites. No se ha importado nada."
              : "Invalid or over-limit web JSON. Nothing imported.";
  }
}
} // namespace vy::web

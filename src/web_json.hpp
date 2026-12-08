#pragma once
// Bounded data-only JSON reader and ECMAScript property/string serialization.
// No evaluation, network, storage writes or runtime JavaScript dependency.
#include <algorithm>
#include <charconv>
#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <limits>
#include <locale.h>
#include <map>
#include <stdexcept>
#include <string>
#include <vector>
namespace vy::web {
inline void fail(const char *code) {
  throw std::runtime_error(code);
}
inline void utf8(std::string &s, uint32_t c) {
  if (c < 128)
    s += char(c);
  else if (c < 2048) {
    s += char(192 | (c >> 6));
    s += char(128 | (c & 63));
  } else if (c < 65536) {
    s += char(224 | (c >> 12));
    s += char(128 | ((c >> 6) & 63));
    s += char(128 | (c & 63));
  } else {
    s += char(240 | (c >> 18));
    s += char(128 | ((c >> 12) & 63));
    s += char(128 | ((c >> 6) & 63));
    s += char(128 | (c & 63));
  }
}
inline std::u16string u16(const std::string &s) {
  std::u16string out;
  for (size_t i = 0; i < s.size();) {
    uint32_t c = (unsigned char)s[i++];
    if (c >= 128) {
      int n = c >= 240 ? 3 : c >= 224 ? 2 : c >= 194 ? 1 : 0;
      if (!n || c > 244)
        fail("invalid");
      uint32_t min = n == 1 ? 128 : n == 2 ? 2048 : 65536;
      c &= n == 1 ? 31 : n == 2 ? 15 : 7;
      for (int j = 0; j < n; j++) {
        if (i == s.size() || ((unsigned char)s[i] & 192) != 128)
          fail("invalid");
        c = (c << 6) | ((unsigned char)s[i++] & 63);
      }
      if (c < min || c > 0x10ffff || (c >= 0xd800 && c <= 0xdfff))
        fail("invalid");
    }
    if (c > 65535) {
      c -= 65536;
      out += char16_t(0xd800 + (c >> 10));
      out += char16_t(0xdc00 + (c & 1023));
    } else
      out += char16_t(c);
  }
  return out;
}
inline std::string narrow(const std::u16string &s) {
  std::string out;
  for (size_t i = 0; i < s.size(); i++) {
    uint32_t c = s[i];
    if (c >= 0xd800 && c <= 0xdbff && i + 1 < s.size() && s[i + 1] >= 0xdc00 &&
        s[i + 1] <= 0xdfff) {
      c = 0x10000 + ((c - 0xd800) << 10) + (s[++i] - 0xdc00);
    }
    if (c >= 0xd800 && c <= 0xdfff)
      c = 0xfffd;
    utf8(out, c);
  }
  return out;
}
struct Json {
  enum Type { Null, Bool, Number, String, Array, Object } type = Null;
  bool boolean = false;
  double number = 0;
  std::u16string string;
  std::vector<Json> values;
  std::vector<std::u16string> keys;
  const Json &get(const std::u16string &k) const {
    static const Json empty;
    for (size_t i = 0; i < keys.size(); i++)
      if (keys[i] == k)
        return values[i];
    return empty;
  }
  bool has(const std::u16string &k) const {
    return std::find(keys.begin(), keys.end(), k) != keys.end();
  }
  void put(std::u16string k, Json v) {
    for (size_t i = 0; i < keys.size(); i++)
      if (keys[i] == k) {
        values[i] = std::move(v);
        return;
      }
    keys.push_back(std::move(k));
    values.push_back(std::move(v));
  }
  bool is(const char *s) const {
    return type == String && string == u16(s);
  }
  bool truth() const {
    return type != Null && (type != Bool || boolean) &&
           (type != Number || (number != 0 && !std::isnan(number))) &&
           (type != String || !string.empty());
  }
};
struct Parser {
  const std::string &bytes;
  size_t at = 0, nodes = 0;
  size_t maxDepth = 64, maxNodes = 600128;
  void ws() {
    while (at < bytes.size() &&
           (bytes[at] == ' ' || bytes[at] == '\t' || bytes[at] == '\r' || bytes[at] == '\n'))
      at++;
  }
  char take() {
    if (at == bytes.size())
      fail("invalid");
    return bytes[at++];
  }
  unsigned hex() {
    unsigned n = 0;
    for (int i = 0; i < 4; i++) {
      char c = take();
      n <<= 4;
      if (c >= '0' && c <= '9')
        n += c - '0';
      else if (c >= 'a' && c <= 'f')
        n += c - 'a' + 10;
      else if (c >= 'A' && c <= 'F')
        n += c - 'A' + 10;
      else
        fail("invalid");
    }
    return n;
  }
  std::u16string str() {
    if (take() != '"')
      fail("invalid");
    std::u16string out;
    std::string run;
    auto flush = [&] {
      out += u16(run);
      run.clear();
    };
    while (true) {
      unsigned char c = take();
      if (c == '"') {
        flush();
        return out;
      }
      if (c < 32)
        fail("invalid");
      if (c != '\\') {
        run += char(c);
        continue;
      }
      flush();
      switch (take()) {
      case '"':
        out += u'"';
        break;
      case '\\':
        out += u'\\';
        break;
      case '/':
        out += u'/';
        break;
      case 'b':
        out += u'\b';
        break;
      case 'f':
        out += u'\f';
        break;
      case 'n':
        out += u'\n';
        break;
      case 'r':
        out += u'\r';
        break;
      case 't':
        out += u'\t';
        break;
      case 'u':
        out += char16_t(hex());
        break;
      default:
        fail("invalid");
      }
    }
  }
  Json value(size_t depth = 0) {
    if (depth > maxDepth || ++nodes > maxNodes)
      fail("invalid");
    ws();
    if (at == bytes.size())
      fail("invalid");
    char c = bytes[at];
    Json v;
    if (c == '"') {
      v.type = Json::String;
      v.string = str();
      return v;
    }
    if (c == '[' || c == '{') {
      at++;
      bool obj = c == '{';
      v.type = obj ? Json::Object : Json::Array;
      ws();
      if (at < bytes.size() && bytes[at] == (obj ? '}' : ']')) {
        at++;
        return v;
      }
      std::map<std::u16string, size_t> positions;
      while (true) {
        ws();
        std::u16string key;
        if (obj) {
          key = str();
          ws();
          if (take() != ':')
            fail("invalid");
        }
        auto ch = value(depth + 1);
        if (obj) {
          auto found = positions.emplace(key, v.values.size());
          if (found.second) {
            v.keys.push_back(std::move(key));
            v.values.push_back(std::move(ch));
          } else
            v.values[found.first->second] = std::move(ch);
        } else
          v.values.push_back(std::move(ch));
        ws();
        char end = take();
        if (end == (obj ? '}' : ']'))
          return v;
        if (end != ',')
          fail("invalid");
      }
    }
    for (auto token : {"null", "true", "false"}) {
      std::string t = token;
      if (bytes.compare(at, t.size(), t) == 0) {
        at += t.size();
        if (t != "null") {
          v.type = Json::Bool;
          v.boolean = t == "true";
        }
        return v;
      }
    }
    size_t start = at;
    if (bytes[at] == '-')
      at++;
    if (at == bytes.size())
      fail("invalid");
    if (bytes[at] == '0')
      at++;
    else {
      if (bytes[at] < '1' || bytes[at] > '9')
        fail("invalid");
      while (at < bytes.size() && bytes[at] >= '0' && bytes[at] <= '9')
        at++;
    }
    if (at < bytes.size() && bytes[at] == '.') {
      at++;
      size_t n = at;
      while (at < bytes.size() && bytes[at] >= '0' && bytes[at] <= '9')
        at++;
      if (at == n)
        fail("invalid");
    }
    if (at < bytes.size() && (bytes[at] == 'e' || bytes[at] == 'E')) {
      at++;
      if (at < bytes.size() && (bytes[at] == '+' || bytes[at] == '-'))
        at++;
      size_t n = at;
      while (at < bytes.size() && bytes[at] >= '0' && bytes[at] <= '9')
        at++;
      if (at == n)
        fail("invalid");
    }
    v.type = Json::Number;
    auto part = bytes.substr(start, at - start);
    auto r = std::from_chars(part.data(), part.data() + part.size(), v.number);
    if (r.ec == std::errc::result_out_of_range) { // underflow must behave like JSON.parse; overflow
                                                  // is rejected by tree validation.
      // strtod is only used on out-of-range magnitudes; decimal syntax was checked above.
      struct CLocale {
        locale_t value = newlocale(LC_NUMERIC_MASK, "C", nullptr);
        ~CLocale() {
          if (value)
            freelocale(value);
        }
      };
      static CLocale cLocale;
      if (!cLocale.value)
        fail("invalid");
      v.number = strtod_l(part.c_str(), nullptr, cLocale.value);
    } else if (r.ec != std::errc())
      fail("invalid");
    return v;
  }
  Json parse() {
    if (bytes.size() >= 3 && bytes.compare(0, 3, "\xef\xbb\xbf") == 0)
      at = 3;
    auto v = value();
    ws();
    if (at != bytes.size())
      fail("invalid");
    return v;
  }
};
inline std::string numberText(double n) {
  if (!std::isfinite(n))
    return "null";
  if (n == 0)
    return "0";
  char buffer[64];
  auto r = std::to_chars(buffer, buffer + 64, n);
  if (r.ec != std::errc())
    fail("invalid");
  std::string s(buffer, r.ptr), sign;
  if (s[0] == '-') {
    sign = "-";
    s.erase(0, 1);
  }
  int exponent = 0;
  auto ep = s.find('e');
  if (ep != std::string::npos) {
    exponent = std::stoi(s.substr(ep + 1));
    s.resize(ep);
  }
  auto dot = s.find('.');
  int point = (dot == std::string::npos ? int(s.size()) : int(dot)) + exponent;
  if (dot != std::string::npos)
    s.erase(dot, 1);
  while (s.size() > 1 && s.back() == '0')
    s.pop_back();
  if (point > 0 && point <= 21) {
    if (size_t(point) >= s.size())
      s.append(point - s.size(), '0');
    else
      s.insert(point, 1, '.');
    return sign + s;
  }
  if (point <= 0 && point > -6)
    return sign + "0." + std::string(-point, '0') + s;
  std::string m = s.substr(0, 1);
  if (s.size() > 1)
    m += '.' + s.substr(1);
  int e = point - 1;
  return sign + m + "e" + (e >= 0 ? "+" : "") + std::to_string(e);
}
inline std::string quote(const std::u16string &s) {
  std::string out = "\"";
  const char *hex = "0123456789abcdef";
  for (size_t i = 0; i < s.size(); i++) {
    uint32_t c = s[i];
    if (c == '"' || c == '\\') {
      out += '\\';
      out += char(c);
    } else if (c == 8)
      out += "\\b";
    else if (c == 9)
      out += "\\t";
    else if (c == 10)
      out += "\\n";
    else if (c == 12)
      out += "\\f";
    else if (c == 13)
      out += "\\r";
    else if (c < 32 ||
             (c >= 0xd800 && c <= 0xdfff &&
              !(c <= 0xdbff && i + 1 < s.size() && s[i + 1] >= 0xdc00 && s[i + 1] <= 0xdfff))) {
      out += "\\u";
      for (int j = 12; j >= 0; j -= 4)
        out += hex[(c >> j) & 15];
    } else {
      if (c >= 0xd800 && c <= 0xdbff) {
        uint32_t lo = s[++i];
        c = 0x10000 + ((c - 0xd800) << 10) + (lo - 0xdc00);
      }
      utf8(out, c);
    }
  }
  return out + '"';
}
inline uint64_t indexKey(const std::u16string &s) {
  if (s.empty() || s.size() > 10 || (s.size() > 1 && s[0] == '0'))
    return UINT64_MAX;
  uint64_t n = 0;
  for (char16_t c : s) {
    if (c < '0' || c > '9')
      return UINT64_MAX;
    n = n * 10 + c - '0';
  }
  return n < 4294967295ULL ? n : UINT64_MAX;
}
inline std::string stringify(const Json &v) {
  switch (v.type) {
  case Json::Null:
    return "null";
  case Json::Bool:
    return v.boolean ? "true" : "false";
  case Json::Number:
    return numberText(v.number);
  case Json::String:
    return quote(v.string);
  default:
    break;
  }
  bool obj = v.type == Json::Object;
  std::string out = obj ? "{" : "[";
  std::vector<size_t> order(v.values.size());
  for (size_t i = 0; i < order.size(); i++)
    order[i] = i;
  if (obj)
    std::stable_sort(order.begin(), order.end(),
                     [&](size_t a, size_t b) { return indexKey(v.keys[a]) < indexKey(v.keys[b]); });
  for (size_t j = 0; j < order.size(); j++) {
    auto i = order[j];
    if (j)
      out += ',';
    if (obj)
      out += quote(v.keys[i]) + ':';
    out += stringify(v.values[i]);
  }
  return out + (obj ? "}" : "]");
}
} // namespace vy::web

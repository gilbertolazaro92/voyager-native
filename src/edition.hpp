#pragma once
// 1.8.2 · edition.js / save_file.js (saveAge) verbatim — proveniencia: tag público
// v1.8.2, commit 2ddc71929c8f1a81d9c3ec7465a0da4721002e5c, árbol verificado
// 796/796 sha256 contra reference/BASE-182-DELTA-252.json.
// Sin orden alfabético ni floats. Orden canónico: 0.x.y < pre-1.0[.n] < 1.0.0-alpha.n < 1.0.0.
#include <array>
#include <optional>
#include <regex>
#include <string>
namespace vy {
using EditionKey = std::array<long long, 5>;
// editionKey(s): null si no es una edición reconocida (JS: string ≤ 20 chars,
// sin espacios al principio/final; pre-1.0[.n]; 1.0.0-alpha.n; o x.y.z plano).
inline std::optional<EditionKey> editionKey(const std::string &s) {
  if (s.size() > 20)
    return {};
  if (!s.empty()) {
    static const std::string ws = " \t\n\r\v\f";
    if (ws.find(s.front()) != std::string::npos || ws.find(s.back()) != std::string::npos)
      return {}; // s.trim() !== s en el original
  }
  static const std::regex pre(R"(^pre-1\.0(\.([1-9][0-9]{0,5}))?$)");
  static const std::regex alpha(R"(^1\.0\.0-alpha\.([1-9][0-9]{0,5})$)");
  static const std::regex base(R"(^(0|[1-9][0-9]{0,5})(\.(0|[1-9][0-9]{0,5})){2}$)");
  std::smatch m;
  if (std::regex_match(s, m, pre))
    return EditionKey{1, 0, 0, 0, m[2].matched ? std::stoll(m[2].str()) : 0};
  if (std::regex_match(s, m, alpha))
    return EditionKey{1, 0, 0, 1, std::stoll(m[1].str())};
  if (!std::regex_match(s, base))
    return {};
  size_t at = 0;
  EditionKey k{};
  for (int i = 0; i < 3; i++) {
    size_t dot = s.find('.', at);
    if (i < 2 && dot == std::string::npos)
      return {};
    std::string part = s.substr(at, dot == std::string::npos ? dot : dot - at);
    if (part.empty() || part[0] == '0' && part.size() > 1)
      return {};
    k[i] = std::stoll(part);
    if (dot == std::string::npos)
      break;
    at = dot + 1;
  }
  k[3] = 2;
  k[4] = 0;
  return k;
}
// orderEditions(a, b): Math.sign-style; null (nullopt) si alguna no parsea.
inline std::optional<int> orderEditions(const std::string &a, const std::string &b) {
  auto x = editionKey(a), y = editionKey(b);
  if (!x || !y)
    return {};
  for (int i = 0; i < 5; i++)
    if ((*x)[i] != (*y)[i])
      return (*x)[i] < (*y)[i] ? -1 : 1;
  return 0;
}
enum class EditionAge { Same, Old, Future, Invalid };
// saveAge(r, now): bornIn = createdWith ?? version; writer = version.
// v==null cuenta como -1 (anterior a todo), nunca como inválido.
inline EditionAge saveAge(const std::optional<std::string> &createdWith,
                          const std::optional<std::string> &writer, const std::string &now) {
  auto origin = createdWith ? createdWith : writer; // bornIn
  auto cmp = [&](const std::optional<std::string> &v) -> std::optional<int> {
    if (!v)
      return -1;
    return orderEditions(*v, now);
  };
  auto a = cmp(origin), b = cmp(writer);
  if (!a || !b)
    return EditionAge::Invalid;
  if (*a == 1 || *b == 1)
    return EditionAge::Future;
  return (*a == -1 || *b == -1) ? EditionAge::Old : EditionAge::Same;
}
} // namespace vy

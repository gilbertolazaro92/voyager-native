#include "../src/web_save.hpp"
#include <fstream>
#include <iostream>
#include <sstream>
using namespace vy::web;
int checks = 0;
void check(bool b, const std::string &m) {
  checks++;
  if (!b)
    throw std::runtime_error(m);
}
std::string unhex(const std::string &s) {
  std::string b;
  for (size_t i = 0; i < s.size(); i += 2)
    b += char(std::stoi(s.substr(i, 2), nullptr, 16));
  return b;
}
int main() {
  try {
    std::ifstream ed("reference/web-editions-golden.tsv");
    check(bool(ed), "edition fixtures");
    std::string line;
    while (std::getline(ed, line)) {
      std::istringstream row(line);
      std::string a, b, out;
      std::getline(row, a, '\t');
      std::getline(row, b, '\t');
      std::getline(row, out);
      int expected = out == "null" ? 2 : std::stoi(out);
      check(compare(stringValue(unhex(a)), stringValue(unhex(b))) == expected,
            "edition order " + unhex(a) + " vs " + unhex(b));
    }
    std::ifstream input("reference/web-contract-golden.tsv");
    check(bool(input), "contract fixtures");
    int different = 0;
    while (std::getline(input, line)) {
      std::istringstream row(line);
      std::string name, expected, now, raw;
      std::getline(row, name, '\t');
      std::getline(row, expected, '\t');
      std::getline(row, now, '\t');
      std::getline(row, raw);
      std::string result = "ok";
      try {
        auto r = inspect(unhex(raw), unhex(now));
        check(r.count >= 1 && r.count <= 3, "valid inspection count");
      } catch (const std::exception &e) {
        result = e.what();
      }
      if (result != expected) {
        std::cerr << name << ": expected " << expected << " got " << result << '\n';
        different++;
      }
      checks++;
    }
    check(!different, "Differential web contract mismatch count " + std::to_string(different));
    std::ifstream limits("reference/web-limits-golden.tsv");
    check(bool(limits), "node bound recipes");
    size_t count;
    std::string expected;
    while (limits >> count >> expected) {
      std::string raw =
          R"({"game":"Voyager/save-bank","format":1,"exportedWith":"1.6.7","saves":[{"seed":12345,"player":{},"ship":{},"extra":[)";
      for (size_t i = 0; i < count; i++) {
        if (i)
          raw += ',';
        raw += "null";
      }
      raw += R"(]}],"crc32":""})";
      std::string got = "ok";
      try {
        inspect(raw);
      } catch (const std::exception &e) {
        got = e.what();
      }
      check(got == expected, "600k node bound vs original");
    }
    // A large object exercises bounded lookup, without quadratic duplicate-key insertion.
    std::string many = "{";
    for (int i = 0; i < 30000; i++) {
      if (i)
        many += ',';
      many += '"' + std::to_string(i) + '"' + ":0";
    }
    many += "}";
    check(Parser{many}.parse().values.size() == 30000, "large object keys");
    for (int i = 0; i < 300; i++) {
      std::string s(size_t(i % 70), '[');
      s += "0";
      for (int j = 0; j < i % 70; j++)
        s += ']';
      try {
        auto j = Parser{s}.parse();
        check(i % 70 <= 64, "deep parse accepted bound");
        (void)j;
      } catch (const std::exception &e) {
        check(i % 70 > 64, "deep parse rejected unexpected");
      }
    }
    std::ifstream validFile("reference/web-save-valid.json");
    std::string valid((std::istreambuf_iterator<char>(validFile)), {});
    check(inspect(valid).ages == std::vector<std::string>{"same"}, "origin/writer current");
    // Mutate untrusted input without assuming it will validate; parsing must remain bounded and
    // safe.
    for (size_t i = 0; i < valid.size(); i++) {
      try {
        inspect(valid.substr(0, i));
      } catch (const std::exception &) {
      }
      checks++;
    }
    uint32_t random = 12345;
    for (int trial = 0; trial < 600; trial++) {
      auto sample = valid;
      for (int k = 0; k < 4; k++) {
        random = random * 1664525u + 1013904223u;
        size_t at = random % sample.size();
        random = random * 1664525u + 1013904223u;
        sample[at] = char(random >> 24);
      }
      try {
        inspect(sample);
      } catch (const std::exception &) {
      }
      checks++;
    }
    auto large = valid;
    large.insert(large.size() - 1,
                 ",\"padding\":\"" + std::string(MAX_WEB_SAVE - valid.size() - 13, 'a') + "\"");
    check(large.size() == MAX_WEB_SAVE, "exact size fixture");
    check(inspect(large).count == 1, "8 MiB exact boundary accepts ignored envelope string");
    check(crc32("123456789") == "cbf43926", "CRC32 known vector");
    check(diagnostic("{}", true).find("invalido") != std::string::npos, "Spanish invalid message");
    bool rejected = false;
    try {
      inspect(std::string(MAX_WEB_SAVE + 1, ' '));
    } catch (const std::exception &e) {
      rejected = std::string(e.what()) == "large";
    }
    check(rejected, "8 MiB bound");
    // Raw invalid UTF8 rejected before checksum, and parser is stack/node bounded.
    for (auto s : {std::string("{\"x\":\"\xc0\xaf\"}"), std::string("{\"x\":\"\xed\xa0\x80\"}"),
                   std::string(10000, '[')}) {
      bool bad = false;
      try {
        Parser{s}.parse();
      } catch (...) {
        bad = true;
      }
      check(bad, "invalid encoding/deep parser bounded");
    }
    std::cout << "PASS " << checks << " web contract/edition checks, " << sizeof(void *) * 8
              << "-bit; unmodified 1.6.7 differential fixtures. Data validation only; NO playable "
                 "conversion.\n";
    return 0;
  } catch (const std::exception &e) {
    std::cerr << "Web save test: " << e.what() << '\n';
    return 1;
  }
}

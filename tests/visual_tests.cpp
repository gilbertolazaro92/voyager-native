#include "../src/strata.hpp"
#include <iostream>
using namespace vy;
int main() {
  try {
    World w;
    w.load("assets/world.bin");
    Strata s;
    s.load(w, "assets/terrain-fields.bin");
    std::ifstream in("reference/terrain-golden.bin", std::ios::binary);
    char magic[4];
    in.read(magic, 4);
    if (std::memcmp(magic, "VYG2", 4))
      throw std::runtime_error("Missing visual golden");
    int n = int(readU32(in)), last = 0;
    size_t pixels = 0, different = 0, alphaDiff = 0;
    int maxDiff = 0;
    for (int k = 0; k < n; k++) {
      int detail = int(readU32(in)), cx = int(readU32(in)), cy = int(readU32(in)),
          changed = int(readU32(in)), width = int(readU32(in)), height = int(readU32(in));
      std::vector<uint8_t> expected(size_t(width) * height * 4);
      in.read((char *)expected.data(), expected.size());
      if (changed && !last) {
        for (int y = 147; y < 152; y++) {
          w.mine(183, y);
          s.edit(183, y);
        }
        last = 1;
      }
      auto actual = s.bake(cx, cy, detail);
      if (actual.data.size() != expected.size())
        throw std::runtime_error("Bad page size");
      size_t bad = 0;
      for (size_t i = 0; i < expected.size(); i += 4) {
        pixels++;
        if (actual.data[i + 3] != expected[i + 3]) {
          alphaDiff++;
          bad++;
          continue;
        }
        if (!expected[i + 3])
          continue;
        int tolerance = expected[i + 3] == 255 ? 0 : std::max(2, 255 / int(expected[i + 3]));
        for (int j = 0; j < 3; j++) {
          int diff = std::abs(int(actual.data[i + j]) - expected[i + j]);
          maxDiff = std::max(diff, maxDiff);
          if (diff > tolerance) {
            different++;
            bad++;
            break;
          }
        }
      }
      if (bad)
        std::cerr << "PAGE " << cx << "," << cy << " detail=" << detail << " changed=" << changed
                  << " bad=" << bad << "\n";
    }
    std::cout << "Original Strata: " << n << " pages, " << pixels
              << " pixels; opaque RGB mismatches=" << different
              << ", alpha mismatches=" << alphaDiff << ", maximum channel difference=" << maxDiff
              << "\n";
    if (different || alphaDiff)
      return 1;
    std::cout << "PASS native geology including mined edits, three detail levels and caves.\n";
    return 0;
  } catch (const std::exception &e) {
    std::cerr << e.what() << '\n';
    return 1;
  }
}

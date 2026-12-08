#include "../reference/startup-compositor-0.11.hpp"
#include "../src/startup_canvas.hpp"
#include <iostream>
using namespace vy;
uint32_t seed = 0x1267;
uint32_t next() {
  seed ^= seed << 13;
  seed ^= seed >> 17;
  seed ^= seed << 5;
  return seed;
}
int main() {
  try {
    startup::Canvas a(64, 48);
    startup_baseline::Canvas b(64, 48);
    for (int n = 0; n < 1000000; ++n) {
      size_t k = (next() % (64 * 48)) * 4;
      int x = int(k / 4) % 64, y = int(k / 4) / 64;
      for (int j = 0; j < 4; ++j)
        a.r.data[k + j] = b.r.data[k + j] = uint8_t(next());
      if (n % 3 == 0)
        a.r.data[k + 3] = b.r.data[k + 3] = 255;
      RGB col{uint8_t(next()), uint8_t(next()), uint8_t(next())};
      double alpha = n % 2 ? (next() % 256) / 255. : double(next()) / 4294967295.;
      a.pixel(x, y, col, alpha);
      b.pixel(x, y, col, alpha);
      for (int j = 0; j < 4; ++j)
        if (a.r.data[k + j] != b.r.data[k + j])
          throw std::runtime_error("blend difference");
    }
    for (int n = 0; n < 2000; ++n) {
      int x = int(next() % 160) - 80, y = int(next() % 140) - 70, w = int(next() % 180) - 50,
          h = int(next() % 160) - 50;
      a.alpha = b.alpha = (n % 4 == 0 ? 1 : (next() % 256) / 255.);
      if (n % 2) {
        RGB col{uint8_t(next()), uint8_t(next()), uint8_t(next())};
        double frac = n % 3 ? 0 : .37;
        a.rect(x + frac, y + frac, w, h, col);
        b.rect(x + frac, y + frac, w, h, col);
      } else {
        Raster img(13, 17);
        for (auto &v : img.data)
          v = uint8_t(next());
        for (size_t k = 3; k < img.data.size(); k += 4)
          if (k % 5 == 0)
            img.data[k] = (k % 3 == 0 ? 0 : 255);
        a.image(img, x, y, w, h);
        b.image(img, x, y, w, h);
      }
      if (a.r.data != b.r.data)
        throw std::runtime_error("raster difference");
    }
    std::cout << "PASS 1000000 blends + 2000 clipped/scaled/fractional raster operations, exact "
                 "RGBA vs 0.11, "
              << sizeof(void *) * 8 << "-bit.\n";
  } catch (const std::exception &e) {
    std::cerr << e.what() << '\n';
    return 1;
  }
}

#pragma once
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <string>
#include <vector>
namespace vy::startup {
// foley_bank.js windPass, deterministic xorshift and the same four one-pole filters.
inline std::vector<float> windSamples() {
  constexpr int rate = 22050, n = 41895;
  uint32_t seed = 16777619;
  for (char c : std::string("brisa:hoja"))
    seed = (seed ^ uint8_t(c)) * 16777619u;
  auto noise = [&]() {
    seed ^= seed << 13;
    seed ^= seed >> 17;
    seed ^= seed << 5;
    return double(seed) / 2147483648. - 1;
  };
  auto coef = [](double f) { return 1 - std::exp(-6.283185307179586 * f / rate); };
  double hp1 = coef(420), hp2 = coef(280), lp1 = coef(1840), lp2 = coef(1500), x = 0, y = 0, z = 0,
         air = 0;
  auto smooth = [](double v) { return v * v * (3 - 2 * v); };
  std::vector<float> pcm(n);
  for (int j = 1; j < n - 1; j++) {
    double w = noise();
    x += hp1 * (w - x);
    double h = w - x;
    y += hp2 * (h - y);
    z += lp1 * (h - y - z);
    air += lp2 * (z - air);
    double u = double(j) / (n - 1), rise = std::min(1., u / .41),
           fall = std::min(1., (1 - u) / .59);
    pcm[j] = float(air * .46 * smooth(rise) * smooth(fall));
  }
  return pcm;
}
} // namespace vy::startup

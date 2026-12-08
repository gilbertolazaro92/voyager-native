#pragma once
#include "startup_canvas.hpp"
#include "water.hpp"
namespace vy::lava {
inline Raster atlas() {
  Raster image(128, 144);
  auto rect = [&](int x, int y, int w, int h, const char *c) {
    image.rect(x, y, w, h, startup::rgb(c));
  };
  for (int f = 0; f < 4; ++f) {
    int y0 = f * 36;
    auto span = [&](int x, int y, int n, const char *c) {
      int u = wrapi(x, 128);
      rect(u, y0 + y, std::min(n, 128 - u), 1, c);
      if (u + n > 128)
        rect(0, y0 + y, u + n - 128, 1, c);
    };
    rect(0, y0, 128, 32, "#c64b30");
    for (int j = 0; j < 17; ++j) {
      int x = (j * 37 + 11) % 128, y = (j * 13 + 3) % 27, k = 6 + (j * 5) % 11;
      span(x + 2, y, k - 2, "#b34131");
      span(x, y + 1, k + 2, "#a93f33");
      span(x + 3, y + 2, k - 1, "#ba4731");
      span(x - 6, y + 3, 5 + j % 5, "#de5930");
      span(x - 9, y + 4, 4, "#e66933");
      if ((j + f) % 5 < 2)
        span(x - 3, y + 3, 3, "#ef7739");
    }
    span(0, 32, 128, "#ffc261");
    span(0, 33, 128, "#ff923c");
    span(0, 34, 128, "#f47733");
    span(0, 35, 128, "#df5c30");
    for (auto q : std::vector<std::pair<int, int>>{
             {3, 12}, {21, 4}, {38, 17}, {67, 7}, {91, 14}, {112, 5}}) {
      auto [x, n] = q;
      int d = (x + f) % 6 < 2 ? 1 : 0;
      span(x - 1, 32, n + 3, "#de6f37");
      span(x + 1, 32, n - 1, "#9b4938");
      span(x, 33, n, "#743c36");
      span(x + 2, 34, n - 3, "#ae4731");
      span(x + n + 3, 33, 3 + d, "#ffb44e");
      span(x + n + 5 + d, 34, 3, "#ffa544");
    }
  }
  return image;
}
// Pixel centres and piecewise stops reproduce the radial stamp structure; gradient raster is a
// native adaptation.
inline Raster glow() {
  Raster r(64, 64);
  double stops[4] = {0, .42, .78, 1}, alpha[4] = {.32, .21, .055, 0};
  int colors[4][3] = {{255, 155, 77}, {255, 134, 62}, {250, 106, 47}, {250, 106, 47}};
  for (int y = 0; y < 64; ++y)
    for (int x = 0; x < 64; ++x) {
      double t = std::hypot(x + .5 - 32, y + .5 - 32) / 32;
      if (t >= 1)
        continue;
      int j = t < .42 ? 0 : t < .78 ? 1 : 2;
      double u = (t - stops[j]) / (stops[j + 1] - stops[j]);
      auto *p = &r.data[(y * 64 + x) * 4];
      for (int c = 0; c < 3; ++c)
        p[c] = jr(colors[j][c] + (colors[j + 1][c] - colors[j][c]) * u);
      p[3] = jr(255 * (alpha[j] + (alpha[j + 1] - alpha[j]) * u));
    }
  return r;
}
template <class Emit>
void draw(const water::Flow &f, double cx, double cy, double width, double height, double time,
          Emit emit) {
  int frame = wrapi(int(std::floor(time * 1.6)), 4) * 36;
  for (int y = std::max(0, int(std::floor(cy / 16)));
       y < std::min(f.h, int(std::ceil((cy + height) / 16))); ++y) {
    if (!f.rows[y])
      continue;
    int bot = jr((y + 1) * 16 - cy);
    for (int i = int(std::floor(cx / 16)); i < int(std::ceil((cx + width) / 16)); ++i) {
      int col = wrapi(i, f.w), k = y * f.w + col, n = f.at(k);
      if (!n)
        continue;
      int px = jr(i * 16 - cx), py = bot - n, sx = (col * 16) % 128;
      emit(sx, frame + (y & 1) * 16 + 16 - n, 16, n, px, py, 16, n);
      if (n < 16 || !f.at(k - f.w)) {
        int lip = std::min(4, n);
        emit(sx, frame + 32, 16, lip, px, py, 16, lip);
      }
    }
  }
}
template <class Emit>
void drawGlow(const water::Flow &f, double cx, double cy, double width, double height, double light,
              double visibility, Emit emit) {
  if (light >= .44 || visibility <= 0)
    return;
  double strength = std::min(1., (.44 - light) / .39) * .33 * visibility;
  for (int y = std::max(0, int(std::floor((cy - 32) / 16)));
       y < std::min(f.h, int(std::ceil((cy + height + 32) / 16))); ++y) {
    if (!f.rows[y])
      continue;
    for (int i = int(std::floor((cx - 32) / 16)); i < int(std::ceil((cx + width + 32) / 16)); ++i) {
      int k = y * f.w + wrapi(i, f.w), n = f.at(k);
      if (!n || (n == 16 && f.at(k - f.w)))
        continue;
      int x = jr((i + .5) * 16 - cx), z = jr((y + 1) * 16 - n + 2 - cy);
      if (x + 32 <= 0 || x - 32 >= width || z + 32 <= 0 || z - 32 >= height)
        continue;
      emit(x - 32, z - 32, strength * (.35 + .65 * n / 16));
    }
  }
}
} // namespace vy::lava

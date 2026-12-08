#pragma once
#include "eva_art.hpp"
#include "ship_access.hpp"
#include "ship_art.hpp"
#include "ship_cabin_data.hpp"
namespace vy::ship {
// Default-livery ground-access compositor. No flight or full cabin simulation.
struct CabinPose {
  double time = 0, hatch = 1, pilot = 0;
  bool inDoor = false, leaving = false, lights = false;
};
inline CabinPose accessCabinPose(const Access &s) {
  return {s.clock,
          s.hatch,
          s.pilot,
          s.phase == "closing" || (s.phase == "opening" && s.elapsed > .22),
          s.phase == "opening",
          s.aboard()};
}
struct CabinLayer {
  Raster image;
  int x = 0, y = 0;
};
inline const std::array<CabinLayer, 12> &cabinLayers() {
  static const auto layers = []() {
    std::array<CabinLayer, 12> out;
    const unsigned char *data[] = {
        cabin_data::base0,       cabin_data::base1,       cabin_data::canopyBack,
        cabin_data::canopyFront, cabin_data::hatchBack,   cabin_data::hatchInterior,
        cabin_data::leaf,        cabin_data::hatchFront0, cabin_data::hatchFront1,
        cabin_data::bays,        cabin_data::glassMask,   cabin_data::doorMask};
    const size_t sizes[] = {sizeof(cabin_data::base0),       sizeof(cabin_data::base1),
                            sizeof(cabin_data::canopyBack),  sizeof(cabin_data::canopyFront),
                            sizeof(cabin_data::hatchBack),   sizeof(cabin_data::hatchInterior),
                            sizeof(cabin_data::leaf),        sizeof(cabin_data::hatchFront0),
                            sizeof(cabin_data::hatchFront1), sizeof(cabin_data::bays),
                            sizeof(cabin_data::glassMask),   sizeof(cabin_data::doorMask)};
    for (int i = 0; i < 12; i++) {
      Raster full(258, 177);
      uLongf n = full.data.size();
      if (uncompress(full.data.data(), &n, data[i], sizes[i]) != Z_OK || n != full.data.size())
        throw std::runtime_error("Invalid compiled cabin layer");
      int x0 = 258, y0 = 177, x1 = 0, y1 = 0;
      for (int y = 0; y < 177; y++)
        for (int x = 0; x < 258; x++)
          if (full.data[(y * 258 + x) * 4 + 3]) {
            x0 = std::min(x0, x);
            y0 = std::min(y0, y);
            x1 = std::max(x1, x + 1);
            y1 = std::max(y1, y + 1);
          }
      if (x1 <= x0 || y1 <= y0)
        throw std::runtime_error("Empty cabin layer");
      out[i].x = x0;
      out[i].y = y0;
      out[i].image = Raster(x1 - x0, y1 - y0);
      for (int y = y0; y < y1; y++)
        std::copy_n(full.data.data() + (y * 258 + x0) * 4, (x1 - x0) * 4,
                    out[i].image.data.data() + ((y - y0) * (x1 - x0)) * 4);
    }
    return out;
  }();
  return layers;
}
inline double maskAt(const CabinLayer &m, int x, int y) {
  x -= m.x;
  y -= m.y;
  return x < 0 || y < 0 || x >= m.image.w || y >= m.image.h
             ? 0
             : m.image.data[(size_t(y) * m.image.w + x) * 4 + 3] / 255.;
}
inline void cabinBlit(startup::Canvas &dst, const Raster &src, int x, int y, double opacity = 1,
                      const CabinLayer *mask = nullptr) {
  for (int sy = std::max(0, -y); sy < std::min(src.h, dst.r.h - y); sy++)
    for (int sx = std::max(0, -x); sx < std::min(src.w, dst.r.w - x); sx++) {
      size_t i = (size_t(sy) * src.w + sx) * 4;
      int alpha = src.data[i + 3];
      if (!alpha)
        continue;
      double a = alpha / 255. * opacity;
      if (mask)
        a *= maskAt(*mask, x + sx, y + sy);
      if (a > 0)
        dst.pixel(x + sx, y + sy, {src.data[i], src.data[i + 1], src.data[i + 2]}, a);
    }
}
struct CabinCompositor {
  startup::Canvas frame{258, 177};
  std::vector<uint8_t> lastPilot, lastDoor;
  int lastDy = 1000;
  bool have = false, lastBlink = false, lastLeaving = false, lastLights = false,
       lastIndicator = false, lastBays = true;
  double lastAlpha = -1;
  uint64_t revision = 0;
  const Raster &get(const CabinPose &o, bool showBays = true) {
    if (!std::isfinite(o.time) || !std::isfinite(o.hatch) || !std::isfinite(o.pilot) ||
        o.hatch < 0 || o.hatch > 1 || o.pilot < 0 || o.pilot > 1)
      throw std::runtime_error("Invalid dry cabin pose");
    const auto &layers = cabinLayers();
    int dy = -jr(o.hatch * 58);
    bool blink = std::sin(o.time * 2.75) > .65, indicator = o.hatch > .93 || o.hatch < .04;
    eva::Pose ev;
    ev.time = o.time;
    Raster pilot, door;
    if (o.pilot > .015)
      pilot = eva::scaled(ev, .62);
    if (o.inDoor) {
      ev.crouch = .4;
      ev.direction = o.leaving ? -1 : 1;
      door = eva::scaled(ev, .77);
    }
    double alpha = o.pilot > .015 ? o.pilot : 0;
    if (have && lastDy == dy && lastBlink == blink && lastIndicator == indicator &&
        lastLeaving == o.leaving && lastLights == o.lights && lastBays == showBays && lastAlpha == alpha &&
        lastPilot == pilot.data && lastDoor == door.data)
      return frame.r;
    std::fill(frame.r.data.begin(), frame.r.data.end(), 0);
    auto layer = [&](int i, int shift = 0, const CabinLayer *mask = nullptr) {
      auto &l = layers[i];
      cabinBlit(frame, l.image, l.x, l.y + shift, 1, mask);
    };
    layer(blink ? 1 : 0);
    layer(2);
    if (alpha > 0) {
      cabinBlit(frame, pilot, 126 + jr(39 - 42 * .62), 119 + jr(-44 - 73 * .62), alpha,
                &layers[10]);
      for (int y = 119 - 89; y < 119 - 89 + 31; y++)
        for (int x = 126 + 27; x < 126 + 27 + 36; x++)
          frame.pixel(x, y, startup::rgb("#3b7d8f"), alpha * .24 * maskAt(layers[10], x, y));
    }
    layer(3);
    layer(4);
    if (o.inDoor)
      cabinBlit(frame, door, 126 + jr(-38 - 42 * .77), 119 + jr(-24 - 73 * .77), 1, &layers[11]);
    layer(5);
    // Apply the aperture clip to EACH original leaf primitive, not to a flattened leaf.
    // Flattening first changes overlapping antialiased edge coverage when the leaf moves.
    for (auto &r : cabin_data::leafRects) {
      RGB color{uint8_t(r.rgb >> 16), uint8_t(r.rgb >> 8), uint8_t(r.rgb)};
      for (int y = std::max(0, 119 + r.y + dy); y < std::min(177, 119 + r.y + dy + r.h); y++)
        for (int x = std::max(0, 126 + r.x); x < std::min(258, 126 + r.x + r.w); x++)
          frame.pixel(x, y, color, maskAt(layers[11], x, y));
    }
    layer(indicator ? 8 : 7);
    if (o.lights) {
      frame.R(126 + 60, 119 - 33, 6, 2, K.amber);
      frame.R(126 + 61, 119 - 33, 3, 1, "#fff9e0");
      frame.R(126 - 65, 119 - 28, 4, 1, K.amber);
    }
    if (showBays) layer(9);
    lastBays = showBays;
    lastDy = dy;
    lastBlink = blink;
    lastIndicator = indicator;
    lastLeaving = o.leaving;
    lastLights = o.lights;
    lastAlpha = alpha;
    lastPilot = std::move(pilot.data);
    lastDoor = std::move(door.data);
    have = true;
    revision++;
    return frame.r;
  }
};
} // namespace vy::ship

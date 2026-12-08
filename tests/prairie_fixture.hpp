#pragma once
#include "../src/prairie_art.hpp"
#include <iostream>
#include <sstream>
#include <zlib.h>
using namespace vy;
using namespace vy::prairie;
int checks = 0;
std::string where;
void check(bool b, const std::string &s) {
  ++checks;
  if (!b)
    throw std::runtime_error(where + ": " + s);
}
void near(double a, double b, const std::string &s) {
  check((b == 1e100 && std::isinf(a) && a > 0) || (b == -999 && std::isnan(a)) ||
            (std::isfinite(a) && std::abs(a - b) < 2e-7),
        s + " got=" + std::to_string(a) + " expected=" + std::to_string(b));
}
std::string unzip(const char *path) {
  gzFile f = gzopen(path, "rb");
  check(f, path);
  std::string s;
  char b[32768];
  int n;
  while ((n = gzread(f, b, sizeof b)) > 0)
    s.append(b, n);
  check(n == 0 && gzclose(f) == Z_OK, "gzip");
  return s;
}
World fixture(int kind) {
  World w;
  w.seed = 0x854371abu + kind;
  w.cols = 128;
  w.rows = 64;
  w.tiles.resize(w.cols * w.rows);
  w.surface.resize(w.cols);
  for (int x = 0; x < w.cols; ++x) {
    int h = kind == 1   ? 40 - (x % 32 >= 16 ? 1 : 0)
            : kind == 2 ? 40 + (x % 32 >= 16 ? 3 : 0)
            : kind == 3 ? 40 - (x % 32 >= 16 ? 4 : 0)
                        : 40;
    w.surface[x] = h * 16;
    for (int y = h; y < w.rows; ++y)
      w.tiles[y * w.cols + x] = y == w.rows - 1 ? 9 : 1;
  }
  w.original = w.tiles;
  return w;
}
Animal readAnimal(std::istream &in) {
  Animal a;
  int young, hidden;
  double jaw;
  in >> a.side >> young >> a.u >> a.x >> a.y >> a.dir >> a.phase >> a.gait >> a.lift >> a.walk >>
      hidden >> a.mode >> a.task >> a.feed >> a.bite >> jaw;
  a.young = young;
  a.hidden = hidden;
  if (a.task == "-")
    a.task.clear();
  if (jaw != -999)
    a.jawTime = jaw;
  return a;
}
void animalEq(const Animal &a, const Animal &b) {
  check(a.side == b.side && a.young == b.young && a.dir == b.dir && a.hidden == b.hidden &&
            a.mode == b.mode && a.task == b.task,
        "animal discrete state " + a.mode + "/" + a.task + " vs " + b.mode + "/" + b.task);
  near(a.u, b.u, "u");
  near(a.x, b.x, "x");
  near(a.y, b.y, "y");
  near(a.phase, b.phase, "phase");
  near(a.gait, b.gait, "gait");
  near(a.lift, b.lift, "lift");
  near(a.walk, b.walk, "walk");
  near(a.feed, b.feed, "feed");
  near(a.bite, b.bite, "bite");
  check(bool(a.jawTime) == bool(b.jawTime), "jaw presence");
  if (b.jawTime)
    near(*a.jawTime, *b.jawTime, "jawTime");
}

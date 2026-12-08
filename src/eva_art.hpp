#pragma once
#include "startup_canvas.hpp"
// EVA-01 procedural model from eva_model.js 1.6.7; no atlas poses or JS runtime.
// Warm-water swim joints and shared optical/hand transform; no diagnostic rig overlay.
namespace vy::eva {
using Point = std::array<double, 2>;
constexpr double PI = 3.141592653589793, TAU = PI * 2;
inline double mix(double a, double b, double t) {
  return a + (b - a) * t;
}
struct Pose {
  double time = 0, phase = 0, walk = 0, air = 0, fly = 0, thrust = 0, crouch = 0, rise = 0;
  int direction = 1, lamp = -1;
  double tool = -1,stroke=0;bool swim=false;
};
struct Palette {
  const char *ink = "#202637", *dark = "#344655", *steel = "#576d79", *mid = "#85969b",
             *shade = "#a7b1aa", *ivory = "#dddcc7", *sun = "#fff3ce", *white = "#fffbdf",
             *orange = "#e1814c", *hot = "#ffb56a", *red = "#a74f3c", *cyan = "#9cebd6";
};
inline constexpr Palette C{};
struct Ink {
  startup::Canvas canvas{88, 100};
  double x = 42, y = 73, dir = 1;
  bool swim=false;
  std::vector<Point> stack;
  explicit Ink(int direction) : dir(direction == -1 ? -1 : 1) {}
  void save() {
    stack.push_back({x, y});
  }
  void restore() {
    x = stack.back()[0];
    y = stack.back()[1];
    stack.pop_back();
  }
  void translate(double dx, double dy) {
    x += dir * dx;
    y += dy;
  }
  void rect(double dx, double dy, double w, double h, const char *col) {
    if(!swim){canvas.rect(x + dir * dx, y + dy, w * dir, h, startup::rgb(col));return;}
    // Canvas local rotation .38 about (0,-27), before the direction reflection.
    auto pt=[&](double a,double b){a+=dir*(x-42);b+=y-73;double v=b+27;return Point{42+dir*(a*std::cos(.38)-v*std::sin(.38)),73+a*std::sin(.38)+v*std::cos(.38)-27};};
    auto a=pt(dx,dy),b=pt(dx+w,dy),c=pt(dx+w,dy+h),d=pt(dx,dy+h);
    std::array<Point,4> pts{{a,b,c,d}};
    double low=std::min({a[1],b[1],c[1],d[1]}),high=std::max({a[1],b[1],c[1],d[1]});
    for(int row=int(std::floor(low));row<int(std::ceil(high));++row){double sy=row+.5;std::vector<double> xs;
      for(int i=0,j=3;i<4;j=i++){auto u=pts[j],v=pts[i];if((u[1]>sy)!=(v[1]>sy))xs.push_back(u[0]+(sy-u[1])*(v[0]-u[0])/(v[1]-u[1]));}
      std::sort(xs.begin(),xs.end());for(size_t i=0;i+1<xs.size();i+=2){int l=int(std::ceil(xs[i]-.5)),r=int(std::ceil(xs[i+1]-.5));if(r>l)canvas.rect(l,row,r-l,1,startup::rgb(col));}
    }
  }
};
inline void pixel(Ink &c, double x, double y, double w, double h, const char *col) {
  c.rect(jr(x), jr(y), w, h, col);
}
inline void poly(Ink &c, std::initializer_list<Point> pts, const char *col) {
  double lo = 1e5, hi = -1e5;
  for (const auto &p : pts) {
    lo = std::min(lo, p[1]);
    hi = std::max(hi, p[1]);
  }
  // Rasterize in model coordinates before transforms, exactly as original Canvas commands.
  std::vector<double> xs;
  xs.reserve(pts.size());
  for (int y = int(std::ceil(lo - .5)); y < hi - .5; ++y) {
    xs.clear();
    double sy = y + .5;
    auto begin = pts.begin();
    for (size_t i = 0, j = pts.size() - 1; i < pts.size(); j = i++) {
      auto a = begin[j], b = begin[i];
      if ((a[1] > sy) != (b[1] > sy))
        xs.push_back(a[0] + ((sy - a[1]) * (b[0] - a[0])) / (b[1] - a[1]));
    }
    std::sort(xs.begin(), xs.end());
    for (size_t i = 0; i + 1 < xs.size(); i += 2) {
      int l = int(std::ceil(xs[i] - .5)), r = int(std::ceil(xs[i + 1] - .5));
      if (r > l)
        c.rect(l, y, r - l, 1, col);
    }
  }
}
inline void line(Ink &c, double ax, double ay, double bx, double by, const char *col, int n = 1) {
  int x = jr(ax), y = jr(ay), xx = jr(bx), yy = jr(by), dx = std::abs(xx - x), sx = x < xx ? 1 : -1,
      dy = -std::abs(yy - y), sy = y < yy ? 1 : -1, err = dx + dy;
  for (;;) {
    c.rect(x, y, n, n, col);
    if (x == xx && y == yy)
      break;
    int e = 2 * err;
    if (e >= dy) {
      err += dy;
      x += sx;
    }
    if (e <= dx) {
      err += dx;
      y += sy;
    }
  }
}
inline void oval(Ink &c, double x, double y, double rx, double ry, const char *col) {
  for (int k = -int(std::floor(ry)); k <= ry; ++k) {
    int s = jr(rx * std::sqrt(std::max(0., 1 - k * k / (ry * ry))));
    c.rect(jr(x) - s, jr(y) + k, 2 * s + 1, 1, col);
  }
}
inline Point ik(Point a, Point b, double l1, double l2, double bend) {
  double dx = b[0] - a[0], dy = b[1] - a[1], raw = std::hypot(dx, dy);
  if (!raw)
    raw = .001;
  double d = clamp(raw, std::abs(l1 - l2) + .01, l1 + l2 - .01), u = dx / raw, v = dy / raw,
         m = (l1 * l1 - l2 * l2 + d * d) / (2 * d), h = std::sqrt(std::max(0., l1 * l1 - m * m));
  return {a[0] + m * u + bend * h * v, a[1] + m * v - bend * h * u};
}
inline void sleeve(Ink &c, Point a, Point b, double w1, double w2, bool near) {
  double dx = b[0] - a[0], dy = b[1] - a[1], d = std::hypot(dx, dy);
  if (!d)
    d = 1;
  double nx = dy / d, ny = -dx / d;
  auto pt = [&](double t, double s) -> Point {
    return {a[0] + dx * t + nx * s, a[1] + dy * t + ny * s};
  };
  auto q = [&](double t0, double t1, double al, double ar, double bl, double br, const char *col) {
    poly(c, {pt(t0, al), pt(t0, ar), pt(t1, br), pt(t1, bl)}, col);
  };
  q(-.07, 1.13, -w1, w1, -w2, w2, C.ink);
  q(0, 1, -w1 + 1, w1 - 1, -w2 + 1, w2 - 1, near ? C.shade : C.steel);
  q(.04, .79, -w1 + 1, .5, -w2 + .8, .8, near ? C.ivory : C.mid);
  if (near) {
    q(.1, .52, -w1 + .8, -w1 + 2, -w2 + .8, -w2 + 2, C.sun);
    q(.71, .81, -w2 + .6, w2 - .7, -w2 + 1, w2 - 1, C.mid);
  }
}
inline Point foot(double p, double walk, double air, double fly, double rise, bool far, double t) {
  double u = std::fmod(std::fmod(p / TAU, 1.) + 1, 1.), stance = .59,
         v = (u - stance) / (1 - stance);
  double x = u < stance ? mix(7.8, -7.8, u / stance) : mix(-7.8, 7.8, v * v * (3 - 2 * v)),
         y = u < stance ? 0 : -5.8 * std::sin(PI * v);
  double fx = mix(far ? 2 : -2, x, walk), fy = -3 + y * walk;
  fx = mix(fx, far ? -8 : 4, air);
  fy = mix(fy, (far ? -9 : -7) - std::max(rise, 0.) * (far ? 1 : 4), air);
  fx = mix(fx, (far ? -11 : -3) + 1.8 * std::sin(t * 2 + (far ? 2 : 0)), fly);
  fy = mix(fy, (far ? -7 : -4) + std::sin(t * 2.2 + (far ? 3 : 0)), fly);
  return {fx, fy};
}
inline Point leg(Ink &c, Point hip, Point ankle, bool near) {
  auto k = ik(hip, ankle, 10.3, 10.2, 1);
  sleeve(c, hip, k, 4.7, 4.1, near);
  sleeve(c, k, ankle, 3.9, 3.6, near);
  oval(c, k[0], k[1], 3.8, 3.0, near ? C.dark : C.ink);
  pixel(c, k[0] - 2, k[1] - 2, 4, 2, near ? C.mid : C.steel);
  pixel(c, k[0] + 1, k[1] - 1, 2, 2, near ? C.hot : C.red);
  if (near) {
    double tx = mix(k[0], ankle[0], 0.55), ty = mix(k[1], ankle[1], 0.55);
    pixel(c, tx - 2, ty, 3, 1, C.orange);
    pixel(c, tx - 2, ty - 1, 2, 1, C.hot);
  }
  auto [x, y] = ankle;
  c.save();
  c.translate(jr(x), jr(y));
  poly(c,
       {
           {-4, -3},
           {3, -3},
           {4, -1},
           {7, 0},
           {8, 2},
           {7, 3},
           {-4, 3},
           {-5, 1},
       },
       C.ink);
  poly(c,
       {
           {-3, -2},
           {2, -2},
           {3, 0},
           {6, 0},
           {7, 1},
           {-3, 1},
       },
       near ? C.ivory : C.mid);
  pixel(c, -4, 1, 11, 1, near ? C.steel : C.dark);
  pixel(c, -3, 2, 2, 1, C.mid);
  pixel(c, 3, 2, 3, 1, C.steel);
  pixel(c, -2, -3, 4, 1, near ? C.sun : C.shade);
  if (near) {
    pixel(c, 2, -1, 2, 1, C.mid);
    pixel(c, 5, 0, 2, 1, C.sun);
  }
  c.restore();
  return k;
}
inline Point arm(Ink &c, Point shoulder, Point hand, bool near) {
  auto e = ik(shoulder, hand, 8.3, 8.7, -1);
  sleeve(c, shoulder, e, 4.4, 3.3, near);
  sleeve(c, e, hand, 3.4, 2.8, near);
  double ax = shoulder[0], ay = shoulder[1];
  oval(c, ax, ay, 4.4, 4.3, near ? C.mid : C.dark);
  poly(c,
       {
           {ax - 4, ay - 1},
           {ax - 2, ay - 4},
           {ax + 2, ay - 4},
           {ax + 4, ay - 2},
           {ax + 2, ay},
           {ax - 3, ay + 1},
       },
       near ? C.ivory : C.mid);
  pixel(c, ax - 3, ay + 1, 5, 2, near ? C.orange : C.red);
  if (near)
    pixel(c, ax - 3, ay, 3, 1, C.hot);

  auto [x, y] = hand;
  oval(c, x, y, 3.1, 3.5, C.ink);
  pixel(c, x - 2, y - 1, 4, 3, near ? C.steel : C.dark);
  pixel(c, x - 2, y - 2, 4, 1, near ? C.shade : C.mid);
  pixel(c, x + 1, y - 1, 2, 2, near ? C.ivory : C.mid);
  return e;
}
inline void pack(Ink &c, double t, double thrust) {
  // Toberas independientes y antena de telemetría.
  if (thrust > 0.035) {
    for (auto [x, k] : {Point{-17, .77}, Point{-12, 1}}) {
      double n = (12 + 21 * thrust + 3 * std::sin(t * 35 + x)) * k;
      poly(c,
           {
               {x - 2, -19},
               {x + 3, -19},
               {x + 2, -13},
               {x + 1, -12 + n * 0.63},
               {x - 1, -12 + n},
               {x - 2, -13 + n * 0.35},
               {x - 3, -15},
           },
           "#3789b5");
      poly(c,
           {
               {x - 2, -18},
               {x + 2, -18},
               {x + 1, -10 + n * 0.42},
               {x - 1, -10 + n * 0.64},
               {x - 2, -12},
           },
           "#6cddd4");
      poly(c,
           {
               {x - 1, -18},
               {x + 2, -18},
               {x + 1, -10 + n * 0.17},
               {x - 1, -10 + n * 0.25},
           },
           "#e8ffdb");
    }
  }
  pixel(c, -17, -51, 2, 16, C.ink);
  pixel(c, -17, -51, 1, 11, C.mid);
  pixel(c, -18, -53, 3, 3, C.ink);
  pixel(c, -17, -53, 2, 1, std::sin(t * 3) > 0.5 ? C.cyan : C.orange);
  poly(c,
       {
           {-18, -40},
           {-15, -43},
           {-8, -43},
           {-6, -39},
           {-6, -18},
           {-10, -15},
           {-17, -15},
           {-20, -19},
           {-20, -36},
       },
       C.ink);
  poly(c,
       {
           {-18, -37},
           {-16, -40},
           {-11, -40},
           {-9, -37},
           {-9, -20},
           {-11, -18},
           {-17, -18},
           {-18, -20},
       },
       C.steel);
  pixel(c, -18, -36, 4, 14, C.mid);
  pixel(c, -17, -38, 6, 2, C.ivory);
  pixel(c, -19, -32, 9, 3, C.orange);
  pixel(c, -19, -32, 3, 1, C.hot);
  pixel(c, -18, -35, 3, 1, C.shade);
  pixel(c, -18, -34, 2, 1, C.ivory);
  pixel(c, -15, -39, 2, 1, C.shade);
  pixel(c, -18, -27, 7, 5, C.dark);
  pixel(c, -17, -26, 4, 1, C.mid);
  pixel(c, -17, -24, 4, 1, C.mid);
  pixel(c, -12, -35, 2, 2, C.cyan);
  pixel(c, -19, -19, 5, 3, C.dark);
  pixel(c, -14, -18, 5, 3, C.ink);
  pixel(c, -19, -17, 4, 1, C.mid);
  pixel(c, -14, -16, 4, 1, C.mid);
}
inline void body(Ink &c) {
  poly(c,
       {
           {-10, -37},
           {-5, -40},
           {5, -39},
           {10, -35},
           {11, -29},
           {9, -19},
           {6, -16},
           {-6, -16},
           {-10, -20},
           {-11, -29},
       },
       C.ink);
  poly(c,
       {
           {-9, -34},
           {-5, -38},
           {4, -38},
           {8, -34},
           {9, -28},
           {7, -21},
           {5, -18},
           {-5, -18},
           {-8, -21},
       },
       C.shade);
  poly(c,
       {
           {-7, -34},
           {-2, -38},
           {4, -36},
           {7, -33},
           {6, -24},
           {3, -21},
           {-5, -22},
       },
       C.ivory);
  pixel(c, -7, -33, 2, 9, C.sun);
  pixel(c, -2, -35, 8, 2, C.sun);
  poly(c,
       {
           {0, -33},
           {7, -33},
           {9, -31},
           {8, -25},
           {0, -25},
           {-1, -27},
       },
       C.dark);
  pixel(c, 1, -32, 6, 5, C.steel);
  pixel(c, 2, -31, 4, 2, "#8bcfc6");
  pixel(c, 2, -31, 2, 1, "#e0f9dc");
  pixel(c, 1, -27, 2, 1, C.hot);
  pixel(c, 5, -27, 1, 1, C.ivory);
  pixel(c, -6, -23, 13, 2, C.mid);
  pixel(c, -7, -21, 15, 3, C.dark);
  pixel(c, 0, -21, 4, 2, C.shade);
  pixel(c, 5, -22, 3, 4, C.orange);
  pixel(c, 5, -22, 3, 1, C.hot);
  // Umbilical corrugado y cierre del arnés.
  line(c, -14, -21, -11, -16, C.ink, 2);
  line(c, -11, -16, -5, -17, C.ink, 2);
  pixel(c, -13, -19, 2, 1, C.hot);
  pixel(c, -10, -16, 2, 1, C.mid);
  pixel(c, -6, -18, 3, 2, C.mid);
}
inline void helmet(Ink &c, double t) {
  // Carcasa escalonada, junta hermética y reflejo ámbar del terreno.
  poly(c,
       {
           {-9, -42},
           {9, -42},
           {11, -39},
           {8, -36},
           {-7, -36},
           {-10, -38},
       },
       C.ink);
  pixel(c, -6, -39, 14, 2, C.steel);
  pixel(c, 1, -38, 6, 1, C.ivory);
  poly(c,
       {
           {-12, -55},
           {-9, -60},
           {-4, -63},
           {5, -63},
           {11, -61},
           {15, -57},
           {17, -52},
           {17, -45},
           {13, -41},
           {7, -39},
           {-4, -39},
           {-10, -42},
           {-13, -47},
       },
       C.ink);
  poly(c,
       {
           {-11, -54},
           {-8, -59},
           {-3, -61},
           {5, -62},
           {10, -60},
           {14, -56},
           {15, -52},
           {15, -46},
           {12, -43},
           {6, -41},
           {-4, -41},
           {-9, -44},
           {-11, -48},
       },
       C.ivory);
  poly(c,
       {
           {-10, -53},
           {-8, -58},
           {-3, -61},
           {5, -61},
           {9, -59},
           {1, -59},
           {-5, -57},
           {-8, -51},
       },
       C.sun);
  poly(c,
       {
           {-11, -48},
           {-7, -45},
           {-1, -44},
           {12, -46},
           {13, -44},
           {7, -41},
           {-4, -41},
           {-9, -44},
       },
       C.mid);

  poly(c,
       {
           {-5, -55},
           {-1, -58},
           {8, -58},
           {12, -57},
           {15, -54},
           {16, -51},
           {16, -46},
           {12, -43},
           {1, -43},
           {-4, -46},
           {-6, -50},
       },
       C.dark);
  poly(c,
       {
           {-3, -55},
           {0, -57},
           {8, -57},
           {12, -55},
           {14, -52},
           {14, -47},
           {11, -45},
           {1, -45},
           {-3, -47},
           {-4, -51},
       },
       "#503d3e");
  poly(c,
       {
           {-3, -54},
           {0, -56},
           {8, -56},
           {12, -54},
           {13, -51},
           {10, -49},
           {3, -48},
           {-2, -49},
           {-4, -51},
       },
       "#d78b54");
  poly(c,
       {
           {-2, -54},
           {1, -56},
           {8, -56},
           {10, -55},
           {7, -53},
           {3, -52},
           {-1, -52},
           {-3, -51},
       },
       "#ffd18a");
  poly(c,
       {
           {4, -53},
           {8, -55},
           {11, -54},
           {11, -52},
           {7, -51},
           {3, -50},
           {0, -50},
       },
       "#f4af66");
  poly(c,
       {
           {-3, -50},
           {0, -50},
           {2, -48},
           {5, -49},
           {7, -48},
           {11, -50},
           {14, -50},
           {13, -47},
           {10, -45},
           {1, -45},
           {-3, -47},
       },
       "#6e4943");
  pixel(c, 0, -55, 4, 1, "#fff6cc");
  pixel(c, -2, -54, 2, 2, "#fff5d2");
  pixel(c, -2, -51, 1, 2, C.sun);
  pixel(c, 11, -48, 2, 1, "#d6a17c");
  pixel(c, 2, -45, 6, 1, "#a18470");
  // Destello especular que atraviesa la parte alta del visor durante un instante.
  double sweep = std::fmod(t + 1.13, 5.2);
  if (sweep < 0.48) {
    double gx = jr(-1 + 21 * sweep);
    pixel(c, gx, -54, 2, 1, "#fff0b3");
    pixel(c, gx + 1, -55, 1, 1, "#fff6cf");
  }
  pixel(c, 11, -46, 2, 1, "#9f8170");
  pixel(c, 4, -44, 5, 1, "#737574");
  // Bisagra, franja de misión y remaches.
  pixel(c, -12, -51, 5, 8, C.dark);
  pixel(c, -12, -50, 4, 5, C.mid);
  pixel(c, -12, -50, 2, 4, C.shade);
  pixel(c, -10, -48, 2, 2, C.orange);
  pixel(c, -8, -44, 3, 2, C.ivory);
  pixel(c, -7, -57, 2, 3, C.orange);
  pixel(c, -5, -59, 2, 2, C.hot);
  pixel(c, 8, -42, 3, 1, C.sun);
}
struct Joints {
  double t = 0, p = 0, walk = 0, fly = 0, air = 0, rise = 0, crouch = 0, bob = 0, lean = 0;
  Point hip, fh, f0, f1, sh, backSh, h0, h1;
};
inline Joints joints(const Pose &o) {
  Joints j;
  if(o.swim){double u=o.stroke,wave=std::sin(u),co=std::cos(u),bob=-1+jr(1.3*co);j.t=o.time;j.p=u;j.bob=bob;j.lean=5;
    j.hip={-5,-19+bob};j.fh={-1,-19+bob};j.sh={1,-34+bob};j.backSh={7,-34+bob};
    j.f0={-13+4*std::sin(2*u),-8-4*std::cos(2*u)};j.f1={-10-4*std::sin(2*u),-7+4*std::cos(2*u)};
    j.h0={7+13*co,-34+bob-8*wave};j.h1={3-13*co,-31+bob+8*wave};return j;}
  j.t = o.time;
  j.p = o.phase;
  j.walk = clamp(o.walk, 0., 1.);
  j.fly = clamp(o.fly, 0., 1.);
  j.air = clamp(o.air, 0., 1.);
  j.rise = clamp(o.rise, -1., 1.);
  j.crouch = clamp(o.crouch, 0., 1.);
  double t = j.t, p = j.p, walk = j.walk, fly = j.fly, air = j.air, rise = j.rise,
         crouch = j.crouch;
  double bob = jr(1.45 * std::cos(2 * p + .4) * walk + .7 * std::sin(t * 2.6) * (1 - walk) +
                  crouch * 5.2 + .7 * fly * std::sin(t * 2.1)),
         lean = jr(1.35 * walk + 4 * fly + 1.2 * crouch);
  j.bob = bob;
  j.lean = lean;
  j.hip = {-1, -19 + bob};
  j.fh = {2, -19 + bob};
  j.f0 = foot(p + PI, walk, air, fly, rise, true, t);
  j.f1 = foot(p, walk, air, fly, rise, false, t);
  j.sh = {-3 + lean, -34 + bob};
  j.backSh = {4 + lean, -33 + bob};
  auto hand = [&](bool far) -> Point {
    double v = std::cos(p) * (far ? 1 : -1) * walk, bx = (far ? 9 : 2) + 8.8 * v,
           by = -19 + bob - 3.2 * std::max(0., v);
    bx = mix(bx, far ? 16 : -8, air);
    by = mix(by, -25 + bob - std::max(0., rise) * 4, air);
    bx = mix(bx, (far ? 16 : 5) + 2 * std::sin(t * 2.4), fly);
    by = mix(by, (far ? -27 : -22) + bob, fly);
    if (!far && o.tool >= 0) {
      double g = clamp(o.tool, 0., 1.);
      return {lean + 12 + 4 * g + .2 * bx, -27 + bob + 6 * g + .14 * (by + 19 - bob)};
    }
    return {bx + lean, by};
  };
  j.h0 = hand(true);
  j.h1 = hand(false);
  return j;
}
inline Point swimPoint(Point p,const Pose&o){if(!o.swim)return p;double v=p[1]+27;return {p[0]*std::cos(.38)-v*std::sin(.38),p[0]*std::sin(.38)+v*std::cos(.38)-27};}
struct Plate {double x,y,rx,ry;};
inline std::array<Plate,14> plates(const Pose&o,double scale=.8){
 auto j=joints(o);std::array<Plate,14> out{};int n=0,d=o.direction==-1?-1:1;
 auto add=[&](double x,double y,double rx,double ry){auto p=swimPoint({x,y},o);out[n++]={p[0]*scale*d,p[1]*scale,rx*scale,ry*scale};};
 auto k0=ik(j.fh,j.f0,10.3,10.2,1),k1=ik(j.hip,j.f1,10.3,10.2,1);
 for(auto f:{j.f0,j.f1})add(f[0]+1,f[1]+.7,5.4,3.1);
 add(mix(k0[0],j.f0[0],.54),mix(k0[1],j.f0[1],.54),3.5,4.3);
 add(mix(k1[0],j.f1[0],.54),mix(k1[1],j.f1[1],.54),3.5,4.3);
 for(auto k:{k0,k1})add(k[0],k[1],3.8,3.1);
 add(j.lean-1,j.bob-19,6.8,4.6);add(j.lean,j.bob-29,7.7,6.4);add(j.lean-12,j.bob-36,4.4,8);add(j.sh[0],j.sh[1],4.1,3.8);
 for(auto h:{j.h0,j.h1})add(h[0],h[1],3.4,3.6);
 double hx=j.lean+jr(.65*std::sin(j.p)*j.walk),hy=j.bob+jr(.52*std::cos(j.t*2.4)*(1-j.walk));
 add(hx+.5,hy-38.8,6.6,2);add(hx-5.5,hy-58.7,4.6,3.9);return out;
}
inline Point grip(const Pose &o, double x = 0, double y = 0, double scale = .8) {
  auto p=swimPoint(joints(o).h1,o);
  return {x+p[0]*scale*(o.direction==-1?-1:1),y+p[1]*scale};
}
inline Point lens(const Pose &o, double x = 0, double y = 0, double scale = .8) {
  auto j = joints(o);
  double lx = j.lean + jr(.65 * std::sin(j.p) * j.walk) + 13,
         ly = j.bob + jr(.52 * std::cos(j.t * 2.4) * (1 - j.walk)) - 60;
  auto p=swimPoint({lx,ly},o);return {x+p[0]*scale*(o.direction==-1?-1:1),y+p[1]*scale};
}
inline Raster model(const Pose &o) {
  Ink c(o.direction);c.swim=o.swim;
  auto j = joints(o);
  leg(c, j.fh, j.f0, false);
  arm(c, j.backSh, j.h0, false);
  c.save();
  c.translate(j.lean, j.bob);
  pack(c, j.t, clamp(o.thrust, 0., 1.));
  c.restore();
  leg(c, j.hip, j.f1, true);
  c.save();
  c.translate(j.lean, j.bob);
  body(c);
  c.restore();
  arm(c, j.sh, j.h1, true);
  c.save();
  c.translate(j.lean + jr(.65 * std::sin(j.p) * j.walk),
              j.bob + jr(.52 * std::cos(j.t * 2.4) * (1 - j.walk)));
  helmet(c, j.t);
  if (o.lamp >= 0) {
    pixel(c, -7, -59, 12, 2, C.dark);
    pixel(c, -5, -59, 5, 1, C.steel);
    pixel(c, 4, -64, 10, 7, C.ink);
    pixel(c, 5, -63, 6, 4, C.mid);
    pixel(c, 5, -62, 4, 3, C.dark);
    pixel(c, 10, -63, 3, 5, C.orange);
    pixel(c, 12, -62, 3, 4, o.lamp ? C.sun : C.mid);
    pixel(c, 14, -61, 1, 2, o.lamp ? "#fff8d6" : C.steel);
  }
  c.restore();
  return std::move(c.canvas.r);
}
inline Raster scaled(const Pose &o, double scale) {
  if (!std::isfinite(scale) || scale <= 0 || scale > 1)
    throw std::runtime_error("Invalid dry EVA scale");
  auto r = model(o);
  int w = std::max(1, jr(88 * scale)), h = std::max(1, jr(100 * scale));
  Raster out(w, h);
  // Matches original SpriteEVA fractional draw: round destination bounds, nearest with lower ties.
  for (int y = 0; y < h; y++)
    for (int x = 0; x < w; x++) {
      int sx = ((2 * x + 1) * 88 - 1) / (2 * w), sy = ((2 * y + 1) * 100 - 1) / (2 * h);
      std::memcpy(out.data.data() + (y * w + x) * 4, r.data.data() + (sy * 88 + sx) * 4, 4);
    }
  return out;
}
inline Raster miniature(const Pose &o) {
  return scaled(o, .8);
}
} // namespace vy::eva

#pragma once
// Included inside vy::combat after the original segment and probe geometry.
// Original1.6.7 patrol.js / robot_response.js, normal non-fortress quota.
struct PatrolView {
  double x = 0, y = 0, w = 0, h = 0;
};
struct Site {
  double base = 0, floor = 0, phase = 0;
  bool cave = false;
};
inline bool boxClear(const World &w, double x, double y, double rx, double ry) {
  for (int tx = int(std::floor((x - rx) / 16)); tx <= int(std::floor((x + rx - .01) / 16)); ++tx)
    for (int ty = int(std::floor((y - ry) / 16)); ty <= int(std::floor((y + ry - .01) / 16)); ++ty)
      if (w.at(tx, ty))
        return false;
  return true;
}
inline std::vector<Site> survey(const World &w, bool cave, int count, uint32_t salt, double ramp,
                                const std::optional<Post> &post,
                                const std::vector<Site> &reserved = {}) {
  std::vector<Site> found;
  if (!count)
    return found;
  Rng rng(w.seed ^ salt);
  std::vector<int> cols;
  for (int i = 0; i < w.cols; i++)
    cols.push_back(i);
  for (int i = w.cols - 1; i > 0; i--) {
    int j = int(std::floor(rng.next() * (i + 1)));
    std::swap(cols[i], cols[j]);
  }
  for (int gap : {15, 7, 2})
    for (int tx : cols) {
      if (int(found.size()) == count)
        return found;
      double x = (tx + .5) * 16;
      if (std::abs(wrapDelta(ramp, x, w.width())) < 288 ||
          std::abs(wrapDelta(w.spawnX, x, w.width())) < 192 ||
          (!cave && post && std::abs(wrapDelta(post->base, x, w.width())) < 272))
        continue;
      bool near = false;
      for (auto &a : reserved)
        if (std::abs(wrapDelta(a.base, x, w.width())) < gap * 16)
          near = true;
      for (auto &a : found)
        if (std::abs(wrapDelta(a.base, x, w.width())) < gap * 16)
          near = true;
      if (near)
        continue;
      int surface = int(w.surface[tx] / 16), low = cave ? surface + 7 : surface,
          hi = cave ? w.rows - 3 : surface;
      for (int ty = low; ty <= hi; ty++) {
        if (!w.at(tx, ty) || w.at(tx, ty - 1))
          continue;
        double foot = ty * 16.;
        if (!boxClear(w, x, foot - 32, 19, 27) || !boxClear(w, x, foot - 13, 7, 13))
          continue;
        found.push_back({x, foot, rng.next() * 2 * PI, cave});
        break;
      }
    }
  return found;
}
inline bool rampShelter(const World &w, double ramp, double x, double y) {
  return std::isfinite(ramp) && std::abs(wrapDelta(x, ramp, w.width())) < 145 &&
         std::abs(y - w.surfaceAt(ramp)) < 115;
}
struct Robot : Site {
  std::string id;
  bool wheel = false, paid = false;
  double rx = 13, ry = 8, x = 0, y = 0, y0 = 0, clock = 0, delay = 0, wind = 0, blink = 0, hunt = 0,
         aimX = 0, aimY = 0, spin = 0, beam = 0, ux = -1, uy = 0, line = 0;
  int hp = 30, state = 0, facing = -1;
  Robot() = default;
  Robot(Site site, std::string key, bool ground = false)
      : Site(site), id(std::move(key)), wheel(ground) {
    x = base;
    y = y0 = floor - (wheel ? 17 : cave ? 29 : 47);
    if (wheel) {
      rx = 12;
      ry = 17;
      facing = std::cos(phase) < 0 ? -1 : 1;
    }
  }
  bool hit() {
    if (!hp)
      return false;
    hp = std::max(0, hp - 3);
    blink = .4;
    if (hp)
      return false;
    state = 2;
    wind = 0;
    return true;
  }
  bool inside(const World &w, const Player &e) const {
    return (!cave || e.y - e.h * .5 > w.surfaceAt(e.x) + 8) &&
           std::hypot(wrapDelta(x, e.x, w.width()), e.y - e.h * .48 - y) <= (wheel ? 224 : 204);
  }
  void calm(double dt = 0) {
    if (hp) {
      state = 0;
      wind = 0;
      delay = std::max(0., delay - dt);
    }
    if (wheel)
      beam = 0;
  }
  bool huntStep(const World &w, const Player &e, double dt, double ramp) {
    if (!(hunt > 0))
      return false;
    hunt = std::max(0., hunt - dt);
    double dx = wrapDelta(x, e.x, w.width());
    int dir = sign(dx);
    if (dir)
      facing = dir;
    double delta = dir * std::min(std::max(0., std::abs(dx) - 24), dt * (wheel ? 49 : 66)),
           xx = wrap(x + delta, w.width());
    bool grounded = !wheel || w.at(int(std::floor(xx / 16)), int(std::floor((y + ry + .8) / 16)));
    auto clear = [&](double xx, double yy) {
      for (double a : {-rx, 0., rx})
        for (double b : {-ry, 0., ry - .02})
          if (w.at(int(std::floor(wrap(xx + a, w.width()) / 16)), int(std::floor((yy + b) / 16))))
            return false;
      return true;
    };
    if (!rampShelter(w, ramp, xx, y) && grounded && clear(xx, y)) {
      x = xx;
      if (wheel)
        spin += delta / 8;
    }
    if (!wheel) {
      double yy = y + clamp(e.y - e.h * .54 - y, -34 * dt, 34 * dt);
      if (!rampShelter(w, ramp, x, yy) && clear(x, yy))
        y = yy;
    } else if (!grounded) {
      double yy = y + std::min(70 * dt, 3.);
      if (clear(x, yy))
        y = yy;
    }
    return true;
  }
  void move(const World &w, double dt) {
    if (wheel) {
      double foot = y + ry;
      auto solid = [&](double xx, double yy) {
        return w.at(int(std::floor(xx / 16)), int(std::floor(yy / 16)));
      };
      if (!solid(x, foot + .1)) {
        double fall = std::min(95 * dt, 15.9), t = firstWall(w, x, foot - .01, 0, fall + .01);
        y += t <= 1 ? std::max(0., (fall + .01) * t - .01) : fall;
        return;
      }
      double delta = facing * 28 * dt, xx = wrap(x + delta, w.width()), toe = xx + facing * 8;
      if (!solid(toe, foot + .2) || !solid(xx, foot + .2) || !boxClear(w, xx, y, rx, ry) ||
          std::abs(wrapDelta(base, xx, w.width())) > 109) {
        facing *= -1;
        return;
      }
      x = xx;
      spin += delta / 8;
      return;
    }
    double t = clock + phase, goal = base + std::sin(t * .67) * (cave ? 39 : 68),
           xx = wrap(x + clamp(wrapDelta(x, goal, w.width()), -42 * dt, 42 * dt), w.width());
    if (boxClear(w, xx, y, rx, ry)) {
      if (std::abs(wrapDelta(x, xx, w.width())) > .05)
        facing = sign(wrapDelta(x, xx, w.width()));
      x = xx;
    }
    double home = cave ? y0 : w.surfaceAt(x) - 48,
           yy = y + clamp(home + std::sin(t * 1.58) * 9 - y, -39 * dt, 39 * dt);
    if (boxClear(w, x, yy, rx, ry))
      y = yy;
  }
  bool visible(const World &w, int face, const PatrolView &view) const {
    if (view.w <= 0 || view.h <= 0)
      return false;
    double xx = std::floor(wrapDelta(view.x, x, w.width()) + .5), yy = std::floor(y - view.y + .5);
    if (wheel) {
      xx += 4 * face;
      yy -= 10;
    }
    return xx >= 0 && xx < view.w && yy >= 0 && yy < view.h;
  }
  double updateAim(const World &w) {
    double ox = x + 4 * facing, oy = y - 10, dx = wrapDelta(ox, aimX, w.width()), dy = aimY - oy,
           len = std::hypot(dx, dy);
    if (!len)
      len = 1;
    ux = dx / len;
    uy = dy / len;
    double t = firstWall(w, ox, oy, 228 * ux, 228 * uy);
    line = 228 * std::min(1., t);
    return t;
  }
  template <class F, class V>
  void update(const World &w, const Player &e, V &v, double dt, F &f, int owner,
              const PatrolView &view, double ramp) {
    if (wheel)
      beam = std::max(0., beam - dt);
    if (!hp)
      return;
    delay = std::max(0., delay - dt);
    if (std::abs(wrapDelta(x, e.x, w.width())) > 520 || std::abs(e.y - e.h * .49 - y) > 285) {
      calm();
      return;
    }
    clock += dt;
    blink = std::max(0., blink - dt);
    if (!huntStep(w, e, dt, ramp) && state != 1)
      move(w, dt);
    if (!inside(w, e) || rampShelter(w, ramp, x, y)) {
      calm();
      return;
    }
    double dx = wrapDelta(x, e.x, w.width()), dy = e.y - e.h * .49 - y;
    bool turn = !wheel || (state != 1 && delay <= 1e-7);
    int face = turn ? (sign(dx) ? sign(dx) : facing) : facing;
    if (!visible(w, face, view)) {
      calm();
      return;
    }
    facing = face;
    if (state == 1) {
      wind -= dt;
      if (wind > 1e-7)
        return;
      if (wheel) {
        double wall = updateAim(w), ox = x + 4 * facing, oy = y - 10,
               hit =
                   bodyHit(w, ox, oy, ux * 228, uy * 228, e.x, e.y - e.h * .5, e.w * .52, e.h * .5);
        if (hit < wall && hit <= 1 && !rampShelter(w, ramp, e.x, e.y)) {
          line = 228 * hit;
          f.suitHit += f.shield.hit(v, 18, false);
        } else if (wall <= 1)
          f.walls++;
        beam = .16;
        f.spark(w, ox + ux * line, oy + uy * line, true);
      } else {
        double xx = wrapDelta(x, aimX, w.width()), yy = aimY - y, n = std::hypot(xx, yy);
        if (!n)
          n = 1;
        f.add(w, x, y, xx / n * 116, yy / n * 116, true, 1.8, owner);
      }
      f.pulses++;
      if (wheel)
        f.wheelPulses++;
      else
        f.dronePulses++;
      state = 0;
      delay = 1.65;
      return;
    }
    if (delay <= 1e-7 && firstWall(w, x, y, dx, dy) == INF) {
      state = 1;
      wind = 1;
      aimX = e.x;
      aimY = e.y - e.h * .49;
      f.warnings++;
      f.patrolWarnings++;
    }
  }
};
inline std::vector<Robot> createRoster(const World &w, int danger, double ramp,
                                       const std::optional<Post> &post) {
  std::vector<Robot> out;
  if (!danger)
    return out;
  for (bool cave : {true, false}) {
    int n = cave ? (danger == 1 ? 2 : 3) : (danger == 2 ? 3 : 0);
    auto spots = survey(w, cave, n, cave ? 0x49673219u : 0x10539da7u, ramp, post);
    int i = 0;
    for (auto &s : spots)
      out.emplace_back(s, std::string("D/") + (cave ? "cave/" : "surface/") + std::to_string(i++));
  }
  for (bool cave : {true, false}) {
    if (!cave && danger != 2)
      continue;
    std::vector<Site> reserved;
    for (auto &a : out)
      if (a.cave == cave)
        reserved.push_back(a);
    auto spots = survey(w, cave, 1, cave ? 0x06c71ab3u : 0x05fe1d92u, ramp, post, reserved);
    int i = 0;
    for (auto &s : spots)
      out.emplace_back(s, std::string("R/") + (cave ? "cave/" : "surface/") + std::to_string(i++),
                       true);
  }
  return out;
}

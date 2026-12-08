// Included inside vy::water after Flow. No owning pointers or iterators survive copies/loads.
inline int frostRound(double x) {
  return int(std::floor(x + .5));
}
inline Frost::Column *Frost::index(const Flow &f, int k, bool wet) {
  int x = k % f.w;
  auto i = cols.find(x);
  if (i == cols.end()) {
    if (!wet)
      return nullptr;
    Column c;
    c.top = k;
    i = cols.emplace(x, c).first;
    order.push_back(x);
  }
  auto &c = i->second;
  if (wet) {
    c.keys.insert(k);
    c.top = std::min(c.top, k);
  } else if (c.keys.erase(k) && c.top == k)
    c.top = c.keys.empty() ? INT_MAX : *c.keys.begin();
  return &c;
}
inline void Frost::queue(int x) {
  for (auto i = wait.begin(); i != wait.end(); ++i)
    if (i->first == x) {
      wait.erase(i);
      break;
    }
  wait.push_back({x, clock + 120});
}
inline bool Frost::skyBed(const Flow &f, const World &p, int k) const {
  int x = k % f.w, y = k / f.w;
  if (y < 0 || y >= int(p.surface[x] / 16) || p.tiles[k] || !f.at(k))
    return false;
  for (int row = y + 1; row < int(p.surface[x] / 16); ++row)
    if (f.at(row * f.w + x) != 16)
      return false;
  return true;
}
inline double Frost::topY(const Flow &f, int k) const {
  return (k / f.w + 1) * 16 - f.at(k);
}
inline bool Frost::blocked(const Flow &f, const World &p, int x, int k, const Player *a,
                           bool aboard) const {
  if (!a || aboard)
    return false;
  double d = std::abs(wrapDelta((x + .5) * 16, a->x, f.w * 16));
  return d < (a->w + 16) * .5 - .00001 && a->y >= topY(f, k) - .00001 &&
         a->y - a->h < int(p.surface[x] / 16) * 16 + .00001;
}
inline void Frost::close(Flow &f, Column &c) {
  c.lid = c.top;
  locked.insert(c.lid);
  f.active.erase(c.lid);
}
inline bool Frost::unseal(Flow &f, const World &p, int x) {
  auto i = cols.find(x);
  if (i == cols.end() || i->second.lid < 0)
    return false;
  int k = i->second.lid;
  i->second.lid = -1;
  locked.erase(k);
  queue(x);
  f.opened(p, k);
  return true;
}
inline void Frost::changed(Flow &f, const World &p, int k, int n) {
  int x = k % f.w;
  if (!enabled || !cold[x])
    return;
  auto c = index(f, k, n != 0);
  if (!c)
    return;
  if (c->lid >= 0 && (c->lid != c->top || k == c->lid ||
                      (k > c->lid && k / f.w < int(p.surface[x] / 16) && n < 16)))
    unseal(f, p, x);
  if (c->keys.empty()) {
    wait.remove_if([&](auto q) { return q.first == x; });
    cols.erase(x);
    order.remove(x);
  } else if (c->lid < 0)
    queue(x);
}
inline void Frost::terrain(Flow &f, const World &p, int x, int y) {
  if (!enabled)
    return;
  auto i = cols.find(x);
  if (i == cols.end())
    return;
  auto &c = i->second;
  if (c.lid >= 0 && y <= int(p.surface[x] / 16))
    unseal(f, p, x);
  if (c.lid < 0)
    queue(x);
}
inline void Frost::attach(Flow &f, const generation::Planet &p, bool old) {
  *this = Frost{};
  enabled = true;
  for (auto b : p.biomes)
    cold.push_back(b == generation::Tundra || b == generation::IceWaste);
  for (int k : f.cellOrder.order)
    if (cold[k % f.w])
      index(f, k, true);
  for (int x : order) {
    auto &c = cols.at(x);
    if (!old && f.active.empty() && skyBed(f, p.world, c.top))
      close(f, c);
    else
      queue(x);
  }
}
inline bool Frost::breakUnder(Flow &f, const World &p, double x, double boots, double width,
                              double origin) {
  if (locked.empty() || !std::isfinite(origin))
    return false;
  bool broke = false;
  for (int i = int(std::floor((x - width / 2 + .00001) / 16));
       i <= int(std::floor((x + width / 2 - .00001) / 16)); ++i) {
    int tx = wrapi(i, f.w);
    auto c = cols.find(tx);
    if (c == cols.end() || c->second.lid < 0)
      continue;
    double surface = topY(f, c->second.lid);
    if (std::abs(boots - surface) <= .021 && surface - origin > 80) {
      unseal(f, p, tx);
      broke = true;
      flash = Flash{x, surface, 0};
    }
  }
  return broke;
}
inline int Frost::step(Flow &f, const World &p, const Player *a, bool aboard) {
  if (!enabled)
    return 0;
  if (flash && ++flash->t >= 24)
    flash.reset();
  if (wait.empty()) {
    clock = 0;
    return 0;
  }
  if (!f.active.empty())
    return 0;
  ++clock;
  int n = 0;
  while (!wait.empty()) {
    auto [x, due] = wait.front();
    if (due > clock || n == 4)
      break;
    wait.pop_front();
    ++n;
    auto i = cols.find(x);
    if (i == cols.end() || i->second.lid >= 0 || !skyBed(f, p, i->second.top))
      continue;
    if (blocked(f, p, x, i->second.top, a, aboard)) {
      queue(x);
      continue;
    }
    close(f, i->second);
  }
  return n;
}
inline void Frost::sync(const Flow &f, World &p) const {
  p.iceCaps.clear();
  p.iceTracking = enabled && !cols.empty();
  for (int k : locked)
    p.iceCaps.emplace(k % f.w, std::make_pair(topY(f, k), double((k / f.w + 1) * 16)));
}
inline void Frost::validate(const Flow &f, const World &p, const generation::Planet &base) const {
  if (!enabled) {
    if (!cols.empty() || !locked.empty() || !wait.empty() || !order.empty() || !cold.empty())
      throw std::runtime_error("Disabled frost has state");
    return;
  }
  if (!f.enabled || cold.size() != size_t(f.w) || clock < 0 || clock > INT64_MAX - 120)
    throw std::runtime_error("Invalid frost identity");
  for (int x = 0; x < f.w; ++x)
    if (cold[x] != (base.biomes[x] == generation::Tundra || base.biomes[x] == generation::IceWaste))
      throw std::runtime_error("Invalid frost biome");
  std::map<int, std::set<int>> expected;
  for (auto [k, n] : f.cells)
    if (cold[k % f.w])
      expected[k % f.w].insert(k);
  if (expected.size() != cols.size() || order.size() != cols.size())
    throw std::runtime_error("Invalid frost columns");
  std::set<int> orderSeen;
  for (int x : order)
    if (!cols.count(x) || !orderSeen.insert(x).second)
      throw std::runtime_error("Invalid frost order");
  std::set<int> lids, used;
  for (const auto &[x, c] : cols) {
    if (!expected.count(x) || expected[x] != c.keys || c.keys.empty() || c.top != *c.keys.begin())
      throw std::runtime_error("Invalid frost index");
    if (c.lid >= 0) {
      if (c.lid != c.top || !skyBed(f, p, c.lid) || f.active.index.count(c.lid))
        throw std::runtime_error("Invalid ice lid");
      lids.insert(c.lid);
      used.insert(x);
    }
  }
  if (lids != locked)
    throw std::runtime_error("Invalid frost locks");
  int64_t prev = 0;
  for (auto [x, t] : wait) {
    if (!cols.count(x) || !used.insert(x).second || std::max<int64_t>(0, t - clock) < prev ||
        t - clock > 120)
      throw std::runtime_error("Invalid frost wait");
    prev = std::max<int64_t>(0, t - clock);
  }
}
template <class Emit>
void drawFrost(const Flow &f, double cx, double cy, double w, double h, Emit emit) {
  const auto &s = f.frost;
  if (s.flash) {
    auto r = *s.flash;
    double t = r.t / 24., px = wrapDelta(cx, r.x, f.w * 16), py = r.y - cy;
    if (px > -22 && px < w + 22 && py > -12 && py < h + 12) {
      for (int j = 0; j < 5; ++j) {
        int side = j % 2 ? 1 : -1, xx = frostRound(px + side * (2 + j * 2) * (1 + 1.1 * t)),
            yy = frostRound(py - 2 - (4 + j) * 4 * t * (1 - t) + 5 * t * t);
        emit(xx, yy, t < .68 ? 3 : 2, 1, j % 2 ? "#d9edf0" : "#99c6d1");
        if (t < .7)
          emit(xx + 1, yy - 1, 1, 1, j % 2 ? "#d9edf0" : "#99c6d1");
      }
      for (int sign : {-1, 1})
        emit(frostRound(px + sign * (5 + 13 * t)), frostRound(py + 1), 3, 1, "#b2dedd");
    }
  }
  for (int i = int(std::floor(cx / 16)); i < int(std::ceil((cx + w) / 16)); ++i) {
    int x = wrapi(i, f.w);
    auto q = s.cols.find(x);
    if (q == s.cols.end() || q->second.lid < 0)
      continue;
    int n = f.at(q->second.lid), px = frostRound(i * 16 - cx),
        py = frostRound(s.topY(f, q->second.lid) - cy);
    if (py > h || py + n < 0)
      continue;
    emit(px, py, 16, n, "#81b7c5");
    emit(px, py, 16, 1, "#deeff1");
    if (n > 2) {
      emit(px, py + 1, 16, std::min(n - 2, 4), "#abd7dc");
      emit(px, py + n - 1, 16, 1, "#5c8da5");
    }
    if (n > 6) {
      int e = (x * 3 + 7) % 9 + 2;
      emit(px + e - 1, py + 4, 3, 1, "#bedee2");
      emit(px + e + 1, py + 5, 3, 1, "#bedee2");
      if (x % 3 != 1) {
        emit(px + e + 3, py + 6, 2, 1, "#679aaf");
        emit(px + e + 4, py + 7, 2, 1, "#679aaf");
      }
    }
    if (n > 11)
      emit(px + (x * 5 + 2) % 12, py + n - 4, 2, 1, "#a4cdd7");
  }
}
inline void writeFrost(std::ostream &o, const Flow &f) {
  const auto &s = f.frost;
  o << "FROST18 " << s.enabled << ' ' << s.locked.size() << ' ' << s.wait.size() << '\n';
  for (int k : s.locked)
    o << k << ' ';
  o << '\n';
  for (auto [x, t] : s.wait)
    o << x << ' ' << std::max<int64_t>(0, t - s.clock) << '\n';
}
inline void readFrost(std::istream &i, Flow &f, const World &p, const generation::Planet &base) {
  int on, n, q;
  std::string tag;
  if (!(i >> tag >> on >> n >> q) || tag != "FROST18" || on < 0 || on > 1 || n < 0 || q < 0 ||
      n > f.w || q > f.w || n + q > f.w || (!on && (n || q)))
    throw std::runtime_error("Invalid frost header");
  if (on) {
    f.frost.attach(f, base, true);
    f.frost.wait.clear();
    f.frost.clock = 0;
  } else
    f.frost = Frost{};
  int previous = -1;
  for (int j = 0; j < n; ++j) {
    int k;
    if (!(i >> k) || k <= previous || k < 0 || k >= f.w * f.h || !f.frost.cols.count(k % f.w) ||
        f.frost.cols.at(k % f.w).lid >= 0 || f.frost.cols.at(k % f.w).top != k ||
        !f.frost.skyBed(f, p, k) || f.active.index.count(k))
      throw std::runtime_error("Invalid frost lid");
    f.frost.close(f, f.frost.cols.at(k % f.w));
    previous = k;
  }
  for (int j = 0; j < q; ++j) {
    int x, t;
    if (!(i >> x >> t) || x < 0 || x >= f.w || t < 0 || t > 120)
      throw std::runtime_error("Invalid frost queue");
    f.frost.wait.push_back({x, t});
  }
  f.frost.validate(f, p, base);
}

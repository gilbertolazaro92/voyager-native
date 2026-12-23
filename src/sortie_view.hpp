#pragma once
#include "orbital_art.hpp"
#include "sortie_settlement.hpp"
//278 Escena del combate espacial de 1.8.4: flight_art.js (fondo, vuelo, cuadro),
// flight_visual.js (estelas y reactores), flight_rig.js (despliegue del AC-01),
// contact_art.js (contacto y desenlaces) y boarding_art.js (abordaje y perdidas).
// Solo lectura de Sortie/Record: la memoria de este objeto es puramente visual.
// Adaptado al port: el laser va en ESPACIO y el buscador en E (no hay selector de
// arma), la alarma y el despliegue avanzan solos, y las ordenes son 2, 3 e INTRO.
// Los carteles dicen lo que hace el port: tras liquidar, el viaje SIGUE al destino (el
// original vuelve al origen o remolca al ultimo puerto; eso no esta portado).
// Fuera: satelites, canones, estacion y aterrizaje de fortaleza (orden del usuario).
namespace vy::orbital {
struct SortieInfo {
  std::string to;
  uint32_t serial = 0;
  const ledger::Boarding *board = nullptr;
  double seconds = 0;  // reloj de presentacion: solo anima pantallas ya congeladas
};
class SortieView {
 public:
  static constexpr int W = 480, H = 270;
  static constexpr double RIG_TIME = 3.6, SX = W / 400., SY = H / 210.;
  struct Label {
    std::string text;
    int x, y, size, width;
  };
  struct Reactor {
    double x, y, start;
    int seed;
  };
  std::vector<Label> labels;  // lo ultimo escrito; lo usan las pruebas de encuadre
  const std::vector<Reactor> &reactors() const { return reactors_; }
  size_t trails() const { return trails_.size(); }

  const Raster &render(const sortie::Sortie &f, const SortieInfo &info) {
    labels.clear();
    if (&f != owner_ || f.clock < clock_ || f.issued < issued_) {
      reactors_.clear();
      trails_.clear();
      phase_.clear();
    }
    owner_ = &f;
    clock_ = f.clock;
    issued_ = f.issued;
    if (phase_ != f.phase) {
      phase_ = f.phase;
      since_ = info.seconds;
    }
    still_ = std::max(0., info.seconds - since_);
    Pen c(canvas_);
    if (f.phase == "boarding") {
      boarding(c, f, info);
      return canvas_.r;
    }
    const bool morph = f.phase == "morph";
    const double rig = bound(f.age / sortie::MORPH_SECONDS);
    backdrop(c, f.clock + (morph ? rig * RIG_TIME : 0));
    c.save();
    c.scale(SX, SY);
    if (morph) {
      const double close = fighter::phase(rig, .7, 1);
      ship(c, 202 + (f.x - 202) * close, 107 + (f.y - 107) * close, 1.6 + 2.7 * (1 - close), f, rig);
      c.restore();
      slate(c, rig);
      return canvas_.r;
    }
    if (f.phase == "fly" && f.age < .7) {
      // Llamarada de entrega: silueta legible en el primer instante de control.
      const double h = 1 - f.age / .7;
      c.s.alpha = .28 + h * .52;
      block(c, f.x - 40, f.y - 3, 13 + h * 8, 3, "#75c7c8");
      block(c, f.x - 33, f.y - 1, 8 + h * 5, 2, ICE);
      c.s.alpha = 1;
    }
    for (const auto &e : f.foes) foe(c, e, f.stock && f.stock->missiles > 0 && f.hasLock && e.id == f.lock, !f.sim);
    const double now = observe(f);
    for (size_t i = 0; i < f.bolts.size(); ++i) fx::bolt(c, f.bolts[i], f.clock, trailOf(f.bolts[i]));
    for (const auto &z : reactors_) fx::reactor(c, z.x, z.y, now - z.start, 1, z.seed);
    if (f.flash > .14) {
      L(c, f.x - 22, f.y - 10, f.x - 26, f.y, MINT);
      L(c, f.x - 26, f.y, f.x - 22, f.y + 9, ICE);
    }
    ship(c, f.x, f.y, 1.6, f, f.phase == "alert" ? 0 : 1);
    c.restore();
    for (const auto &p : f.sparks)
      if (p.metal) text(c, "+1 Fe  +1 Cu", std::min(358., p.x) * SX, (p.y - 15 - p.t * 12) * SY, MINT, 1, 'c');
    hud(c, f);
    if (f.phase != "fly") contact(c, f, info, now);
    return canvas_.r;
  }

 private:
  static constexpr const char *NIGHT = "#101c2b", *INK = "#172c37", *STEEL = "#516d77", *PALE = "#ede4cc", *MINT = "#9edccf", *ICE = "#c9f7ed", *ORANGE = "#eda56d";
  startup::Canvas canvas_{W, H};
  Raster sky_;
  fighter::Hull hull_;
  const sortie::Sortie *owner_ = nullptr;
  double clock_ = 0, since_ = 0, still_ = 0;
  int issued_ = 0;
  std::string phase_;
  std::vector<Reactor> reactors_;
  std::vector<std::vector<Pt>> trails_;
  std::map<std::string, Raster> sprites_;

  static void block(Pen &c, double x, double y, double w, double h, const char *col) {
    if (w > 0 && h > 0) c.rect(jr(x), jr(y), jr(w), jr(h), col);
  }
  void text(Pen &c, const std::string &s, double x, double y, const char *col, int k = 1, char align = 'l') {
    const int n = int(startup::unicode(s).size()), wide = n ? (n * 6 - 1) * k : 0;
    if (align == 'c') x -= wide / 2.;
    if (align == 'r') x -= wide;
    const int xx = jr(x), yy = jr(y);
    labels.push_back({s, xx, yy, k, wide});
    startup::text(c.out, s, xx, yy, k, col, false, true);
  }
  static std::string shorten(const std::string &s, double width) {
    auto q = startup::unicode(s);
    const size_t room = size_t(std::max(0., std::floor((width + 1) / 6)));
    if (q.size() <= room) return s;
    std::string out;
    size_t n = 0;
    for (size_t i = 0; i < s.size() && n + 2 < room; ++n)
      do out += s[i++];
      while (i < s.size() && (uint8_t(s[i]) & 0xc0) == 0x80);
    return out + "..";
  }
  static void cut(Pen &c, double x, double y, double w, double h, const char *col) {
    block(c, x + 2, y, w - 4, h, col);
    block(c, x, y + 2, 2, h - 4, col);
    block(c, x + w - 2, y + 2, 2, h - 4, col);
    block(c, x + 1, y + 1, 1, h - 2, col);
    block(c, x + w - 2, y + 1, 1, h - 2, col);
  }
  static void plate(Pen &c, double x, double y, double w, double h, const char *fill, const char *rim) {
    cut(c, x, y, w, h, "#122128");
    cut(c, x + 1, y + 1, w - 2, h - 2, fill);
    block(c, x + 3, y + 1, w - 6, 1, rim);
    block(c, x + 3, y + h - 2, w - 6, 1, "#15272e");
  }
  void backdrop(Pen &c, double t) {
    if (!sky_.w) {
      startup::Canvas art(400, 210);
      Pen b(art);
      auto grey = [](int i) {
        char z[8];
        std::snprintf(z, sizeof z, "#%02x%02x%02x", 16 + i, 29 + i, 43 + i);
        return std::string(z);
      };
      R(b, 0, 0, 400, 210, NIGHT);
      for (int i = 0; i < 14; i++) R(b, 0, 30 + i * 13, 400, 14, grey(i).c_str());
      for (int y = 56; y < 210; y++) {
        const double dy = y - 306, off = std::sqrt(std::max(0., 250 * 250 - dy * dy)), x = jr(377 - off), wide = jr(off * 2);
        R(b, x, y, wide, 1, y % 17 < 3 ? "#394654" : "#334351");
        R(b, x, y, std::min(wide, 3.), 1, "#6a7778");
        if (wide > 8) R(b, x + 3, y, 4, 1, "#485863");
        if (wide > 19) block(b, x + 10, y, std::max(0., std::min(wide - 20, 10 + (std::sin(y * .09) + std::cos(y * .04)) * 7)), 1, "#3f505b");
      }
      for (int i = 0; i < 160; i++) {
        const int x = (i * 137 + 17 * i * i) % 397, y = (i * 83 + 13 * i * i) % 201;
        if ((x - 377) * (x - 377) + (y - 306) * (y - 306) < 250 * 250) continue;
        R(b, x, y, i % 9 == 0 ? 2 : 1, 1, i % 6 == 0 ? "#aab8b8" : "#5b7180");
      }
      startup::Canvas wide(W, H);
      Pen p(wide);
      p.scale(SX, SY);
      p.image(art.r, 0, 0);
      sky_ = std::move(wide.r);
    }
    canvas_.r = sky_;
    for (int i = 0; i < 26; i++) {
      const double x = std::fmod(std::fmod(i * 71 - t * (8 + (i % 4) * 7), 410.) + 410, 410.);
      R(c, x * SX, ((23 + i * 67) % 197) * SY, 1 + (i % 3), 1, i % 3 ? "#586d79" : "#98b4b3");
    }
  }
  // Estampa ya reducida al tamano de pantalla, colocada en pixel entero.
  template <class Paint> const Raster &sprite(const std::string &key, double w, double h, double sx, double sy, Paint paint) {
    auto it = sprites_.find(key);
    if (it == sprites_.end()) {
      if (sprites_.size() >= 256) sprites_.clear();
      startup::Canvas small(int(std::ceil(w * sx)) + 1, int(std::ceil(h * sy)) + 1);
      Pen p(small);
      p.scale(sx, sy);
      paint(p);
      it = sprites_.emplace(key, std::move(small.r)).first;
    }
    return it->second;
  }
  static void stamp(Pen &c, const Raster &im, double x, double y) {
    const auto p = c.at(x, y);
    const int l = jr(p[0]), t = jr(p[1]);
    for (int j = 0; j < im.h; ++j)
      for (int i = 0; i < im.w; ++i) {
        const auto *q = im.data.data() + (size_t(j) * im.w + i) * 4;
        if (q[3]) c.put(l + i, t + j, {q[0], q[1], q[2]}, c.s.alpha * q[3] / 255.);
      }
  }
  void ship(Pen &c, double x, double y, double k, const sortie::Sortie &f, double progress) {
    const bool morph = f.phase == "morph";
    const double kk = k * fighter::SCALE;
    // La pluma late con periodo 2pi/14 s: seis cuadros en bucle bastan y se reutilizan.
    if (morph) progress = std::floor(progress * 24 + .5) / 24;
    const double loop = eva::PI / 7 / 6, clock = morph ? progress * RIG_TIME : f.clock + (f.phase == "fly" ? 0 : still_);
    const double t = morph ? clock : (int(std::floor(clock / loop)) % 6) * loop;
    const double flash = f.phase == "fly" ? std::ceil(bound((f.laserCD - .11) / .07) * 4) / 4 : 0;
    const auto q = fighter::pose(progress, morph ? progress * 4 * eva::PI : f.spin, std::floor((1 - f.rail / sortie::TRACK_RELOAD) * 24 + 1e-9) / 24, f.stock ? f.stock->missiles : 0);
    char key[160];
    const int drum = int(std::floor(q.spin * 8 / (2 * eva::PI)));
    std::snprintf(key, sizeof key, "s%.4f %.3f %.3f %.3f %d %.3f %d %.3f %.2f", kk, q.wing, q.top, q.rail, drum, q.slide, int(q.loaded), t, flash);
    const auto &im = sprite(key, 344 * kk, 190 * kk, c.s.a, c.s.d, [&](Pen &p) { fighter::draw(p, hull_, 177 * kk, 89 * kk, kk, q, t, flash); });
    stamp(c, im, jr(x - 177 * kk), jr(y - 89 * kk));
  }
  void alien(Pen &c, double x, double y, double k, escort::Look o) {
    o.charge = std::floor(bound(o.charge) * 8) / 8;
    o.hit = o.hit > 0;
    if (o.mark >= 0) o.mark %= 3;
    const int flame = jr(5 + 4 * std::sin(o.time * 9)), blink = (std::sin(o.time * 2) + 1) * .5 > .65;
    char key[96];
    std::snprintf(key, sizeof key, "e%.4f %.3f %d %d %d %d", k, o.charge, int(o.hit), int(o.mark), flame, blink);
    const double wide = 190 * k + 24, tall = 120 * k + 16;  // las muescas opticas salen del casco
    const auto &im = sprite(key, wide, tall, c.s.a, c.s.d, [&](Pen &p) { escort::draw(p, 86 * k + 12, 58 * k + 8, k, o); });
    stamp(c, im, jr(x - 86 * k) - 12, jr(y - 58 * k) - 8);
  }
  void foe(Pen &c, const sortie::Foe &e, bool lock, bool live) {
    const double x = jr(e.x), y = jr(e.y);
    alien(c, x, y, escort::SCALE, {e.age, std::max(0., 1 - e.shot / .55), e.flash, live ? e.id : -1});
    if (e.flash > 0) fx::littleHit(c, x - 6, y, 1 - e.flash / .16);
    if (!lock) return;
    for (int sign : {-1, 1}) {
      R(c, x - 16, y + sign * 10, 4, 1, MINT);
      R(c, x + 14, y + sign * 10, 4, 1, MINT);
      R(c, x - 16, y + sign * 10 - (sign > 0 ? 2 : 0), 1, 3, MINT);
      R(c, x + 17, y + sign * 10 - (sign > 0 ? 2 : 0), 1, 3, MINT);
    }
  }
  // flight_visual.js. Las chispas y los proyectiles nativos no tienen identidad: una
  // chispa se reconoce por lugar e instante de origen, y una estela por cercania.
  double observe(const sortie::Sortie &f) {
    const double now = f.clock + (f.phase == "result" ? still_ : 0);
    for (size_t i = 0; i < f.sparks.size(); ++i) {
      const auto &p = f.sparks[i];
      const double start = f.clock - p.t;
      const bool known = std::any_of(reactors_.begin(), reactors_.end(), [&](const Reactor &z) { return z.x == p.x && z.y == p.y && std::abs(z.start - start) < .05; });
      if (!known && now - start < fx::REACTOR_LIFE) reactors_.push_back({p.x, p.y, start, std::max(0, f.down - int(f.sparks.size()) + int(i))});
    }
    reactors_.erase(std::remove_if(reactors_.begin(), reactors_.end(), [&](const Reactor &z) { return now - z.start >= fx::REACTOR_LIFE; }), reactors_.end());
    std::vector<std::vector<Pt>> next;
    for (const auto &b : f.bolts) {
      if (b.k != 'm') continue;
      const Pt tail = tailOf(b);
      size_t best = trails_.size();
      double near = 24;
      for (size_t i = 0; i < trails_.size(); ++i)
        if (!trails_[i].empty()) {
          const double d = std::hypot(trails_[i].back()[0] - tail[0], trails_[i].back()[1] - tail[1]);
          if (d < near) near = d, best = i;
        }
      std::vector<Pt> dots;
      if (best < trails_.size()) dots.swap(trails_[best]);
      if (dots.empty() || near > 2.8) dots.push_back(tail);
      if (dots.size() > 9) dots.erase(dots.begin());
      next.push_back(std::move(dots));
    }
    trails_ = std::move(next);
    return now;
  }
  static Pt tailOf(const sortie::Bolt &b) {
    const double a = std::atan2(b.vy, b.vx), tail = 55 * fighter::SCALE;
    return {b.x - tail * std::cos(a), b.y - tail * std::sin(a)};
  }
  const std::vector<Pt> *trailOf(const sortie::Bolt &b) const {
    if (b.k != 'm') return nullptr;
    const Pt tail = tailOf(b);
    for (const auto &dots : trails_)
      if (!dots.empty() && std::hypot(dots.back()[0] - tail[0], dots.back()[1] - tail[1]) <= 2.8) return &dots;
    return nullptr;
  }
  static int own(const sortie::Sortie &f) {
    return int(std::count_if(f.bolts.begin(), f.bolts.end(), [](const sortie::Bolt &b) { return b.k != 'e'; }));
  }
  void hud(Pen &c, const sortie::Sortie &f) {
    block(c, 0, 0, W, 18, INK);
    text(c, f.sim ? "SIM / 03" : "AC / 01", 6, 6, MINT);
    if (!f.stock) return;
    const auto &a = *f.stock;
    int bx = 84;
    for (int i = 0; i < 2; ++i) {
      const double value = i ? a.shield / 50. : a.hull / 100.;
      text(c, i ? "ESCUDO" : "CASCO", bx, 6, PALE);
      const int at = bx + (i ? 40 : 34);
      block(c, at, 6, 46, 5, STEEL);
      block(c, at, 6, 46 * bound(value), 5, i ? MINT : ORANGE);
      bx = at + 58;
    }
    if (f.phase != "fly") return;
    const std::string arms[] = {"ESPACIO LASER " + std::to_string(a.laser), "E MISIL " + std::to_string(a.missiles)};
    for (int i = 0; i < 2; ++i) {
      const int x = 6 + i * 124;
      const bool ready = i ? a.missiles > 0 && f.rail <= 0 : a.laser > 0;
      plate(c, x, 21, 120, 14, ready ? "#38534e" : INK, ready ? MINT : STEEL);
      text(c, arms[i], x + 60, 25, ready ? ICE : (i ? a.missiles : a.laser) ? PALE : ORANGE, 1, 'c');
      if (i && f.rail > 0 && a.missiles > 0) block(c, x + 3, 33, 114 * bound(1 - f.rail / sortie::TRACK_RELOAD), 1, MINT);
    }
    text(c, std::to_string(f.down) + " / " + std::to_string(sortie::goalOf(f)) + "  Contactos", W - 5, H - 11, ICE, 1, 'r');
    if (!a.laser && !a.missiles) {
      const bool last = own(f) > 0;
      plate(c, W / 2 - 112, 40, 224, 17, INK, ORANGE);
      text(c, last ? "Sin municion: ultima salva en vuelo" : "Sin municion / INTRO: abordaje", W / 2, 45, ORANGE, 1, 'c');
    } else
      text(c, "Flechas: mover", 6, H - 11, STEEL);
  }
  void slate(Pen &c, double p) {
    block(c, 0, 0, W, 18, "#192937");
    text(c, "VT-02 / AC-01", 7, 6, "#a2eee1");
    text(c, "Cambio de perfil", W - 7, 6, "#e9e3c8", 1, 'r');
    const char *names[] = {"Sellar cabina", "Extender alas", "Girar tambor", "Armar soporte"};
    const int i = std::min(3, int(std::floor(p * 4)));
    text(c, "0" + std::to_string(i + 1) + " / " + names[i], 8, H - 27, "#e9e3c8");
    for (int j = 0; j < 4; ++j) block(c, 8 + j * 26, H - 13, 24, 3, j <= i ? "#f3ab6c" : "#364852");
  }
  void scope(Pen &c, double x, double y, double w, double h, double age) {
    const char *dark = "#29434b", *edge = "#587779", *amber = "#ffb173";
    block(c, x, y, w, h, "#101f2c");
    const double cx = jr(x + w * .2), cy = jr(y + h * .58), far = std::ceil(w * 1.23), a = std::sin(age * 1.45) * .32;
    for (int i = 0; i < w; i += 11)
      for (int j = 0; j < h; j += 9) block(c, x + i, y + j, 1, 1, dark);
    c.save();
    c.clip(x, y, w, h);
    for (int i = 1; i <= 4; ++i)
      for (int k = 0; k < 14; ++k) {
        const double r = i * w * .21, p = -.8 + 1.58 * k / 14, q = -.8 + 1.58 * (k + 1) / 14;
        L(c, cx + r * std::cos(p), cy + r * std::sin(p), cx + r * std::cos(q), cy + r * std::sin(q), i == 3 ? edge : dark);
      }
    L(c, cx, cy, cx + far * std::cos(a), cy + far * std::sin(a), edge);
    const double rows[] = {.46, .7, .32};
    for (int i = 0; i < 3; ++i) {
      const double px = jr(x + w * (.63 + i * .09)), py = jr(y + h * rows[i]);
      R(c, px - 3, py, 7, 1, amber);
      R(c, px, py - 3, 1, 7, amber);
      R(c, px, py, 2, 2, "#f7e9cc");
    }
    L(c, cx - 4, cy - 3, cx + 3, cy, "#a6e8ce");
    L(c, cx - 4, cy + 3, cx + 3, cy, "#a6e8ce");
    c.restore();
  }
  void readout(Pen &c, double x, double y, double w, double h, const sortie::Sortie &f, double now) {
    const char *amber = "#ffb173", *mint = "#a6e8ce", *ivory = "#f7e9cc", *edge = "#587779";
    block(c, x, y, w, h, "#101f2c");
    const double cy = jr(y + h * .5);
    for (double yy = y + 5; yy < y + h - 2; yy += 7) block(c, x + 3, yy, w - 6, 1, "#1a3039");
    if (f.result == "won") {
      if (!reactors_.empty()) {
        const auto &z = reactors_.back();
        c.save();
        c.clip(x, y, w, h);
        fx::reactor(c, x + w / 2, cy, now - z.start, std::min({1., (w - 3) / 70, (h - 4) / 49}), z.seed);
        c.restore();
        return;
      }
      const char *ids[] = {"scrap", "iron", "copper"};
      for (int i = 0; i < 3; ++i) {
        const double xx = jr(x + w * (i + .5) / 3);
        const int at = ledger::catalogIndex(ids[i]);
        cut(c, xx - 7, cy - 14, 14, 14, "#29434b");
        cut(c, xx - 5, cy - 12, 10, 10, at < 0 ? edge : items::catalog[at].color);
        block(c, xx - 3, cy - 11, 5, 1, ivory);
        text(c, "+" + std::to_string(i ? f.metalKills : 3), xx, cy + 5, mint, 1, 'c');
      }
    } else if (f.stock) {
      for (int i = 0; i < 2; ++i) {
        const double yy = cy - 8 + i * 14;
        block(c, x + 6, yy, w - 12, 5, "#29434b");
        block(c, x + 6, yy, (w - 12) * bound(i ? f.stock->shield / 50. : f.stock->hull / 100.), 5, i ? mint : amber);
      }
    }
  }
  void contact(Pen &c, const sortie::Sortie &f, const SortieInfo &info, double now) {
    const char *amber = "#ffb173", *mint = "#a6e8ce", *ivory = "#f7e9cc", *edge = "#587779", *dim = "#b3c9bd", *ink = "#172e39";
    const int w = 354, h = 158, x = (W - w) >> 1, y = (H - h) >> 1, left = x + 9, foot = y + h - 28, room = w - 18, rw = 102, sy = y + 49, bottom = foot - 5;
    const bool signal = f.phase == "alert", hold = f.phase == "hold", won = f.result == "won", dry = f.stock && !f.stock->laser && !f.stock->missiles && !own(f);
    c.s.alpha = .72;
    c.rect(0, 0, W, H, "#08131c");
    c.s.alpha = 1;
    plate(c, x, y, w, h, ink, edge);
    block(c, x + 3, y + 3, w - 6, 16, "#29434b");
    text(c, "AC-01  /  ENLACE ORBITAL", left, y + 8, mint);
    text(c, "R " + std::string(info.serial < 10 ? "0" : "") + std::to_string(info.serial), x + w - 8, y + 8, dim, 1, 'r');
    text(c, signal ? "Contacto en ruta" : hold ? dry ? "Sin municion" : "Vuelo en pausa" : won ? "Ruta despejada" : "Casco a cero", left, y + 26, ivory, 2);
    if (signal) scope(c, left, sy, rw, bottom - sy, still_);
    else readout(c, left, sy, rw, bottom - sy, f, now);
    const int tx = left + rw + 8, tw = room - rw - 8;
    std::string head = "NAV / 03", aa, bb, cc;
    std::vector<std::string> keys;
    if (signal) {
      head = "RADAR / 03";
      aa = "Tres firmas por estribor.";
      bb = "Destino: " + info.to;
      cc = "ESPACIO: laser  E: buscador";
      keys = {dry ? "INTRO / Abordaje" : "El AC-01 se despliega", "3 / Evitar combate"};
      if (dry) keys.pop_back();
    } else if (hold) {
      head = "NAV / 02";
      aa = "El viaje sigue a " + info.to;
      bb = "Se conserva el desgaste.";
      keys = {dry ? "INTRO / Abordaje" : "3 / Dejar el combate"};
    } else if (won) {
      const auto n = std::to_string(f.metalKills);
      aa = "3 chatarras / " + n + " Fe / " + n + " Cu";
      bb = "Continuar a " + info.to;
      keys = {"INTRO / Recoger y seguir"};
    } else {
      aa = "AC-01 fuera de servicio.";
      bb = "Casco 0. Carga intacta.";
      keys = {"INTRO / Seguir el viaje"};
    }
    text(c, head, tx, sy + 2, amber);
    text(c, shorten(aa, tw), tx, sy + 15, ivory);
    text(c, shorten(bb, tw), tx, sy + 28, dim);
    if (!cc.empty()) text(c, shorten(cc, tw), tx, bottom - 10, mint);
    const int gap = 4, bw = (room - gap * (int(keys.size()) - 1)) / int(keys.size());
    for (size_t i = 0; i < keys.size(); ++i) {
      const int bx = left + int(i) * (bw + gap);
      const bool hot = !signal || i || dry;
      plate(c, bx, foot, bw, 21, hot ? "#3d544e" : ink, hot ? mint : edge);
      if (hot) block(c, bx + 2, foot + 3, 2, 15, amber);
      text(c, shorten(keys[i], bw - 9), bx + bw / 2., foot + 7, ivory, 1, 'c');
    }
  }
  void boarding(Pen &c, const sortie::Sortie &f, const SortieInfo &info) {
    const char *night = "#08151e", *ink = "#182e3b", *mint = "#a9e2d1", *gold = "#efbc81", *paper = "#eee5d2";
    const int w = 414, x = (W - w) >> 1;
    const double u = bound(f.age / ledger::boardTime(false));
    block(c, 0, 0, W, H, night);
    block(c, x, 4, w, 16, ink);
    text(c, "AC-01 / ABORDAJE", x + 6, 9, gold);
    if (u < 1) {
      c.save();
      c.translate(x, H * .52);
      c.scale(w / 400., 1.2);
      for (int j = 0; j < 56; ++j) R(c, (j * 67) % 396, ((j * 41) % 100) - 50, 1, 1, "#556877");
      const double to = 321 - std::min(1., u / .4) * 88;
      ship(c, 99, 0, 1.85, f, 1);
      alien(c, to, -8, .51, {u * 4, 0, 0, -1});
      if (u > .34) {
        // La esclusa nace en el casco y el tubo telescopico llega al collar enemigo.
        const double gate = std::min(1., (u - .34) / .18), left = 135, right = to - 31, end = jr(left + (right - left) * gate), width = end - left;
        R(c, left - 7, -3, 10, 9, "#22313c");
        R(c, left - 4, -5, 6, 12, "#a5b1ad");
        block(c, left, -3, width, 7, "#3b5058");
        block(c, left, -3, width, 1, "#e9c692");
        block(c, left, 3, width, 1, "#21313b");
        for (double rib = left + 4; rib < end - 1; rib += 8) R(c, rib, -3, 1, 7, "#657479");
        R(c, end - 2, -5, 4, 11, "#9aa5a4");
        R(c, right, -10, 5, 13, "#484459");
        R(c, right + 1, -5, 3, 7, "#be9b83");
        if (u > .61)
          for (int j = 0; j < 3; ++j) {
            const double k = std::fmod((u - .61) * 2.4 + j / 3., 1.), xx = jr(left + 4 + k * (right - left - 10));
            R(c, xx, -2, 5, 4, "#dda264");
            R(c, xx + 1, -1, 1, 2, "#705444");
          }
      }
      c.restore();
      text(c, u < .38 ? "Intercepcion" : u < .61 ? "Esclusas acopladas" : "Transfiriendo carga", W / 2, H - 31, mint, 1, 'c');
      return;
    }
    struct Row {
      int at, pack, hold;
    };
    std::vector<Row> rows;
    int packs = 0, holds = 0;
    if (info.board)
      for (int i = 0; i < int(std::size(items::catalog)); ++i) {
        auto n = [&](const std::map<std::string, int> &m) {
          auto it = m.find(items::catalog[i].id);
          return it == m.end() ? 0 : it->second;
        };
        const int a = n(info.board->pack), b = n(info.board->hold);
        packs += a;
        holds += b;
        if (a || b) rows.push_back({i, a, b});
      }
    const size_t count = size_t((H - 103) / 13), pages = std::max<size_t>(1, (rows.size() + count - 1) / count), page = size_t(still_ / 4) % pages;
    text(c, "Perdidas por material" + (pages > 1 ? "  " + std::to_string(page + 1) + " / " + std::to_string(pages) : std::string()), x + 5, 27, paper);
    text(c, "Mochila", x + w * .68, 42, gold, 1, 'c');
    text(c, "Bodega", x + w * .89, 42, mint, 1, 'c');
    block(c, x + 4, 52, w - 8, 1, "#4b6064");
    if (rows.empty()) text(c, "No se llevaron ninguna unidad.", x + 7, 62, paper);
    for (size_t i = page * count; i < std::min(rows.size(), (page + 1) * count); ++i) {
      const int y = 58 + int(i - page * count) * 13;
      block(c, x + 6, y + 1, 4, 5, items::catalog[rows[i].at].color);
      text(c, shorten(plain(items::catalog[rows[i].at].es), w * .56), x + 15, y, paper);
      text(c, std::to_string(rows[i].pack), x + w * .68, y, gold, 1, 'c');
      text(c, std::to_string(rows[i].hold), x + w * .89, y, mint, 1, 'c');
    }
    const int ty = H - 42;
    block(c, x + 4, ty - 4, w - 8, 1, "#465b61");
    text(c, "Total perdido", x + 10, ty, paper);
    text(c, std::to_string(packs), x + w * .68, ty, gold, 1, 'c');
    text(c, std::to_string(holds), x + w * .89, ty, mint, 1, 'c');
    plate(c, x + w - 199, H - 25, 196, 21, "#344e52", gold);
    text(c, "INTRO / Seguir el viaje", x + w - 101, H - 18, paper, 1, 'c');
  }

 public:
  // La fuente de la interfaz no tiene vocales acentuadas: se escriben sin tilde.
  static std::string plain(const std::string &s) {
    static const std::pair<const char *, const char *> fold[] = {{"á", "a"}, {"é", "e"}, {"í", "i"}, {"ó", "o"}, {"ú", "u"}, {"ü", "u"}, {"ñ", "n"}, {"Á", "A"}, {"É", "E"}, {"Í", "I"}, {"Ó", "O"}, {"Ú", "U"}, {"Ñ", "N"}, {"·", "-"}, {"«", "\""}, {"»", "\""}};
    std::string out = s;
    for (auto [from, to] : fold)
      for (size_t at; (at = out.find(from)) != std::string::npos;) out.replace(at, std::strlen(from), to);
    return out;
  }
};
}  // namespace vy::orbital

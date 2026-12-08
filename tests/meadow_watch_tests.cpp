#include "../src/meadow_watch.hpp"
#include <iostream>
#include <memory>
#include <sstream>
#include <zlib.h>
using namespace vy;
static long checks = 0;
static double maxError = 0;
static std::string where;
static void ck(bool b, const std::string &s) {
  ++checks;
  if (!b) throw std::runtime_error(where + ": " + s);
}
static void near(double a, double b, const std::string &s) {
  double d = std::abs(a - b);
  maxError = std::max(maxError, d);
  ck(std::isfinite(d) && d < 2e-8, s + " got=" + std::to_string(a) + " expected=" + std::to_string(b));
}
static std::string unzip(const char *path) {
  gzFile f = gzopen(path, "rb");
  ck(f, std::string("Missing corpus ") + path);
  std::string all;
  char buf[65536]; int n;
  while ((n = gzread(f, buf, sizeof buf)) > 0) all.append(buf, n);
  ck(n == 0, "gzip read"); gzclose(f); return all;
}
static void fixture(generation::Planet &p, int f) {
  if (!f) return;
  auto &w = p.world;
  std::fill(w.tiles.begin(), w.tiles.end(), 0);
  std::fill(p.heights.begin(), p.heights.end(), 44);
  std::fill(w.surface.begin(), w.surface.end(), 704);
  std::fill(p.biomes.begin(), p.biomes.end(), generation::Prairie);
  w.spawnX = 72; p.trees.clear(); p.sterile = false;
  for (int y = 44; y < w.rows; ++y)
    for (int x = 0; x < w.cols; ++x) w.tiles[y * w.cols + x] = 1;
  if (f == 11)
    for (int y = 37; y < 44; ++y) w.tiles[y * w.cols + 48] = 1;
  if (f == 12)
    for (int y = 44; y < 50; ++y)
      for (int x = 53; x < 61; ++x) w.tiles[y * w.cols + x] = 0;
  if (f == 13)
    for (int x = 0; x < w.cols; ++x)
      if (x % 4) p.biomes[x] = generation::Template;
}
static void compare(const std::optional<watch::Plan> &a, const std::optional<watch::Plan> &b) {
  ck(bool(a) == bool(b), "plan existence");
  if (!b) return;
  ck(a->id == b->id && a->wheel == b->wheel && a->siteTx == b->siteTx, "plan identity");
  near(a->base, b->base, "base"); near(a->floor, b->floor, "floor"); near(a->phase, b->phase, "phase");
}
struct Frame { int t, facing, hp; double dt, x, y, y0, clock, rx, ry, spin; };
int main() {
 try {
  int risks = 0, cases = 0, plans = 0, wheels = 0, drones = 0, natural = 0, synthetic = 0, traces = 0;
  std::istringstream risk(unzip("reference/meadow-watch-1.6.7/risk.txt.gz"));
  uint32_t seed; std::string start; int count;
  while (risk >> seed >> start >> count) {
    where = "risk " + std::to_string(risks++);
    std::vector<catalog::Body> bodies; std::vector<int> expected;
    for (int i = 0; i < count; ++i) {
      catalog::Body b; int danger;
      ck(bool(risk >> b.id >> b.kind >> b.type >> b.seed >> danger), "risk parse");
      b.danger = 99; bodies.push_back(b); expected.push_back(danger);
    }
    auto before = bodies;
    catalog::assignRisk(bodies, start == "-" ? "" : start, seed);
    for (int i = 0; i < count; ++i) {
      auto &a = bodies[i]; auto &b = before[i];
      ck(a.danger == expected[i], "original danger");
      ck(a.id == b.id && a.kind == b.kind && a.type == b.type && a.seed == b.seed, "identity/order changed");
      if (a.kind != "planeta" || a.id == start) ck(a.danger == 0, "start/moon danger");
      a.danger = -5;
    }
    catalog::assignRisk(bodies, start == "-" ? "" : start, seed);
    for (int i = 0; i < count; ++i) ck(bodies[i].danger == expected[i], "risk idempotence");
  }
  std::map<int, std::vector<Frame>> motion;
  std::istringstream moves(unzip("reference/meadow-watch-1.6.7/motion.txt.gz"));
  int id; Frame a;
  while (moves >> id >> a.t >> a.dt >> a.x >> a.y >> a.y0 >> a.clock >> a.rx >> a.ry >> a.facing >> a.spin >> a.hp)
    motion[id].push_back(a);
  ck(moves.eof(), "motion parse");
  std::istringstream input(unzip("reference/meadow-watch-1.6.7/watch.txt.gz"));
  std::unique_ptr<generation::Planet> planet;
  std::string oldKey;
  std::map<std::pair<uint32_t,int>, std::optional<watch::Plan>> flatPlans;
  int wallChanges = 0, floorRows = 0;
  int width, base, f, mode, has, nsites;
  catalog::Body body;
  watch::Home h;
  while (input >> id >> body.seed >> body.type >> width >> base >> f >> body.kind >> body.danger >> h.x >> h.foot >> mode >> nsites) {
    where = "watch " + std::to_string(id); ++cases;
    std::vector<prairie::Site> sites;
    for (int i = 0; i < nsites; ++i) {
      prairie::Site s; ck(bool(input >> s.tx >> s.x >> s.y), "site parse"); sites.push_back(s);
    }
    ck(bool(input >> has), "presence parse");
    std::optional<watch::Plan> expected;
    if (has) {
      watch::Plan q; int wheel;
      ck(bool(input >> q.id >> wheel >> q.base >> q.floor >> q.phase >> q.siteTx), "plan parse");
      q.wheel = wheel; expected = q;
    }
    int before, after, empty, yes, no;
    ck(bool(input >> before >> after >> empty >> yes >> no), "reading parse");
    std::string key = std::to_string(body.seed) + body.type + "/" + std::to_string(width) + "/" + std::to_string(f);
    if (key != oldKey) {
      generation::Options o; o.seed = body.seed; o.type = body.type; o.width = width; o.baseWidth = base;
      planet = std::make_unique<generation::Planet>(o); fixture(*planet, f); oldKey = key;
    }
    auto &p = *planet; auto signature = generation::signature(p.world);
    auto result = watch::plan(body, p, h, sites); compare(result, expected);
    if (f == 10) flatPlans[{body.seed, mode}] = result;
    if (f == 11) {
      auto flat = flatPlans.at({body.seed, mode});
      if (result && flat && (result->siteTx != flat->siteTx || result->base != flat->base)) ++wallChanges;
    }
    watch::Survey survey(body);
    ck(int(survey.reading()) == before, "potential reading");
    compare(survey.inspect(p, h, sites), expected);
    ck(int(survey.reading()) == after, "surveyed reading");
    compare(survey.inspect(p, {0, 0}, {}), expected); // includes cached absence
    ck(int(survey.reading(std::vector<std::string>{})) == empty, "saved empty override");
    ck(int(survey.reading(std::vector<std::string>{"D/pradera/999"})) == yes, "saved watch override, including dead actors");
    ck(int(survey.reading(std::vector<std::string>{"D/surface/0"})) == no, "saved other override");
    watch::Survey unrelated(body);
    ck(int(unrelated.reading()) == before, "cache isolation");
    if (!f && mode == 0) {
      auto home = watch::home(p); near(home.x, h.x, "default landing"); near(home.foot, h.foot, "default door");
      compare(watch::plan(body, p), expected);
    }
    if (result) {
      ++plans; result->wheel ? ++wheels : ++drones; f ? ++synthetic : ++natural;
      ck(watch::eligible(body), "ineligible presence");
      ck(std::abs(wrapDelta(h.foot, result->base, p.world.width())) >= 18 * TILE, "ramp separation");
      ck(std::abs(wrapDelta(p.world.spawnX, result->base, p.world.width())) >= 15 * TILE, "spawn separation");
      auto robot = watch::instantiate(*result);
      ck(!robot.cave && robot.id == result->id && robot.wheel == result->wheel, "actor adapter");
      ck(robot.hp == 30 && !robot.paid && robot.state == 0 && robot.hunt == 0, "normal initial combat state");
      auto it = motion.find(id);
      if (it != motion.end()) {
        for (const auto &e : it->second) {
          if (e.t) { robot.clock += e.dt; robot.move(p.world, e.dt); }
          ++traces;
          if (f == 12 && robot.wheel && robot.y > robot.y0 + 1) ++floorRows;
          near(robot.x, e.x, "actor x"); near(robot.y, e.y, "actor y"); near(robot.y0, e.y0, "actor y0");
          near(robot.clock, e.clock, "actor clock"); near(robot.rx, e.rx, "actor rx"); near(robot.ry, e.ry, "actor ry");
          near(robot.spin, e.spin, "actor spin"); ck(robot.facing == e.facing && robot.hp == e.hp, "actor facing/hp");
        }
        motion.erase(it);
      }
    }
    ck(generation::signature(p.world) == signature, "survey/movement edited geology");
  }
  ck(input.eof(), "watch parse");
  ck(motion.empty(), "unconsumed actor traces");
  ck(risks == 2300 && cases == 3952 && plans == 444 && wheels == 201 && drones == 243 && natural == 72 && synthetic == 372 && traces == 14560 && wallChanges > 0 && floorRows > 0, "oracle coverage");
  std::cout << "WATCH47_PASS risks=" << risks << " cases=" << cases << " plans=" << plans << " wheels=" << wheels << " drones=" << drones << " natural=" << natural << " synthetic=" << synthetic << " motion=" << traces << " wallChanges=" << wallChanges << " unsupportedWheelRows=" << floorRows << " checks=" << checks << " maxError=" << maxError << '\n';
 } catch (const std::exception &e) { std::cerr << "WATCH47_FAIL " << e.what() << '\n'; return 1; }
}

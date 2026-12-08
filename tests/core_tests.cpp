#include "../src/core.hpp"
#include "../src/quality.hpp"
#include "../src/state.hpp"
#include <chrono>
#include <filesystem>
#include <iostream>
#include <sstream>
using namespace vy;
int checks = 0;
void check(bool ok, const std::string &msg) {
  checks++;
  if (!ok)
    throw std::runtime_error(msg);
}
void near(double a, double b, const std::string &msg, double eps = 1e-10) {
  check(std::abs(a - b) <= eps, msg + ": " + std::to_string(a) + " != " + std::to_string(b));
}
int main() {
  try {
    std::ifstream f("reference/golden.txt");
    check(bool(f), "Golden vectors exist");
    std::string line;
    uint32_t prev = 0;
    int last = -1;
    Rng rng{0};
    while (std::getline(f, line)) {
      std::istringstream in(line);
      std::string type;
      in >> type;
      if (type == "rng") {
        uint32_t seed;
        int i;
        double expected;
        in >> seed >> i >> expected;
        if (seed != prev || i != last + 1)
          rng = Rng(seed);
        near(rng.next(), expected, "JS mulberry32", 0);
        prev = seed;
        last = i;
      } else {
        double x, y, s, expected;
        in >> x >> y >> s >> expected;
        near(type == "hash" ? hash2(x, y, s) : noise2(x, y, s), expected, "JS " + type);
      }
    }
    World w;
    w.load("assets/world.bin");
    check(w.cols == 256 && w.rows == 234 && w.seed == 12345, "Original fixture identity");
    Actor a;
    a.x = w.spawnX;
    a.y = w.spawnY;
    a.vx = 45;
    std::ifstream coll("reference/collision.txt");
    check(bool(coll), "Collision vectors exist");
    for (int i = 0; i < 120; i++) {
      a.vy = std::min(160., a.vy + 106.16832 / 60);
      moveSuit(w, a, STEP);
      double x, y, vx, vy;
      int ground;
      check(bool(coll >> x >> y >> vx >> vy >> ground), "Read collision vector");
      near(a.x, x, "Collision X", 1e-8);
      near(a.y, y, "Collision Y", 1e-8);
      near(a.vx, vx, "Collision VX");
      near(a.vy, vy, "Collision VY");
      check(a.onGround == bool(ground), "Ground contact");
    }
    Player tracePlayer;
    tracePlayer.spawn(w);
    std::ifstream playerTrace("reference/player.txt");
    check(bool(playerTrace), "Original player trace exists");
    for (int i = 0; i < 360; i++) {
      tracePlayer.step(w, STEP, i < 120 ? 1 : i < 180 ? -1 : 0, i == 280, i >= 180 && i < 210);
      double x, y, vx, vy, fuel;
      int ground;
      check(bool(playerTrace >> x >> y >> vx >> vy >> fuel >> ground),
            "Read original stride vector");
      near(tracePlayer.x, x, "Stride X", 1e-7);
      near(tracePlayer.y, y, "Stride Y", 1e-7);
      near(tracePlayer.vx, vx, "Stride VX", 1e-7);
      near(tracePlayer.vy, vy, "Stride VY", 1e-7);
      near(tracePlayer.fuel, fuel, "Stride fuel", 1e-7);
      check(tracePlayer.onGround == bool(ground), "Stride ground contact");
    }
    near(wrap(-1, 4096), 4095, "Horizontal wrap");
    near(wrapDelta(4090, 5, 4096), 11, "Shortest seam distance");
    check(w.at(0, -1) == 0 && w.at(0, w.rows) == 9, "World boundaries");
    World m = w;
    int tx = 0, ty = 0;
    for (int y = 0; y < m.rows; y++)
      for (int x = 0; x < m.cols; x++)
        if (!ty && m.at(x, y) != 0 && m.at(x, y) != 9) {
          tx = x;
          ty = y;
        }
    int before = m.at(tx, ty);
    check(m.mine(tx, ty) == before && m.at(tx, ty) == 0, "Native tile removal");
    check(!m.mine(tx, ty), "No repeated removal");
    check(!m.mine(tx, m.rows - 1), "Bedrock is unbreakable");
    check(m.surface[tx] > ty * 16, "Column refresh after mining");
    near(miningTime(1), .44, "Original dirt timing");
    near(miningTime(3), .68, "Original stone timing");
    near(miningTime(13, true), 1.5, "Original chained crystal timing");
    check(inMiningRange(w, 8, 80, 3, 5), "Mining three tiles");
    check(!inMiningRange(w, 8, 80, 4, 5), "Mining four tiles rejected");
    check(inMiningRange(w, 8, 80, 255, 5), "Mining across seam");
    check(qualities[0].stars == 30 && qualities[0].clouds == 0 && qualities[0].maxParticles == 24,
          "Ultra low preset");
    check(qualities[5].stars == 150 && qualities[5].originalScale == 4 &&
              qualities[5].variants == 3,
          "Highest original preset");
    Player p;
    p.spawn(w);
    check(!occupied(w, p.x, p.y, p.w, p.h), "Spawn outside terrain");
    double x0 = p.x;
    for (int i = 0; i < 120; i++)
      p.step(w, STEP, 1, false, false);
    check(std::abs(wrapDelta(x0, p.x, w.width())) > 1, "Native locomotion");
    double fuel = p.fuel;
    for (int i = 0; i < 30; i++)
      p.step(w, STEP, 0, false, true);
    check(p.fuel < fuel, "Jet consumes fuel");
    auto temp =
        std::filesystem::temp_directory_path() /
        ("voyager-native-test-" +
         std::to_string(uint64_t(std::chrono::steady_clock::now().time_since_epoch().count())));
    std::filesystem::create_directories(temp);
    int bag[5] = {3, 4, 5, 0, 0};
    Player saved = p;
    savePrototype(temp / "slot.vyn", m, p, bag);
    p.x = 0;
    p.fuel = 0;
    int loaded[5] = {};
    loadPrototype(temp / "slot.vyn", w, p, loaded);
    near(p.x, saved.x, "Save position");
    near(p.fuel, saved.fuel, "Save jet fuel");
    check(w.at(tx, ty) == 0 && loaded[1] == 4, "Save terrain and inventory");
    auto old = w.tiles;
    atomicWrite(temp / "bad.vyn",
                "VOYAGER-NATIVE-PROTOTYPE 1\n12345 256 234\n0 0 100\n0 0 0 0 0\n999999999\n");
    bool rejected = false;
    try {
      loadPrototype(temp / "bad.vyn", w, p, loaded);
    } catch (...) {
      rejected = true;
    }
    check(rejected && w.tiles == old, "Corrupt saves rejected atomically");
    std::filesystem::remove_all(temp);
    std::cout << "PASS " << checks << " native assertions; " << sizeof(void *) * 8
              << "-bit. JS reference collision trace matched.\n";
    return 0;
  } catch (const std::exception &e) {
    std::cerr << "FAIL " << e.what() << '\n';
    return 1;
  }
}

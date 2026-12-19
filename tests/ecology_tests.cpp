#include "../src/save_repository.hpp"
#include "../src/vegetation_tool.hpp"
#include "ecology_fixture.hpp"
#include <iostream>
#include <sstream>
#include <zlib.h>
using namespace vy;
int checks = 0;
void check(bool b, const std::string &s) {
  ++checks;
  if (!b)
    throw std::runtime_error(s);
}
std::string unzip(const char *p) {
  auto f = gzopen(p, "rb");
  check(bool(f), "oracle open");
  std::string s;
  char b[32768];
  int n;
  while ((n = gzread(f, b, sizeof b)) > 0)
    s.append(b, n);
  check(n == 0 && gzclose(f) == Z_OK, "oracle gzip");
  return s;
}
void slots(std::istream &in, Inventory &v) {
  for (auto &s : v.slots)
    in >> s.id >> s.n >> s.favorite;
  check(bool(in) && v.valid(), "oracle slots");
}
std::string resign(std::string s) {
  s.resize(s.rfind("CHECKSUM "));
  return s + "CHECKSUM " + std::to_string(saveChecksum(s)) + "\n";
}
int main(int argc, char **argv) {
  try {
    if (argc == 4 && std::string(argv[1]) == "--fixture") {
      EcologyFixture f(argv[3]);
      atomicWrite(argv[2], f.raw());
      std::cout << std::setprecision(17) << f.aimX << ' ' << f.aimY << ' ' << f.index << ' '
                << f.tree << '\n';
      return 0;
    }
    World w;
    w.cols = 32;
    w.rows = 80;
    std::istringstream ops(unzip("reference/ecology-1.6.7/operations.gz"));
    std::string line;
    int count = 0;
    while (std::getline(ops, line)) {
      std::istringstream r(line);
      int mode, blocks, ground, tx, ty;
      std::string kind, drop;
      uint32_t seed;
      r >> mode >> kind >> blocks >> ground >> drop >> seed >> tx >> ty;
      Inventory bag;
      slots(r, bag);
      Rng random(seed);
      std::vector<generation::Tree> trees(3);
      std::vector<generation::Plant> plants(3);
      for (int i = 0; i < 3; i++) {
        trees[i].x = (i == 2 ? wrapi(tx + 1, 32) : tx) * 16 + 8;
        trees[i].y = (ty + (i == 1)) * 16;
        trees[i].kind = kind;
        trees[i].blocks = blocks;
        plants[i].x = trees[i].x;
        plants[i].y = trees[i].y;
        plants[i].drop = drop;
      }
      // 1.8.2 · Pre-clasificar el veredicto del lote combinado (misma regla
      // que la reserva real, con un RNG sonda para el golpe de semillas).
      int woodUnits = kind == "cactus" || kind == "seco" || kind == "muerto" ? 1 : 2;
      bool woodFits = bag.room(8) >= woodUnits;
      bool fits = true;
      if (mode == 0) {
        fits = false;
        if (woodFits) {
          Rng probe = random;
          std::vector<Drop> drops{{8, woodUnits}};
          if (probe.next() < .65)
            drops.push_back({11, 1 + (blocks >= 5)});
          fits = bag.canAddAll(drops);
        }
      } else if (mode == 1) {
        int id = ecology::dropItem(drop);
        fits = id < 0 || bag.canAddAll({{id, 1}});
      } else {
        // Espejo exacto de floraPlan: la celda x es wrapi(tx, cols) y cada
        // objeto cae en su celda por floor(x/TILE) (los árboles/plantas del
        // fixture pueden quedar fuera de la celda pedida para tx ajenos).
        int txw = wrapi(tx, w.cols);
        auto inCell = [&](const auto &o) {
          return !o.cut && int(std::floor(o.x / TILE)) == txw &&
                 int(std::floor(o.y / TILE)) == ty;
        };
        std::vector<Drop> drops;
        if (inCell(trees[0]))
          drops.push_back({8, 2});
        int id = ecology::dropItem(drop);
        if (inCell(plants[0]) && id >= 0)
          drops.push_back({id, 1});
        fits = drops.empty() || bag.canAddAll(drops);
      }
      auto beforeBag = bag;
      auto beforeTrees = trees;
      auto beforePlants = plants;
      uint32_t seedBefore = random.a;
      (void)seedBefore;
      auto out = mode == 0   ? ecology::chop(trees[0], bag, ground, random)
                 : mode == 1 ? ecology::collect(plants[0], bag)
                             : ecology::undermine(w, trees, plants, bag, tx, ty);
      int result;
      uint32_t state;
      r >> result >> state;
      // 1.8.2 · no-op rows: early return before any reservation or RNG use
      // (cut/grounded trees for mode 0; cut/empty/unknown drops for mode 1).
      bool noop = (mode == 0 && (beforeTrees[0].cut || !ground)) ||
                  (mode == 1 && (beforePlants[0].cut || beforePlants[0].drop.empty() ||
                                 ecology::dropItem(beforePlants[0].drop) < 0));
      if (noop) {
        check(!out.changed && !out.blocked && bag == beforeBag,
              "1.8.2 no-op leaves flora untouched and bag byte identical " + std::to_string(count));
        for (int i = 0; i < 3; i++) {
          int cut;
          r >> cut;
          (void)cut;
          check(trees[i].cut == beforeTrees[i].cut,
                "1.8.2 no-op leaves trees alone " + std::to_string(count));
        }
        for (int i = 0; i < 3; i++) {
          int cut;
          r >> cut;
          (void)cut;
          check(plants[i].cut == beforePlants[i].cut,
                "1.8.2 no-op leaves plants alone " + std::to_string(count));
        }
        Inventory expected;
        slots(r, expected); // consumido, descartado: hoy el no-op es version-defined
        (void)expected;
        check(random.a == seedBefore, "1.8.2 no-op consumes no random " + std::to_string(count));
        (void)result;
        (void)state;
        ++count;
        continue;
      }
      if (!fits) {
        // 1.8.2 · el lote completo no cabe: nada se corta ni se retira, no
        // hay botín inventado y la bolsa queda intacta. Para mode==0 la única
        // lectura de azar ocurre cuando la madera cabía; si ni cabía la
        // madera, el RNG no se toca.
        check(!out.changed && out.blocked, "1.8.2 refusal leaves object standing " + std::to_string(count));
        check(bag == beforeBag, "1.8.2 refusal leaves bag byte identical " + std::to_string(count));
        for (int i = 0; i < 3; i++) {
          int cut;
          r >> cut;
          check(trees[i].cut == beforeTrees[i].cut, "1.8.2 refusal leaves trees standing " + std::to_string(count));
        }
        for (int i = 0; i < 3; i++) {
          int cut;
          r >> cut;
          check(plants[i].cut == beforePlants[i].cut, "1.8.2 refusal leaves plants standing " + std::to_string(count));
        }
        Inventory expected;
        slots(r, expected); // consumido, descartado en filas de rechazo
        (void)expected;
        Rng snd = Rng(seedBefore);
        if (mode == 0 && woodFits)
          snd.next();
        check(random.a == snd.a, "1.8.2 refusal consumes only the unavoidable seed roll " + std::to_string(count));
        (void)result;
        (void)state;
        ++count;
        continue;
      }
      check(result < 0 || bool(result) == out.changed,
            "original harvest result " + std::to_string(count));
      check(state == random.a, "original random consumption");
      for (auto &t : trees) {
        int cut;
        r >> cut;
        check(t.cut == cut, "original tree cut");
      }
      for (auto &p : plants) {
        int cut;
        r >> cut;
        check(p.cut == cut, "original plant cut");
      }
      Inventory expected;
      slots(r, expected);
      check(bag == expected, "original botin/capacity/favorites " + std::to_string(count));
      ++count;
    }
    check(count == 6000, "operation coverage");
    std::istringstream hits(unzip("reference/ecology-1.6.7/hits.gz"));
    ecology::Tool tool;
    botany::Library lib;
    int hitCount = 0, hitDiffs = 0;
    while (std::getline(hits, line)) {
      std::istringstream r(line);
      int tree, phase, height, width, cut, forest, yes;
      std::string kind;
      double x, y, variant, ax, ay;
      r >> tree >> kind >> x >> y >> variant >> phase >> height >> width >> cut >> forest >> ax >>
          ay >> yes;
      std::vector<generation::Tree> ts;
      std::vector<generation::Plant> ps;
      if (tree) {
        generation::Tree t;
        t.kind = kind;
        t.x = int(x);
        t.y = int(y);
        t.variant = variant;
        t.phase = phase;
        t.height = height;
        t.width = width;
        t.cut = cut;
        ts.push_back(t);
      } else {
        generation::Plant p;
        p.kind = kind;
        p.x = int(x);
        p.y = int(y);
        p.variant = variant;
        p.cut = cut;
        p.drop = kind == "hueso" ? "" : kind == "cristalillo" ? "crystal" : "fiber";
        ps.push_back(p);
      }
      check(x == std::floor(x), "oracle positions match integral native generation");
      tool.destroy();
      auto got = tool.point(w, ts, ps, {bool(forest)}, lib, ax, ay);
      if (bool(got) != bool(yes)) {
        hitDiffs++;
        if (hitDiffs < 5)
          std::cerr << "hit diff " << line << " native=" << bool(got) << '\n';
      }
      ++hitCount;
    }
    check(hitDiffs == 0,
          "original vegetation point selection mismatches=" + std::to_string(hitDiffs));
    check(hitCount == 12000, "hit coverage");
    generation::Planet planet;
    auto base = planet.world;
    Player p;
    p.spawn(base);
    int bag[5]{};
    SaveMeta m;
    m.identity = identify(planet);
    m.inventory = Inventory{};
    m.cargoHold = Inventory(32);
    m.timestamp = 1234;
    ship::Access access;
    access.x = ship::berth(base, planet.trees, base.spawnX + 6 * TILE);
    access.y = ship::floor(base, access.x);
    ship::Passenger passenger;
    static_cast<Player &>(passenger) = p;
    m.surfaceShipX = access.x;
    m.access = ship::AccessState::capture(access, passenger);
    auto ts = planet.trees;
    auto ps = planet.plants;
    for (int scenario : {0, 1, 2}) {
      for (size_t i = 0; i < ts.size(); i++)
        ts[i].cut = scenario == 2 || (scenario == 1 && i % 2 == 0);
      for (size_t i = 0; i < ps.size(); i++)
        ps[i].cut = scenario == 2 || (scenario == 1 && i % 2 == 0);
      m.flora = ecology::capture(ts, ps, scenario == 2 ? 0 : 0xfefefefeu);
      auto raw = serializePrototype(base, p, bag, &m);
      auto rec = parsePrototype(raw);
      check(rec.version == 9 && rec.meta.flora.has_value(), "v9 written");
      validatePlayable(rec);
      auto next = base;
      Player q = p;
      SaveMeta loaded;
      int items[5]{};
      applyPrototype(rec, next, q, items, &loaded);
      auto trees = planet.trees;
      auto plants = planet.plants;
      ecology::install(*loaded.flora, trees, plants);
      check(serializePrototype(next, q, items, &loaded) == raw, "exact v9 roundtrip");
      check(loaded.flora->random == m.flora->random &&
                loaded.flora->cutTrees == m.flora->cutTrees &&
                loaded.flora->cutPlants == m.flora->cutPlants,
            "cuts and RNG retained");
      bool bad = false;
      try {
        applyPrototype(rec, next, q, items);
      } catch (...) {
        bad = true;
      }
      check(bad, "v9 unaware loader rejects");
      for (int fault = 0; fault < 4; fault++) {
        auto invalid = rec;
        if (fault == 0)
          invalid.meta.flora->trees++;
        if (fault == 1)
          invalid.meta.flora->cutPlants.push_back(invalid.meta.flora->plants);
        if (fault == 2)
          invalid.meta.flora.reset();
        if (fault == 3)
          invalid.meta.access->access.y += 1;
        bad = false;
        try {
          applyPrototype(invalid, next, q, items, &loaded);
        } catch (...) {
          bad = true;
        }
        check(bad && next.tiles == base.tiles && q.x == p.x &&
                  loaded.flora->random == m.flora->random,
              "failed v9 load transactional");
      }
      auto at = raw.find("TREECUT9 "), end = raw.find('\n', at);
      for (const auto &badLine :
           {std::string("TREECUT9 2 0 0"), std::string("TREECUT9 1 999999"),
            std::string("TREECUT9 1 -1"), std::string("TREECUT9 1 nan"), std::string("WRONG 0")}) {
        auto bytes = raw;
        bytes.replace(at, end - at, badLine);
        bad = false;
        try {
          parsePrototype(resign(bytes));
        } catch (...) {
          bad = true;
        }
        check(bad, "resigned malformed flora");
      }
    }
    {
      EcologyFixture f("plant");
      auto trees = f.planet.trees;
      auto plants = f.planet.plants;
      ecology::install(*f.meta.flora, trees, plants);
      std::vector<bool> forest;
      for (const auto &t : trees)
        forest.push_back(f.planet.biomes[wrapi(t.x / 16, f.planet.world.cols)] ==
                         generation::Template);
      // Layer order, target eligibility and tile precedence from the production arbiter.
      auto q = tool.point(f.planet.world, trees, plants, forest, lib, f.aimX, f.aimY);
      check(q && !q->tree && q->index == f.index, "plant pointer target");
      plants.push_back(plants[f.index]);
      auto overlap = tool.point(f.planet.world, trees, plants, forest, lib, f.aimX, f.aimY);
      check(overlap && overlap->index == plants.size() - 1,
            "reverse-order overlapping plant selection");
      plants.pop_back();
      ecology::Tool run;
      botany::Library library;
      auto eva = f.player;
      double swing = 0;
      auto step = [&](double dt, bool held, double x, double y) {
        return run.step(f.planet.world, trees, plants, forest, library, eva, dt, held, true, x, y,
                        0, true, swing);
      };
      bool owns = run.step(f.planet.world, trees, plants, forest, library, eva, .05, true, true,
                           f.aimX, f.aimY, 0, false, swing);
      check(!owns && !run.target, "terrain gesture owns arbitration");
      auto tileWorld = f.planet.world;
      int tx = int(f.aimX / TILE), ty = int(f.aimY / TILE);
      tileWorld.tiles[ty * tileWorld.cols + tx] = 7;
      owns = run.step(tileWorld, trees, plants, forest, library, eva, .05, true, true, f.aimX,
                      f.aimY, 0, true, swing);
      check(!owns && !run.target, "solid tile pointer priority over vegetation");
      check(step(.05, true, f.aimX, f.aimY) && run.target && run.progress > 0,
            "vegetation gesture starts");
      auto index = run.target->index;
      step(.05, true, f.aimX + 1000, f.aimY + 1000);
      check(run.target && run.target->index == index, "target locked while pointer drifts");
      step(.01, false, f.aimX, f.aimY);
      check(!run.target && !run.stopped && run.progress == 0, "release cancels progress");
      for (int n = 0; n < 40 && !run.completed; n++)
        step(1. / 60, true, f.aimX, f.aimY);
      check(run.completed && run.stopped, "harvest duration completes");
      step(.1, true, f.aimX, f.aimY);
      check(!run.completed && !run.ray, "held tool cannot chain vegetation");
      step(.01, false, f.aimX, f.aimY);
      step(.05, true, f.aimX, f.aimY);
      plants[index].cut = 1;
      step(.05, true, f.aimX, f.aimY);
      check(run.stopped && !run.completed,
            "destroyed target invalidates without duplicate completion");
    }
    // 1.8.2 (ronda-253): a full/limited bag refuses the whole operation.
    // Nothing is removed, no seeds are rolled and no stock appears.
    Inventory full;
    full.add(7, 1024);
    generation::Tree t;
    t.kind = "roble";
    t.blocks = 5;
    Rng random(77);
    auto state = random.a;
    auto out = ecology::chop(t, full, true, random);
    check(!out.changed && out.blocked && !t.cut && random.a == state,
          "full bag refuses the cut, tree stands, no RNG draw");
    check(!ecology::chop(t, full, true, random).changed && full.total() == 1024,
          "repeat stays refused without loot");
    // Exactly enough room for the joint lot: wood and seeds deliver together.
    Inventory roomy;
    roomy.add(7, 1024);
    roomy.removeAt(0, 7, 2);
    roomy.slots[0] = {8, 62, false};
    roomy.slots[1] = {11, 1, false};
    generation::Tree cactus;
    cactus.kind = "cactus";
    cactus.blocks = 2;
    Rng probe = random;
    double roll = probe.next();
    auto cactusOut = ecology::chop(cactus, roomy, true, random);
    check(cactusOut.changed && cactus.cut && cactusOut.wood == 1 &&
              cactusOut.seeds == (roll < .65 ? 1 : 0),
          "wood and seeds deliver together when both fit");
    // Exactly enough room for the wood but none for the seeds: when the roll
    // yields seeds the whole cut is refused; only seedless cuts proceed.
    Inventory edge;
    for (auto &s : edge.slots)
      s = {9, 64, false};
    edge.slots[0] = {8, 62, false};
    generation::Tree roble;
    roble.kind = "roble";
    roble.blocks = 5;
    Rng probe2 = random;
    double roll2 = probe2.next();
    auto edgeOut = ecology::chop(roble, edge, true, random);
    if (roll2 < .65)
      check(!edgeOut.changed && edgeOut.blocked && !roble.cut && edge.count(8) == 62,
            "seed lot does not fit: the whole cut is refused atomically");
    else
      check(edgeOut.changed && roble.cut && edgeOut.seeds == 0 && edge.count(8) == 64,
            "seedless roll with exact wood room succeeds");
    std::cout << "PASS " << checks << " ecology checks " << sizeof(void *) * 8
              << "-bit; original operations=" << count << " point queries=" << hitCount
              << " mismatches=" << hitDiffs << "; v9 cuts/RNG/rollback.\n";
  } catch (const std::exception &e) {
    std::cerr << "FAIL ecology: " << e.what() << '\n';
    return 1;
  }
}

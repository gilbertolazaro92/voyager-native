#include "../src/save_repository.hpp"
#include <iostream>
#include <set>
using namespace vy;
int checks = 0, snapshots = 0;
void check(bool b, const std::string &s) {
  ++checks;
  if (!b)
    throw std::runtime_error(s);
}
template <class F> void rejects(F f, const std::string &s) {
  bool bad = false;
  try {
    f();
  } catch (const std::exception &) {
    bad = true;
  }
  check(bad, s);
}
std::string resign(std::string s) {
  s.resize(s.rfind("CHECKSUM "));
  return s + "CHECKSUM " + std::to_string(saveChecksum(s)) + "\n";
}
int main() {
  try {
    generation::Planet planet;
    World w = planet.world;
    ship::Passenger p;
    ship::Access s;
    s.x = ship::berth(w, planet.trees, w.spawnX + 6 * TILE);
    s.y = ship::floor(w, s.x);
    p.putOnSurface(w, ship::foot(w, s.x) - 8);
    SaveMeta m;
    m.identity = identify(planet);
    m.inventory = Inventory{};
    m.cargoHold = Inventory(32);
    m.surfaceShipX = s.x;
    m.timestamp = 123456;
    int bag[5]{};
    auto root = std::filesystem::temp_directory_path() /
                ("voyager-access-save-" + std::to_string(getpid()));
    std::filesystem::create_directories(root);
    SaveRepository repo;
    repo.init(root);
    std::set<std::string> phases;
    std::string last, readyRaw;
    for (int frame = 0; frame < 660; frame++) {
      if (frame == 2)
        check(s.board(w, p), "board");
      if (s.seated() && s.elapsed > .15)
        s.exit();
      s.step(w, p, 1. / 60);
      bool sample = frame % 19 == 0 || s.phase != last;
      last = s.phase;
      phases.insert(s.phase);
      if (!sample)
        continue;
      m.access = ship::AccessState::capture(s, p);
      auto raw = serializePrototype(w, p, bag, &m);
      auto r = parsePrototype(raw);
      check(r.version == 8 && r.meta.access.has_value(), "v8 extension");
      Player loaded;
      loaded.spawn(w);
      World next = w;
      int restoredBag[5]{};
      SaveMeta restored;
      applyPrototype(r, next, loaded, restoredBag, &restored);
      auto pp = restored.access->passenger(loaded);
      auto ss = restored.access->access;
      check(serializePrototype(next, pp, restoredBag, &restored) == raw,
            "exact round trip " + s.phase);
      auto directS = s;
      auto directP = p;
      for (int i = 0; i < 24; i++) {
        double dt = i % 3 == 0 ? 1. / 30 : 1. / 60;
        directS.step(w, directP, dt);
        ss.step(next, pp, dt);
        auto a = m, b = restored;
        a.access = ship::AccessState::capture(directS, directP);
        b.access = ship::AccessState::capture(ss, pp);
        check(serializePrototype(w, directP, bag, &a) ==
                  serializePrototype(next, pp, restoredBag, &b),
              "uninterrupted vs restored replay " + s.phase);
      }
      rejects([&] { applyPrototype(r, next, loaded, restoredBag); },
              "legacy loader cannot silently lose v8");
      if (s.phase == "ready")
        readyRaw = raw;
      ++snapshots;
    }
    check(phases.size() == 7 && !readyRaw.empty(), "all reachable ground phases sampled");
    auto record = parsePrototype(readyRaw);
    auto loaded = record.motion;
    loaded.x = record.x;
    loaded.y = record.y;
    loaded.fuel = record.fuel;
    auto savedMeta = record.meta;
    auto hold = savedMeta.cargoHold->slots;
    for (int slot : {0, 3})
      repo.save(slot, w, loaded, bag, savedMeta, false, slot == 3);
    for (int slot : {0, 3}) {
      SaveMeta got;
      Player q;
      q.spawn(w);
      auto nw = w;
      repo.load(slot, nw, q, bag, &got);
      check(got.access && got.access->access.phase == "ready", "manual/auto continuation");
    }
    auto bank = decodeBank(encodeBank({{readyRaw, savedMeta.timestamp, 0}}, true), true);
    auto ids = repo.importEntries(bank, w, repo.bankRaw);
    check(ids.size() == 1 && repo.rawRecord(ids[0]) == readyRaw, "import preserves access bytes");
    auto exported = repo.exportEntries(ids);
    check(exported[0].raw == readyRaw, "export preserves access bytes");
    auto oldBank = repo.bankRaw;
    auto badRecord = record;
    badRecord.x = wrap(badRecord.x + 13, w.width());
    // Resigned transport can be structurally valid but off trajectory.
    auto badRaw = readyRaw;
    auto at = badRaw.find('\n', badRaw.find('\n') + 1) + 1;
    auto end = badRaw.find('\n', at);
    std::ostringstream header;
    header << std::setprecision(17) << badRecord.x << ' ' << record.y << ' ' << record.fuel;
    badRaw.replace(at, end - at, header.str());
    badRaw = resign(badRaw);
    check(parsePrototype(badRaw).version == 8, "geometry checked beyond parser");
    rejects([&] { repo.importEntries({{badRaw, savedMeta.timestamp, 0}}, w, oldBank); },
            "invalid import geometry");
    check(repo.readBankBytes() == oldBank, "invalid import preserves bank");
    for (int fault = 0; fault < 8; fault++) {
      auto r = record;
      if (fault == 0)
        r.meta.access->access.y += 1;
      if (fault == 1)
        r.x += 13;
      if (fault == 2)
        r.meta.access->access.phase = "flight";
      if (fault == 3)
        r.meta.access->evaScale = .9;
      if (fault == 4)
        r.meta.access->access.mooredWreck = true;
      if (fault == 5)
        r.broken.push_back(w.tiles.size());
      if (fault == 6)
        r.meta.access.reset();
      if (fault == 7)
        r.meta.access->access.clock = std::nan("");
      auto next = w;
      Player q = loaded;
      SaveMeta dest = savedMeta;
      int counters[5]{1, 2, 3, 4, 5};
      rejects([&] { applyPrototype(r, next, q, counters, &dest); }, "bad state rejected");
      check(next.tiles == w.tiles && next.surface == w.surface && q.x == loaded.x &&
                q.y == loaded.y && counters[0] == 1 && counters[4] == 5 &&
                dest.cargoHold->slots == hold && dest.access->access.phase == "ready",
            "failed load is transactional");
    }
    auto pos = readyRaw.find("ACCESS8 ");
    auto lineEnd = readyRaw.find('\n', pos);
    auto line = readyRaw.substr(pos, lineEnd - pos);
    std::istringstream words(line);
    std::vector<std::string> fields;
    std::string word;
    while (words >> word)
      fields.push_back(word);
    for (size_t i = 0; i < fields.size(); i++) {
      for (const auto &bad :
           {std::string("nan"), std::string("inf"), std::string("-1"), std::string("1e99")}) {
        if (i == 11 && bad == "-1")
          continue; // lastDelta is signed.
        auto values = fields;
        values[i] = bad;
        std::string replacement;
        for (auto &v : values)
          replacement += v + ' ';
        auto bytes = readyRaw;
        bytes.replace(pos, lineEnd - pos, replacement);
        rejects([&] { parsePrototype(resign(bytes)); },
                "resigned invalid ACCESS8 field " + std::to_string(i));
      }
    }
    // Exercise seam wrapping and supports excavated before the access begins.
    for (bool dug : {false, true}) {
      auto terrain = w;
      ship::Access state;
      state.x = dug ? s.x : .125;
      if (dug) {
        for (int col = int((state.x - 128) / TILE); col <= int((state.x + 128) / TILE); ++col) {
          int x = wrapi(col, terrain.cols);
          int top = int(terrain.surfaceAt((x + .5) * TILE) / TILE);
          for (int y = top; y < top + 4; ++y)
            terrain.mine(x, y);
        }
        auto stale = record;
        for (size_t n = 0; n < terrain.tiles.size(); ++n)
          if (terrain.tiles[n] != terrain.original[n])
            stale.broken.push_back(n);
        rejects([&] { validatePlayable(stale); }, "changed terrain invalidates stale support");
      }
      state.y = ship::floor(terrain, state.x);
      ship::Passenger eva;
      eva.putOnSurface(terrain, ship::foot(terrain, state.x));
      check(state.board(terrain, eva), "board seam/dug");
      std::set<std::string> visited;
      visited.insert(state.phase);
      for (int frame = 0; frame < 440; ++frame) {
        state.step(terrain, eva, frame % 2 ? 1. / 30 : 1. / 60);
        if (visited.insert(state.phase).second || frame % 41 == 0) {
          auto meta = m;
          meta.surfaceShipX = state.x;
          meta.access = ship::AccessState::capture(state, eva);
          auto bytes = serializePrototype(terrain, eva, bag, &meta);
          auto rec = parsePrototype(bytes);
          validatePlayable(rec);
          auto target = w;
          Player q;
          q.spawn(target);
          SaveMeta restored;
          applyPrototype(rec, target, q, bag, &restored);
          check(target.tiles == terrain.tiles && restored.access->access.x == state.x &&
                    q.x == eva.x && q.y == eva.y,
                "seam/dug restore edited world before access");
          ++snapshots;
        }
        if (state.seated() && state.elapsed > .1)
          state.exit();
        if (state.free())
          break;
      }
      check(visited.size() == 7, "seam/dug complete ground cycle");
    }
    // landed is a supported stationary alias, never a flight state.
    record.meta.access->access.phase = "landed";
    validatePlayable(record);
    savedMeta.access.reset();
    auto v7 = parsePrototype(serializePrototype(w, loaded, bag, &savedMeta));
    check(v7.version == 7 && !v7.meta.access, "v7 writer unchanged");
    // Explicit retained v3 reader, plus v4-v7 writers/readers without an access extension.
    for (int version : {4, 5, 6, 7}) {
      auto legacy = savedMeta;
      if (version < 7)
        legacy.surfaceShipX.reset();
      if (version < 6)
        legacy.cargoHold.reset();
      if (version < 5)
        legacy.inventory.reset();
      auto bytes = serializePrototype(w, loaded, bag, &legacy);
      auto rec = parsePrototype(bytes);
      check(rec.version == version, "legacy native version retained");
      validatePlayable(rec);
      if (version == 4) {
        auto at = bytes.find("EVA4 ");
        bytes.erase(at, bytes.find('\n', at) - at + 1);
        bytes.replace(0, bytes.find('\n'), "VOYAGER-NATIVE-PROTOTYPE 3");
        auto v3 = parsePrototype(resign(bytes));
        check(v3.version == 3, "retained v3 parser");
        validatePlayable(v3);
      }
    }
    std::filesystem::remove_all(root);
    std::cout << "PASS " << checks << " ground-access save checks " << sizeof(void *) * 8
              << "-bit; snapshots=" << snapshots
              << " replay24/mixed30-60Hz; v8 transaction/import/manual/auto.\n";
  } catch (const std::exception &e) {
    std::cerr << "FAIL access save: " << e.what() << '\n';
    return 1;
  }
}

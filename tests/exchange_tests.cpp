#include "../src/save_repository.hpp"
#include "../src/transfer_ui.hpp"
#include <iostream>
using namespace vy;
using namespace vy::startup;
int checks = 0;
void check(bool b, const char *msg) {
  checks++;
  if (!b)
    throw std::runtime_error(msg);
}
template <class F> void rejects(F f, const char *msg) {
  bool failed = false;
  try {
    f();
  } catch (const std::exception &) {
    failed = true;
  }
  check(failed, msg);
}
int main() {
  auto root =
      std::filesystem::path("qa") / (sizeof(void *) == 4 ? "exchange-tests32" : "exchange-tests64");
  try {
    std::filesystem::remove_all(root);
    std::filesystem::create_directories(root / "source");
    std::filesystem::create_directories(root / "target");
    // 1.8.2: assets/world.bin y reference/generation/manifest.txt nunca
    // estuvieron versionados en este árbol; el test abortaba sin comprobar nada.
    // Mundo canónico por defecto (semilla 12345, 256x234, normal).
    generation::Options genOptions;
    generation::Planet planet(genOptions);
    World world = planet.world;
    Player player;
    player.spawn(world);
    int bag[] = {1, 2, 3, 4, 5};
    SaveMeta m;
    m.clock = 7;
    m.played = 3;
    m.thumb.resize(53 * 30 * 3, 45);
    SaveRepository source;
    source.init(root / "source");
    source.save(0, world, player, bag, m);
    source.save(1, world, player, bag, m);
    source.save(2, world, player, bag, m);
    auto local = readLimited(source.path(0), MAX_EXCHANGE);
    auto entries = source.exportEntries({0, 1, 2});
    check(entries.size() == 3, "Export three");
    auto text = encodeBank(entries, true);
    auto decoded = decodeBank(text, true);
    check(decoded.size() == 3 && decoded[0].raw == entries[0].raw && decoded[0].played == 0,
          "Exchange roundtrip");
    rejects([&] { source.exportEntries({0, 0}); }, "Duplicate selection");
    rejects([&] { source.exportEntries({3}); }, "Autosave not manually exported");
    rejects([&] { source.exportEntries({}); }, "Empty selection");
    rejects([&] { source.exportEntries({0, 1, 2, 4}); }, "More than three");
    auto out = root / "native.vnbank";
    exportNewFile(out, text);
    check(inspectExchange(out).size() == 3, "Native file inspect");
    rejects([&] { exportNewFile(out, "BAD"); }, "Export no clobber");
    check(readLimited(out, MAX_EXCHANGE) == text, "Existing destination preserved");
    check(readLimited(source.path(0), MAX_EXCHANGE) == local, "Export leaves source unchanged");
    struct stat st{};
    check(::stat(out.c_str(), &st) == 0 && (st.st_mode & 0777) == 0600,
          "Private export permissions");
    auto damaged = text;
    damaged[damaged.find("THUMB") + 25] = '1';
    rejects([&] { decodeBank(damaged, true); }, "Damaged payload/checksum rejected");
    rejects([&] { decodeBank(text + "x", true); }, "Trailing bytes rejected");
    rejects([&] { decodeBank(text.substr(0, text.size() - 17), true); }, "Truncation rejected");
    rejects([&] { decodeBank("VOYAGER-NATIVE-EXCHANGE 9\n1\n", true); }, "Future format rejected");
    rejects([&] { decodeBank("VOYAGER-NATIVE-EXCHANGE 1\n999999999\n", true); }, "Count bounded");
    rejects([&] { decodeBank("VOYAGER-NATIVE-EXCHANGE 1\n1\nENTRY 1 0 999999999\n", true); },
            "Entry size bounded");
    rejects([&] { inspectExchange("reference/web-save-valid.json"); },
            "Valid web exchange explicitly not converted");
    check(inspectExchange(source.path(0))[0].raw == local, "Standalone native v2 import");
    auto legacy = root / "legacy.vyn";
    savePrototype(legacy, world, player, bag);
    check(parsePrototype(inspectExchange(legacy)[0].raw).version == 1,
          "Standalone legacy native v1 accepted");
    auto link = root / "input-link";
    std::filesystem::create_symlink(std::filesystem::absolute(out), link);
    rejects([&] { inspectExchange(link); }, "Import symlink refused");
    rejects([&] { readLimited(out, 10); }, "File-size limit before allocation");
    auto fifo = root / "pipe";
    check(::mkfifo(fifo.c_str(), 0600) == 0, "FIFO fixture");
    rejects([&] { readLimited(fifo, 100); }, "FIFO rejected without blocking");
    SaveRepository repo;
    repo.init(root / "target");
    auto ids = repo.importEntries({entries[0], entries[1]}, world, repo.bankRaw);
    check(ids == std::vector<int>({4, 5}) && repo.freeImports() == 1,
          "Imported placement first two free");
    check(repo.newest() == 4, "Only unplayed imports continue first");
    check(!repo.slots[0].present && !repo.slots[3].present, "Import never writes local/auto");
    auto ids2 = repo.importEntries({entries[2]}, world, repo.bankRaw);
    check(ids2 == std::vector<int>({6}) && repo.freeImports() == 0, "Third imported slot");
    auto full = readLimited(repo.bankPath(), MAX_NATIVE_BANK);
    rejects([&] { repo.importEntries({entries[0]}, world, repo.bankRaw); }, "Full bank rejected");
    check(readLimited(repo.bankPath(), MAX_NATIVE_BANK) == full, "Full import atomic no change");
    repo.save(0, world, player, bag, m);
    check(repo.newest() == 0, "Unplayed imports do not outrank manual");
    rejects([&] { repo.save(4, world, player, bag, m); },
            "Imported overwrite confirmation required");
    repo.save(4, world, player, bag, m, true);
    check(repo.newest() == 4 && repo.imports[0].played == repo.slots[4].timestamp,
          "Saved import played history");
    SaveRepository reopened;
    reopened.init(root / "target");
    check(reopened.newest() == 4 && reopened.slots[4].thumb == m.thumb,
          "Bank reload retains history/thumbnail");
    repo.save(3, world, player, bag, m, false, true);
    check(repo.newest() == 3, "New auto beats played import");
    rejects([&] { repo.erase(5, false); }, "Imported delete confirmation");
    repo.erase(5, true);
    check(!repo.slots[5].present && repo.slots[4].present && repo.slots[6].present &&
              repo.slots[0].present && repo.slots[3].present,
          "Delete isolated inside bank");
    auto previous = repo.bankRaw;
    reopened.refresh();
    reopened.importEntries({entries[1]}, world, reopened.bankRaw);
    auto changed = readLimited(repo.bankPath(), MAX_NATIVE_BANK);
    rejects([&] { repo.importEntries({entries[0]}, world, previous); },
            "Stale import confirmation blocked");
    check(readLimited(repo.bankPath(), MAX_NATIVE_BANK) == changed,
          "Concurrent bank update preserved");
    repo.refresh();
    auto oldSlot = repo.rawRecord(4);
    reopened.save(4, world, player, bag, m, true);
    rejects([&] { repo.save(4, world, player, bag, m, true, false, oldSlot); },
            "Stale overwrite blocked");
    rejects([&] { repo.erase(4, true, oldSlot); }, "Stale delete blocked");
    repo.refresh();
    repo.erase(4, true);
    repo.erase(5, true);
    auto before = repo.bankRaw;
    auto bad = entries[0];
    std::ostringstream invalid;
    invalid << "VOYAGER-NATIVE-PROTOTYPE 1\n12345 256 234\n"
            << player.x << ' ' << player.y << " 100\n0 0 0 0 0\n1\n0\n";
    bad.raw = invalid.str();
    bad.timestamp = 0;
    rejects([&] { repo.importEntries({entries[0], bad}, world, repo.bankRaw); },
            "Terrain-invalid second record rolls entire import back");
    check(repo.bankRaw == before && readLimited(repo.bankPath(), MAX_NATIVE_BANK) == before,
          "No partial first-record import");
    {
      RepositoryLock lock(root / "target");
      rejects([&] { repo.erase(6, true); }, "Busy repository fails instead of racing");
    }
    auto safeBank = readLimited(repo.bankPath(), MAX_NATIVE_BANK);
    std::filesystem::permissions(root / "target", std::filesystem::perms::owner_read |
                                                      std::filesystem::perms::owner_exec);
    rejects([&] { repo.importEntries({entries[0]}, world, repo.bankRaw); }, "Denied bank write");
    std::filesystem::permissions(root / "target", std::filesystem::perms::owner_all);
    check(readLimited(repo.bankPath(), MAX_NATIVE_BANK) == safeBank, "Denied write keeps old bank");
    atomicWrite(repo.bankPath(), "");
    repo.refresh();
    check(!repo.bankError.empty(), "Empty corrupt bank not treated as absent");
    rejects([&] { repo.importEntries({entries[0]}, world, repo.bankRaw); },
            "Corrupt bank preserved on import");
    check(readLimited(repo.bankPath(), MAX_NATIVE_BANK).empty(), "Corrupt bytes untouched");
    check(repo.slots[0].valid && repo.slots[3].valid, "Corrupt bank does not hide local/auto");
    // 1.8.2: reference/import-policy-golden.txt nunca estuvo versionado en
    // este árbol (el test abortaba aquí tras comprobar el resto). Vectores
    // inline equivalentes con la política «Continuar» 1.8.2 (timeValue acota
    // relojes futuros; empates completos conservan la ranura; una importada
    // con played==0 no hereda orden del archivo de origen).
    {
      struct Vector {
        std::array<int64_t, 4> locals;
        std::array<int64_t, 3> importedPlayed;
        std::array<int64_t, 3> importedOrder;
        int expected;
      };
      const std::vector<Vector> vectors = {
          {{-1, -1, -1, -1}, {-1, -1, -1}, {0, 0, 0}, -1}, // nada compatible
          {{10, -1, -1, -1}, {0, 0, 0}, {0, 0, 0}, 0},    // local única
          {{10, 50, -1, -1}, {0, 0, 0}, {0, 0, 0}, 1},    // la más reciente local
          {{50, -1, -1, -1}, {10, 0, 0}, {9, 0, 0}, 0},   // local supera importada
          {{-1, -1, -1, 40}, {20, 0, 0}, {0, 0, 0}, 3},   // auto local supera importada
          {{10, -1, -1, -1}, {100, 0, 0}, {7, 0, 0}, 4},  // importada con historial real gana
          {{10, -1, -1, -1}, {0, 0, 0}, {0, 0, 0}, 0},    // played==0 no hereda orden
          {{8100000000000000ll, -1, -1, -1}, {-1, -1, -1}, {0, 0, 0}, 0},   // reloj futuro no gana, pero sigue siendo compatible si no hay otra
          {{10, 20, -1, -1}, {20, 0, 0}, {5, 0, 0}, 4},   // empate con local: gana el orden
          {{10, 20, -1, -1}, {20, 0, 0}, {0, 0, 0}, 1},   // empate y orden igual: ranura primero
          {{10, -1, -1, -1}, {30, 20, 0}, {0, 4, 0}, 4},  // la importada con mayor historia gana
          {{30, -1, -1, -1}, {30, 0, 0}, {0, 0, 0}, 0},   // empate con orden 0: ranura primero
      };
      for (const auto &v : vectors) {
        SaveRepository r;
        for (int i = 0; i < 4; i++) {
          r.slots[i].valid = v.locals[i] >= 0;
          r.slots[i].timestamp = v.locals[i];
          r.slots[i].saveOrder = 0; // orden desconocido: ranuras comparan a igual orden
        }
        for (int i = 0; i < 3; i++) {
          r.slots[4 + i].valid = v.importedPlayed[i] >= 0 || v.importedOrder[i] > 0;
          r.slots[4 + i].timestamp = v.importedPlayed[i];
          r.slots[4 + i].saveOrder = v.importedOrder[i];
          r.imports[i].played = v.importedPlayed[i];
        }
        check(r.newest() == v.expected, "1.8.2 inline resumeRecord vector");
      }
    }
    TransferUI ui;
    ui.setPath("abc");
    check(ui.insert("hello world.vnbank") && ui.path == "hello world.vnbank",
          "Path select-all replacement/spaces");
    ui.left();
    ui.erase(true);
    check(ui.path == "hello world.vnbak", "Path caret/backspace");
    ui.selectedAll = true;
    check(!ui.insert("bad\nname") && ui.path == "hello world.vnbak",
          "Reject control characters before mutation");
    check(!ui.insert(std::string(4097, 'a')), "Path length bound");
    ui.setPath("aé");
    ui.left();
    check(ui.caret == 1, "UTF8 cursor backward");
    ui.erase(false);
    check(ui.path == "a", "UTF8 delete");
    std::filesystem::remove_all(root);
    std::cout << "PASS " << checks << " native exchange/bank checks, " << sizeof(void *) * 8
              << "-bit; original import policy, 3+3+auto separation, atomic multi-import, "
                 "stale/busy/denied/corrupt safety, no-clobber export and native-only contract.\n";
    return 0;
  } catch (const std::exception &e) {
    std::error_code ec;
    std::filesystem::permissions(root / "target", std::filesystem::perms::owner_all, ec);
    std::cerr << "Exchange test: " << e.what() << '\n';
    return 1;
  }
}

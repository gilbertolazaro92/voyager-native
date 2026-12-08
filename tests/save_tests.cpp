#include "../src/save_repository.hpp"
#include <iostream>
using namespace vy;
int checks = 0;
void check(bool b, const std::string &message) {
  checks++;
  if (!b)
    throw std::runtime_error(message);
}
template <class F> void rejects(F f, const std::string &message) {
  bool failed = false;
  try {
    f();
  } catch (const std::exception &) {
    failed = true;
  }
  check(failed, message);
}
std::string bytes(const std::filesystem::path &p) {
  std::ifstream f(p, std::ios::binary);
  return {(std::istreambuf_iterator<char>(f)), {}};
}
int main() {
  auto dir = std::filesystem::path("qa") / (sizeof(void *) == 4 ? "save-tests32" : "save-tests64");
  try {
    std::filesystem::remove_all(dir);
    std::filesystem::create_directories(dir);
    std::ifstream golden("reference/save-policy-golden.txt");
    check(bool(golden), "Original save policy vectors");
    std::array<int64_t, 4> stamps{};
    int expected;
    while (golden >> stamps[0] >> stamps[1] >> stamps[2] >> stamps[3] >> expected)
      check(recentSlot(stamps) == expected, "Original resumeRecord/latest policy");
    check(nextSaveStamp(100, 100) == 101, "Equal clock monotonic");
    check(nextSaveStamp(1, 500) == 501, "Clock rollback monotonic");
    check(nextSaveStamp(800, 500) == 800, "Current clock");
    World w;
    w.load("assets/world.bin");
    Player p;
    p.spawn(w);
    int bag[] = {2, 4, 6, 8, 10};
    SaveRepository repo;
    repo.init(dir);
    check(repo.newest() == -1, "Empty repository");
    savePrototype(repo.path(0), w, p, bag);
    repo.refresh();
    check(repo.slots[0].valid && repo.slots[0].version == 1, "Legacy native v1 remains readable");
    check(repo.newest() == 0, "Legacy continue");
    SaveMeta m;
    m.clock = 123.75;
    m.played = 99.25;
    m.cameraX = p.x - 240;
    m.cameraY = p.y - 182;
    m.thumb.resize(53 * 30 * 3);
    for (size_t i = 0; i < m.thumb.size(); i++)
      m.thumb[i] = uint8_t(i % 256);
    repo.save(1, w, p, bag, m);
    auto old = bytes(repo.path(1));
    auto record = readPrototype(repo.path(1));
    check(record.version == 2, "V2 written");
    check(record.meta.thumb == m.thumb, "Thumbnail roundtrip");
    check(record.meta.clock == m.clock && record.meta.played == m.played, "Time roundtrip");
    check(repo.newest() == 1, "New manual selected");
    rejects([&] { repo.save(1, w, p, bag, m); }, "No unconfirmed overwrite");
    check(bytes(repo.path(1)) == old, "Unconfirmed overwrite did not touch file");
    auto previousStamp = repo.slots[1].timestamp;
    repo.save(1, w, p, bag, m, true);
    check(repo.slots[1].timestamp > previousStamp, "Timestamp strictly increases");
    repo.save(3, w, p, bag, m, false, true);
    check(repo.newest() == 3, "Autosave considered by continue");
    check(repo.slots[0].valid && repo.slots[1].valid, "Autosave independent of manuals");
    rejects([&] { repo.save(3, w, p, bag, m, true, false); }, "No manual write to auto");
    rejects([&] { repo.save(0, w, p, bag, m, true, true); }, "No auto write to manual");
    repo.save(2, w, p, bag, m);
    check(repo.newest() == 2, "Newest among all four");
    check(repo.slots[2].thumb.size() == 53 * 30 * 3, "Third manual slot functional");
    int loaded[5] = {};
    World copy = w;
    Player q;
    q.spawn(copy);
    q.x += 10;
    SaveMeta got;
    loadPrototype(repo.path(2), copy, q, loaded, &got);
    check(q.x == p.x && q.y == p.y && q.fuel == p.fuel, "Player roundtrip");
    check(std::equal(bag, bag + 5, loaded), "Inventory roundtrip");
    check(got.thumb == m.thumb, "Loaded metadata");
    std::string original = bytes(repo.path(2));
    auto corrupt = original;
    corrupt[corrupt.find("META2") + 6] = '9';
    atomicWrite(repo.path(2), corrupt);
    repo.refresh();
    check(!repo.slots[2].valid && repo.slots[2].present, "Corruption shown not silently empty");
    check(repo.newest() == 3, "Continue skips corrupted newest");
    auto beforeX = q.x;
    auto beforeTiles = copy.tiles;
    rejects([&] { loadPrototype(repo.path(2), copy, q, loaded, &got); }, "Corrupt file rejected");
    check(q.x == beforeX && copy.tiles == beforeTiles, "Load failure transactional");
    repo.erase(2, true);
    check(!repo.slots[2].present && repo.slots[3].valid, "Delete isolated");
    rejects([&] { repo.erase(1, false); }, "Unconfirmed delete blocked");
    check(repo.slots[1].present, "Cancelled deletion keeps slot");
    auto autoBytes = bytes(repo.path(3));
    atomicWrite(repo.path(3), "VOYAGER-NATIVE-PROTOTYPE 99\n");
    repo.refresh();
    rejects([&] { repo.save(3, w, p, bag, m, false, true); },
            "Invalid/future autosave not destroyed automatically");
    check(bytes(repo.path(3)) == "VOYAGER-NATIVE-PROTOTYPE 99\n", "Future file preserved");
    repo.erase(3, true);
    repo.save(3, w, p, bag, m, false, true);
    check(repo.slots[3].valid, "Explicit delete allows recovery");
    auto untouched = bytes(repo.path(1));
    m.clock = -1;
    rejects([&] { repo.save(1, w, p, bag, m, true); }, "Invalid metadata rejected before commit");
    check(bytes(repo.path(1)) == untouched, "Bad serialization keeps existing file");
    m.clock = 5;
    auto tmp = repo.path(1);
    tmp += ".tmp." + std::to_string(long(getpid()));
    auto sentinel = dir / "sentinel";
    atomicWrite(sentinel, "keep");
    std::filesystem::create_symlink(std::filesystem::absolute(sentinel), tmp);
    rejects([&] { atomicWrite(repo.path(1), "bad"); }, "Symlink temporary cannot be followed");
    check(bytes(sentinel) == "keep" && bytes(repo.path(1)) == untouched,
          "Temporary symlink safety");
    std::filesystem::remove(tmp);
    // A leftover temporary file from interruption is never mistaken for a save.
    atomicWrite(dir / "slot3.vyn.tmp.12345", "partial");
    repo.refresh();
    check(!repo.slots[2].present, "Interrupted temp ignored");
    std::filesystem::permissions(dir, std::filesystem::perms::owner_read |
                                          std::filesystem::perms::owner_exec);
    rejects([&] { repo.save(1, w, p, bag, m, true); }, "Write denied reported");
    check(bytes(repo.path(1)) == untouched, "Denied write keeps old bytes");
    std::filesystem::permissions(dir, std::filesystem::perms::owner_all);
    rejects(
        [&] {
          parsePrototype(
              "VOYAGER-NATIVE-PROTOTYPE 1\n12345 999999 999999\n0 0 100\n0 0 0 0 0\n0\n");
        },
        "Dimensions bounded");
    repo.erase(0, true);
    repo.erase(1, true);
    repo.erase(3, true);
    check(repo.newest() == -1, "Delete final valid record disables continue");
    std::filesystem::remove_all(dir);
    std::cout << "PASS " << checks << " save checks, " << sizeof(void *) * 8
              << "-bit; original recent-save policy, 3 manual + auto, v1/v2, thumbnails, checksum, "
                 "cancellation, permissions and failed-load transaction.\n";
    return 0;
  } catch (const std::exception &e) {
    std::error_code ec;
    std::filesystem::permissions(dir, std::filesystem::perms::owner_all, ec);
    std::cerr << "Save test: " << e.what() << '\n';
    return 1;
  }
}

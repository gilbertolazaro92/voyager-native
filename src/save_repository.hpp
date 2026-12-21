#pragma once
#include "save_exchange.hpp"
#include "build_identity.hpp"
#include <array>
#include <chrono>
namespace vy {
constexpr int MANUAL_SLOTS = 3, NATIVE_AUTO_SLOT = 3;
// 1.8.2 · timeValue/orderValue (saves.js): un reloj futuro o inválido es un dato
// corrupto para ordenar, no una fecha. La selección nunca lo propaga ni se deja ganar
// por él; el registro original no se modifica.
inline int64_t saveTimeValue(int64_t value, int64_t now) {
  return (value >= 0 && value <= now) ? value : 0;
}
inline int64_t utcMilliseconds() {
  return std::chrono::duration_cast<std::chrono::milliseconds>(
             std::chrono::system_clock::now().time_since_epoch())
      .count();
}
struct SlotInfo {
  bool present = false, valid = false;
  std::string error;
  std::string planetName = "HELYSS-637";
  uint32_t seed = 12345;
  int version = 0;
  int64_t timestamp = -1;
  int64_t saveOrder = 0;
  double x = 0, y = 0, played = 0;
  size_t changes = 0;
  std::vector<uint8_t> thumb;
  bool editionLocked = false; // 1.8.2: el sello de edición impide leer/reescribir desde esta edición
};
struct SaveRepository {
  std::filesystem::path root;
  std::array<SlotInfo, 7> slots;
  std::array<BankEntry, 3> imports{};
  std::string bankRaw, bankError;
  std::string storageError;
  void init(const std::filesystem::path &dir) {
    root = dir;
    refresh();
  }
  std::filesystem::path path(int i) const {
    if (i < 0 || i > 3)
      throw std::runtime_error("Invalid slot index");
    return root / (i == 3 ? "autosave.vyn" : "slot" + std::to_string(i + 1) + ".vyn");
  }
  std::filesystem::path bankPath() const {
    return root / "imported-bank.vnbank";
  }
  std::string readBankBytes() const {
    std::error_code ec;
    auto st = std::filesystem::symlink_status(bankPath(), ec);
    if (ec == std::errc::no_such_file_or_directory ||
        st.type() == std::filesystem::file_type::not_found)
      return {};
    if (ec)
      throw std::runtime_error(ec.message());
    auto bytes = readLimited(bankPath(), MAX_NATIVE_BANK);
    if (bytes.empty())
      throw std::runtime_error("Empty imported bank preserved / Banco vacio invalido conservado");
    return bytes;
  }
  std::string rawRecord(int index) const {
    if (index >= 4 && index <= 6)
      return imports[size_t(index - 4)].raw;
    return readLimited(path(index), 4 * 1024 * 1024);
  }
  void load(int index, World &w, Player &p, int *bag, SaveMeta *meta = nullptr) const {
    applyPrototype(parsePrototype(rawRecord(index)), w, p, bag, meta);
  }
  void refresh() {
    storageError.clear();
    for (int i = 0; i < 4; i++) {
      auto &s = slots[i];
      s = {};
      try {
        std::error_code ec;
        s.present = std::filesystem::exists(path(i), ec);
        if (ec)
          throw std::runtime_error(ec.message());
        if (!s.present)
          continue;
        auto r = readPrototype(path(i));
        if (r.version < 3 && (r.seed != 12345 || r.cols != 256 || r.rows != 234))
          throw std::runtime_error("Different world fixture / mundo distinto");
        s.planetName = generation::randomName(r.seed);
        s.seed = r.seed;
        s.valid = true;
        s.version = r.version;
        s.x = r.x;
        s.y = r.y;
        s.played = r.meta.played;
        s.changes = r.broken.size();
        s.thumb = std::move(r.meta.thumb);
        s.timestamp = r.meta.timestamp;
        s.saveOrder = r.meta.saveOrder;
        if (r.version == 1) {
          auto t = std::filesystem::last_write_time(path(i));
          auto system = std::chrono::system_clock::now() +
                        (t - std::filesystem::file_time_type::clock::now());
          s.timestamp =
              std::chrono::duration_cast<std::chrono::milliseconds>(system.time_since_epoch())
                  .count();
        }
      } catch (const std::exception &e) {
        s.valid = false;
        s.error = e.what();
        if (std::string_view(e.what()) == "future edition" || std::string_view(e.what()) == "invalid edition" ||
            std::string_view(e.what()) == "Invalid edition tag" || std::string_view(e.what()) == "Missing edition value")
          s.editionLocked = true;
        if (!s.present)
          storageError = e.what();
      }
    }
    imports = {};
    bankError.clear();
    bankRaw.clear();
    for (int i = 4; i < 7; i++)
      slots[i] = {};
    try {
      bankRaw = readBankBytes();
      if (!bankRaw.empty()) {
        auto rows = decodeBank(bankRaw, false);
        for (int i = 0; i < 3; i++) {
          imports[i] = rows[i];
          if (rows[i].raw.empty())
            continue;
          auto r = parsePrototype(rows[i].raw);
          auto &s = slots[4 + i];
          s.planetName = generation::randomName(r.seed);
          s.seed = r.seed;
          s.present = s.valid = true;
          s.version = r.version;
          s.timestamp = rows[i].timestamp;
          s.x = r.x;
          s.y = r.y;
          s.played = r.meta.played;
          s.changes = r.broken.size();
          s.thumb = std::move(r.meta.thumb);
          s.saveOrder = r.meta.saveOrder;
        }
      }
    } catch (const std::exception &e) {
      bankError = e.what();
      imports = {};
      for (int i = 4; i < 7; i++) {
        slots[i] = {};
        slots[i].present = true;
        slots[i].error = e.what();
        std::string_view ev(e.what()); // banco envenenado por una edición futura/inválida: lectura bloqueada
        if (ev == "future edition" || ev == "invalid edition" || ev == "Invalid edition tag" ||
            ev == "Missing edition value")
          slots[i].editionLocked = true;
      }
    }
  }
  int newest() const {
    // 1.8.2 «Continuar»: candidatos compatibles solamente. El ts de una importada
    // es su reloj de escritura en este banco (played); played==0 no hereda el
    // orden del archivo de origen. Empates completos conservan la prioridad
    // histórica de ranura (local > automático > importada).
    const int64_t now = utcMilliseconds();
    int best = -1;
    int64_t bestTs = -1, bestOrder = -1;
    auto offer = [&](int index, int64_t rawTs, int64_t order, bool imported) {
      int64_t ts = saveTimeValue(rawTs, now);
      if (imported && ts == 0)
        order = 0;
      if (best < 0 || ts > bestTs || (ts == bestTs && order > bestOrder)) {
        best = index;
        bestTs = ts;
        bestOrder = order;
      }
    };
    for (int i = 0; i < 4; i++)
      if (slots[i].valid)
        offer(i, slots[i].timestamp, slots[i].saveOrder, false);
    for (int i = 4; i < 7; i++)
      if (slots[i].valid)
        offer(i, imports[i - 4].played, slots[i].saveOrder, true);
    return best;
  }
  // 1.8.2 · saveOrder sólo desempata escrituras en el mismo milisegundo y no
  // hereda relojes futuros de ninguna otra partida.
  int64_t nextOrder() const {
    int64_t max = 0;
    for (int i = 0; i < 7; i++)
      if (slots[i].valid && slots[i].saveOrder > max)
        max = slots[i].saveOrder;
    return max < 9007199254740991ll ? max + 1 : 9007199254740991ll;
  }
  void commitImports(const std::array<BankEntry, 3> &rows, const std::string &expected) {
    if (!bankError.empty())
      throw std::runtime_error("Invalid imported bank preserved / Banco invalido conservado");
    if (readBankBytes() != expected)
      throw std::runtime_error("Imported bank changed; reopen / El banco cambio; vuelve a abrir");
    atomicWrite(bankPath(), encodeBank(std::vector<BankEntry>(rows.begin(), rows.end()), false));
    refresh();
  }
  int freeImports() const {
    int n = 0;
    if (!bankError.empty())
      return 0;
    for (const auto &e : imports)
      if (e.raw.empty())
        n++;
    return n;
  }
  std::vector<int> importEntries(const std::vector<BankEntry> &entries, const World &world,
                                 const std::string &expected) {
    (void)world; // Records restore their own identity, not the currently active planet.
    RepositoryLock lock(root);
    refresh();
    if (bankRaw != expected || !bankError.empty())
      throw std::runtime_error("Imported bank changed or invalid / Banco cambiado o invalido");
    if (entries.empty() || entries.size() > 3 || entries.size() > size_t(freeImports()))
      throw std::runtime_error(
          "Not enough empty imported slots / Faltan espacios importados libres");
    // Validate every record including terrain placement BEFORE any bank write.
    for (const auto &e : entries) {
      validateEntry(e);
      validatePlayable(parsePrototype(e.raw));
    }
    auto rows = imports;
    std::vector<int> ids;
    for (auto e : entries)
      for (int j = 0; j < 3; j++)
        if (rows[j].raw.empty()) {
          e.played = 0;
          rows[j] = std::move(e);
          ids.push_back(4 + j);
          break;
        }
    commitImports(rows, expected);
    return ids;
  }
  std::vector<BankEntry> exportEntries(const std::vector<int> &ids) {
    RepositoryLock lock(root);
    refresh();
    if (ids.empty() || ids.size() > 3)
      throw std::runtime_error("Choose 1 to 3 records / Elige de 1 a 3 partidas");
    std::array<bool, 7> seen{};
    std::vector<BankEntry> rows;
    for (int i : ids) {
      if (i < 0 || i > 6 || i == 3 || seen[i] || !slots[i].valid)
        throw std::runtime_error("Invalid export selection");
      seen[i] = true;
      BankEntry e{rawRecord(i), slots[i].timestamp, 0};
      validateEntry(e);
      rows.push_back(std::move(e));
    }
    return rows;
  }
  // Manual UI must obtain explicit overwrite confirmation; auto never touches either bank.
  void save(int index, const World &world, const Player &player, const int *bag, SaveMeta meta,
            bool overwrite = false, bool automatic = false, const std::string &expected = {}) {
    if (index < 0 || index > 6 || (index == 3) != automatic)
      throw std::runtime_error("Manual/autosave separation violation");
    RepositoryLock lock(root);
    refresh();
    if (!expected.empty() && (!slots[index].present || rawRecord(index) != expected))
      throw std::runtime_error("Slot changed; reopen / La partida cambio; vuelve a abrir");
    if (index >= 4 && (!slots[index].valid || !bankError.empty()))
      throw std::runtime_error("Import a record first / Primero importa una partida");
    if (automatic && slots[index].present && !slots[index].valid) {
      if (slots[index].editionLocked)
        throw std::runtime_error("Future/invalid edition autosave preserved: remove it explicitly first (erase)");
      throw std::runtime_error("Invalid autosave preserved: remove it explicitly first");
    }
    // 1.8.2 save_file.js: una partida de una edición futura o inválida no se
    // sobrescribe NI con confirmación; se borra explícitamente antes (erase).
    if (slots[index].present && slots[index].editionLocked)
      throw std::runtime_error("Future/invalid edition save cannot be overwritten; erase it first");
    if (slots[index].present && !automatic && !overwrite)
      throw std::runtime_error("Overwrite confirmation required");
    if (!meta.bornEdition)
      meta.bornEdition = vy::build::base; // 1.8.2 createdWith: la partida nace con esta edición
    meta.writerEdition = vy::build::base;   // 1.8.2 version: esta edición la escribe
    meta.timestamp = utcMilliseconds(); // 1.8.2: el reloj real siempre manda; un reloj futuro no se copia
    meta.saveOrder = nextOrder();
    auto raw = serializePrototype(world, player, bag, &meta);
    if (index >= 4) {
      auto rows = imports;
      rows[index - 4] = {raw, meta.timestamp, meta.timestamp};
      commitImports(rows, bankRaw);
    } else {
      atomicWrite(path(index), raw);
      refresh();
    }
    if (!slots[index].valid)
      throw std::runtime_error("Written save did not validate");
  }
  void erase(int index, bool confirmed, const std::string &expected = {}) {
    if (!confirmed)
      throw std::runtime_error("Delete confirmation required");
    if (index < 0 || index > 6)
      throw std::runtime_error("Invalid index");
    RepositoryLock lock(root);
    refresh();
    if (!expected.empty() && (!slots[index].present || rawRecord(index) != expected))
      throw std::runtime_error("Slot changed; reopen / La partida cambio; vuelve a abrir");
    if (index >= 4) {
      auto rows = imports;
      rows[index - 4] = {};
      commitImports(rows, bankRaw);
    } else {
      std::error_code ec;
      std::filesystem::remove(path(index), ec);
      if (ec)
        throw std::runtime_error(ec.message());
      refresh();
    }
  }
};
} // namespace vy

#pragma once
#include "state.hpp"
#include "web_save.hpp"
#include <sys/file.h>
#include <sys/stat.h>
#include <sys/syscall.h>
namespace vy {
constexpr size_t MAX_EXCHANGE = 8 * 1024 * 1024, MAX_NATIVE_BANK = 16 * 1024 * 1024;
// Explicitly native, not Voyager/save-bank JSON. Imported originals are never rewritten.
struct BankEntry {
  std::string raw;
  int64_t timestamp = 0, played = 0;
};
inline std::string readLimited(const std::filesystem::path &path, size_t limit) {
  int fd = ::open(path.c_str(), O_RDONLY | O_NOFOLLOW | O_NONBLOCK);
  if (fd < 0)
    throw std::runtime_error("Cannot open file / No se puede abrir el archivo");
  try {
    struct stat st{};
    if (fstat(fd, &st) || !S_ISREG(st.st_mode) || st.st_size < 0 || uint64_t(st.st_size) > limit)
      throw std::runtime_error(
          "File is not regular or too large / Archivo no regular o demasiado grande");
    std::string out;
    char buf[8192];
    for (;;) {
      ssize_t n = ::read(fd, buf, sizeof(buf));
      if (n < 0 && errno == EINTR)
        continue;
      if (n < 0)
        throw std::runtime_error("File read failed");
      if (!n)
        break;
      if (out.size() + size_t(n) > limit)
        throw std::runtime_error("File too large");
      out.append(buf, size_t(n));
    }
    ::close(fd);
    return out;
  } catch (...) {
    ::close(fd);
    throw;
  }
}
struct RepositoryLock {
  int fd = -1;
  explicit RepositoryLock(const std::filesystem::path &root) {
    fd = ::open((root / ".repository.lock").c_str(), O_RDWR | O_CREAT | O_NOFOLLOW, 0600);
    if (fd < 0)
      throw std::runtime_error("Cannot lock saves / No se puede bloquear partidas");
    if (::flock(fd, LOCK_EX | LOCK_NB)) {
      ::close(fd);
      fd = -1;
      throw std::runtime_error("Saves busy in another process / Partidas ocupadas en otro proceso");
    }
  }
  RepositoryLock(const RepositoryLock &) = delete;
  ~RepositoryLock() {
    if (fd >= 0) {
      ::flock(fd, LOCK_UN);
      ::close(fd);
    }
  }
};
inline void validateEntry(const BankEntry &e) {
  if (e.raw.empty())
    return;
  if (e.raw.size() > 4 * 1024 * 1024 || e.timestamp < 0 || e.timestamp > 9000000000000000ll ||
      e.played < 0 || e.played > 9000000000000000ll)
    throw std::runtime_error("Invalid bank metadata");
  auto r = parsePrototype(e.raw);
  if (r.version < 3 && (r.seed != 12345 || r.cols != 256 || r.rows != 234))
    throw std::runtime_error("Unsupported world / Mundo no disponible en este port");
  if (r.version >= 2 && r.meta.timestamp != e.timestamp)
    throw std::runtime_error("Bank timestamp mismatch");
}
inline std::string encodeBank(const std::vector<BankEntry> &rows, bool exchange) {
  if ((exchange && (rows.empty() || rows.size() > 3)) || (!exchange && rows.size() != 3))
    throw std::runtime_error("Invalid bank count");
  std::ostringstream out;
  out << (exchange ? "VOYAGER-NATIVE-EXCHANGE 1\n" : "VOYAGER-NATIVE-BANK 1\n") << rows.size()
      << '\n';
  for (const auto &e : rows) {
    validateEntry(e);
    if (exchange && e.raw.empty())
      throw std::runtime_error("Empty export record");
    out << "ENTRY " << (e.raw.empty() ? 0 : e.timestamp) << ' '
        << (exchange || e.raw.empty() ? 0 : e.played) << ' ' << e.raw.size() << '\n'
        << e.raw << '\n';
  }
  std::string body = out.str();
  out << "CHECKSUM " << saveChecksum(body) << '\n';
  auto text = out.str();
  if (text.size() > (exchange ? MAX_EXCHANGE : MAX_NATIVE_BANK))
    throw std::runtime_error("Bank too large");
  return text;
}
inline std::vector<BankEntry> decodeBank(const std::string &text, bool exchange) {
  if (text.size() > (exchange ? MAX_EXCHANGE : MAX_NATIVE_BANK))
    throw std::runtime_error("Bank too large");
  std::istringstream in(text);
  std::string magic;
  std::getline(in, magic);
  if (magic != (exchange ? "VOYAGER-NATIVE-EXCHANGE 1" : "VOYAGER-NATIVE-BANK 1"))
    throw std::runtime_error("Unsupported native bank version / Version de banco no admitida");
  size_t count;
  char newline;
  if (!(in >> count) || count > 3 || (!exchange && count != 3) || (exchange && count == 0) ||
      !in.get(newline) || newline != '\n')
    throw std::runtime_error("Invalid bank count");
  std::vector<BankEntry> rows;
  for (size_t i = 0; i < count; i++) {
    std::string tag;
    BankEntry e;
    size_t size;
    if (!(in >> tag >> e.timestamp >> e.played >> size) || tag != "ENTRY" ||
        size > 4 * 1024 * 1024 || !in.get(newline) || newline != '\n')
      throw std::runtime_error("Invalid bank entry");
    if (!size && (exchange || e.timestamp != 0 || e.played != 0))
      throw std::runtime_error("Empty bank entry metadata");
    if (exchange && e.played != 0)
      throw std::runtime_error("Invalid exchange history");
    e.raw.resize(size);
    if (!in.read(e.raw.data(), size) || !in.get(newline) || newline != '\n')
      throw std::runtime_error("Truncated bank");
    validateEntry(e);
    rows.push_back(std::move(e));
  }
  auto at = in.tellg();
  uint64_t checksum;
  std::string tag;
  if (at < 0 || !(in >> tag >> checksum) || tag != "CHECKSUM" ||
      saveChecksum(text.substr(0, size_t(at))) != checksum)
    throw std::runtime_error("Bank checksum mismatch / Banco danado");
  if (!in.get(newline) || newline != '\n' || in.peek() != EOF)
    throw std::runtime_error("Trailing bank data");
  return rows;
}
inline std::vector<BankEntry> inspectExchange(const std::filesystem::path &path, bool es = false) {
  auto text = readLimited(path, MAX_EXCHANGE);
  if (text.rfind("VOYAGER-NATIVE-PROTOTYPE ", 0) == 0) {
    auto r = parsePrototype(text);
    BankEntry e{text, r.version >= 2 ? r.meta.timestamp : 0, 0};
    validateEntry(e);
    return {e};
  }
  if (text.rfind("VOYAGER-NATIVE-EXCHANGE ", 0) == 0)
    return decodeBank(text, true);
  if (web::looksJson(text))
    throw std::runtime_error(web::diagnostic(text, es));
  throw std::runtime_error("Only native .vyn/.vnbank files. Web JSON conversion pending / Solo "
                           "archivos nativos; conversion web pendiente");
}
// Publish a synced NEW file atomically, never replacing an existing export.
// Linux renameat2 NOREPLACE; safe hard-link fallback on older kernels.
inline void exportNewFile(const std::filesystem::path &path, const std::string &bytes) {
  auto tmp = path;
  tmp += ".export." + std::to_string(long(getpid()));
  int fd = ::open(tmp.c_str(), O_WRONLY | O_CREAT | O_EXCL | O_NOFOLLOW, 0600);
  if (fd < 0)
    throw std::runtime_error("Cannot stage export");
  try {
    size_t offset = 0;
    while (offset < bytes.size()) {
      ssize_t n = ::write(fd, bytes.data() + offset, bytes.size() - offset);
      if (n < 0 && errno == EINTR)
        continue;
      if (n <= 0)
        throw std::runtime_error("Export write failed");
      offset += size_t(n);
    }
    if (::fsync(fd))
      throw std::runtime_error("Export sync failed");
    int closeResult = ::close(fd);
    fd = -1;
    if (closeResult)
      throw std::runtime_error("Export close failed");
    int published = -1;
#ifdef SYS_renameat2
    published = int(::syscall(SYS_renameat2, AT_FDCWD, tmp.c_str(), AT_FDCWD, path.c_str(), 1u));
    if (published < 0 && (errno == ENOSYS || errno == EINVAL || errno == EOPNOTSUPP))
      published = ::link(tmp.c_str(), path.c_str());
#else
    published = ::link(tmp.c_str(), path.c_str());
#endif
    if (published)
      throw std::runtime_error("Export not created. Choose a NEW filename / Elige un nombre NUEVO "
                               "y una carpeta con permisos");
    ::unlink(tmp.c_str());
    int dir = ::open(path.parent_path().c_str(), O_RDONLY | O_DIRECTORY);
    if (dir >= 0) {
      (void)::fsync(dir);
      ::close(dir);
    }
  } catch (...) {
    if (fd >= 0)
      ::close(fd);
    ::unlink(tmp.c_str());
    throw;
  }
}
} // namespace vy

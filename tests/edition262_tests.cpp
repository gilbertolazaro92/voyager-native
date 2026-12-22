// ronda-262 · Ediciones en guardados (edition.js / saveAge): paridad 1×1 con el
// oráculo 1.8.2 (ejecutado desde el código real con node v22).
// Vectores en tests/edition262_vectors.hpp:
//   kKeys  — editionKey() sobre 224 cadenas (válidas, inválidas y fuzz determinista)
//   kOrders— orderEditions() sobre 481 pares (incluye null → 2)
//   kAges  — saveAge() sobre 5445 triples (createdWith × version × now)
// Además: el camino web (vy::web::edition/compare/age) se verifica contra los
// MISMOS vectores, y un .vyn real ejercita BASE/CREATED, eligibilidad de
// «Continuar», reescritura conservando createdWith, y el rechazo de ediciones
// futuras (paridad con save_file.js: la web rechaza leerlas).
#include "../src/save_repository.hpp"
#include "../src/web_save.hpp"
#include "../src/build_identity.hpp" // VY_BASE_VERSION (edición actual del port)
#include "edition262_vectors.hpp"
#include <filesystem>
#include <fstream>
#include <iostream>
#include <sstream>
#include <unistd.h>
using namespace vy;
int checks = 0, fails = 0;
void check(bool b, const std::string &message) {
  checks++;
  if (!b) {
    fails++;
    std::cerr << "FALLO: " << message << std::endl;
  }
}
namespace {
const char *ageName(int a) {
  switch (a) {
  case 0: return "same";
  case 1: return "old";
  case 2: return "future";
  default: return "invalid";
  }
}
void writeFile(const std::filesystem::path &p, const std::string &bytes) {
  std::filesystem::create_directories(p.parent_path());
  std::ofstream f(p, std::ios::binary | std::ios::trunc);
  f << bytes;
}
} // namespace

namespace {
std::string withEditions(std::string raw, const std::optional<std::string> &created,
                         const std::optional<std::string> &writer) {
  auto chk = raw.rfind("\nCHECKSUM ");
  if (chk == std::string::npos)
    throw std::runtime_error("test fixture: sin checksum");
  std::string body = raw.substr(0, chk + 1);
  for (const char *tag : {"CREATED ", "BASE "}) {
    size_t at = 0;
    while ((at = body.find(tag)) != std::string::npos) {
      size_t eol = body.find('\n', at);
      body.erase(at, eol - at + 1);
    }
  }
  auto thumbAt = body.find("THUMB ");
  std::string stamp;
  if (created)
    stamp += "CREATED " + *created + "\n";
  if (writer)
    stamp += "BASE " + *writer + "\n";
  body.insert(thumbAt, stamp);
  return body + "CHECKSUM " + std::to_string(saveChecksum(body)) + "\n";
}
} // namespace

int main() {
  // --- Vectores editionKey (núcleo nativo) ---
  for (int i = 0; i < oracle262::kKeyCount; i++) {
    const auto &v = oracle262::kKeys[i];
    auto k = editionKey(v.in);
    check(bool(k) == v.valid, "editionKey validez #" + std::to_string(i) + " «" + v.in + "»");
    if (k)
      for (int j = 0; j < 5; j++)
        check((*k)[j] == v.k[j], "editionKey componente #" + std::to_string(i) + "." + std::to_string(j));
  }
  // --- Vectores orderEditions (núcleo nativo) ---
  for (int i = 0; i < oracle262::kOrderCount; i++) {
    const auto &v = oracle262::kOrders[i];
    auto r = orderEditions(v.a, v.b);
    int got = r ? *r : 2;
    check(got == v.res, "orderEditions «" + std::string(v.a) + "» vs «" + std::string(v.b) + "»");
  }
  // --- Vectores saveAge (núcleo nativo) ---
  for (int i = 0; i < oracle262::kAgeCount; i++) {
    const auto &v = oracle262::kAges[i];
    std::optional<std::string> cw = v.createdWith ? std::optional<std::string>(v.createdWith) : std::nullopt;
    std::optional<std::string> w = v.version ? std::optional<std::string>(v.version) : std::nullopt;
    EditionAge got = saveAge(cw, w, v.now); // bornIn se resuelve dentro de saveAge
    int g = got == EditionAge::Same ? 0 : got == EditionAge::Old ? 1 : got == EditionAge::Future ? 2 : 3;
    check(g == v.age, "saveAge(" + std::string(v.createdWith ? v.createdWith : "∅") + "," +
                          std::string(v.version ? v.version : "∅") + ",now=" + v.now + ")");
  }
  // --- Paridad del camino web (vy::web) contra los MISMOS vectores ---
  for (int i = 0; i < oracle262::kKeyCount; i++) {
    const auto &v = oracle262::kKeys[i];
    web::Json js = web::stringValue(v.in);
    auto k = web::edition(js);
    check(bool(k) == v.valid, "web::edition validez #" + std::to_string(i) + " «" + v.in + "»");
    if (k)
      for (int j = 0; j < 5; j++)
        check((*k)[j] == v.k[j], "web::edition componente #" + std::to_string(i) + "." + std::to_string(j));
  }
  for (int i = 0; i < oracle262::kOrderCount; i++) {
    const auto &v = oracle262::kOrders[i];
    int got = web::compare(web::stringValue(v.a), web::stringValue(v.b));
    check(got == v.res, "web::compare «" + std::string(v.a) + "» vs «" + std::string(v.b) + "»");
  }
  for (int i = 0; i < oracle262::kAgeCount; i++) {
    const auto &v = oracle262::kAges[i];
    web::Json r;
    r.type = web::Json::Object;
    if (v.createdWith)
      r.put(u"createdWith", web::stringValue(v.createdWith));
    if (v.version)
      r.put(u"version", web::stringValue(v.version));
    std::string got = web::age(r, web::stringValue(v.now));
    std::string want = ageName(v.age);
    check(got == want, "web::age #" + std::to_string(i) + " =" + got + " esperado=" + want);
  }
  // --- Integración .vyn real ---
  auto scratch = std::getenv("EDITION262_SCRATCH");
  auto dir = scratch && *scratch ? std::filesystem::path(scratch)
                                 : std::filesystem::temp_directory_path() /
                                       ("voyager-edition262-" + std::to_string(::getpid()));
  std::filesystem::remove_all(dir);
  std::filesystem::create_directories(dir);
  generation::Options genOptions;
  generation::Planet planet(genOptions);
  World w = planet.world;
  Player p;
  p.spawn(w);
  int bag[] = {2, 4, 6, 8, 10};
  SaveMeta m0;
  {
    SaveRepository repo;
    repo.init(dir);
    repo.save(0, w, p, bag, m0, false, false, "");
    repo.refresh();
    check(repo.newest() == 0, "Continuar selecciona el guardado recién creado");
    check(repo.slots[0].valid, "Guardado nuevo válido");
  }
  // Sellos estampados por save()
  std::string bytes;
  {
    std::ifstream f(dir / "slot1.vyn", std::ios::binary);
    bytes.assign(std::istreambuf_iterator<char>(f), {});
  }
  check(bytes.find(std::string("BASE ") + VY_BASE_VERSION + "\n") != std::string::npos,
        "El guardado estampa BASE en la edición actual");
  check(bytes.find(std::string("CREATED ") + VY_BASE_VERSION + "\n") != std::string::npos,
        "El guardado estampa CREATED en la edición actual");
  // Reescritura conserva createdWith (nació 1.7.57 simulado vía .vyn manufacturado)
  SaveMeta born;
  born.timestamp = 1000; // ts histórico seguro
  born.clock = 10;
  born.played = 5;
  born.cameraX = 0;
  born.cameraY = 0;
  born.thumb.resize(53 * 30 * 3);
  for (size_t i = 0; i < born.thumb.size(); i++)
    born.thumb[i] = uint8_t(i % 251);
  std::string bornOwn = serializePrototype(w, p, bag, &born); // sellos de la edición actual
  std::string legacyOld = withEditions(bornOwn, std::string("1.7.57"), std::string("1.8.2"));
  writeFile(dir / "slot2.vyn", legacyOld);
  {
    SaveRepository repo;
    repo.init(dir);
    check(repo.slots[1].valid, "Guardado con CREATED 1.7.57 (nacido en edición anterior): válido");
    check(repo.newest() != -1, "Hay candidato");
    // Reescritura del manufacturado: bornEdition se conserva, writerEdition se refresca
    // (m2 simula el SaveMeta que el juego tendría tras restore() del .vyn de 1.7.57)
    SaveMeta m2 = born;
    m2.bornEdition = "1.7.57";
    m2.writerEdition = "1.8.2";
    repo.save(1, w, p, bag, m2, true);
    repo.refresh();
    check(repo.slots[1].valid, "Reescritura válida");
    std::ifstream f(dir / "slot2.vyn", std::ios::binary);
    std::string after((std::istreambuf_iterator<char>(f)), {});
    check(after.find("CREATED 1.7.57\n") != std::string::npos, "createdWith sobrevive a la reescritura");
    check(after.find(std::string("BASE ") + VY_BASE_VERSION + "\n") != std::string::npos,
          "writerEdition queda en la edición actual");
  }
  // Guardado de una edición FUTURA: el .vyn manufacturado con sellos rotos debe
  // quedar inválido, no seleccionable, no cargable, no re-escribible ni exportable.
  std::string futureBytes = withEditions(bornOwn, std::string("1.9.0"), std::string("1.9.0"));
  writeFile(dir / "slot3.vyn", futureBytes);
  {
    SaveRepository repo;
    repo.init(dir);
    check(!repo.slots[2].valid, "Guardado futuro: inválido para esta edición");
    check(repo.slots[2].error.find("future") != std::string::npos,
          "El error del slot futuro dice future: «" + repo.slots[2].error + "»");
    check(repo.newest() != 2, "«Continuar» nunca elige el guardado futuro");
    bool threwSave = false, threwLoad = false, threwExport = false;
    try {
      repo.save(2, w, p, bag, SaveMeta{}, true);
    } catch (const std::exception &) {
      threwSave = true;
    }
    try {
      World w2;
      Player p2;
      int bag2[5]{};
      repo.load(2, w2, p2, bag2, nullptr);
    } catch (const std::exception &) {
      threwLoad = true;
    }
    try {
      repo.exportEntries({2});
    } catch (const std::exception &) {
      threwExport = true;
    }
    check(threwSave, "save() sobre edición futura se rechaza");
    check(threwLoad, "load() de edición futura se rechaza");
    check(threwExport, "exportEntries() de edición futura se rechaza");
  }
  // Guardado manufacturado con sello de edición NO VÁLIDO (bytes de sello torcido)
  {
    writeFile(dir / "slot3.vyn", withEditions(bornOwn, std::string("banana-edition"), std::string("1.8.2")));
    SaveRepository repo;
    repo.init(dir);
    check(!repo.slots[2].valid, "Sello de edición no válido: guardado inválido");
    check(repo.slots[2].error.find("edition") != std::string::npos ||
              repo.slots[2].error.find("checksum") != std::string::npos,
          "El error menciona la causa: «" + repo.slots[2].error + "»");
  }
  // Guardado heredado SIN sellos (formato anterior a la ronda-262): elegible
  {
    std::string legacy = withEditions(bornOwn, std::nullopt, std::nullopt); // formato anterior a la ronda-262
    writeFile(dir / "slot3.vyn", legacy);
    SaveRepository repo;
    repo.init(dir);
    check(repo.slots[2].valid, "Guardado sin sellos de edición (legacy): válido");
    check(repo.newest() != -1, "Legacy elegible para «Continuar»");
  }
  std::cout << "EDITION262_CPU_PASS vectors_keys=" << oracle262::kKeyCount
            << " orders=" << oracle262::kOrderCount << " ages=" << oracle262::kAgeCount
            << " checks=" << checks << (fails ? " FALLOS=" + std::to_string(fails) : "") << std::endl;
  return fails ? 1 : 0;
}

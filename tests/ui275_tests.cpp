//275: contratos CPU de los ítems 5 y 7 de la lista del usuario.
//Ítem 5: JourneySlots::remove explícito (válida sí; vacía/inválida no sin
//confirmación; symlink jamás) y publicación con reemplazo atómico
//(RENAME_EXCHANGE) solo con overwrite=true; el camino por defecto sigue
//sin sobrescribir nunca. TitleGame::remove refresca las filas del menú.
//Ítem 7: la raíz del título clásico ya no tiene fila de expediciones (6
//filas, la última es CRÉDITOS) y la pausa de expediciones ya no tiene
//«Experimental» en Root: vive en Settings (Audio/Gráficos/Experimental).
#include "journey_slots.hpp"
#include "title_game.hpp"
#include "pause202.hpp"
#include "startup_console.hpp"
#include "settings_ui.hpp"
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <unistd.h>
namespace fs = std::filesystem;
using namespace vy;
using namespace vy::expedition;

static int checks = 0;
#define CHECK(cond, msg)                                                                  \
  do {                                                                                    \
    ++checks;                                                                             \
    if (!(cond)) {                                                                        \
      std::printf("FAIL %s (line %d)\n", msg, __LINE__);                                  \
      return 1;                                                                           \
    }                                                                                     \
  } while (0)

template <class F> static bool throwsWith(F&&f, const char*needle) {
  try {
    f();
  } catch (const std::exception&e) {
    return std::string(e.what()).find(needle) != std::string::npos;
  }
  return false;
}
static void putFile(const fs::path&p, const std::string&bytes) {
  std::ofstream out(p, std::ios::binary);
  out << bytes;
}
static std::string getFile(const fs::path&p) {
  std::ifstream in(p, std::ios::binary);
  return {std::istreambuf_iterator<char>(in), std::istreambuf_iterator<char>()};
}

int main() {
  char tmpl[] = "/tmp/vy275-XXXXXX";
  char*dir = ::mkdtemp(tmpl);
  CHECK(dir != nullptr, "275 temp dir");
  const fs::path root = fs::path(dir) / "slots";
  const fs::path outside = fs::path(dir) / "outside";
  fs::create_directories(outside);
  putFile(outside / "sentinel.txt", "no tocar");

  JourneySlots bank(root.string());
  //create x2 (seeds distintas: bytes distintos)
  bank.create(0, surface::FreshOrigin{12345, {}});
  bank.create(1, surface::FreshOrigin{777, {}});
  auto rows = bank.scan();
  CHECK(rows[0].status == JourneySlots::Status::Valid, "275 slot0 valid after create");
  CHECK(rows[1].status == JourneySlots::Status::Valid, "275 slot1 valid after create");
  const std::string bytes0 = bank.snapshot(0);
  const std::string bytes1 = bank.snapshot(1);
  CHECK(!bytes0.empty() && bytes0 != bytes1, "275 seeds give different records");

  //Ítem 5a: crear sobre ocupada sin overwrite explícito sigue prohibido.
  CHECK(throwsWith([&] { bank.create(0, surface::FreshOrigin{999, {}}); }, "nunca se sobrescribe"),
        "275 create over occupied refused by default");
  CHECK(bank.snapshot(0) == bytes0, "275 refused create left slot0 intact");

  //Ítem 5b: reemplazo explícito atómico sobre la ranura ocupada.
  auto replaced = bank.create(0, surface::FreshOrigin{999, {}}, JourneySlots::Fault::None, true);
  CHECK(replaced.published && replaced.durable, "275 explicit replace published");
  CHECK(replaced.message.find("descarto") != std::string::npos, "275 replace message names the discard");
  CHECK(bank.snapshot(0) != bytes0, "275 replace changed the record");
  CHECK(bank.scan()[0].status == JourneySlots::Status::Valid, "275 replaced slot still valid");
  const std::string bytes0r = bank.snapshot(0);

  //Ítem 5c: importar con reemplazo explícito (fichero temporal Journey).
  const fs::path srcPath = fs::path(dir) / "src.vyjourney";
  putFile(srcPath, bytes1);
  auto preview = JourneySlots::preview(srcPath.string());
  CHECK(throwsWith([&] { bank.import(0, preview); }, "nunca se sobrescribe"), "275 import over occupied refused by default");
  auto imported = bank.import(0, preview, JourneySlots::Fault::None, true);
  CHECK(imported.published && imported.durable, "275 explicit import replace published");
  CHECK(bank.snapshot(0) == bytes1, "275 import replace byte-exact");
  CHECK(bank.snapshot(0) != bytes0r, "275 import replace discarded previous record");

  //Ítem 5d: borrado explícito de ranura válida; vacía no; inválida solo confirmada.
  bank.remove(1);
  CHECK(bank.scan()[1].status == JourneySlots::Status::Empty, "275 remove valid slot empties it");
  CHECK(throwsWith([&] { bank.remove(1); }, "Ranura vacia"), "275 remove empty slot refused");
  fs::create_directories(root / JourneySlots::name(3)); // slot-04 sin registro: inválida
  CHECK(bank.scan()[3].status == JourneySlots::Status::Invalid, "275 recordless slot is invalid");
  CHECK(throwsWith([&] { bank.remove(3); }, "no se borra"), "275 remove invalid slot refused by default");
  CHECK(bank.scan()[3].status == JourneySlots::Status::Invalid, "275 refused remove left invalid slot");
  bank.remove(3, true);
  CHECK(bank.scan()[3].status == JourneySlots::Status::Empty, "275 confirmed remove of invalid slot empties it");

  //Ítem 5e: symlink en la ranura jamás se sigue (ni borra ni reemplaza).
  ::symlink(outside.c_str(), (root / JourneySlots::name(2)).c_str());
  CHECK(bank.scan()[2].status == JourneySlots::Status::Invalid, "275 symlink slot scans invalid");
  CHECK(throwsWith([&] { bank.remove(2); }, "enlace simbolico"), "275 remove refuses symlink slot");
  CHECK(throwsWith([&] { bank.remove(2, true); }, "enlace simbolico"), "275 confirmed remove still refuses symlink");
  CHECK(throwsWith([&] { bank.create(2, surface::FreshOrigin{5, {}}, JourneySlots::Fault::None, true); }, "enlace simbolico"),
        "275 replace refuses symlink slot");
  CHECK(fs::is_symlink(root / JourneySlots::name(2)), "275 symlink untouched");
  CHECK(getFile(outside / "sentinel.txt") == "no tocar", "275 outside target untouched");

  //Ítem 5f: TitleGame (menú clásico) crea, borra y refresca; slot 3 (auto) intocable.
  {
    Config cfg;
    cfg.seed = 12345;
    TitleGame tg;
    const fs::path troot = fs::path(dir) / "title";
    tg.open(cfg, troot.string());
    CHECK(tg.rows()[0].status == JourneySlots::Status::Empty, "275 title starts empty");
    tg.create(0);
    CHECK(tg.rows()[0].status == JourneySlots::Status::Empty, "275 title rows are menu-time metadata");
    tg.open(cfg, troot.string());
    CHECK(tg.rows()[0].status == JourneySlots::Status::Valid, "275 title sees created slot after reopen");
    tg.remove(0);
    CHECK(tg.rows()[0].status == JourneySlots::Status::Empty, "275 title remove refreshes rows");
    CHECK(throwsWith([&] { tg.remove(3); }, "autoguardado"), "275 title never erases the autosave slot");
  }

  //Ítem 7a: raíz del título clásico con 6 filas; la última es CRÉDITOS.
  CHECK(std::string(startup::StartupConsole::label(false, 5, true)) == "CREDITOS", "275 title root row6 is credits");
  CHECK(std::string(startup::StartupConsole::label(false, 5, false)) == "CREDITS", "275 title root row6 EN credits");
  CHECK(std::string(startup::StartupConsole::id(false, 5)) == "credits", "275 title root row6 id credits");
  CHECK(startup::StartupConsole::fit(480, 270, 6).rows.size() == 6, "275 title menu geometry has six rows");
  {
    startup::Canvas c(480, 270);
    startup::StartupConsole::menu(c, false, 5, true); // pinta sin lanzar
    startup::StartupConsole::menu(c, true, 0, true);
  }
  CHECK(true, "275 title menus paint");
  { // la tesela de expediciones vive ahora en Ajustes > Home (id 3)
    startup::SettingsUI ui;
    ui.open();
    bool found = false;
    for (auto&ctl : ui.controls())
      if (ctl.id == 3) found = true;
    CHECK(found, "275 settings home carries the expeditions tile");
    CHECK(ui.control(3).box.w > 0, "275 expeditions tile has geometry");
  }

  //Ítem 7b: pausa journey sin Experimental en Root; en Settings tras Gráficos.
  {
    Pause202 desk;
    Config cfg;
    auto root = desk.rows(cfg, false, true);
    CHECK(root.size() == 6, "275 pause root has six rows");
    for (auto&r : root)
      CHECK(r.label != "Experimental", "275 pause root hides Experimental");
    desk.page = Pause202::Page::Settings;
    auto settings = desk.rows(cfg, false, true);
    CHECK(settings.size() == 4, "275 settings has four rows");
    CHECK(settings[0].label == "Audio" && settings[1].label == "Graficos", "275 settings audio/graphics first");
    CHECK(settings[2].label == "Experimental", "275 settings carries Experimental third");
    CHECK(settings[3].label == "Volver", "275 settings back last");
    desk.page = Pause202::Page::Experimental;
    CHECK(desk.rows(cfg, false, true).size() == 3, "275 experimental page intact");
  }

  std::error_code ec;
  fs::remove_all(dir, ec);
  std::printf("UI275_CPU_PASS checks=%d\n", checks);
  return 0;
}

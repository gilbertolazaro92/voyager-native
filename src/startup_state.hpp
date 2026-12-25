#pragma once
#include "state.hpp"
namespace vy::startup {
struct Signal {
  int phase;
  double u;
  bool ac;
};
inline Signal signalAt(double t) {
  if (!(t >= 1))
    return {0, 0, false};
  double a = std::fmod(t - 1, 24);
  if (a < 1)
    return {1, a, false};
  if (a < 3)
    return {2, 1, true};
  if (a < 3.25)
    return {3, (a - 3) * 4, a < 3.125};
  return {0, 0, false};
}
enum class Page {
  Choose,
  Ready,
  Film,
  Title,
  Play,
  Credits,
  Controls,
  Slots,
  Confirm,
  Pending,
  ExportSelect,
  TransferPath,
  TransferConfirm,
  Seed,
  FullSlots,
  FullConfirm,
  Game,
  Changelog,
  Banco
};
inline const char *pageName(Page p) {
  switch (p) {
  case Page::Choose:
    return "choose";
  case Page::Ready:
    return "ready";
  case Page::Film:
    return "film";
  case Page::Title:
    return "title";
  case Page::Play:
    return "play";
  case Page::Credits:
    return "credits";
  case Page::Controls:
    return "controls";
  case Page::Slots:
    return "slots";
  case Page::Confirm:
    return "confirm";
  case Page::Pending:
    return "pending";
  case Page::ExportSelect:
    return "export-select";
  case Page::TransferPath:
    return "transfer-path";
  case Page::TransferConfirm:
    return "transfer-confirm";
  case Page::Seed:
    return "seed";
  case Page::FullSlots:return "full-slots";
  case Page::FullConfirm:return "full-confirm";
  case Page::Game:
    return "game";
  case Page::Changelog:
    return "changelog";
  case Page::Banco:
    return "banco";
  }
  return "?";
}
// Direct port of FirstOpening; no world/save writes are performed here.
struct Opening {
  std::string mark, language;
  bool muted = false;
  bool pending() const {
    return mark == "pending:es" || mark == "pending:en";
  }
  Page gate(bool hasSave) const {
    if (hasSave || mark == "done")
      return Page::Title;
    if (pending())
      return Page::Ready;
    if (language == "es" || language == "en")
      return Page::Title;
    return Page::Choose;
  }
  void begin(const std::string &lang) {
    if (lang == "es" || lang == "en") {
      mark = "pending:" + lang;
      language = lang;
    }
  }
  void finish() {
    mark = "done";
  }
  void load(const std::filesystem::path &path) {
    std::ifstream in(path);
    std::string k, v;
    while (in >> k >> v) {
      if (k == "mark" && (v == "done" || v == "pending:es" || v == "pending:en"))
        mark = v;
      if (k == "language" && (v == "es" || v == "en"))
        language = v;
      if (k == "muted")
        muted = v == "1";
    }
  }
  void save(const std::filesystem::path &path) const {
    atomicWrite(path, "mark " + (mark.empty() ? "none" : mark) + "\nlanguage " +
                          (language.empty() ? "none" : language) + "\nmuted " +
                          std::to_string(int(muted)) + "\n");
  }
};
struct Navigation {
  Page page = Page::Choose, returnPage = Page::Title;
  Opening opening;
  int index = 0;
  double time = 0, hold = 0, titleTime = 0, signalTime = 0;
  bool visible = true, repeating = false;
  bool es() const {
    return opening.language != "en";
  }
  void boot(bool saved) {
    page = opening.gate(saved);
    if (page == Page::Ready)
      opening.language = opening.mark.substr(8);
  }
  void start(bool replay = false) {
    page = Page::Film;
    repeating = replay;
    time = hold = 0;
    index = 0;
  }
  void finish() {
    if (!repeating)
      opening.finish();
    page = Page::Title;
    index = 0;
    hold = 0;
    titleTime = signalTime = 0;
  }
  void focus(bool v) {
    visible = v;
    hold = 0;
  }
  void tick(double dt, bool skipping) {
    if (!visible)
      return;
    if (page == Page::Film) {
      time = std::min(32., time + std::max(0., dt));
      hold = skipping ? std::min(1., hold + std::max(0., dt)) : 0;
      if (time >= 32 || hold >= 1)
        finish();
    } else if (page == Page::Title || page == Page::Play) {
      titleTime += dt;
      if (page == Page::Title)
        signalTime += dt;
    }
  }
  int count() const {
    switch (page) {
    case Page::Choose:
      return 3;
    case Page::Ready:
    case Page::Film:
      return 2;
    case Page::Seed:
      return 9;
    case Page::Title:
    case Page::Play:
      return 6;
    case Page::Credits:
      return 4;
    case Page::Changelog:
      return 1;
    case Page::Banco:
      return 17; //285: 13 interruptores + TODAS/BORRAR/NUEVA F0/VOLVER
    case Page::Slots:
      return 4;
    default:
      return 1;
    }
  }
  void move(int delta) {
    index = (index + delta + count()) % count();
    hold = 0;
  }
};
} // namespace vy::startup

#include "../src/startup_audio.hpp"
#include "../src/startup_state.hpp"
#include <iostream>
#include <stdexcept>
using namespace vy::startup;
int checks = 0;
void check(bool b) {
  checks++;
  if (!b)
    throw std::runtime_error("Startup check " + std::to_string(checks));
}
int main() {
  try {
    std::ifstream in("reference/startup-golden.txt");
    check(bool(in));
    std::string kind;
    while (in >> kind) {
      if (kind == "gate") {
        std::string mark, lang, expected;
        int has;
        in >> mark >> lang >> has >> expected;
        Opening o;
        o.mark = mark == "_" ? "" : mark;
        o.language = lang == "_" ? "" : lang;
        auto p = o.gate(has);
        check(expected == pageName(p));
      } else {
        double t, u;
        int phase, ac;
        in >> t >> phase >> u >> ac;
        auto s = signalAt(t);
        check(s.phase == phase);
        check(std::abs(s.u - u) < 1e-10);
        check(s.ac == bool(ac));
      }
    }
    Navigation n;
    n.boot(false);
    check(n.page == Page::Choose);
    n.opening.begin("en");
    check(n.opening.mark == "pending:en");
    n.boot(false);
    check(n.page == Page::Ready);
    check(!n.es());
    n.start();
    n.tick(.6, true);
    check(n.page == Page::Film);
    check(n.hold == .6);
    n.tick(.1, false);
    check(n.hold == 0);
    n.tick(.8, true);
    n.focus(false);
    n.tick(4, true);
    check(n.page == Page::Film);
    check(n.hold == 0);
    double t = n.time;
    n.focus(true);
    n.tick(.1, false);
    check(std::abs(n.time - t - .1) < 1e-10);
    n.tick(1, true);
    check(n.page == Page::Title);
    check(n.opening.mark == "done");
    n.opening.mark = "pending:es";
    n.start(true);
    n.tick(32, false);
    check(n.page == Page::Title);
    check(n.opening.mark == "pending:es");
    n.start();
    n.tick(32, false);
    check(n.opening.mark == "done");
    n.page = Page::Choose;
    n.index = 0;
    n.move(-1);
    check(n.index == 2);
    n.move(1);
    check(n.index == 0);
    n.page = Page::Play;
    n.move(-1);
    check(n.index == 5);
    IntroAudio a;
    a.playing = true;
    std::array<float, 2048> samples{};
    double peak = 0;
    double energy = 0;
    for (int j = 0; j < 1400; j++) {
      a.samples(samples.data(), 1024);
      bool finite = true;
      for (float v : samples) {
        finite = finite && std::isfinite(v);
        peak = std::max(peak, double(std::abs(v)));
        energy += v * v;
      }
      check(finite);
    }
    check(peak > .01 && peak < 1);
    check(energy > 1);
    for (auto &note : notes) {
      check(IntroAudio::envelope(note, 0) == 0);
      check(std::abs(IntroAudio::envelope(note, note.duration)) < 1e-10);
    }
    std::cout << "PASS " << checks << " startup checks, " << sizeof(void *) * 8
              << "-bit; original gates/signals matched; PCM peak=" << peak << ".\n";
    return 0;
  } catch (const std::exception &e) {
    std::cerr << e.what() << '\n';
    return 1;
  }
}

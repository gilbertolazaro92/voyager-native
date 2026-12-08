// CPU compositor benchmark and native0.11 regression capture; no SDL window/audio/world.
#define main voyager_application_entry
#include "../src/main.cpp"
#undef main
int main(int argc, char **argv) {
  try {
    bool corpus = argc > 1 && std::string(argv[1]) == "--corpus";
    startup::Frontend front;
    front.pack.load("assets/startup.vyp");
    for (bool es : {false, true})
      for (int i = 0; i < (corpus ? 161 : 32); ++i) {
        double time = corpus ? i * .2 : std::min(31.95, i + 0.47);
        front.nav.opening.language = es ? "es" : "en";
        front.nav.page = startup::Page::Film;
        front.nav.time = time;
        front.nav.index = i % 2;
        front.nav.opening.muted = i % 3 == 0;
        front.nav.hold = (i % 5) * .17;
        auto start = std::chrono::steady_clock::now();
        auto frame = front.render();
        auto end = std::chrono::steady_clock::now();
        uint64_t hash = 14695981039346656037ull;
        for (auto v : frame.r.data) {
          hash ^= v;
          hash *= 1099511628211ull;
        }
        std::cout << (es ? "es" : "en") << ' ' << i << ' ' << std::hex << hash << std::dec << ' '
                  << std::chrono::duration<double, std::milli>(end - start).count() << '\n';
      }
  } catch (const std::exception &e) {
    std::cerr << e.what() << '\n';
    return 1;
  }
}

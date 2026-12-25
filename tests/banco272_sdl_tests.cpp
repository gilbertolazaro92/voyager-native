//272 Dev banco (SDL/GL) — el «Banco de pruebas» de 1.8.2 ejercitado de verdad
//en pantalla: cinco toques de puntero sobre la Alondra del título abren el
//panel; los interruptores alternan y persisten en voyager.banco.v1; el gesto
//fuera de la Alondra NO abre; TODAS/BORRAR/VOLVER funcionan y persisten; el
//panel se reabre con lo guardado; render GL sin errores; el aviso «Banco: …»
//derivado del archivo persistido (applyNotice) es verificable; cobertura de
//apply()/consume() y del host (benchToast al HUD) = tests/banco272_tests.cpp
//(CPU) — aquí NO se arranca una expedición. Requiere GL 1.4 (CI: Xvfb+Mesa).
#define main voyager_banco272_wrapped
#include "../src/main.cpp"
#undef main
#include <fstream>
#include <cstdio>
namespace fs = std::filesystem;
static int checks272 = 0;
static void ck272(bool ok, const char *msg) {
  ++checks272;
  if (!ok) throw std::runtime_error(std::string("Banco272 SDL check falló: ") + msg);
}
static int jr272(double x) { return int(std::lround(x)); }
static void draw272(App &a) {
  glGetError(); // limpia cualquier error previo
  a.render(-1);
  a.ink.present(a.win);
  glFinish();
  ck272(glGetError() == GL_NO_ERROR, "GL limpio tras render");
}
static void click272(App &a, double cx, double cy) {
  int ww, wh, dw, dh;
  SDL_GetWindowSize(a.win, &ww, &wh);
  SDL_GL_GetDrawableSize(a.win, &dw, &dh);
  int x = jr272((a.ink.viewX + cx * a.ink.viewW / 480.) * ww / double(dw));
  int y = jr272((a.ink.viewY + cy * a.ink.viewH / 270.) * wh / double(dh));
  SDL_WarpMouseInWindow(a.win, x, y);
  SDL_PumpEvents();
  SDL_Event e{};
  e.type = SDL_MOUSEBUTTONDOWN;
  e.button.windowID = SDL_GetWindowID(a.win);
  e.button.button = SDL_BUTTON_LEFT;
  e.button.x = x;
  e.button.y = y;
  a.event(e);
  e.type = SDL_MOUSEBUTTONUP;
  e.button.windowID = SDL_GetWindowID(a.win);
  a.event(e);
}
static void key272(App &a, SDL_Keycode key) {
  SDL_Event e{};
  e.type = SDL_KEYDOWN;
  e.key.windowID = SDL_GetWindowID(a.win);
  e.key.keysym.sym = key;
  a.event(e);
  e.type = SDL_KEYUP;
  e.key.windowID = SDL_GetWindowID(a.win);
  a.event(e);
}
static std::string readFile(const fs::path &p) {
  std::ifstream in(p, std::ios::binary);
  return std::string((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
}
int main(int argc, char **argv) {
  SDL_GLContext gl = nullptr;
  SDL_Window *win = nullptr;
  try {
    ck272(argc >= 2, "argumento de scratch (directorio exclusivo)");
    auto root = fs::absolute(argv[1]);
    auto cfgHome = root / "config", dataHome = root / "data";
    fs::remove_all(cfgHome); // scratch exclusivo: arranque siempre limpio
    fs::remove_all(dataHome);
    fs::create_directories(cfgHome);
    fs::create_directories(dataHome);
    setenv("XDG_CONFIG_HOME", cfgHome.string().c_str(), 1);
    setenv("XDG_DATA_HOME", dataHome.string().c_str(), 1);
    ck272(SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO | SDL_INIT_GAMECONTROLLER) == 0, "SDL init");
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 1);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 4);
    win = SDL_CreateWindow("Voyager272 banco", 0, 0, 960, 540, SDL_WINDOW_OPENGL | SDL_WINDOW_RESIZABLE);
    ck272(win != nullptr, "ventana");
    gl = SDL_GL_CreateContext(win);
    ck272(gl != nullptr, "GL14");
    {
      App a;
      a.win = win;
      a.ink.init("assets");
      a.front.init("assets", false);
      a.front.nav.visible = true;
      a.front.change(startup::Page::Title);
      ck272(a.front.nav.page == startup::Page::Title, "arranque en título");
      draw272(a); // un frame real: fija ink.viewX/viewW/viewY/viewH
      auto bancoDir = cfgHome / "voyager-native-prototype";
      const char *kBanco = "/voyager.banco.v1";
      auto bancoFile = bancoDir / "voyager.banco.v1";
      (void)kBanco;
      // 1–4 toques sobre la Alondra: NO abren el panel
      for (int i = 1; i <= 4; ++i) {
        click272(a, 100, 150);
        ck272(a.front.nav.page == startup::Page::Title, "hasta 4 toques no abren el panel");
        ck272(a.front.bancoTapCount_ == i, "contador de toques acumulado");
      }
      // fuera del área de la Alondra (y de las filas del menú, y=10) no cuenta
      click272(a, 470, 10);
      ck272(a.front.nav.page == startup::Page::Title && a.front.bancoTapCount_ == 4, "toque fuera de la Alondra no cuenta");
      // 5.º toque abre el panel «Banco»
      click272(a, 100, 150);
      ck272(a.front.nav.page == startup::Page::Banco, "5 toques sobre la Alondra abren el banco");
      ck272(a.front.bancoTapCount_ == 0, "contador consumido al abrir");
      draw272(a); // render real del panel
      ck272(!fs::exists(bancoFile), "ningún archivo antes de marcar nada");
      // interruptor 0 (EVA Vida) vía teclado
      a.front.nav.index = 0;
      key272(a, SDLK_RETURN);
      ck272(a.front.banco_.flags[0], "EVA Vida ON tras RETURN en el panel");
      ck272(fs::exists(bancoFile), "archivo de banco creado");
      ck272(readFile(bancoFile).find("\"eva:health\":true") != std::string::npos, "interruptor 0 persistido");
      ck272(readFile(bancoFile).find("\"credits\":false") != std::string::npos, "el resto del archivo queda en false");
      draw272(a); // panel con una marca
      // ESC vuelve al título; reabrir carga las marcas del archivo
      key272(a, SDLK_ESCAPE);
      ck272(a.front.nav.page == startup::Page::Title, "ESC vuelve al título");
      for (int i = 0; i < 5; ++i)
        click272(a, 100, 150);
      ck272(a.front.nav.page == startup::Page::Banco, "cinco toques reabren el panel");
      ck272(a.front.banco_.flags[0], "las marcas persisten entre aperturas (recargadas del archivo)");
      // «TODAS» por puntero (fila 13) y persistencia
      click272(a, 18 + 70, 224 + 15);
      ck272(a.front.banco_.flags[0] && a.front.banco_.flags[12], "TODAS enciende los trece interruptores");
      ck272(readFile(bancoFile).find("\"credits\":true") != std::string::npos, "TODAS persistido");
      ck272(vy::dev::applyNotice(vy::dev::load(bancoDir), true).rfind("Banco: ", 0) == 0 &&
                vy::dev::applyNotice(vy::dev::load(bancoDir), true).find("5000 CR") != std::string::npos,
            "el aviso «Banco: …» deriva del archivo persistido");
      // «BORRAR» por puntero (fila 14) y persistencia
      click272(a, 132 + 54, 224 + 15);
      ck272(!vy::dev::load(bancoDir).any(), "BORRAR deja el archivo sin marcas");
      ck272(vy::dev::applyNotice(vy::dev::load(bancoDir), true).empty(), "sin marcas ⇒ el aviso queda vacío");
      //285 «NUEVA F0» (fila 15): todo al máximo + marca fortressTest en el archivo
      click272(a, 246 + 54, 224 + 15);
      ck272(vy::dev::load(bancoDir).fortressTest && vy::dev::load(bancoDir).flags[0] && vy::dev::load(bancoDir).flags[12], "«NUEVA F0» enciende todo y marca la prueba F0");
      ck272(readFile(bancoFile).find("\"fortressTest\":true") != std::string::npos, "marca fortressTest persistida");
      click272(a, 132 + 54, 224 + 15); // BORRAR la apaga de nuevo
      ck272(!vy::dev::load(bancoDir).any(), "BORRAR deja también la marca F0 apagada");
      // «VOLVER» (fila 16) devuelve al título
      a.front.nav.index = 16;
      key272(a, SDLK_RETURN);
      ck272(a.front.nav.page == startup::Page::Title, "VOLVER al título");
      // cinco toques más reabren (gesto reutilizable tras volver)
      for (int i = 0; i < 5; ++i)
        click272(a, 100, 150);
      ck272(a.front.nav.page == startup::Page::Banco, "cinco toques reabren de nuevo");
      draw272(a);
      a.front.change(startup::Page::Title);
      draw272(a);
      a.front.destroy(a.ink);
      if (a.gameInitialized)
        a.art.destroy(a.ink);
      a.floraTool.destroy();
      a.reliefArt.destroy(a.ink);
      a.lightArt.destroy(a.ink);
      a.ink.destroyFrame();
      glDeleteTextures(1, &a.ink.tex);
    }
    SDL_GL_DeleteContext(gl);
    gl = nullptr;
    SDL_DestroyWindow(win);
    win = nullptr;
    SDL_Quit();
    std::cout << "BANCO272_SDL_PASS checks=" << checks272 << " GL_ERRORS=0\n";
    return 0;
  } catch (const std::exception &e) {
    std::cerr << "BANCO272_SDL_FAIL " << e.what() << '\n';
    if (gl)
      SDL_GL_DeleteContext(gl);
    if (win)
      SDL_DestroyWindow(win);
    SDL_Quit();
    return 1;
  }
}

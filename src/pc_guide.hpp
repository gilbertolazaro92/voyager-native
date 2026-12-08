#pragma once
#include "slots_ui.hpp"
// PC adaptation of pad_guide.js. Its panel, palette and standard-position silhouette
// are retained; rows describe ONLY native playable bindings, not the flight original.
namespace vy::startup {
struct PCGuide {
  int page = 0;
  bool pad = false;
  static constexpr int pages = 4;
  static constexpr const char *ink = "#e3eff7", *mint = "#97e3bc", *gold = "#f7c879";
  struct Rect {
    int x, y, w, h;
    const char *color;
  };
  // Local to silhouette centre. Original 402x208 padHelp geometry.
  static std::vector<Rect> silhouette() {
    return {
        {-49, -23, 98, 35, "#557387"}, {-54, -12, 108, 19, "#557387"}, {-52, 5, 22, 15, "#557387"},
        {30, 5, 22, 15, "#557387"},    {-45, -27, 23, 5, "#8aa4ae"},   {22, -27, 23, 5, gold},
        {-14, 2, 4, 4, "#90adb2"},     {10, 2, 4, 4, "#90adb2"},       {-38, -13, 14, 4, ink},
        {-33, -18, 4, 14, ink},        {29, -8, 5, 5, "#a4dfa1"},      {35, -14, 5, 5, "#e99a85"},
        {23, -14, 5, 5, "#91bfe2"},    {29, -20, 5, 5, gold}};
  }
  static Box button(int id) {
    if (id == 0)
      return {355, 216, 78, 18};
    if (id == 1)
      return {47, 216, 26, 18};
    if (id == 2)
      return {77, 216, 26, 18};
    return {110, 216, 68, 18};
  }
  void show(bool p, int context) {
    pad = p;
    page = std::clamp(context, 0, pages - 1);
  }
  void move(int d) {
    page = ((page + d) % pages + pages) % pages;
  }
  // true means close, never an action on the covered game/modal.
  bool command(int id) {
    if (id == 0)
      return true;
    if (id == 1)
      move(-1);
    if (id == 2)
      move(1);
    if (id == 3)
      pad = !pad;
    return false;
  }
  static const char *title(int p, bool es) {
    const char *a[] = {"EVA TERRESTRE", "MOCHILA / BODEGA", "ALONDRA / CUADERNO",
                       "SISTEMA / CONSULTA"};
    const char *b[] = {"GROUND EVA", "BACKPACK / HOLD", "ALONDRA / LIBRARY", "SYSTEM / REFERENCE"};
    return es ? a[p] : b[p];
  }
  std::vector<std::string> rows(bool es) const {
    if (page == 0) {
      if (pad)
        return es ? std::vector<std::string>{"STICK IZQ. / CRUCETA: CAMINAR",
                                             "ARRIBA 0,5 S: JET (STICK)",
                                             "AGUA: ARRIBA/ABAJO PARA NADAR",
                                             "A: SALTAR   STICK DER.: MIRA",
                                             "RT USAR/DISPARO   LT MODO",
                                             "X: ACCESO ALONDRA   R3: LUZ",
                                             "LB / RB: ZOOM - / +",
                                             "VISTA: MOCHILA   MENÚ: PAUSA",
                                             "L3: CUADERNO SÓLO EN CABINA"}
                  : std::vector<std::string>{
                        "LEFT STICK / D-PAD: WALK",  "HOLD STICK UP 0.5 S: JET",
                        "WATER: UP/DOWN TO SWIM",   "A: JUMP   RIGHT STICK: AIM",
                        "RT USE/FIRE   LT TOOL MODE", "X: ALONDRA ACCESS   R3: LAMP",
                        "LB / RB: ZOOM - / +",       "VIEW: BACKPACK   MENU: PAUSE",
                        "L3: LIBRARY WHILE SEATED"};
      return es ? std::vector<std::string>{"A/D / FLECHAS: CAMINAR",
                                           "ESPACIO: SALTAR   W/ARRIBA: JET",
                                           "RATÓN: MIRA   E/CLIC IZQ.: USAR",
                                           "BROCA / TALA / RECOGER SEGÚN MIRA",
                                           "C: ACCESO ALONDRA   T: LUZ",
                                           "AGUA: W/S O ARRIBA/ABAJO NADAR",
                                           "I: MOCHILA   ESC: PAUSA",
                                           "F1: ESTA GUÍA   F2: AJUSTES",
                                           "V: MODO  X/L/CLIC: DISPARO"}
                : std::vector<std::string>{"A/D / ARROWS: WALK",
                                           "SPACE: JUMP   W/UP: JET",
                                           "MOUSE: AIM   E/LEFT CLICK: USE",
                                           "DRILL / FELL / GATHER AT SIGHT",
                                           "C: ALONDRA ACCESS   T: LAMP",
                                           "WATER: W/S OR UP/DOWN TO SWIM",
                                           "I: BACKPACK   ESC: PAUSE",
                                           "F1: THIS GUIDE   F2: SETTINGS",
                                           "V: MODE  X/L/CLICK: FIRE"};
    }
    if (page == 1) {
      if (pad)
        return es ? std::vector<std::string>{"STICK IZQ. / CRUCETA: ELEGIR",
                                             "A: TOMAR / COLOCAR / ACCIÓN",
                                             "X: ÁREA DE ACCIONES",
                                             "Y: PILA / MITAD / UNA",
                                             "LT / RT: CANTIDAD - / +",
                                             "LB / RB: EVA / BODEGA 1 / 2",
                                             "B: CANCELAR PILA / VOLVER",
                                             "VISTA: CERRAR   MENÚ: VOLVER",
                                             "STICK DER.: LLAVES   X: RECOGER"}
                  : std::vector<std::string>{"LEFT STICK / D-PAD: SELECT",
                                             "A: PICK / PLACE / ACTION",
                                             "X: ACTIONS AREA",
                                             "Y: STACK / HALF / ONE",
                                             "LT / RT: QUANTITY - / +",
                                             "LB / RB: EVA / HOLD 1 / 2",
                                             "B: CANCEL STACK / BACK",
                                             "VIEW: CLOSE   MENU: BACK",
                                             "RIGHT STICK: KEYS   X: COLLECT"};
      return es ? std::vector<std::string>{"CLIC: ELEGIR   ARRASTRAR: MOVER",
                                           "ENTER: TOMAR / COLOCAR / ACCIÓN",
                                           "FLECHAS: ELEGIR   F: ACCIONES",
                                           "H / 1-3: PILA / MITAD / UNA",
                                           ", / .: CANTIDAD - / +",
                                           "TAB: EVA / BODEGA   Q/R: VISTAS",
                                           "PGUP / PGDN: PÁGINA DE BODEGA",
                                           "ESC: CANCELAR PILA / VOLVER",
                                           "L: LLAVES DE RETORNO   C: RECOGER"}
                : std::vector<std::string>{
                      "CLICK: SELECT   DRAG: MOVE",   "ENTER: PICK / PLACE / ACTION",
                      "ARROWS: SELECT   F: ACTIONS",  "H / 1-3: STACK / HALF / ONE",
                      ", / .: QUANTITY - / +",        "TAB: EVA / HOLD   Q/R: VIEWS",
                      "PGUP / PGDN: HOLD PAGE",       "ESC: CANCEL STACK / BACK",
                      "L: RETURN KEYS   C: COLLECT CASE"};
    }
    if (page == 2) {
      if (pad)
        return es ? std::vector<std::string>{"X: ENTRAR / SALIR DE ALONDRA",
                                             "X: CANCELAR ACERCAMIENTO",
                                             "ESPERA DURANTE LA ESCLUSA",
                                             "VISTA: MOCHILA / BODEGA",
                                             "L3: CUADERNO SENTADO Y ESTABLE",
                                             "CRUCETA: FICHA / PÁGINA",
                                             "A: ABRIR FICHA CONOCIDA",
                                             "B: ÍNDICE / CERRAR CUADERNO",
                                             "SIN DESPEGUE NI SISTEMAS DE NAVE"}
                  : std::vector<std::string>{
                        "X: ENTER / EXIT ALONDRA",      "X: CANCEL APPROACH",
                        "WAIT WHILE AIRLOCK IS MOVING", "VIEW: BACKPACK / HOLD",
                        "L3: LIBRARY WHILE SEATED",     "D-PAD: ENTRY / PAGE",
                        "A: OPEN KNOWN ENTRY",          "B: INDEX / CLOSE LIBRARY",
                        "NO TAKEOFF OR SHIP SYSTEMS"};
      return es ? std::vector<std::string>{"C: ENTRAR / SALIR DE ALONDRA",
                                           "C: CANCELAR ACERCAMIENTO",
                                           "ESPERA DURANTE LA ESCLUSA",
                                           "I: MOCHILA / BODEGA",
                                           "K / ICONO: CUADERNO EN CABINA",
                                           "FLECHAS: FICHA / PÁGINA",
                                           "ENTER / CLIC: ABRIR FICHA",
                                           "ESC: ÍNDICE / CERRAR CUADERNO",
                                           "DESCONOCIDAS: OBTÉN EL MATERIAL"}
                : std::vector<std::string>{
                      "C: ENTER / EXIT ALONDRA",         "C: CANCEL APPROACH",
                      "WAIT WHILE AIRLOCK IS MOVING",    "I: BACKPACK / HOLD",
                      "K / ICON: LIBRARY IN CABIN",      "ARROWS: ENTRY / PAGE",
                      "ENTER / CLICK: OPEN ENTRY",       "ESC: INDEX / CLOSE LIBRARY",
                      "UNKNOWN ENTRY: FIND THE MATERIAL"};
    }
    if (pad)
      return es ? std::vector<std::string>{"MENÚ: PAUSA   A: ACEPTAR",
                                           "B: VOLVER   CRUCETA: ELEGIR",
                                           "GUARDAR / CARGAR DESDE PAUSA",
                                           "AJUSTES Y AYUDA DESDE PAUSA",
                                           "GUÍA: LB/RB CAMBIAR PÁGINA",
                                           "GUÍA: Y CAMBIAR PC / MANDO",
                                           "GUÍA: A/B/MENÚ VOLVER",
                                           "AL DESCONECTAR SE BLOQUEA EL USO",
                                           "Y: CATALOGO; X/VIEW: ATLAS"}
                : std::vector<std::string>{"MENU: PAUSE   A: ACCEPT",
                                           "B: BACK   D-PAD: SELECT",
                                           "SAVE / LOAD FROM PAUSE",
                                           "SETTINGS AND GUIDE FROM PAUSE",
                                           "GUIDE: LB/RB CHANGE PAGE",
                                           "GUIDE: Y SWITCH PC / GAMEPAD",
                                           "GUIDE: A/B/MENU BACK",
                                           "DISCONNECT BLOCKS HELD ACTIONS",
                                           "Y: CATALOGUE; X/VIEW: ATLAS"};
    return es ? std::vector<std::string>{"F5: GUARDAR   F9: CARGAR",
                                         "F2: AJUSTES   F11: PANTALLA",
                                         "1-6: DETALLE   F6: 30 / 60 FPS",
                                         "GUÍA: IZQ./DER. CAMBIAR PÁGINA",
                                         "GUÍA: TAB CAMBIAR PC / MANDO",
                                         "GUÍA: F1 / ESC / ENTER VOLVER",
                                         "CTRL+Q: SALIR",
                                         "M: CATALOGO; G: ATLAS (SIN VIAJE)",
                                         "JUEGO PARCIAL / SIN MULTIJUGADOR"}
              : std::vector<std::string>{"F5: SAVE   F9: LOAD",
                                         "F2: SETTINGS   F11: FULLSCREEN",
                                         "1-6: DETAIL   F6: 30 / 60 FPS",
                                         "GUIDE: LEFT/RIGHT CHANGE PAGE",
                                         "GUIDE: TAB SWITCH PC / GAMEPAD",
                                         "GUIDE: F1 / ESC / ENTER BACK",
                                         "CTRL+Q: QUIT",
                                         "M: CATALOGUE; G: ATLAS (NO TRAVEL)",
                                         "PARTIAL GAME / NO MULTIPLAYER"};
  }
  enum class Context { EVA, Cabin, Approach, Transit };
  static std::string hint(Context c, bool pad, bool es) {
    if (c == Context::Cabin)
      return pad ? (es ? "X SALIR  VISTA MOCHILA/BODEGA  L3 CUADERNO  MENÚ PAUSA"
                       : "X EXIT  VIEW BACKPACK/HOLD  L3 LIBRARY  MENU PAUSE")
                 : (es ? "C SALIR  I MOCHILA/BODEGA  K CUADERNO  F1 GUÍA"
                       : "C EXIT  I BACKPACK/HOLD  K LIBRARY  F1 GUIDE");
    if (c == Context::Approach)
      return pad ? (es ? "X CANCELAR ACERCAMIENTO  MENÚ PAUSA" : "X CANCEL APPROACH  MENU PAUSE")
                 : (es ? "C CANCELAR ACERCAMIENTO  F1 GUÍA" : "C CANCEL APPROACH  F1 GUIDE");
    if (c == Context::Transit)
      return es ? "ACCESO EN CURSO: ESPERA A LA ESCLUSA" : "ACCESS IN PROGRESS: WAIT FOR AIRLOCK";
    return pad ? (es ? "IZQ MOVER/JET  A SALTO  RT USAR  X NAVE  VISTA SACO  MENÚ PAUSA"
                     : "LEFT MOVE/JET  A JUMP  RT USE  X SHIP  VIEW BAG  MENU PAUSE")
               : (es ? "A/D MOVER  ESP SALTO  W JET  E USAR  I SACO  C NAVE  F1 GUÍA"
                     : "A/D MOVE  SPACE JUMP  W JET  E USE  I BAG  C SHIP  F1 GUIDE");
  }
  Canvas render(bool es) const {
    Canvas c(480, 270);
    c.alpha = .94;
    c.R(0, 0, 480, 270, "#050a14");
    c.alpha = 1;
    c.R(39, 31, 402, 208, "#0e1c2c");
    c.R(39, 31, 402, 17, "#21394b");
    c.R(39, 31, 3, 17, mint);
    uiText(c, es ? "GUÍA PC / CONTROLES NATIVOS" : "PC GUIDE / NATIVE CONTROLS", 47, 36, ink);
    uiText(c, "STD / 01", 434, 36, mint, 2);
    uiText(c, pad ? (es ? "MANDO" : "GAMEPAD") : "PC", 107, 58, mint, 1);
    uiText(c, title(page, es), 183, 58, gold);
    if (pad) {
      // Circles rasterized with the existing native pixel ellipse, not Canvas antialiasing.
      auto boxes = silhouette();
      for (size_t i = 0; i < 6; ++i) {
        auto b = boxes[i];
        c.R(111 + b.x, 130 + b.y, b.w, b.h, b.color);
      }
      for (int d : {-1, 1})
        c.O(111 + d * 12, 134, 7, 7, "#24394a");
      for (size_t i = 6; i < boxes.size(); ++i) {
        auto b = boxes[i];
        c.R(111 + b.x, 130 + b.y, b.w, b.h, b.color);
      }
      uiText(c, es ? "ESTÁNDAR" : "STANDARD", 111, 170, mint, 1);
    } else {
      c.R(56, 109, 108, 42, "#557387");
      c.R(59, 112, 102, 36, "#24394a");
      for (int y = 0; y < 3; ++y)
        for (int x = 0; x < 9; ++x)
          c.R(63 + x * 11, 116 + y * 9, 8, 5, ink);
      c.R(84, 143, 45, 3, mint);
      c.O(112, 183, 11, 16, "#557387");
      c.R(111, 168, 2, 12, gold);
      c.R(102, 182, 20, 1, "#24394a");
      uiText(c, es ? "TECLADO / RATÓN" : "KEYS / MOUSE", 111, 85, mint, 1);
    }
    auto lines = rows(es);
    int y = 79;
    for (size_t i = 0; i < lines.size(); ++i, y += 14)
      uiText(c, lines[i], 183, y, i == 4 ? gold : ink);
    for (int i = 0; i < 4; ++i) {
      auto r = button(i);
      c.R(r.x, r.y, r.w, r.h, "#395466");
      c.R(r.x + 1, r.y + 1, r.w - 2, r.h - 2, "#203447");
      std::string s = i == 0   ? (es ? "Volver" : "Back")
                      : i == 1 ? "<"
                      : i == 2 ? ">"
                      : pad    ? "PC"
                               : (es ? "Mando" : "Gamepad");
      uiText(c, s, r.x + r.w / 2, r.y + 5, mint, 1);
    }
    uiText(c, std::to_string(page + 1) + " / 4", 237, 222, gold, 1);
    return c;
  }
};
} // namespace vy::startup

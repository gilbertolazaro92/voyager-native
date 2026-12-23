#pragma once
#include "quality.hpp"
#include "journey_graphics.hpp"
#include "classic_presentation.hpp"
#include "presentation_timing.hpp"
#include "build_identity.hpp"
#include "startup_console.hpp"
#include "slots_ui.hpp"
#include <vector>
namespace vy::startup {
// Native replacement for settings_panel.js DOM controls. Structure, values and labels
// follow the native supported controls; fixed geometry is a PC adaptation, not CSS parity.
enum class SettingsPage { Home, Audio, Graphics, Effects, Rendering };
struct SettingControl {
  int id;
  Box box;
  bool slider = false;
  int low = 0, high = 100;
};
struct SettingsUI {
  SettingsPage page = SettingsPage::Home;
  int focus = 1, drag = -1;
  std::string status;
  static std::string tr(bool es, const char *a, const char *b) {
    return es ? a : b;
  }
  void open() {
    page = SettingsPage::Home;
    focus = 1;
    drag = -1;
    status.clear();
  }
  std::vector<SettingControl> controls() const {
    std::vector<SettingControl> r{{0, {398, 16, 60, 20}}};
    if (page == SettingsPage::Home) {
      r.push_back({1, {22, 77, 212, 115}});
      r.push_back({2, {246, 77, 212, 115}});
      r.push_back({3, {22, 202, 436, 25}});
    } else if (page == SettingsPage::Audio) {
      r.push_back({1, {22, 49, 172, 20}});
      r.push_back({2, {202, 49, 256, 20}});
      r.push_back({3, {22, 77, 436, 24}, true});
      for (int i = 1; i < 9; i++)
        r.push_back({3 + i, {22 + ((i - 1) % 2) * 224, 106 + ((i - 1) / 2) * 29, 212, 24}, true});
      r.push_back({12, {22, 227, 212, 18}});
    } else if(page==SettingsPage::Rendering){
      for(auto row:std::initializer_list<std::pair<int,int>>{{1,65},{2,98},{5,182},{6,212}})r.push_back({row.first,{22,row.second,436,22}});
    } else if(page==SettingsPage::Effects){
      for(int i=1;i<=9;++i)r.push_back({i,{22,52+(i-1)*19,436,17}});
      r.push_back({10,{22,226,436,18}});
    } else {
      for (int i = 0; i < 6; i++)
        r.push_back({1 + i, {22 + (i % 3) * 148, 76 + (i / 3) * 28, 140, 22}});
      r.push_back({7, {22, 154, 436, 25}, true, 75, 180});
      r.push_back({9, {22, 187, 294, 20}});
      r.push_back({8, {326, 223, 132, 20}});
      r.push_back({10, {22, 223, 294, 20}});
      r.push_back({11, {326, 187, 132, 20}});
      r.push_back({12, {326, 209, 132, 12}});
    }
    return r;
  }
  void move(int d) {
    auto r = controls();
    int i = 0;
    for (size_t j = 0; j < r.size(); j++)
      if (r[j].id == focus)
        i = int(j);
    focus = r[(i + d + int(r.size())) % int(r.size())].id;
  }
  bool back() {
    drag = -1;
    status.clear();
    if (page == SettingsPage::Home)
      return true;
    if(page==SettingsPage::Effects||page==SettingsPage::Rendering){focus=page==SettingsPage::Effects?11:12;page=SettingsPage::Graphics;return false;}
    focus = page == SettingsPage::Audio ? 1 : 2;
    page = SettingsPage::Home;
    return false;
  }
  SettingControl control(int id) const {
    for (auto c : controls())
      if (c.id == id)
        return c;
    return {-1, {0, 0, 0, 0}};
  }
  int value(const Config &cfg, int id) const {
    return page == SettingsPage::Graphics ? cfg.zoom : cfg.levels.at(size_t(id - 3));
  }
  void setValue(Config &cfg, int id, int n) {
    auto c = control(id);
    n = clamp(n, c.low, c.high);
    if (page == SettingsPage::Graphics)
      cfg.zoom = n;
    else
      cfg.levels.at(size_t(id - 3)) = n;
  }
  bool adjust(Config &cfg, int amount) {
    auto c = control(focus);
    if (!c.slider)
      return false;
    setValue(cfg, focus, value(cfg, focus) + amount);
    return true;
  }
  void dragTo(Config &cfg, double x) {
    auto c = control(drag);
    if (c.slider)
      setValue(cfg, drag,
               jr(c.low + clamp((x - c.box.x) / (c.box.w - 1), 0., 1.) * (c.high - c.low)));
  }
  void button(Canvas &c, Box b, const std::string &label, bool on, bool chosen = false) const {
    c.R(b.x, b.y, b.w, b.h, chosen ? "#294742" : "#182a30");
    outline(c, b, on ? "#7ee7ef" : chosen ? "#9bd6be" : "#47605c", on ? 1 : .8);
    uiText(c, StartupConsole::shorten(label,b.w-12), b.x + b.w / 2, b.y + (b.h - 7) / 2, on ? "#ffffff" : "#cfe3ff", 1);
  }
  static std::string effectText214(const expedition::JourneyGraphics&effects,size_t i,int preset,bool es){
    const char*namesEs[]={"Nubes","Horizonte","Estrellas","Limite particulas meteo","Variantes terreno","Halo solar","Viento visual","Resplandor lava","Mezcla horizonte"};
    const char*namesEn[]={"Clouds","Horizon","Stars","Weather particle cap","Terrain variants","Sun halo","Visual wind","Lava glow","Horizon blending"};
    const auto&p=effects.get(preset);const auto&q=p.quality;int values[]={q.clouds,q.ridges,q.stars,q.maxParticles,q.variants,int(q.sunHalo),int(q.wind),int(p.lavaGlow),int(p.horizonBlend)};
    if(i>=expedition::JourneyGraphics::COUNT)throw std::runtime_error("Invalid classic effect");
    return std::string(es?namesEs[i]:namesEn[i])+": "+(effects.value(i)<0?"PRESET":i>=5?(values[i]?tr(es,"SI","ON"):tr(es,"NO","OFF")):std::to_string(values[i]));
  }
  Canvas render(const Config &cfg, bool muted, bool es, bool reducedTitle = false,const expedition::JourneyGraphics*effects=nullptr,const ClassicPresentation*rendering=nullptr) const {
    Canvas c(480, 270);
    c.R(0, 0, 480, 270, "#05070f");
    c.R(8, 8, 464, 254, "#101d24");
    outline(c, {8, 8, 464, 254}, "#47605c");
    c.R(8, 8, 464, 2, "#9bd6be");
    uiText(c,
           page == SettingsPage::Home ? "VT-02 / ALONDRA"
                                      : tr(es, "VT-02 / AJUSTES", "VT-02 / SETTINGS"),
           22, 17, "#9bd6be");
    uiText(c,
           page == SettingsPage::Home    ? tr(es, "Ajustes", "Settings")
           : page == SettingsPage::Audio ? "Audio"
           : page == SettingsPage::Rendering ? tr(es,"Dibujo del mundo","World rendering")
           : page == SettingsPage::Effects ? tr(es,"Efectos del mundo","World effects")
                                         : tr(es, "Gráficos", "Graphics"),
           22, 30, "#ffcf6b");
    auto cs = controls();
    button(c, cs[0].box, tr(es, "Volver", "Back"), focus == 0);
    if (page == SettingsPage::Home) {
      for (int i = 1; i <= 2; i++) {
        auto b = control(i).box;
        c.R(b.x, b.y, b.w, b.h, "#182a30");
        outline(c, b, focus == i ? "#7ee7ef" : "#47605c");
        uiText(c, i == 1 ? "01 / VT-02" : "02 / VT-02", b.x + 14, b.y + 13, "#9bd6be");
        uiText(c, i == 1 ? "Audio" : tr(es, "Gráficos", "Graphics"), b.x + 14, b.y + 49, "#ffffff");
        uiText(c,
               i == 1 ? tr(es, "Volumen, viento y efectos", "Volume, wind and effects")
                      : tr(es, "Calidad y zoom de la vista", "Quality and world zoom"),
               b.x + 14, b.y + 78, "#cfe3ff");
      }
      button(c, control(3).box, tr(es, "Expediciones / Exp.", "Expeditions / Exp."), focus == 3);
    } else if (page == SettingsPage::Audio) {
      button(c, control(1).box,
             muted ? tr(es, "Silencio: sí", "Mute: on") : tr(es, "Silencio: no", "Mute: off"),
             focus == 1, muted);
      button(c, control(2).box, tr(es, "Probar viento", "Test wind"), focus == 2);
      const char *namesEs[] = {
          "Volumen general", "Viento",        "Lluvia y tormentas",     "Nave",
          "Mochila cohete",  "Pasos y fauna", "Herramientas y combate", "Interfaz y avisos",
          "Música"};
      const char *namesEn[] = {
          "Master volume",        "Wind",           "Rain & storms",      "Ship", "Jetpack",
          "Footsteps & wildlife", "Tools & combat", "Interface & alerts", "Music"};
      for (int i = 0; i < 9; i++)
        slider(c, control(i + 3), es ? namesEs[i] : namesEn[i], cfg.levels[i]);
      button(c, control(12).box, tr(es, "Restablecer niveles", "Reset levels"), focus == 12);
      uiText(c, tr(es, "Niveles por canal", "Per-channel levels"), 250, 232, "#7f8db0");
    } else if(page==SettingsPage::Rendering){
      ClassicPresentation defaults;const auto&r=rendering?*rendering:defaults;
      button(c,control(1).box,tr(es,"Escala mundo: ","World scale: ")+std::to_string(r.settings.percent)+" %",focus==1);
      button(c,control(2).box,tr(es,"Adaptativa: ","Adaptive: ")+(r.settings.adaptive?tr(es,"SI","ON"):tr(es,"NO","OFF")),focus==2,r.settings.adaptive);
      uiText(c,r.info.width>0?tr(es,"Raster efectivo: ","Effective raster: ")+std::to_string(r.info.width)+" x "+std::to_string(r.info.height):tr(es,"Raster: disponible al entrar al mundo","Raster: available when entering world"),22,135,"#cfe3ff");
      uiText(c,std::string(ClassicPresentation::status(r.info.mode,es))+tr(es," / HUD nativo"," / Native HUD"),22,155,"#9bd6be");
      button(c,control(5).box,tr(es,"Restablecer 100 %, adaptativa NO","Reset 100 %, adaptive OFF"),focus==5);
      button(c,control(6).box,tr(es,"Reintentar recursos graficos","Retry graphics resources"),focus==6);
    } else if(page==SettingsPage::Effects){
      expedition::JourneyGraphics defaults;const auto&profile=effects?*effects:defaults;
      for(size_t i=0;i<expedition::JourneyGraphics::COUNT;++i)button(c,control(int(i)+1).box,effectText214(profile,i,cfg.quality,es),focus==int(i)+1,profile.value(i)>=0);
      button(c,control(10).box,tr(es,"Restablecer efectos al preset","Reset effects to preset"),focus==10);
    } else {
      uiText(c, tr(es, "Calidad gráfica", "Graphics quality"), 22, 57, "#9bd6be");
      const char *en[] = {"ULTRA LOW", "LOW", "MEDIUM", "HIGH", "ULTRA", "ORIGINAL"};
      const char *esNames[] = {"ULTRA BAJO", "BAJO", "MEDIO", "ALTO", "ULTRA", "ORIGINAL"};
      for (int i = 0; i < 6; i++)
        button(c, control(i + 1).box, es ? esNames[i] : en[i], focus == i + 1, cfg.quality == i);
      auto q = qualities[cfg.quality];
      uiText(c,
             tr(es, "Nubes: ", "Clouds: ") + std::to_string(q.clouds) +
                 tr(es, " / Partículas: ", " / Particles: ") + std::to_string(q.maxParticles),
             22, 137, "#cfe3ff");
      slider(c, control(7), tr(es, "Zoom de la vista", "World zoom"), cfg.zoom);
      auto res = internalResolutions[clamp(cfg.resolution, 0, int(internalResolutions.size()) - 1)];
      button(c, control(9).box,
             tr(es, "Interna: ", "Internal: ") + std::to_string(res.w) + " x " +
                 std::to_string(res.h),
             focus == 9);
      uiText(c, tr(es, "F11: completa; límite de la ventana", "F11: fullscreen; capped by window"),
             22, 212, "#7f8db0");
      button(c, control(10).box,
             reducedTitle ? tr(es, "Portada: reducida", "Title motion: reduced")
                          : tr(es, "Portada: animada", "Title motion: animated"),
             focus == 10, reducedTitle);
      button(c, control(8).box, frameLimitLabel(cfg.fps,es), focus == 8);
      button(c,control(11).box,tr(es,"Efectos","Effects"),focus==11);
      button(c,control(12).box,tr(es,"Render mundo","World render"),focus==12);
    }
    std::string foot = status.empty() ? (page==SettingsPage::Effects?tr(es,"Solo dibujo del mundo; no cambia la partida.","World drawing only; saved game is unchanged."):tr(es, "Los cambios se aplican al instante.",
                                           "Changes take effect immediately."))
                                      : status;
    // Word wrapping counts glyphs, never UTF-8 bytes; status stays inside shell.
    auto lines=StartupConsole::words(foot,436,2);
    for(size_t i=0;i<lines.size();++i)uiText(c,lines[i],22,lines.size()>1?246+int(i)*9:250,status.empty()?"#9bd6be":"#ffcf6b");
    uiText(c,VY_PORT_VERSION,458,39,"#bfd0c4",2);
    return c;
  }
  void slider(Canvas &c, SettingControl k, const std::string &label, int v) const {
    auto b = k.box;
    bool on = focus == k.id;
    if (on)
      outline(c, {b.x - 2, b.y - 2, b.w + 4, b.h + 3}, "#7ee7ef", .75);
    uiText(c, label, b.x, b.y, on ? "#ffffff" : "#cfe3ff");
    uiText(c, std::to_string(v) + " %", b.x + b.w, b.y, "#9bd6be", 2);
    c.R(b.x, b.y + 15, b.w, 3, "#29363b");
    int x = jr(b.x + (b.w - 1) * double(v - k.low) / (k.high - k.low));
    c.R(b.x, b.y + 15, x - b.x, 3, "#9bd6be");
    c.R(x - 2, b.y + 12, 5, 9, on ? "#7ee7ef" : "#cfe3ff");
  }
};
} // namespace vy::startup

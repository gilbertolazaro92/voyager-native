#pragma once
#include "build_identity.hpp"
#include "startup_console.hpp"
#include "secondary_ui.hpp"
#include "settings_ui.hpp"
#include "presentation_preferences.hpp"
#include "sdl_pad.hpp"
#include "startup_audio.hpp"
#include "startup_film.hpp"
#include "startup_state.hpp"
#include "transfer_ui.hpp"
#include "world_generation.hpp"
#include "title_game.hpp"
#include "portal_transition.hpp"
#include "dev_banco.hpp"
namespace vy::startup {
struct Frontend {
  PresentationPreferences presentation;
  bool openingPad = false; // Last deliberate input; transient legend only.
  Canvas cachedFilmMenu{480, 270};
  std::string cachedFilmMenuKey;
  int changelogScroll = 0; // ronda-244: visor NOVEDADES 1.8.x (Créditos → NOVEDADES)
  Navigation nav;
  SaveRepository saves;
  bool sessionActive = false, saving = false, deleting = false;
  bool expeditionRequested=false,journeyReturnFence=false;
  //254 Dev banco: flags persistentes (voyager.banco.v1 junto a settings.txt).
  //El contador de pulsaciones sobre la Alondra es transitorio (5 en ≤3 s).
  vy::dev::Bench banco_; // banderas cargadas/guardadas junto a settings.txt
  int bancoTapCount_ = 0;
  double bancoTapStart_ = -1; // SDL_GetPerformanceCounter() en segundos
  expedition::TitleGame fullGame;
  bool fullNew=false;
  bool fullDelete=false, fullOverwrite=false; //275 explicit erase / replace, confirmed in FullConfirm
  int fullSlot=-1;
  std::string fullToken,fullLaunch; // request path only; no live world across SDL teardown
  // ---- 243 · ExpeditionPortal (1.8.1 src/game/portal.js) — título↔expedición ----
  portal::Portal portal;
  Canvas portalOutside{480, 270};          // snapshot del lienzo fuera (CPU raster)
  std::vector<unsigned char> portalOverlay; // RGBA 480x270 re-cortado cada frame
  GLuint portalTex = 0, portalRimTex = 0;  // 512^2 POT (GL texture completeness)
  double portalLastTs = -1;
  template<class App>void openFull(App&a,bool create){
    try{fullGame.open(a.config);fullNew=create;fullDelete=fullOverwrite=false;fullToken.clear();fullSlot=-1;
      int initial=create?fullGame.firstEmpty():fullGame.latest();
      change(Page::FullSlots,initial<0?(create?3:4):initial);journeyReturnFence=true;a.inputBarrier();
    }catch(const std::exception&e){pending=e.what();nav.returnPage=Page::Play;change(Page::Pending);}
  }
  template<class App>void requestFull(App&a,int slot,const std::string&token){
    // Prepare every potentially allocating request field BEFORE publication.
    auto directory=fullGame.directory(slot);
    if(!autosave(a))throw std::runtime_error("No se guardo la superficie anterior; no se abre otra partida");
    if(fullNew){auto result=fullGame.create(slot,expedition::JourneySlots::Fault::None,fullOverwrite);if(!result.durable){
      pending=result.message;nav.returnPage=Page::Play;change(Page::Pending);return;
    }}else fullGame.validateResume(slot,token);
    fullLaunch.swap(directory);sessionActive=false;audio.setWorld(false);a.running=false;
  }
  Page slotsReturn = Page::Play;
  int selectedSlot = 0, loadedImported = -1;
  bool importedBank = false;
  std::string confirmationBytes;
  int slotIndex(int row) const {
    return row == 3 ? 3 : importedBank ? 4 + row : row;
  }
  Pack pack;
  IntroAudio audio;
  SettingsUI settingsUI;
  ClassicPresentation render215;
  void storeRender215(){
    render215.changed();settingsUI.status.clear();if(diagnostic)return;
    try{render215.settings.save(openingPath.parent_path()/"render-presentation.txt");}
    catch(const std::exception&e){settingsUI.status=nav.es()?"Aplicado; no se guardo render.":"Applied; rendering was not saved.";std::cout<<"RENDER_PREFS_ERROR "<<e.what()<<'\n';}
  }
  void adjustRender215(int id,int direction){
    if(id==1)render215.settings.adjust(direction);else if(id==2)render215.settings.adaptive=!render215.settings.adaptive;
    else if(id==5)render215.settings={};else if(id==6){render215.retry=true;return;}else return;
    storeRender215();
  }
  expedition::JourneyGraphics graphics214;
  void storeEffects214(){
    settingsUI.status.clear();if(diagnostic)return;
    try{graphics214.save(openingPath.parent_path()/"graphics-effects.txt");}
    catch(const std::exception&e){settingsUI.status=nav.es()?"Aplicado; no se guardaron los efectos.":"Applied; effects could not be saved.";std::cout<<"GRAPHICS_PREFS_ERROR "<<e.what()<<'\n';}
  }
  void resetEffects214(){if(graphics214.custom()){graphics214.reset();storeEffects214();}}
  void adjustEffects214(int id,int direction,int preset){if(id>=1&&id<=9){if(direction!=1&&direction!=-1)throw std::runtime_error("Invalid classic effect direction");if(id==7)graphics214.set(6,!graphics214.get(preset).quality.wind);else graphics214.adjust(size_t(id-1),direction,preset);storeEffects214();}}
  TransferUI transfer;
  GLuint texture = 0;
  int holding = 0;
  std::string pending;
  uint32_t seedDraft = 12345;
  int typeDraft = 0, extraDraft=0;
  bool catalogDraft=false, ioliteDraft=false, watchDraft=false, probeDraft=false;
  bool probeAvailable()const{return catalogDraft&&!bodyDraft.empty()&&ioliteDraft&&probes::available(catalog::selectedOrigin(seedDraft,bodyDraft));}
  void toggleEncounter(){if(probeAvailable())probeDraft=!probeDraft;else if(watchAvailable())watchDraft=!watchDraft;}
  bool watchAvailable()const{return catalogDraft&&!bodyDraft.empty()&&ioliteDraft&&meadow::available(catalog::selectedOrigin(seedDraft,bodyDraft));}
  std::string bodyDraft;
  void cycleCatalogBody(int delta){
    auto ids=catalog::originChoices(seedDraft);auto it=std::find(ids.begin(),ids.end(),bodyDraft);
    int i=it==ids.end()?0:int(it-ids.begin());bodyDraft=ids[size_t(wrapi(i+delta,int(ids.size())))];
  }
  static constexpr int extras[4]={0,96,192,320};
  void setExtraDraft(int n){extraDraft=0;for(int i=0;i<4;++i)if(extras[i]==n)extraDraft=i;}
  bool seedTyping = false;
  std::string seedError, seedNotice;
  double seedNoticeLife = 0;
  bool saved = false, diagnostic = false;
  std::filesystem::path openingPath;
  pc::Devices pads;
  void store() {
    if (!diagnostic)
      try {
        nav.opening.save(openingPath);
      } catch (const std::exception &e) {
        std::cerr << "Preferences not saved: " << e.what() << '\n';
      }
  }
  bool exists(int slot) const {
    return saves.slots.at(size_t(slot)).present;
  }
  void refreshSaves() {
    saves.refresh();
    saved = saves.newest() >= 0;
  }
  int count() const {
    if(nav.page==Page::FullSlots)return (fullNew?3:4)+1;
    if(nav.page==Page::FullConfirm)return 2;
    if(nav.page==Page::Title)return 6;
    if(nav.page==Page::Banco)return 16;
    if (nav.page == Page::ExportSelect)
      return 7;
    if (nav.page == Page::TransferPath)
      return 3;
    if (nav.page == Page::TransferConfirm)
      return 2;
    return nav.page == Page::Slots ? (saving ? 3 : 4) : nav.page == Page::Confirm ? 2 : nav.count();
  }
  void move(int delta) {
    nav.index = (nav.index + delta + count()) % count();
    nav.hold = 0;
    //252 1.8.2 scene_game.js (520 Hz/0.04 s square nav tick of the slot-overwrite
    //y/n dialog): bound(.1/.28) == .36. Menu layer is audible with the world closed,
    //so bypass the open gate for exactly this cue (erase dialog stays silent, as JS).
    if (nav.page == Page::Confirm && !deleting)
      playMenu("uiTick", .36);
  }
  //252 Frontend deliverable: the 1.8.2 ui* ack cues live on the menu layer and
  //decode from licensed assets. The classic save/overwrite dialog mirrors their
  //1.8.2 call-sites exactly (overwrite open → uiCancel; qwerty-save success →
  //uiConfirm; delete confirm → uiCancel; y/n navigation → uiTick). World
  //temporarily opened at call-site scope, like the jourey_audio one-shots.
  void playMenu(const char *id, double amp) {
    if (!audio.device)
      return;
    bool open = audio.world.open;
    audio.world.open = true;
    audio.play(id, amp);
    audio.world.open = open;
  }
  void openSlots(bool writing, Page back) {
    saving = writing;
    slotsReturn = back;
    refreshSaves();
    importedBank = loadedImported >= 4 && saves.slots[loadedImported].valid;
    change(Page::Slots, importedBank ? loadedImported - 4 : 0);
  }
  void leaveSlots() {
    change(slotsReturn, slotsReturn == Page::Play ? 2 : 0);
  }
  void askConfirmation(bool erase) {
    selectedSlot = nav.index;
    deleting = erase;
    try {
      confirmationBytes = saves.rawRecord(slotIndex(selectedSlot));
      change(Page::Confirm);
      //252 1.8.2 scene_game slot-overwrite guard opens with uiCancel 300/0.07 s
      //(save-to-occupied dialog). The delete/erase dialog opens silently, as upstream.
      if (!erase)
        playMenu("uiCancel", .71);
    } catch (const std::exception &e) {
      pending = e.what();
      nav.returnPage = Page::Slots;
      change(Page::Pending);
    }
  }
  void askDelete() {
    if (saves.slots[slotIndex(nav.index)].present)
      askConfirmation(true);
  }
  template <class App> void writeManual(App &a, int index, bool confirmed) {
    selectedSlot = index >= 4 ? index - 4 : index;
    try {
      saves.save(index, a.world, a.player, a.bag, a.snapshot(), confirmed, false,
                 confirmed ? confirmationBytes : std::string{});
      refreshSaves();
      change(Page::Game);
      a.message(nav.es() ? "PARTIDA GUARDADA / ESPACIO " + std::to_string(index + 1)
                         : "SAVED / SLOT " + std::to_string(index + 1));
      std::cout << "MANUAL_SLOT=" << index + 1 << '\n';
      //252 1.8.2 saveToSlot success tail: uiConfirm 740/0.09 s (bound(.25/.28) == .89).
      playMenu("uiConfirm", .89);
    } catch (const std::exception &e) {
      pending = e.what();
      nav.returnPage = Page::Slots;
      change(Page::Pending, index);
    }
  }
  template <class App> void syncSettings(App &a, bool persist = true) {
    a.applyResolution();
    audio.worldLevels(a.config.levels, nav.opening.muted);
    audio.setLevels(a.config.levels[0], a.config.levels[8], a.config.levels[1], nav.opening.muted);
    if (persist)
      try {
        saveConfig(a.config);
      } catch (const std::exception &e) {
        settingsUI.status =
            nav.es() ? "No se pudo guardar preferencias." : "Could not save preferences.";
        std::cerr << e.what() << '\n';
      }
  }
  template <class App> void openSettings(App &a) {
    if (a.settings)
      return;
    a.settings = true;
    a.help = false;
    a.blockGameInput = true;
    a.drillRun.reset();
    holding = 0;
    settingsUI.open();
    audio.stopPreview();
    std::cout << "SETTINGS=home\n";
  }
  template <class App> void closeSettings(App &a) {
    a.settings = false;
    a.blockGameInput = true;
    settingsUI.drag = -1;
    audio.stopPreview();
    std::cout << "SETTINGS=closed\n";
  }
  template <class App> void settingsAction(App &a, int id) {
    bool es = nav.es();
    if (id == 0) {
      audio.stopPreview();
      if (settingsUI.back())
        closeSettings(a);
      return;
    }
    if (settingsUI.page == SettingsPage::Home) {
      audio.stopPreview();
      if (id == 3) {
        //275 Expeditions moved here from the title root; finish the normal
        //session before another SDL/App owner can be created, as before.
        if(autosave(a)){sessionActive=false;expeditionRequested=true;audio.setWorld(false);a.running=false;}
        else settingsUI.status=es?"No se guardo: expediciones NO abiertas.":"Save failed: expeditions NOT opened.";
        return;
      }
      settingsUI.page = id == 1 ? SettingsPage::Audio : SettingsPage::Graphics;
      settingsUI.focus = id == 1 ? 1 : a.config.quality + 1;
      settingsUI.status.clear();
      std::cout << "SETTINGS=" << (id == 1 ? "audio" : "graphics") << '\n';
      return;
    }
    if (settingsUI.page == SettingsPage::Audio) {
      if (id == 1) {
        nav.opening.muted = !nav.opening.muted;
        store();
        syncSettings(a, false);
        if (nav.opening.muted)
          audio.stopPreview();
      } else if (id == 2) {
        bool ok = audio.previewWind();
        std::cout << "WIND_PREVIEW=" << int(ok) << '\n';
        settingsUI.status =
            ok ? (es ? "Una ráfaga, al nivel elegido." : "One gust at the selected level.")
            : (nav.opening.muted || !a.config.levels[0] || !a.config.levels[1])
                ? (es ? "Viento en silencio. Revisa General, Viento y Silenciar."
                      : "Wind is silent. Check Master, Wind and Mute.")
                : (es ? "No se pudo reproducir la muestra." : "The sample could not be played.");
      } else if (id == 12) {
        a.config.levels = mixDefaults;
        settingsUI.status =
            es ? "Niveles de fábrica: viento al 25 %." : "Default levels: wind at 25%.";
        syncSettings(a);
      }
    } else if(settingsUI.page==SettingsPage::Rendering){adjustRender215(id,1);return;
    } else if(settingsUI.page==SettingsPage::Effects){
      if(id==10){graphics214.reset();storeEffects214();}else adjustEffects214(id,1,a.config.quality);
      return;
    } else {
      if(id==12){settingsUI.page=SettingsPage::Rendering;settingsUI.focus=1;settingsUI.drag=-1;settingsUI.status.clear();return;}
      if(id==11){settingsUI.page=SettingsPage::Effects;settingsUI.focus=1;settingsUI.drag=-1;settingsUI.status.clear();return;}
      if (id == 10) {
        presentation.reducedTitle = !presentation.reducedTitle;
        settingsUI.status = presentation.reducedTitle
            ? (es ? "Solo portada: sin despliegue, franjas ni vaivén."
                  : "Title only: no deployment, tearing or bobbing.")
            : (es ? "Animación de portada restaurada. No cambia la introducción."
                  : "Title animation restored. Intro is unchanged.");
        if (!diagnostic)
          try {
            presentation.save(openingPath.parent_path() / "presentation.txt");
          } catch (const std::exception &) {
            settingsUI.status = es ? "Aplicado; no se pudo guardar la preferencia de portada."
                                   : "Applied; could not save the title preference.";
          }
        return;
      }
      if (id >= 1 && id <= 6){
        a.config.quality = id - 1;resetEffects214();}
      if (id == 9) {
        a.config.resolution = (a.config.resolution + 1) % int(internalResolutions.size());
        settingsUI.status = es ? "Resolución interna; no cambia la ventana."
                               : "Internal resolution; window size is unchanged.";
      }
      if (id == 8)
        a.config.fps = nextFrameLimit(a.config.fps);
      syncSettings(a);
    }
  }
  template <class App> bool settingsEvent(App &a, const SDL_Event &e) {
    if (!nav.visible)
      return true;
    bool key = e.type == SDL_KEYDOWN, pad = e.type == SDL_CONTROLLERBUTTONDOWN;
    int k = key ? e.key.keysym.sym : 0, b = pad ? e.cbutton.button : -1;
    if ((key && !e.key.repeat && (k == SDLK_ESCAPE || k == SDLK_BACKSPACE)) ||
        b == SDL_CONTROLLER_BUTTON_B || b == SDL_CONTROLLER_BUTTON_START) {
      settingsAction(a, 0);
      return true;
    }
    if (key && !e.key.repeat && k == SDLK_F2) {
      closeSettings(a);
      return true;
    }
    if (key && k >= SDLK_1 && k <= SDLK_6) {
      a.config.quality = k - SDLK_1;resetEffects214();
      syncSettings(a);
      return true;
    }
    if (key && !e.key.repeat && k == SDLK_F6) {
      a.config.fps = nextFrameLimit(a.config.fps);
      syncSettings(a);
      return true;
    }
    if (k == SDLK_TAB) {
      settingsUI.move((e.key.keysym.mod & KMOD_SHIFT) ? -1 : 1);
      return true;
    }
    if (k == SDLK_UP || b == SDL_CONTROLLER_BUTTON_DPAD_UP)
      settingsUI.move(-1);
    if (k == SDLK_DOWN || b == SDL_CONTROLLER_BUTTON_DPAD_DOWN)
      settingsUI.move(1);
    int direction = (k == SDLK_RIGHT || b == SDL_CONTROLLER_BUTTON_DPAD_RIGHT) ? 1
                    : (k == SDLK_LEFT || b == SDL_CONTROLLER_BUTTON_DPAD_LEFT) ? -1
                                                                               : 0;
    if (direction) {
      if(settingsUI.page==SettingsPage::Rendering&&(settingsUI.focus==1||settingsUI.focus==2)){adjustRender215(settingsUI.focus,direction);
      } else if(settingsUI.page==SettingsPage::Effects&&settingsUI.focus>=1&&settingsUI.focus<=9){adjustEffects214(settingsUI.focus,direction,a.config.quality);
      } else if (settingsUI.page == SettingsPage::Graphics && settingsUI.focus == 9) {
        a.config.resolution = (a.config.resolution + direction + int(internalResolutions.size())) %
                              int(internalResolutions.size());
        syncSettings(a);
      } else if (settingsUI.adjust(a.config, direction * (pad ? 5 : 1)))
        syncSettings(a);
      else
        settingsUI.move(direction);
    }
    if ((k == SDLK_HOME || k == SDLK_END) && settingsUI.control(settingsUI.focus).slider) {
      auto c = settingsUI.control(settingsUI.focus);
      settingsUI.setValue(a.config, settingsUI.focus, k == SDLK_HOME ? c.low : c.high);
      syncSettings(a);
    }
    if ((key && !e.key.repeat && (k == SDLK_RETURN || k == SDLK_SPACE)) ||
        b == SDL_CONTROLLER_BUTTON_A)
      if (!settingsUI.control(settingsUI.focus).slider)
        settingsAction(a, settingsUI.focus);
    if (e.type == SDL_MOUSEBUTTONUP && e.button.button == SDL_BUTTON_LEFT)
      settingsUI.drag = -1;
    if (e.type == SDL_MOUSEMOTION || e.type == SDL_MOUSEBUTTONDOWN) {
      double x, y;
      bool held;
      a.aim(x, y, held);
      if (e.type == SDL_MOUSEMOTION && settingsUI.drag >= 0) {
        if (held) {
          settingsUI.dragTo(a.config, x);
          syncSettings(a);
        } else
          settingsUI.drag = -1;
        return true;
      }
      if (e.type == SDL_MOUSEBUTTONDOWN && e.button.button == SDL_BUTTON_LEFT) {
        for (auto c : settingsUI.controls())
          if (c.box.contains(x, y)) {
            settingsUI.focus = c.id;
            if (c.slider) {
              settingsUI.drag = c.id;
              settingsUI.dragTo(a.config, x);
              syncSettings(a);
            } else
              settingsAction(a, c.id);
            break;
          }
      }
    }
    return true;
  }
  void openTransfer(bool importing, const std::string &path = {}) {
    transfer.importing = importing;
    transfer.error.clear();
    transfer.entries.clear();
    refreshSaves();
    if (importing) {
      transfer.setPath(path.empty() ? (saves.root / "exchange/import.vnbank").string() : path);
      change(Page::TransferPath);
    } else {
      transfer.chosen = {};
      for (int i = 0; i < 7; i++)
        if (i != 3 && saves.slots[i].valid) {
          transfer.chosen[i] = true;
          break;
        }
      transfer.setPath((saves.root / "exchange" /
                        ("voyager-native-" + std::to_string(utcMilliseconds()) + ".vnbank"))
                           .string());
      change(Page::ExportSelect);
    }
  }
  std::filesystem::path transferPath() const {
    std::string text = transfer.path;
    if (text.rfind("~/", 0) == 0) {
      const char *home = std::getenv("HOME");
      if (!home)
        throw std::runtime_error("HOME unavailable");
      text = (std::filesystem::path(home) / text.substr(2)).string();
    }
    if (text.empty() || text.size() > 4096)
      throw std::runtime_error("Invalid file path");
    std::filesystem::path path(text);
    if (path.is_relative())
      path = saves.root / "exchange" / path;
    return path.lexically_normal();
  }
  template <class App> void reviewTransfer(App &) {
    try {
      auto path = transferPath();
      transfer.setPath(path.string());
      refreshSaves();
      if (transfer.importing) {
        transfer.entries = inspectExchange(path, nav.es());
        if (!saves.bankError.empty() || transfer.entries.size() > size_t(saves.freeImports()))
          throw std::runtime_error("Not enough empty IMPORTED slots, or damaged bank / Sin "
                                   "espacios IMPORTADOS libres o banco danado");
        for (const auto &e : transfer.entries)
          validatePlayable(parsePrototype(e.raw));
        transfer.expectedBank = saves.bankRaw;
      } else {
        std::vector<int> ids;
        for (int i = 0; i < 7; i++)
          if (transfer.chosen[i])
            ids.push_back(i);
        transfer.entries = saves.exportEntries(ids);
        std::error_code ec;
        auto st = std::filesystem::symlink_status(path, ec);
        if (!ec && st.type() != std::filesystem::file_type::not_found)
          throw std::runtime_error("Choose a NEW filename / Elige un nombre NUEVO");
      }
      change(Page::TransferConfirm);
    } catch (const std::exception &e) {
      transfer.error = e.what();
      std::cout << "TRANSFER_NOTICE=" << transfer.error << '\n';
    }
  }
  template <class App> void finishTransfer(App &) {
    try {
      if (transfer.importing) {
        World unused;
        auto ids = saves.importEntries(transfer.entries, unused, transfer.expectedBank);
        std::cout << "IMPORTED_NATIVE=" << ids.size() << '\n';
      } else {
        auto path = transferPath();
        if (path.parent_path() == saves.root / "exchange")
          std::filesystem::create_directories(path.parent_path());
        exportNewFile(path, encodeBank(transfer.entries, true));
        std::cout << "EXPORTED_NATIVE=" << transfer.entries.size() << '\n';
      }
      refreshSaves();
      pending = nav.es() ? "Copia nativa completada. Archivos de origen conservados."
                         : "Native copy complete. Source files preserved.";
      nav.returnPage = Page::Play;
      change(Page::Pending);
    } catch (const std::exception &e) {
      transfer.error = e.what();
      std::cout << "TRANSFER_NOTICE=" << transfer.error << '\n';
      change(Page::TransferPath);
    }
  }
  template <class App> void transferActivate(App &a) {
    if (nav.page == Page::ExportSelect) {
      if (nav.index == 6) {
        int n = 0;
        for (bool b : transfer.chosen)
          n += b;
        if (n < 1 || n > 3) {
          transfer.error = nav.es() ? "Elige de 1 a 3 partidas." : "Choose 1 to 3 saves.";
          return;
        }
        change(Page::TransferPath);
      } else {
        int id = nav.index < 3 ? nav.index : nav.index + 1;
        if (saves.slots[id].valid) {
          int n = 0;
          for (bool b : transfer.chosen)
            n += b;
          if (!transfer.chosen[id] && n == 3) {
            transfer.error = nav.es() ? "Maximo tres por archivo." : "Maximum three per file.";
            return;
          }
          transfer.chosen[id] = !transfer.chosen[id];
          transfer.error.clear();
        }
      }
    } else if (nav.page == Page::TransferPath) {
      if (nav.index == 1) {
        if (transfer.importing)
          change(Page::Play, 4);
        else
          change(Page::ExportSelect, 6);
      } else
        reviewTransfer(a);
    } else if (nav.page == Page::TransferConfirm) {
      if (nav.index == 0)
        change(Page::TransferPath);
      else
        finishTransfer(a);
    }
  }
  template <class App> bool transferEvent(App &a, const SDL_Event &e) {
    if (!nav.visible)
      return true;
    bool key = e.type == SDL_KEYDOWN, pad = e.type == SDL_CONTROLLERBUTTONDOWN;
    int k = key ? e.key.keysym.sym : 0, b = pad ? e.cbutton.button : -1;
    if ((key && !e.key.repeat && k == SDLK_ESCAPE) || b == SDL_CONTROLLER_BUTTON_B) {
      if (nav.page == Page::TransferConfirm)
        change(Page::TransferPath);
      else if (nav.page == Page::TransferPath && !transfer.importing)
        change(Page::ExportSelect, 6);
      else
        change(Page::Play, transfer.importing ? 4 : 3);
      return true;
    }
    bool editing = nav.page == Page::TransferPath && nav.index == 0;
    if (editing && e.type == SDL_TEXTINPUT) {
      if (!transfer.insert(e.text.text))
        transfer.error = "Invalid or overlong path / Ruta invalida o demasiado larga";
      return true;
    }
    if (editing && key) {
      if ((e.key.keysym.mod & KMOD_CTRL) && k == SDLK_a) {
        transfer.selectedAll = true;
        return true;
      }
      if ((e.key.keysym.mod & KMOD_CTRL) && k == SDLK_v) {
        char *text = SDL_GetClipboardText();
        if (text) {
          if (!transfer.insert(text))
            transfer.error = "Invalid path / Ruta invalida";
          SDL_free(text);
        }
        return true;
      }
      if (k == SDLK_BACKSPACE || k == SDLK_DELETE) {
        transfer.erase(k == SDLK_BACKSPACE);
        return true;
      }
      if (k == SDLK_LEFT) {
        transfer.left();
        return true;
      }
      if (k == SDLK_RIGHT) {
        transfer.right();
        return true;
      }
      if (k == SDLK_HOME || k == SDLK_END) {
        transfer.caret = k == SDLK_HOME ? 0 : transfer.path.size();
        transfer.selectedAll = false;
        return true;
      }
    }
    if (key && k == SDLK_TAB) {
      move((e.key.keysym.mod & KMOD_SHIFT) ? -1 : 1);
      return true;
    }
    if ((key && (k == SDLK_UP || k == SDLK_LEFT)) || b == SDL_CONTROLLER_BUTTON_DPAD_UP ||
        b == SDL_CONTROLLER_BUTTON_DPAD_LEFT)
      move(-1);
    if ((key && (k == SDLK_DOWN || k == SDLK_RIGHT)) || b == SDL_CONTROLLER_BUTTON_DPAD_DOWN ||
        b == SDL_CONTROLLER_BUTTON_DPAD_RIGHT)
      move(1);
    if ((key && !e.key.repeat && (k == SDLK_RETURN || (!editing && k == SDLK_SPACE))) ||
        b == SDL_CONTROLLER_BUTTON_A)
      transferActivate(a);
    if (e.type == SDL_MOUSEBUTTONDOWN && e.button.button == SDL_BUTTON_LEFT) {
      double x, y;
      bool down;
      a.aim(x, y, down);
      if (nav.page == Page::ExportSelect) {
        for (int i = 0; i < 6; i++)
          if (TransferUI::selectRow(i).contains(x, y)) {
            nav.index = i;
            transferActivate(a);
            return true;
          }
        if (TransferUI::nextBox.contains(x, y)) {
          nav.index = 6;
          transferActivate(a);
        }
      } else if (nav.page == Page::TransferPath) {
        if (TransferUI::pathBox.contains(x, y)) {
          nav.index = 0;
          transfer.caret = transfer.path.size();
        } else if (TransferUI::cancelBox.contains(x, y)) {
          nav.index = 1;
          transferActivate(a);
        } else if (TransferUI::nextBox.contains(x, y)) {
          nav.index = 2;
          transferActivate(a);
        }
      } else {
        if (TransferUI::cancelBox.contains(x, y)) {
          nav.index = 0;
          transferActivate(a);
        } else if (TransferUI::nextBox.contains(x, y)) {
          nav.index = 1;
          transferActivate(a);
        }
      }
    }
    return true;
  }
  void init(const std::filesystem::path &assets, bool direct) {
    pack.load(assets / "startup.vyp");
    openingPath = userDir(true) / "opening.txt";
    nav.opening.load(openingPath);
    presentation.load(openingPath.parent_path() / "presentation.txt");
    render215.settings=expedition::JourneyRenderSettings::load(openingPath.parent_path()/"render-presentation.txt");render215.changed();
    graphics214=expedition::JourneyGraphics::load(openingPath.parent_path()/"graphics-effects.txt");
    saves.init(userDir(false));
    saved = saves.newest() >= 0;
    nav.boot(saved);
    if (direct) {
      nav.page = Page::Game;
      diagnostic = true;
    }
    audio.init();
    pads.init();
    glGenTextures(1, &texture);
    glBindTexture(GL_TEXTURE_2D, texture);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, 512, 512, 0, GL_RGBA, GL_UNSIGNED_BYTE, nullptr);
    std::cout << "FRONTEND=" << pageName(nav.page) << '\n';
  }
  void change(Page p, int index = 0) {
    nav.page = p;
    if (p == Page::TransferPath)
      SDL_StartTextInput();
    else
      SDL_StopTextInput();
    nav.index = index;
    if (p == Page::Changelog)
      changelogScroll = 0;
    holding = 0;
    nav.hold = 0;
    bancoTapReset();
    std::cout << "FRONTEND=" << pageName(p) << '\n';
  }
  //254 Dev banco: entrar/salir del panel y taps sobre la Alondra del título.
  //5 toques de ratón en <=3 s (es un gesto de puntero; teclado y pads no cuentan).
  void board(Page p,int index){nav.returnPage=p;nav.page=Page::Banco;nav.index=index;bancoTapReset();SDL_StopTextInput();banco_=vy::dev::load(userDir(true));std::cout<<"FRONTEND=banco\n";}
  void bancoTapReset(){bancoTapCount_=0;bancoTapStart_=-1;}
  void bancoTap(double now){
    if(bancoTapStart_<0||now-bancoTapStart_>3.0){bancoTapStart_=now;bancoTapCount_=1;return;}
    ++bancoTapCount_;
    if(bancoTapCount_>=5){board(nav.page,nav.index);playMenu("uiConfirm",.89);}
  }
  template <class App> bool autosave(App &a) {
    if (!sessionActive || diagnostic)
      return true;
    try {
      saves.save(3, a.world, a.player, a.bag, a.snapshot(), false, true);
      refreshSaves();
      std::cout << "AUTOSAVE_NATIVE=1\n";
      return true;
    } catch (const std::exception &e) {
      a.message(e.what());
      return false;
    }
  }
  template <class App> void enterGame(App &a, bool load, int slot = -1) {
    const bool fromSlots = nav.page == Page::Slots;
    try {
      if (load) {
        refreshSaves();
        int source = slot < 0 ? saves.newest() : slot;
        if (source < 0 || !saves.slots[source].valid)
          throw std::runtime_error("Empty or invalid slot");
        auto record = parsePrototype(saves.rawRecord(source));
        a.restoreRecord(record);
        loadedImported = source >= 4 ? source : -1;
        std::cout << "LOADED_NATIVE=" << source << '\n';
      } else {
        a.newGame();
        loadedImported = -1;
      }
      a.particles.clear();
      a.drillRun.reset();
      a.paused = a.help = a.settings = false;
      a.appliedZoom = a.config.zoom;
      a.syncView();
      a.blockGameInput = true;
      sessionActive = true;
      if (!diagnostic) {
        Canvas outside = render(); // el lienzo que el jugador veia (menu)
        change(Page::Game);
        portalBegin(true, std::move(outside)); // iris de entrada (1.8.1 enterExpedition)
      } else
        change(Page::Game);
      a.message(std::string("PORT ")+build::version+" / "+(nav.es()?"ESCENA JUGABLE PARCIAL":"PARTIAL PLAYABLE SCENE"));
    } catch (const std::exception &e) {
      pending = e.what();
      nav.returnPage = fromSlots ? Page::Slots : Page::Play;
      change(Page::Pending);
    }
  }
  template <class App> void activate(App &a) {
    auto page = nav.page;
    int i = nav.index;
    if(!fullLaunch.empty())return; // no repeated confirmation after a committed request
    if(page==Page::FullSlots||page==Page::FullConfirm){
      try{
        if(page==Page::FullSlots){
          if(i==(fullNew?3:4)){if(fullNew)change(Page::Play);else openSlots(false,Page::Play);return;}
          auto status=fullGame.rows().at(size_t(i)).status;
          fullDelete=false;fullOverwrite=false;
          if(fullNew&&status==expedition::JourneySlots::Status::Invalid)throw std::runtime_error("Ranura ocupada no valida; no se reemplaza. Reparala desde tu respaldo");
          //275 Creating over an OCCUPIED valid slot is now allowed, but only
          //through the explicit replace confirmation in FullConfirm below.
          if(fullNew&&status==expedition::JourneySlots::Status::Valid)fullOverwrite=true;
          if(!fullNew&&status!=expedition::JourneySlots::Status::Valid)throw std::runtime_error("Partida vacia o no compatible; no se regenera ni sustituye");
          std::string token=fullNew?std::string{}:fullGame.preview(i);
          fullToken.swap(token);fullSlot=i;change(Page::FullConfirm,1);
          journeyReturnFence=true;a.inputBarrier();
        }else if(i==1){change(Page::FullSlots,fullSlot);journeyReturnFence=true;a.inputBarrier();}
        else if(fullDelete){fullGame.remove(fullSlot);fullDelete=false;change(Page::FullSlots,fullSlot);journeyReturnFence=true;a.inputBarrier();}
        else requestFull(a,fullSlot,fullToken);
      }catch(const std::exception&e){pending=e.what();nav.returnPage=Page::Play;change(Page::Pending);journeyReturnFence=true;a.inputBarrier();}
      return;
    }
    if (page == Page::Choose || page == Page::Ready) {
      int sound = page == Page::Choose ? 2 : 1;
      if (i == sound) {
        nav.opening.muted = !nav.opening.muted;
        store();
        syncSettings(a, false);
        return;
      }
      if (page == Page::Choose)
        nav.opening.begin(i == 0 ? "es" : "en");
      store();
      syncSettings(a, false);
      nav.start();
      holding = 0;
      std::cout << "FRONTEND=film\n";
      audio.set(!nav.opening.muted, 0, true);
      return;
    }
    if (page == Page::Film) {
      if (i == 1) {
        nav.opening.muted = !nav.opening.muted;
        store();
        syncSettings(a, false);
        audio.set(!nav.opening.muted && nav.visible, nav.time, true);
      }
      return;
    }
    if (page == Page::Title) {
      switch (i) {
      case 0:
        change(Page::Play);
        break;
      case 1: {
        seedTyping = false;
        seedDraft = a.config.seed;
        typeDraft = planetTypeIndex(a.config.planetType);
        setExtraDraft(a.config.planetExtra);
        catalogDraft=true;
        ioliteDraft=a.config.catalogIolite;
        watchDraft=a.config.catalogWatch;
        probeDraft=a.config.catalogProbe;
        bodyDraft=a.config.catalogBody;
        seedError.clear();
        auto choices=catalog::originChoices(seedDraft);
        if(std::find(choices.begin(),choices.end(),bodyDraft)==choices.end()){
          bodyDraft.clear();seedError=nav.es()?"Destino invalido: vuelve al inicio recomendado.":"Invalid body: reset to recommended start.";
        }
        change(Page::Seed);
        break;
      }
      case 2:
        nav.opening.language = nav.es() ? "en" : "es";
        store();
        syncSettings(a, false);
        break;
      case 3:
        openSettings(a);
        break;
      case 4:
        change(Page::Controls);
        break;
      case 5:
        change(Page::Credits);
        break;
      //275 "Expediciones" left the title root; it now lives in Ajustes (Home tile 3).
      }
      return;
    }
    if (page == Page::Seed) {
      try {
        if (i == 0) {
          seedDraft = a.freshSeed();bodyDraft.clear();
          seedTyping = false;
        } else if (i == 2) {
          seedDraft = 12345;
          typeDraft = 0;extraDraft=0;catalogDraft=true;ioliteDraft=true;watchDraft=true;probeDraft=true;bodyDraft.clear();
          seedTyping = false;
        } else if(i==8){toggleEncounter();
        } else if(i==7){if(catalogDraft&&!bodyDraft.empty())ioliteDraft=!ioliteDraft;
        } else if(i==6){catalogDraft=true;
        } else if(i==5){if(catalogDraft)bodyDraft.clear();else extraDraft=(extraDraft+1)%4;
        } else if (i == 4) {
          if(catalogDraft)cycleCatalogBody(1);else typeDraft = (typeDraft + 1) % 7;
        } else if (i == 3)
          change(Page::Title, 1);
        else if (i == 1) {
          auto next = a.config;
          next.seed = seedDraft;
          next.planetType = planetTypes[typeDraft];
          next.planetExtra=extras[extraDraft];
          next.catalogStart=true;
          next.catalogIolite=ioliteDraft;
          next.catalogWatch=watchDraft;
          next.catalogProbe=probeDraft;
          next.catalogBody=bodyDraft;
          saveConfig(next);
          a.config = next;
          seedNotice = (nav.es() ? "SEMILLA DE PLANETA (PRUEBA): " : "TEST PLANET SEED: ") +
                       std::to_string(seedDraft) + " / " + planetTypeLabel(typeDraft, nav.es());
          if(catalogDraft)seedNotice=(nav.es()?"INICIO EN CATALOGO / SEMILLA ":"CATALOGUE START / SEED ")+std::to_string(seedDraft);
          seedNoticeLife = 4;
          change(Page::Title, 1);
          std::cout << "PLANET_SEED_SELECTED=" << seedDraft << " TYPE=" << a.config.planetType
                    << '\n';
        }
      } catch (const std::exception &e) {
        seedError = nav.es() ? "No se pudo aplicar la semilla." : "Could not apply seed.";
        std::cerr << e.what() << '\n';
      }
      return;
    }
    if (page == Page::Play) {
      if (i == 0)
        openFull(a,true);
      else if (i == 1) {
        try{fullGame.open(a.config);fullNew=false;int slot=fullGame.latest();
          if(slot>=0){auto token=fullGame.preview(slot);requestFull(a,slot,token);}
          else if(saved)enterGame(a,true);
          else openFull(a,false);
        }catch(const std::exception&e){pending=e.what();nav.returnPage=Page::Play;change(Page::Pending);}
      } else if (i == 2)
        openFull(a,false);
      else if (i == 5)
        change(Page::Title);
      else if (i == 3)
        openTransfer(false);
      else if (i == 4)
        openTransfer(true);
      return;
    }
    if (page == Page::Slots) {
      selectedSlot = i;
      if (saving) {
        if (saves.slots[slotIndex(i)].present) {
          askConfirmation(false);
        } else if (!importedBank)
          writeManual(a, slotIndex(i), false);
      } else if (saves.slots[slotIndex(i)].valid)
        enterGame(a, true, slotIndex(i));
      else if (saves.slots[slotIndex(i)].present) {
        pending = saves.slots[slotIndex(i)].error;
        nav.returnPage = Page::Slots;
        change(Page::Pending);
      }
      return;
    }
    if (page == Page::Confirm) {
      if (i == 0) {
        change(Page::Slots, selectedSlot);
        return;
      }
      if (deleting) {
        try {
          saves.erase(slotIndex(selectedSlot), true, confirmationBytes);
          refreshSaves();
          change(Page::Slots, selectedSlot);
          std::cout << "ERASED_SLOT=" << selectedSlot + 1 << '\n';
          //252 1.8.2 delete-a-save "yes" keeps its uiCancel cue (220 Hz/0.08 s).
          playMenu("uiCancel", .71);
        } catch (const std::exception &e) {
          pending = e.what();
          nav.returnPage = Page::Slots;
          change(Page::Pending);
        }
      } else
        writeManual(a, slotIndex(selectedSlot), true);
      return;
    }

    if (page == Page::Credits) {
      if (i == 1) {
        nav.start(true);
        std::cout << "FRONTEND=film\n";
        holding = 0;
        audio.set(!nav.opening.muted, 0, true);
      } else if (i == 2)
        change(Page::Changelog);
      else if (i == 3)
        change(Page::Title, 5);
      else {
        nav.returnPage = Page::Credits;
        pending = "Contacto: ver creditos del proyecto original.";
        change(Page::Pending);
      }
      return;
    }
    if (page == Page::Changelog)
      change(Page::Credits, 2);
    else if (page == Page::Banco) {
      if (i >= 0 && i < int(vy::dev::COUNT)) bancoToggle(i);
      else if (i == 13) bancoAll();
      else if (i == 14) bancoClear();
      else if (i == 15) bancoFortress(); //285 «Nueva F0»
      else bancoBack();
    }
    else if (page == Page::Pending)
      change(nav.returnPage, nav.returnPage == Page::Slots ? selectedSlot : 0);
    else
      change(Page::Title);
  }
  Box rect(int i) const {
    switch (nav.page) {
    case Page::FullSlots:return {56,56+24*i,368,21};
    case Page::FullConfirm:return {76+174*i,206,154,24};
    case Page::Banco:
      if (i < 13) return {18, 32 + i * 14, 444, 12};
      if (i == 13) return {18, 224, 108, 30};
      if (i == 14) return {132, 224, 108, 30};
      if (i == 15) return {246, 224, 108, 30}; //285 «Nueva F0»
      return {360, 224, 108, 30};
    case Page::Seed:return SecondaryUI::seed(i);
    case Page::Controls:return SecondaryUI::controlsBack;
    case Page::Changelog:return SecondaryUI::controlsBack;
    case Page::Choose:
      return i == 2 ? OpeningUI::cabin(480,270,false).sound : OpeningUI::cabin(480,270,false).keys[i];
    case Page::Ready:
      return i == 1 ? OpeningUI::cabin(480,270,true).sound : OpeningUI::cabin(480,270,true).keys[0];
    case Page::Film:
      return i == 1 ? OpeningUI::keys(480,270,nav.es(),openingPad).sound : OpeningUI::keys(480,270,nav.es(),openingPad).skip;
    case Page::Title:
      return StartupConsole::fit(480,270,6).rows.at(size_t(i));
    case Page::Play:
      return StartupConsole::fit(480,270,6).rows.at(size_t(i));
    case Page::Credits:
      return SecondaryUI::credit(i);
    case Page::Slots:
      return slotRow(i);
    case Page::Confirm:
      return confirmBox(i, deleting);
    default:
      return {164, 225, 152, 22};
    }
  }
  void bancoToggle(int row) {
    if (row >= 0 && row < int(vy::dev::COUNT)) {
      banco_.flags[size_t(row)] = !banco_.flags[size_t(row)];
      bancoSave();
      playMenu("uiTick", .36);
    }
  }
  void bancoSave() {
    if (!vy::dev::save(banco_, userDir(true)))
      std::cerr << "BANCO_ERROR escritura fallida\n";
  }
  void bancoAll() {
    banco_ = vy::dev::Bench::all();
    bancoSave();
    playMenu("uiConfirm", .89);
  }
  //285 «Nueva F0» (banco.js fila fortress): todo al máximo + marca de prueba;
  //al crear/cargar la expedición el host entra directo en el muelle D0.
  void bancoFortress() {
    banco_ = vy::dev::Bench::all();
    banco_.fortressTest = true;
    bancoSave();
    playMenu("uiConfirm", .89);
  }
  void bancoClear() {
    banco_ = vy::dev::Bench::none();
    bancoSave();
    playMenu("uiCancel", .71);
  }
  void bancoBack() {
    change(nav.returnPage);
  }

  template <class App> bool event(App &a, const SDL_Event &e) {
    if(e.type==SDL_CONTROLLERBUTTONDOWN)openingPad=true;
    else if((e.type==SDL_KEYDOWN&&!e.key.repeat)||(e.type==SDL_MOUSEMOTION&&(e.motion.xrel||e.motion.yrel))||e.type==SDL_MOUSEBUTTONDOWN)openingPad=false;
    else if(e.type==SDL_CONTROLLERDEVICEREMOVED)openingPad=false;
    if((nav.page==Page::FullSlots||nav.page==Page::FullConfirm)&&
       ((e.type==SDL_WINDOWEVENT&&(e.window.event==SDL_WINDOWEVENT_FOCUS_LOST||e.window.event==SDL_WINDOWEVENT_FOCUS_GAINED||e.window.event==SDL_WINDOWEVENT_MINIMIZED||e.window.event==SDL_WINDOWEVENT_RESTORED||e.window.event==SDL_WINDOWEVENT_SIZE_CHANGED))||e.type==SDL_CONTROLLERDEVICEADDED||e.type==SDL_CONTROLLERDEVICEREMOVED)){
      journeyReturnFence=true;a.inputBarrier();
    }
    if (e.type == SDL_WINDOWEVENT) {
      if (e.window.event == SDL_WINDOWEVENT_FOCUS_LOST ||
          e.window.event == SDL_WINDOWEVENT_MINIMIZED) {
        nav.focus(false);
        holding = 0;
        audio.setWorld(false);
        audio.set(false, nav.time);
        audio.stopPreview();
        settingsUI.drag = -1;
      }
      if (e.window.event == SDL_WINDOWEVENT_FOCUS_GAINED ||
          e.window.event == SDL_WINDOWEVENT_RESTORED) {
        nav.focus(true);
        audio.set(nav.page == Page::Film && !nav.opening.muted, nav.time, true);
      }
    }
    if (e.type == SDL_QUIT ||
        (e.type == SDL_KEYDOWN && (e.key.keysym.sym == SDLK_F11 ||
                                   (e.key.keysym.sym == SDLK_q && (e.key.keysym.mod & KMOD_CTRL)))))
      return false;
    if(journeyReturnFence&&(e.type==SDL_KEYDOWN||e.type==SDL_KEYUP||e.type==SDL_MOUSEBUTTONDOWN||e.type==SDL_MOUSEBUTTONUP||e.type==SDL_CONTROLLERBUTTONDOWN||e.type==SDL_CONTROLLERBUTTONUP))return true;
    if (e.type == SDL_DROPFILE) {
      std::string path = e.drop.file ? e.drop.file : "";
      SDL_free(e.drop.file);
      if (!sessionActive && !a.settings &&
          (nav.page == Page::Title || nav.page == Page::Play || nav.page == Page::Slots ||
           nav.page == Page::TransferPath))
        openTransfer(true, path);
      else
        a.message("Import from the main menu / Importa desde el menu principal");
      return true;
    }
    if (nav.page == Page::ExportSelect || nav.page == Page::TransferPath ||
        nav.page == Page::TransferConfirm)
      return transferEvent(a, e);
    if (a.settings)
      return settingsEvent(a, e);
    if (e.type == SDL_KEYDOWN && !e.key.repeat && e.key.keysym.sym == SDLK_F2 &&
        (nav.page == Page::Title || nav.page == Page::Play || nav.page == Page::Game)) {
      openSettings(a);
      return true;
    }
    if (sessionActive && e.type == SDL_KEYDOWN && !e.key.repeat && e.key.keysym.sym == SDLK_F10) {
      if (autosave(a)) {
        sessionActive = false;
        if (a.settings)
          closeSettings(a);
        a.settings = a.help = a.paused = false;
        portalBegin(false, title(true)); // cierre hacia el titulo con el portal (1.8.1 leaveExpedition)
      }
      return true;
    }
    if (nav.page == Page::Game) {
      if (!diagnostic && e.type == SDL_KEYDOWN && !e.key.repeat) {
        if (e.key.keysym.sym == SDLK_F5) {
          openSlots(true, Page::Game);
          return true;
        }
        if (e.key.keysym.sym == SDLK_F9) {
          openSlots(false, Page::Game);
          return true;
        }
      }
      return false;
    }
    if (e.type == SDL_QUIT)
      return false;
    if (e.type == SDL_KEYDOWN && (e.key.keysym.sym == SDLK_F11 ||
                                  (e.key.keysym.sym == SDLK_q && (e.key.keysym.mod & KMOD_CTRL))))
      return false;
    if (!nav.visible)
      return true;
    if (e.type == SDL_KEYUP && holding == int(e.key.keysym.sym)) {
      holding = 0;
      nav.hold = 0;
    }
    if (e.type == SDL_CONTROLLERBUTTONUP && holding == 10000 + e.cbutton.button) {
      holding = 0;
      nav.hold = 0;
    }
    if (e.type == SDL_MOUSEBUTTONUP && e.button.button == SDL_BUTTON_LEFT && holding == -1) {
      holding = 0;
      nav.hold = 0;
    }
    if (e.type == SDL_MOUSEMOTION || e.type == SDL_MOUSEBUTTONDOWN) {
      double x, y;
      bool down;
      a.aim(x, y, down);
      //254 Dev banco: cinco toques sobre la Alondra (lienzo del título) en
      //menos de 3 s abren el panel. Teclado/pads no cuentan (es un gesto).
      if (e.type == SDL_MOUSEBUTTONDOWN && e.button.button == SDL_BUTTON_LEFT &&
          nav.page == Page::Title && x >= 14 && x < 242 && y >= 96 && y < 232) {
        bancoTap(double(SDL_GetPerformanceCounter()) / double(SDL_GetPerformanceFrequency()));
        return true;
      }
      if (e.type == SDL_MOUSEBUTTONDOWN && e.button.button == SDL_BUTTON_LEFT &&
          nav.page == Page::Slots) {
        if (importedBank)
          for (int i = 0; i < 3; i++)
            if (saves.slots[4 + i].present && slotRowDelete(i).contains(x, y)) {
              nav.index = i;
              askDelete();
              return true;
            }
        if (slotBack.contains(x, y)) {
          leaveSlots();
          return true;
        }
        if (slotDelete.contains(x, y)) {
          askDelete();
          return true;
        }
        if (bankImported.contains(x, y) || bankLocal.contains(x, y)) {
          importedBank = bankImported.contains(x, y);
          nav.index = std::min(2, nav.index);
          return true;
        }
      }
      for (int i = 0; i < count(); i++)
        if (rect(i).contains(x, y)) {
          if (e.type == SDL_MOUSEMOTION)
            nav.index = i;
          else if (e.button.button == SDL_BUTTON_LEFT) {
            nav.index = i;
            if (nav.page == Page::Film && i == 0)
              holding = -1;
            else
              activate(a);
          }
          break;
        }
      if (holding == -1 && !rect(0).contains(x, y)) {
        holding = 0;
        nav.hold = 0;
      }
    }
    bool key = e.type == SDL_KEYDOWN && !e.key.repeat, pad = e.type == SDL_CONTROLLERBUTTONDOWN;
    if (!key && !pad)
      return true;
    auto k = key ? e.key.keysym.sym : SDLK_UNKNOWN;
    int b = pad ? e.cbutton.button : -1;
    if (nav.page == Page::Seed && key) {
      int digit = k >= SDLK_0 && k <= SDLK_9         ? int(k - SDLK_0)
                  : k >= SDLK_KP_1 && k <= SDLK_KP_9 ? int(k - SDLK_KP_1) + 1
                  : k == SDLK_KP_0                   ? 0
                                                     : -1;
      if (digit >= 0) {
        auto text = (seedTyping ? std::to_string(seedDraft) : std::string{}) + char('0' + digit);
        uint32_t next;
        if (parseSeed(text, next)) {
          seedDraft = next;bodyDraft.clear();
          seedTyping = true;
          seedError.clear();
          nav.index = 1;
        } else
          seedError = nav.es() ? "Semilla fuera de 0-4294967295." : "Seed outside 0-4294967295.";
        return true;
      }
      if (k == SDLK_BACKSPACE && seedTyping) {
        seedDraft /= 10;bodyDraft.clear();
        seedError.clear();
        return true;
      }
    }
    if(nav.page==Page::Seed&&nav.index==8&&(k==SDLK_LEFT||k==SDLK_RIGHT||b==SDL_CONTROLLER_BUTTON_DPAD_LEFT||b==SDL_CONTROLLER_BUTTON_DPAD_RIGHT)){toggleEncounter();return true;}
    if(nav.page==Page::Seed&&nav.index==7&&(k==SDLK_LEFT||k==SDLK_RIGHT||b==SDL_CONTROLLER_BUTTON_DPAD_LEFT||b==SDL_CONTROLLER_BUTTON_DPAD_RIGHT)){if(catalogDraft&&!bodyDraft.empty())ioliteDraft=!ioliteDraft;return true;}
    if(nav.page==Page::Seed&&nav.index==6&&(k==SDLK_LEFT||k==SDLK_RIGHT||b==SDL_CONTROLLER_BUTTON_DPAD_LEFT||b==SDL_CONTROLLER_BUTTON_DPAD_RIGHT)){catalogDraft=true;return true;}
    if(nav.page==Page::Seed&&nav.index==5&&(k==SDLK_LEFT||k==SDLK_RIGHT||b==SDL_CONTROLLER_BUTTON_DPAD_LEFT||b==SDL_CONTROLLER_BUTTON_DPAD_RIGHT)){
      if(catalogDraft)bodyDraft.clear();else extraDraft=wrapi(extraDraft+((k==SDLK_LEFT||b==SDL_CONTROLLER_BUTTON_DPAD_LEFT)?-1:1),4);return true;
    }
    if (nav.page == Page::Seed && nav.index == 4 &&
        (k == SDLK_LEFT || k == SDLK_RIGHT || b == SDL_CONTROLLER_BUTTON_DPAD_LEFT ||
         b == SDL_CONTROLLER_BUTTON_DPAD_RIGHT)) {
      int delta=(k==SDLK_LEFT||b==SDL_CONTROLLER_BUTTON_DPAD_LEFT)?-1:1;
      if(catalogDraft)cycleCatalogBody(delta);else typeDraft=wrapi(typeDraft+delta,7);
      return true;
    }
    if (nav.page == Page::Changelog && key) {
      if (k == SDLK_UP || k == SDLK_LEFT || k == SDLK_w || k == SDLK_a) {
        changelogScroll = std::max(0, changelogScroll - 1);
        return true;
      }
      if (k == SDLK_DOWN || k == SDLK_RIGHT || k == SDLK_s || k == SDLK_d) {
        changelogScroll = std::min(64, changelogScroll + 1);
        return true;
      }
      if (k == SDLK_PAGEUP) { changelogScroll = std::max(0, changelogScroll - 10); return true; }
      if (k == SDLK_PAGEDOWN) { changelogScroll = std::min(64, changelogScroll + 10); return true; }
    }
    if (nav.page == Page::Changelog && pad) {
      if (b == SDL_CONTROLLER_BUTTON_DPAD_UP || b == SDL_CONTROLLER_BUTTON_DPAD_LEFT) {
        changelogScroll = std::max(0, changelogScroll - 1);
        return true;
      }
      if (b == SDL_CONTROLLER_BUTTON_DPAD_DOWN || b == SDL_CONTROLLER_BUTTON_DPAD_RIGHT) {
        changelogScroll = std::min(64, changelogScroll + 1);
        return true;
      }
      if (b == SDL_CONTROLLER_BUTTON_LEFTSHOULDER) { changelogScroll = std::max(0, changelogScroll - 10); return true; }
      if (b == SDL_CONTROLLER_BUTTON_RIGHTSHOULDER) { changelogScroll = std::min(64, changelogScroll + 10); return true; }
    }
    if (k == SDLK_UP || k == SDLK_LEFT || k == SDLK_w || k == SDLK_a ||
        b == SDL_CONTROLLER_BUTTON_DPAD_UP || b == SDL_CONTROLLER_BUTTON_DPAD_LEFT) {
      move(-1);
      holding = 0;
    }
    if (k == SDLK_DOWN || k == SDLK_RIGHT || k == SDLK_s || k == SDLK_d || k == SDLK_TAB ||
        b == SDL_CONTROLLER_BUTTON_DPAD_DOWN || b == SDL_CONTROLLER_BUTTON_DPAD_RIGHT) {
      move(1);
      holding = 0;
    }
    if (nav.page == Page::Slots && (k == SDLK_i || b == SDL_CONTROLLER_BUTTON_LEFTSHOULDER)) {
      importedBank = !importedBank;
      nav.index = std::min(2, nav.index);
      return true;
    }
    if (nav.page == Page::Slots && (k == SDLK_DELETE || b == SDL_CONTROLLER_BUTTON_X)) {
      askDelete();
      return true;
    }
    if (nav.page == Page::FullSlots && (k == SDLK_DELETE || b == SDL_CONTROLLER_BUTTON_X)) {
      //275 Erase a manual expedition slot from the picker (never AUTOGUARDADO).
      if (nav.index >= 0 && nav.index < 3 && fullGame.rows()[size_t(nav.index)].status == expedition::JourneySlots::Status::Valid) {
        fullSlot = nav.index; fullDelete = true; fullOverwrite = false;
        change(Page::FullConfirm, 1); journeyReturnFence = true; a.inputBarrier();
      } else if (nav.index >= 0 && nav.index < 3) {
        pending = nav.es() ? "Ranura vacia o no valida: nada que borrar." : "Empty or invalid slot: nothing to erase.";
        nav.returnPage = Page::FullSlots; change(Page::Pending); journeyReturnFence = true; a.inputBarrier();
      }
      return true;
    }
    bool confirm = k == SDLK_RETURN || k == SDLK_SPACE || b == SDL_CONTROLLER_BUTTON_A,
         back = k == SDLK_ESCAPE || k == SDLK_BACKSPACE || b == SDL_CONTROLLER_BUTTON_B;
    if (nav.page == Page::Film) {
      if (back || (confirm && nav.index == 0)) {
        if (!holding)
          holding = key ? int(k) : 10000 + b;
      } else if (confirm)
        activate(a);
    } else if (back) {
      if(nav.page==Page::FullSlots)change(Page::Play);
      else if(nav.page==Page::FullConfirm){change(Page::FullSlots,fullSlot);journeyReturnFence=true;a.inputBarrier();}
      else if (nav.page == Page::Seed)
        change(Page::Title, 1);
      else if (nav.page == Page::Play)
        change(Page::Title);
      else if (nav.page == Page::Credits)
        change(Page::Title, 5);
      else if (nav.page == Page::Changelog)
        change(Page::Credits, 2);
      else if (nav.page == Page::Banco)
        bancoBack();
      else if (nav.page == Page::Slots)
        leaveSlots();
      else if (nav.page == Page::Confirm)
        change(Page::Slots, selectedSlot);
      else if (nav.page == Page::Controls)
        change(Page::Title, 4);
      else if (nav.page == Page::Pending)
        change(nav.returnPage, nav.returnPage == Page::Slots ? selectedSlot : 0);
    } else if (confirm)
      activate(a);
    return true;
  }
  void tick(double dt) {
    if(openingPad&&pads.handles.empty())openingPad=false;
    if(journeyReturnFence&&nav.visible){
      int n=0;auto*k=SDL_GetKeyboardState(&n);bool neutral=SDL_GetMouseState(nullptr,nullptr)==0;
      for(int i=0;i<n;++i)neutral=neutral&&!k[i];auto p=pads.read();for(bool b:p.buttons)neutral=neutral&&!b;for(double a:p.axes)neutral=neutral&&std::abs(a)<=.18;
      if(neutral)journeyReturnFence=false;
    }
    if (nav.page != Page::Game || !nav.visible)
      audio.setWorld(false);
    if (nav.visible)
      seedNoticeLife = std::max(0., seedNoticeLife - dt);
    Page old = nav.page;
    nav.tick(dt, holding != 0);
    if (old == Page::Film && nav.page != old) {
      holding = 0;
      audio.set(false);
      store();
      std::cout << "FRONTEND=title\n";
    } else
      audio.set(nav.page == Page::Film && nav.visible && !nav.opening.muted, nav.time);
  }
  Canvas title(bool frozen = false) {
    Canvas c(480, 270);
    pack.draw(c, "titleSky");
    double st = frozen ? 0 : nav.signalTime, tm = frozen ? 0 : nav.titleTime;
    bool ac = false;
    std::string card = "shipIdle";
    auto signal = signalAt(st);
    ac = signal.ac;
    if (signal.phase == 1)
      card = "deploy" + std::to_string(jr(signal.u * 32));
    if (signal.phase == 2)
      card = "shipOpen";
    if (signal.phase == 3)
      card = "glitch" + std::to_string(int(std::floor(signal.u * 12)));
    if (presentation.reducedTitle)
      card = ac ? "shipOpen" : "shipIdle";
    // Original dynamic console: all six native root operations are real rows
    // (275: expeditions moved into Ajustes; no seventh row on the title).
    bool play=!frozen&&nav.page==Page::Play;int selected=frozen?0:clamp(nav.index,0,5);
    auto f=StartupConsole::fit(480,270,6);
    uiText(c,nav.es()?"Descubre el universo":"Discover the universe",f.m+8,22,"#d6d6bc");
    c.R(f.m+1,22,3,7,"#ce7546");pack.draw(c,"logo",f.m+1,43,222,55);
    pack.draw(c,card,16,102+(presentation.reducedTitle ? 0 : jr(std::sin(tm*.75))),224,118);
    StartupConsole::menu(c,play,selected,nav.es());
    StartupConsole::plate(c,{f.m+1,220,44,15});uiText(c,ac?"AC-01":"VT-02",f.m+6,224,"#f7ecd1");
    uiText(c,ac?"ALCAUDON":"ALONDRA",f.m+52,224,"#f7ecd1");
    uiText(c,nav.es()?"NAVE DE EXPEDICION":"EXPEDITION SHIP",f.m+1,238,"#bfd0c4");
    c.R(0,254,480,16,"#122128");c.R(0,254,480,1,"#5c706e");
    uiText(c,VY_PORT_VERSION,f.m,260,"#bfd0c4");
    uiText(c,StartupConsole::menuHint(nav.es(),openingPad),240,260,"#f7ecd1",1);
    uiText(c,"BASE " VY_BASE_VERSION,480-f.m,260,"#a5e6cf",2);
    if (!frozen && seedNoticeLife > 0)
      uiText(c, seedNotice, 240, 250, "#ffcf6b", 1);
    return c;
  }
  Canvas render() {
    bool es = nav.es();
    std::string lang = es ? "es" : "en";
    if(nav.page==Page::FullSlots||nav.page==Page::FullConfirm){
      Canvas c(480,270);c.R(0,0,480,270,"#122128");StartupConsole::plate(c,{8,8,464,254});
      uiText(c,fullNew?(es?"NUEVA PARTIDA / ALONDRA":"NEW GAME / ALONDRA"):(es?"CARGAR PARTIDA / ALONDRA":"LOAD GAME / ALONDRA"),240,18,"#f8eac4",1);
      if(nav.page==Page::FullSlots){
        uiText(c,es?"Tres manuales / autoguardado independiente":"Three manual / separate autosave",240,34,"#bfd0c4",1);
        for(int i=0;i<(fullNew?3:4);++i)StartupConsole::button(c,rect(i),fullNew?"new":"load",(i==3?std::string("AUTO"):std::to_string(i+1))+" / "+StartupConsole::slotTitle(fullGame.rows()[i].title,es),nav.index==i);
        StartupConsole::button(c,rect(fullNew?3:4),"back",fullNew?(es?"VOLVER":"BACK"):(es?"ANTIGUAS / SOLO SUPERFICIE":"LEGACY / SURFACE ONLY"),nav.index==(fullNew?3:4));
        auto detail=nav.index>=0&&nav.index<(fullNew?3:4)?StartupConsole::slotTitle(fullGame.rows()[nav.index].title,es)+(fullGame.rows()[nav.index].detail.empty()?"":" / "+fullGame.rows()[nav.index].detail):(es?"Acceso compatible a superficies antiguas.":"Compatible access to legacy surfaces.");
        StartupConsole::paragraph(c,detail,22,230,436,2,"#bfd0c4",10);
        uiText(c,fullNew?(es?"Crear requiere confirmacion. SUPR/X: borrar ranura valida.":"Creation needs confirmation. DEL/X: erase a valid slot."):(es?"Se reanuda la fase guardada, sin reiniciar. SUPR/X: borrar.":"Resumes the saved phase, without resetting. DEL/X: erase."),240,251,"#a5e6cf",1);
      }else{
        uiText(c,(es?"RANURA ":"SLOT ")+std::to_string(fullSlot+1),240,54,"#ffffff",1);
        auto detail=fullNew?fullGame.summary():fullGame.rows()[fullSlot].title;
        StartupConsole::paragraph(c,detail,28,80,424,6,"#bfd0c4",12);
        StartupConsole::paragraph(c,fullDelete?(es?"La partida de esta ranura se borra del disco. No hay papelera.":"This slot's save is erased from disk. No trash bin."):fullOverwrite?(es?"La partida actual de la ranura se descarta y se crea una nueva desde cero.":"The slot's current save is discarded and a new one created from scratch."):fullNew?(es?"Inicio natural. Sin demos ni recursos regalados.":"Natural start. No demo or free resources."):(es?"Mismo mundo, recursos y fase guardados.":"Same world, resources and saved phase."),28,162,424,2,"#f7ecd1",10);
        uiText(c,fullDelete?(es?"Cancelar predeterminado / accion irreversible":"Cancel by default / irreversible action"):fullOverwrite?(es?"Cancelar predeterminado / la partida actual se descarta":"Cancel by default / current save is discarded"):(es?"Cancelar predeterminado / no sobrescribe Native":"Cancel by default / never overwrites Native"),240,187,"#ffd582",1);
        StartupConsole::button(c,rect(0),fullNew?"new":"load",fullDelete?(es?"BORRAR PARTIDA":"ERASE SAVE"):fullNew?(fullOverwrite?(es?"REEMPLAZAR Y CREAR":"REPLACE AND CREATE"):(es?"CREAR Y JUGAR":"CREATE AND PLAY")):(es?"CARGAR":"LOAD"),nav.index==0);
        StartupConsole::button(c,rect(1),"back",es?"CANCELAR":"CANCEL",nav.index==1);
      }return c;
    }
    if (nav.page == Page::Seed) {
      Canvas c(480, 270);
      SecondaryUI::frame(c,{48,20,384,240},es?"ORIGEN / LABORATORIO EXP.":"ORIGIN / EXP. LABORATORY");
      uiText(c, (es ? "Semilla: " : "Seed: ") + std::to_string(seedDraft), 240, 53, "#ffffff", 1);
      auto start=catalogDraft?std::optional<catalog::Origin>{catalog::selectedOrigin(seedDraft,bodyDraft)}:std::nullopt;
      std::string title=start?catalog::originBody(*start).name:generation::randomName(seedDraft);
      SecondaryUI::text(c,title,240,63,350,"#a5e6cf",1);
      StartupConsole::button(c,rect(6),"seed",catalogDraft?(es?"Origen: SISTEMA / VUELO":"Origin: SYSTEM / FLIGHT"):(es?"Origen: LOCAL  < >":"Origin: LOCAL  < >"),nav.index==6);
      if(start){
        auto b=catalog::originBody(*start);
        StartupConsole::button(c,rect(4),"seed",(es?"Cuerpo: ":"Body: ")+b.id+" / "+b.kind+(bodyDraft.empty()?(es?" INICIAL":" START"):"")+"  < >",nav.index==4);
        StartupConsole::button(c,rect(5),"back",es?"Restablecer inicio recomendado":"Reset recommended start",nav.index==5);
      }else{
        StartupConsole::button(c,rect(4),"seed",(es?"Tipo: ":"Type: ")+std::string(planetTypeLabel(typeDraft,es))+"  < >",nav.index==4);
        StartupConsole::button(c,rect(5),"seed",(es?"Horizonte de prueba: +":"Test horizon: +")+std::to_string(extras[extraDraft])+"  < >",nav.index==5);
      }
      StartupConsole::button(c,rect(7),"settings",catalogDraft&&!bodyDraft.empty()?((es?"Iolita: ":"Iolite: ")+std::string(ioliteDraft?"ON":"OFF")+"  < >"):(es?"Iolita: requiere cuerpo elegido":"Iolite: requires selected body"),nav.index==7);
      StartupConsole::button(c,rect(8),"settings",probeAvailable()?((es?"Sonda de catalogo: ":"Catalogue probe: ")+std::string(probeDraft?"ON":"OFF")+"  < >"):watchAvailable()?((es?"Vigilia pradera: ":"Meadow watch: ")+std::string(watchDraft?"ON":"OFF")+"  < >"):(es?"Encuentro: cuerpo apto + iolita":"Encounter: eligible body + iolite"),nav.index==8);
      const char *labelsEs[] = {"Otra semilla", "Usar y volver", "Predeterminada", "Cancelar"};
      const char *labelsEn[] = {"Another seed", "Use and return", "Default seed", "Cancel"};
      for (int i = 0; i < 4; ++i)
        StartupConsole::button(c, rect(i),i==3?"back":"seed", es ? labelsEs[i] : labelsEn[i], nav.index == i);
      StartupConsole::paragraph(c,seedError.empty()?(es?"Partidas existentes: sin cambios.":"Existing saves stay unchanged."):seedError,64,232,352,1,"#ffd582",10);
      std::string info=es?"Teclea semilla. Origen local sin vincular.":"Type a seed. Unlinked local origin.";
      if(start){auto b=catalog::originBody(*start);info=b.type+" / "+std::to_string(b.width)+(es?" T / RIESGO ":" T / RISK ")+std::to_string(b.danger)+(b.fortress.value_or(false)?(es?" / FORT: NO VISITABLE":" / FORT: NOT VISITABLE"):(es?" / SIN VIAJE":" / NO TRAVEL"));}
      SecondaryUI::text(c,info,240,248,352,"#bfd0c4",1);
      return c;
    }
    if (nav.page == Page::ExportSelect)
      return transfer.renderSelect(saves, nav.index, es);
    if (nav.page == Page::TransferPath)
      return transfer.renderPath(nav.index, es);
    if (nav.page == Page::TransferConfirm)
      return transfer.renderConfirm(nav.index, es);
    if (nav.page == Page::Choose || nav.page == Page::Ready) {
      Canvas c(480, 270);
      pack.draw(c, std::string(pageName(nav.page)) + "_" + lang + "_" + std::to_string(nav.index) +
                       "_" + std::to_string(int(nav.opening.muted)));
      return c;
    }
    if (nav.page == Page::Film) {
      std::string key = lang + std::to_string(int(saved)) + std::to_string(int(openingPad));
      if (key != cachedFilmMenuKey) {
        cachedFilmMenu = title(true);
        cachedFilmMenuKey = key;
      }
      Film film(pack);
      return film.render(nav.time, es, nav.index, nav.opening.muted, nav.hold, &cachedFilmMenu,openingPad);
    }
    if (nav.page == Page::Title || nav.page == Page::Play)
      return title();
    Canvas c(480, 270);
    pack.draw(c, "titleSky");
    if (nav.page == Page::Slots || nav.page == Page::Confirm) {
      drawSlotPicker(c, saves, nav.page == Page::Confirm ? selectedSlot : nav.index, saving, es,
                     importedBank);
      if (nav.page == Page::Confirm)
        drawSlotConfirm(c, saves, slotIndex(selectedSlot), deleting, nav.index, es);
      return c;
    }
    if (nav.page == Page::Banco) {
      Canvas c(480, 270);
      c.R(0, 0, 480, 270, "#122128");
      StartupConsole::plate(c, {8, 6, 464, 256});
      uiText(c, es ? "BANCO / SOLO MAESTREO" : "BENCH / DEV ONLY", 240, 10, "#f8eac4", 1);
      uiText(c, es ? "Se aplica al crear o cargar la expedición. Nunca en partida."
                    : "Applies on create/load. Never mid-run.",
             240, 21, "#bfd0c4", 1);
      for (int i = 0; i < int(vy::dev::COUNT); ++i) {
        Box b = rect(i);
        bool on = banco_.flags[size_t(i)], sel = nav.index == i;
        if (sel)
          c.R(b.x - 1, b.y - 1, b.w + 2, b.h + 2, "#ffd582");
        c.R(b.x, b.y, b.w, b.h, "#22333b");
        c.R(b.x + 3, b.y + 2, 8, 8, on ? "#7bd88f" : "#111d23");
        if (on)
          c.R(b.x + 5, b.y + 4, 4, 4, "#0d1a12");
        uiText(c, vy::dev::label(size_t(i), es), b.x + 15, b.y + 3, sel ? "#ffd582" : "#f2e5c5");
        uiText(c, on ? "ON" : "OFF", b.x + b.w - 5, b.y + 3, on ? "#7bd88f" : "#8fa3ad", 2);
      }
      StartupConsole::button(c, rect(13), "all", es ? "TODAS" : "ALL", nav.index == 13);
      StartupConsole::button(c, rect(14), "clear", es ? "BORRAR" : "CLEAR", nav.index == 14);
      StartupConsole::button(c, rect(15), "fortress", es ? "NUEVA F0" : "NEW F0", nav.index == 15);
      StartupConsole::button(c, rect(16), "back", es ? "VOLVER" : "BACK", nav.index == 16);
      return c;
    }
    if (nav.page == Page::Credits)
      return SecondaryUI::credits(es,nav.index);
    else if (nav.page == Page::Changelog)
      return SecondaryUI::changelog(es,changelogScroll);
    else if (nav.page == Page::Controls)
      return SecondaryUI::controls(es);
    else {
      c.R(69, 38, 342, 204, "#101d24");
      c.R(70, 39, 340, 202, "#33454a");
      text(c,
           nav.page == Page::Slots ? (es ? "CARGAR PROTOTIPO" : "LOAD PROTOTYPE")
                                   : (es ? "PORT EN DESARROLLO" : "PORT IN DEVELOPMENT"),
           89, 50, 1, "#f5ad74", false, true);
      if (nav.page == Page::Slots) {
        for (int i = 0; i < 4; i++) {
          auto box = rect(i);
          c.R(box.x, box.y, box.w, box.h, i == nav.index ? "#526b66" : "#24363b");
          std::string s = i == 3 ? "AUTOGUARDADO" : "MANUAL " + std::to_string(i + 1);
          s += exists(i) ? " / OK" : " / ---";
          text(c, s, box.x + 8, box.y + 8, 1, "#f2e5c5", false, true);
        }
        text(c, "ESC: VOLVER / ENTER: CARGAR", 98, 208, 1, "#abdfc7", false, true);
      } else {
        StartupConsole::paragraph(c,pending,88,85,306,10,"#f2e5c5",12);
        text(c, es?"ENTER / ESC: VOLVER":"ENTER / ESC: BACK", 110, 215, 1, "#abdfc7", false, true);
      }
    }
    return c;
  }
  bool portalActive() const { return portal.active; }
  // Comienzo del portal. `outside` debe ser el raster del lienzo visible ANTES de cambiar
  // de pagina (enterGame pasa el menu; F10 pasa title(true)). 1.8.1 cross(): commit() es
  // sincrona; el iris es solo presentacion.
  void portalBegin(bool inward, Canvas outside) {
    portal.begin(presentation.reducedTitle);
    portal.inward = inward;
    portalOutside = std::move(outside);
    portalOverlay.assign(size_t(480) * 270 * 4, 0);
    portalLastTs = -1;
    if (!portalRimTex) { // marco de acero: se rasteriza una sola vez (port de paintSteel)
      auto rim = portal::paintSteel();
      std::vector<unsigned char> pot(size_t(512) * 512 * 4, 0);
      for (int y = 0; y < portal::kFrameH; ++y)
        std::copy(rim.begin() + size_t(y) * portal::kFrameW * 4,
                  rim.begin() + size_t(y + 1) * portal::kFrameW * 4,
                  pot.begin() + size_t(y) * 512 * 4);
      glGenTextures(1, &portalRimTex);
      glBindTexture(GL_TEXTURE_2D, portalRimTex);
      glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
      glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
      glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
      glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
      glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, 512, 512, 0, GL_RGBA, GL_UNSIGNED_BYTE, pot.data());
    }
    if (!portalTex) {
      glGenTextures(1, &portalTex);
      glBindTexture(GL_TEXTURE_2D, portalTex);
      glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
      glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
      glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
      glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
      glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, 512, 512, 0, GL_RGBA, GL_UNSIGNED_BYTE, nullptr);
    }
  }
  // Reloj del portal en render(): dt real del frame, acotado; la verja de audio suena una vez
  // al cruzar el punto medio (1.8.1 update()). Al completar, el portal de salida publica el
  // titulo (la entrada ya estaba comprometida al empezar).
  void portalTick(double now) {
    if (!portal.active) { portalLastTs = -1; return; }
    double dt = portalLastTs < 0 ? 0 : now - portalLastTs;
    portalLastTs = now;
    if (!std::isfinite(dt) || dt < 0) dt = 0;
    if (dt > .1) dt = .1;
    portal.tickFrame();
    bool keep = portal.update(dt, [this] { return audio.play("portalLatch", .24); });
    if (!keep) {
      std::cout << "PORTAL_243 transition=" << (portal.inward ? "inward" : "outward")
                << " reduced=" << (portal.reduced ? 1 : 0) << " frames=" << portal.frames
                << " sound=" << portal.sound << '\n';
      if (!portal.inward) {
        refreshSaves();
        change(Page::Title);
      }
    }
  }
  // Dibuja la cubierta SOBRE el mundo ya compuesto en el backbuffer (1.8.1 drawPortal):
  // fuera opaco salvo el triangulo interior, marco de acero escalado k=r/196.
  void drawPortal(Painter &ink) {
    const double t = portal.inward ? portal.t() : 1.0 - portal.t();
    ink.end();
    if (t >= 1.0) return; // dentro solo: el mundo ya esta en el backbuffer (1.8.1 t>=1)
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    if (t < 1.0) { // cutout: fuera opaco, hueco triangular transparente
      const auto &src = portalOutside.r.data;
      const size_t n = size_t(480) * 270;
      std::copy(src.begin(), src.end(), portalOverlay.begin());
      const double hole = portal::holeTriangle(480, 270, t).r; // radio exterior del hueco
      const double hh = hole * (portal::kBore + .010);
      const double yTop = 135.0 - hh, yBot = 135.0 + hh / 2.0;
      const int y0 = std::max(0, int(std::floor(yTop))), y1 = std::min(269, int(std::ceil(yBot)));
      for (size_t i = 0; i < n; ++i) portalOverlay[i * 4 + 3] = 255; // fuera siempre opaco
      for (int y = y0; y <= y1; ++y) {
        const double py = y + .5;
        if (py < yTop || py > yBot) continue;
        const double s = (py - yTop) / (yBot - yTop);
        const double xL = 240.0 - portal::kRoot3 * hh / 2.0 * s, xR = 240.0 + portal::kRoot3 * hh / 2.0 * s;
        const int x0 = std::max(0, int(std::floor(xL))), x1 = std::min(479, int(std::ceil(xR)));
        for (int x = x0; x <= x1; ++x) {
          if (x + .5 >= xL && x + .5 <= xR) portalOverlay[(size_t(y) * 480 + x) * 4 + 3] = 0;
        }
      }
      glBindTexture(GL_TEXTURE_2D, portalTex);
      glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, 480, 270, GL_RGBA, GL_UNSIGNED_BYTE, portalOverlay.data());
      ink.textureQuad(portalTex, 512, 512, 0, 0, 480, 270, 0, 0, 480, 270);
    }
    if (t > 0.0) { // marco de acero (static art) escalado por k
      const double k = portal::holeRadius(480, 270, t) / portal::kRadius;
      if (k > .001)
        ink.textureQuad(portalRimTex, 512, 512, 0, 0, portal::kFrameW, portal::kFrameH,
                        240.0 - portal::kCenterX * k, 135.0 - portal::kCenterY * k,
                        portal::kFrameW * k, portal::kFrameH * k);
    }
  }

  void drawCanvas(Painter &ink, const Canvas &c) {
    ink.end();
    ink.selectTexture(texture);
    glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, 480, 270, GL_RGBA, GL_UNSIGNED_BYTE, c.r.data.data());
    ink.textureQuad(texture, 512, 512, 0, 0, 480, 270, 0, 0, 480, 270);
    ink.end();
  }
  void draw(Painter &ink) {
    drawCanvas(ink, render());
  }
  void drawSettings(Painter &ink, const Config &cfg) {
    drawCanvas(ink, settingsUI.render(cfg, nav.opening.muted, nav.es(), presentation.reducedTitle,&graphics214,&render215));
  }
  void destroy(Painter &ink) {
    audio.close();
    pads.close();
    ink.end();
    if (texture)
      glDeleteTextures(1, &texture);
    texture = 0;
    if (portalTex)
      glDeleteTextures(1, &portalTex);
    portalTex = 0;
    if (portalRimTex)
      glDeleteTextures(1, &portalRimTex);
    portalRimTex = 0;
  }
};
} // namespace vy::startup

#pragma once
#include "pc_controls.hpp"
#include <SDL.h>
#include <vector>
namespace vy::pc {
// Sole owner of mapped SDL controllers. A raw joystick with no SDL mapping is not guessed.
struct Devices {
  std::vector<SDL_GameController *> handles;
  SDL_JoystickID preferred = -1;
  bool initialized = false;
  Devices() = default;
  Devices(const Devices &) = delete;
  Devices &operator=(const Devices &) = delete;
  ~Devices() {
    close();
  }
  static SDL_JoystickID id(SDL_GameController *c) {
    return SDL_JoystickInstanceID(SDL_GameControllerGetJoystick(c));
  }
  void add(int index) {
    if (!SDL_IsGameController(index))
      return;
    auto instance = SDL_JoystickGetDeviceInstanceID(index);
    for (auto *c : handles)
      if (id(c) == instance)
        return;
    if (auto *c = SDL_GameControllerOpen(index)) {
      handles.push_back(c);
      preferred = id(c);
    }
  }
  void init() {
    if (initialized)
      return;
    if (!(SDL_WasInit(SDL_INIT_GAMECONTROLLER) & SDL_INIT_GAMECONTROLLER))
      return;
    initialized = true;
    for (int i = 0; i < SDL_NumJoysticks(); ++i)
      add(i);
  }
  void remove(SDL_JoystickID instance) {
    for (auto it = handles.begin(); it != handles.end();) {
      if (id(*it) == instance) {
        SDL_GameControllerClose(*it);
        it = handles.erase(it);
      } else
        ++it;
    }
    if (preferred == instance)
      preferred = -1;
  }
  void event(const SDL_Event &e) {
    init();
    if (e.type == SDL_CONTROLLERDEVICEADDED)
      add(e.cdevice.which);
    else if (e.type == SDL_CONTROLLERDEVICEREMOVED)
      remove(e.cdevice.which);
  }
  Snapshot read() {
    init();
    for (size_t i = 0; i < handles.size();)
      if (!SDL_GameControllerGetAttached(handles[i]))
        remove(id(handles[i]));
      else
        ++i;
    Snapshot p;
    SDL_GameController *c = nullptr;
    for (auto *h : handles)
      if (id(h) == preferred)
        c = h;
    if (!c && !handles.empty())
      c = handles[0];
    if (!c)
      return p;
    p.device = id(c);
    constexpr SDL_GameControllerButton map[17] = {SDL_CONTROLLER_BUTTON_A,
                                                  SDL_CONTROLLER_BUTTON_B,
                                                  SDL_CONTROLLER_BUTTON_X,
                                                  SDL_CONTROLLER_BUTTON_Y,
                                                  SDL_CONTROLLER_BUTTON_LEFTSHOULDER,
                                                  SDL_CONTROLLER_BUTTON_RIGHTSHOULDER,
                                                  SDL_CONTROLLER_BUTTON_INVALID,
                                                  SDL_CONTROLLER_BUTTON_INVALID,
                                                  SDL_CONTROLLER_BUTTON_BACK,
                                                  SDL_CONTROLLER_BUTTON_START,
                                                  SDL_CONTROLLER_BUTTON_LEFTSTICK,
                                                  SDL_CONTROLLER_BUTTON_RIGHTSTICK,
                                                  SDL_CONTROLLER_BUTTON_DPAD_UP,
                                                  SDL_CONTROLLER_BUTTON_DPAD_DOWN,
                                                  SDL_CONTROLLER_BUTTON_DPAD_LEFT,
                                                  SDL_CONTROLLER_BUTTON_DPAD_RIGHT,
                                                  SDL_CONTROLLER_BUTTON_GUIDE};
    for (int i = 0; i < 17; ++i)
      if (map[i] != SDL_CONTROLLER_BUTTON_INVALID)
        p.buttons[i] = SDL_GameControllerGetButton(c, map[i]);
    p.buttons[6] = SDL_GameControllerGetAxis(c, SDL_CONTROLLER_AXIS_TRIGGERLEFT) / 32767. > .55;
    p.buttons[7] = SDL_GameControllerGetAxis(c, SDL_CONTROLLER_AXIS_TRIGGERRIGHT) / 32767. > .55;
    for (int i = 0; i < 4; ++i)
      p.axes[i] =
          std::clamp(SDL_GameControllerGetAxis(c, SDL_GameControllerAxis(i)) / 32767., -1., 1.);
    return p;
  }
  void close() {
    for (auto *c : handles)
      SDL_GameControllerClose(c);
    handles.clear();
    preferred = -1;
    initialized = false;
  }
};
} // namespace vy::pc

#pragma once
#include "cave_relief_renderer.hpp"
namespace vy::relief {
//274 Ítem 4: sesión del relieve de cueva fuera de main.cpp. Agrupa el campo
//procedural (relief::Field, CPU), el renderer GL del atlas compartido
//(relief::Renderer) y la construcción del ojo de la lámpara. main.cpp solo
//pasa estado ya calculado (mundo/crust/biomas, pasajero, área de luz) y
//confirma la sesión preparada con un move, como hacía con relief::Field.
struct Session {
  Field field;
  Renderer renderer;
  void build(const World &p, const std::vector<float> &crust,
             const std::vector<generation::Biome> &biomes, bool allow) {
    field.build(p, crust, biomes, allow);
  }
  template <class Painter>
  void attach(Painter &ink, const std::filesystem::path &file) {
    renderer.init(ink, file);
  }
  // Mismo ojo que reliefEye() histórico: solo con relieve activo y en cueva.
  std::optional<Eye> eyeFor(double x, double y, double h, bool lamp, int facing,
                            bool cave) const {
    if (!field.enabled || !cave)
      return std::nullopt;
    return Eye{x, y - h * .67, lamp, facing};
  }
  template <class Painter>
  void draw(Painter &ink, const World &w, const std::optional<Eye> &eye, double cx,
            double cy, double width, double height) {
    renderer.draw(ink, field, w, eye, cx, cy, width, height);
  }
  template <class Painter> void destroy(Painter &ink) { renderer.destroy(ink); }
  bool enabled() const { return field.enabled; }
  size_t count() const { return field.count; }
  int draws() const { return renderer.draws; }
  int uploads() const { return renderer.uploads; }
};
} // namespace vy::relief

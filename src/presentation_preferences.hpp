#pragma once
#include "state.hpp"
namespace vy::startup {
// PC-only title presentation preference. Never part of a save slot or Opening.
struct PresentationPreferences {
  bool reducedTitle = false;
  void load(const std::filesystem::path &path) {
    reducedTitle = false;
    std::ifstream in(path);
    std::string line;
    while (std::getline(in, line)) {
      std::istringstream row(line);
      std::string key, value, extra;
      if ((row >> key >> value) && !(row >> extra) && key == "reduced_title")
        reducedTitle = value == "1";
    }
  }
  void save(const std::filesystem::path &path) const {
    atomicWrite(path, std::string("reduced_title ") + (reducedTitle ? "1\n" : "0\n"));
  }
};
} // namespace vy::startup

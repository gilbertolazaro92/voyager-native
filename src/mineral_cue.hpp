#pragma once
// 1.8.1 mineralCue (world.js, tag v1.8.1): differentiated mining cues per tile/item.
// Extracted from action_sound.hpp so CPU-only contract tests can exercise the table
// without pulling in the template-heavy bus machinery.
#include <string>
namespace vy::sound {
// Precedence identical to the reference: iolite > termoxita > vesperita > crystal >
// copper > iron > gold > snow > ice > sand > ash > sandstone > soil > stone.
inline const char *mineralCue(int tile, const std::string &item) {
  return tile == 14 || item == "iolite"     ? "mineIolite"
         : tile == 15 || item == "termoxita" ? "mineThermoxite"
         : tile == 16 || item == "vesperita" ? "mineVesperite"
         : tile == 13 || item == "crystal"   ? "mineCrystal"
         : tile == 10                         ? "mineCopper"
         : tile == 11                         ? "mineIron"
         : tile == 12                         ? "mineGold"
         : tile == 6                          ? "mineSnow"
         : tile == 7                          ? "mineIce"
         : tile == 4                          ? "mineSand"
         : tile == 8                          ? "mineAsh"
         : tile == 5                          ? "mineSandstone"
         : tile == 1 || tile == 2 || item == "dirt" ? "mineSoil"
                                              : "mineStone";
}
} // namespace vy::sound

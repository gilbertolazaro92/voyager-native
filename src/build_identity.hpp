#pragma once
// One source of displayed identity; archive/schema versions are independent.
#define VY_PORT_VERSION "0.129.0"
#define VY_BASE_VERSION "1.7.37"
#define VY_INHERITED_BASE_VERSION "1.6.14"
#define VY_BUILD_TITLE "Voyager Native " VY_PORT_VERSION " - base " VY_BASE_VERSION " (migracion parcial)"
namespace vy::build {inline constexpr const char*version=VY_PORT_VERSION;inline constexpr const char*base=VY_BASE_VERSION;}

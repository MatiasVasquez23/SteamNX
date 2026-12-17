#pragma once
#include "autorun_bridge.hpp"
#include "compat.hpp"
#include <cstdint>
#include <string>

namespace steamnx {
namespace profiles {

struct GameProfile {
    const char* exe_stem;       // Lowercase stem (e.g. "openttd")
    const char* display_name;   // Human-readable name
    Graphics graphics;          // Expected graphics API
    uint32_t est_ram_mb;        // Conservative RAM estimate
    bool prefer_dxvk;           // Recommended d3d=dxvk vs wined3d
    bool known_x64;             // Typically PE32+
    const char* default_args;   // Optional safe launch args
    const char* note;           // Short honest note (no fake FPS)
};

// Returns matching profile for an executable stem (case-insensitive), or nullptr.
const GameProfile* find_profile(const std::string& exe_stem);

// Builds SidecarOptions for a game: uses profile defaults if known, else fallback flags.
autorun::SidecarOptions sidecar_for_game(const std::string& exe_stem,
                                         bool fallback_dxvk,
                                         bool enable_profiler);

}  // namespace profiles
}  // namespace steamnx

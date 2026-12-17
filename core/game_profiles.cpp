#include "game_profiles.hpp"
#include <cctype>

namespace steamnx {
namespace profiles {

namespace {

std::string to_lower_ascii(std::string s) {
    for (char& c : s) {
        c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    }
    return s;
}

const GameProfile kProfiles[] = {
    {
        "openttd",
        "OpenTTD",
        Graphics::Software,
        256,
        false,
        true,
        "",
        "Candidato inicial ligero y libre; usa WineD3D/GDI sin DXVK."
    },
    {
        "quake3",
        "Quake III Arena",
        Graphics::OpenGL,
        256,
        false,
        false,
        "",
        "Renderizado OpenGL; no requiere DXVK."
    },
    {
        "war3",
        "WarCraft III",
        Graphics::OpenGL,
        512,
        false,
        false,
        "-opengl",
        "Suele rendir mejor con OpenGL nativo de Mesa."
    },
    {
        "ftlgame",
        "FTL: Faster Than Light",
        Graphics::OpenGL,
        256,
        false,
        false,
        "",
        "Indie 2D ligero; OpenGL."
    },
    {
        "undertale",
        "UNDERTALE",
        Graphics::DX9,
        256,
        true,
        false,
        "",
        "Indie 2D ligero; probar DXVK o WineD3D."
    },
    {
        "terraria",
        "Terraria",
        Graphics::DX9,
        1024,
        true,
        false,
        "",
        "Depende de .NET/XNA o FNA; validar logs antes de ajustar."
    },
    {
        "stardewvalley",
        "Stardew Valley",
        Graphics::DX9,
        1024,
        true,
        true,
        "",
        "Requiere dependencias Mono/.NET; validar en logs."
    }
};

}  // namespace

const GameProfile* find_profile(const std::string& exe_stem) {
    std::string key = to_lower_ascii(exe_stem);
    for (const auto& p : kProfiles) {
        if (key == p.exe_stem) return &p;
    }
    return nullptr;
}

autorun::SidecarOptions sidecar_for_game(const std::string& exe_stem,
                                         bool fallback_dxvk,
                                         bool enable_profiler) {
    autorun::SidecarOptions opts;
    opts.verbose = false;
    opts.profile = enable_profiler;
    const GameProfile* p = find_profile(exe_stem);
    if (p) {
        opts.use_dxvk = p->prefer_dxvk;
        if (p->default_args && p->default_args[0] != '\0') {
            opts.args = p->default_args;
        }
    } else {
        opts.use_dxvk = fallback_dxvk;
    }
    return opts;
}

}  // namespace profiles
}  // namespace steamnx

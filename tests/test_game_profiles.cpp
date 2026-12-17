#include "../core/game_profiles.hpp"
#include <cassert>
#include <iostream>

using namespace steamnx::profiles;

int main() {
    const GameProfile* ottd = find_profile("OpenTTD");
    assert(ottd != nullptr);
    assert(ottd->prefer_dxvk == false);
    assert(ottd->est_ram_mb <= 512);

    const GameProfile* w3 = find_profile("WAR3");
    assert(w3 != nullptr);
    assert(std::string(w3->default_args) == "-opengl");

    const GameProfile* unknown = find_profile("mi_juego_raro");
    assert(unknown == nullptr);

    auto o_opts = sidecar_for_game("openttd", true, false);
    assert(o_opts.use_dxvk == false);
    assert(o_opts.verbose == false);
    assert(o_opts.profile == false);

    auto u_opts = sidecar_for_game("mi_juego_raro", true, true);
    assert(u_opts.use_dxvk == true);
    assert(u_opts.profile == true);

    std::cout << "PASS: all game_profiles assertions\n";
    return 0;
}

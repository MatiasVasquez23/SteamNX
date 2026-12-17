#include <switch.h>
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>
#include "../core/compat.hpp"
#include "../core/autorun_bridge.hpp"
#include "../core/game_profiles.hpp"
// SteamNX 0.8.1: Integracion unificada por handoff con Autorun (wine-nx-runtime.nro)
// Escanea drive_c, inspecciona cabeceras PE32/PE32+, aplica perfiles conocidos
// (.wine-nx.txt / .args.txt sin sobrescribir cambios manuales) y muestra logs.
// NO ejecuta juegos x86/x64 en proceso ni implementa login/descarga de Steam todavia.

static const char* kAutorunBase = "sdmc:/switch/wine";
static const char* kDriveC = "sdmc:/switch/wine/drive_c";
static const char* kLogsDir = "sdmc:/switch/wine/logs";
static const char* kSettingsPath = "sdmc:/switch/SteamNX/performance.cfg";

static const char* kTabs[] = {"Inicio", "Biblioteca", "Compatibilidad", "Logs", "Acerca de"};
static const int kTabCount = 5;

static int tab = 0;
static int selected = 0;
static bool running = true;
static int performance_mode = 0;  // 0: 720p/60 objetivo, 1: 720p/30 fallback
static bool use_dxvk_default = true;
static bool enable_profiler = false;

static steamnx::autorun::RuntimeStatus runtime_status;
static std::vector<steamnx::autorun::GameEntry> games;
static std::string status_banner;

static void load_profile() {
    FILE* f = std::fopen(kSettingsPath, "rb");
    if (!f) return;
    int v = -1;
    if (std::fscanf(f, "%d", &v) == 1 && v >= 0 && v <= 1) performance_mode = v;
    int dx = -1;
    if (std::fscanf(f, "%d", &dx) == 1 && dx >= 0 && dx <= 1) use_dxvk_default = (dx == 1);
    int pf = -1;
    if (std::fscanf(f, "%d", &pf) == 1 && pf >= 0 && pf <= 1) enable_profiler = (pf == 1);
    std::fclose(f);
}

static bool save_profile() {
    FILE* f = std::fopen(kSettingsPath, "wb");
    if (!f) return false;
    bool ok = std::fprintf(f, "%d\n%d\n%d\n",
                           performance_mode,
                           use_dxvk_default ? 1 : 0,
                           enable_profiler ? 1 : 0) > 0;
    if (std::fclose(f) != 0) ok = false;
    return ok;
}

static void refresh_state() {
    runtime_status = steamnx::autorun::probe_installation(kAutorunBase);
    if (runtime_status.drive_c_found) {
        games = steamnx::autorun::scan_games(kDriveC, 3, 64);
    } else {
        games.clear();
    }
    if (selected >= static_cast<int>(games.size())) selected = 0;
}

static bool launch_autorun() {
    if (!runtime_status.runtime_nro_found || !envHasNextLoad()) return false;
    Result rc = envSetNextLoad(runtime_status.runtime_nro_path.c_str(), NULL);
    if (R_FAILED(rc)) return false;
    running = false;
    return true;
}

static void draw_header() {
    consoleClear();
    printf("==================================================\n");
    printf(" SteamNX 0.8.1 | Switch V2 | Autorun bridge\n");
    printf("==================================================\n\n");
    for (int i = 0; i < kTabCount; ++i) {
        printf("%s %s   ", i == tab ? ">" : " ", kTabs[i]);
    }
    printf("\n--------------------------------------------------\n");
}

static void draw() {
    draw_header();

    switch (tab) {
        case 0: {
            printf("Motor Autorun: %s\n",
                   runtime_status.runtime_nro_found ? "DETECTADO" : "NO ENCONTRADO");
            if (runtime_status.runtime_nro_found) {
                printf("Ruta: %s\n", runtime_status.runtime_nro_path.c_str());
            } else {
                printf("Falta sdmc:/switch/wine/wine-nx-runtime.nro\n");
            }
            printf("drive_c: %s | horizon-dlls: %s\n",
                   runtime_status.drive_c_found ? "OK" : "NO",
                   runtime_status.horizon_dlls_found ? "OK" : "NO");
            printf("Componentes iniciales: %s\n",
                   runtime_status.components_ready ? "OK" : "PENDIENTE");
            printf("Ejecutables .exe en drive_c: %zu\n", games.size());
            printf("NextLoad ABI: %s\n\n", envHasNextLoad() ? "DISPONIBLE" : "NO");

            printf("Perfil: 720p / %d FPS objetivo | %s | Profiler: %s\n\n",
                   performance_mode ? 30 : 60,
                   use_dxvk_default ? "DXVK" : "WineD3D",
                   enable_profiler ? "ON" : "OFF");

            printf("A: alternar 60/30 FPS   X: alternar DXVK/WineD3D\n");
            printf("Y: abrir Autorun        L/R: reescanear SD\n");
            printf("Cuenta Steam: no vinculada (pendiente).\n");
            break;
        }
        case 1: {
            printf("Biblioteca local (sdmc:/switch/wine/drive_c)\n");
            printf("Cuenta Steam no vinculada; solo se listan .exe reales.\n\n");
            if (games.empty()) {
                printf("No se encontraron ejecutables Windows validos.\n");
                printf("Copia tu juego (ej: OpenTTD) en:\n");
                printf("  sdmc:/switch/wine/drive_c/<juego>/\n");
                printf("y pulsa L o R para reescanear.\n");
            } else {
                int start = 0;
                if (selected >= 10) start = selected - 9;
                int end = static_cast<int>(games.size());
                if (end > start + 10) end = start + 10;
                for (int i = start; i < end; ++i) {
                    const auto& g = games[i];
                    const auto* prof = steamnx::profiles::find_profile(g.stem);
                    const char* label = prof ? prof->display_name : g.name.c_str();
                    printf("%s %-20.20s [%-5s] %s %s\n",
                           i == selected ? ">" : " ",
                           label,
                           steamnx::autorun::arch_label(g.pe.arch),
                           g.has_sidecar ? "CFG" : "---",
                           prof ? "PRF" : "   ");
                }
                printf("\nA: aplicar/verificar perfil .wine-nx.txt\n");
                printf("Y: abrir Autorun (para ejecutar el juego)\n");
                printf("X: alternar profiler para nuevos perfiles\n");
            }
            break;
        }
        case 2: {
            printf("Diagnostico de compatibilidad:\n\n");
            steamnx::Device dev;
            dev.ram_mb = 4096;
            dev.native_arm = true;
            dev.linux_runtime = runtime_status.ready();
            dev.wine = runtime_status.runtime_nro_found;
            dev.box64 = runtime_status.runtime_nro_found;
            dev.dxvk = runtime_status.horizon_dlls_found && use_dxvk_default;

            if (!games.empty() && selected < static_cast<int>(games.size())) {
                const auto& g = games[selected];
                const auto* prof = steamnx::profiles::find_profile(g.stem);
                bool is_x64 = (g.pe.arch == steamnx::autorun::Arch::X64);
                steamnx::Graphics gfx = prof
                    ? prof->graphics
                    : (use_dxvk_default ? steamnx::Graphics::DX9 : steamnx::Graphics::Software);
                uint32_t est_ram = prof ? prof->est_ram_mb : 512;
                steamnx::Game test = {prof ? prof->display_name : g.name,
                                      steamnx::Platform::Windows,
                                      gfx,
                                      est_ram,
                                      false,
                                      false,
                                      is_x64};
                auto r = steamnx::evaluate(test, dev);
                printf("Seleccionado: %s (%s / %s)\n",
                       test.name.c_str(),
                       steamnx::autorun::arch_label(g.pe.arch),
                       steamnx::autorun::pe_format_label(g.pe.format));
                if (prof) {
                    printf("Perfil conocido: %s\n", prof->note);
                }
                printf("Ruta: %s | Estado: %s\n", r.route.c_str(), r.attempt ? "Intentable" : "Bloqueado");
                for (const auto& b : r.blockers) printf(" - %s\n", b.c_str());
                for (const auto& s : r.suggestions) printf(" * %s\n", s.c_str());
            } else {
                steamnx::Game test = {"OpenTTD (ejemplo)", steamnx::Platform::Windows, steamnx::Graphics::Software, 256, false, false, true};
                auto r = steamnx::evaluate(test, dev);
                printf("Ejemplo ligero: %s | %s\n", r.route.c_str(), r.attempt ? "Intentable" : "Bloqueado");
                for (const auto& b : r.blockers) printf(" - %s\n", b.c_str());
            }

            if (!runtime_status.missing.empty()) {
                printf("\nFaltantes detectados en Autorun:\n");
                for (const auto& m : runtime_status.missing) printf(" - %s\n", m.c_str());
            }
            break;
        }
        case 3: {
            std::string log_path = std::string(kLogsDir) + "/autorun_runtime.log";
            printf("Ultimas lineas de autorun_runtime.log:\n\n");
            auto lines = steamnx::autorun::read_log_tail(log_path, 12, 48);
            if (lines.empty()) {
                printf("(Sin registro disponible en %s)\n", log_path.c_str());
            } else {
                for (const auto& ln : lines) printf("%s\n", ln.c_str());
            }
            break;
        }
        case 4: {
            printf("SteamNX 0.8.1 - prototipo independiente\n");
            printf("No afiliado a Valve ni a Nintendo.\n\n");
            printf("Implementado:\n");
            printf("- Deteccion de Autorun y componentes en SD.\n");
            printf("- Escaner PE32/PE32+ y perfiles conocidos.\n");
            printf("- Generacion de .wine-nx.txt y lectura de logs.\n");
            printf("- Transferencia segura via envSetNextLoad.\n\n");
            printf("Pendiente:\n");
            printf("- Steam OpenID/descarga y ejecucion en proceso.\n");
            printf("- Actualizador automatico verificado.\n");
            break;
        }
    }

    if (!status_banner.empty()) {
        printf("\n>> %s\n", status_banner.c_str());
    }
    printf("\nIZQ/DER: pestana | ARR/ABA: mover | B/+: salir\n");
    consoleUpdate(NULL);
}

int main(int argc, char** argv) {
    (void)argc;
    (void)argv;
    consoleInit(NULL);
    padConfigureInput(1, HidNpadStyleSet_NpadStandard);
    PadState pad;
    padInitializeDefault(&pad);

    load_profile();
    refresh_state();
    draw();

    while (appletMainLoop() && running) {
        padUpdate(&pad);
        u64 k = padGetButtonsDown(&pad);

        if (k & (HidNpadButton_Plus | HidNpadButton_B)) {
            running = false;
            continue;
        }
        if (k & HidNpadButton_Right) {
            tab = (tab + 1) % kTabCount;
            status_banner.clear();
            draw();
        }
        if (k & HidNpadButton_Left) {
            tab = (tab + kTabCount - 1) % kTabCount;
            status_banner.clear();
            draw();
        }
        if (k & (HidNpadButton_L | HidNpadButton_R)) {
            refresh_state();
            status_banner = "SD reescaneada.";
            draw();
        }

        if (tab == 0) {
            if (k & HidNpadButton_A) {
                performance_mode = 1 - performance_mode;
                status_banner = save_profile() ? "Perfil guardado." : "Perfil en memoria (sin SD).";
                draw();
            } else if (k & HidNpadButton_X) {
                use_dxvk_default = !use_dxvk_default;
                status_banner = save_profile() ? "Backend grafico guardado." : "Cambio en memoria.";
                draw();
            } else if (k & HidNpadButton_Y) {
                if (!launch_autorun()) {
                    status_banner = "No se pudo iniciar Autorun (revisa NRO y HBMenu).";
                    draw();
                }
            }
        } else if (tab == 1 && !games.empty()) {
            if (k & HidNpadButton_Down) {
                selected = (selected + 1) % static_cast<int>(games.size());
                status_banner.clear();
                draw();
            } else if (k & HidNpadButton_Up) {
                selected = (selected + static_cast<int>(games.size()) - 1) % static_cast<int>(games.size());
                status_banner.clear();
                draw();
            } else if (k & HidNpadButton_X) {
                enable_profiler = !enable_profiler;
                save_profile();
                status_banner = enable_profiler ? "Profiler activado para nuevos perfiles." : "Profiler desactivado.";
                draw();
            } else if (k & HidNpadButton_A) {
                const auto& g = games[selected];
                auto opts = steamnx::profiles::sidecar_for_game(g.stem, use_dxvk_default, enable_profiler);
                if (steamnx::autorun::write_sidecar(g.exe_path, opts, false)) {
                    games[selected].has_sidecar = true;
                    const auto* prof = steamnx::profiles::find_profile(g.stem);
                    status_banner = prof
                        ? "Perfil optimizado .wine-nx.txt listo."
                        : "Perfil .wine-nx.txt listo.";
                } else {
                    status_banner = "Error al escribir perfil .wine-nx.txt.";
                }
                draw();
            } else if (k & HidNpadButton_Y) {
                if (!launch_autorun()) {
                    status_banner = "No se pudo iniciar Autorun.";
                    draw();
                }
            }
        }

        svcSleepThread(16000000);
    }

    consoleExit(NULL);
    return 0;
}

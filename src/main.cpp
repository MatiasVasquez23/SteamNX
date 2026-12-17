#include <switch.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "compat.hpp"

// SteamNX prototype: honest offline UI, not a Steam client or x86 runtime.
static const char* tabs[] = {"Inicio", "Biblioteca", "Compatibilidad", "Actualizaciones", "Acerca de"};
static int tab = 0;
static int selected = 0;
static bool running = true;
static const char* demos[] = {"Demo ARM64 (pendiente)", "Steam OpenID (pendiente)", "Descarga Steam (pendiente)"};

static void draw() {
    consoleClear();
    printf("========================================\n");
    printf(" SteamNX | prototipo 0.1.0 | Switch V2\n");
    printf("========================================\n\n");
    for (int i=0;i<5;i++) printf("%s %s\n", i==tab?">":" ", tabs[i]);
    printf("\n----------------------------------------\n");
    switch(tab) {
        case 0:
            printf("Biblioteca Steam en Switch: objetivo.\n");
            printf("Este prototipo NO ejecuta juegos PC.\n");
            printf("Sin streaming ni nube.\n");
            break;
        case 1:
            printf("No hay cuenta Steam vinculada.\n");
            printf("No se muestran juegos inventados.\n");
            for (int i=0;i<3;i++) printf("%s %s\n", selected==i?">":" ", demos[i]);
            printf("A: ver estado del componente\n");
            break;
        case 2:
            printf("Diagnostico del motor:\n");
            {
                steamnx::Device d;
                d.native_arm = true;
                steamnx::Game test = {"Prueba Windows x64", steamnx::Platform::Windows, steamnx::Graphics::DX9, 512, false, false, true};
                auto result = steamnx::evaluate(test, d);
                printf("Windows x64: %s\n", result.attempt ? "Intentable" : "Bloqueado");
                for (auto &b : result.blockers) printf("- %s\n", b.c_str());
            }
            break;
        case 3:
            printf("Version instalada: 0.1.0\n");
            printf("Actualizacion automatica: pendiente.\n");
            printf("Nunca instalar codigo sin verificar.\n");
            break;
        case 4:
            printf("SteamNX, prototipo independiente.\n");
            printf("No afiliado a Valve ni Nintendo.\n");
            printf("Codigo fuente incluido.\n");
            break;
    }
    printf("\nIZQ/DER: seccion | ARR/ABA: opcion\n");
    printf("B o +: salir | A: detalles\n");
    consoleUpdate(NULL);
}

int main(int argc, char** argv) {
    consoleInit(NULL);
    padConfigureInput(1, HidNpadStyleSet_NpadStandard);
    PadState pad;
    padInitializeDefault(&pad);
    draw();
    while (appletMainLoop() && running) {
        padUpdate(&pad);
        u64 k = padGetButtonsDown(&pad);
        if (k & (HidNpadButton_Plus | HidNpadButton_B)) running = false;
        if (k & HidNpadButton_Right) { tab=(tab+1)%5; selected=0; draw(); }
        if (k & HidNpadButton_Left) { tab=(tab+4)%5; selected=0; draw(); }
        if (tab==1 && (k & HidNpadButton_Down)) { selected=(selected+1)%3; draw(); }
        if (tab==1 && (k & HidNpadButton_Up)) { selected=(selected+2)%3; draw(); }
        if (tab==1 && (k & HidNpadButton_A)) {
            consoleClear(); printf("%s\n\nAun no implementado.\n\nPulsa IZQ/DER para continuar.\n", demos[selected]); consoleUpdate(NULL);
        }
        svcSleepThread(16000000);
    }
    consoleExit(NULL);
    return 0;
}

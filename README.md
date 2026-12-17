# SteamNX 0.1.0 - prototipo real de homebrew

Proyecto experimental e independiente para Nintendo Switch V2 con homebrew.

## Estado comprobable
- Implementado: interfaz de consola en espanol con cinco secciones y navegacion Joy-Con; codigo C++ y Makefile para generar `.nro`.
- NO implementado: autenticacion Steam, consulta de biblioteca, descarga de juegos, traduccion x86/Windows, lanzamiento de juegos PC, actualizador automatico.
- NO compilado ni probado en una Switch real en este entorno. Requiere devkitPro y una consola de pruebas.

## Compilacion
1. Instalar devkitPro y grupo `switch-dev` siguiendo su documentacion.
2. Configurar `DEVKITPRO` y toolchain.
3. Ejecutar `make` en la raiz del proyecto.
4. Copiar `steamnx.nro` a `sd:/switch/steamnx/steamnx.nro` y abrir desde Homebrew Menu en un entorno homebrew existente.
5. Usar izquierda/derecha para secciones, arriba/abajo para opciones, B/+ para salir.

No modificar particiones ni firmware para esta prueba. Mantener respaldos de microSD y NAND. El modo applet tiene menos memoria disponible que el modo aplicacion.

## Arquitectura prevista
- **Frontend**: libnx + deko3d para interfaz grafica de mando.
- **Identidad**: OpenID de Steam con callback HTTPS en backend propio; nunca solicitar ni guardar contrasenas Steam en la consola.
- **Catalogo**: Steam Web API para metadatos permitidos y visibilidad de biblioteca; distinguir juegos poseidos, descargables y compatibles.
- **Instalador**: implementar solo por vias autorizadas; OpenID NO da permisos de descarga de depots.
- **Motor**: investigacion independiente de traduccion x86_64 ARM64, capa Win32, graficos, audio, controles, filesystem, Steamworks/DRM. Box64 y Wine requieren Linux; no son plug-ins directos de Horizon OS.
- **Actualizaciones**: manifest HTTPS firmado, comprobacion de version, SHA-256, instalacion atomica con rollback y confirmacion del usuario. No implementado aun.

## Criterios de avance
1. Compilar NRO y validar controles en hardware.
2. Implementar UI grafica y cliente HTTP seguro.
3. Probar OpenID y biblioteca en un backend de prueba.
4. Verificar mecanismo legal de descarga por plataforma y titularidad.
5. Ejecutar primero una prueba ARM64 nativa, luego un binario x86_64 simple, luego graficos y finalmente un juego ligero. No prometer compatibilidad universal.

## Fuentes
- https://homebrew.guide/homebrew_dev/app_dev.html
- https://github.com/switchbrew/libnx
- https://steamcommunity.com/dev/docs/services/openID
- https://partner.steamgames.com/doc/features/auth
- https://github.com/ptitSeb/box64
- https://wiki.switchroot.org/wiki/linux/l4t-ubuntu-noble-installation-guide

## Version 0.2.0 host simulation
Portable C++ compatibility decision engine is now included in `core/`. Run `make -f Makefile.host test` on Linux with g++ to build and test it. See `docs/TEST_REPORT.md`. The simulator uses synthetic workloads and does NOT run games or emulate Switch GPU. This is a separate host test harness, not an integrated NRO runtime.

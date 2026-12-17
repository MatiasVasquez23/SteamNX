# Plan de entregas y puertas tecnicas

| Etapa | Entregable | Criterio de aceptacion |
|---|---|---|
| 0 (actual) | Fuente NRO y navegacion textual | Compila y abre en Switch real (pendiente de prueba) |
| 1 | UI grafica Big Picture original | 720p, Joy-Con, biblioteca demo sin credenciales |
| 2 | Steam OpenID y catalogo | Autenticacion externa segura y biblioteca real visible |
| 3 | Descarga autorizada | Un juego de prueba descargado sin saltarse licencias |
| 4 | Traductor ARM64 | Binario x86_64 de prueba ejecutado localmente en Horizon |
| 5 | Win32/graficos | Un juego ligero verificado, con FPS y errores registrados |
| 6 | Perfil automatico | Seleccion de configuracion sin parche manual por titulo |
| 7 | Actualizaciones | Manifest firmado, rollback, instalacion segura |

Riesgo principal: ejecutar Windows x86 en Horizon OS. No hay prueba de viabilidad para un motor general en este proyecto. La alternativa Switchroot Linux es laboratorio opcional, no requisito del producto final.

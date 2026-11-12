# Changelog

Todos los cambios relevantes del proyecto se documentan en este archivo.

El formato sigue [Keep a Changelog](https://keepachangelog.com/es-ES/1.1.0/)
y el proyecto usa [Semantic Versioning](https://semver.org/lang/es/).
Ver `docs/CONVENCIONES.md`.

## [Sin publicar]

### Añadido
- Prototipo de servidor HTTP para el Mac que responde «hola» en el puerto 8080 (`proto/`).

## [0.1.0] - 2026-11-12

### Añadido
- Contexto del proyecto para Claude (`CLAUDE.md`) y `compose.yaml` para compilar con la imagen pspdev.
- Convenciones de commits, ramas, versionado, tags y changelog (`docs/CONVENCIONES.md`).
- Hook `commit-msg` que valida el formato Conventional Commits.
- Hola mundo en la pantalla de la PSP y salida con HOME (`src/main.c`).
- Compilación con PSPSDK en Docker; las salidas van a `build/` (`Makefile`).
- Soporte de clangd en nvim y VSCode con las cabeceras del SDK (`make sdk-headers`).

# PSP HTTPD

Servidor HTTP en C para PSP (PSPSDK) que permite listar, descargar y subir ISOs
desde un navegador por WiFi, sin cliente FTP.

## Restricciones
- Solo HTTP accesible desde navegador. FTP descartado.
- Hardware: PSP real con CFW 6.61 PRO-C Infinity. PPSSPP para pruebas sin red.
- PSP-HTTPD existente falla en CFW moderno (error 8002013C); no se reutiliza.
- Base de red: inicialización de PSP-FTPD (revisar su licencia antes de copiar código;
  el repo es MIT, así que si PSP-FTPD es GPL solo se usa como referencia, sin copiar).

## Entorno
- Mac M2. Edición en VSCode, Git en el Mac.
- Repo en `~/dev/PSP-HTTPD` (fuera de iCloud para evitar problemas con Docker y `.git`).
- Compilación en contenedor: `docker compose run --rm psp make`
  (imagen ghcr.io/pspdev/pspdev:latest, carpeta montada en /src).

## Estructura
- src/ código PSP · proto/ prototipo POSIX para el Mac · www/ HTML/JS servido · docs/ mínima
- build/ salidas de compilación (ignorada). El EBOOT queda en `build/PSP/GAME/PSPHTTPD/EBOOT.PBP`:
  se copia `build/PSP` a la raíz de la Memory Stick.
- .pspsdk/ cabeceras del SDK para clangd (ignorada; `make sdk-headers`).

## Plan (MVP)
1. Toolchain + hello world (PPSSPP y PSP real)
2. WiFi + socket que responde "hola"
3. Parsear GET, servir HTML, listar ms0:/ISO
4. Descarga en streaming (sin cargar el archivo entero)
5. Subida: fetch() con body crudo (PUT) desde la página; evitar parser multipart
6. Pruebas con ISOs grandes
Desarrollar primero la lógica en proto/ con sockets POSIX y luego portar a PSPSDK.

## Cómo trabajar conmigo (modo aprendizaje)
- Soy estudiante aprendiendo C desde cero; explica cada trozo antes de seguir.
- Código en bloques pequeños (50-80 líneas).
- El parser de la petición HTTP lo escribo yo; tú guías y revisas.
- Los archivos de código (.c/.h) los escribo yo: tú me pasas el código por el chat,
  explicado, y no lo escribes en el repo. Los archivos de build/config (Makefile,
  compose.yaml, .gitignore, hooks) y la documentación sí puedes crearlos tú.
- Ante un fallo, pregúntame primero mi hipótesis.
- Commit tras cada hito que funcione.
- Los tags y las versiones los hago yo: tú me guías (qué número toca y por qué).
- Cuando me corrijas algo de proceso, cita la regla de `docs/CONVENCIONES.md`.

## Convenciones (resumen; detalle en `docs/CONVENCIONES.md`)
- Commits: Conventional Commits en español, `tipo(ámbito): descripción`.
  Ámbitos: psp, proto, www, build, docs, repo. Validado por `.githooks/commit-msg`
  (activar con `git config core.hooksPath .githooks`).
- Ramas: git-flow. `feature/*` desde develop; nunca commit directo en main; merges `--no-ff`.
- Versionado: SemVer estándar (fase 0.x hasta el MVP = 1.0.0). Tags anotados `vX.Y.Z` solo en main.
- CHANGELOG.md (Keep a Changelog): actualizar `[Sin publicar]` en la misma rama del cambio.

## Notas (Obsidian)
- Vault: Personal. Carpeta: `Proyectos/PSP-HTTPD`.
  Diario: `Proyectos/PSP-HTTPD/Diario PSP-HTTPD.md`. FUERA del repo: no escribas notas en el repo.
- Al cerrar un hito, usa la skill de Obsidian para documentarlo en el vault.

## Aprendizajes
- Los .PBP compilados para kernel 1.50 pueden fallar en CFW moderno sin capa de
  compatibilidad (error 8002013C = librería no encontrada).

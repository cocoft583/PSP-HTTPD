# PSP-HTTPD

Servidor HTTP en C para PSP que permitirá listar, descargar y subir ISOs desde cualquier navegador por WiFi, sin cables ni clientes FTP.

> **Estado: en desarrollo (0.x).** La versión 0.1.0 muestra un hola mundo en la PSP. El servidor se está prototipando en el ordenador y todavía no transfiere archivos. Ver [`CHANGELOG.md`](CHANGELOG.md).

## Por qué

PSP-HTTPD, el servidor web que ya existía para la consola, falla en CFW moderno con el error `8002013C` (librería no encontrada), y las alternativas revisadas usan FTP. Este proyecto es además una forma de aprender C, sockets y PSPSDK sobre hardware real.

## Requisitos

- PSP con CFW (objetivo de pruebas: 6.61 PRO-C Infinity) o el emulador PPSSPP para pruebas sin red
- Docker, para compilar para la PSP
- `make` y un compilador de C, para el prototipo (desarrollado en macOS)

## Compilar para la PSP

```bash
docker compose run --rm psp make
```

Usa la imagen `ghcr.io/pspdev/pspdev`. El resultado queda en `build/PSP/GAME/PSPHTTPD/EBOOT.PBP`.

Para instalarlo, copia la carpeta `build/PSP` a la raíz de la Memory Stick y abre **PSP HTTPD** desde el menú Juego. Se sale con el botón HOME.

## Prototipo en el ordenador

La lógica se desarrolla primero con sockets POSIX y después se porta a la PSP.

```bash
make -C proto run
```

Abre <http://localhost:8080>: responde `hola` y muestra en la terminal la petición recibida.

## Estructura

```
.
├── src/          # Código de la PSP y código HTTP común (http.c, http.h)
├── proto/        # Prototipo POSIX
├── docs/         # Convenciones del proyecto
├── compose.yaml  # Contenedor de compilación
└── Makefile      # Compilación para la PSP
```

`src/http.c` y `src/http.h` se compilan en los dos entornos, así que solo usan C estándar: ni cabeceras `psp*.h` ni sockets.

## Hoja de ruta

- [x] Toolchain y hola mundo
- [ ] WiFi y socket que responde `hola` (hecho en el prototipo, pendiente en la PSP)
- [ ] Parsear `GET`, servir HTML y listar `ms0:/ISO`
- [ ] Descarga en streaming
- [ ] Subida con `PUT` desde la página
- [ ] Pruebas con ISOs grandes (1.0.0)

## Desarrollo

Activa una vez el hook que valida los mensajes de commit:

```bash
git config core.hooksPath .githooks
```

El proyecto usa Conventional Commits en español, git-flow y SemVer. Los detalles están en [`docs/CONVENCIONES.md`](docs/CONVENCIONES.md).

Opcional: `docker compose run --rm psp make sdk-headers` copia las cabeceras del SDK para que el editor las reconozca.

## Licencia

[MIT](LICENSE)

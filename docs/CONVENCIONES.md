# Convenciones del proyecto

Reglas que seguimos para que las decisiones se tomen por norma y no por parecer.
Si algo no está aquí, se discute, se decide y **se añade aquí**.

Índice: [Commits](#1-commits) · [Ramas](#2-ramas-git-flow) ·
[Versionado](#3-versionado-semver) · [Tags](#4-tags) · [Changelog](#5-changelog) ·
[Hook](#6-hook-commit-msg)

---

## 1. Commits

Seguimos [Conventional Commits 1.0](https://www.conventionalcommits.org/es/v1.0.0/).
Descripción **en español**; tipos y ámbitos en inglés/minúsculas.

```
tipo(ámbito): descripción en imperativo, sin punto final

Cuerpo opcional: el PORQUÉ del cambio, no el qué (eso ya lo dice el diff).

BREAKING CHANGE: explicación, si rompe compatibilidad.
```

### Tipos

| Tipo       | Cuándo                                              | ¿Afecta a la versión? |
|------------|-----------------------------------------------------|-----------------------|
| `feat`     | Funcionalidad nueva visible para quien usa el servidor | MINOR              |
| `fix`      | Corrige un fallo                                    | PATCH                 |
| `perf`     | Mejora de rendimiento sin cambiar comportamiento    | PATCH                 |
| `refactor` | Reorganiza código sin cambiar comportamiento        | no                    |
| `docs`     | Solo documentación                                  | no                    |
| `build`    | Makefile, compose.yaml, toolchain                   | no                    |
| `test`     | Pruebas                                             | no                    |
| `style`    | Formato, espacios (sin cambio de lógica)            | no                    |
| `chore`    | Mantenimiento: .gitignore, hooks, versiones         | no                    |
| `revert`   | Deshace un commit anterior                          | según lo deshecho     |

Un `!` tras el tipo/ámbito (`feat(psp)!: ...`) o un pie `BREAKING CHANGE:` marca
un cambio incompatible → MAJOR (ver §3).

### Ámbitos

| Ámbito  | Qué cubre                               |
|---------|-----------------------------------------|
| `psp`   | `src/`: código que corre en la PSP      |
| `proto` | `proto/`: prototipo POSIX en el Mac     |
| `www`   | `www/`: HTML/JS servido                 |
| `build` | Makefile, compose.yaml                  |
| `docs`  | `docs/`, README, CHANGELOG              |
| `repo`  | Hooks, convenciones, configuración de git |

El ámbito es opcional pero recomendable. Si se necesita uno nuevo, se añade aquí
**y** en `.githooks/commit-msg`.

### Reglas

1. Primera línea ≤ 72 caracteres.
2. Imperativo: «añadir», «corregir», no «añadido» ni «añade».
3. Un commit = un cambio lógico, a ser posible de un solo ámbito.
4. `main` y `develop` deben compilar en cada commit.

Ejemplos:

```
feat(proto): responder "hola" a cualquier conexión TCP
fix(psp): cerrar el socket cuando el cliente corta la descarga
build: añadir flags -Wall -Wextra al Makefile
docs: explicar el error 8002013C en el README
```

---

## 2. Ramas (git-flow)

```
main      ●───────────────●───────────────●      solo versiones publicadas (con tag)
           \             / \             /
develop     ●──●──●──●──●   ●──●──●──●──●        integración: siempre compila
               \    /          \    /
feature/x       ●──●            ●──●             trabajo de un hito o tarea
```

| Rama          | Sale de   | Se fusiona en      | Para qué |
|---------------|-----------|--------------------|----------|
| `main`        | —         | —                  | Solo versiones. Cada merge = un tag. |
| `develop`     | `main`    | `main`             | Integración del trabajo terminado. |
| `feature/*`   | `develop` | `develop`          | Una funcionalidad o tarea (`feature/wifi-socket`). |
| `release/*`   | `develop` | `main` y `develop` | Preparar versión: CHANGELOG, retoques (`release/0.2.0`). |
| `hotfix/*`    | `main`    | `main` y `develop` | Arreglo urgente sobre una versión publicada (`hotfix/0.2.1`). |

Reglas:

- Nunca se hace commit directo en `main`.
- En `develop` solo entran merges de `feature/*`, `release/*` y `hotfix/*`.
- Merges con `--no-ff`, para que quede visible en el historial qué entró junto.
- Nombres de rama en minúsculas y con guiones: `feature/listar-isos`.

Flujo típico de un hito:

```bash
git switch develop
git switch -c feature/wifi-socket
# ... commits ...
git switch develop
git merge --no-ff feature/wifi-socket
git branch -d feature/wifi-socket
```

Y para publicar una versión, ver §4.

---

## 3. Versionado (SemVer)

Seguimos [Semantic Versioning 2.0](https://semver.org/lang/es/) **al uso**,
sin reglas propias. Versión = `MAYOR.MENOR.PARCHE`.

### Qué número sube

La pregunta clave es: **¿qué nota quien usa el servidor?** (quien abre el navegador
o depende de su API HTTP). No importa cuánto código cambió, sino el efecto.

| Sube       | Cuándo | Ejemplo en este proyecto |
|------------|--------|--------------------------|
| **PARCHE** `x.y.Z` | Arreglos compatibles. Nada nuevo, nada roto. | La descarga se cortaba en archivos > 2 GB y ahora no. |
| **MENOR** `x.Y.0`  | Funcionalidad nueva compatible. Lo anterior sigue funcionando igual. | Añadimos la subida por PUT; listar y descargar siguen igual. |
| **MAYOR** `X.0.0`  | Cambio incompatible: algo que funcionaba deja de hacerlo o cambia de forma. | La ruta `/iso/nombre` pasa a ser `/files/nombre`; los enlaces guardados dejan de funcionar. |

Al subir uno, los de su derecha vuelven a 0: `0.3.2 → 0.4.0`, `1.4.7 → 2.0.0`.

Cómo deducirlo de los commits desde la última versión:

- algún `!` o `BREAKING CHANGE` → MAYOR
- si no, algún `feat` → MENOR
- si no, algún `fix` o `perf` → PARCHE
- solo `docs`, `build`, `refactor`, etc. → no hace falta versión nueva

### La fase 0.x

Mientras `MAYOR = 0` el proyecto está en desarrollo inicial y SemVer avisa de que
«cualquier cosa puede cambiar». La práctica habitual, que seguimos:

- `0.y.0` → funcionalidad nueva **o** cambio incompatible
- `0.y.Z` → arreglos

`1.0.0` se publica cuando el MVP funciona en la PSP real y consideramos estable
la interfaz (rutas HTTP y comportamiento). A partir de ahí la tabla de arriba se
aplica tal cual.

Previsión (orientativa, la versión real sale de los commits):

| Hito del plan                     | Versión esperada |
|-----------------------------------|------------------|
| 1. Hello world en PPSSPP y PSP    | 0.1.0            |
| 2. WiFi + socket «hola»           | 0.2.0            |
| 3. GET, HTML y listado de ISOs    | 0.3.0            |
| 4. Descarga en streaming          | 0.4.0            |
| 5. Subida por PUT                 | 0.5.0            |
| 6. Pruebas con ISOs grandes, MVP  | 1.0.0            |

Si entre hitos arreglamos un fallo de una versión publicada → `0.y.1`, `0.y.2`…

---

## 4. Tags

Un tag es una etiqueta fija sobre un commit. Lo usamos para marcar **versiones
publicadas** y solo en `main`.

- Formato: `v` + versión → `v0.1.0`.
- Siempre **anotados** (`-a`): guardan autor, fecha y mensaje. Los ligeros son
  solo un puntero sin información.
- Un tag publicado no se mueve ni se borra. Si hubo un error → nueva versión de parche.
- Los tags los crea el desarrollador; Claude guía el proceso.

Proceso para publicar una versión:

```bash
git switch develop
git switch -c release/0.1.0
# 1. Decidir el número (§3) mirando los commits: git log --oneline main..develop
# 2. Mover lo de [Sin publicar] del CHANGELOG a [0.1.0] - AAAA-MM-DD
git commit -am "chore: preparar versión 0.1.0"

git switch main
git merge --no-ff release/0.1.0
git tag -a v0.1.0 -m "v0.1.0: hello world en PPSSPP y PSP real"

git switch develop
git merge --no-ff release/0.1.0
git branch -d release/0.1.0

git push origin main develop --follow-tags
```

Comandos útiles: `git tag` (listar), `git show v0.1.0` (ver), `git describe`
(versión más cercana al commit actual).

---

## 5. Changelog

`CHANGELOG.md` en la raíz, formato [Keep a Changelog](https://keepachangelog.com/es-ES/1.1.0/).

- Escrito para personas, no es una copia de `git log`.
- Lo que se va haciendo va en `## [Sin publicar]`; al publicar se renombra a la versión.
- Secciones: **Añadido**, **Cambiado**, **Obsoleto**, **Eliminado**, **Corregido**, **Seguridad**.
- Correspondencia aproximada: `feat` → Añadido · `fix` → Corregido ·
  `!`/`BREAKING` → Cambiado o Eliminado (indicándolo).
- Se actualiza en la misma rama `feature/*` que introduce el cambio.

---

## 6. Hook commit-msg

`.githooks/commit-msg` rechaza los commits cuyo mensaje no cumple §1.
Al clonar el repo hay que activarlo una vez:

```bash
git config core.hooksPath .githooks
```

Deja pasar los merges, reverts y `fixup!`/`squash!` que genera git.
En caso de emergencia se puede saltar con `git commit --no-verify` (no abusar).

---

## Pendiente de definir

- Estilo de C (`.editorconfig`, `.clang-format`, estándar C99, flags del compilador):
  se fijará al empezar el código del hito 1.

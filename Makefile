# Makefile de PSP HTTPD
# Se ejecuta dentro del contenedor: docker compose run --rm psp make
#
# Todo lo generado va a build/ (ignorada por git):
#   build/obj/*.o                      objetos intermedios
#   build/psphttpd.elf / .prx          ejecutable y módulo
#   build/PARAM.SFO                    metadatos del menú
#   build/PSP/GAME/PSPHTTPD/EBOOT.PBP  listo para copiar a la Memory Stick

# --- Carpetas ---------------------------------------------------------------
BUILD_DIR = build
OBJ_DIR   = $(BUILD_DIR)/obj
GAME_DIR  = $(BUILD_DIR)/PSP/GAME/PSPHTTPD

# --- Qué se construye -------------------------------------------------------
TARGET = $(BUILD_DIR)/psphttpd
OBJS   = $(OBJ_DIR)/main.o

# --- Cómo se compila --------------------------------------------------------
CFLAGS   = -O2 -G0 -Wall -Wextra -std=gnu99
CXXFLAGS = $(CFLAGS) -fno-exceptions -fno-rtti
ASFLAGS  = $(CFLAGS)

LIBS =

# --- Formato del ejecutable (clave para CFW moderno) ------------------------
BUILD_PRX      = 1
PSP_FW_VERSION = 661

# --- El EBOOT.PBP que se ve en el menú de la PSP ----------------------------
PSP_EBOOT_TITLE = PSP HTTPD
PSP_EBOOT_SFO   = $(BUILD_DIR)/PARAM.SFO
PSP_EBOOT       = $(GAME_DIR)/EBOOT.PBP
EXTRA_TARGETS   = $(PSP_EBOOT)

# --- Reglas del SDK (todo lo de arriba son variables que build.mak lee) -----
PSPSDK = $(shell psp-config --pspsdk-path)
include $(PSPSDK)/lib/build.mak

# --- Reglas propias para usar build/ ----------------------------------------
# src/x.c -> build/obj/x.o (sustituye a la regla implícita de make, que
# dejaría el .o junto al .c)
$(OBJ_DIR)/%.o: src/%.c | $(OBJ_DIR)
	$(COMPILE.c) -o $@ $<

# Las carpetas se crean antes de escribir en ellas. Lo que va tras "|" es un
# prerrequisito de solo orden: debe existir, pero su fecha no fuerza a recompilar.
$(PSP_EBOOT_SFO): | $(BUILD_DIR)
$(PSP_EBOOT): | $(GAME_DIR)

$(BUILD_DIR) $(OBJ_DIR) $(GAME_DIR):
	mkdir -p $@

# --- Cabeceras del SDK para el editor (clangd) -------------------------------
# Copia las cabeceras del contenedor a .pspsdk/ (ignorada por git) para que
# clangd las encuentre en el Mac. Uso: docker compose run --rm psp make sdk-headers
PSPDEV = $(shell psp-config --pspdev-path)

.PHONY: sdk-headers
sdk-headers:
	rm -rf .pspsdk
	mkdir -p .pspsdk/sdk
	cp -r $(PSPDEV)/psp/include .pspsdk/include
	cp -r $(PSPSDK)/include .pspsdk/sdk/include

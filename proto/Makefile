# Makefile del prototipo POSIX (se compila en el Mac, sin Docker)
# Uso: make -C proto        compilar
#      make -C proto run    compilar y arrancar el servidor

CC     = cc
CFLAGS = -Wall -Wextra -std=gnu99 -g

BUILD_DIR = build

$(BUILD_DIR)/servidor: servidor.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -o $@ $<

$(BUILD_DIR):
	mkdir -p $@

.PHONY: run clean
run: $(BUILD_DIR)/servidor
	./$(BUILD_DIR)/servidor

clean:
	rm -rf $(BUILD_DIR)

# Makefile pour Rummikub
CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -I./src
LDFLAGS = -lraylib -lm -lpthread

# Dossiers
SRC_DIR = src
OBJ_DIR = obj
BIN_DIR = bin

# Trouver tous les fichiers .c
CORE_SRCS = $(wildcard $(SRC_DIR)/core/*.c)
IA_SRCS = $(wildcard $(SRC_DIR)/ia/*.c)
LOGIC_SRCS = $(wildcard $(SRC_DIR)/logic/*.c)
DATA_SRCS = $(wildcard $(SRC_DIR)/data/*.c)
GRAPHICS_SRCS = $(wildcard $(SRC_DIR)/graphics/*.c)

# Tous les fichiers sources
SOURCES = $(CORE_SRCS) $(IA_SRCS) $(LOGIC_SRCS) $(DATA_SRCS) $(GRAPHICS_SRCS)

# Convertir les sources en objets
OBJECTS = $(patsubst $(SRC_DIR)/%.c,$(OBJ_DIR)/%.o,$(SOURCES))

# Exécutable
TARGET = $(BIN_DIR)/rummikub

# Règle par défaut
all: $(TARGET)

# Créer l'exécutable
$(TARGET): $(OBJECTS) main.c
	@mkdir -p $(BIN_DIR)
	$(CC) $(CFLAGS) main.c $(OBJECTS) -o $@ $(LDFLAGS)

# Compiler les fichiers objets
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

# Nettoyer
clean:
	rm -rf $(OBJ_DIR) $(BIN_DIR)

# Exécuter
run: $(TARGET)
	./$(TARGET)

# Exécuter avec interface graphique
run-gui: $(TARGET)
	./$(TARGET) -gui

# Aide
help:
	@echo "Commandes disponibles:"
	@echo "  make        - Compiler le projet"
	@echo "  make clean  - Nettoyer les fichiers compilés"
	@echo "  make run    - Exécuter en mode console"
	@echo "  make run-gui - Exécuter avec interface graphique"
	@echo "  make help   - Afficher cette aide"

.PHONY: all clean run run-gui help

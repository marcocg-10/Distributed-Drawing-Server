# Compilador y banderas
CXX = g++
CXXFLAGS = -Wall -Wextra -g -std=c++17 -Isrc

# Directorios
SRC_DIR = src
BUILD_DIR = build

# Archivos fuente
SOURCES = $(SRC_DIR)/Client.cc $(SRC_DIR)/Fork.cc $(SRC_DIR)/Server.cc $(SRC_DIR)/main.cc
OBJECTS = $(BUILD_DIR)/Client.o $(BUILD_DIR)/Fork.o $(BUILD_DIR)/Server.o $(BUILD_DIR)/main.o

# Nombre del ejecutable
TARGET = client_app

# Reglas
all: $(BUILD_DIR) $(TARGET)

# Crear directorio de compilación si no existe
$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

# Compilar archivos fuente
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.cc
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Enlazar archivos objeto
$(TARGET): $(OBJECTS)
	$(CXX) $(CXXFLAGS) $^ -o $@

# Limpiar archivos compilados
clean:
	rm -rf $(BUILD_DIR) $(TARGET)

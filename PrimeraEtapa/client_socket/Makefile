# Linux Makefile
# Socket class with SSL

CC  := gcc
CXX := g++
CFLAGS := -g -c
CXXFLAGS := -g -c
LDFLAGS := -lssl -lcrypto
DEPS := Socket.h
TARGETS := test001.out test002.out test003.out

OBJ_DIR := obj
BIN_DIR := bin

$(shell mkdir -p $(OBJ_DIR) $(BIN_DIR))

# Esta es la regla general para crear archivos .o a partir de archivos .cc
$(OBJ_DIR)/%.o: %.cc $(DEPS)
	$(CXX) $(CXXFLAGS) $< -o $@

# Esta es la regla general para crear archivos .out a partir de archivos .o
$(BIN_DIR)/%.out: $(OBJ_DIR)/%.o $(OBJ_DIR)/Socket.o $(OBJ_DIR)/VSocket.o $(OBJ_DIR)/SSLSocket.o
	$(CXX) $^ $(LDFLAGS) -o $@

# Esto asegura que todos los test estén en el Makefile
ALL := $(patsubst %.out, $(BIN_DIR)/%.out, $(TARGETS))

# Regla por defecto para crear todos los ejecutables de prueba
all: $(ALL)

# Limpiar los archivos generados
clean:
	rm -rf $(OBJ_DIR) $(BIN_DIR)

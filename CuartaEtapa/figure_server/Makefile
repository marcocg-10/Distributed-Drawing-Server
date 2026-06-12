# Compiler and flags
CXX = g++
CXXFLAGS = -Wall -Wextra -g -std=c++17

# Directories
SRC_DIR = src
BUILD_DIR = build
BIN_DIR = bin

# Include directories
INCLUDES = -I$(SRC_DIR) -I$(SRC_DIR)/FileSystem -I$(SRC_DIR)/Fork -I$(SRC_DIR)/Server -I$(SRC_DIR)/Sockets

# Source files
FILESYSTEM_SRC = $(wildcard $(SRC_DIR)/FileSystem/*.cpp)
FORK_SRC       = $(wildcard $(SRC_DIR)/Fork/*.cpp)
SERVER_SRC     = $(wildcard $(SRC_DIR)/Server/*.cpp)
SOCKETS_SRC    = $(wildcard $(SRC_DIR)/Sockets/*.cpp)

# All source files (excluding main)
COMMON_SRC = $(FILESYSTEM_SRC) $(FORK_SRC) $(SERVER_SRC) $(SOCKETS_SRC)
COMMON_OBJS = $(patsubst $(SRC_DIR)/%.cpp, $(BUILD_DIR)/%.o, $(COMMON_SRC))

# Binaries
FORK_BIN = $(BIN_DIR)/fork
SERVER_BIN = $(BIN_DIR)/server
CLIENT_BIN = $(BIN_DIR)/client

# Main files
FORK_MAIN = $(SRC_DIR)/main_fork.cpp
SERVER_MAIN = $(SRC_DIR)/main_server.cpp
CLIENT_MAIN = $(SRC_DIR)/main_client.cpp

# Targets
all: fork

fork: $(FORK_BIN)

server: $(SERVER_BIN)

client: $(CLIENT_BIN)

# Compile fork binary
$(FORK_BIN): $(COMMON_OBJS) $(FORK_MAIN)
	@mkdir -p $(BIN_DIR)
	$(CXX) $(CXXFLAGS) $(INCLUDES) $^ -o $@

# Compile server binary
$(SERVER_BIN): $(COMMON_OBJS) $(SERVER_MAIN)
	@mkdir -p $(BIN_DIR)
	$(CXX) $(CXXFLAGS) $(INCLUDES) $^ -o $@

# Compile client binary (using main_fork.cpp for the client)
$(CLIENT_BIN): $(COMMON_OBJS) $(CLIENT_MAIN)
	@mkdir -p $(BIN_DIR)
	$(CXX) $(CXXFLAGS) $(INCLUDES) $^ -o $@

# Compile object files
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) $(INCLUDES) -c $< -o $@

# Clean build and binaries
clean:
	rm -rf $(BUILD_DIR) $(BIN_DIR)

.PHONY: all fork server client clean

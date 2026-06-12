# Compilador
CXX = g++

# Flags
CXXFLAGS = -Wall -pthread
LDFLAGS = -lssl -lcrypto

# Archivos fuente comunes
COMMON_SRCS = src/Sockets/SSLSocket.cpp src/Sockets/Socket.cpp src/Sockets/VSocket.cpp src/FileSystem/FileSystemHandler.cpp src/FileSystem/Data.cpp
COMMON_OBJS = $(COMMON_SRCS:.cpp=.o)

# Objetivos
all: Server Client

Server: src/Server.cpp $(COMMON_OBJS)
	$(CXX) -o $@ $^ $(LDFLAGS)

Client: src/Client.cpp $(COMMON_OBJS)
	$(CXX) -o $@ $^ $(LDFLAGS)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Limpieza
clean:
	rm -f src/*.o src/Sockets/*.o Server Client src/FileSystem/*.o

.PHONY: all clean

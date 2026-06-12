# Nombre del compilador
CXX = g++

# Flags de compilación (puedes agregar -Wall -Wextra -g si quieres más info o depuración)
CXXFLAGS = -std=c++17 -Wall -Wextra

# Archivos fuente
SRCS = main.cpp InfoBlock.cpp Data.cpp FileSystemLoader.cpp FileSystemHandler.cpp

# Archivos objeto (cambiando .cpp por .o)
OBJS = $(SRCS:.cpp=.o)

# Nombre del ejecutable
TARGET = programa

# Regla por defecto
all: $(TARGET)

# Cómo construir el ejecutable
$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJS)

# Regla para compilar archivos .cpp en .o
%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Limpiar archivos generados
clean:
	rm -f $(OBJS) $(TARGET)

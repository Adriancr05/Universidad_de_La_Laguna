# Nombre del ejecutable
TARGET = plataforma_colaborativa

# Carpetas
SRC_DIR = FicherosFuente
INC_DIR = FicherosDeCabecera

# Compilador y flags
CXX = g++
CXXFLAGS = -std=c++17 -Wall -I$(INC_DIR)

# Buscar automáticamente todos los .cc en la carpeta de fuentes
SRCS = $(wildcard $(SRC_DIR)/*.cc)
OBJS = $(SRCS:.cc=.o)

# Regla principal
all: $(TARGET)

# Compilar el ejecutable
$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $^

# Compilar cada .cc en su .o correspondiente
$(SRC_DIR)/%.o: $(SRC_DIR)/%.cc
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Limpiar archivos compilados
clean:
	rm -f $(SRC_DIR)/*.o $(TARGET)

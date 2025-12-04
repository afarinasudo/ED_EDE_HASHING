CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2

# Directorios
SRC_DIR = src
BIN_DIR = bin

# Crear directorio bin si no existe
$(shell mkdir -p $(BIN_DIR))

# Pilas
PILA_ARRAY = $(BIN_DIR)/pila_array
PILA_LISTA = $(BIN_DIR)/pila_lista
PILA_POLACA = $(BIN_DIR)/pila_polaca
PILA_BACKTRACK = $(BIN_DIR)/pila_backtrack

# Colas
COLA_SIMPLE = $(BIN_DIR)/cola_simple
COLA_CIRCULAR = $(BIN_DIR)/cola_circular

# Colas de Prioridad
COLA_PRIORIDAD = $(BIN_DIR)/cola_prioridad

# Listas Enlazadas
LISTA_SIMPLE = $(BIN_DIR)/lista_simple
LISTA_CENTINELA = $(BIN_DIR)/lista_centinela

# Listas Dobles
LISTA_DOBLE = $(BIN_DIR)/lista_doble

# Listas Circulares
LISTA_CIRCULAR = $(BIN_DIR)/lista_circular

# Tablas Hash
TABLA_HASH_ENCADENAMIENTO = $(BIN_DIR)/tabla_hash_encadenamiento
TABLA_HASH_ABIERTO = $(BIN_DIR)/tabla_hash_abierto

.PHONY: all clean

all: $(PILA_ARRAY) $(PILA_LISTA) $(PILA_POLACA) $(PILA_BACKTRACK) \
     $(COLA_SIMPLE) $(COLA_CIRCULAR) \
     $(COLA_PRIORIDAD) \
     $(LISTA_SIMPLE) $(LISTA_CENTINELA) \
     $(LISTA_DOBLE) \
     $(LISTA_CIRCULAR) \
     $(TABLA_HASH_ENCADENAMIENTO) $(TABLA_HASH_ABIERTO)

# Pilas
$(PILA_ARRAY): $(SRC_DIR)/pilas/pila_array.cpp
	$(CXX) $(CXXFLAGS) -o $@ $<

$(PILA_LISTA): $(SRC_DIR)/pilas/pila_lista.cpp
	$(CXX) $(CXXFLAGS) -o $@ $<

$(PILA_POLACA): $(SRC_DIR)/pilas/pila_polaca.cpp
	$(CXX) $(CXXFLAGS) -o $@ $<

$(PILA_BACKTRACK): $(SRC_DIR)/pilas/pila_backtrack.cpp
	$(CXX) $(CXXFLAGS) -o $@ $<

# Colas
$(COLA_SIMPLE): $(SRC_DIR)/colas/cola_simple.cpp
	$(CXX) $(CXXFLAGS) -o $@ $<

$(COLA_CIRCULAR): $(SRC_DIR)/colas/cola_circular.cpp
	$(CXX) $(CXXFLAGS) -o $@ $<

# Colas de Prioridad
$(COLA_PRIORIDAD): $(SRC_DIR)/colas_prioridad/cola_prioridad.cpp
	$(CXX) $(CXXFLAGS) -o $@ $<

# Listas Enlazadas
$(LISTA_SIMPLE): $(SRC_DIR)/listas_enlazadas/lista_simple.cpp
	$(CXX) $(CXXFLAGS) -o $@ $<

$(LISTA_CENTINELA): $(SRC_DIR)/listas_enlazadas/lista_centinela.cpp
	$(CXX) $(CXXFLAGS) -o $@ $<

# Listas Dobles
$(LISTA_DOBLE): $(SRC_DIR)/listas_dobles/lista_doble.cpp
	$(CXX) $(CXXFLAGS) -o $@ $<

# Listas Circulares
$(LISTA_CIRCULAR): $(SRC_DIR)/listas_circulares/lista_circular.cpp
	$(CXX) $(CXXFLAGS) -o $@ $<

# Tablas Hash
$(TABLA_HASH_ENCADENAMIENTO): $(SRC_DIR)/tablas_hash/tabla_hash_encadenamiento.cpp
	$(CXX) $(CXXFLAGS) -o $@ $<

$(TABLA_HASH_ABIERTO): $(SRC_DIR)/tablas_hash/tabla_hash_abierto.cpp
	$(CXX) $(CXXFLAGS) -o $@ $<

clean:
	rm -rf $(BIN_DIR)


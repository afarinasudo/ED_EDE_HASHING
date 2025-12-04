# Listas Enlazadas (Linked Lists)

## Definición y Conceptos

Una **lista enlazada** es una estructura de datos donde cada elemento (nodo) contiene datos y una referencia al siguiente nodo en la secuencia. A diferencia de los arrays, los elementos no están almacenados en posiciones de memoria contiguas.

### Características Principales

- **Memoria dinámica**: Los nodos se crean según se necesiten
- **No hay acceso aleatorio**: Para acceder a un elemento, se debe recorrer desde el inicio
- **Tamaño flexible**: Puede crecer o disminuir dinámicamente

## Tipos de Listas Enlazadas

### 1. Lista Enlazada Simple

Cada nodo tiene un puntero al siguiente nodo.

**Estructura del nodo:**
```cpp
struct Nodo {
    T dato;
    Nodo* siguiente;
};
```

**Operaciones:**
- Inserción al inicio: O(1)
- Inserción al final: O(n) o O(1) con puntero al final
- Eliminación: O(1) si tenemos el nodo, O(n) si buscamos
- Búsqueda: O(n)
- Acceso por índice: O(n)

**Archivo:** `src/listas_enlazadas/lista_simple.cpp`

### 2. Lista con Nodo Centinela

Un nodo especial (centinela) se coloca al inicio para simplificar operaciones.

**Ventajas:**
- Elimina casos especiales (lista vacía, insertar al inicio)
- Código más simple y uniforme
- Menos errores

**Archivo:** `src/listas_enlazadas/lista_centinela.cpp`

### 3. Lista Doblemente Enlazada

Cada nodo tiene punteros al siguiente y al anterior.

**Estructura del nodo:**
```cpp
struct Nodo {
    T dato;
    Nodo* anterior;
    Nodo* siguiente;
};
```

**Ventajas sobre lista simple:**
- Puede recorrer en ambas direcciones
- Eliminación más eficiente (O(1) si tenemos el nodo)
- Inserción antes de un nodo es O(1)

**Desventajas:**
- Más memoria por nodo (dos punteros)
- Operaciones ligeramente más complejas

**Archivo:** `src/listas_dobles/lista_doble.cpp`

### 4. Lista Circular

El último nodo apunta de vuelta al primer nodo.

**Tipos:**
- Lista circular simple: solo puntero siguiente
- Lista circular doble: punteros siguiente y anterior

**Aplicaciones:**
- Buffers circulares
- Round-robin scheduling
- Juegos (ruleta, turnos)
- Procesamiento de datos en anillo

**Archivo:** `src/listas_circulares/lista_circular.cpp`

## Comparación: Listas vs Arrays

| Característica | Array | Lista Enlazada |
|----------------|-------|----------------|
| Acceso aleatorio | O(1) | O(n) |
| Inserción al inicio | O(n) | O(1) |
| Inserción al final | O(1) | O(n) o O(1)* |
| Eliminación | O(n) | O(1)** |
| Búsqueda | O(n) | O(n) |
| Memoria | Contigua | Dispersa |
| Tamaño | Fijo o dinámico | Dinámico |

*Con puntero al final
**Si tenemos el nodo

## Análisis de Complejidad

| Operación | Lista Simple | Lista Doble | Lista Circular |
|-----------|--------------|-------------|----------------|
| Insertar inicio | O(1) | O(1) | O(1) |
| Insertar final | O(n) | O(1)* | O(n) |
| Eliminar | O(n) | O(1)** | O(n) |
| Buscar | O(n) | O(n) | O(n) |
| Acceso por índice | O(n) | O(n) | O(n) |

*Con puntero a cola
**Si tenemos el nodo

## Visualización

Abre `visualizaciones/listas_enlazadas.html` en tu navegador para ver una visualización interactiva.

## Ejercicios Sugeridos

1. Implementar una lista que mantenga los elementos ordenados
2. Invertir una lista enlazada (iterativa y recursiva)
3. Detectar si una lista tiene un ciclo
4. Encontrar el elemento del medio de una lista en una sola pasada
5. Fusionar dos listas ordenadas

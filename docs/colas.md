# Colas (Queues)

## Definición y Conceptos

Una **cola** (queue) es una estructura de datos lineal que sigue el principio **FIFO** (First In, First Out - Primero en Entrar, Primero en Salir). Es similar a una cola de personas esperando: la primera persona en llegar es la primera en ser atendida.

### Características Principales

- **Acceso restringido**: Solo se puede insertar al final y eliminar del frente
- **Operaciones limitadas**: Enqueue (insertar) y Dequeue (eliminar)
- **Orden de acceso**: El primer elemento insertado es el primero en eliminarse

### Operaciones Fundamentales

1. **Enqueue (Insertar)**: Agrega un elemento al final de la cola
   - Complejidad: O(1)

2. **Dequeue (Eliminar)**: Elimina y retorna el elemento del frente
   - Complejidad: O(1)

3. **Front (Consultar)**: Retorna el elemento del frente sin eliminarlo
   - Complejidad: O(1)

4. **Empty (Vacía)**: Verifica si la cola está vacía
   - Complejidad: O(1)

5. **Size (Tamaño)**: Retorna el número de elementos
   - Complejidad: O(1)

## Implementaciones

### 1. Cola Simple con Array

**Problema del desgaste:**
- Cuando se eliminan elementos del frente, el espacio al inicio del array queda vacío
- Con el tiempo, aunque hay espacio, la cola puede "llenarse" prematuramente

**Solución:** Cola circular

**Archivo:** `src/colas/cola_simple.cpp`

### 2. Cola Circular

**Características:**
- Usa aritmética modular para "envolver" los índices
- Cuando el final llega al límite, se envuelve al inicio si hay espacio
- Mejor uso del espacio disponible

**Implementación:**
- Usa dos índices: `frente` y `final`
- Índices se calculan con módulo: `(indice + 1) % capacidad`

**Archivo:** `src/colas/cola_circular.cpp`

## Aplicaciones Prácticas

1. **Sistemas de impresión**: Cola de trabajos de impresión
2. **Buffers**: Almacenamiento temporal de datos
3. **BFS (Breadth-First Search)**: Recorrido de grafos nivel por nivel
4. **Sistemas operativos**: Planificación de procesos (round-robin)
5. **Simulaciones**: Modelado de líneas de espera

## Análisis de Complejidad

| Operación | Mejor Caso | Peor Caso | Promedio |
|-----------|------------|-----------|----------|
| Enqueue   | O(1)       | O(n)*     | O(1)     |
| Dequeue   | O(1)       | O(1)      | O(1)     |
| Front     | O(1)       | O(1)      | O(1)     |
| Empty     | O(1)       | O(1)      | O(1)     |
| Size      | O(1)       | O(1)      | O(1)     |

*O(n) solo cuando se requiere redimensionamiento

## Visualización

Abre `visualizaciones/colas.html` en tu navegador para ver una visualización interactiva de cómo funcionan las colas.

## Ejercicios Sugeridos

1. Implementar una cola usando dos pilas
2. Implementar una cola de doble extremo (deque)
3. Simular un sistema de atención al cliente con múltiples colas
4. Implementar BFS usando una cola

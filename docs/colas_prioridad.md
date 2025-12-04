# Colas de Prioridad (Priority Queues)

## Definición y Conceptos

Una **cola de prioridad** es una estructura de datos donde cada elemento tiene una prioridad asociada. Los elementos con mayor (o menor) prioridad se eliminan primero, independientemente del orden de inserción.

### Características Principales

- **Orden por prioridad**: No sigue FIFO, sino orden por prioridad
- **Operaciones principales**: Insert, ExtractMax/ExtractMin, Peek
- **Aplicaciones**: Algoritmos de optimización, sistemas operativos, simulaciones

## Implementación con Heap (Montón)

### Heap Binario

Un **heap** es un árbol binario completo que mantiene la propiedad de heap:

- **Max-Heap**: El padre es mayor o igual que sus hijos
- **Min-Heap**: El padre es menor o igual que sus hijos

### Propiedades del Heap

1. **Árbol binario completo**: Todos los niveles están llenos excepto posiblemente el último
2. **Propiedad de heap**: Para max-heap, cada nodo es ≥ sus hijos
3. **Representación con array**:
   - Padre en índice `i`
   - Hijo izquierdo en `2i + 1`
   - Hijo derecho en `2i + 2`

### Operaciones del Heap

1. **Insert**: O(log n)
   - Agregar al final del array
   - Heapify up (restaurar propiedad hacia arriba)

2. **ExtractMax/ExtractMin**: O(log n)
   - Intercambiar raíz con último elemento
   - Eliminar último elemento
   - Heapify down (restaurar propiedad hacia abajo)

3. **Peek**: O(1)
   - Retornar raíz sin modificar

**Archivo:** `src/colas_prioridad/cola_prioridad.cpp`

## Aplicaciones Prácticas

### 1. Algoritmo de Dijkstra

Encuentra el camino más corto desde un vértice origen a todos los demás vértices en un grafo ponderado.

### 2. Algoritmo de Huffman

Construye un árbol de codificación óptimo para compresión de datos.

### 3. Planificación de Procesos

Sistemas operativos usan colas de prioridad para planificar procesos según su prioridad.

### 4. Cola de Eventos

En simulaciones, eventos se procesan según su tiempo de ocurrencia.

## Análisis de Complejidad

| Operación      | Complejidad |
|----------------|-------------|
| Insert         | O(log n)    |
| ExtractMax/Min | O(log n)    |
| Peek           | O(1)        |
| Build Heap     | O(n)        |
| Heap Sort      | O(n log n)  |

## Comparación: Max-Heap vs Min-Heap

- **Max-Heap**: Elemento de mayor prioridad en la raíz
- **Min-Heap**: Elemento de menor prioridad en la raíz

La elección depende de la aplicación:
- Max-Heap: Para obtener el máximo rápidamente
- Min-Heap: Para obtener el mínimo rápidamente

## Ejercicios Sugeridos

1. Implementar un heap que permita actualizar la prioridad de un elemento
2. Encontrar los k elementos más grandes de un array usando heap
3. Implementar el algoritmo de Dijkstra usando cola de prioridad
4. Construir un árbol de Huffman

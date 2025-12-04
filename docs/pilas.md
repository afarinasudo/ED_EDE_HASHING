# Pilas (Stacks)

## Definición y Conceptos

Una **pila** (stack) es una estructura de datos lineal que sigue el principio **LIFO** (Last In, First Out - Último en Entrar, Primero en Salir). Es similar a una pila de platos: solo puedes agregar o quitar platos desde la parte superior.

### Características Principales

- **Acceso restringido**: Solo se puede acceder al elemento en la cima (top)
- **Operaciones limitadas**: Solo push (insertar) y pop (eliminar) en la cima
- **Orden de acceso**: El último elemento insertado es el primero en eliminarse

### Operaciones Fundamentales

1. **Push (Insertar)**: Agrega un elemento en la cima de la pila
   - Complejidad: O(1) amortizado (con arrays) o O(1) (con listas)

2. **Pop (Eliminar)**: Elimina y retorna el elemento de la cima
   - Complejidad: O(1)

3. **Top/Peek (Consultar)**: Retorna el elemento de la cima sin eliminarlo
   - Complejidad: O(1)

4. **Empty (Vacía)**: Verifica si la pila está vacía
   - Complejidad: O(1)

5. **Size (Tamaño)**: Retorna el número de elementos
   - Complejidad: O(1)

## Implementaciones

### 1. Implementación con Array

**Ventajas:**
- Acceso rápido O(1)
- Mejor uso de caché (memoria contigua)
- Menos overhead de memoria

**Desventajas:**
- Tamaño fijo o requiere redimensionamiento
- Redimensionamiento es O(n)

**Archivo:** `src/pilas/pila_array.cpp`

### 2. Implementación con Lista Enlazada

**Ventajas:**
- Tamaño dinámico
- No requiere redimensionamiento
- Inserción/eliminación siempre O(1)

**Desventajas:**
- Overhead de memoria por punteros
- No hay acceso aleatorio

**Archivo:** `src/pilas/pila_lista.cpp`

## Aplicaciones Prácticas

### 1. Notación Polaca Inversa (RPN)

La notación polaca inversa es una forma de escribir expresiones matemáticas donde los operadores siguen a sus operandos.

**Ejemplo:**
- Infija: `(3 + 4) * 5`
- RPN: `3 4 + 5 *`

**Algoritmo:**
1. Leer tokens de izquierda a derecha
2. Si es número: push a la pila
3. Si es operador: pop dos operandos, aplicar operación, push resultado
4. Al final, el resultado está en la cima

**Archivo:** `src/pilas/pila_polaca.cpp`

### 2. Backtracking

El backtracking es una técnica algorítmica que explora todas las soluciones posibles retrocediendo cuando encuentra que una solución parcial no puede llevar a una solución válida.

**Ejemplo:** Resolver un laberinto

**Uso de la pila:**
- Mantener el camino actual (historial de movimientos)
- Permitir retroceder cuando se encuentra un callejón sin salida

**Archivo:** `src/pilas/pila_backtrack.cpp`

## Análisis de Complejidad

| Operación | Mejor Caso | Peor Caso | Promedio |
|-----------|------------|-----------|----------|
| Push      | O(1)       | O(n)*     | O(1)     |
| Pop       | O(1)       | O(1)      | O(1)     |
| Top       | O(1)       | O(1)      | O(1)     |
| Empty     | O(1)       | O(1)      | O(1)     |
| Size      | O(1)       | O(1)      | O(1)     |

*O(n) solo cuando se requiere redimensionamiento en implementación con array

## Visualización

Abre `visualizaciones/pilas.html` en tu navegador para ver una visualización interactiva de cómo funcionan las pilas.

## Ejercicios Sugeridos

1. Implementar una pila que también permita obtener el elemento mínimo en O(1)
2. Usar una pila para verificar si una expresión tiene paréntesis balanceados
3. Implementar una calculadora que use notación polaca inversa
4. Resolver el problema de las Torres de Hanoi usando pilas

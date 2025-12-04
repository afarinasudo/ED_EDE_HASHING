# Sistema de Gestión de Biblioteca - Documentación Técnica

## Descripción General

Este sistema simula una **biblioteca real** utilizando **múltiples estructuras de datos** para gestionar diferentes aspectos de la operación. Es un ejemplo práctico de cómo las estructuras de datos se utilizan en sistemas del mundo real.

## Arquitectura del Sistema

El sistema utiliza **4 estructuras de datos fundamentales**, cada una optimizada para su propósito específico:

### 1. Tabla Hash - Catálogo de Libros

**Propósito:** Búsqueda rápida de libros por ISBN

**Estructura:**
- Tabla hash con **encadenamiento** para resolver colisiones
- Capacidad: 7 buckets (número primo)
- Cada bucket contiene una lista enlazada de libros

**Funcionalidad:**
- **Agregar libro**: Insertar un nuevo libro en el catálogo
- **Buscar libro**: Buscar por ISBN en tiempo O(1) promedio
- **Eliminar libro**: Remover un libro del catálogo

**Complejidad Temporal:**
- Insertar: O(1) promedio, O(n) peor caso
- Buscar: O(1) promedio, O(n) peor caso
- Eliminar: O(1) promedio, O(n) peor caso

**Implementación:**

```javascript
// Función hash: convierte ISBN en índice
function hashFunction(isbn) {
    let hash = 0;
    for (let i = 0; i < isbn.length; i++) {
        hash = (hash * 31 + isbn.charCodeAt(i)) % TABLA_HASH_CAPACIDAD;
    }
    return hash;
}

// Estructura: Array de arrays (buckets con listas)
let tablaHash = [];
for (let i = 0; i < TABLA_HASH_CAPACIDAD; i++) {
    tablaHash[i] = [];  // Cada bucket es una lista
}
```

**¿Por qué Tabla Hash?**
- La búsqueda es la operación más frecuente
- Necesitamos acceso rápido por clave (ISBN)
- No necesitamos mantener orden
- Escala bien con muchos libros

### 2. Cola (Queue) - Sistema de Préstamos

**Propósito:** Gestionar préstamos en orden de llegada (FIFO)

**Estructura:**
- Cola FIFO (First In, First Out)
- Implementada con array JavaScript (usando push/shift)

**Funcionalidad:**
- **Solicitar préstamo**: Agregar solicitud al final de la cola (enqueue)
- **Procesar préstamo**: Atender la primera solicitud (dequeue)
- **Ver cola**: Visualizar todos los préstamos pendientes

**Complejidad Temporal:**
- Enqueue: O(1)
- Dequeue: O(1)
- Front: O(1)

**Implementación:**

```javascript
let colaPrestamos = [];

// Enqueue: Agregar al final
colaPrestamos.push(prestamo);

// Dequeue: Eliminar del frente
const prestamo = colaPrestamos.shift();
```

**¿Por qué Cola?**
- Garantiza orden justo: primero en llegar, primero en ser atendido
- Simula la realidad: los préstamos se procesan en orden
- Implementación simple y eficiente

**Principio FIFO:**
- La primera persona que solicita un préstamo es la primera atendida
- Justo y predecible para los usuarios

### 3. Pila (Stack) - Historial de Búsquedas

**Propósito:** Mantener historial de búsquedas (última primero)

**Estructura:**
- Pila LIFO (Last In, First Out)
- Implementada con array JavaScript (usando push/pop)

**Funcionalidad:**
- **Agregar búsqueda**: Push automático cuando se busca/agrega libro
- **Ver historial**: Consultar búsquedas recientes
- **Limpiar**: Vaciar el historial

**Complejidad Temporal:**
- Push: O(1)
- Pop: O(1)
- Top: O(1)

**Implementación:**

```javascript
let pilaHistorial = [];
const MAX_HISTORIAL = 10;

// Push: Agregar búsqueda
pilaHistorial.push(busqueda);

// Pop: Obtener última búsqueda
const ultima = pilaHistorial.pop();
```

**¿Por qué Pila?**
- Las búsquedas más recientes son las más relevantes
- Permite "deshacer" o retroceder fácilmente
- Útil para navegación de historial

**Principio LIFO:**
- La última búsqueda realizada es la primera en aparecer
- Similar a botones "Atrás" en navegadores

### 4. Lista Enlazada - Lista de Espera

**Propósito:** Gestionar usuarios esperando un libro prestado

**Estructura:**
- Lista enlazada simple
- Cada nodo contiene: ISBN, Usuario, puntero siguiente

**Funcionalidad:**
- **Agregar a espera**: Insertar usuario al final de la lista
- **Atender siguiente**: Eliminar el primer usuario (cabeza)
- **Ver lista**: Visualizar todos los usuarios en espera

**Complejidad Temporal:**
- Insertar al final: O(n)
- Eliminar del inicio: O(1)
- Buscar: O(n)

**Implementación:**

```javascript
class NodoEspera {
    constructor(isbn, usuario) {
        this.isbn = isbn;
        this.usuario = usuario;
        this.siguiente = null;
    }
}

let cabezaEspera = null;

// Insertar al final
if (cabezaEspera === null) {
    cabezaEspera = nuevoNodo;
} else {
    let actual = cabezaEspera;
    while (actual.siguiente !== null) {
        actual = actual.siguiente;
    }
    actual.siguiente = nuevoNodo;
}
```

**¿Por qué Lista Enlazada?**
- Tamaño dinámico: puede crecer sin límite
- Inserción/eliminación eficientes
- No desperdicia memoria
- Flexible para agregar más información en el futuro

## Flujo de Operaciones

### 1. Agregar un Libro
```
Usuario ingresa: ISBN, Título, Autor
    ↓
Calcular hash(ISBN) → obtener índice
    ↓
Verificar si existe en el bucket
    ↓
Si no existe → agregar al bucket
    ↓
Actualizar visualización y estadísticas
    ↓
Agregar a historial de búsquedas
```

### 2. Solicitar un Préstamo
```
Usuario ingresa: ISBN, Usuario
    ↓
Buscar libro en tabla hash
    ↓
Si existe → agregar a cola de préstamos (enqueue)
    ↓
Actualizar visualización
```

### 3. Procesar un Préstamo
```
Usuario hace clic en "Procesar Préstamo"
    ↓
Obtener primer elemento de la cola (dequeue)
    ↓
Marcar libro como no disponible
    ↓
Actualizar catálogo y cola
```

### 4. Agregar a Lista de Espera
```
Usuario ingresa: ISBN, Usuario
    ↓
Crear nuevo nodo
    ↓
Si lista vacía → nodo es cabeza
    ↓
Si no → recorrer hasta el final y agregar
    ↓
Actualizar visualización
```

## Ventajas del Diseño

### 1. Separación de Responsabilidades
Cada estructura de datos tiene un propósito específico:
- **Tabla Hash**: Búsqueda rápida
- **Cola**: Orden de atención
- **Pila**: Historial reciente
- **Lista**: Estructura dinámica

### 2. Optimización por Caso de Uso
- **Búsqueda frecuente** → Tabla Hash O(1)
- **Orden importante** → Cola FIFO
- **Acceso reciente** → Pila LIFO
- **Tamaño variable** → Lista Enlazada

### 3. Escalabilidad
- Tabla Hash maneja miles de libros eficientemente
- Cola procesa préstamos en orden
- Lista crece dinámicamente según demanda

## Comparación de Complejidades

| Operación | Tabla Hash | Cola | Pila | Lista Enlazada |
|-----------|-----------|------|------|----------------|
| Insertar | O(1) avg | O(1) | O(1) | O(n) final, O(1) inicio |
| Buscar | O(1) avg | N/A | N/A | O(n) |
| Eliminar | O(1) avg | O(1) | O(1) | O(1) inicio, O(n) buscar |
| Acceso Aleatorio | N/A | No | No | No |

## Casos de Uso del Mundo Real

### Sistemas Reales que Usan Estas Estructuras

1. **Tabla Hash:**
   - Bases de datos: índices rápidos
   - Cachés: lookup tables
   - Compiladores: tablas de símbolos
   - Sistemas de archivos: directorios

2. **Cola:**
   - Sistemas de impresión: cola de trabajos
   - Servidores web: cola de peticiones
   - Sistemas operativos: planificación de procesos
   - Call centers: atención de llamadas

3. **Pila:**
   - Navegadores: historial (botón atrás)
   - Editores: deshacer/rehacer
   - Compiladores: evaluación de expresiones
   - Sistemas operativos: call stack

4. **Lista Enlazada:**
   - Editores de texto: líneas de código
   - Sistemas de archivos: bloques de datos
   - Implementación de otras estructuras
   - Grafos: listas de adyacencia

## Mejoras Posibles

### 1. Cola de Prioridad
Agregar cola de prioridad para usuarios VIP:
- Profesores antes que estudiantes
- Implementación: heap o lista ordenada

### 2. Árbol de Búsqueda
Para búsquedas ordenadas:
- Buscar libros por título alfabéticamente
- Implementación: BST o AVL

### 3. Tabla Hash con Rehashing
Para mejor distribución:
- Redimensionar cuando factor de carga > 0.75
- Rehash todos los elementos

### 4. Persistencia de Datos
Guardar datos en:
- LocalStorage del navegador
- Base de datos
- Archivos JSON

### 5. Sistema de Devoluciones
Gestión de devoluciones:
- Marcar libros como disponibles
- Notificar usuarios en lista de espera

## Cómo Usar el Sistema

1. **Agregar Libros:**
   - Ingresa ISBN, Título y Autor
   - Haz clic en "Agregar Libro"

2. **Buscar Libros:**
   - Ingresa ISBN
   - Haz clic en "Buscar por ISBN"

3. **Solicitar Préstamos:**
   - Ingresa ISBN y Usuario
   - Haz clic en "Solicitar Préstamo"

4. **Procesar Préstamos:**
   - Haz clic en "Procesar Préstamo"
   - El primero en la cola será atendido

5. **Lista de Espera:**
   - Agrega usuarios esperando un libro
   - Atiende en orden

## Conclusión

Este sistema demuestra cómo diferentes estructuras de datos trabajan juntas para crear un sistema funcional. Cada estructura está optimizada para su propósito específico, demostrando que:

- **No hay una estructura perfecta para todo**
- **La elección depende del caso de uso**
- **La combinación de estructuras potencia el sistema**

Es un ejemplo práctico de diseño de software basado en estructuras de datos, aplicable a sistemas reales de gestión de bibliotecas, tiendas, y otros sistemas organizacionales.

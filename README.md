# Estructuras de Datos Fundamentales - Ejemplos Prácticos en C++

Este proyecto contiene ejemplos prácticos y detallados de estructuras de datos fundamentales implementadas en C++.

## 📚 Contenido

### Estructuras de Datos Fundamentales

1. **Pilas (Stacks)**
   - Implementación con arrays
   - Implementación con listas enlazadas
   - Aplicaciones: Notación polaca inversa
   - Aplicaciones: Backtracking

2. **Colas (Queues)**
   - Colas simples
   - Colas circulares
   - Implementación con arrays

3. **Colas de Prioridad**
   - Concepto y aplicaciones
   - Implementación con montones (heaps)
   - Análisis de complejidad

### Estructuras Enlazadas y Hashing

4. **Listas Enlazadas Simples**
   - Inserción, eliminación y búsqueda
   - Listas con cabeza y centinela

5. **Listas Doblemente Enlazadas**
   - Operaciones adicionales
   - Ventajas sobre listas simples

6. **Listas Circulares**
   - Implementación y aplicaciones

7. **Tablas Hash**
   - Funciones hash ideal y real
   - Métodos de resolución de colisiones
   - Encadenamiento y direccionamiento abierto

## 📁 Estructura del Proyecto

```
unidad_iii/
├── README.md
├── docs/                    # Documentación detallada
│   ├── pilas.md
│   ├── colas.md
│   ├── colas_prioridad.md
│   ├── listas_enlazadas.md
│   ├── listas_dobles.md
│   ├── listas_circulares.md
│   └── tablas_hash.md
├── src/                     # Código fuente C++
│   ├── pilas/
│   ├── colas/
│   ├── colas_prioridad/
│   ├── listas_enlazadas/
│   ├── listas_dobles/
│   ├── listas_circulares/
│   └── tablas_hash/
├── visualizaciones/         # Visualizaciones interactivas
│   ├── pilas.html
│   ├── colas.html
│   ├── colas_prioridad.html
│   ├── listas_enlazadas.html
│   ├── listas_dobles.html
│   ├── listas_circulares.html
│   ├── tablas_hash_encadenamiento.html
│   ├── tablas_hash_abierto.html
│   ├── notacion_polaca.html
│   └── backtracking.html
└── Makefile                 # Compilación de ejemplos
```

## 🚀 Compilación

```bash
# Compilar todos los ejemplos
make all

# Compilar un ejemplo específico
make pila_array
make cola_circular
# etc.
```

## 📖 Uso

Cada ejemplo incluye:
- Código fuente comentado
- Ejemplos de uso
- Análisis de complejidad
- Visualizaciones interactivas HTML/CSS/JS

### Visualizaciones Interactivas

Abre los archivos HTML en `visualizaciones/` en tu navegador para ver visualizaciones interactivas de todas las estructuras:

**Visualizaciones Individuales:**
- **Pilas**: `visualizaciones/pilas.html`
- **Colas**: `visualizaciones/colas.html`
- **Colas de Prioridad (Heaps)**: `visualizaciones/colas_prioridad.html`
- **Listas Enlazadas**: `visualizaciones/listas_enlazadas.html`
- **Listas Doblemente Enlazadas**: `visualizaciones/listas_dobles.html`
- **Listas Circulares**: `visualizaciones/listas_circulares.html`
- **Tablas Hash (Encadenamiento)**: `visualizaciones/tablas_hash_encadenamiento.html`
- **Tablas Hash (Direccionamiento Abierto)**: `visualizaciones/tablas_hash_abierto.html`
- **Notación Polaca Inversa**: `visualizaciones/notacion_polaca.html`
- **Backtracking (Laberinto)**: `visualizaciones/backtracking.html`

**Visualizaciones Comparativas (Ineficiente vs Eficiente):**
- **Pila vs Array para LIFO**: `visualizaciones/comparacion_pila_vs_array.html`
- **Cola vs Array para FIFO**: `visualizaciones/comparacion_cola_vs_array.html`
- **Tabla Hash vs Lista para Búsqueda**: `visualizaciones/comparacion_hash_vs_lista.html`
- **Lista vs Array para Inserción**: `visualizaciones/comparacion_lista_vs_array.html`
- **Heap vs Lista Ordenada para Prioridad**: `visualizaciones/comparacion_heap_vs_lista.html`

Las visualizaciones comparativas muestran lado a lado:
- ❌ Implementación ineficiente (estructura incorrecta)
- ✅ Implementación eficiente (estructura correcta)
- 📊 Métricas en tiempo real (operaciones, complejidad, desplazamientos)
- 📝 Logs de operaciones con complejidad

## 📝 Notas

- Todos los ejemplos utilizan namespaces para organización
- El código está comentado en español
- Se incluyen análisis de complejidad temporal y espacial

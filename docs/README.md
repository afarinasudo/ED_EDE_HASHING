# Documentación: Estructuras de Datos Fundamentales

Esta documentación proporciona una guía completa sobre las estructuras de datos fundamentales implementadas en este proyecto.

## Índice

1. [Pilas (Stacks)](pilas.md)
2. [Colas (Queues)](colas.md)
3. [Colas de Prioridad](colas_prioridad.md)
4. [Listas Enlazadas](listas_enlazadas.md)
5. [Tablas Hash](tablas_hash.md)

## Conceptos Generales

### Complejidad Temporal

La complejidad temporal describe cuánto tiempo tarda un algoritmo en ejecutarse en función del tamaño de entrada.

**Notación Big-O:**
- **O(1)**: Constante - tiempo independiente del tamaño
- **O(log n)**: Logarítmica - tiempo crece logarítmicamente
- **O(n)**: Lineal - tiempo proporcional al tamaño
- **O(n log n)**: Linealítmica - común en algoritmos de ordenamiento eficientes
- **O(n²)**: Cuadrática - tiempo proporcional al cuadrado del tamaño

### Complejidad Espacial

La complejidad espacial describe cuánta memoria adicional necesita un algoritmo.

### Casos de Análisis

- **Mejor caso**: Condiciones óptimas
- **Peor caso**: Condiciones más desfavorables
- **Caso promedio**: Comportamiento esperado con entradas aleatorias

## Estructuras de Datos Lineales

### Pilas y Colas

- **Pilas**: LIFO (Last In, First Out)
- **Colas**: FIFO (First In, First Out)
- **Colas de Prioridad**: Orden por prioridad, no por tiempo

### Listas Enlazadas

- **Simples**: Un puntero por nodo
- **Dobles**: Dos punteros por nodo
- **Circulares**: El último apunta al primero

## Estructuras de Datos No Lineales

### Tablas Hash

- Mapeo clave-valor
- Acceso rápido O(1) promedio
- Requiere resolución de colisiones

## Cómo Usar Esta Documentación

1. **Lee la documentación específica** de cada estructura para entender conceptos fundamentales
2. **Revisa los ejemplos de código** en `src/` para ver implementaciones prácticas
3. **Experimenta con las visualizaciones** en `visualizaciones/` para entender visualmente
4. **Compila y ejecuta los ejemplos** usando el Makefile proporcionado

## Compilación y Ejecución

```bash
# Compilar todos los ejemplos
make all

# Compilar un ejemplo específico
make pila_array
make cola_circular
make cola_prioridad

# Ejecutar
./bin/pila_array
./bin/cola_circular
```

## Visualizaciones Interactivas

Abre los archivos HTML en `visualizaciones/` en tu navegador para ver visualizaciones interactivas de:
- Pilas
- Colas
- Listas enlazadas

## Recursos Adicionales

- **Algoritmos y Estructuras de Datos**: Cormen, Leiserson, Rivest, Stein
- **Estructuras de Datos y Algoritmos**: Aho, Hopcroft, Ullman
- **Visualizaciones online**: VisuAlgo, Algorithm Visualizer

## Contribuciones

Si encuentras errores o tienes sugerencias para mejorar la documentación o los ejemplos, por favor:
1. Revisa el código existente
2. Propón mejoras
3. Agrega más ejemplos o ejercicios

---

**Nota**: Esta documentación está diseñada para complementar los ejemplos de código. Se recomienda leer ambos en conjunto para una comprensión completa.

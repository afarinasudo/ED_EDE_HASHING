# Tablas Hash (Hash Tables)

## Definición y Conceptos

Una **tabla hash** es una estructura de datos que implementa un array asociativo, mapeando claves a valores usando una función hash. Permite acceso rápido a los datos mediante la clave.

### Características Principales

- **Acceso rápido**: O(1) promedio para insertar, buscar y eliminar
- **Función hash**: Convierte la clave en un índice del array
- **Colisiones**: Cuando dos claves mapean al mismo índice

## Función Hash

### Función Hash Ideal

Una función hash ideal debería:
1. **Distribución uniforme**: Distribuir las claves uniformemente
2. **Determinística**: Misma clave siempre produce mismo índice
3. **Rápida**: Calcularse en O(1)

### Funciones Hash Comunes

#### 1. Método de División
```
h(k) = k mod m
```
- `k`: clave
- `m`: tamaño de la tabla (preferiblemente primo)

#### 2. Método de Multiplicación
```
h(k) = floor(m * (k * A mod 1))
```
- `A`: constante (0 < A < 1), típicamente (√5 - 1)/2

#### 3. Hash para Strings
```cpp
int hash = 0;
for (char c : str) {
    hash = (hash * 31 + c) % capacidad;
}
```

## Resolución de Colisiones

### 1. Encadenamiento (Chaining)

Cada bucket contiene una lista enlazada de elementos.

**Ventajas:**
- Simple de implementar
- No hay límite en el número de elementos
- Factor de carga puede ser > 1

**Desventajas:**
- Memoria adicional para punteros
- Peor uso de caché

**Complejidad:**
- Promedio: O(1 + α) donde α = n/m (factor de carga)
- Peor caso: O(n) si todas las claves van al mismo bucket

**Archivo:** `src/tablas_hash/tabla_hash_encadenamiento.cpp`

### 2. Direccionamiento Abierto (Open Addressing)

Todos los elementos se almacenan directamente en el array.

**Métodos de sondeo (probing):**

#### Linear Probing
```
h(k, i) = (h'(k) + i) mod m
```
- Problema: clustering (agrupación)

#### Quadratic Probing
```
h(k, i) = (h'(k) + c1*i + c2*i²) mod m
```
- Reduce clustering pero puede no encontrar espacio

#### Double Hashing
```
h(k, i) = (h1(k) + i*h2(k)) mod m
```
- Mejor distribución, menos clustering

**Ventajas:**
- No requiere memoria adicional
- Mejor uso de caché
- Más simple en algunos casos

**Desventajas:**
- Factor de carga debe ser < 1
- Eliminación más compleja (marcar como eliminado)
- Puede tener clustering

**Complejidad:**
- Promedio: O(1/(1-α)) donde α es el factor de carga
- Peor caso: O(n)

**Archivo:** `src/tablas_hash/tabla_hash_abierto.cpp`

## Factor de Carga

El **factor de carga** α = n/m donde:
- `n`: número de elementos
- `m`: capacidad de la tabla

### Recomendaciones

- **Encadenamiento**: α puede ser > 1, pero idealmente < 2
- **Direccionamiento abierto**: α debe ser < 1, idealmente < 0.75

### Rehashing

Cuando el factor de carga es muy alto, se puede:
1. Crear una tabla más grande
2. Recalcular hash de todos los elementos
3. Insertarlos en la nueva tabla

## Análisis de Complejidad

| Operación | Promedio | Peor Caso |
|-----------|----------|-----------|
| Insertar  | O(1)     | O(n)      |
| Buscar    | O(1)     | O(n)      |
| Eliminar  | O(1)     | O(n)      |

*Asumiendo buena función hash y factor de carga razonable

## Aplicaciones Prácticas

1. **Diccionarios**: Implementación de mapas/diccionarios
2. **Cachés**: Memoria caché (LRU cache)
3. **Bases de datos**: Índices hash
4. **Compiladores**: Tabla de símbolos
5. **Detección de duplicados**: Encontrar elementos duplicados rápidamente

## Comparación: Encadenamiento vs Direccionamiento Abierto

| Aspecto | Encadenamiento | Direccionamiento Abierto |
|---------|----------------|--------------------------|
| Memoria adicional | Sí (punteros) | No |
| Factor de carga | Puede ser > 1 | Debe ser < 1 |
| Clustering | No | Sí (linear probing) |
| Eliminación | Simple | Compleja (marcar) |
| Uso de caché | Peor | Mejor |

## Ejercicios Sugeridos

1. Implementar una tabla hash que use rehashing automático
2. Implementar un caché LRU usando tabla hash
3. Encontrar todos los pares de elementos que suman un valor dado
4. Detectar si un array tiene elementos duplicados en O(n)
5. Implementar una tabla hash con función hash universal

/**
 * Ejemplo: Tabla Hash con Encadenamiento (Chaining)
 *
 * Una tabla hash es una estructura de datos que implementa un
 * array asociativo, mapeando claves a valores usando una función hash.
 *
 * Resolución de colisiones por Encadenamiento:
 * - Cada bucket contiene una lista enlazada de elementos
 * - Cuando hay colisión, se agrega a la lista del bucket
 * - Simple de implementar
 *
 * Función hash ideal:
 * - Distribución uniforme
 * - Determinística
 * - Rápida de calcular
 *
 * Función hash real:
 * - División: h(k) = k mod m
 * - Multiplicación: h(k) = floor(m * (k * A mod 1))
 * - Universal hashing para mejor distribución
 *
 * Complejidad (promedio):
 * - Insertar: O(1)
 * - Buscar: O(1)
 * - Eliminar: O(1)
 *
 * Complejidad (peor caso):
 * - Todas las operaciones: O(n) si todas las claves van al mismo bucket
 *
 * ═══════════════════════════════════════════════════════════════════
 * CRITERIOS PARA USAR UNA TABLA HASH
 * ═══════════════════════════════════════════════════════════════════
 *
 * Use una TABLA HASH cuando:
 *
 * 1. NECESITA BÚSQUEDA RÁPIDA:
 *    - Búsqueda, inserción y eliminación en O(1) promedio
 *    - Acceso rápido por clave
 *    - No necesita orden
 *
 * 2. MAPEO CLAVE-VALOR:
 *    - Asocia claves con valores
 *    - Necesita diccionario/mapeo eficiente
 *    - Implementación de mapas, sets, diccionarios
 *
 * 3. NO NECESITA ORDEN:
 *    - Los elementos no necesitan estar ordenados
 *    - El orden de inserción no importa
 *    - Solo importa la relación clave-valor
 *
 * 4. CASOS DE USO ESPECÍFICOS:
 *    ✓ Implementación de diccionarios/mapas
 *    ✓ Cachés (LRU cache, memoización)
 *    ✓ Índices en bases de datos
 *    ✓ Tabla de símbolos en compiladores
 *    ✓ Detección de duplicados
 *    ✓ Conteo de frecuencias
 *    ✓ Agrupación de datos por clave
 *    ✓ Lookup tables
 *
 * 5. FUNCIÓN HASH DISPONIBLE:
 *    - Puede definir una buena función hash para sus claves
 *    - Las claves son hashables
 *
 * NO use una TABLA HASH cuando:
 *
 * ✗ Necesita mantener orden de inserción (use LinkedHashMap)
 * ✗ Necesita elementos ordenados (use árbol balanceado)
 * ✗ Necesita rango queries (use árbol)
 * ✗ No tiene función hash adecuada
 * ✗ Las claves no son hashables
 * ✗ El espacio es extremadamente limitado
 *
 * ═══════════════════════════════════════════════════════════════════
 * EJEMPLO DE SITUACIÓN: Sistema de Caché de Páginas Web
 * ═══════════════════════════════════════════════════════════════════
 *
 * SITUACIÓN: Un servidor web necesita cachear páginas visitadas
 * frecuentemente. Cuando un usuario solicita una URL, el servidor
 * primero verifica si está en caché. Si está, la sirve inmediatamente.
 * Si no, la genera y la guarda en caché para futuras solicitudes.
 *
 * SOLUCIÓN CON TABLA HASH:
 *
 *   TablaHashEncadenamiento<string, string> cache;
 *
 *   // Usuario solicita página
 *   string url = "https://ejemplo.com/pagina1";
 *
 *   // Verificar si está en caché (búsqueda O(1))
 *   if (cache.existe(url)) {
 *       string contenido = cache.buscar(url); // O(1) - muy rápido
 *       cout << "Sirviendo desde caché: " << contenido << endl;
 *   } else {
 *       // Generar página (operación costosa)
 *       string contenido = generarPagina(url);
 *       cache.insertar(url, contenido); // O(1) - guardar en caché
 *       cout << "Página generada y cacheada" << endl;
 *   }
 *
 *   // Con 1,000,000 de URLs en caché:
 *   // - Búsqueda en lista: hasta 1,000,000 comparaciones
 *   // - Búsqueda en hash: promedio 1-2 comparaciones
 *
 * ¿POR QUÉ TABLA HASH ES PERFECTA AQUÍ?
 * - Búsqueda O(1) promedio - crítico para rendimiento
 * - URLs son buenas claves (fáciles de hashear)
 * - No necesita orden - solo existencia
 * - Escala bien con millones de entradas
 * - Mejora dramáticamente el tiempo de respuesta
 *
 * COMPARACIÓN: Con lista, buscar entre 1M URLs tomaría en promedio
 * 500,000 comparaciones. Con hash, solo 1-2 comparaciones.
 *
 * ═══════════════════════════════════════════════════════════════════
 * CRITERIOS: ENCADENAMIENTO vs DIRECCIONAMIENTO ABIERTO
 * ═══════════════════════════════════════════════════════════════════
 *
 * Use ENCADENAMIENTO cuando:
 *
 * ✓ Factor de carga puede ser > 1
 * ✓ No hay problema con memoria adicional (punteros)
 * ✓ Implementación más simple
 * ✓ Eliminación es simple
 * ✓ No hay clustering
 *
 * Use DIRECCIONAMIENTO ABIERTO cuando:
 *
 * ✓ Factor de carga debe ser < 1 (tamaño conocido)
 * ✓ Quiere mejor uso de caché (memoria contigua)
 * ✓ No quiere overhead de punteros
 * ✓ Memoria es limitada
 *
 * ═══════════════════════════════════════════════════════════════════
 */

#include <iostream>
#include <vector>
#include <list>
#include <stdexcept>

using namespace std;

namespace EstructurasDatos {

    template<typename K, typename V>
    class TablaHashEncadenamiento {
    private:
        struct ParClaveValor {
            K clave;
            V valor;

            ParClaveValor(const K& k, const V& v) : clave(k), valor(v) {}
        };

        vector<list<ParClaveValor>> buckets;  // Array de listas enlazadas
        int capacidad;
        int cantidad;

        /**
         * Función hash: método de división
         * Complejidad: O(1)
         */
        int hash(const K& clave) const {
            // Para enteros
            return clave % capacidad;
        }

        /**
         * Función hash para strings
         */
        int hashString(const string& clave) const {
            int hash = 0;
            for (char c : clave) {
                hash = (hash * 31 + c) % capacidad;
            }
            return hash;
        }

    public:
        /**
         * Constructor: Inicializa tabla hash
         * Complejidad: O(m) donde m es la capacidad
         */
        TablaHashEncadenamiento(int cap = 11) : capacidad(cap), cantidad(0) {
            buckets.resize(capacidad);
            cout << "Tabla hash creada con " << capacidad << " buckets" << endl;
        }

        /**
         * Inserta un par clave-valor
         * Complejidad: O(1) promedio, O(n) peor caso
         */
        void insertar(const K& clave, const V& valor) {
            int indice = hash(clave);

            // Verificar si la clave ya existe
            for (auto& par : buckets[indice]) {
                if (par.clave == clave) {
                    par.valor = valor;  // Actualizar valor existente
                    cout << "  Insertar: (" << clave << ", " << valor
                         << ") - actualizado en bucket " << indice << endl;
                    return;
                }
            }

            // Insertar nuevo par
            buckets[indice].push_back(ParClaveValor(clave, valor));
            cantidad++;
            cout << "  Insertar: (" << clave << ", " << valor
                 << ") en bucket " << indice << " (tamaño lista: "
                 << buckets[indice].size() << ")" << endl;
        }

        /**
         * Busca un valor por clave
         * Complejidad: O(1) promedio, O(n) peor caso
         */
        V buscar(const K& clave) const {
            int indice = hash(clave);

            for (const auto& par : buckets[indice]) {
                if (par.clave == clave) {
                    cout << "  Buscar: clave " << clave << " encontrada en bucket "
                         << indice << ", valor: " << par.valor << endl;
                    return par.valor;
                }
            }

            throw runtime_error("Error: Clave no encontrada");
        }

        /**
         * Verifica si existe una clave
         * Complejidad: O(1) promedio, O(n) peor caso
         */
        bool existe(const K& clave) const {
            int indice = hash(clave);

            for (const auto& par : buckets[indice]) {
                if (par.clave == clave) {
                    return true;
                }
            }
            return false;
        }

        /**
         * Elimina un par clave-valor
         * Complejidad: O(1) promedio, O(n) peor caso
         */
        bool eliminar(const K& clave) {
            int indice = hash(clave);

            for (auto it = buckets[indice].begin(); it != buckets[indice].end(); ++it) {
                if (it->clave == clave) {
                    buckets[indice].erase(it);
                    cantidad--;
                    cout << "  Eliminar: clave " << clave << " eliminada del bucket "
                         << indice << endl;
                    return true;
                }
            }

            cout << "  Eliminar: clave " << clave << " no encontrada" << endl;
            return false;
        }

        /**
         * Retorna el número de elementos
         * Complejidad: O(1)
         */
        int size() const {
            return cantidad;
        }

        /**
         * Retorna la capacidad
         * Complejidad: O(1)
         */
        int getCapacidad() const {
            return capacidad;
        }

        /**
         * Calcula el factor de carga
         * Complejidad: O(1)
         */
        double factorCarga() const {
            return capacidad > 0 ? (double)cantidad / capacidad : 0.0;
        }

        /**
         * Muestra estadísticas de la tabla hash
         * Complejidad: O(m) donde m es la capacidad
         */
        void mostrarEstadisticas() const {
            cout << "\n  Estadísticas de la tabla hash:" << endl;
            cout << "  Capacidad: " << capacidad << endl;
            cout << "  Elementos: " << cantidad << endl;
            cout << "  Factor de carga: " << factorCarga() << endl;

            int bucketsVacios = 0;
            int bucketsConUno = 0;
            int bucketsConMas = 0;
            int maxLongitud = 0;

            for (int i = 0; i < capacidad; i++) {
                int longitud = buckets[i].size();
                if (longitud == 0) {
                    bucketsVacios++;
                } else if (longitud == 1) {
                    bucketsConUno++;
                } else {
                    bucketsConMas++;
                }
                if (longitud > maxLongitud) {
                    maxLongitud = longitud;
                }
            }

            cout << "  Buckets vacíos: " << bucketsVacios << endl;
            cout << "  Buckets con 1 elemento: " << bucketsConUno << endl;
            cout << "  Buckets con >1 elemento (colisiones): " << bucketsConMas << endl;
            cout << "  Longitud máxima de lista: " << maxLongitud << endl;
        }

        /**
         * Muestra el contenido de la tabla hash
         * Complejidad: O(m + n) donde m es capacidad y n es cantidad
         */
        void mostrar() const {
            cout << "\n  Contenido de la tabla hash:" << endl;
            for (int i = 0; i < capacidad; i++) {
                if (!buckets[i].empty()) {
                    cout << "  Bucket[" << i << "]: ";
                    bool primero = true;
                    for (const auto& par : buckets[i]) {
                        if (!primero) cout << " → ";
                        cout << "(" << par.clave << ", " << par.valor << ")";
                        primero = false;
                    }
                    cout << endl;
                }
            }
        }
    };

} // namespace EstructurasDatos

// Ejemplo de uso
int main() {
    using namespace EstructurasDatos;

    cout << "═══════════════════════════════════════════════════════" << endl;
    cout << "  EJEMPLO: TABLA HASH CON ENCADENAMIENTO" << endl;
    cout << "═══════════════════════════════════════════════════════" << endl;
    cout << endl;

    TablaHashEncadenamiento<int, string> tabla(7);

    cout << "\n1. Insertando elementos:" << endl;
    tabla.insertar(10, "Diez");
    tabla.insertar(20, "Veinte");
    tabla.insertar(30, "Treinta");
    tabla.insertar(17, "Diecisiete");  // Colisión con 10 (ambos mod 7 = 3)
    tabla.insertar(24, "Veinticuatro"); // Colisión con 17
    tabla.insertar(5, "Cinco");
    tabla.insertar(12, "Doce");

    cout << "\n2. Mostrando contenido:" << endl;
    tabla.mostrar();

    cout << "\n3. Mostrando estadísticas:" << endl;
    tabla.mostrarEstadisticas();

    cout << "\n4. Buscando elementos:" << endl;
    try {
        string valor = tabla.buscar(10);
        cout << "  Valor encontrado: " << valor << endl;
    } catch (const exception& e) {
        cout << "  " << e.what() << endl;
    }

    try {
        tabla.buscar(100);
    } catch (const exception& e) {
        cout << "  " << e.what() << endl;
    }

    cout << "\n5. Verificando existencia:" << endl;
    cout << "  ¿Existe 17? " << (tabla.existe(17) ? "Sí" : "No") << endl;
    cout << "  ¿Existe 99? " << (tabla.existe(99) ? "Sí" : "No") << endl;

    cout << "\n6. Eliminando elementos:" << endl;
    tabla.eliminar(17);
    tabla.mostrar();

    cout << "\n7. Estadísticas después de eliminar:" << endl;
    tabla.mostrarEstadisticas();

    cout << "\n═══════════════════════════════════════════════════════" << endl;
    cout << "  Ejemplo completado" << endl;
    cout << "═══════════════════════════════════════════════════════" << endl;

    return 0;
}

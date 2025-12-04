/**
 * Ejemplo: Tabla Hash con Direccionamiento Abierto (Open Addressing)
 *
 * En direccionamiento abierto, todos los elementos se almacenan
 * directamente en el array de la tabla hash, sin listas enlazadas.
 *
 * Métodos de resolución de colisiones:
 * 1. Linear Probing: h(k, i) = (h'(k) + i) mod m
 * 2. Quadratic Probing: h(k, i) = (h'(k) + c1*i + c2*i²) mod m
 * 3. Double Hashing: h(k, i) = (h1(k) + i*h2(k)) mod m
 *
 * Ventajas sobre encadenamiento:
 * - No requiere memoria adicional para punteros
 * - Mejor uso de caché (datos contiguos)
 * - Más simple en algunos casos
 *
 * Desventajas:
 * - Factor de carga debe ser < 1 (tabla puede llenarse)
 * - Puede tener clustering (agrupación)
 * - Eliminación más compleja (marcar como eliminado)
 *
 * Complejidad (promedio):
 * - Insertar: O(1/(1-α)) donde α es el factor de carga
 * - Buscar: O(1/(1-α))
 * - Eliminar: O(1/(1-α))
 *
 * ═══════════════════════════════════════════════════════════════════
 * CRITERIOS: DIRECCIONAMIENTO ABIERTO - MÉTODOS DE SONDEÓ
 * ═══════════════════════════════════════════════════════════════════
 *
 * Use LINEAR PROBING cuando:
 *
 * ✓ Implementación más simple
 * ✓ Cache-friendly (localidad de referencia)
 * ✗ Puede tener clustering (agrupación)
 *
 * Use QUADRATIC PROBING cuando:
 *
 * ✓ Reduce clustering comparado con linear
 * ✓ Mejor distribución que linear
 * ✗ Puede no encontrar espacio aunque exista
 *
 * Use DOUBLE HASHING cuando:
 *
 * ✓ Mejor distribución (menos clustering)
 * ✓ Más uniforme que linear/quadratic
 * ✓ Recomendado para mejor rendimiento
 * ✗ Implementación ligeramente más compleja
 *
 * NOTA: Este ejemplo usa DOUBLE HASHING por su mejor rendimiento.
 *
 * ═══════════════════════════════════════════════════════════════════
 * EJEMPLO DE SITUACIÓN: Tabla de Símbolos en Compilador
 * ═══════════════════════════════════════════════════════════════════
 *
 * SITUACIÓN: Un compilador necesita mantener una tabla de símbolos
 * (variables, funciones, etc.) durante la compilación. Debe buscar
 * símbolos por nombre muy frecuentemente. El tamaño máximo de símbolos
 * es conocido (p. ej., 10,000 símbolos máximo en un programa).
 *
 * SOLUCIÓN CON TABLA HASH (DIRECCIONAMIENTO ABIERTO):
 *
 *   TablaHashAbierto<string, InfoSimbolo> tablaSimbolos(10007); // Primo
 *
 *   // Durante parsing, agregar símbolos
 *   tablaSimbolos.insertar("variable1", InfoSimbolo("int", "global"));
 *   tablaSimbolos.insertar("funcion1", InfoSimbolo("void", "public"));
 *
 *   // Durante análisis semántico, buscar símbolos (MUY frecuente)
 *   if (tablaSimbolos.existe("variable1")) {
 *       InfoSimbolo info = tablaSimbolos.buscar("variable1"); // O(1)
 *       // Verificar tipo, scope, etc.
 *   }
 *
 *   // Con 5,000 símbolos:
 *   // - Búsqueda en lista: promedio 2,500 comparaciones
 *   // - Búsqueda en hash: promedio 1-2 comparaciones
 *   // - Mejora de 1000x en velocidad
 *
 * ¿POR QUÉ DIRECCIONAMIENTO ABIERTO ES BUENO AQUÍ?
 * - Tamaño máximo conocido (programas tienen límite de símbolos)
 * - Mejor uso de caché (memoria contigua)
 * - Menos overhead que encadenamiento
 * - Búsquedas muy rápidas O(1) promedio
 * - Eliminación menos frecuente (símbolos se agregan, raramente se eliminan)
 *
 * COMPARACIÓN: Con lista, buscar entre 5,000 símbolos tomaría en promedio
 * 2,500 comparaciones. Con hash, solo 1-2 comparaciones.
 *
 * ═══════════════════════════════════════════════════════════════════
 */

#include <iostream>
#include <vector>
#include <stdexcept>
#include <iomanip>

using namespace std;

namespace EstructurasDatos {

    enum EstadoCelda {
        VACIA,
        OCUPADA,
        ELIMINADA
    };

    template<typename K, typename V>
    class TablaHashAbierto {
    private:
        struct Celda {
            K clave;
            V valor;
            EstadoCelda estado;

            Celda() : estado(VACIA) {}
        };

        vector<Celda> tabla;
        int capacidad;
        int cantidad;

        /**
         * Función hash primaria
         */
        int hash1(const K& clave) const {
            return clave % capacidad;
        }

        /**
         * Función hash secundaria para double hashing
         */
        int hash2(const K& clave) const {
            return 7 - (clave % 7);  // Debe ser primo y < capacidad
        }

        /**
         * Linear Probing
         */
        int linearProbing(const K& clave, int i) const {
            return (hash1(clave) + i) % capacidad;
        }

        /**
         * Quadratic Probing
         */
        int quadraticProbing(const K& clave, int i) const {
            int c1 = 1, c2 = 1;
            return (hash1(clave) + c1 * i + c2 * i * i) % capacidad;
        }

        /**
         * Double Hashing
         */
        int doubleHashing(const K& clave, int i) const {
            return (hash1(clave) + i * hash2(clave)) % capacidad;
        }

        /**
         * Busca una posición para insertar o buscar
         * @param clave Clave a buscar/insertar
         * @param insertar true para insertar, false para buscar
         * @return Índice encontrado o -1 si no hay espacio (solo insertar)
         */
        int buscarPosicion(const K& clave, bool insertar) {
            int intento = 0;
            int primeraEliminada = -1;

            while (intento < capacidad) {
                // Usar double hashing (más eficiente)
                int indice = doubleHashing(clave, intento);

                if (tabla[indice].estado == VACIA) {
                    if (insertar && primeraEliminada != -1) {
                        return primeraEliminada;  // Reutilizar celda eliminada
                    }
                    return indice;
                } else if (tabla[indice].estado == ELIMINADA) {
                    if (primeraEliminada == -1) {
                        primeraEliminada = indice;
                    }
                    if (!insertar && tabla[indice].clave == clave) {
                        // En búsqueda, las celdas eliminadas no cuentan
                        intento++;
                        continue;
                    }
                } else if (tabla[indice].estado == OCUPADA) {
                    if (tabla[indice].clave == clave) {
                        return indice;  // Clave encontrada
                    }
                }

                intento++;
            }

            return insertar ? primeraEliminada : -1;
        }

    public:
        /**
         * Constructor: Inicializa tabla hash
         */
        TablaHashAbierto(int cap = 11) : capacidad(cap), cantidad(0) {
            tabla.resize(capacidad);
            cout << "Tabla hash (direccionamiento abierto) creada con capacidad "
                 << capacidad << endl;
        }

        /**
         * Inserta un par clave-valor
         * Complejidad: O(1/(1-α)) promedio
         */
        void insertar(const K& clave, const V& valor) {
            if (cantidad >= capacidad * 0.75) {  // Factor de carga > 0.75
                cout << "  [ADVERTENCIA] Factor de carga alto: "
                     << (double)cantidad / capacidad << endl;
            }

            int indice = buscarPosicion(clave, true);

            if (indice == -1) {
                throw runtime_error("Error: Tabla hash llena");
            }

            if (tabla[indice].estado == OCUPADA && tabla[indice].clave == clave) {
                // Actualizar valor existente
                tabla[indice].valor = valor;
                cout << "  Insertar: (" << clave << ", " << valor
                     << ") - actualizado en posición " << indice << endl;
            } else {
                // Insertar nuevo
                tabla[indice].clave = clave;
                tabla[indice].valor = valor;
                tabla[indice].estado = OCUPADA;
                cantidad++;
                cout << "  Insertar: (" << clave << ", " << valor
                     << ") en posición " << indice << " (intentos: "
                     << buscarPosicion(clave, false) << ")" << endl;
            }
        }

        /**
         * Busca un valor por clave
         * Complejidad: O(1/(1-α)) promedio
         */
        V buscar(const K& clave) const {
            TablaHashAbierto* noConst = const_cast<TablaHashAbierto*>(this);
            int indice = noConst->buscarPosicion(clave, false);

            if (indice == -1 || tabla[indice].estado != OCUPADA) {
                throw runtime_error("Error: Clave no encontrada");
            }

            cout << "  Buscar: clave " << clave << " encontrada en posición "
                 << indice << ", valor: " << tabla[indice].valor << endl;
            return tabla[indice].valor;
        }

        /**
         * Verifica si existe una clave
         */
        bool existe(const K& clave) const {
            TablaHashAbierto* noConst = const_cast<TablaHashAbierto*>(this);
            int indice = noConst->buscarPosicion(clave, false);
            return indice != -1 && tabla[indice].estado == OCUPADA;
        }

        /**
         * Elimina un par clave-valor
         * Complejidad: O(1/(1-α)) promedio
         */
        bool eliminar(const K& clave) {
            int indice = buscarPosicion(clave, false);

            if (indice == -1 || tabla[indice].estado != OCUPADA) {
                cout << "  Eliminar: clave " << clave << " no encontrada" << endl;
                return false;
            }

            tabla[indice].estado = ELIMINADA;
            cantidad--;
            cout << "  Eliminar: clave " << clave << " eliminada (marcada) en posición "
                 << indice << endl;
            return true;
        }

        int size() const {
            return cantidad;
        }

        int getCapacidad() const {
            return capacidad;
        }

        double factorCarga() const {
            return capacidad > 0 ? (double)cantidad / capacidad : 0.0;
        }

        /**
         * Muestra el contenido de la tabla hash
         */
        void mostrar() const {
            cout << "\n  Contenido de la tabla hash:" << endl;
            cout << "  Índice | Estado    | Clave | Valor" << endl;
            cout << "  -------|-----------|-------|------" << endl;

            for (int i = 0; i < capacidad; i++) {
                cout << "  " << setw(5) << i << " | ";

                if (tabla[i].estado == VACIA) {
                    cout << "VACÍA    |       |" << endl;
                } else if (tabla[i].estado == ELIMINADA) {
                    cout << "ELIMINADA|       |" << endl;
                } else {
                    cout << "OCUPADA  | " << setw(5) << tabla[i].clave
                         << " | " << tabla[i].valor << endl;
                }
            }
        }

        /**
         * Muestra estadísticas
         */
        void mostrarEstadisticas() const {
            cout << "\n  Estadísticas:" << endl;
            cout << "  Capacidad: " << capacidad << endl;
            cout << "  Elementos: " << cantidad << endl;
            cout << "  Factor de carga: " << factorCarga() << endl;

            int vacias = 0, ocupadas = 0, eliminadas = 0;
            for (int i = 0; i < capacidad; i++) {
                if (tabla[i].estado == VACIA) vacias++;
                else if (tabla[i].estado == OCUPADA) ocupadas++;
                else eliminadas++;
            }

            cout << "  Celdas vacías: " << vacias << endl;
            cout << "  Celdas ocupadas: " << ocupadas << endl;
            cout << "  Celdas eliminadas: " << eliminadas << endl;
        }
    };

} // namespace EstructurasDatos

// Ejemplo de uso
int main() {
    using namespace EstructurasDatos;

    cout << "═══════════════════════════════════════════════════════" << endl;
    cout << "  EJEMPLO: TABLA HASH CON DIRECCIONAMIENTO ABIERTO" << endl;
    cout << "═══════════════════════════════════════════════════════" << endl;
    cout << endl;

    TablaHashAbierto<int, string> tabla(11);

    cout << "\n1. Insertando elementos:" << endl;
    tabla.insertar(10, "Diez");
    tabla.insertar(20, "Veinte");
    tabla.insertar(30, "Treinta");
    tabla.insertar(21, "Veintiuno");  // Colisión con 10
    tabla.insertar(32, "Treintaydos"); // Posible colisión
    tabla.insertar(5, "Cinco");
    tabla.insertar(16, "Dieciséis"); // Colisión con 5

    cout << "\n2. Mostrando contenido:" << endl;
    tabla.mostrar();

    cout << "\n3. Mostrando estadísticas:" << endl;
    tabla.mostrarEstadisticas();

    cout << "\n4. Buscando elementos:" << endl;
    try {
        string valor = tabla.buscar(10);
    } catch (const exception& e) {
        cout << "  " << e.what() << endl;
    }

    cout << "\n5. Eliminando elementos:" << endl;
    tabla.eliminar(20);
    tabla.mostrar();

    cout << "\n6. Insertando después de eliminar (reutiliza celda eliminada):" << endl;
    tabla.insertar(31, "Treintayuno");
    tabla.mostrar();

    cout << "\n7. Estadísticas finales:" << endl;
    tabla.mostrarEstadisticas();

    cout << "\n═══════════════════════════════════════════════════════" << endl;
    cout << "  Ejemplo completado" << endl;
    cout << "═══════════════════════════════════════════════════════" << endl;

    return 0;
}

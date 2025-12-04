/**
 * Ejemplo: Lista Enlazada Simple
 *
 * Una lista enlazada es una estructura de datos donde cada elemento
 * (nodo) contiene datos y una referencia al siguiente nodo.
 *
 * Ventajas:
 * - Inserción y eliminación eficientes O(1) en posición conocida
 * - Tamaño dinámico
 * - No requiere memoria contigua
 *
 * Desventajas:
 * - No hay acceso aleatorio (O(n) para acceder a un elemento)
 * - Overhead de memoria por punteros
 * - Búsqueda es O(n)
 *
 * Operaciones principales:
 * - insert: Insertar elemento
 * - remove: Eliminar elemento
 * - search: Buscar elemento
 * - display: Mostrar lista
 *
 * Complejidad:
 * - Inserción al inicio: O(1)
 * - Inserción al final: O(n) o O(1) si mantenemos puntero al final
 * - Eliminación: O(1) si tenemos puntero al nodo, O(n) si buscamos
 * - Búsqueda: O(n)
 * - Acceso por índice: O(n)
 *
 * ═══════════════════════════════════════════════════════════════════
 * CRITERIOS PARA USAR UNA LISTA ENLAZADA
 * ═══════════════════════════════════════════════════════════════════
 *
 * Use una LISTA ENLAZADA cuando:
 *
 * 1. TAMAÑO DINÁMICO Y VARIABLE:
 *    - No conoce el tamaño máximo de antemano
 *    - El tamaño cambia frecuentemente
 *    - No quiere desperdiciar memoria
 *
 * 2. INSERCIÓN/ELIMINACIÓN FRECUENTE:
 *    - Inserta o elimina elementos frecuentemente
 *    - Especialmente al inicio o en posición conocida
 *    - O(1) para inserción/eliminación si tiene el nodo
 *
 * 3. NO NECESITA ACCESO ALEATORIO:
 *    - No necesita acceder a elementos por índice frecuentemente
 *    - Recorre la lista secuencialmente
 *
 * 4. MEMORIA NO CONTIGUA ES ACEPTABLE:
 *    - No requiere que los elementos estén en memoria contigua
 *    - Overhead de punteros no es problema
 *
 * 5. CASOS DE USO ESPECÍFICOS:
 *    ✓ Implementación de pilas y colas
 *    ✓ Listas dinámicas sin tamaño fijo
 *    ✓ Cuando el tamaño cambia constantemente
 *    ✓ Estructuras de datos más complejas (árboles, grafos)
 *    ✓ Cuando redimensionar arrays es costoso
 *
 * NO use una LISTA ENLAZADA cuando:
 *
 * ✗ Necesita acceso aleatorio frecuente (use array/vector)
 * ✗ El tamaño es fijo o predecible (use array)
 * ✗ Necesita búsqueda rápida (use tabla hash o árbol)
 * ✗ El overhead de memoria es crítico
 * ✗ Necesita buen rendimiento de caché (arrays son mejores)
 *
 * ═══════════════════════════════════════════════════════════════════
 * EJEMPLO DE SITUACIÓN: Playlist de Música Dinámica
 * ═══════════════════════════════════════════════════════════════════
 *
 * SITUACIÓN: Un reproductor de música necesita mantener una playlist
 * donde los usuarios pueden agregar/eliminar canciones en cualquier
 * momento. El tamaño de la playlist cambia constantemente y no se
 * conoce de antemano.
 *
 * SOLUCIÓN CON LISTA ENLAZADA:
 *
 *   ListaSimple<string> playlist;
 *
 *   // Agregar canciones
 *   playlist.insertarFinal("Canción 1");
 *   playlist.insertarFinal("Canción 2");
 *   playlist.insertarFinal("Canción 3");
 *
 *   // Usuario agrega canción al inicio (última agregada)
 *   playlist.insertarInicio("Canción Nueva"); // O(1) - muy rápido
 *
 *   // Usuario elimina una canción que no le gusta
 *   playlist.eliminar("Canción 2"); // O(n) pero aceptable para playlists
 *
 *   // Reproducir en orden
 *   for (int i = 0; i < playlist.size(); i++) {
 *       cout << "Reproduciendo: " << playlist.obtener(i) << endl;
 *   }
 *
 * ¿POR QUÉ LISTA ENLAZADA ES PERFECTA AQUÍ?
 * - Tamaño dinámico (no hay límite fijo)
 * - Inserción al inicio es O(1) - muy común en playlists
 * - Eliminación es eficiente cuando se tiene el nodo
 * - No desperdicia memoria (solo lo que se usa)
 * - Fácil de reorganizar (mover canciones)
 *
 * COMPARACIÓN: Si usáramos array, insertar al inicio requeriría
 * desplazar todas las canciones O(n), mientras que lista solo O(1)
 *
 * ═══════════════════════════════════════════════════════════════════
 */

#include <iostream>
#include <stdexcept>

using namespace std;

namespace EstructurasDatos {

    template<typename T>
    class ListaSimple {
    private:
        /**
         * Nodo de la lista enlazada
         */
        struct Nodo {
            T dato;
            Nodo* siguiente;

            Nodo(const T& valor) : dato(valor), siguiente(nullptr) {}
        };

        Nodo* cabeza;       // Puntero al primer nodo
        int tamano;         // Cantidad de elementos

    public:
        /**
         * Constructor: Inicializa una lista vacía
         * Complejidad: O(1)
         */
        ListaSimple() : cabeza(nullptr), tamano(0) {
            cout << "Lista enlazada simple creada" << endl;
        }

        /**
         * Destructor: Libera todos los nodos
         * Complejidad: O(n)
         */
        ~ListaSimple() {
            while (cabeza != nullptr) {
                Nodo* temp = cabeza;
                cabeza = cabeza->siguiente;
                delete temp;
            }
        }

        /**
         * Inserta un elemento al inicio de la lista
         * Complejidad: O(1)
         */
        void insertarInicio(const T& elemento) {
            Nodo* nuevoNodo = new Nodo(elemento);
            nuevoNodo->siguiente = cabeza;
            cabeza = nuevoNodo;
            tamano++;
            cout << "  Insertar al inicio: " << elemento << endl;
        }

        /**
         * Inserta un elemento al final de la lista
         * Complejidad: O(n)
         */
        void insertarFinal(const T& elemento) {
            Nodo* nuevoNodo = new Nodo(elemento);

            if (cabeza == nullptr) {
                cabeza = nuevoNodo;
            } else {
                Nodo* actual = cabeza;
                while (actual->siguiente != nullptr) {
                    actual = actual->siguiente;
                }
                actual->siguiente = nuevoNodo;
            }
            tamano++;
            cout << "  Insertar al final: " << elemento << endl;
        }

        /**
         * Inserta un elemento después de un valor específico
         * Complejidad: O(n)
         */
        void insertarDespues(const T& valor, const T& nuevoElemento) {
            Nodo* actual = cabeza;
            while (actual != nullptr && actual->dato != valor) {
                actual = actual->siguiente;
            }

            if (actual == nullptr) {
                throw runtime_error("Error: Valor no encontrado");
            }

            Nodo* nuevoNodo = new Nodo(nuevoElemento);
            nuevoNodo->siguiente = actual->siguiente;
            actual->siguiente = nuevoNodo;
            tamano++;
            cout << "  Insertar " << nuevoElemento << " después de " << valor << endl;
        }

        /**
         * Elimina el primer elemento con el valor dado
         * Complejidad: O(n)
         */
        bool eliminar(const T& valor) {
            if (cabeza == nullptr) {
                return false;
            }

            // Caso especial: eliminar el primer nodo
            if (cabeza->dato == valor) {
                Nodo* temp = cabeza;
                cabeza = cabeza->siguiente;
                delete temp;
                tamano--;
                cout << "  Eliminar: " << valor << " (encontrado al inicio)" << endl;
                return true;
            }

            // Buscar el nodo a eliminar
            Nodo* actual = cabeza;
            while (actual->siguiente != nullptr && actual->siguiente->dato != valor) {
                actual = actual->siguiente;
            }

            if (actual->siguiente == nullptr) {
                cout << "  Eliminar: " << valor << " (no encontrado)" << endl;
                return false;
            }

            Nodo* nodoAEliminar = actual->siguiente;
            actual->siguiente = nodoAEliminar->siguiente;
            delete nodoAEliminar;
            tamano--;
            cout << "  Eliminar: " << valor << " (encontrado)" << endl;
            return true;
        }

        /**
         * Busca un elemento en la lista
         * Complejidad: O(n)
         */
        bool buscar(const T& valor) const {
            Nodo* actual = cabeza;
            int posicion = 0;

            while (actual != nullptr) {
                if (actual->dato == valor) {
                    cout << "  Buscar: " << valor << " encontrado en posición " << posicion << endl;
                    return true;
                }
                actual = actual->siguiente;
                posicion++;
            }

            cout << "  Buscar: " << valor << " no encontrado" << endl;
            return false;
        }

        /**
         * Obtiene el elemento en una posición específica
         * Complejidad: O(n)
         */
        T obtener(int indice) const {
            if (indice < 0 || indice >= tamano) {
                throw runtime_error("Error: Índice fuera de rango");
            }

            Nodo* actual = cabeza;
            for (int i = 0; i < indice; i++) {
                actual = actual->siguiente;
            }

            return actual->dato;
        }

        /**
         * Verifica si la lista está vacía
         * Complejidad: O(1)
         */
        bool empty() const {
            return cabeza == nullptr;
        }

        /**
         * Retorna el número de elementos
         * Complejidad: O(1)
         */
        int size() const {
            return tamano;
        }

        /**
         * Muestra el contenido de la lista
         * Complejidad: O(n)
         */
        void mostrar() const {
            if (empty()) {
                cout << "  Lista vacía" << endl;
                return;
            }

            cout << "  Lista enlazada: ";
            Nodo* actual = cabeza;
            while (actual != nullptr) {
                cout << actual->dato;
                if (actual->siguiente != nullptr) {
                    cout << " → ";
                }
                actual = actual->siguiente;
            }
            cout << " → NULL" << endl;
            cout << "  Tamaño: " << tamano << endl;
        }
    };

} // namespace EstructurasDatos

// Ejemplo de uso
int main() {
    using namespace EstructurasDatos;

    cout << "═══════════════════════════════════════════════════════" << endl;
    cout << "  EJEMPLO: LISTA ENLAZADA SIMPLE" << endl;
    cout << "═══════════════════════════════════════════════════════" << endl;
    cout << endl;

    ListaSimple<int> lista;

    cout << "\n1. Insertando elementos al inicio:" << endl;
    lista.insertarInicio(30);
    lista.insertarInicio(20);
    lista.insertarInicio(10);
    lista.mostrar();

    cout << "\n2. Insertando elementos al final:" << endl;
    lista.insertarFinal(40);
    lista.insertarFinal(50);
    lista.mostrar();

    cout << "\n3. Insertando después de un valor:" << endl;
    lista.insertarDespues(30, 35);
    lista.mostrar();

    cout << "\n4. Buscando elementos:" << endl;
    lista.buscar(30);
    lista.buscar(100);

    cout << "\n5. Obteniendo elemento por índice:" << endl;
    cout << "  Elemento en índice 2: " << lista.obtener(2) << endl;
    cout << "  Elemento en índice 0: " << lista.obtener(0) << endl;

    cout << "\n6. Eliminando elementos:" << endl;
    lista.eliminar(20);
    lista.mostrar();
    lista.eliminar(50);
    lista.mostrar();
    lista.eliminar(10);
    lista.mostrar();

    cout << "\n7. Estado final:" << endl;
    lista.mostrar();

    cout << "\n═══════════════════════════════════════════════════════" << endl;
    cout << "  Ejemplo completado" << endl;
    cout << "═══════════════════════════════════════════════════════" << endl;

    return 0;
}

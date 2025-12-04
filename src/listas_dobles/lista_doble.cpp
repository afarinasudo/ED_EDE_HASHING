/**
 * Ejemplo: Lista Doblemente Enlazada
 *
 * Una lista doblemente enlazada es una lista donde cada nodo tiene
 * referencias tanto al siguiente como al anterior nodo.
 *
 * Ventajas sobre lista simple:
 * - Puede recorrer en ambas direcciones
 * - Eliminación más eficiente (O(1) si tenemos el nodo)
 * - Inserción antes de un nodo es O(1)
 *
 * Desventajas:
 * - Más memoria por nodo (dos punteros)
 * - Operaciones ligeramente más complejas
 *
 * Operaciones principales:
 * - insert: Insertar elemento
 * - remove: Eliminar elemento
 * - search: Buscar elemento
 * - displayForward/displayBackward: Mostrar en ambas direcciones
 *
 * Complejidad:
 * - Inserción: O(1) si tenemos el nodo, O(n) si buscamos
 * - Eliminación: O(1) si tenemos el nodo, O(n) si buscamos
 * - Búsqueda: O(n)
 *
 * ═══════════════════════════════════════════════════════════════════
 * CRITERIOS: LISTA SIMPLE vs LISTA DOBLEMENTE ENLAZADA
 * ═══════════════════════════════════════════════════════════════════
 *
 * Use LISTA DOBLEMENTE ENLAZADA cuando:
 *
 * 1. NECESITA RECORRER EN AMBAS DIRECCIONES:
 *    - Recorrer hacia atrás es frecuente
 *    - Necesita acceso bidireccional
 *
 * 2. ELIMINACIÓN EFICIENTE:
 *    - Tiene el nodo y necesita eliminarlo en O(1)
 *    - No necesita buscar el nodo anterior
 *
 * 3. INSERCIÓN ANTES DE UN NODO:
 *    - Necesita insertar antes de un nodo conocido en O(1)
 *    - Sin necesidad de buscar el nodo anterior
 *
 * 4. CASOS DE USO ESPECÍFICOS:
 *    ✓ Navegadores web (historial adelante/atrás)
 *    ✓ Editores de texto (deshacer/rehacer)
 *    ✓ Implementación de deque (double-ended queue)
 *    ✓ Cuando eliminar nodos es frecuente
 *    ✓ Estructuras que requieren navegación bidireccional
 *
 * Use LISTA SIMPLE cuando:
 *
 * ✓ Solo necesita recorrer hacia adelante
 * ✓ Quiere ahorrar memoria (un puntero menos por nodo)
 * ✓ La eliminación no es tan frecuente
 * ✓ La inserción siempre es al inicio o final
 *
 * ═══════════════════════════════════════════════════════════════════
 * EJEMPLO DE SITUACIÓN: Historial de Navegación en Navegador Web
 * ═══════════════════════════════════════════════════════════════════
 *
 * SITUACIÓN: Un navegador web necesita mantener un historial de
 * páginas visitadas. El usuario puede navegar hacia adelante y hacia
 * atrás. Cuando el usuario está en medio del historial y visita una
 * nueva página, se eliminan todas las páginas "futuras".
 *
 * SOLUCIÓN CON LISTA DOBLEMENTE ENLAZADA:
 *
 *   ListaDoble<string> historial;
 *   Nodo* paginaActual = nullptr;
 *
 *   // Usuario visita páginas
 *   historial.insertarFinal("google.com");
 *   historial.insertarFinal("wikipedia.org");
 *   paginaActual = historial.cola; // Página actual
 *
 *   // Usuario presiona "Atrás"
 *   if (paginaActual->anterior != nullptr) {
 *       paginaActual = paginaActual->anterior; // O(1) - muy rápido
 *       cout << "Navegando a: " << paginaActual->dato << endl;
 *   }
 *
 *   // Usuario presiona "Adelante"
 *   if (paginaActual->siguiente != nullptr) {
 *       paginaActual = paginaActual->siguiente; // O(1) - muy rápido
 *       cout << "Navegando a: " << paginaActual->dato << endl;
 *   }
 *
 *   // Usuario visita nueva página (elimina futuras)
 *   while (paginaActual->siguiente != nullptr) {
 *       historial.eliminar(paginaActual->siguiente->dato); // O(1) con nodo
 *   }
 *   historial.insertarFinal("nueva-pagina.com");
 *
 * ¿POR QUÉ LISTA DOBLE ES PERFECTA AQUÍ?
 * - Navegación bidireccional O(1) en ambas direcciones
 * - Eliminación eficiente cuando se tiene el nodo
 * - Puede recorrer hacia atrás sin problemas
 * - Implementa exactamente el comportamiento de navegadores reales
 *
 * COMPARACIÓN: Con lista simple, navegar atrás requeriría recorrer
 * desde el inicio O(n), mientras que lista doble solo O(1)
 *
 * ═══════════════════════════════════════════════════════════════════
 */

#include <iostream>
#include <stdexcept>

using namespace std;

namespace EstructurasDatos {

    template<typename T>
    class ListaDoble {
    private:
        struct Nodo {
            T dato;
            Nodo* anterior;
            Nodo* siguiente;

            Nodo(const T& valor) : dato(valor), anterior(nullptr), siguiente(nullptr) {}
        };

        Nodo* cabeza;
        Nodo* cola;
        int tamano;

    public:
        /**
         * Constructor: Inicializa una lista vacía
         * Complejidad: O(1)
         */
        ListaDoble() : cabeza(nullptr), cola(nullptr), tamano(0) {
            cout << "Lista doblemente enlazada creada" << endl;
        }

        /**
         * Destructor: Libera todos los nodos
         * Complejidad: O(n)
         */
        ~ListaDoble() {
            Nodo* actual = cabeza;
            while (actual != nullptr) {
                Nodo* temp = actual;
                actual = actual->siguiente;
                delete temp;
            }
        }

        /**
         * Inserta un elemento al inicio
         * Complejidad: O(1)
         */
        void insertarInicio(const T& elemento) {
            Nodo* nuevoNodo = new Nodo(elemento);

            if (cabeza == nullptr) {
                cabeza = cola = nuevoNodo;
            } else {
                nuevoNodo->siguiente = cabeza;
                cabeza->anterior = nuevoNodo;
                cabeza = nuevoNodo;
            }
            tamano++;
            cout << "  Insertar al inicio: " << elemento << endl;
        }

        /**
         * Inserta un elemento al final
         * Complejidad: O(1)
         */
        void insertarFinal(const T& elemento) {
            Nodo* nuevoNodo = new Nodo(elemento);

            if (cola == nullptr) {
                cabeza = cola = nuevoNodo;
            } else {
                nuevoNodo->anterior = cola;
                cola->siguiente = nuevoNodo;
                cola = nuevoNodo;
            }
            tamano++;
            cout << "  Insertar al final: " << elemento << endl;
        }

        /**
         * Inserta después de un valor específico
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
            nuevoNodo->anterior = actual;

            if (actual->siguiente != nullptr) {
                actual->siguiente->anterior = nuevoNodo;
            } else {
                cola = nuevoNodo;  // Actualizar cola si insertamos al final
            }
            actual->siguiente = nuevoNodo;
            tamano++;
            cout << "  Insertar " << nuevoElemento << " después de " << valor << endl;
        }

        /**
         * Elimina el primer nodo con el valor dado
         * Complejidad: O(n)
         */
        bool eliminar(const T& valor) {
            Nodo* actual = cabeza;

            while (actual != nullptr && actual->dato != valor) {
                actual = actual->siguiente;
            }

            if (actual == nullptr) {
                cout << "  Eliminar: " << valor << " (no encontrado)" << endl;
                return false;
            }

            // Actualizar punteros
            if (actual->anterior != nullptr) {
                actual->anterior->siguiente = actual->siguiente;
            } else {
                cabeza = actual->siguiente;  // Era el primer nodo
            }

            if (actual->siguiente != nullptr) {
                actual->siguiente->anterior = actual->anterior;
            } else {
                cola = actual->anterior;  // Era el último nodo
            }

            delete actual;
            tamano--;
            cout << "  Eliminar: " << valor << " (encontrado)" << endl;
            return true;
        }

        /**
         * Busca un elemento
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

        bool empty() const {
            return cabeza == nullptr;
        }

        int size() const {
            return tamano;
        }

        /**
         * Muestra la lista de inicio a fin
         * Complejidad: O(n)
         */
        void mostrarForward() const {
            if (empty()) {
                cout << "  Lista vacía" << endl;
                return;
            }

            cout << "  Lista (adelante): NULL ↔ ";
            Nodo* actual = cabeza;
            while (actual != nullptr) {
                cout << actual->dato;
                if (actual->siguiente != nullptr) {
                    cout << " ↔ ";
                }
                actual = actual->siguiente;
            }
            cout << " ↔ NULL" << endl;
            cout << "  Tamaño: " << tamano << endl;
        }

        /**
         * Muestra la lista de fin a inicio
         * Complejidad: O(n)
         */
        void mostrarBackward() const {
            if (empty()) {
                cout << "  Lista vacía" << endl;
                return;
            }

            cout << "  Lista (atrás): NULL ↔ ";
            Nodo* actual = cola;
            while (actual != nullptr) {
                cout << actual->dato;
                if (actual->anterior != nullptr) {
                    cout << " ↔ ";
                }
                actual = actual->anterior;
            }
            cout << " ↔ NULL" << endl;
        }
    };

} // namespace EstructurasDatos

// Ejemplo de uso
int main() {
    using namespace EstructurasDatos;

    cout << "═══════════════════════════════════════════════════════" << endl;
    cout << "  EJEMPLO: LISTA DOBLEMENTE ENLAZADA" << endl;
    cout << "═══════════════════════════════════════════════════════" << endl;
    cout << endl;

    ListaDoble<int> lista;

    cout << "\n1. Insertando elementos al inicio:" << endl;
    lista.insertarInicio(30);
    lista.insertarInicio(20);
    lista.insertarInicio(10);
    lista.mostrarForward();

    cout << "\n2. Insertando elementos al final:" << endl;
    lista.insertarFinal(40);
    lista.insertarFinal(50);
    lista.mostrarForward();

    cout << "\n3. Mostrando en dirección hacia adelante:" << endl;
    lista.mostrarForward();

    cout << "\n4. Mostrando en dirección hacia atrás:" << endl;
    lista.mostrarBackward();

    cout << "\n5. Insertando después de un valor:" << endl;
    lista.insertarDespues(30, 35);
    lista.mostrarForward();

    cout << "\n6. Buscando elementos:" << endl;
    lista.buscar(35);
    lista.buscar(100);

    cout << "\n7. Eliminando elementos:" << endl;
    lista.eliminar(20);
    lista.mostrarForward();
    lista.eliminar(10);
    lista.mostrarForward();
    lista.eliminar(50);
    lista.mostrarForward();

    cout << "\n8. Ventaja: recorrer hacia atrás después de eliminar:" << endl;
    lista.mostrarBackward();

    cout << "\n═══════════════════════════════════════════════════════" << endl;
    cout << "  Ejemplo completado" << endl;
    cout << "═══════════════════════════════════════════════════════" << endl;

    return 0;
}

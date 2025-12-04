/**
 * Ejemplo: Lista Enlazada con Nodo Centinela (Sentinel Node)
 *
 * Un nodo centinela es un nodo especial que se coloca al inicio
 * (y a veces al final) de la lista para simplificar las operaciones.
 *
 * Ventajas del nodo centinela:
 * - Elimina casos especiales (lista vacía, insertar al inicio)
 * - Código más simple y uniforme
 * - Menos errores por olvidar casos especiales
 *
 * El nodo centinela:
 * - No contiene datos válidos (o contiene un valor especial)
 * - Siempre existe, incluso en listas vacías
 * - Simplifica inserción y eliminación
 *
 * Complejidad: Igual que lista simple, pero código más simple
 *
 * ═══════════════════════════════════════════════════════════════════
 * CRITERIOS: LISTA SIMPLE vs LISTA CON CENTINELA
 * ═══════════════════════════════════════════════════════════════════
 *
 * Use LISTA CON CENTINELA cuando:
 *
 * ✓ Quiere simplificar el código
 * ✓ Evitar casos especiales (lista vacía, insertar al inicio)
 * ✓ Reducir errores de programación
 * ✓ Código más uniforme y mantenible
 * ✓ El overhead de un nodo extra no es problema
 *
 * Use LISTA SIMPLE cuando:
 *
 * ✓ Quiere ahorrar memoria (un nodo menos)
 * ✓ El código con casos especiales es aceptable
 * ✓ Implementación más directa
 *
 * ═══════════════════════════════════════════════════════════════════
 * EJEMPLO DE SITUACIÓN: Implementación de Estructura de Datos
 * ═══════════════════════════════════════════════════════════════════
 *
 * SITUACIÓN: Estás implementando una lista enlazada que será base
 * para otras estructuras más complejas. Quieres código simple,
 * sin casos especiales, y fácil de mantener y depurar.
 *
 * SOLUCIÓN CON NODO CENTINELA:
 *
 *   ListaCentinela<int> lista;
 *
 *   // TODAS las operaciones son uniformes:
 *
 *   // Insertar en lista vacía - mismo código que lista con elementos
 *   lista.insertarInicio(10); // No necesita verificar si está vacía
 *
 *   // Insertar en lista con elementos - mismo código
 *   lista.insertarInicio(20); // Código idéntico
 *
 *   // Eliminar - siempre busca desde centinela->siguiente
 *   lista.eliminar(10); // No necesita caso especial para primer elemento
 *
 * ¿POR QUÉ CENTINELA ES ÚTIL AQUÍ?
 * - Elimina TODOS los casos especiales (lista vacía, primer elemento)
 * - Código más simple y uniforme
 * - Menos errores de programación
 * - Más fácil de mantener y depurar
 * - Mismo rendimiento O(1) para operaciones
 *
 * COMPARACIÓN: Sin centinela necesitas:
 *   if (cabeza == nullptr) { ... } // Caso especial
 *   else if (cabeza->dato == valor) { ... } // Otro caso especial
 * Con centinela: siempre el mismo código
 *
 * ═══════════════════════════════════════════════════════════════════
 */

#include <iostream>
#include <stdexcept>

using namespace std;

namespace EstructurasDatos {

    template<typename T>
    class ListaCentinela {
    private:
        struct Nodo {
            T dato;
            Nodo* siguiente;

            Nodo(const T& valor = T()) : dato(valor), siguiente(nullptr) {}
        };

        Nodo* centinela;    // Nodo centinela (siempre existe)
        int tamano;

    public:
        /**
         * Constructor: Crea lista con nodo centinela
         * Complejidad: O(1)
         */
        ListaCentinela() : tamano(0) {
            centinela = new Nodo();  // Nodo centinela vacío
            cout << "Lista con centinela creada" << endl;
        }

        /**
         * Destructor: Libera todos los nodos incluyendo el centinela
         * Complejidad: O(n)
         */
        ~ListaCentinela() {
            while (centinela->siguiente != nullptr) {
                Nodo* temp = centinela->siguiente;
                centinela->siguiente = temp->siguiente;
                delete temp;
            }
            delete centinela;
        }

        /**
         * Inserta al inicio (simplificado gracias al centinela)
         * Complejidad: O(1)
         */
        void insertarInicio(const T& elemento) {
            Nodo* nuevoNodo = new Nodo(elemento);
            nuevoNodo->siguiente = centinela->siguiente;
            centinela->siguiente = nuevoNodo;
            tamano++;
            cout << "  Insertar al inicio: " << elemento << endl;
        }

        /**
         * Inserta al final
         * Complejidad: O(n)
         */
        void insertarFinal(const T& elemento) {
            Nodo* actual = centinela;
            while (actual->siguiente != nullptr) {
                actual = actual->siguiente;
            }

            Nodo* nuevoNodo = new Nodo(elemento);
            actual->siguiente = nuevoNodo;
            tamano++;
            cout << "  Insertar al final: " << elemento << endl;
        }

        /**
         * Elimina el primer nodo con el valor dado
         * Complejidad: O(n)
         */
        bool eliminar(const T& valor) {
            Nodo* actual = centinela;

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
         * Busca un elemento
         * Complejidad: O(n)
         */
        bool buscar(const T& valor) const {
            Nodo* actual = centinela->siguiente;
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
            return centinela->siguiente == nullptr;
        }

        int size() const {
            return tamano;
        }

        /**
         * Muestra la lista (sin mostrar el centinela)
         * Complejidad: O(n)
         */
        void mostrar() const {
            if (empty()) {
                cout << "  Lista vacía (centinela → NULL)" << endl;
                return;
            }

            cout << "  Lista: [CENTINELA] → ";
            Nodo* actual = centinela->siguiente;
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
    cout << "  EJEMPLO: LISTA ENLAZADA CON NODO CENTINELA" << endl;
    cout << "═══════════════════════════════════════════════════════" << endl;
    cout << endl;

    ListaCentinela<int> lista;

    cout << "\n1. Lista vacía (mostrando el centinela):" << endl;
    lista.mostrar();

    cout << "\n2. Insertando elementos al inicio:" << endl;
    lista.insertarInicio(10);
    lista.insertarInicio(20);
    lista.insertarInicio(30);
    lista.mostrar();

    cout << "\n3. Insertando elementos al final:" << endl;
    lista.insertarFinal(40);
    lista.insertarFinal(50);
    lista.mostrar();

    cout << "\n4. Buscando elementos:" << endl;
    lista.buscar(30);
    lista.buscar(100);

    cout << "\n5. Eliminando elementos:" << endl;
    lista.eliminar(20);
    lista.mostrar();
    lista.eliminar(30);
    lista.mostrar();
    lista.eliminar(50);
    lista.mostrar();

    cout << "\n6. Ventaja del centinela: insertar al inicio en lista vacía:" << endl;
    ListaCentinela<int> listaVacia;
    listaVacia.insertarInicio(100);  // No requiere caso especial
    listaVacia.mostrar();

    cout << "\n═══════════════════════════════════════════════════════" << endl;
    cout << "  Ejemplo completado" << endl;
    cout << "═══════════════════════════════════════════════════════" << endl;

    return 0;
}

/**
 * Ejemplo: Pila (Stack) implementada con Lista Enlazada
 *
 * Ventajas sobre implementación con array:
 * - No requiere redimensionamiento
 * - Uso más eficiente de memoria (solo lo necesario)
 * - Inserción y eliminación siempre O(1)
 *
 * Desventajas:
 * - Overhead de memoria por punteros
 * - No hay acceso aleatorio
 *
 * Complejidad:
 * - push: O(1)
 * - pop: O(1)
 * - top: O(1)
 * - empty: O(1)
 * - size: O(1) (si mantenemos contador) o O(n) (si recorremos)
 *
 * ═══════════════════════════════════════════════════════════════════
 * CRITERIOS: PILA CON ARRAY vs PILA CON LISTA ENLAZADA
 * ═══════════════════════════════════════════════════════════════════
 *
 * Use PILA CON ARRAY cuando:
 *
 * ✓ Tamaño máximo conocido o predecible
 * ✓ Necesita mejor rendimiento de caché (memoria contigua)
 * ✓ Quiere menos overhead de memoria
 * ✓ No necesita redimensionamiento frecuente
 *
 * Use PILA CON LISTA ENLAZADA cuando:
 *
 * ✓ Tamaño muy variable o desconocido
 * ✓ No quiere preocuparse por redimensionamiento
 * ✓ Prefiere garantía de O(1) sin amortización
 * ✓ Memoria fragmentada no es problema
 *
 * ═══════════════════════════════════════════════════════════════════
 */

#include <iostream>
#include <stdexcept>
#include <iomanip>

using namespace std;

namespace EstructurasDatos {

    template<typename T>
    class PilaLista {
    private:
        /**
         * Nodo de la lista enlazada
         */
        struct Nodo {
            T dato;
            Nodo* siguiente;

            Nodo(const T& valor) : dato(valor), siguiente(nullptr) {}
        };

        Nodo* cima;        // Puntero al nodo de la cima
        int tamano;        // Contador de elementos

    public:
        /**
         * Constructor: Inicializa una pila vacía
         * Complejidad: O(1)
         */
        PilaLista() : cima(nullptr), tamano(0) {
cout << "Pila (lista enlazada) creada" << endl;
        }

        /**
         * Destructor: Libera todos los nodos
         * Complejidad: O(n)
         */
        ~PilaLista() {
            while (!empty()) {
                pop();
            }
        }

        /**
         * Constructor de copia
         * Complejidad: O(n)
         */
        PilaLista(const PilaLista& otra) : cima(nullptr), tamano(0) {
            // Construir pila temporal para invertir el orden
            PilaLista temp;
            Nodo* actual = otra.cima;
            while (actual != nullptr) {
                temp.push(actual->dato);
                actual = actual->siguiente;
            }
            // Ahora copiar de temp a this (invirtiendo el orden)
            while (!temp.empty()) {
                push(temp.pop());
            }
        }

        /**
         * Operador de asignación
         * Complejidad: O(n)
         */
        PilaLista& operator=(const PilaLista& otra) {
            if (this != &otra) {
                // Limpiar pila actual
                while (!empty()) {
                    pop();
                }
                // Copiar elementos
                PilaLista temp;
                Nodo* actual = otra.cima;
                while (actual != nullptr) {
                    temp.push(actual->dato);
                    actual = actual->siguiente;
                }
                while (!temp.empty()) {
                    push(temp.pop());
                }
            }
            return *this;
        }

        /**
         * Inserta un elemento en la cima de la pila
         * Complejidad: O(1)
         */
        void push(const T& elemento) {
            Nodo* nuevoNodo = new Nodo(elemento);
            nuevoNodo->siguiente = cima;
            cima = nuevoNodo;
            tamano++;
cout << "  Push: " << elemento << " (tamaño: " << tamano << ")" << endl;
        }

        /**
         * Elimina y retorna el elemento de la cima
         * Complejidad: O(1)
         * @throws runtime_error si la pila está vacía
         */
        T pop() {
            if (empty()) {
                throw runtime_error("Error: Pila vacía, no se puede hacer pop");
            }

            Nodo* nodoAEliminar = cima;
            T dato = cima->dato;
            cima = cima->siguiente;
            delete nodoAEliminar;
            tamano--;

cout << "  Pop: " << dato << " (tamaño: " << tamano << ")" << endl;
            return dato;
        }

        /**
         * Retorna el elemento de la cima sin eliminarlo
         * Complejidad: O(1)
         * @throws runtime_error si la pila está vacía
         */
        T top() const {
            if (empty()) {
                throw runtime_error("Error: Pila vacía, no hay elemento en la cima");
            }
            return cima->dato;
        }

        /**
         * Verifica si la pila está vacía
         * Complejidad: O(1)
         */
        bool empty() const {
            return cima == nullptr;
        }

        /**
         * Retorna el número de elementos en la pila
         * Complejidad: O(1)
         */
        int size() const {
            return tamano;
        }

        /**
         * Muestra el contenido de la pila (de arriba hacia abajo)
         * Complejidad: O(n)
         */
        void mostrar() const {
            if (empty()) {
cout << "  Pila vacía" << endl;
                return;
            }

cout << "  Estado de la pila (de arriba hacia abajo):" << endl;
cout << "  ┌─────────┐" << endl;

            Nodo* actual = cima;
            bool primero = true;
            while (actual != nullptr) {
cout << "  │ " << setw(7) << actual->dato << " │";
                if (primero) {
cout << " ← TOPE";
                    primero = false;
                }
cout << endl;
                actual = actual->siguiente;
            }

cout << "  └─────────┘" << endl;
cout << "  Tamaño: " << tamano << endl;
        }
    };

} // namespace EstructurasDatos

// Ejemplo de uso
int main() {
    using namespace EstructurasDatos;

    cout << "═══════════════════════════════════════════════════════" << endl;
    cout << "  EJEMPLO: PILA IMPLEMENTADA CON LISTA ENLAZADA" << endl;
    cout << "═══════════════════════════════════════════════════════" << endl;
    cout << endl;

    // Crear una pila de strings
    PilaLista<string> pila;

    cout << "\n1. Insertando elementos (push):" << endl;
    pila.push("Primero");
    pila.push("Segundo");
    pila.push("Tercero");
    pila.push("Cuarto");
    pila.push("Quinto");

    cout << "\n2. Estado actual de la pila:" << endl;
    pila.mostrar();

    cout << "\n3. Consultando el elemento de la cima:" << endl;
    cout << "  Elemento en la cima: " << pila.top() << endl;

    cout << "\n4. Eliminando algunos elementos:" << endl;
    pila.pop();
    pila.pop();

    cout << "\n5. Estado después de eliminar:" << endl;
    pila.mostrar();

    cout << "\n6. Insertando más elementos:" << endl;
    pila.push("Nuevo1");
    pila.push("Nuevo2");

    cout << "\n7. Estado final:" << endl;
    pila.mostrar();

    cout << "\n8. Eliminando todos los elementos:" << endl;
    while (!pila.empty()) {
        pila.pop();
    }

    cout << "\n9. Estado final (vacía):" << endl;
    pila.mostrar();

    cout << "\n═══════════════════════════════════════════════════════" << endl;
    cout << "  Ejemplo completado" << endl;
    cout << "═══════════════════════════════════════════════════════" << endl;

    return 0;
}

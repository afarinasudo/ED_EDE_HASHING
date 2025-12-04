/**
 * Ejemplo: Lista Enlazada Circular
 *
 * Una lista circular es una lista donde el último nodo apunta
 * de vuelta al primer nodo, formando un círculo.
 *
 * Tipos:
 * - Lista circular simple: solo puntero siguiente
 * - Lista circular doble: punteros siguiente y anterior
 *
 * Ventajas:
 * - Puede comenzar desde cualquier nodo
 * - Útil para estructuras rotativas (ruleta, buffer circular)
 * - No hay "fin" de la lista
 *
 * Aplicaciones:
 * - Buffers circulares
 * - Round-robin scheduling
 * - Juegos (ruleta, turnos)
 * - Procesamiento de datos en anillo
 *
 * Complejidad: Similar a listas lineales
 *
 * ═══════════════════════════════════════════════════════════════════
 * CRITERIOS PARA USAR UNA LISTA CIRCULAR
 * ═══════════════════════════════════════════════════════════════════
 *
 * Use una LISTA CIRCULAR cuando:
 *
 * 1. ESTRUCTURA ROTATIVA O CÍCLICA:
 *    - Los elementos forman un ciclo natural
 *    - No hay un "inicio" o "fin" definido
 *    - Puede comenzar desde cualquier punto
 *
 * 2. BUFFER CIRCULAR:
 *    - Necesita un buffer que se reutiliza
 *    - Cuando se llena, sobrescribe desde el inicio
 *    - Tamaño fijo con reutilización
 *
 * 3. CASOS DE USO ESPECÍFICOS:
 *    ✓ Round-robin scheduling (planificación circular)
 *    ✓ Buffers de audio/video (ring buffer)
 *    ✓ Juegos (ruleta, turnos rotativos)
 *    ✓ Procesamiento de datos en anillo
 *    ✓ Pool de recursos que se reutilizan
 *    ✓ Algoritmos que procesan en ciclos
 *    ✓ Cuando necesita "dar la vuelta" al final
 *
 * 4. VENTAJAS:
 *    - No hay caso especial para el último nodo
 *    - Puede comenzar desde cualquier nodo
 *    - Útil para estructuras rotativas
 *
 * NO use una LISTA CIRCULAR cuando:
 *
 * ✗ Necesita un inicio y fin claramente definidos
 * ✗ No hay naturaleza cíclica en los datos
 * ✗ La rotación no tiene sentido en el contexto
 *
 * ═══════════════════════════════════════════════════════════════════
 * EJEMPLO DE SITUACIÓN: Sistema de Turnos Rotativos (Round-Robin)
 * ═══════════════════════════════════════════════════════════════════
 *
 * SITUACIÓN: Un sistema operativo necesita planificar procesos usando
 * round-robin. Cada proceso recibe un quantum de tiempo, y cuando
 * termina, se pasa al siguiente. Cuando se acaban todos los procesos,
 * se vuelve al primero (ciclo infinito).
 *
 * SOLUCIÓN CON LISTA CIRCULAR:
 *
 *   ListaCircular<string> procesos;
 *
 *   // Procesos en ejecución
 *   procesos.insertarFinal("Proceso A");
 *   procesos.insertarFinal("Proceso B");
 *   procesos.insertarFinal("Proceso C");
 *
 *   // Simular round-robin
 *   for (int ciclo = 0; ciclo < 5; ciclo++) {
 *       string procesoActual = procesos.obtenerCabeza();
 *       cout << "Ejecutando: " << procesoActual << " (quantum)" << endl;
 *
 *       // Pasar al siguiente proceso
 *       procesos.rotar();
 *       // Después de C, vuelve automáticamente a A
 *   }
 *
 *   // Salida:
 *   // Ejecutando: Proceso A (quantum)
 *   // Ejecutando: Proceso B (quantum)
 *   // Ejecutando: Proceso C (quantum)
 *   // Ejecutando: Proceso A (quantum) <- vuelve al inicio
 *   // Ejecutando: Proceso B (quantum)
 *
 * ¿POR QUÉ LISTA CIRCULAR ES PERFECTA AQUÍ?
 * - No hay "fin" - siempre hay siguiente proceso
 * - Rotación es O(1) - solo actualizar puntero cabeza
 * - No necesita verificar si llegó al final
 * - Implementa exactamente round-robin scheduling
 * - Código más simple (sin casos especiales)
 *
 * OTROS CASOS: Buffers circulares (audio), juegos de turnos, pools de recursos
 *
 * ═══════════════════════════════════════════════════════════════════
 */

#include <iostream>
#include <stdexcept>

using namespace std;

namespace EstructurasDatos {

    template<typename T>
    class ListaCircular {
    private:
        struct Nodo {
            T dato;
            Nodo* siguiente;

            Nodo(const T& valor) : dato(valor), siguiente(nullptr) {}
        };

        Nodo* cabeza;  // Puntero a cualquier nodo (punto de entrada)
        int tamano;

    public:
        /**
         * Constructor: Inicializa una lista vacía
         * Complejidad: O(1)
         */
        ListaCircular() : cabeza(nullptr), tamano(0) {
            cout << "Lista circular creada" << endl;
        }

        /**
         * Destructor: Libera todos los nodos
         * Complejidad: O(n)
         */
        ~ListaCircular() {
            if (cabeza == nullptr) return;

            Nodo* actual = cabeza->siguiente;
            while (actual != cabeza) {
                Nodo* temp = actual;
                actual = actual->siguiente;
                delete temp;
            }
            delete cabeza;
        }

        /**
         * Inserta un elemento al inicio
         * Complejidad: O(1)
         */
        void insertarInicio(const T& elemento) {
            Nodo* nuevoNodo = new Nodo(elemento);

            if (cabeza == nullptr) {
                nuevoNodo->siguiente = nuevoNodo;  // Apunta a sí mismo
                cabeza = nuevoNodo;
            } else {
                nuevoNodo->siguiente = cabeza;
                // Encontrar el último nodo y actualizar su puntero
                Nodo* ultimo = cabeza;
                while (ultimo->siguiente != cabeza) {
                    ultimo = ultimo->siguiente;
                }
                ultimo->siguiente = nuevoNodo;
                cabeza = nuevoNodo;
            }
            tamano++;
            cout << "  Insertar al inicio: " << elemento << endl;
        }

        /**
         * Inserta un elemento al final
         * Complejidad: O(n) - podría ser O(1) con puntero a cola
         */
        void insertarFinal(const T& elemento) {
            Nodo* nuevoNodo = new Nodo(elemento);

            if (cabeza == nullptr) {
                nuevoNodo->siguiente = nuevoNodo;
                cabeza = nuevoNodo;
            } else {
                Nodo* ultimo = cabeza;
                while (ultimo->siguiente != cabeza) {
                    ultimo = ultimo->siguiente;
                }
                ultimo->siguiente = nuevoNodo;
                nuevoNodo->siguiente = cabeza;
            }
            tamano++;
            cout << "  Insertar al final: " << elemento << endl;
        }

        /**
         * Elimina el primer nodo con el valor dado
         * Complejidad: O(n)
         */
        bool eliminar(const T& valor) {
            if (cabeza == nullptr) {
                cout << "  Eliminar: " << valor << " (lista vacía)" << endl;
                return false;
            }

            Nodo* actual = cabeza;
            Nodo* anterior = nullptr;

            // Buscar el nodo
            do {
                if (actual->dato == valor) {
                    break;
                }
                anterior = actual;
                actual = actual->siguiente;
            } while (actual != cabeza);

            if (actual->dato != valor) {
                cout << "  Eliminar: " << valor << " (no encontrado)" << endl;
                return false;
            }

            // Caso especial: solo un nodo
            if (tamano == 1) {
                delete cabeza;
                cabeza = nullptr;
            } else {
                if (anterior == nullptr) {
                    // Eliminar el nodo cabeza
                    Nodo* ultimo = cabeza;
                    while (ultimo->siguiente != cabeza) {
                        ultimo = ultimo->siguiente;
                    }
                    ultimo->siguiente = cabeza->siguiente;
                    delete cabeza;
                    cabeza = ultimo->siguiente;
                } else {
                    anterior->siguiente = actual->siguiente;
                    if (actual == cabeza) {
                        cabeza = anterior->siguiente;
                    }
                    delete actual;
                }
            }
            tamano--;
            cout << "  Eliminar: " << valor << " (encontrado)" << endl;
            return true;
        }

        /**
         * Busca un elemento
         * Complejidad: O(n)
         */
        bool buscar(const T& valor) const {
            if (cabeza == nullptr) {
                cout << "  Buscar: " << valor << " (lista vacía)" << endl;
                return false;
            }

            Nodo* actual = cabeza;
            int posicion = 0;

            do {
                if (actual->dato == valor) {
                    cout << "  Buscar: " << valor << " encontrado en posición " << posicion << endl;
                    return true;
                }
                actual = actual->siguiente;
                posicion++;
            } while (actual != cabeza);

            cout << "  Buscar: " << valor << " no encontrado" << endl;
            return false;
        }

        /**
         * Rota la lista (mueve cabeza al siguiente nodo)
         * Complejidad: O(1)
         */
        void rotar() {
            if (cabeza != nullptr && tamano > 1) {
                cabeza = cabeza->siguiente;
                cout << "  Lista rotada" << endl;
            }
        }

        bool empty() const {
            return cabeza == nullptr;
        }

        int size() const {
            return tamano;
        }

        /**
         * Obtiene el elemento en la cabeza
         * Complejidad: O(1)
         */
        T obtenerCabeza() const {
            if (cabeza == nullptr) {
                throw runtime_error("Error: Lista vacía");
            }
            return cabeza->dato;
        }

        /**
         * Muestra la lista circular
         * Complejidad: O(n)
         */
        void mostrar() const {
            if (empty()) {
                cout << "  Lista vacía" << endl;
                return;
            }

            cout << "  Lista circular: ";
            Nodo* actual = cabeza;
            int contador = 0;

            do {
                cout << actual->dato;
                if (contador < tamano - 1) {
                    cout << " → ";
                }
                actual = actual->siguiente;
                contador++;
            } while (actual != cabeza);

            cout << " → [vuelve al inicio]" << endl;
            cout << "  Tamaño: " << tamano << ", Cabeza: " << cabeza->dato << endl;
        }
    };

} // namespace EstructurasDatos

// Ejemplo de uso
int main() {
    using namespace EstructurasDatos;

    cout << "═══════════════════════════════════════════════════════" << endl;
    cout << "  EJEMPLO: LISTA ENLAZADA CIRCULAR" << endl;
    cout << "═══════════════════════════════════════════════════════" << endl;
    cout << endl;

    ListaCircular<int> lista;

    cout << "\n1. Insertando elementos:" << endl;
    lista.insertarInicio(10);
    lista.insertarInicio(20);
    lista.insertarInicio(30);
    lista.mostrar();

    cout << "\n2. Insertando al final:" << endl;
    lista.insertarFinal(40);
    lista.insertarFinal(50);
    lista.mostrar();

    cout << "\n3. Buscando elementos:" << endl;
    lista.buscar(30);
    lista.buscar(100);

    cout << "\n4. Rotando la lista (simulando round-robin):" << endl;
    for (int i = 0; i < 3; i++) {
        cout << "  Rotación " << (i + 1) << ": ";
        lista.mostrar();
        lista.rotar();
    }

    cout << "\n5. Eliminando elementos:" << endl;
    lista.eliminar(30);
    lista.mostrar();
    lista.eliminar(20);
    lista.mostrar();

    cout << "\n6. Aplicación: Simulación de turnos (round-robin):" << endl;
    ListaCircular<string> turnos;
    turnos.insertarFinal("Jugador1");
    turnos.insertarFinal("Jugador2");
    turnos.insertarFinal("Jugador3");

    cout << "  Turnos iniciales:" << endl;
    turnos.mostrar();

    cout << "\n  Simulando 5 turnos:" << endl;
    for (int i = 0; i < 5; i++) {
        cout << "  Turno " << (i + 1) << ": " << turnos.obtenerCabeza() << endl;
        turnos.rotar();
    }

    cout << "\n═══════════════════════════════════════════════════════" << endl;
    cout << "  Ejemplo completado" << endl;
    cout << "═══════════════════════════════════════════════════════" << endl;

    return 0;
}

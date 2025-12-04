/**
 * Ejemplo: Pila (Stack) implementada con Array
 *
 * Una pila es una estructura de datos LIFO (Last In, First Out)
 * donde el último elemento insertado es el primero en ser eliminado.
 *
 * Operaciones principales:
 * - push: Insertar elemento en la cima
 * - pop: Eliminar elemento de la cima
 * - top: Ver elemento de la cima sin eliminarlo
 * - empty: Verificar si está vacía
 * - size: Obtener cantidad de elementos
 *
 * Complejidad:
 * - push: O(1) amortizado
 * - pop: O(1)
 * - top: O(1)
 * - empty: O(1)
 * - size: O(1)
 *
 * ═══════════════════════════════════════════════════════════════════
 * CRITERIOS PARA USAR UNA PILA (STACK)
 * ═══════════════════════════════════════════════════════════════════
 *
 * Use una PILA cuando:
 *
 * 1. NECESITA ORDEN LIFO (Last In, First Out):
 *    - El último elemento agregado debe ser el primero en eliminarse
 *    - Ejemplos: Deshacer/rehacer operaciones, historial de navegación
 *
 * 2. SOLO ACCEDE AL ELEMENTO MÁS RECIENTE:
 *    - No necesita acceso aleatorio a elementos del medio
 *    - Solo necesita ver/eliminar el elemento de la cima
 *
 * 3. OPERACIONES SIMPLES Y RÁPIDAS:
 *    - Necesita O(1) para insertar y eliminar
 *    - No necesita búsqueda compleja
 *
 * 4. CASOS DE USO ESPECÍFICOS:
 *    ✓ Evaluación de expresiones (notación polaca)
 *    ✓ Verificación de paréntesis balanceados
 *    ✓ Backtracking (exploración de caminos)
 *    ✓ Algoritmos de recorrido de árboles (DFS)
 *    ✓ Gestión de llamadas de función (call stack)
 *    ✓ Deshacer operaciones en editores
 *
 * NO use una PILA cuando:
 *
 * ✗ Necesita acceso aleatorio a elementos
 * ✗ Necesita procesar elementos en orden FIFO (use cola)
 * ✗ Necesita buscar elementos específicos frecuentemente
 * ✗ Necesita ordenar o reorganizar elementos
 *
 * ═══════════════════════════════════════════════════════════════════
 * EJEMPLO DE SITUACIÓN: Sistema de Deshacer/Rehacer en Editor
 * ═══════════════════════════════════════════════════════════════════
 *
 * SITUACIÓN: Un editor de texto necesita implementar funcionalidad de
 * deshacer/rehacer. Cada acción del usuario (escribir, borrar, formatear)
 * debe poder deshacerse en orden inverso.
 *
 * SOLUCIÓN CON PILA:
 *
 *   PilaArray<string> historialDeshacer;
 *   PilaArray<string> historialRehacer;
 *
 *   // Usuario escribe "Hola"
 *   historialDeshacer.push("Estado: 'Hola'");
 *
 *   // Usuario escribe " Mundo"
 *   historialDeshacer.push("Estado: 'Hola Mundo'");
 *
 *   // Usuario presiona Deshacer
 *   string estadoAnterior = historialDeshacer.pop();
 *   historialRehacer.push(estadoAnterior);
 *   // Ahora el texto es "Hola"
 *
 *   // Usuario presiona Rehacer
 *   string estadoSiguiente = historialRehacer.pop();
 *   historialDeshacer.push(estadoSiguiente);
 *   // Ahora el texto es "Hola Mundo" de nuevo
 *
 * ¿POR QUÉ PILA ES PERFECTA AQUÍ?
 * - Las acciones se deshacen en orden inverso (LIFO)
 * - Solo necesitamos el estado más reciente
 * - Operaciones O(1) para deshacer/rehacer
 * - No necesitamos buscar estados antiguos específicos
 *
 * ═══════════════════════════════════════════════════════════════════
 */

#include <iostream>
#include <stdexcept>
#include <string>
#include <iomanip>

using namespace std;

namespace EstructurasDatos {

    template<typename T>
    class PilaArray {
    private:
        T* elementos;           // Array dinámico para almacenar elementos
        int capacidad;          // Capacidad máxima del array
        int tope;               // Índice del elemento en la cima (-1 si vacía)

        /**
         * Redimensiona el array cuando se llena
         * Complejidad: O(n) donde n es el número de elementos
         */
        void redimensionar() {
            int nuevaCapacidad = capacidad * 2;
            T* nuevoArray = new T[nuevaCapacidad];

            // Copiar elementos existentes
            for (int i = 0; i <= tope; i++) {
                nuevoArray[i] = elementos[i];
            }

            delete[] elementos;
            elementos = nuevoArray;
            capacidad = nuevaCapacidad;

            cout << "  [INFO] Pila redimensionada a capacidad " << capacidad << endl;
        }

    public:
        /**
         * Constructor: Inicializa una pila vacía
         * Complejidad: O(1)
         */
        PilaArray(int capacidadInicial = 10)
            : capacidad(capacidadInicial), tope(-1) {
            elementos = new T[capacidad];
            cout << "Pila creada con capacidad inicial: " << capacidad << endl;
        }

        /**
         * Destructor: Libera memoria
         * Complejidad: O(1)
         */
        ~PilaArray() {
            delete[] elementos;
        }

        /**
         * Constructor de copia
         * Complejidad: O(n)
         */
        PilaArray(const PilaArray& otra)
            : capacidad(otra.capacidad), tope(otra.tope) {
            elementos = new T[capacidad];
            for (int i = 0; i <= tope; i++) {
                elementos[i] = otra.elementos[i];
            }
        }

        /**
         * Operador de asignación
         * Complejidad: O(n)
         */
        PilaArray& operator=(const PilaArray& otra) {
            if (this != &otra) {
                delete[] elementos;
                capacidad = otra.capacidad;
                tope = otra.tope;
                elementos = new T[capacidad];
                for (int i = 0; i <= tope; i++) {
                    elementos[i] = otra.elementos[i];
                }
            }
            return *this;
        }

        /**
         * Inserta un elemento en la cima de la pila
         * Complejidad: O(1) amortizado (O(n) en caso de redimensionamiento)
         */
        void push(const T& elemento) {
            if (tope + 1 >= capacidad) {
                redimensionar();
            }
            elementos[++tope] = elemento;
            cout << "  Push: " << elemento << " (tope ahora: " << tope << ")" << endl;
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
            T elemento = elementos[tope--];
            cout << "  Pop: " << elemento << " (tope ahora: " << tope << ")" << endl;
            return elemento;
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
            return elementos[tope];
        }

        /**
         * Verifica si la pila está vacía
         * Complejidad: O(1)
         */
        bool empty() const {
            return tope == -1;
        }

        /**
         * Retorna el número de elementos en la pila
         * Complejidad: O(1)
         */
        int size() const {
            return tope + 1;
        }

        /**
         * Muestra el contenido de la pila (de abajo hacia arriba)
         * Complejidad: O(n)
         */
        void mostrar() const {
            if (empty()) {
                cout << "  Pila vacía" << endl;
                return;
            }

            cout << "  Estado de la pila (de abajo hacia arriba):" << endl;
            cout << "  ┌─────────┐" << endl;
            for (int i = tope; i >= 0; i--) {
                cout << "  │ " << setw(7) << elementos[i] << " │";
                if (i == tope) {
                    cout << " ← TOPE";
                }
                cout << endl;
            }
            cout << "  └─────────┘" << endl;
            cout << "  Tamaño: " << size() << " / Capacidad: " << capacidad << endl;
        }
    };

} // namespace EstructurasDatos

// Ejemplo de uso
int main() {
    using namespace EstructurasDatos;

    cout << "═══════════════════════════════════════════════════════" << endl;
    cout << "  EJEMPLO: PILA IMPLEMENTADA CON ARRAY" << endl;
    cout << "═══════════════════════════════════════════════════════" << endl;
    cout << endl;

    // Crear una pila de enteros
    PilaArray<int> pila(5);

    cout << "\n1. Insertando elementos (push):" << endl;
    pila.push(10);
    pila.push(20);
    pila.push(30);
    pila.push(40);
    pila.push(50);

    cout << "\n2. Estado actual de la pila:" << endl;
    pila.mostrar();

    cout << "\n3. Insertando más elementos (forzará redimensionamiento):" << endl;
    pila.push(60);
    pila.push(70);

    cout << "\n4. Estado después del redimensionamiento:" << endl;
    pila.mostrar();

    cout << "\n5. Consultando el elemento de la cima (top):" << endl;
    cout << "  Elemento en la cima: " << pila.top() << endl;

    cout << "\n6. Eliminando elementos (pop):" << endl;
    while (!pila.empty()) {
        pila.pop();
    }

    cout << "\n7. Estado final:" << endl;
    pila.mostrar();

    cout << "\n8. Intentando hacer pop en pila vacía:" << endl;
    try {
        pila.pop();
    } catch (const exception& e) {
        cout << "  " << e.what() << endl;
    }

    cout << "\n═══════════════════════════════════════════════════════" << endl;
    cout << "  Ejemplo completado" << endl;
    cout << "═══════════════════════════════════════════════════════" << endl;

    return 0;
}

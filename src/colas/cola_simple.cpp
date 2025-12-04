/**
 * Ejemplo: Cola (Queue) Simple implementada con Array
 *
 * Una cola es una estructura de datos FIFO (First In, First Out)
 * donde el primer elemento insertado es el primero en ser eliminado.
 *
 * Operaciones principales:
 * - enqueue: Insertar elemento al final
 * - dequeue: Eliminar elemento del frente
 * - front: Ver elemento del frente sin eliminarlo
 * - empty: Verificar si está vacía
 * - size: Obtener cantidad de elementos
 *
 * Implementación con array:
 * - Usa dos índices: frente y final
 * - Problema: desgaste del array (waste of space)
 * - Solución: cola circular
 *
 * Complejidad:
 * - enqueue: O(1)
 * - dequeue: O(1)
 * - front: O(1)
 * - empty: O(1)
 * - size: O(1)
 *
 * ═══════════════════════════════════════════════════════════════════
 * CRITERIOS PARA USAR UNA COLA (QUEUE)
 * ═══════════════════════════════════════════════════════════════════
 *
 * Use una COLA cuando:
 *
 * 1. NECESITA ORDEN FIFO (First In, First Out):
 *    - El primer elemento agregado debe ser el primero en eliminarse
 *    - Ejemplos: Cola de impresión, atención al cliente, procesos
 *
 * 2. PROCESA ELEMENTOS EN ORDEN DE LLEGADA:
 *    - Necesita mantener el orden temporal de inserción
 *    - El elemento más antiguo tiene prioridad
 *
 * 3. OPERACIONES EN EXTREMOS OPUESTOS:
 *    - Inserta al final, elimina del frente
 *    - No necesita acceso a elementos del medio
 *
 * 4. CASOS DE USO ESPECÍFICOS:
 *    ✓ Sistemas de impresión (cola de trabajos)
 *    ✓ Buffers de datos (FIFO buffer)
 *    ✓ BFS (Breadth-First Search) en grafos
 *    ✓ Planificación de procesos (round-robin)
 *    ✓ Simulaciones de líneas de espera
 *    ✓ Streaming de datos
 *    ✓ Cola de mensajes en sistemas distribuidos
 *
 * NO use una COLA cuando:
 *
 * ✗ Necesita acceso aleatorio a elementos
 * ✗ Necesita procesar elementos en orden LIFO (use pila)
 * ✗ Necesita priorizar elementos (use cola de prioridad)
 * ✗ Necesita buscar elementos específicos frecuentemente
 *
 * ═══════════════════════════════════════════════════════════════════
 * EJEMPLO DE SITUACIÓN: Sistema de Impresión de Documentos
 * ═══════════════════════════════════════════════════════════════════
 *
 * SITUACIÓN: Una oficina tiene una impresora compartida. Múltiples
 * usuarios envían trabajos de impresión. La impresora debe procesar
 * los trabajos en el orden en que fueron enviados (primero en llegar,
 * primero en imprimir).
 *
 * SOLUCIÓN CON COLA:
 *
 *   ColaSimple<string> colaImpresion;
 *
 *   // Usuario 1 envía trabajo
 *   colaImpresion.enqueue("Documento1.pdf - Usuario: Juan");
 *
 *   // Usuario 2 envía trabajo
 *   colaImpresion.enqueue("Reporte.xlsx - Usuario: María");
 *
 *   // Usuario 3 envía trabajo
 *   colaImpresion.enqueue("Presentacion.pptx - Usuario: Pedro");
 *
 *   // Impresora procesa trabajos
 *   while (!colaImpresion.empty()) {
 *       string trabajo = colaImpresion.dequeue();
 *       cout << "Imprimiendo: " << trabajo << endl;
 *       // Imprime en orden: Documento1, Reporte, Presentacion
 *   }
 *
 * ¿POR QUÉ COLA ES PERFECTA AQUÍ?
 * - Mantiene orden FIFO (justo y equitativo)
 * - El primer trabajo enviado se imprime primero
 * - Operaciones O(1) para agregar y procesar
 * - Simula comportamiento real de colas de espera
 *
 * ═══════════════════════════════════════════════════════════════════
 */

#include <iostream>
#include <stdexcept>
#include <iomanip>

using namespace std;

namespace EstructurasDatos {

    template<typename T>
    class ColaSimple {
    private:
        T* elementos;           // Array para almacenar elementos
        int capacidad;          // Capacidad máxima
        int frente;             // Índice del elemento del frente
        int final;              // Índice donde se insertará el próximo elemento
        int cantidad;           // Cantidad actual de elementos

        /**
         * Redimensiona el array cuando se llena
         * Complejidad: O(n)
         */
        void redimensionar() {
            int nuevaCapacidad = capacidad * 2;
            T* nuevoArray = new T[nuevaCapacidad];

            // Copiar elementos desde frente hasta final
            int j = 0;
            for (int i = frente; i < frente + cantidad; i++) {
                nuevoArray[j++] = elementos[i % capacidad];
            }

            delete[] elementos;
            elementos = nuevoArray;
            capacidad = nuevaCapacidad;
            frente = 0;
            final = cantidad;

cout << "  [INFO] Cola redimensionada a capacidad " << capacidad << endl;
        }

    public:
        /**
         * Constructor: Inicializa una cola vacía
         * Complejidad: O(1)
         */
        ColaSimple(int capacidadInicial = 10)
            : capacidad(capacidadInicial), frente(0), final(0), cantidad(0) {
            elementos = new T[capacidad];
cout << "Cola creada con capacidad inicial: " << capacidad << endl;
        }

        /**
         * Destructor: Libera memoria
         * Complejidad: O(1)
         */
        ~ColaSimple() {
            delete[] elementos;
        }

        /**
         * Inserta un elemento al final de la cola
         * Complejidad: O(1) amortizado
         */
        void enqueue(const T& elemento) {
            if (cantidad >= capacidad) {
                redimensionar();
            }

            elementos[final] = elemento;
            final = (final + 1) % capacidad;
            cantidad++;

cout << "  Enqueue: " << elemento
                      << " (frente: " << frente << ", final: " << final
                      << ", cantidad: " << cantidad << ")" << endl;
        }

        /**
         * Elimina y retorna el elemento del frente
         * Complejidad: O(1)
         * @throws runtime_error si la cola está vacía
         */
        T dequeue() {
            if (empty()) {
                throw runtime_error("Error: Cola vacía, no se puede hacer dequeue");
            }

            T elemento = elementos[frente];
            frente = (frente + 1) % capacidad;
            cantidad--;

cout << "  Dequeue: " << elemento
                      << " (frente: " << frente << ", final: " << final
                      << ", cantidad: " << cantidad << ")" << endl;

            return elemento;
        }

        /**
         * Retorna el elemento del frente sin eliminarlo
         * Complejidad: O(1)
         * @throws runtime_error si la cola está vacía
         */
        T front() const {
            if (empty()) {
                throw runtime_error("Error: Cola vacía, no hay elemento en el frente");
            }
            return elementos[frente];
        }

        /**
         * Verifica si la cola está vacía
         * Complejidad: O(1)
         */
        bool empty() const {
            return cantidad == 0;
        }

        /**
         * Retorna el número de elementos en la cola
         * Complejidad: O(1)
         */
        int size() const {
            return cantidad;
        }

        /**
         * Muestra el contenido de la cola (de frente a final)
         * Complejidad: O(n)
         */
        void mostrar() const {
            if (empty()) {
cout << "  Cola vacía" << endl;
                return;
            }

cout << "  Estado de la cola (de frente a final):" << endl;
cout << "  ┌─────────┐" << endl;

            for (int i = 0; i < cantidad; i++) {
                int indice = (frente + i) % capacidad;
cout << "  │ " << setw(7) << elementos[indice] << " │";
                if (i == 0) {
cout << " ← FRENTE";
                }
                if (i == cantidad - 1) {
cout << " ← FINAL";
                }
cout << endl;
            }

cout << "  └─────────┘" << endl;
cout << "  Tamaño: " << cantidad << " / Capacidad: " << capacidad << endl;
cout << "  Índice frente: " << frente << ", Índice final: " << final << endl;
        }
    };

} // namespace EstructurasDatos

// Ejemplo de uso
int main() {
    using namespace EstructurasDatos;

cout << "═══════════════════════════════════════════════════════" << endl;
cout << "  EJEMPLO: COLA SIMPLE IMPLEMENTADA CON ARRAY" << endl;
cout << "═══════════════════════════════════════════════════════" << endl;
cout << endl;

    // Crear una cola de enteros
    ColaSimple<int> cola(5);

cout << "\n1. Insertando elementos (enqueue):" << endl;
    cola.enqueue(10);
    cola.enqueue(20);
    cola.enqueue(30);
    cola.enqueue(40);
    cola.enqueue(50);

cout << "\n2. Estado actual de la cola:" << endl;
    cola.mostrar();

cout << "\n3. Consultando el elemento del frente:" << endl;
cout << "  Elemento en el frente: " << cola.front() << endl;

cout << "\n4. Eliminando algunos elementos (dequeue):" << endl;
    cola.dequeue();
    cola.dequeue();

cout << "\n5. Estado después de eliminar:" << endl;
    cola.mostrar();

cout << "\n6. Insertando más elementos:" << endl;
    cola.enqueue(60);
    cola.enqueue(70);
    cola.enqueue(80); // Esto forzará redimensionamiento

cout << "\n7. Estado después de insertar más:" << endl;
    cola.mostrar();

cout << "\n8. Eliminando todos los elementos:" << endl;
    while (!cola.empty()) {
        cola.dequeue();
    }

cout << "\n9. Estado final (vacía):" << endl;
    cola.mostrar();

cout << "\n10. Intentando hacer dequeue en cola vacía:" << endl;
    try {
        cola.dequeue();
    } catch (const exception& e) {
cout << "  " << e.what() << endl;
    }

cout << "\n═══════════════════════════════════════════════════════" << endl;
cout << "  Ejemplo completado" << endl;
cout << "═══════════════════════════════════════════════════════" << endl;

    return 0;
}

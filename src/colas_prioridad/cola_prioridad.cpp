/**
 * Ejemplo: Cola de Prioridad (Priority Queue) implementada con Heap
 *
 * Una cola de prioridad es una estructura donde cada elemento tiene
 * una prioridad asociada. Los elementos con mayor prioridad se eliminan primero.
 *
 * Implementación con Heap (Montón):
 * - Heap binario: árbol binario completo que mantiene la propiedad de heap
 * - Max-Heap: el padre es mayor o igual que sus hijos
 * - Min-Heap: el padre es menor o igual que sus hijos
 *
 * Operaciones principales:
 * - insert: Insertar elemento con prioridad
 * - extractMax/extractMin: Extraer elemento de mayor/menor prioridad
 * - peek: Ver elemento de mayor prioridad sin eliminarlo
 * - empty: Verificar si está vacía
 *
 * Aplicaciones:
 * - Algoritmo de Dijkstra
 * - Algoritmo de Huffman
 * - Planificación de procesos en sistemas operativos
 * - Cola de eventos en simulaciones
 *
 * Complejidad:
 * - insert: O(log n)
 * - extractMax/extractMin: O(log n)
 * - peek: O(1)
 * - empty: O(1)
 *
 * ═══════════════════════════════════════════════════════════════════
 * CRITERIOS PARA USAR UNA COLA DE PRIORIDAD (PRIORITY QUEUE)
 * ═══════════════════════════════════════════════════════════════════
 *
 * Use una COLA DE PRIORIDAD cuando:
 *
 * 1. NECESITA ORDENAR POR PRIORIDAD, NO POR TIEMPO:
 *    - Los elementos tienen diferentes niveles de importancia
 *    - El elemento de mayor/menor prioridad debe procesarse primero
 *    - No importa el orden de inserción
 *
 * 2. PRIORIDAD DINÁMICA:
 *    - Las prioridades pueden cambiar
 *    - Necesita actualizar prioridades eficientemente
 *
 * 3. CASOS DE USO ESPECÍFICOS:
 *    ✓ Algoritmo de Dijkstra (camino más corto)
 *    ✓ Algoritmo de Huffman (compresión)
 *    ✓ Planificación de procesos en SO (scheduler)
 *    ✓ Cola de eventos en simulaciones
 *    ✓ Merge de k listas ordenadas
 *    ✓ Encontrar k elementos más grandes/pequeños
 *    ✓ Sistemas de recomendación (ranking)
 *    ✓ Gestión de tareas con deadlines
 *
 * 4. OPERACIONES REQUERIDAS:
 *    - Insertar con prioridad: O(log n)
 *    - Extraer elemento de mayor/menor prioridad: O(log n)
 *    - Consultar elemento de mayor prioridad: O(1)
 *
 * NO use una COLA DE PRIORIDAD cuando:
 *
 * ✗ Solo necesita orden FIFO simple (use cola normal)
 * ✗ Necesita acceso aleatorio a elementos
 * ✗ Las prioridades son todas iguales
 * ✗ Necesita búsqueda de elementos específicos
 *
 * ═══════════════════════════════════════════════════════════════════
 * EJEMPLO DE SITUACIÓN: Sistema de Atención de Emergencias
 * ═══════════════════════════════════════════════════════════════════
 *
 * SITUACIÓN: Un hospital tiene un sistema de triaje. Los pacientes
 * llegan con diferentes niveles de urgencia. El sistema debe atender
 * primero a los pacientes más críticos, independientemente del orden
 * de llegada.
 *
 * SOLUCIÓN CON COLA DE PRIORIDAD (MAX-HEAP):
 *
 *   ColaPrioridad<int> colaEmergencias(true); // Max-heap
 *
 *   // Pacientes llegan (prioridad: 1=bajo, 5=crítico)
 *   colaEmergencias.insert(2); // Paciente con urgencia baja
 *   colaEmergencias.insert(5); // Paciente CRÍTICO
 *   colaEmergencias.insert(3); // Paciente con urgencia media
 *   colaEmergencias.insert(4); // Paciente con urgencia alta
 *   colaEmergencias.insert(1); // Paciente con urgencia muy baja
 *
 *   // Atender pacientes (siempre el más crítico primero)
 *   while (!colaEmergencias.empty()) {
 *       int urgencia = colaEmergencias.extract();
 *       cout << "Atendiendo paciente con urgencia: " << urgencia << endl;
 *       // Orden de atención: 5, 4, 3, 2, 1 (por prioridad, no por llegada)
 *   }
 *
 * ¿POR QUÉ COLA DE PRIORIDAD ES PERFECTA AQUÍ?
 * - Ordena por urgencia, no por tiempo de llegada
 * - Siempre atiende al más crítico primero
 * - Insertar y extraer son O(log n) - eficiente
 * - No necesita ordenar toda la lista cada vez
 *
 * OTROS CASOS: Planificación de procesos (SO), Dijkstra, eventos con tiempo
 *
 * ═══════════════════════════════════════════════════════════════════
 */

#include <iostream>
#include <vector>
#include <stdexcept>
#include <iomanip>
#include <algorithm>

using namespace std;

namespace EstructurasDatos {

    template<typename T>
    class ColaPrioridad {
    private:
        vector<T> heap;         // Array que representa el heap
        bool esMaxHeap;         // true para max-heap, false para min-heap

        /**
         * Obtiene el índice del padre
         */
        int padre(int i) const {
            return (i - 1) / 2;
        }

        /**
         * Obtiene el índice del hijo izquierdo
         */
        int hijoIzq(int i) const {
            return 2 * i + 1;
        }

        /**
         * Obtiene el índice del hijo derecho
         */
        int hijoDer(int i) const {
            return 2 * i + 2;
        }

        /**
         * Restaura la propiedad del heap hacia arriba (heapify up)
         * Complejidad: O(log n)
         */
        void heapifyUp(int indice) {
            if (indice == 0) return;

            int indicePadre = padre(indice);

            bool debeIntercambiar = esMaxHeap
                ? heap[indice] > heap[indicePadre]
                : heap[indice] < heap[indicePadre];

            if (debeIntercambiar) {
                swap(heap[indice], heap[indicePadre]);
                heapifyUp(indicePadre);
            }
        }

        /**
         * Restaura la propiedad del heap hacia abajo (heapify down)
         * Complejidad: O(log n)
         */
        void heapifyDown(int indice) {
            int hijoIzquierdo = hijoIzq(indice);
            int hijoDerecho = hijoDer(indice);
            int extremo = indice;  // Índice del elemento extremo (max o min)

            if (hijoIzquierdo < heap.size()) {
                bool debeIntercambiar = esMaxHeap
                    ? heap[hijoIzquierdo] > heap[extremo]
                    : heap[hijoIzquierdo] < heap[extremo];

                if (debeIntercambiar) {
                    extremo = hijoIzquierdo;
                }
            }

            if (hijoDerecho < heap.size()) {
                bool debeIntercambiar = esMaxHeap
                    ? heap[hijoDerecho] > heap[extremo]
                    : heap[hijoDerecho] < heap[extremo];

                if (debeIntercambiar) {
                    extremo = hijoDerecho;
                }
            }

            if (extremo != indice) {
                swap(heap[indice], heap[extremo]);
                heapifyDown(extremo);
            }
        }

    public:
        /**
         * Constructor: Inicializa una cola de prioridad
         * @param maxHeap true para max-heap, false para min-heap
         * Complejidad: O(1)
         */
        ColaPrioridad(bool maxHeap = true) : esMaxHeap(maxHeap) {
            cout << "Cola de prioridad creada ("
                 << (esMaxHeap ? "Max-Heap" : "Min-Heap") << ")" << endl;
        }

        /**
         * Inserta un elemento en la cola de prioridad
         * Complejidad: O(log n)
         */
        void insert(const T& elemento) {
            heap.push_back(elemento);
            heapifyUp(heap.size() - 1);
            cout << "  Insert: " << elemento << " (tamaño: " << heap.size() << ")" << endl;
        }

        /**
         * Extrae y retorna el elemento de mayor/menor prioridad
         * Complejidad: O(log n)
         * @throws runtime_error si la cola está vacía
         */
        T extract() {
            if (empty()) {
                throw runtime_error("Error: Cola de prioridad vacía");
            }

            T elemento = heap[0];
            heap[0] = heap.back();
            heap.pop_back();

            if (!empty()) {
                heapifyDown(0);
            }

            cout << "  Extract: " << elemento << " (tamaño: " << heap.size() << ")" << endl;
            return elemento;
        }

        /**
         * Retorna el elemento de mayor/menor prioridad sin eliminarlo
         * Complejidad: O(1)
         * @throws runtime_error si la cola está vacía
         */
        T peek() const {
            if (empty()) {
                throw runtime_error("Error: Cola de prioridad vacía");
            }
            return heap[0];
        }

        /**
         * Verifica si la cola está vacía
         * Complejidad: O(1)
         */
        bool empty() const {
            return heap.empty();
        }

        /**
         * Retorna el número de elementos
         * Complejidad: O(1)
         */
        int size() const {
            return heap.size();
        }

        /**
         * Muestra el heap en forma de árbol
         * Complejidad: O(n)
         */
        void mostrar() const {
            if (empty()) {
                cout << "  Cola de prioridad vacía" << endl;
                return;
            }

            cout << "  Estado del heap (árbol binario completo):" << endl;
            mostrarArbol(0, 0, "");
            cout << "\n  Array subyacente: [";
            for (size_t i = 0; i < heap.size(); i++) {
                cout << heap[i];
                if (i < heap.size() - 1) cout << ", ";
            }
            cout << "]" << endl;
        }

    private:
        /**
         * Muestra el heap en forma de árbol (recursivo)
         */
        void mostrarArbol(int indice, int nivel, string prefijo) const {
            if (indice >= heap.size()) return;

            // Mostrar hijo derecho primero
            int hijoDerecho = hijoDer(indice);
            if (hijoDerecho < heap.size()) {
                mostrarArbol(hijoDerecho, nivel + 1, prefijo + (hijoIzq(indice) < heap.size() ? "│   " : "    "));
            }

            // Mostrar nodo actual
            cout << prefijo;
            if (nivel > 0) {
                cout << (hijoDer(padre(indice)) == indice ? "└── " : "├── ");
            }
            cout << heap[indice];
            if (indice == 0) {
                cout << " (raíz)";
            }
            cout << endl;

            // Mostrar hijo izquierdo
            int hijoIzquierdo = hijoIzq(indice);
            if (hijoIzquierdo < heap.size()) {
                mostrarArbol(hijoIzquierdo, nivel + 1, prefijo + (hijoDerecho < heap.size() ? "│   " : "    "));
            }
        }
    };

} // namespace EstructurasDatos

// Ejemplo de uso
int main() {
    using namespace EstructurasDatos;

    cout << "═══════════════════════════════════════════════════════" << endl;
    cout << "  EJEMPLO: COLA DE PRIORIDAD (MAX-HEAP)" << endl;
    cout << "═══════════════════════════════════════════════════════" << endl;
    cout << endl;

    // Crear una cola de prioridad (max-heap)
    ColaPrioridad<int> cola(true);

    cout << "\n1. Insertando elementos con diferentes valores (prioridades):" << endl;
    cola.insert(30);
    cola.insert(10);
    cola.insert(50);
    cola.insert(20);
    cola.insert(40);
    cola.insert(15);

    cout << "\n2. Estado del heap:" << endl;
    cola.mostrar();

    cout << "\n3. Consultando el elemento de mayor prioridad:" << endl;
    cout << "  Elemento de mayor prioridad: " << cola.peek() << endl;

    cout << "\n4. Extrayendo elementos (de mayor a menor prioridad):" << endl;
    while (!cola.empty()) {
        int elemento = cola.extract();
        cout << "  Extraído: " << elemento << endl;
        if (!cola.empty()) {
            cout << "  Siguiente mayor prioridad: " << cola.peek() << endl;
        }
    }

    cout << "\n═══════════════════════════════════════════════════════" << endl;
    cout << "  EJEMPLO: COLA DE PRIORIDAD (MIN-HEAP)" << endl;
    cout << "═══════════════════════════════════════════════════════" << endl;
    cout << endl;

    // Crear una cola de prioridad (min-heap)
    ColaPrioridad<int> colaMin(false);

    cout << "\n1. Insertando elementos:" << endl;
    colaMin.insert(30);
    colaMin.insert(10);
    colaMin.insert(50);
    colaMin.insert(20);
    colaMin.insert(40);

    cout << "\n2. Estado del heap:" << endl;
    colaMin.mostrar();

    cout << "\n3. Extrayendo elementos (de menor a mayor prioridad):" << endl;
    while (!colaMin.empty()) {
        int elemento = colaMin.extract();
        cout << "  Extraído: " << elemento << endl;
    }

    cout << "\n═══════════════════════════════════════════════════════" << endl;
    cout << "  Ejemplo completado" << endl;
    cout << "═══════════════════════════════════════════════════════" << endl;

    return 0;
}

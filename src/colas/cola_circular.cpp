/**
 * Ejemplo: Cola (Queue) Circular implementada con Array
 *
 * Una cola circular resuelve el problema de desperdicio de espacio
 * en colas implementadas con arrays. Cuando el final llega al límite
 * del array, se "envuelve" al inicio si hay espacio disponible.
 *
 * Ventajas sobre cola simple:
 * - Mejor uso del espacio disponible
 * - No requiere redimensionamiento tan frecuente
 * - Operaciones O(1) garantizadas
 *
 * Implementación:
 * - Usa aritmética modular para "envolver" los índices
 * - Mantiene un espacio vacío para distinguir llena de vacía
 * - O usa un contador de elementos
 *
 * Complejidad:
 * - enqueue: O(1)
 * - dequeue: O(1)
 * - front: O(1)
 * - empty: O(1)
 * - size: O(1)
 *
 * ═══════════════════════════════════════════════════════════════════
 * CRITERIOS: COLA SIMPLE vs COLA CIRCULAR
 * ═══════════════════════════════════════════════════════════════════
 *
 * Use COLA SIMPLE cuando:
 *
 * ✓ Tamaño crece indefinidamente o se redimensiona
 * ✓ No hay problema con desperdicio de espacio
 * ✓ Implementación más simple es prioritaria
 *
 * Use COLA CIRCULAR cuando:
 *
 * ✓ Tamaño máximo fijo conocido
 * ✓ Quiere aprovechar mejor el espacio disponible
 * ✓ Evita redimensionamiento
 * ✓ Buffer de tamaño fijo (ej: audio, video)
 * ✓ Sistemas embebidos con memoria limitada
 *
 * ═══════════════════════════════════════════════════════════════════
 * EJEMPLO DE SITUACIÓN: Buffer Circular de Audio
 * ═══════════════════════════════════════════════════════════════════
 *
 * SITUACIÓN: Un sistema de audio en tiempo real necesita un buffer
 * de tamaño fijo para almacenar muestras de audio. Cuando el buffer
 * se llena, las muestras más antiguas se sobrescriben con las nuevas.
 * El sistema lee y escribe continuamente en el buffer.
 *
 * SOLUCIÓN CON COLA CIRCULAR:
 *
 *   ColaCircular<short> bufferAudio(1024); // Buffer de 1024 muestras
 *
 *   // Productor: captura de audio (escribe)
 *   while (capturando) {
 *       short muestra = capturarAudio();
 *       if (bufferAudio.full()) {
 *           // Buffer lleno - sobrescribir muestra más antigua
 *           bufferAudio.dequeue(); // Eliminar más antigua
 *       }
 *       bufferAudio.enqueue(muestra); // Agregar nueva
 *   }
 *
 *   // Consumidor: reproducción (lee)
 *   while (reproduciendo) {
 *       if (!bufferAudio.empty()) {
 *           short muestra = bufferAudio.dequeue();
 *           reproducirAudio(muestra);
 *       }
 *   }
 *
 *   // El buffer "da la vuelta" automáticamente
 *   // Cuando llega al final, vuelve al inicio
 *
 * ¿POR QUÉ COLA CIRCULAR ES PERFECTA AQUÍ?
 * - Tamaño fijo conocido (memoria limitada en tiempo real)
 * - Reutiliza espacio automáticamente
 * - No requiere redimensionamiento
 * - Operaciones O(1) garantizadas
 * - Implementa exactamente ring buffer usado en audio
 *
 * OTROS CASOS: Buffers de red, sistemas embebidos, procesamiento
 * de señales, cuando el tamaño máximo es conocido
 *
 * ═══════════════════════════════════════════════════════════════════
 */

#include <iostream>
#include <stdexcept>
#include <iomanip>

using namespace std;

namespace EstructurasDatos {

    template<typename T>
    class ColaCircular {
    private:
        T* elementos;           // Array para almacenar elementos
        int capacidad;          // Capacidad máxima
        int frente;             // Índice del elemento del frente
        int final;              // Índice donde se insertará el próximo elemento
        int cantidad;           // Cantidad actual de elementos

    public:
        /**
         * Constructor: Inicializa una cola vacía
         * Complejidad: O(1)
         */
        ColaCircular(int capacidadInicial = 10)
            : capacidad(capacidadInicial), frente(0), final(0), cantidad(0) {
            elementos = new T[capacidad];
            cout << "Cola circular creada con capacidad: " << capacidad << endl;
        }

        /**
         * Destructor: Libera memoria
         * Complejidad: O(1)
         */
        ~ColaCircular() {
            delete[] elementos;
        }

        /**
         * Inserta un elemento al final de la cola
         * Complejidad: O(1)
         * @throws std::runtime_error si la cola está llena
         */
        void enqueue(const T& elemento) {
            if (cantidad >= capacidad) {
                throw runtime_error("Error: Cola llena, no se puede hacer enqueue");
            }

            elementos[final] = elemento;
            final = (final + 1) % capacidad;  // Envolver al inicio si es necesario
            cantidad++;

            cout << "  Enqueue: " << elemento
                 << " (frente: " << frente << ", final: " << final
                 << ", cantidad: " << cantidad << ")" << endl;
        }

        /**
         * Elimina y retorna el elemento del frente
         * Complejidad: O(1)
         * @throws std::runtime_error si la cola está vacía
         */
        T dequeue() {
            if (empty()) {
                throw runtime_error("Error: Cola vacía, no se puede hacer dequeue");
            }

            T elemento = elementos[frente];
            frente = (frente + 1) % capacidad;  // Envolver al inicio si es necesario
            cantidad--;

            cout << "  Dequeue: " << elemento
                 << " (frente: " << frente << ", final: " << final
                 << ", cantidad: " << cantidad << ")" << endl;

            return elemento;
        }

        /**
         * Retorna el elemento del frente sin eliminarlo
         * Complejidad: O(1)
         * @throws std::runtime_error si la cola está vacía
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
         * Verifica si la cola está llena
         * Complejidad: O(1)
         */
        bool full() const {
            return cantidad >= capacidad;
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

            cout << "  Estado de la cola circular (de frente a final):" << endl;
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

            // Mostrar visualización del array circular
            cout << "\n  Visualización del array (índices):" << endl;
            cout << "  ";
            for (int i = 0; i < capacidad; i++) {
                if (i == frente && i == final && !empty()) {
                    cout << "[" << i << ":F/E]";
                } else if (i == frente) {
                    cout << "[" << i << ":F]";
                } else if (i == final) {
                    cout << "[" << i << ":E]";
                } else if (i >= frente && i < frente + cantidad) {
                    int pos = (frente + (i - frente)) % capacidad;
                    if (pos < frente + cantidad || (frente + cantidad > capacidad && pos < (frente + cantidad) % capacidad)) {
                        cout << "[" << i << ":*]";
                    } else {
                        cout << "[" << i << ":-]";
                    }
                } else if (frente > final && (i < final || i >= frente)) {
                    cout << "[" << i << ":*]";
                } else {
                    cout << "[" << i << ":-]";
                }
                cout << " ";
            }
            cout << endl;
        }
    };

} // namespace EstructurasDatos

// Ejemplo de uso
int main() {
    using namespace EstructurasDatos;

    cout << "═══════════════════════════════════════════════════════" << endl;
    cout << "  EJEMPLO: COLA CIRCULAR IMPLEMENTADA CON ARRAY" << endl;
    cout << "═══════════════════════════════════════════════════════" << endl;
    cout << endl;

    // Crear una cola circular de enteros con capacidad 5
    ColaCircular<int> cola(5);

    cout << "\n1. Insertando elementos (enqueue):" << endl;
    cola.enqueue(10);
    cola.enqueue(20);
    cola.enqueue(30);
    cola.enqueue(40);

    cout << "\n2. Estado actual de la cola:" << endl;
    cola.mostrar();

    cout << "\n3. Consultando el elemento del frente:" << endl;
    cout << "  Elemento en el frente: " << cola.front() << endl;

    cout << "\n4. Eliminando algunos elementos (dequeue):" << endl;
    cola.dequeue();
    cola.dequeue();

    cout << "\n5. Estado después de eliminar:" << endl;
    cola.mostrar();

    cout << "\n6. Insertando más elementos (demostrando el 'envolver'):" << endl;
    cola.enqueue(50);
    cola.enqueue(60);
    cola.enqueue(70);  // Esto debería llenar la cola

    cout << "\n7. Estado después de insertar más (mostrando el efecto circular):" << endl;
    cola.mostrar();

    cout << "\n8. Intentando insertar en cola llena:" << endl;
    try {
        cola.enqueue(80);
    } catch (const exception& e) {
        cout << "  " << e.what() << endl;
    }

    cout << "\n9. Eliminando todos los elementos:" << endl;
    while (!cola.empty()) {
        cola.dequeue();
    }

    cout << "\n10. Estado final (vacía):" << endl;
    cola.mostrar();

    cout << "\n═══════════════════════════════════════════════════════" << endl;
    cout << "  Ejemplo completado" << endl;
    cout << "═══════════════════════════════════════════════════════" << endl;

    return 0;
}

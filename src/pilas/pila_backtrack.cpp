/**
 * Ejemplo: Backtracking usando Pila
 *
 * El backtracking es una técnica algorítmica que explora todas las
 * soluciones posibles de un problema de manera sistemática, retrocediendo
 * cuando encuentra que una solución parcial no puede llevar a una solución válida.
 *
 * Ejemplo: Resolver un laberinto
 *
 * La pila se usa para:
 * - Mantener el camino actual (historial de movimientos)
 * - Permitir retroceder cuando se encuentra un callejón sin salida
 *
 * Algoritmo:
 * 1. Comenzar en la posición inicial
 * 2. Marcar posición como visitada
 * 3. Si es la salida: solución encontrada
 * 4. Intentar moverse en todas las direcciones posibles
 * 5. Para cada dirección válida: hacer push y recursión
 * 6. Si ninguna dirección funciona: hacer pop (backtrack)
 *
 * Complejidad: O(4^n) en el peor caso, donde n es el número de celdas
 *
 * ═══════════════════════════════════════════════════════════════════
 * CRITERIOS PARA USAR BACKTRACKING
 * ═══════════════════════════════════════════════════════════════════
 *
 * Use BACKTRACKING cuando:
 *
 * 1. PROBLEMAS DE EXPLORACIÓN:
 *    - Necesita explorar todas las soluciones posibles
 *    - El espacio de búsqueda es grande pero finito
 *    - Puede descartar soluciones parciales temprano
 *
 * 2. CARACTERÍSTICAS DEL PROBLEMA:
 *    - Soluciones se construyen incrementalmente
 *    - Puede verificar si una solución parcial es válida
 *    - Puede determinar si una solución parcial puede llevar a solución
 *    - Retroceder cuando encuentra callejón sin salida
 *
 * 3. USO DE LA PILA:
 *    - Mantener el estado actual (camino, decisiones)
 *    - Permitir retroceder eficientemente
 *    - Guardar historial de decisiones
 *
 * 4. CASOS DE USO ESPECÍFICOS:
 *    ✓ Resolver laberintos
 *    ✓ Problema de las N-Reinas
 *    ✓ Sudoku solver
 *    ✓ Generación de permutaciones/combinaciones
 *    ✓ Problema del viajante (TSP) - versión exacta
 *    ✓ Coloreo de grafos
 *    ✓ Subset sum problem
 *    ✓ Problemas de constraint satisfaction
 *
 * 5. CUÁNDO ES APROPIADO:
 *    - El espacio de búsqueda no es demasiado grande
 *    - Puede podar (pruning) muchas ramas
 *    - No hay algoritmo más eficiente conocido
 *    - Necesita encontrar TODAS las soluciones
 *
 * NO use BACKTRACKING cuando:
 *
 * ✗ El espacio de búsqueda es exponencialmente grande
 * ✗ Existe un algoritmo más eficiente (greedy, DP, etc.)
 * ✗ Solo necesita una solución aproximada
 * ✗ El problema tiene estructura que permite optimización
 *
 * ═══════════════════════════════════════════════════════════════════
 * EJEMPLO DE SITUACIÓN: Resolver Laberinto o Puzzle
 * ═══════════════════════════════════════════════════════════════════
 *
 * SITUACIÓN: Un juego necesita encontrar un camino desde el inicio
 * hasta la salida de un laberinto. Si llega a un callejón sin salida,
 * debe retroceder y probar otro camino. El sistema debe recordar el
 * camino actual y poder retroceder eficientemente.
 *
 * SOLUCIÓN CON PILA (BACKTRACKING):
 *
 *   ResolvedorLaberinto resolvedor(laberinto, inicio, fin);
 *   stack<Posicion> camino = resolvedor.resolver();
 *
 *   // Proceso interno:
 *   // 1. Comenzar en inicio → push(inicio)
 *   // 2. Mover a posición válida → push(nuevaPosicion)
 *   // 3. Si encuentra salida → solución encontrada
 *   // 4. Si callejón sin salida → pop() (retroceder)
 *   // 5. Probar siguiente dirección
 *   // 6. Repetir hasta encontrar solución o explorar todo
 *
 *   // La pila mantiene el camino actual:
 *   // [inicio] → [inicio, pos1] → [inicio, pos1, pos2]
 *   // → [inicio, pos1] (backtrack) → [inicio, pos1, pos3] ...
 *
 * ¿POR QUÉ PILA ES PERFECTA AQUÍ?
 * - Necesita retroceder al último punto válido (LIFO)
 * - La pila mantiene automáticamente el camino actual
 * - Backtrack es simplemente pop() - muy eficiente
 * - No necesita buscar dónde retroceder
 * - Implementa naturalmente la exploración recursiva
 *
 * OTROS CASOS: N-Reinas, Sudoku, generación de permutaciones,
 * problemas de constraint satisfaction
 *
 * ═══════════════════════════════════════════════════════════════════
 */

#include <iostream>
#include <vector>
#include <stack>
#include <iomanip>

using namespace std;

namespace EstructurasDatos {

    struct Posicion {
        int fila;
        int columna;

        Posicion(int f, int c) : fila(f), columna(c) {}

        bool operator==(const Posicion& otra) const {
            return fila == otra.fila && columna == otra.columna;
        }
    };

    class ResolvedorLaberinto {
    private:
vector<vector<char>> laberinto;
        int filas;
        int columnas;
        Posicion inicio;
        Posicion fin;

        /**
         * Verifica si una posición es válida y transitable
         */
        bool esValida(int fila, int columna) const {
            return fila >= 0 && fila < filas &&
                   columna >= 0 && columna < columnas &&
                   laberinto[fila][columna] != '#' &&
                   laberinto[fila][columna] != 'V'; // No visitada
        }

        /**
         * Resuelve el laberinto usando backtracking con pila
         * Complejidad: O(4^n) en el peor caso
         */
        bool resolverRecursivo(int fila, int col, stack<Posicion>& camino) {
            // Verificar si llegamos al final
            if (fila == fin.fila && col == fin.columna) {
                camino.push(Posicion(fila, col));
                return true;
            }

            // Marcar como visitada
            if (laberinto[fila][col] != 'I' && laberinto[fila][col] != 'F') {
                laberinto[fila][col] = 'V';
            }

            // Intentar moverse en las 4 direcciones
            int direcciones[4][2] = {{0, 1}, {1, 0}, {0, -1}, {-1, 0}};
            char nombres[4] = {'→', '↓', '←', '↑'};

            for (int i = 0; i < 4; i++) {
                int nuevaFila = fila + direcciones[i][0];
                int nuevaCol = col + direcciones[i][1];

                if (esValida(nuevaFila, nuevaCol)) {
                    camino.push(Posicion(fila, col));

cout << "  Moviendo " << nombres[i]
                              << " desde (" << fila << "," << col
                              << ") hacia (" << nuevaFila << "," << nuevaCol << ")" << endl;

                    if (resolverRecursivo(nuevaFila, nuevaCol, camino)) {
                        return true;
                    }

                    // Backtrack: retroceder
                    camino.pop();
cout << "  Backtrack desde (" << nuevaFila << "," << nuevaCol << ")" << endl;
                }
            }

            return false;
        }

    public:
        ResolvedorLaberinto(const vector<vector<char>>& lab,
                           Posicion ini, Posicion f)
            : laberinto(lab), filas(lab.size()),
              columnas(lab[0].size()), inicio(ini), fin(f) {}

        /**
         * Resuelve el laberinto y retorna el camino
         */
stack<Posicion> resolver() {
stack<Posicion> camino;

cout << "\nIniciando resolución del laberinto..." << endl;
cout << "Inicio: (" << inicio.fila << "," << inicio.columna << ")" << endl;
cout << "Fin: (" << fin.fila << "," << fin.columna << ")" << endl;
cout << endl;

            if (resolverRecursivo(inicio.fila, inicio.columna, camino)) {
cout << "\n¡Laberinto resuelto!" << endl;
            } else {
cout << "\nNo se encontró solución" << endl;
            }

            return camino;
        }

        /**
         * Muestra el laberinto con el camino marcado
         */
        void mostrarLaberinto() const {
cout << "\nLaberinto:" << endl;
cout << "  ";
            for (int j = 0; j < columnas; j++) {
cout << j % 10;
            }
cout << endl;

            for (int i = 0; i < filas; i++) {
cout << i % 10 << " ";
                for (int j = 0; j < columnas; j++) {
                    char c = laberinto[i][j];
                    if (c == '#') {
cout << "█";
                    } else if (c == 'I') {
cout << "S"; // Start
                    } else if (c == 'F') {
cout << "E"; // End
                    } else if (c == 'V') {
cout << "·";
                    } else {
cout << " ";
                    }
                }
cout << endl;
            }
cout << "  Leyenda: S=Inicio, E=Fin, █=Muro, ·=Visitado" << endl;
        }

        /**
         * Muestra el camino encontrado
         */
        void mostrarCamino(stack<Posicion> camino) {
            if (camino.empty()) {
cout << "\nNo hay camino para mostrar" << endl;
                return;
            }

cout << "\nCamino encontrado (" << camino.size() << " pasos):" << endl;
vector<Posicion> pasos;

            while (!camino.empty()) {
                pasos.push_back(camino.top());
                camino.pop();
            }

            // Mostrar en orden inverso (del inicio al fin)
            for (int i = pasos.size() - 1; i >= 0; i--) {
cout << "  (" << pasos[i].fila << "," << pasos[i].columna << ")";
                if (i > 0) cout << " → ";
                if ((pasos.size() - i) % 5 == 0) cout << endl;
            }
cout << endl;
        }
    };

} // namespace EstructurasDatos

// Ejemplo de uso
int main() {
    using namespace EstructurasDatos;

cout << "═══════════════════════════════════════════════════════" << endl;
cout << "  EJEMPLO: BACKTRACKING CON PILA - RESOLVEDOR DE LABERINTO" << endl;
cout << "═══════════════════════════════════════════════════════" << endl;

    // Crear un laberinto simple
    // '#' = muro, ' ' = camino libre, 'I' = inicio, 'F' = fin
vector<vector<char>> laberinto = {
        {'#', '#', '#', '#', '#', '#', '#', '#'},
        {'#', 'I', ' ', ' ', '#', ' ', ' ', '#'},
        {'#', ' ', '#', ' ', '#', ' ', '#', '#'},
        {'#', ' ', '#', ' ', ' ', ' ', ' ', '#'},
        {'#', ' ', '#', '#', '#', '#', ' ', '#'},
        {'#', ' ', ' ', ' ', ' ', ' ', ' ', '#'},
        {'#', '#', '#', '#', '#', '#', 'F', '#'},
        {'#', '#', '#', '#', '#', '#', '#', '#'}
    };

    Posicion inicio(1, 1);
    Posicion fin(6, 6);

    ResolvedorLaberinto resolvedor(laberinto, inicio, fin);

cout << "\nLaberinto inicial:" << endl;
    resolvedor.mostrarLaberinto();

stack<Posicion> camino = resolvedor.resolver();

    resolvedor.mostrarCamino(camino);

cout << "\n═══════════════════════════════════════════════════════" << endl;
cout << "  Ejemplo completado" << endl;
cout << "═══════════════════════════════════════════════════════" << endl;

    return 0;
}

/**
 * Ejemplo: Evaluador de Notación Polaca Inversa (RPN)
 *
 * La notación polaca inversa (Reverse Polish Notation) es una forma
 * de escribir expresiones matemáticas donde los operadores siguen a
 * sus operandos.
 *
 * Ejemplo:
 *   Infija:    (3 + 4) * 5
 *   Polaca:    3 4 + 5 *
 *
 * Ventajas:
 * - No requiere paréntesis
 * - Fácil de evaluar usando una pila
 * - Usada en calculadoras HP y algunos lenguajes (Forth, PostScript)
 *
 * Algoritmo:
 * 1. Leer tokens de izquierda a derecha
 * 2. Si es número: push a la pila
 * 3. Si es operador: pop dos operandos, aplicar operación, push resultado
 * 4. Al final, el resultado está en la cima de la pila
 *
 * Complejidad: O(n) donde n es el número de tokens
 *
 * ═══════════════════════════════════════════════════════════════════
 * CRITERIOS PARA USAR NOTACIÓN POLACA INVERSA (RPN)
 * ═══════════════════════════════════════════════════════════════════
 *
 * Use NOTACIÓN POLACA INVERSA cuando:
 *
 * 1. EVALUACIÓN DE EXPRESIONES:
 *    - Necesita evaluar expresiones matemáticas
 *    - Quiere evitar el manejo de paréntesis
 *    - Evaluación más simple y eficiente
 *
 * 2. VENTAJAS DE RPN:
 *    ✓ No requiere paréntesis (sin ambigüedad)
 *    ✓ Fácil de evaluar con una pila
 *    ✓ Algoritmo simple y directo
 *    ✓ Menos errores de precedencia
 *
 * 3. CASOS DE USO:
 *    ✓ Calculadoras (especialmente HP)
 *    ✓ Lenguajes como Forth, PostScript
 *    ✓ Compiladores (conversión de expresiones)
 *    ✓ Evaluadores de expresiones
 *    ✓ Sistemas embebidos
 *
 * 4. CUÁNDO ES MEJOR QUE NOTACIÓN INFIJA:
 *    - Expresiones complejas con muchos paréntesis
 *    - Cuando la precedencia es confusa
 *    - Sistemas donde la entrada es tokenizada
 *    - Cuando quiere evitar parsing complejo
 *
 * ═══════════════════════════════════════════════════════════════════
 * EJEMPLO DE SITUACIÓN: Calculadora Científica con Entrada RPN
 * ═══════════════════════════════════════════════════════════════════
 *
 * SITUACIÓN: Una calculadora científica permite ingresar expresiones
 * en notación polaca inversa (RPN). Esto evita la necesidad de
 * paréntesis y hace la evaluación más simple y eficiente.
 *
 * SOLUCIÓN CON PILA:
 *
 *   EvaluadorRPN calculadora;
 *
 *   // Usuario ingresa: "3 4 + 5 *"
 *   // Equivale a: (3 + 4) * 5 = 35
 *   double resultado = calculadora.evaluar("3 4 + 5 *");
 *   cout << "Resultado: " << resultado << endl;
 *
 *   // Proceso interno:
 *   // 1. Push 3 → pila: [3]
 *   // 2. Push 4 → pila: [3, 4]
 *   // 3. Pop 4, Pop 3, calcular 3+4=7, Push 7 → pila: [7]
 *   // 4. Push 5 → pila: [7, 5]
 *   // 5. Pop 5, Pop 7, calcular 7*5=35, Push 35 → pila: [35]
 *   // Resultado: 35
 *
 * ¿POR QUÉ PILA ES PERFECTA AQUÍ?
 * - RPN requiere procesar operandos en orden inverso
 * - Los últimos operandos se usan primero (LIFO)
 * - Evaluación es simple y directa
 * - No necesita manejar precedencia de operadores
 * - Algoritmo O(n) muy eficiente
 *
 * VENTAJAS: Usado en calculadoras HP, lenguajes Forth/PostScript,
 * compiladores para evaluar expresiones
 *
 * ═══════════════════════════════════════════════════════════════════
 */

#include <iostream>
#include <sstream>
#include <string>
#include <stack>
#include <stdexcept>
#include <cmath>
#include <vector>
#include <iomanip>
#include <cctype>

using namespace std;

namespace EstructurasDatos {

    class EvaluadorRPN {
    private:
stack<double> pila;

        /**
         * Verifica si un string es un número
         */
        bool esNumero(const string& token) {
            if (token.empty()) return false;

            // Permitir signo negativo al inicio
            size_t inicio = 0;
            if (token[0] == '-' && token.length() > 1) {
                inicio = 1;
            }

            bool tienePunto = false;
            for (size_t i = inicio; i < token.length(); i++) {
                if (token[i] == '.') {
                    if (tienePunto) return false; // Múltiples puntos
                    tienePunto = true;
                } else if (!isdigit(token[i])) {
                    return false;
                }
            }
            return true;
        }

        /**
         * Aplica una operación binaria
         */
        double aplicarOperacion(const string& operador) {
            if (pila.size() < 2) {
                throw runtime_error("Error: Faltan operandos para el operador " + operador);
            }

            double b = pila.top(); pila.pop();
            double a = pila.top(); pila.pop();
            double resultado;

            if (operador == "+") {
                resultado = a + b;
            } else if (operador == "-") {
                resultado = a - b;
            } else if (operador == "*") {
                resultado = a * b;
            } else if (operador == "/") {
                if (b == 0) {
                    throw runtime_error("Error: División por cero");
                }
                resultado = a / b;
            } else if (operador == "^") {
                resultado = pow(a, b);
            } else {
                throw runtime_error("Error: Operador desconocido: " + operador);
            }

cout << "    " << a << " " << operador << " " << b
                      << " = " << resultado << endl;

            return resultado;
        }

    public:
        /**
         * Evalúa una expresión en notación polaca inversa
         * Complejidad: O(n) donde n es el número de tokens
         */
        double evaluar(const string& expresion) {
            // Limpiar pila
            while (!pila.empty()) {
                pila.pop();
            }

istringstream iss(expresion);
string token;

cout << "\nEvaluando: " << expresion << endl;
cout << "Proceso:" << endl;

            while (iss >> token) {
                if (esNumero(token)) {
                    double numero = stod(token);
                    pila.push(numero);
cout << "  Push: " << numero << endl;
                } else {
                    // Es un operador
                    double resultado = aplicarOperacion(token);
                    pila.push(resultado);
cout << "  Push resultado: " << resultado << endl;
                }
            }

            if (pila.size() != 1) {
                throw runtime_error("Error: Expresión inválida (demasiados operandos)");
            }

            return pila.top();
        }

        /**
         * Muestra el estado actual de la pila
         */
        void mostrarPila() const {
stack<double> temp = pila;
cout << "  Estado de la pila:" << endl;
            if (temp.empty()) {
cout << "    (vacía)" << endl;
            } else {
cout << "    ┌─────┐" << endl;
                while (!temp.empty()) {
cout << "    │ " << setw(3) << temp.top() << " │" << endl;
                    temp.pop();
                }
cout << "    └─────┘" << endl;
            }
        }
    };

} // namespace EstructurasDatos

// Ejemplo de uso
int main() {
    using namespace EstructurasDatos;

cout << "═══════════════════════════════════════════════════════" << endl;
cout << "  EJEMPLO: EVALUADOR DE NOTACIÓN POLACA INVERSA (RPN)" << endl;
cout << "═══════════════════════════════════════════════════════" << endl;
cout << endl;

    EvaluadorRPN evaluador;

    // Ejemplos de expresiones
vector<pair<string, string>> ejemplos = {
        {"3 4 +", "3 + 4"},
        {"5 3 4 + *", "(3 + 4) * 5"},
        {"15 7 1 1 + - / 3 * 2 1 1 + + -", "15 / (7 - (1 + 1)) * 3 - (2 + (1 + 1))"},
        {"2 3 ^", "2^3"},
        {"10 2 / 3 +", "10 / 2 + 3"},
        {"4 5 6 * +", "4 + 5 * 6"}
    };

    for (size_t i = 0; i < ejemplos.size(); i++) {
cout << "\n═══════════════════════════════════════════════════════" << endl;
cout << "Ejemplo " << (i + 1) << ":" << endl;
cout << "  Notación infija: " << ejemplos[i].second << endl;
cout << "  Notación RPN:    " << ejemplos[i].first << endl;

        try {
            double resultado = evaluador.evaluar(ejemplos[i].first);
cout << "\n  Resultado: " << resultado << endl;
        } catch (const exception& e) {
cout << "\n  ERROR: " << e.what() << endl;
        }
    }

cout << "\n═══════════════════════════════════════════════════════" << endl;
cout << "  Ejemplo completado" << endl;
cout << "═══════════════════════════════════════════════════════" << endl;

    return 0;
}

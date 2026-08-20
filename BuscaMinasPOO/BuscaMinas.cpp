#include <iostream>
#include <vector>
#include <cstdlib> // Para rand y srand
#include <ctime>   // Para time
#include <string>

using namespace std;

// ============================================================================
// CLASE: Casilla
// DESCRIPCIÓN: Representa la unidad atómica del tablero. Administra
//              su propio estado individual (si tiene mina, si fue revelada, etc.).
// ============================================================================
class Casilla {
private:
    // ------------------------------------------------------------------------
    // PROPIEDADES PRIVADAS (ENCAPSULAMIENTO)
    // ------------------------------------------------------------------------
    bool tieneMina;        // Indica si la casilla contiene una mina
    bool revelada;         // Indica si la casilla ya fue descubierta
    bool marcada;          // Indica si el jugador colocó una bandera
    int minasAlrededor;    // Cantidad de minas en las 8 casillas adyacentes

public:
    // ------------------------------------------------------------------------
    // CONSTRUCTOR Y MÉTODOS PÚBLICOS (GETTERS Y SETTERS)
    // ------------------------------------------------------------------------

    /**
     * CONSTRUCTOR: Inicializa la casilla en su estado por defecto
     * (sin mina, oculta, sin marcar y con cero minas vecinas).
     */
    Casilla() : tieneMina(false), revelada(false), marcada(false), minasAlrededor(0) {}

    // Getters y Setters para mantener el control de acceso a los atributos
    bool getTieneMina() const { return tieneMina; }
    void setTieneMina(bool val) { tieneMina = val; }

    bool getEstaRevelada() const { return revelada; }
    void setRevelada(bool val) { revelada = val; }

    bool getEstaMarcada() const { return marcada; }
    void alternarMarca() { marcada = !marcada; } // Coloca o quita una bandera

    int getMinasAlrededor() const { return minasAlrededor; }
    void setMinasAlrededor(int val) { minasAlrededor = val; }
};

// ============================================================================
// CLASE: Tablero
// DESCRIPCIÓN: Clase contenedora que gestiona la matriz de casillas,
//              la generación de minas, el cálculo de pistas y las reglas del juego.
// ============================================================================
class Tablero {
private:
    // ------------------------------------------------------------------------
    // PROPIEDADES PRIVADAS
    // ------------------------------------------------------------------------
    int filas;
    int columnas;
    int numMinas;
    vector<vector<Casilla>> grilla; // Matriz dinámica de Objetos de la clase Casilla
    bool juegoTerminado;            // Estado final del bucle del juego
    bool victoria;                  // Indica si el jugador ganó o perdió

    // ------------------------------------------------------------------------
    // MÉTODOS PRIVADOS (LÓGICA INTERNA)
    // ------------------------------------------------------------------------

    /**
     * Valida si las coordenadas ingresadas están dentro de los límites de la matriz.
     */
    bool esValida(int f, int c) const {
        return f >= 0 && f < filas&& c >= 0 && c < columnas;
    }

    /**
     * Distribuye las minas aleatoriamente dentro del tablero evitando superposiciones.
     */
    void generarMinas() {
        int colocadas = 0;
        while (colocadas < numMinas) {
            int f = rand() % filas;
            int c = rand() % columnas;
            if (!grilla[f][c].getTieneMina()) {
                grilla[f][c].setTieneMina(true);
                colocadas++;
            }
        }
    }

    /**
     * Recorre cada casilla y calcula cuántas minas hay en las 8 casillas vecinas.
     */
    void calcularMinasAdyacentes() {
        for (int r = 0; r < filas; ++r) {
            for (int c = 0; c < columnas; ++c) {
                if (grilla[r][c].getTieneMina()) continue;

                int contador = 0;
                // Inspeccionar las 8 posiciones adyacentes usando desplazamientos (-1, 0, 1)
                for (int dr = -1; dr <= 1; ++dr) {
                    for (int dc = -1; dc <= 1; ++dc) {
                        int nr = r + dr;
                        int nc = c + dc;
                        if (esValida(nr, nc) && grilla[nr][nc].getTieneMina()) {
                            contador++;
                        }
                    }
                }
                grilla[r][c].setMinasAlrededor(contador);
            }
        }
    }

public:
    // ------------------------------------------------------------------------
    // MÉTODOS PÚBLICOS (INTERFAZ)
    // ------------------------------------------------------------------------

    /**
     * CONSTRUCTOR DEL TABLERO
     * @param f Cantidad de filas.
     * @param c Cantidad de columnas.
     * @param minas Cantidad total de minas a esconder.
     */
    Tablero(int f, int c, int minas) : filas(f), columnas(c), numMinas(minas), juegoTerminado(false), victoria(false) {
        // Inicializar la grilla con casillas
        grilla = vector<vector<Casilla>>(filas, vector<Casilla>(columnas));
        generarMinas();
        calcularMinasAdyacentes();
    }

    /**
     * Imprime en pantalla la matriz del juego con sus encabezados de fila y columna.
     */
    void mostrar() const {
        cout << "\n   ";
        for (int c = 0; c < columnas; ++c) cout << c << " ";
        cout << "\n  +" << string(columnas * 2, '-') << "\n";

        for (int r = 0; r < filas; ++r) {
            cout << r << " |";
            for (int c = 0; c < columnas; ++c) {
                const Casilla& cas = grilla[r][c];
                if (cas.getEstaMarcada()) {
                    cout << "F "; // F = Flag (Bandera)
                }
                else if (!cas.getEstaRevelada()) {
                    cout << ". "; // Oculto
                }
                else if (cas.getTieneMina()) {
                    cout << "* "; // Mina
                }
                else {
                    if (cas.getMinasAlrededor() == 0) cout << "  "; // Casilla vacía
                    else cout << cas.getMinasAlrededor() << " ";    // Pista numérica
                }
            }
            cout << "\n";
        }
    }

    /**
     * Procesa la solicitud de revelar una casilla. Aplica recursividad para despejar
     * áreas sin minas adyacentes.
     */
    void revelarCasilla(int r, int c) {
        if (!esValida(r, c) || grilla[r][c].getEstaRevelada() || grilla[r][c].getEstaMarcada()) return;

        grilla[r][c].setRevelada(true);

        // Si la casilla tiene mina, el jugador pierde
        if (grilla[r][c].getTieneMina()) {
            juegoTerminado = true;
            victoria = false;
            return;
        }

        // RECURSIVIDAD: Si no tiene minas adyacentes, revela automáticamente las casillas vecinas
        if (grilla[r][c].getMinasAlrededor() == 0) {
            for (int dr = -1; dr <= 1; ++dr) {
                for (int dc = -1; dc <= 1; ++dc) {
                    if (dr != 0 || dc != 0) {
                        revelarCasilla(r + dr, c + dc);
                    }
                }
            }
        }

        verificarVictoria();
    }

    /**
     * Permite marcar o desmarcar una casilla con una bandera ('F').
     */
    void marcarCasilla(int r, int c) {
        if (esValida(r, c) && !grilla[r][c].getEstaRevelada()) {
            grilla[r][c].alternarMarca();
        }
    }

    /**
     * Evalúa si todas las casillas sin minas han sido descubiertas.
     */
    void verificarVictoria() {
        for (int r = 0; r < filas; ++r) {
            for (int c = 0; c < columnas; ++c) {
                if (!grilla[r][c].getTieneMina() && !grilla[r][c].getEstaRevelada()) {
                    return; // Todavía quedan casillas limpias por revelar
                }
            }
        }
        juegoTerminado = true;
        victoria = true;
    }

    bool estaTerminado() const { return juegoTerminado; }
    bool esVictoria() const { return victoria; }
};

// ============================================================================
// FUNCIÓN PRINCIPAL (MAIN)
// ============================================================================
int main() {
    // Inicializar la semilla para valores aleatorios
    srand(static_cast<unsigned int>(time(0)));

    cout << "=========================================\n";
    cout << "      BUSCAMINAS EN C++ (POO)            \n";
    cout << "=========================================\n";

    // INSTANCIACIÓN DEL OBJETO 'juego' (Tablero de 8x8 con 10 minas)
    Tablero juego(8, 8, 10);

    // BUCLE DEL JUEGO (GAME LOOP)
    while (!juego.estaTerminado()) {
        juego.mostrar();

        int fila, col;
        char accion;
        cout << "\nIngresa accion (r = revelar, m = marcar) y coordenadas (fila columna): ";
        cout << "\nEjemplo: r 2 3  o  m 4 1\n> ";
        cin >> accion >> fila >> col;

        if (accion == 'r' || accion == 'R') {
            juego.revelarCasilla(fila, col);
        }
        else if (accion == 'm' || accion == 'M') {
            juego.marcarCasilla(fila, col);
        }
        else {
            cout << "-> Accion no valida. Intenta de nuevo.\n";
        }
    }

    // MOSTRAR RESULTADO FINAL
    juego.mostrar();
    if (juego.esVictoria()) {
        cout << "\n¡FELICIDADES! Has despejado el campo sin activar ninguna mina.\n";
    }
    else {
        cout << "\n¡BOOM! Has pisado una mina. Juego terminado.\n";
    }

    return 0;
}
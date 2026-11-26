//Cesar Cardenas - A00844803

#ifndef HASH_H
#define HASH_H

#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdlib>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <list>
#include <set>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

// ---------------------------------------------------------------
// Utilidades
// ---------------------------------------------------------------

bool esPrimo(int n) {
    if (n < 2) return false;
    for (int i = 2; i * i <= n; i++)
        if (n % i == 0) return false;
    return true;
}

int siguientePrimo(int n) {
    while (!esPrimo(n)) n++;
    return n;
}

// Matricula valida: 'A' seguida de 8 digitos
bool matriculaValida(const string& k) {
    if (k.size() != 9 || k[0] != 'A') return false;
    for (int i = 1; i < 9; i++)
        if (!isdigit((unsigned char)k[i])) return false;
    return true;
}

// Quita espacios, comillas, BOM y \r; pasa a mayusculas
string limpiar(string s) {
    if (s.size() >= 3 && s.substr(0, 3) == "\xEF\xBB\xBF") s.erase(0, 3);
    string r;
    for (char c : s)
        if (!isspace((unsigned char)c) && c != '"' && c != '\'') r += toupper((unsigned char)c);
    return r;
}

// Lee el CSV y guarda las matriculas en `lista` (sin repetidas).
// Busca en cada linea cualquier campo con formato de matricula,
// asi que no importa en que columna este ni si hay encabezado.
// Devuelve false si no se pudo abrir el archivo.
bool cargarCSV(const string& archivo, vector<string>& lista, int& repetidas, int& sinMatricula) {
    ifstream f(archivo);
    if (!f.is_open()) return false;

    set<string> vistas;
    string linea;
    repetidas = 0;
    sinMatricula = 0;

    while (getline(f, linea)) {
        replace(linea.begin(), linea.end(), ';', ',');
        replace(linea.begin(), linea.end(), '\t', ',');
        stringstream ss(linea);
        string campo;
        bool encontrada = false;
        while (getline(ss, campo, ',')) {
            string k = limpiar(campo);
            if (matriculaValida(k)) {
                encontrada = true;
                if (vistas.insert(k).second) lista.push_back(k);
                else repetidas++;
            }
        }
        if (!encontrada && !limpiar(linea).empty()) sinMatricula++;
    }
    return true;
}

// ---------------------------------------------------------------
// Funciones hash
// tipo: 0 = k mod m   1 = polinomial base 31 (Horner)
//       2 = digitos 1-2 (mala)   3 = ultimos 2 digitos
// Si mostrar = true, imprime el calculo paso a paso.
// ---------------------------------------------------------------

int calcularHash(const string& k, int m, int tipo, bool mostrar = false) {
    int h = 0;
    if (tipo == 0) {
        long long num = stoll(k.substr(1));
        h = num % m;
        if (mostrar) cout << "  numero = " << num << "\n  h = " << num << " mod " << m << " = " << h << "\n";
    } else if (tipo == 1) {
        for (char c : k) {
            int codigo = (unsigned char)c;
            int nuevo = (h * 31 + codigo) % m;
            if (mostrar)
                cout << "  '" << c << "' (" << codigo << "): (" << h << "*31 + " << codigo
                     << ") mod " << m << " = " << nuevo << "\n";
            h = nuevo;
        }
        if (mostrar) cout << "  h = " << h << "\n";
    } else {
        string d = (tipo == 2) ? k.substr(1, 2) : k.substr(7, 2);
        int v = stoi(d);
        h = v % m;
        if (mostrar) cout << "  digitos = \"" << d << "\"\n  h = " << v << " mod " << m << " = " << h << "\n";
    }
    return h;
}

string nombreHash(int tipo, int m) {
    string sm = to_string(m);
    if (tipo == 0) return "k mod " + sm;
    if (tipo == 1) return "polinomial base 31 mod " + sm;
    if (tipo == 2) return "digitos 1-2 mod " + sm;
    return "ultimos 2 digitos mod " + sm;
}

// ---------------------------------------------------------------
// Tabla hash
// modo: 0 = encadenamiento   1 = sondeo lineal
// ---------------------------------------------------------------

class TablaHash {
public:
    int m;        // tamano de la tabla
    int n;        // claves guardadas
    int modo;     // 0 encadenamiento, 1 sondeo lineal
    int tipo;     // funcion hash (ver calcularHash)
    bool lapida;       // sondeo: borrar con lapida
    bool autoRehash;   // rehash cuando alfa > 0.75

    TablaHash(int m_ = 11, int modo_ = 0, int tipo_ = 0) {
        m = m_;
        modo = modo_;
        tipo = tipo_;
        lapida = true;
        autoRehash = false;
        reservar();
    }

    // ----- Operaciones -----

    bool insertar(const string& k, bool mostrar = true) {
        if (mostrar) {
            cout << "\n--- Insertar " << k << " ---\n";
            calcularHash(k, m, tipo, true);
        }
        int casilla;
        buscarInterno(k, casilla, false);
        if (casilla != -1) {
            if (mostrar) cout << "[X] Ya esta en la tabla.\n";
            return false;
        }
        if (!agregar(k)) {
            if (mostrar) cout << "[X] Tabla llena. Activa el rehash o aumenta m.\n";
            return false;
        }
        if (mostrar)
            cout << "[OK] Insertada en la casilla " << ultimaCasilla
                 << (huboColision ? " (hubo colision)" : " (sin colision)") << "\n";

        if (autoRehash && (double)n / m > 0.75) {
            int nuevoM = siguientePrimo(2 * m + 1);
            reconstruir(nuevoM, modo, tipo);
            cout << "    Rehash automatico: m = " << nuevoM << "\n";
        }
        return true;
    }

    void buscar(const string& k) {
        cout << "\n--- Buscar " << k << " ---\n";
        calcularHash(k, m, tipo, true);
        int casilla;
        int comp = buscarInterno(k, casilla, true);
        if (casilla != -1) cout << "[OK] Encontrada en la casilla " << casilla << " tras " << comp << " comparacion(es).\n";
        else cout << "[X] No esta en la tabla (" << comp << " comparacion(es)).\n";
    }

    void borrar(const string& k) {
        cout << "\n--- Borrar " << k << " ---\n";
        calcularHash(k, m, tipo, true);
        int casilla;
        buscarInterno(k, casilla, true);
        if (casilla == -1) {
            cout << "[X] No esta en la tabla.\n";
            return;
        }
        if (modo == 0) {
            cadenas[casilla].remove(k);
        } else if (lapida) {
            estado[casilla] = 2;
        } else {
            estado[casilla] = 0;
            casillas[casilla] = "";
        }
        n--;
        claves.erase(find(claves.begin(), claves.end(), k));
        cout << "[OK] Borrada de la casilla " << casilla;
        if (modo == 1) cout << (lapida ? " (queda una lapida)" : " (sin lapida: puede romper busquedas)");
        cout << "\n";
    }

    void vaciar() {
        claves.clear();
        reservar();
    }

    // Cambia tamano / modo / funcion y reinserta todas las claves
    int reconstruir(int nuevoM, int nuevoModo, int nuevoTipo) {
        vector<string> viejas = claves;
        m = nuevoM;
        modo = nuevoModo;
        tipo = nuevoTipo;
        vaciar();
        int perdidas = 0;
        for (const string& k : viejas)
            if (!agregar(k)) perdidas++;
        if (perdidas) cout << "Aviso: " << perdidas << " clave(s) no cupieron y se perdieron.\n";
        return perdidas;
    }

    // ----- Salida -----

    void imprimir(bool completa = false) const {
        cout << "\n==================== TABLAS HASH ====================\n";
        cout << "n = " << n << "   m = " << m << (esPrimo(m) ? " (primo)" : " (no primo)")
             << "   alfa = " << fixed << setprecision(2) << (double)n / m;
        if ((double)n / m > 0.75) cout << "  [alfa > 0.75]";
        cout << "\n" << (modo == 0 ? "Encadenamiento" : "Sondeo lineal")
             << " | h(k) = " << nombreHash(tipo, m) << "\n";
        cout << "-----------------------------------------------------\n";

        if (m > 40 && !completa) {
            cout << "Tabla grande: se omite el dibujo (opcion 9 para verla completa).\n";
            if (modo == 0) {
                int mayor = 0, vacias = 0;
                for (int i = 0; i < m; i++) {
                    mayor = max(mayor, (int)cadenas[i].size());
                    if (cadenas[i].empty()) vacias++;
                }
                cout << "Casillas vacias: " << vacias << "   Cadena mas larga: " << mayor << "\n";
            } else {
                int borradas = 0;
                for (int i = 0; i < m; i++)
                    if (estado[i] == 2) borradas++;
                cout << "Casillas ocupadas: " << n << "   Lapidas: " << borradas << "\n";
            }
            return;
        }

        for (int i = 0; i < m; i++) {
            cout << " " << setw(3) << i << " | ";
            if (modo == 0) {
                if (cadenas[i].empty()) cout << "-";
                bool primero = true;
                for (const string& k : cadenas[i]) {
                    if (!primero) cout << " -> ";
                    cout << k;
                    primero = false;
                }
            } else if (estado[i] == 0) {
                cout << "-";
            } else if (estado[i] == 2) {
                cout << "[BORRADA]";
            } else {
                cout << casillas[i];
                int h = calcularHash(casillas[i], m, tipo);
                if (h != i) cout << "   (h=" << h << ", desplazada)";
            }
            cout << "\n";
        }
    }

    // Costo de buscar: teorico vs real
    void costos() const {
        double a = (double)n / m;
        double teoExito, teoFalla;
        if (modo == 0) {
            teoExito = 1 + a / 2;
            teoFalla = 1 + a;
        } else if (a < 1) {
            teoExito = 0.5 * (1 + 1 / (1 - a));
            teoFalla = 0.5 * (1 + 1 / ((1 - a) * (1 - a)));
        } else {
            teoExito = teoFalla = INFINITY;
        }

        // Real exitosa: promedio sobre las claves guardadas
        double realExito = 0;
        for (const string& k : claves) {
            int casilla;
            realExito += buscarInterno(k, casilla, false);
        }
        if (n > 0) realExito /= n;

        // Real fallida: promedio sobre las m casillas de inicio posibles
        double realFalla = 0;
        for (int h = 0; h < m; h++) realFalla += costoFallo(h);
        realFalla /= m;

        cout << "\n--- Costo de buscar con alfa = " << fixed << setprecision(2) << a << " ---\n";
        cout << left << setw(22) << "" << setw(10) << "Teorico" << "Real\n";
        cout << setw(22) << "Busqueda exitosa" << setw(10) << teoExito;
        if (n > 0) cout << realExito;
        else cout << "-";
        cout << "\n" << setw(22) << "Busqueda fallida" << setw(10) << teoFalla << realFalla << "\n" << right;
        cout << "Teorico (hash uniforme):\n"
                "  Encadenamiento: 1 + a/2 y 1 + a\n"
                "  Sondeo lineal:  1/2(1+1/(1-a)) y 1/2(1+1/(1-a)^2)\n";
    }

private:
    vector<string> claves;           // en orden de insercion
    vector<list<string>> cadenas;    // modo 0
    vector<string> casillas;         // modo 1
    vector<int> estado;              // modo 1: 0 vacia, 1 ocupada, 2 borrada
    int ultimaCasilla = -1;
    bool huboColision = false;

    void reservar() {
        n = 0;
        cadenas.assign(m, list<string>());
        casillas.assign(m, "");
        estado.assign(m, 0);
    }

    // Coloca la clave sin imprimir nada. false = tabla llena.
    bool agregar(const string& k) {
        int h = calcularHash(k, m, tipo);
        if (modo == 0) {
            huboColision = !cadenas[h].empty();
            cadenas[h].push_back(k);
            ultimaCasilla = h;
        } else {
            bool puesta = false;
            for (int i = 0; i < m && !puesta; i++) {
                int j = (h + i) % m;
                if (estado[j] != 1) {
                    estado[j] = 1;
                    casillas[j] = k;
                    ultimaCasilla = j;
                    huboColision = (i > 0);
                    puesta = true;
                }
            }
            if (!puesta) return false;
        }
        n++;
        claves.push_back(k);
        return true;
    }

    // Busca la clave. Devuelve las comparaciones; casilla = -1 si no esta.
    int buscarInterno(const string& k, int& casilla, bool mostrar) const {
        int h = calcularHash(k, m, tipo);
        casilla = -1;
        int comp = 0;

        if (modo == 0) {
            for (const string& s : cadenas[h]) {
                comp++;
                if (mostrar) cout << "  casilla " << h << ", posicion " << comp << ": " << s << "\n";
                if (s == k) {
                    casilla = h;
                    return comp;
                }
            }
            return comp;
        }

        for (int i = 0; i < m; i++) {
            int j = (h + i) % m;
            comp++;
            if (mostrar) {
                cout << "  revisa casilla " << j << ": ";
                if (estado[j] == 0) cout << "vacia\n";
                else if (estado[j] == 2) cout << "borrada\n";
                else cout << casillas[j] << "\n";
            }
            if (estado[j] == 0) return comp;
            if (estado[j] == 1 && casillas[j] == k) {
                casilla = j;
                return comp;
            }
        }
        return comp;
    }

    // Costo de una busqueda fallida que empieza en la casilla h
    // (cuenta accesos: encadenamiento = 1 + largo de la cadena)
    int costoFallo(int h) const {
        if (modo == 0) return (int)cadenas[h].size() + 1;
        for (int i = 0; i < m; i++)
            if (estado[(h + i) % m] == 0) return i + 1;
        return m;
    }
};

#endif
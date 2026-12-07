#ifndef HASH_H
#define HASH_H

#include <iostream>
#include <vector>
#include <list>
#include <string>
#include <iomanip>

using namespace std;

// quita la A y saca el modulo para tener la casilla base
int hashSimple(const string& mat, int m) {
    long long num = stoll(mat.substr(1));
    int idx = static_cast<int>(num % m);
    return (idx < 0) ? idx + m : idx;
}

int hashPolinomial31(const string& mat, int m) {
    unsigned long long h = 0;
    for (char c : mat) {
        h = (h * 31ULL + static_cast<unsigned char>(c)) % static_cast<unsigned long long>(m);
    }
    return static_cast<int>(h);
}

int hashPropia(const string& mat, int m) {
    unsigned long long h = 1469598103934665603ULL;
    for (size_t i = 0; i < mat.size(); i++) {
        h ^= (static_cast<unsigned char>(mat[i]) + static_cast<unsigned long long>(i) * 13ULL);
        h = (h * 131ULL) % 1000000007ULL;
    }
    long long num = stoll(mat.substr(1));
    h = (h + static_cast<unsigned long long>(num) * 37ULL) % static_cast<unsigned long long>(m);
    return static_cast<int>(h);
}

struct ResEnc {
    bool encontrada;
    int comparaciones;
    int casilla;
};

class TablaEncadenamiento {
private:
    int m;
    int n;
    int colisiones;
    int tipoHash;
    vector<list<string>> tabla;

    int getHash(const string& mat) const {
        if (tipoHash == 1) return hashPolinomial31(mat, m);
        if (tipoHash == 2) return hashPropia(mat, m);
        return hashSimple(mat, m);
    }

public:
    TablaEncadenamiento(int tam, int modo = 0)
        : m(tam), n(0), colisiones(0), tipoHash(modo), tabla(tam) {}

    bool insertar(const string& mat) {
        int idx = getHash(mat);
        for (const string& item : tabla[idx]) {
            if (item == mat) return false;
        }
        if (!tabla[idx].empty()) colisiones++;
        tabla[idx].push_back(mat);
        n++;
        return true;
    }

    ResEnc buscar(const string& mat) const {
        int idx = getHash(mat);
        int comps = 0;
        for (const string& item : tabla[idx]) {
            comps++;
            if (item == mat) return {true, comps, idx};
        }
        return {false, comps, idx};
    }

    bool eliminar(const string& mat) {
        int idx = getHash(mat);
        for (auto it = tabla[idx].begin(); it != tabla[idx].end(); ++it) {
            if (*it == mat) {
                tabla[idx].erase(it);
                n--;
                return true;
            }
        }
        return false;
    }

    int getN() const { return n; }
    int getM() const { return m; }
    double getFactorCarga() const { return (m > 0) ? static_cast<double>(n) / m : 0.0; }
    int getColisiones() const { return colisiones; }

    int getVacias() const {
        int c = 0;
        for (int i = 0; i < m; i++) {
            if (tabla[i].empty()) c++;
        }
        return c;
    }

    int getListaMasLarga() const {
        int maxL = 0;
        for (int i = 0; i < m; i++) {
            if (static_cast<int>(tabla[i].size()) > maxL) {
                maxL = static_cast<int>(tabla[i].size());
            }
        }
        return maxL;
    }

    double getPromedioExitoso() const {
        long long suma = 0;
        int total = 0;
        for (int i = 0; i < m; i++) {
            int pos = 1;
            for (size_t k = 0; k < tabla[i].size(); k++) {
                suma += pos;
                total++;
                pos++;
            }
        }
        return (total > 0) ? static_cast<double>(suma) / total : 0.0;
    }

    void imprimir() const {
        cout << "=== Encadenamiento (m=" << m << ", n=" << n << ") ===\n";
        for (int i = 0; i < m; i++) {
            cout << "[" << i << "] ";
            if (tabla[i].empty()) {
                cout << "-\n";
            } else {
                bool primero = true;
                for (const string& item : tabla[i]) {
                    if (!primero) cout << "-";
                    cout << item;
                    primero = false;
                }
                cout << "\n";
            }
        }
    }

    void imprimirEstadisticas() const {
        cout << fixed << setprecision(4);
        cout << "Stats Encadenamiento -> n=" << n << ", m=" << m
             << ", alfa=" << getFactorCarga()
             << ", vacias=" << getVacias()
             << ", colisiones=" << colisiones
             << ", lista mas larga=" << getListaMasLarga()
             << ", prom. exitosa=" << getPromedioExitoso() << "\n";
    }
};

enum EstadoCasilla {
    VACIA,
    OCUPADA,
    BORRADA
};

struct Casilla {
    string matricula;
    EstadoCasilla estado;
    Casilla() : matricula(""), estado(VACIA) {}
};

struct ResSondeo {
    bool encontrada;
    int sondeos;
    int casilla;
};

class TablaSondeoLineal {
private:
    int m;
    int n;
    int colisiones;
    int tipoHash;
    bool usarLapidas;
    vector<Casilla> tabla;

    int getHash(const string& mat) const {
        if (tipoHash == 1) return hashPolinomial31(mat, m);
        if (tipoHash == 2) return hashPropia(mat, m);
        return hashSimple(mat, m);
    }

public:
    TablaSondeoLineal(int tam, int modo = 0, bool conLapidas = true)
        : m(tam), n(0), colisiones(0), tipoHash(modo), usarLapidas(conLapidas), tabla(tam) {}

    void setUsarLapidas(bool val) { usarLapidas = val; }

    // revisa hasta VACIA para no meter repetidos y guarda la primera lapida
    bool insertar(const string& mat, int& casillaFinal, int& sondeos, string& estadoMsg) {
        int inicio = getHash(mat);
        int primeraLapida = -1;
        sondeos = 0;

        for (int i = 0; i < m; i++) {
            int idx = (inicio + i) % m;
            sondeos++;

            if (tabla[idx].estado == OCUPADA) {
                if (tabla[idx].matricula == mat) {
                    casillaFinal = idx;
                    estadoMsg = "RECHAZADA (duplicada)";
                    return false;
                }
                if (i == 0) colisiones++;
            } else if (tabla[idx].estado == BORRADA) {
                if (i == 0) colisiones++;
                if (usarLapidas && primeraLapida == -1) primeraLapida = idx;
            } else {
                int destino = (usarLapidas && primeraLapida != -1) ? primeraLapida : idx;
                tabla[destino].matricula = mat;
                tabla[destino].estado = OCUPADA;
                n++;
                casillaFinal = destino;
                estadoMsg = "INSERTADA";
                return true;
            }
        }

        if (usarLapidas && primeraLapida != -1) {
            tabla[primeraLapida].matricula = mat;
            tabla[primeraLapida].estado = OCUPADA;
            n++;
            casillaFinal = primeraLapida;
            estadoMsg = "INSERTADA (reuso lapida)";
            return true;
        }

        casillaFinal = -1;
        estadoMsg = "RECHAZADA (llena)";
        return false;
    }

    ResSondeo buscar(const string& mat) const {
        int inicio = getHash(mat);
        int sondeos = 0;

        for (int i = 0; i < m; i++) {
            int idx = (inicio + i) % m;
            sondeos++;

            if (tabla[idx].estado == OCUPADA && tabla[idx].matricula == mat) {
                return {true, sondeos, idx};
            }
            if (tabla[idx].estado == VACIA) {
                return {false, sondeos, -1};
            }
            if (tabla[idx].estado == BORRADA && !usarLapidas) {
                return {false, sondeos, -1};
            }
        }

        return {false, sondeos, -1};
    }

    // en modo sin lapidas deja VACIA para ver como se rompe la cadena
    bool eliminar(const string& mat) {
        int inicio = getHash(mat);
        for (int i = 0; i < m; i++) {
            int idx = (inicio + i) % m;
            if (tabla[idx].estado == OCUPADA && tabla[idx].matricula == mat) {
                tabla[idx].estado = usarLapidas ? BORRADA : VACIA;
                tabla[idx].matricula = "";
                n--;
                return true;
            }
            if (tabla[idx].estado == VACIA) {
                return false;
            }
        }
        return false;
    }

    int getN() const { return n; }
    int getM() const { return m; }
    double getFactorCarga() const { return (m > 0) ? static_cast<double>(n) / m : 0.0; }
    int getColisiones() const { return colisiones; }

    int getVacias() const {
        int c = 0;
        for (int i = 0; i < m; i++) {
            if (tabla[i].estado == VACIA) c++;
        }
        return c;
    }

    int getBorradas() const {
        int c = 0;
        for (int i = 0; i < m; i++) {
            if (tabla[i].estado == BORRADA) c++;
        }
        return c;
    }

    int getBloqueMasLargo() const {
        int act = 0, maxB = 0;
        for (int i = 0; i < m; i++) {
            if (tabla[i].estado == VACIA) {
                act = 0;
            } else {
                act++;
                if (act > maxB) maxB = act;
            }
        }
        return maxB;
    }

    double getPromedioExitoso() const {
        long long suma = 0;
        for (int i = 0; i < m; i++) {
            if (tabla[i].estado == OCUPADA) {
                suma += buscar(tabla[i].matricula).sondeos;
            }
        }
        return (n > 0) ? static_cast<double>(suma) / n : 0.0;
    }

    void imprimir() const {
        cout << "=== Sondeo Lineal (m=" << m << ", n=" << n
             << ", lapidas=" << (usarLapidas ? "SI" : "NO") << ") ===\n";
        for (int i = 0; i < m; i++) {
            cout << "[" << i << "] ";
            if (tabla[i].estado == OCUPADA) {
                int hOrig = getHash(tabla[i].matricula);
                cout << tabla[i].matricula << " (" << hOrig << "-" << i << ")\n";
            } else if (tabla[i].estado == BORRADA) {
                cout << "BORRADA\n";
            } else {
                cout << "VACIA\n";
            }
        }
    }

    void imprimirEstadisticas() const {
        cout << fixed << setprecision(4);
        cout << "Stats Sondeo Lineal -> n=" << n << ", m=" << m
             << ", alfa=" << getFactorCarga()
             << ", vacias=" << getVacias()
             << ", borradas=" << getBorradas()
             << ", colisiones=" << colisiones
             << ", bloque mas largo=" << getBloqueMasLargo()
             << ", prom. exitosa=" << getPromedioExitoso() << "\n";
    }
};

#endif
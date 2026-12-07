#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include "Hash.h"

using namespace std;

// lee las matriculas limpiando saltos de linea o encabezado si existe
vector<string> cargarCSV(const string& archivo) {
    vector<string> mats;
    ifstream in(archivo);
    string linea;
    while (getline(in, linea)) {
        while (!linea.empty() && (linea.back() == '\r' || linea.back() == ' ' || linea.back() == '\t')) {
            linea.pop_back();
        }
        if (linea.empty() || linea == "matricula" || linea == "Matricula") continue;
        mats.push_back(linea);
    }
    return mats;
}

void mostrarFilaHash(const string& nombre, int m, int modo, const vector<string>& mats) {
    TablaEncadenamiento enc(m, modo);
    TablaSondeoLineal son(m, modo, true);
    for (const string& mat : mats) {
        enc.insertar(mat);
        int c = 0, s = 0;
        string msg;
        son.insertar(mat, c, s, msg);
    }
    cout << nombre << " | m=" << m
         << " | Enc vacias=" << enc.getVacias() << ", lista max=" << enc.getListaMasLarga()
         << " | Son vacias=" << son.getVacias() << ", bloque max=" << son.getBloqueMasLargo() << "\n";
}

int main() {
    vector<string> mats = cargarCSV("Students.csv");

    // paso 1: cargar con m=31 y mostrar tablas y estadisticas
    cout << "================ PASO 1 (m = 31) ================\n";
    TablaEncadenamiento enc(31, 0);
    TablaSondeoLineal son(31, 0, true);

    for (const string& mat : mats) {
        enc.insertar(mat);
        int c = 0, s = 0;
        string msg;
        son.insertar(mat, c, s, msg);
    }

    enc.imprimir();
    enc.imprimirEstadisticas();
    cout << "\n";
    son.imprimir();
    son.imprimirEstadisticas();

    // paso 2: bajas y busquedas con y sin lapidas
    cout << "\n================ PASO 2: BAJAS Y BUSQUEDAS ================\n";
    vector<string> bajas = {"A01287161", "A01287044", "A00844802"};
    for (const string& b : bajas) {
        enc.eliminar(b);
        son.eliminar(b);
    }

    enc.imprimir();
    cout << "\n";
    son.imprimir();

    vector<string> busquedas = {"A01724225", "A00846007", "A00844457", "A00845422", "A00843645", "A01287161"};
    cout << "\n-- Busquedas (Encadenamiento vs Sondeo con lapidas) --\n";
    for (const string& q : busquedas) {
        ResEnc re = enc.buscar(q);
        ResSondeo rs = son.buscar(q);
        cout << q << " | Enc: " << (re.encontrada ? "SI" : "NO")
             << " (" << re.comparaciones << " comps, casilla " << re.casilla << ")"
             << " | Son(lap): " << (rs.encontrada ? "SI" : "NO")
             << " (" << rs.sondeos << " sondeos, casilla " << rs.casilla << ")\n";
    }

    TablaSondeoLineal sonSinLap(31, 0, false);
    for (const string& mat : mats) {
        int c = 0, s = 0;
        string msg;
        sonSinLap.insertar(mat, c, s, msg);
    }
    for (const string& b : bajas) {
        sonSinLap.eliminar(b);
    }

    cout << "\n-- Busquedas en Sondeo SIN lapidas --\n";
    for (const string& q : busquedas) {
        ResSondeo rsn = sonSinLap.buscar(q);
        cout << q << " | Son(sin lap): " << (rsn.encontrada ? "SI" : "NO")
             << " (" << rsn.sondeos << " sondeos, casilla " << rsn.casilla << ")\n";
    }

    // paso 3 y 4: altas y rehash a m=67
    cout << "\n================ PASO 3: ALTAS ================\n";
    vector<string> altas = {"A00846007", "A01700026", "A01287161", "A01700009"};
    for (const string& a : altas) {
        bool insE = enc.insertar(a);
        ResEnc re = enc.buscar(a);

        int cas = -1, sond = 0;
        string msg;
        bool insS = son.insertar(a, cas, sond, msg);

        cout << a << " | Enc: " << (insE ? "INSERTADA" : "RECHAZADA") << " (comps: " << re.comparaciones << ")"
             << " | Son: " << msg << " (casilla " << cas << ", sondeos: " << sond << ")\n";
    }

    cout << "\n================ PASO 4: REHASH A m = 67 ================\n";
    TablaEncadenamiento enc67(67, 0);
    TablaSondeoLineal son67(67, 0, true);

    for (const string& mat : mats) {
        bool fueBaja = false;
        for (const string& b : bajas) {
            if (mat == b) fueBaja = true;
        }
        if (!fueBaja) {
            enc67.insertar(mat);
            int c = 0, s = 0;
            string msg;
            son67.insertar(mat, c, s, msg);
        }
    }
    for (const string& a : altas) {
        enc67.insertar(a);
        int c = 0, s = 0;
        string msg;
        son67.insertar(a, c, s, msg);
    }

    enc67.imprimir();
    enc67.imprimirEstadisticas();
    cout << "\n";
    son67.imprimir();
    son67.imprimirEstadisticas();

    cout << "\n================ COMPARATIVA FUNCIONES HASH ================\n";
    mostrarFilaHash("h(k)=num mod m", 31, 0, mats);
    mostrarFilaHash("h(k)=num mod m", 67, 0, mats);
    mostrarFilaHash("Polinomial base 31", 31, 1, mats);
    mostrarFilaHash("Polinomial base 31", 67, 1, mats);
    mostrarFilaHash("Funcion propia", 31, 2, mats);
    mostrarFilaHash("Funcion propia", 67, 2, mats);

    return 0;
}
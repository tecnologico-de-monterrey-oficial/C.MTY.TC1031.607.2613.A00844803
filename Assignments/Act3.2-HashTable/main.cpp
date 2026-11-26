//Cesar Cardenas - A00844803

#include "Hash.h"

string leerLinea(const string& mensaje) {
    cout << mensaje;
    string s;
    if (!getline(cin, s)) {
        cout << "\n";
        exit(0);
    }
    return s;
}

int leerEntero(const string& mensaje, int minimo, int maximo) {
    while (true) {
        string s = leerLinea(mensaje);
        int v = atoi(s.c_str());
        if (v >= minimo && v <= maximo) return v;
        cout << "  Escribe un numero entre " << minimo << " y " << maximo << ".\n";
    }
}

// Pide una matricula; devuelve "" si el formato es invalido
string pedirMatricula() {
    string k = limpiar(leerLinea("Matricula: "));
    if (!matriculaValida(k)) {
        cout << "  Formato invalido. Usa A y 8 digitos, por ejemplo A01722519.\n";
        return "";
    }
    return k;
}

// Vacia la tabla e inserta todas las matriculas de la lista
void cargarLista(TablaHash& tabla, const vector<string>& lista) {
    tabla.vaciar();
    int rechazadas = 0;
    for (const string& k : lista)
        if (!tabla.insertar(k, false)) rechazadas++;

    cout << (lista.size() - rechazadas) << " matricula(s) insertada(s)";
    if (rechazadas) cout << ", " << rechazadas << " rechazada(s) (tabla llena)";
    cout << ".\n";

    if (rechazadas || (!tabla.autoRehash && lista.size() > 0.75 * tabla.m))
        cout << "Sugerencia: usa m = " << siguientePrimo((int)(lista.size() * 4 / 3) + 1)
             << " o activa el rehash automatico en Configuracion.\n";
}

void configuracion(TablaHash& t) {
    while (true) {
        cout << "\n--- Configuracion ---\n"
             << " 1) Colisiones:       " << (t.modo == 0 ? "Encadenamiento" : "Sondeo lineal") << "\n"
             << " 2) Funcion hash:     " << nombreHash(t.tipo, t.m) << "\n"
             << " 3) Tamano m:         " << t.m << "\n"
             << " 4) Rehash automatico (alfa > 0.75): " << (t.autoRehash ? "si" : "no") << "\n"
             << " 5) Borrar con lapida (sondeo):      " << (t.lapida ? "si" : "no") << "\n"
             << " 0) Volver\n";
        string op = leerLinea("Opcion: ");

        int nuevoM = t.m, nuevoModo = t.modo, nuevoTipo = t.tipo;
        if (op == "0") {
            return;
        } else if (op == "1") {
            nuevoModo = 1 - t.modo;
        } else if (op == "2") {
            cout << " 1) k mod m\n 2) Polinomial base 31\n 3) Digitos 1-2 (mala)\n 4) Ultimos 2 digitos\n";
            nuevoTipo = leerEntero("Funcion: ", 1, 4) - 1;
        } else if (op == "3") {
            nuevoM = leerEntero("Nuevo m (2-997): ", 2, 997);
        } else if (op == "4") {
            t.autoRehash = !t.autoRehash;
            continue;
        } else if (op == "5") {
            t.lapida = !t.lapida;
            continue;
        } else {
            cout << "  Opcion no valida.\n";
            continue;
        }
        t.reconstruir(nuevoM, nuevoModo, nuevoTipo);
    }
}

int main() {
    TablaHash tabla;

    while (true) {
        tabla.imprimir();
        cout << "-----------------------------------------------------\n"
                " 1) Insertar   2) Buscar   3) Borrar\n"
                " 4) Cargar Students.csv    5) Ejemplo de clase (8)   6) Vaciar\n"
                " 7) Configuracion   8) Costo teorico vs real   9) Ver tabla completa   0) Salir\n";
        string op = leerLinea("Opcion: ");

        if (op == "1") {
            string k = limpiar(leerLinea("Matricula (Enter = al azar): "));
            if (k.empty()) {
                k = "A0" + to_string(1000000 + rand() % 1000000);  // A01000000 .. A01999999
                cout << "  Matricula al azar: " << k << "\n";
            }
            if (matriculaValida(k)) tabla.insertar(k);
            else cout << "  Formato invalido. Usa A y 8 digitos.\n";
        } else if (op == "2") {
            string k = pedirMatricula();
            if (k != "") tabla.buscar(k);
        } else if (op == "3") {
            string k = pedirMatricula();
            if (k != "") tabla.borrar(k);
        } else if (op == "4") {
            string archivo = leerLinea("Archivo (Enter = Students.csv): ");
            if (archivo.empty()) archivo = "Students.csv";

            vector<string> lista;
            int repetidas, sinMatricula;
            if (!cargarCSV(archivo, lista, repetidas, sinMatricula)) {
                cout << "  No se pudo abrir \"" << archivo << "\". Debe estar en la carpeta actual.\n";
            } else {
                cout << "\nLeidas " << lista.size() << " matriculas unicas de " << archivo << " ("
                     << repetidas << " repetidas, " << sinMatricula
                     << " linea(s) sin matricula, como el encabezado).\n";
                cargarLista(tabla, lista);
            }
        } else if (op == "5") {
            vector<string> ejemplo = {"A01198234", "A01722519", "A00833107", "A01284466",
                                      "A01541290", "A00829871", "A01177305", "A01625548"};
            cargarLista(tabla, ejemplo);
        } else if (op == "6") {
            tabla.vaciar();
            cout << "\nTabla vaciada.\n";
        } else if (op == "7") {
            configuracion(tabla);
        } else if (op == "8") {
            tabla.costos();
        } else if (op == "9") {
            tabla.imprimir(true);
        } else if (op == "0") {
            cout << "bai.\n";
            return 0;
        } else {
            cout << "  Opcion no valida.\n";
        }
    }
}
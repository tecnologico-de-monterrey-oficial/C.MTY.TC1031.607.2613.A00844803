// Cesar Cardenas - A00844803
#include <iostream>
#include <string>
#include <vector>

#include "DataLoader.h"
#include "Input.h"
#include "Reports.h"

using namespace std;

// nombres de los archivos de salida que pide la evidencia
const string OUTPUT_ALPHABETICAL = "output602-1.out";
const string OUTPUT_ADJACENCY = "output602-2.out";
const string OUTPUT_BFS = "output602-3.out";
const string OUTPUT_DFS = "output602-4.out";

void showMenu() {
    cout << "\n===== MENU =====\n"
         << "1. Ciudades en orden alfabetico\n"
         << "2. Lista de adyacencias\n"
         << "3. Recorridos del grafo (BFS y DFS)\n"
         << "4. Rutas entre dos ciudades\n"
         << "5. Salir\n";
}

int main() {
    Graph graph;
    vector<Ruta> routes;
    vector<InvalidLine> invalid;
    int total = 0;

    if (!loadData("EuropeCities2026.csv", routes, invalid, total, graph)) {
        cout << "No se pudo abrir EuropeCities2026.csv.\n";
        return 1;
    }

    showLoadReport(total, routes, invalid, graph);

    int option = 0;

    while (option != 5) {
        showMenu();

        string line;

        // si se acaba la entrada salimos tranquilos en lugar de ciclarnos
        if (!readLine("Opcion: ", line)) break;

        option = parseNumber(line);

        if (option == 1) {
            showAlphabeticalCities(graph, OUTPUT_ALPHABETICAL);
        } else if (option == 2) {
            showAdjacencyList(graph, OUTPUT_ADJACENCY);
        } else if (option == 3) {
            showTraversals(graph, OUTPUT_BFS, OUTPUT_DFS);
        } else if (option == 4) {
            showRoutes(graph);
        } else if (option != 5) {
            cout << "Opcion invalida. Escribe un numero del 1 al 5.\n";
        }
    }

    cout << "Hasta luego.\n";
    return 0;
}
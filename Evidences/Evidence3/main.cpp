// Cesar Cardenas - A00844803
#include <iostream>
#include <string>
#include <vector>

#include "DataLoader.h"
#include "SortRunner.h"

using namespace std;

void showTop10(BST& ipTree);
void searchIP(BST& ipTree);

int readPrediction() {
    int prediction;

    cout << "Predice el crecimiento de comparaciones al duplicar N:\n"
         << "1) Aproximadamente igual\n"
         << "2) Aproximadamente el doble\n"
         << "3) Un poco mas del doble\n"
         << "4) Aproximadamente cuatro veces\n"
         << "Opcion: ";

    cin >> prediction;

    if (prediction < 1 || prediction > 4) {
        cout << "Prediccion invalida.\n";
        return 0;
    }

    return prediction;
}

int main() {
    vector<Registro> records;
    vector<InvalidRecord> invalid;
    BST ipTree;
    int total = 0;

    if (!loadData("log607-3.json", records, invalid, total, ipTree)) {
        cout << "No se pudo abrir log607-3.json.\n";
        return 1;
    }

    showLoadReport(total, records, invalid);

    int option = 0;

    while (option != 5) {
        cout << "\n1. Ordenar de mayor a menor (MaxHeap)"
             << "\n2. Ordenar de menor a mayor (MinHeap)"
             << "\n3. Top 10 IPs con mas incidentes"
             << "\n4. Buscar una IP"
             << "\n5. Salir"
             << "\nOpcion: ";

        cin >> option;

        if (option == 1) {
            int prediction = readPrediction();

            if (prediction != 0) {
                runSortOption(
                    records,
                    "output607-1.out",
                    MaxRegistroPriority(),
                    prediction
                );
            }
        } else if (option == 2) {
            int prediction = readPrediction();

            if (prediction != 0) {
                runSortOption(
                    records,
                    "output607-2.out",
                    MinRegistroPriority(),
                    prediction
                );
            }
        } else if (option == 3) {
            showTop10(ipTree);
        } else if (option == 4) {
            searchIP(ipTree);
        } else if (option != 5) {
            cout << "Opcion invalida.\n";
        }
    }

    return 0;
}
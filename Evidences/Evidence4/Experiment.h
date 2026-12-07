// Cesar Cardenas - A00844803
#ifndef EXPERIMENT_H
#define EXPERIMENT_H

#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

#include "HashTable.h"
#include "Input.h"
#include "Text.h"

using namespace std;

struct ExperimentRow {
    HashStats stats;
    double averageComparisons;
};

// arma la tabla con una funcion y busca todas las ciudades para sacar el promedio
inline ExperimentRow measureHash(const vector<string>& cityNames,
                                 HashFunction function) {
    HashTable table(function);

    for (size_t i = 0; i < cityNames.size(); i++) {
        table.insert(normalizeName(cityNames[i]), static_cast<int>(i));
    }

    long long total = 0;
    int comparisons = 0;

    for (size_t i = 0; i < cityNames.size(); i++) {
        table.search(normalizeName(cityNames[i]), comparisons);
        total += comparisons;
    }

    ExperimentRow row;
    row.stats = table.stats();
    row.averageComparisons = cityNames.empty()
        ? 0 : static_cast<double>(total) / cityNames.size();
    return row;
}

inline void showExperimentRow(const string& label, const ExperimentRow& row) {
    cout << left << setw(26) << label << right
         << setw(8) << row.stats.m
         << setw(8) << fixed << setprecision(3) << row.stats.alpha
         << setw(10) << row.stats.emptySlots
         << setw(14) << row.stats.longestList
         << setw(14) << setprecision(2) << row.averageComparisons << "\n";
}

inline string comparePrediction(int predicted, int real) {
    if (predicted <= 0) return "sin prediccion valida";

    return predicted == real ? "coincidio" : "no coincidio";
}

// B.3: la misma tabla y el mismo rehash, pero con dos funciones hash distintas
inline void runHashExperiment(const vector<string>& cityNames) {
    int predictedPolynomial = 0;
    int predictedFirstChar = 0;

    cout << "\n===== EXPERIMENTO B.3: FUNCION HASH =====\n";

    readNumber("Prediccion de la lista mas larga con la funcion polinomial: ",
               predictedPolynomial);
    readNumber("Prediccion de la lista mas larga con el primer caracter: ",
               predictedFirstChar);

    ExperimentRow polynomial = measureHash(cityNames, POLYNOMIAL_HASH);
    ExperimentRow firstChar = measureHash(cityNames, FIRST_CHAR_HASH);

    cout << "\n" << left << setw(26) << "Funcion" << right
         << setw(8) << "m" << setw(8) << "alfa" << setw(10) << "vacias"
         << setw(14) << "lista larga" << setw(14) << "comp. prom." << "\n";

    showExperimentRow("Polinomial base 31", polynomial);
    showExperimentRow("Primer caracter mod m", firstChar);

    cout << "\nLista mas larga polinomial: prediccion " << predictedPolynomial
         << ", real " << polynomial.stats.longestList << " ("
         << comparePrediction(predictedPolynomial,
                              polynomial.stats.longestList) << ")\n"
         << "Lista mas larga primer caracter: prediccion "
         << predictedFirstChar << ", real " << firstChar.stats.longestList
         << " (" << comparePrediction(predictedFirstChar,
                                      firstChar.stats.longestList) << ")\n";
}

#endif
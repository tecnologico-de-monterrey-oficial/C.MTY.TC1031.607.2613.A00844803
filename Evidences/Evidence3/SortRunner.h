// Cesar Cardenas - A00844803
#ifndef SORT_RUNNER_H
#define SORT_RUNNER_H

#include <fstream>
#include <iostream>
#include <string>
#include <vector>

#include "HeapSort.h"
#include "Registro.h"

using namespace std;

inline int growthCategory(double ratio) {
    if (ratio < 1.4) return 1;
    if (ratio < 2.4) return 2;
    if (ratio < 3.6) return 3;
    return 4;
}

inline string growthText(int category) {
    if (category == 1) return "aproximadamente igual";
    if (category == 2) return "aproximadamente el doble";
    if (category == 3) return "un poco mas del doble";
    return "aproximadamente cuatro veces";
}

inline void writeRecord(ostream& output, const Registro& record) {
    output << record.month << " "
           << record.day << " "
           << record.year << " "
           << record.time << " "
           << record.ip << " "
           << record.message << "\n";
}

template <typename Compare>
bool runSortOption(const vector<Registro>& records,
                   const string& outputName,
                   Compare compare,
                   int prediction) {
    if (records.empty()) {
        cout << "No hay registros validos para ordenar.\n";
        return false;
    }

    HeapSortResult<Registro> result = heapSort(records, compare);

    vector<Registro> doubleRecords = records;
    doubleRecords.insert(
        doubleRecords.end(), records.begin(), records.end()
    );

    HeapSortResult<Registro> doubleResult =
        heapSort(doubleRecords, compare);

    ofstream output(outputName.c_str());

    if (!output) {
        cout << "No se pudo crear " << outputName << ".\n";
        return false;
    }

    for (size_t i = 0; i < result.sorted.size(); i++) {
        writeRecord(output, result.sorted[i]);
    }

    output.close();

    double ratio = 0;

    if (result.comparisons > 0) {
        ratio = static_cast<double>(doubleResult.comparisons) /
                result.comparisons;
    }

    int observed = growthCategory(ratio);

    cout << "N: " << records.size()
         << " | Tiempo (ms): " << result.milliseconds
         << " | Comparaciones: " << result.comparisons
         << " | Altura del Heap: " << result.heapHeight << "\n";

    cout << "Comparaciones al duplicar los datos: "
         << ratio << " veces.\n";

    cout << "Prediccion: " << growthText(prediction) << ".\n";
    cout << "Crecimiento observado: " << growthText(observed) << ".\n";
    cout << "La prediccion "
         << (prediction == observed ? "coincidio." : "no coincidio.")
         << "\n";

    cout << "Archivo generado: " << outputName << "\n";
    return true;
}

#endif
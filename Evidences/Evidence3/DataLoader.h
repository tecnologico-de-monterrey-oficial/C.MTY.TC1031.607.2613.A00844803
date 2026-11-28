// Cesar Cardenas - A00844803
#ifndef DATA_LOADER_H
#define DATA_LOADER_H

#include <iostream>
#include <string>
#include <vector>

#include "BST.h"
#include "JsonReader.h"

using namespace std;

inline bool loadData(const string& fileName,
                     vector<Registro>& records,
                     vector<InvalidRecord>& invalid,
                     int& total,
                     BST& ipTree) {
    if (!loadJson(fileName, records, invalid, total)) {
        return false;
    }

    for (size_t i = 0; i < records.size(); i++) {
        ipTree.insert(records[i].ipNumber, records[i].ip);
    }

    return true;
}

inline void showLoadReport(int total,
                           const vector<Registro>& records,
                           const vector<InvalidRecord>& invalid) {
    cout << "Objetos leidos: " << total << "\n";
    cout << "Registros validos: " << records.size() << "\n";
    cout << "Registros invalidos: " << invalid.size() << "\n";

    for (size_t i = 0; i < invalid.size(); i++) {
        cout << "Posicion " << invalid[i].position
             << ": " << invalid[i].reason << "\n";
    }
}

#endif
// Cesar Cardenas - A00844803
#ifndef REPORTS_H
#define REPORTS_H

#include <cmath>
#include <iostream>
#include <string>
#include <vector>

#include "BST.h"
#include "Heap.h"
#include "Registro.h"

using namespace std;

inline void showTop10(const BST& ipTree) {
    vector<IPCount> allIps;
    ipTree.getAll(allIps);

    Heap<IPCount, IPCountPriority> heap;

    for (size_t i = 0; i < allIps.size(); i++) {
        heap.push(allIps[i]);
    }

    vector<IPCount> top;

    while (!heap.empty() && top.size() < 10) {
        top.push_back(heap.pop());
    }

    cout << "Lugar | IP | Incidentes\n";

    for (size_t i = 0; i < top.size(); i++) {
        cout << i + 1 << " | " << top[i].ip
             << " | " << top[i].count << "\n";
    }

    if (top.size() == 10 && !heap.empty() &&
        heap.top().count == top[9].count) {
        int tiedOutside = 0;
        int tiedCount = top[9].count;

        while (!heap.empty() && heap.top().count == tiedCount) {
            heap.pop();
            tiedOutside++;
        }

        cout << "Hay " << tiedOutside
             << " IPs empatadas con el lugar 10 fuera del top 10.\n";
    }
}

inline void searchIP(const BST& ipTree) {
    string ip;
    uint32_t number;

    cout << "IP a buscar: ";
    cin >> ip;

    if (!parseIPv4(ip, number)) {
        cout << "Formato de IP invalido.\n";
        return;
    }

    long long comparisons = 0;
    int count = ipTree.search(number, comparisons);

    if (count == 0) {
        cout << "No hay registros para esa IP.\n";
    } else {
        cout << "La IP aparece " << count << " veces.\n";
    }

    int distinctIps = ipTree.size();
    int expectedHeight = 0;

    if (distinctIps > 1) {
        expectedHeight = static_cast<int>(
            ceil(log(static_cast<double>(distinctIps)) / log(2.0))
        );
    }

    cout << "Comparaciones de busqueda: " << comparisons << "\n";
    cout << "Altura actual del BST: " << ipTree.height() << "\n";
    cout << "Altura de referencia ceil(log2(n)): "
         << expectedHeight << " (n = " << distinctIps
         << " IPs distintas).\n";
}

#endif
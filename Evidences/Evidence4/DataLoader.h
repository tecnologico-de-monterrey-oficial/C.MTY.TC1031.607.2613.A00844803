// Cesar Cardenas - A00844803
#ifndef DATA_LOADER_H
#define DATA_LOADER_H

#include <fstream>
#include <iostream>
#include <string>
#include <vector>

#include "Graph.h"
#include "Ruta.h"

using namespace std;

struct InvalidLine {
    int lineNumber;
    string reason;
};

// lee el CSV renglon por renglon, solo los validos entran al vector y al grafo
inline bool loadData(const string& fileName, vector<Ruta>& routes,
                     vector<InvalidLine>& invalid, int& total, Graph& graph) {
    ifstream file(fileName.c_str());

    if (!file) return false;

    string line;
    int lineNumber = 0;
    total = 0;

    while (getline(file, line)) {
        lineNumber++;

        if (!line.empty() && line[line.length() - 1] == '\r') {
            line.erase(line.length() - 1);
        }

        if (lineNumber == 1) continue;

        total++;

        Ruta route;
        string reason;

        if (!parseRouteLine(line, route, reason)) {
            InvalidLine bad;
            bad.lineNumber = lineNumber;
            bad.reason = reason;
            invalid.push_back(bad);
            continue;
        }

        int from = graph.findCity(route.origin);
        int to = graph.findCity(route.destination);

        if (from != -1 && to != -1 && graph.hasEdge(from, to)) {
            InvalidLine bad;
            bad.lineNumber = lineNumber;
            bad.reason = "la conexion ya se habia leido (se conserva la primera)";
            invalid.push_back(bad);
            continue;
        }

        routes.push_back(route);
        graph.addRoute(route);
    }

    // los vecinos se ordenan al final para que BFS y DFS salgan siempre igual
    graph.sortNeighbors();
    return true;
}

inline void showLoadReport(int total, const vector<Ruta>& routes,
                           const vector<InvalidLine>& invalid,
                           const Graph& graph) {
    cout << "Renglones leidos: " << total << "\n"
         << "Renglones validos: " << routes.size() << "\n"
         << "Renglones descartados: " << invalid.size() << "\n";

    for (size_t i = 0; i < invalid.size(); i++) {
        cout << "  Renglon " << invalid[i].lineNumber
             << ": " << invalid[i].reason << "\n";
    }

    cout << "Ciudades en el grafo: " << graph.cityCount() << "\n";
    showHashStats(graph.hashStats());
}

#endif
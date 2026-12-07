// Cesar Cardenas - A00844803
#ifndef REPORTS_H
#define REPORTS_H

#include <fstream>
#include <iostream>
#include <string>
#include <vector>

#include "Dijkstra.h"
#include "Graph.h"
#include "Input.h"
#include "Traversals.h"

using namespace std;

// compara los nombres tal cual, byte por byte, como lo haria un string normal
inline int rawPosition(const Graph& graph, int city) {
    int position = 1;

    for (int i = 0; i < graph.cityCount(); i++) {
        if (graph.cityName(i) < graph.cityName(city)) position++;
    }

    return position;
}

inline void showPosition(const Graph& graph, const vector<int>& order,
                         const string& name) {
    int city = graph.findCity(name);

    if (city == -1) return;

    int predicted = 0;
    int real = 0;

    readNumber("En que posicion crees que quedara " + name + "? ", predicted);

    for (size_t i = 0; i < order.size(); i++) {
        if (order[i] == city) real = static_cast<int>(i) + 1;
    }

    cout << "  " << name << ": tu prediccion "
         << (predicted > 0 ? to_string(predicted) : string("(no valida)"))
         << " | posicion real " << real
         << (predicted == real ? " (coincidio)" : " (no coincidio)")
         << " | comparando los string tal cual quedaria en la "
         << rawPosition(graph, city) << "\n";
}

inline void showAlphabeticalCities(const Graph& graph,
                                   const string& outputName) {
    long long comparisons = 0;
    vector<int> order = graph.alphabeticalOrder(comparisons);

    ofstream output(outputName.c_str());

    if (!output) {
        cout << "No se pudo crear " << outputName << ".\n";
        return;
    }

    for (size_t i = 0; i < order.size(); i++) {
        output << graph.cityName(order[i]) << "\n";
    }

    output.close();

    cout << "\nAlgoritmo usado: Merge Sort\n"
         << "Ciudades ordenadas: " << order.size() << "\n"
         << "Comparaciones: " << comparisons << "\n";

    showPosition(graph, order, "Málaga");
    showPosition(graph, order, "Östersund");

    cout << "Archivo generado: " << outputName << "\n";
}

inline string mediumText(bool exists, int minutes, int km) {
    if (!exists) return "-";

    return formatDuration(minutes) + " " + to_string(km) + " km";
}

inline void showAdjacencyList(const Graph& graph, const string& outputName) {
    long long comparisons = 0;
    vector<int> order = graph.alphabeticalOrder(comparisons);

    ofstream output(outputName.c_str());

    if (!output) {
        cout << "No se pudo crear " << outputName << ".\n";
        return;
    }

    for (size_t i = 0; i < order.size(); i++) {
        string line = graph.cityName(order[i]) + " ->";
        const vector<Edge>& edges = graph.neighbors(order[i]);

        if (edges.empty()) line += " (sin conexiones de salida)";

        for (size_t j = 0; j < edges.size(); j++) {
            line += (j == 0 ? " " : ", ");
            line += graph.cityName(edges[j].to) + " (tren " +
                    mediumText(edges[j].hasTrain(), edges[j].trainMinutes,
                               edges[j].trainKm) +
                    " | carro " +
                    mediumText(edges[j].hasCar(), edges[j].carMinutes,
                               edges[j].carKm) + ")";
        }

        cout << line << "\n";
        output << line << "\n";
    }

    output.close();

    cout << "\nArchivo generado: " << outputName << "\n";
    showHashStats(graph.hashStats());
}

inline string unreachableText(const Graph& graph,
                              const vector<int>& unreachable) {
    if (unreachable.empty()) return "-";

    string text;

    for (size_t i = 0; i < unreachable.size(); i++) {
        if (i > 0) text += ", ";
        text += graph.cityName(unreachable[i]);
    }

    return text;
}

inline void writeTraversal(const Graph& graph, const vector<int>& order,
                           const vector<int>& unreachable,
                           const string& outputName) {
    ofstream output(outputName.c_str());

    if (!output) {
        cout << "No se pudo crear " << outputName << ".\n";
        return;
    }

    for (size_t i = 0; i < order.size(); i++) {
        output << graph.cityName(order[i]) << "\n";
    }

    output << "No alcanzables: " << unreachableText(graph, unreachable) << "\n";
    output.close();
}

inline void showTraversals(const Graph& graph, const string& bfsName,
                           const string& dfsName) {
    int start = 0;

    if (!readCity(graph, "Ciudad de inicio: ", start)) return;

    vector<Visit> visits = bfs(graph, start);
    vector<int> bfsOrder;

    // el BFS se agrupa por nivel para que se lea mejor en pantalla
    cout << "\nBFS desde " << graph.cityName(start) << ":\n";

    for (size_t i = 0; i < visits.size(); i++) {
        bfsOrder.push_back(visits[i].city);

        if (i == 0 || visits[i].level != visits[i - 1].level) {
            if (i > 0) cout << "\n";
            cout << "  Nivel " << visits[i].level << ": ";
        } else {
            cout << ", ";
        }

        cout << graph.cityName(visits[i].city);
    }

    cout << "\n";

    vector<int> dfsOrder = dfs(graph, start);

    cout << "\nDFS desde " << graph.cityName(start) << ":\n";

    for (size_t i = 0; i < dfsOrder.size(); i++) {
        cout << "  " << i + 1 << ". " << graph.cityName(dfsOrder[i]) << "\n";
    }

    vector<int> unreachable = unreachableCities(graph, bfsOrder);

    cout << "\nNo alcanzables: " << unreachableText(graph, unreachable) << "\n";

    writeTraversal(graph, bfsOrder, unreachable, bfsName);
    writeTraversal(graph, dfsOrder, unreachable, dfsName);

    cout << "Archivos generados: " << bfsName << " y " << dfsName << "\n";
}

inline string pathText(const Graph& graph, const vector<int>& path) {
    string text;

    for (size_t i = 0; i < path.size(); i++) {
        if (i > 0) text += " -> ";
        text += graph.cityName(path[i]);
    }

    return text;
}

inline void showResult(const Graph& graph, const string& title,
                       const string& mediumName, int source, int target,
                       const PathResult& result) {
    cout << "\n--- " << title << " ---\n";

    if (!result.found) {
        cout << "No hay ruta en " << mediumName << " de "
             << graph.cityName(source) << " a "
             << graph.cityName(target) << ".\n";
        return;
    }

    cout << "Ruta: " << pathText(graph, result.path) << "\n"
         << "Distancia: " << result.km << " km | Tiempo: "
         << formatDuration(result.minutes) << " | Tramos: "
         << result.segments << "\n"
         << "Dijkstra: push " << result.pushes << " | pop " << result.pops
         << " | pop descartados " << result.discardedPops
         << " | relajaciones " << result.relaxations << "\n";
}

inline void showRoutes(const Graph& graph) {
    int source = 0;
    int target = 0;

    if (!readCity(graph, "Ciudad de origen: ", source)) return;

    while (true) {
        if (!readCity(graph, "Ciudad de destino: ", target)) return;

        if (target != source) break;

        cout << "El origen y el destino son la misma ciudad. "
             << "Elige otro destino.\n";
    }

    char sameRoute = 's';
    char fasterMedium = 't';

    if (!readChoice("Prediccion: la ruta mas corta y la mas rapida seran "
                    "la misma? (s/n): ", 's', 'n', sameRoute)) return;

    if (!readChoice("Prediccion: sera mas rapido el tren o el carro? "
                    "(t/c): ", 't', 'c', fasterMedium)) return;

    // cuatro corridas: tren y carro, cada uno por km y por minutos
    PathResult trainKm = dijkstra(graph, source, target, TRAIN, BY_KM);
    PathResult trainTime = dijkstra(graph, source, target, TRAIN, BY_TIME);
    PathResult carKm = dijkstra(graph, source, target, CAR, BY_KM);
    PathResult carTime = dijkstra(graph, source, target, CAR, BY_TIME);

    showResult(graph, "Tren | mas corta (km)", "tren", source, target, trainKm);
    showResult(graph, "Tren | mas rapida (tiempo)", "tren", source, target,
               trainTime);
    showResult(graph, "Carro | mas corta (km)", "carro", source, target, carKm);
    showResult(graph, "Carro | mas rapida (tiempo)", "carro", source, target,
               carTime);

    cout << "\n";

    bool trainDiffers = trainKm.found && trainKm.path != trainTime.path;
    bool carDiffers = carKm.found && carKm.path != carTime.path;

    if (trainDiffers) {
        cout << "En tren la ruta mas corta y la mas rapida son diferentes.\n";
    }

    if (carDiffers) {
        cout << "En carro la ruta mas corta y la mas rapida son diferentes.\n";
    }

    if (!trainKm.found && !carKm.found) {
        cout << "No hay forma de llegar entre estas ciudades, ni en tren "
             << "ni en carro.\n";
        return;
    }

    bool actualSame = !trainDiffers && !carDiffers;

    cout << "Tu prediccion de misma ruta: "
         << (actualSame == (sameRoute == 's') ? "coincidio" : "no coincidio")
         << ".\n";

    if (!trainKm.found || !carKm.found) {
        cout << "Solo hay ruta en " << (trainKm.found ? "tren" : "carro")
             << ", asi que no se puede comparar cual es mas rapido.\n";
        return;
    }

    char actualFaster = trainTime.minutes <= carTime.minutes ? 't' : 'c';

    cout << "El medio mas rapido es el "
         << (actualFaster == 't' ? "tren" : "carro") << ": tu prediccion "
         << (actualFaster == fasterMedium ? "coincidio" : "no coincidio")
         << ".\n";
}

#endif
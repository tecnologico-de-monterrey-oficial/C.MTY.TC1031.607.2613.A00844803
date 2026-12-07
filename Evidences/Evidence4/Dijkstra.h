// Cesar Cardenas - A00844803
#ifndef DIJKSTRA_H
#define DIJKSTRA_H

#include <algorithm>
#include <vector>

#include "Graph.h"
#include "Heap.h"

using namespace std;

enum Medium {
    TRAIN,
    CAR
};

enum Metric {
    BY_KM,
    BY_TIME
};

struct QueueItem {
    int city;
    int cost;
};

struct LowerCost {
    bool operator()(const QueueItem& a, const QueueItem& b) const {
        if (a.cost != b.cost) return a.cost < b.cost;
        return a.city < b.city;
    }
};

struct PathResult {
    bool found;
    vector<int> path;
    int km;
    int minutes;
    int segments;
    long long pushes;
    long long pops;
    long long discardedPops;
    long long relaxations;
};

inline bool edgeExists(const Edge& edge, Medium medium) {
    return medium == TRAIN ? edge.hasTrain() : edge.hasCar();
}

inline int edgeKm(const Edge& edge, Medium medium) {
    return medium == TRAIN ? edge.trainKm : edge.carKm;
}

inline int edgeMinutes(const Edge& edge, Medium medium) {
    return medium == TRAIN ? edge.trainMinutes : edge.carMinutes;
}

// Dijkstra con min-heap y eliminacion perezosa: no se borran los repetidos
// del heap, cuando salen viejos simplemente se descartan
inline PathResult dijkstra(const Graph& graph, int source, int target,
                           Medium medium, Metric metric) {
    const int INF = 1000000000;
    int count = graph.cityCount();

    vector<int> cost(count, INF);
    vector<int> previous(count, -1);
    // km y minutos van aparte para mostrar los dos totales sin importar la metrica
    vector<int> km(count, 0);
    vector<int> minutes(count, 0);

    PathResult result;
    result.found = false;
    result.km = 0;
    result.minutes = 0;
    result.segments = 0;
    result.pushes = 0;
    result.pops = 0;
    result.discardedPops = 0;
    result.relaxations = 0;

    Heap<QueueItem, LowerCost> heap;
    QueueItem first;
    first.city = source;
    first.cost = 0;
    cost[source] = 0;
    heap.push(first);
    result.pushes++;

    while (!heap.empty()) {
        QueueItem current = heap.pop();
        result.pops++;

        if (current.cost > cost[current.city]) {
            result.discardedPops++;
            continue;
        }

        if (current.city == target) break;

        const vector<Edge>& edges = graph.neighbors(current.city);

        for (size_t i = 0; i < edges.size(); i++) {
            if (!edgeExists(edges[i], medium)) continue;

            int step = metric == BY_KM ? edgeKm(edges[i], medium)
                                       : edgeMinutes(edges[i], medium);
            int candidate = cost[current.city] + step;
            int next = edges[i].to;

            if (candidate < cost[next]) {
                cost[next] = candidate;
                previous[next] = current.city;
                km[next] = km[current.city] + edgeKm(edges[i], medium);
                minutes[next] = minutes[current.city] +
                                edgeMinutes(edges[i], medium);
                result.relaxations++;

                QueueItem item;
                item.city = next;
                item.cost = candidate;
                heap.push(item);
                result.pushes++;
            }
        }
    }

    if (cost[target] == INF) return result;

    for (int city = target; city != -1; city = previous[city]) {
        result.path.push_back(city);
    }

    reverse(result.path.begin(), result.path.end());
    result.found = true;
    result.km = km[target];
    result.minutes = minutes[target];
    result.segments = static_cast<int>(result.path.size()) - 1;
    return result;
}

#endif
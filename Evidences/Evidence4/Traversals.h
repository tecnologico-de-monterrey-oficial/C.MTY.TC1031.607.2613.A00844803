// Cesar Cardenas - A00844803
#ifndef TRAVERSALS_H
#define TRAVERSALS_H

#include <queue>
#include <vector>

#include "Graph.h"

using namespace std;

struct Visit {
    int city;
    int level;
};

// los vecinos ya vienen en orden alfabetico, asi que el recorrido es fijo
inline vector<Visit> bfs(const Graph& graph, int start) {
    vector<Visit> order;
    vector<bool> visited(graph.cityCount(), false);
    vector<int> level(graph.cityCount(), 0);
    queue<int> pending;

    pending.push(start);
    visited[start] = true;

    while (!pending.empty()) {
        int city = pending.front();
        pending.pop();

        Visit visit;
        visit.city = city;
        visit.level = level[city];
        order.push_back(visit);

        const vector<Edge>& edges = graph.neighbors(city);

        for (size_t i = 0; i < edges.size(); i++) {
            int next = edges[i].to;

            if (!visited[next]) {
                visited[next] = true;
                level[next] = level[city] + 1;
                pending.push(next);
            }
        }
    }

    return order;
}

inline void dfsVisit(const Graph& graph, int city, vector<bool>& visited,
                     vector<int>& order) {
    visited[city] = true;
    order.push_back(city);

    const vector<Edge>& edges = graph.neighbors(city);

    for (size_t i = 0; i < edges.size(); i++) {
        if (!visited[edges[i].to]) {
            dfsVisit(graph, edges[i].to, visited, order);
        }
    }
}

// DFS en preorden recursivo
inline vector<int> dfs(const Graph& graph, int start) {
    vector<int> order;
    vector<bool> visited(graph.cityCount(), false);

    dfsVisit(graph, start, visited, order);
    return order;
}

inline vector<int> unreachableCities(const Graph& graph,
                                     const vector<int>& visitedCities) {
    vector<bool> visited(graph.cityCount(), false);
    long long comparisons = 0;

    for (size_t i = 0; i < visitedCities.size(); i++) {
        visited[visitedCities[i]] = true;
    }

    vector<int> alphabetical = graph.alphabeticalOrder(comparisons);
    vector<int> result;

    for (size_t i = 0; i < alphabetical.size(); i++) {
        if (!visited[alphabetical[i]]) result.push_back(alphabetical[i]);
    }

    return result;
}

#endif
// Cesar Cardenas - A00844803
#ifndef GRAPH_H
#define GRAPH_H

#include <string>
#include <vector>

#include "HashTable.h"
#include "Ruta.h"
#include "Sorting.h"
#include "Text.h"

using namespace std;

struct Edge {
    int to;
    int trainMinutes;
    int trainKm;
    int carMinutes;
    int carKm;

    bool hasTrain() const {
        return trainKm != -1;
    }

    bool hasCar() const {
        return carKm != -1;
    }
};

class Graph {
private:
    vector<string> names;
    vector<string> keys;
    vector< vector<Edge> > adjacency;
    HashTable index;

public:
    // busca la ciudad por su nombre normalizado, si no existe la crea
    int addCity(const string& name) {
        string key = normalizeName(name);
        int comparisons = 0;
        int found = index.search(key, comparisons);

        if (found != -1) return found;

        int id = static_cast<int>(names.size());
        names.push_back(name);
        keys.push_back(key);
        adjacency.push_back(vector<Edge>());
        index.insert(key, id);

        return id;
    }

    int findCity(const string& name) const {
        int comparisons = 0;

        return index.search(normalizeName(name), comparisons);
    }

    bool hasEdge(int from, int to) const {
        for (size_t i = 0; i < adjacency[from].size(); i++) {
            if (adjacency[from][i].to == to) return true;
        }

        return false;
    }

    void addRoute(const Ruta& route) {
        int from = addCity(route.origin);
        int to = addCity(route.destination);

        Edge edge;
        edge.to = to;
        edge.trainMinutes = route.trainMinutes;
        edge.trainKm = route.trainKm;
        edge.carMinutes = route.carMinutes;
        edge.carKm = route.carKm;
        adjacency[from].push_back(edge);
    }

    int cityCount() const {
        return static_cast<int>(names.size());
    }

    const string& cityName(int city) const {
        return names[city];
    }

    const vector<Edge>& neighbors(int city) const {
        return adjacency[city];
    }

    HashStats hashStats() const {
        return index.stats();
    }

    // ordena por nombre normalizado y si empatan, por el nombre original
    vector<int> alphabeticalOrder(long long& comparisons) const {
        vector<int> order;

        for (int i = 0; i < cityCount(); i++) {
            order.push_back(i);
        }

        comparisons = 0;
        mergeSort(order, [this](int a, int b) {
            if (keys[a] != keys[b]) return keys[a] < keys[b];
            return names[a] < names[b];
        }, comparisons);

        return order;
    }

    void sortNeighbors() {
        long long comparisons = 0;
        vector<int> order = alphabeticalOrder(comparisons);
        vector<int> rank(cityCount());

        for (size_t i = 0; i < order.size(); i++) {
            rank[order[i]] = static_cast<int>(i);
        }

        for (int city = 0; city < cityCount(); city++) {
            vector<Edge>& edges = adjacency[city];
            vector<int> positions;

            for (size_t i = 0; i < edges.size(); i++) {
                positions.push_back(static_cast<int>(i));
            }

            mergeSort(positions, [&edges, &rank](int a, int b) {
                return rank[edges[a].to] < rank[edges[b].to];
            }, comparisons);

            vector<Edge> sorted;

            for (size_t i = 0; i < positions.size(); i++) {
                sorted.push_back(edges[positions[i]]);
            }

            edges = sorted;
        }
    }
};

#endif
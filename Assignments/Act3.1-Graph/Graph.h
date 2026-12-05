// Cesar Cardenas - A00844803
#ifndef Graph_h
#define Graph_h

#include <algorithm>
#include <iostream>
#include <limits>
#include <string>
#include <vector>
#include <queue>
#include "Edge.h"
using namespace std;

template <typename T>
class Graph {
private:
    vector<T> vertices;
    vector< vector< Edge<T> > > adjList;
    int findVertex(T vertex);
    void DFSHelper(int index, vector<bool>& status);
public:
    Graph() {};
    Graph(vector<T> vertexList, vector< Edge<T> > edgeList);
    void addVertex(T vertex);
    void addEdge(Edge<T> edge);
    void removeVertex(T vertex);
    void removeEdge(Edge<T> edge);
    void print();
    void BFS(T vertex);
    void DFS(T vertex);
    void dijkstra(T vertex);
};

template <typename T>
int Graph<T>::findVertex(T vertex) {
    auto it = find(vertices.begin(), vertices.end(), vertex);
    if (it != vertices.end()) {
        return it - vertices.begin();
    }
    return -1;
}

template <typename T>
Graph<T>::Graph(vector<T> vertexList, vector< Edge<T> > edgeList) {
    for (auto vertex : vertexList) {
        addVertex(vertex);
    }
    for (auto edge : edgeList) {
        addEdge(edge);
    }
}

template <typename T>
void Graph<T>::addVertex(T vertex) {
    if (findVertex(vertex) == -1) {
        vertices.push_back(vertex);
        adjList.push_back(vector< Edge<T> >());
    } else {
        throw invalid_argument("el vértice ya existe");
    }
}

template <typename T>
void Graph<T>::addEdge(Edge<T> edge) {
    int sourceIndex = findVertex(edge.source);
    int targetIndex = findVertex(edge.target);

    if (sourceIndex == -1 || targetIndex == -1) {
        throw invalid_argument("La fuente o el destino no existen");
    }

    for (int i = 0; i < adjList[sourceIndex].size(); i++) {
        if (adjList[sourceIndex][i].target == edge.target) {
            adjList[sourceIndex][i].weight = edge.weight;
            return;
        }
    }
    adjList[sourceIndex].push_back(edge);
}

template <typename T>
void Graph<T>::removeVertex(T vertex) {
    int index = findVertex(vertex);
    if (index == -1) {
        throw invalid_argument("el vértice no existe");
    }

    vertices.erase(vertices.begin() + index);
    adjList.erase(adjList.begin() + index);

    for (int i = 0; i < adjList.size(); i++) {
        for (int j = adjList[i].size() - 1; j >= 0; j--) {
            if (adjList[i][j].target == vertex) {
                adjList[i].erase(adjList[i].begin() + j);
            }
        }
    }
}

template <typename T>
void Graph<T>::removeEdge(Edge<T> edge) {
    int sourceIndex = findVertex(edge.source);
    int targetIndex = findVertex(edge.target);

    if (sourceIndex == -1 || targetIndex == -1) {
        throw invalid_argument("La fuente o el destino no existen");
    }

    for (int i = 0; i < adjList[sourceIndex].size(); i++) {
        if (adjList[sourceIndex][i].target == edge.target) {
            adjList[sourceIndex].erase(adjList[sourceIndex].begin() + i);
            return;
        }
    }
    throw invalid_argument("el arco no existe");
}

template <typename T>
void Graph<T>::BFS(T vertex) {
    vector<bool> status(vertices.size(), false);
    queue<int> q;
    int index = findVertex(vertex);
    if (index != -1) {
        q.push(index);
        status[index] = true;
        while (!q.empty()) {
            index = q.front();
            cout << vertices[index] << " ";
            q.pop();
            for (auto neighbor : adjList[index]) {
                int neighborIndex = findVertex(neighbor.target);
                if (!status[neighborIndex]) {
                    q.push(neighborIndex);
                    status[neighborIndex] = true;
                }
            }
        }
        cout << endl;
    } else {
        throw invalid_argument("el vértice no existe");
    }
}

template <typename T>
void Graph<T>::DFSHelper(int index, vector<bool>& status) {
    status[index] = true;
    cout << vertices[index] << " ";
    for (auto neighbor : adjList[index]) {
        int neighborIndex = findVertex(neighbor.target);
        if (!status[neighborIndex]) {
            DFSHelper(neighborIndex, status);
        }
    }
}

template <typename T>
void Graph<T>::DFS(T vertex) {
    vector<bool> status(vertices.size(), false);
    int index = findVertex(vertex);
    if (index != -1) {
        DFSHelper(index, status);
        cout << endl;
    } else {
        throw invalid_argument("el vértice no existe");
    }
}

template <typename T>
void Graph<T>::dijkstra(T vertex) {
    int start = findVertex(vertex);
    if (start == -1) {
        throw invalid_argument("el vértice no existe");
    }

    const int INF = numeric_limits<int>::max();
    vector<int> distance(vertices.size(), INF);
    vector<int> previous(vertices.size(), -1);
    vector<bool> status(vertices.size(), false);

    distance[start] = 0;
    for (int count = 0; count < vertices.size(); count++) {
        int current = -1;
        for (int i = 0; i < vertices.size(); i++) {
            if (!status[i] && distance[i] != INF && (current == -1 || distance[i] < distance[current])) {
                current = i;
            }
        }
        if (current == -1) {
            break;
        }
        status[current] = true;
        for (auto neighbor : adjList[current]) {
            if (neighbor.weight < 0) {
                throw invalid_argument("Dijkstra no admite pesos negativos");
            }
            int neighborIndex = findVertex(neighbor.target);
            if (distance[current] + neighbor.weight < distance[neighborIndex]) {
                distance[neighborIndex] = distance[current] + neighbor.weight;
                previous[neighborIndex] = current;
            }
        }
    }

    for (int i = 0; i < vertices.size(); i++) {
        cout << vertices[start] << " -> " << vertices[i] << ": ";
        if (distance[i] == INF) {
            cout << "sin camino" << endl;
        } else {
            vector<int> path;
            for (int at = i; at != -1; at = previous[at]) {
                path.push_back(at);
            }
            reverse(path.begin(), path.end());
            cout << "costo " << distance[i] << ", camino: ";
            for (int k = 0; k < path.size(); k++) {
                cout << vertices[path[k]];
                if (k < path.size() - 1) {
                    cout << " -> ";
                }
            }
            cout << endl;
        }
    }
}

template <typename T>
void Graph<T>::print() {
    for (int i = 0; i < vertices.size(); i++) {
        cout << vertices[i] << ": ";
        for (int j = 0; j < adjList[i].size(); j++) {
            cout << adjList[i][j].target << "-" << adjList[i][j].weight;
            if (j < adjList[i].size() - 1) {
                cout << ", ";
            }
        }
        cout << endl;
    }
}

#endif /* Graph_h */
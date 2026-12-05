// Cesar Cardenas - A00844803
#ifndef GraphM_h
#define GraphM_h

#include <algorithm>
#include <iostream>
#include <limits>
#include <string>
#include <vector>
#include <queue>
#include "Edge.h"
using namespace std;

template <typename T>
class GraphM {
private:
    int matrix[10][10];
    T vertices[10];
    int size;
    int findVertex(T vertex);
    void DFSHelper(int index, vector<bool>& status);
public:
    GraphM();
    GraphM(vector<T> vertexList, vector< Edge<T> > edgeList);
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
GraphM<T>::GraphM() {
    for (int i = 0; i < 10; i++) {
        vertices[i] = T();
        for (int j = 0; j < 10; j++) {
            matrix[i][j] = 0;
        }
    }
    size = 0;
}

template <typename T>
GraphM<T>::GraphM(vector<T> vertexList, vector< Edge<T> > edgeList) : GraphM() {
    for (auto vertex : vertexList) {
        addVertex(vertex);
    }
    for (auto edge : edgeList) {
        addEdge(edge);
    }
}

template <typename T>
int GraphM<T>::findVertex(T vertex) {
    for (int i = 0; i < size; i++) {
        if (vertices[i] == vertex) {
            return i;
        }
    }
    return -1;
}

template <typename T>
void GraphM<T>::addVertex(T vertex) {
    if (findVertex(vertex) != -1) {
        throw invalid_argument("el vértice ya existe");
    }
    if (size < 10) {
        vertices[size] = vertex;
        size++;
    } else {
        throw out_of_range("La matriz ya esta llena");
    }
}

template <typename T>
void GraphM<T>::addEdge(Edge<T> edge) {
    int sourceIndex = findVertex(edge.source);
    int targetIndex = findVertex(edge.target);
    if (sourceIndex != -1 && targetIndex != -1) {
        if (edge.weight <= 0) {
            throw invalid_argument("el peso debe ser mayor a 0");
        }
        matrix[sourceIndex][targetIndex] = edge.weight;
    } else {
        throw invalid_argument("La fuente o el destino no existen");
    }
}

template <typename T>
void GraphM<T>::removeVertex(T vertex) {
    int index = findVertex(vertex);
    if (index == -1) {
        throw invalid_argument("el vértice no existe");
    }

    for (int i = index; i < size - 1; i++) {
        vertices[i] = vertices[i + 1];
    }
    for (int i = index; i < size - 1; i++) {
        for (int j = 0; j < size; j++) {
            matrix[i][j] = matrix[i + 1][j];
        }
    }
    for (int j = index; j < size - 1; j++) {
        for (int i = 0; i < size; i++) {
            matrix[i][j] = matrix[i][j + 1];
        }
    }
    size--;
    vertices[size] = T();
    for (int k = 0; k < 10; k++) {
        matrix[size][k] = 0;
        matrix[k][size] = 0;
    }
}

template <typename T>
void GraphM<T>::removeEdge(Edge<T> edge) {
    int sourceIndex = findVertex(edge.source);
    int targetIndex = findVertex(edge.target);
    if (sourceIndex == -1 || targetIndex == -1) {
        throw invalid_argument("La fuente o el destino no existen");
    }
    if (matrix[sourceIndex][targetIndex] == 0) {
        throw invalid_argument("el arco no existe");
    }
    matrix[sourceIndex][targetIndex] = 0;
}

template <typename T>
void GraphM<T>::BFS(T vertex) {
    vector<bool> status(size, false);
    queue<int> q;
    int index = findVertex(vertex);
    if (index != -1) {
        q.push(index);
        status[index] = true;
        while (!q.empty()) {
            index = q.front();
            cout << vertices[index] << " ";
            q.pop();
            for (int j = 0; j < size; j++) {
                if (matrix[index][j] != 0 && !status[j]) {
                    q.push(j);
                    status[j] = true;
                }
            }
        }
        cout << endl;
    } else {
        throw invalid_argument("el vértice no existe");
    }
}

template <typename T>
void GraphM<T>::DFSHelper(int index, vector<bool>& status) {
    status[index] = true;
    cout << vertices[index] << " ";
    for (int j = 0; j < size; j++) {
        if (matrix[index][j] != 0 && !status[j]) {
            DFSHelper(j, status);
        }
    }
}

template <typename T>
void GraphM<T>::DFS(T vertex) {
    vector<bool> status(size, false);
    int index = findVertex(vertex);
    if (index != -1) {
        DFSHelper(index, status);
        cout << endl;
    } else {
        throw invalid_argument("el vértice no existe");
    }
}

template <typename T>
void GraphM<T>::dijkstra(T vertex) {
    int start = findVertex(vertex);
    if (start == -1) {
        throw invalid_argument("el vértice no existe");
    }

    const int INF = numeric_limits<int>::max();
    vector<int> distance(size, INF);
    vector<int> previous(size, -1);
    vector<bool> status(size, false);

    distance[start] = 0;
    for (int count = 0; count < size; count++) {
        int current = -1;
        for (int i = 0; i < size; i++) {
            if (!status[i] && distance[i] != INF && (current == -1 || distance[i] < distance[current])) {
                current = i;
            }
        }
        if (current == -1) {
            break;
        }
        status[current] = true;
        for (int j = 0; j < size; j++) {
            if (matrix[current][j] != 0 && distance[current] + matrix[current][j] < distance[j]) {
                distance[j] = distance[current] + matrix[current][j];
                previous[j] = current;
            }
        }
    }

    for (int i = 0; i < size; i++) {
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
void GraphM<T>::print() {
    cout << "\t";
    for (int i = 0; i < size; i++) {
        cout << vertices[i] << "\t";
    }
    cout << endl;

    for (int i = 0; i < size; i++) {
        cout << vertices[i] << "\t";
        for (int j = 0; j < size; j++) {
            cout << matrix[i][j] << "\t";
        }
        cout << endl;
    }
}

#endif /* GraphM_h */
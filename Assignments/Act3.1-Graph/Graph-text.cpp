// Cesar Cardenas - A00844803
#include <iostream>
#include <string>
#include <vector>
using namespace std;

#include "Graph.h"
#include "GraphM.h"
#include "Edge.h"

vector<string> sampleVertices() {
    return {"Ana", "Beto", "Caro", "Dani", "Eli", "Fer", "Gabo", "Hugo", "Iris"};
}

vector< Edge<string> > sampleEdges() {
    return {
        Edge<string>("Ana", "Beto", 1),
        Edge<string>("Ana", "Dani", 1),
        Edge<string>("Beto", "Caro", 1),
        Edge<string>("Beto", "Dani", 1),
        Edge<string>("Caro", "Eli", 1),
        Edge<string>("Caro", "Fer", 1),
        Edge<string>("Dani", "Eli", 1),
        Edge<string>("Dani", "Gabo", 1),
        Edge<string>("Eli", "Hugo", 1),
        Edge<string>("Fer", "Iris", 1),
        Edge<string>("Gabo", "Hugo", 1),
        Edge<string>("Hugo", "Iris", 1)
    };
}

void showMenu() {
    cout << endl << "===== MENU =====" << endl;
    cout << "1. Cargar grafo de ejemplo (constructor)" << endl;
    cout << "2. Agregar vertice" << endl;
    cout << "3. Agregar arco" << endl;
    cout << "4. Eliminar vertice" << endl;
    cout << "5. Eliminar arco" << endl;
    cout << "6. Imprimir grafo" << endl;
    cout << "7. BFS" << endl;
    cout << "8. DFS" << endl;
    cout << "9. Dijkstra" << endl;
    cout << "0. Regresar" << endl;
    cout << "Opcion: ";
}

template <typename G>
void runMenu(G& graph) {
    int option = -1;
    string a, b;
    int weight;

    while (option != 0) {
        showMenu();
        if (!(cin >> option)) {
            cin.clear();
            cin.ignore(10000, '\n');
            option = -1;
            cout << "Opcion invalida" << endl;
            continue;
        }
        try {
            switch (option) {
                case 1:
                    graph = G(sampleVertices(), sampleEdges());
                    cout << "Grafo de ejemplo cargado" << endl;
                    break;
                case 2:
                    cout << "Vertice a agregar: ";
                    cin >> a;
                    graph.addVertex(a);
                    break;
                case 3:
                    cout << "Origen: ";
                    cin >> a;
                    cout << "Destino: ";
                    cin >> b;
                    cout << "Peso: ";
                    cin >> weight;
                    graph.addEdge(Edge<string>(a, b, weight));
                    break;
                case 4:
                    cout << "Vertice a eliminar: ";
                    cin >> a;
                    graph.removeVertex(a);
                    break;
                case 5:
                    cout << "Origen: ";
                    cin >> a;
                    cout << "Destino: ";
                    cin >> b;
                    graph.removeEdge(Edge<string>(a, b, 0));
                    break;
                case 6:
                    graph.print();
                    break;
                case 7:
                    cout << "Vertice inicial: ";
                    cin >> a;
                    graph.BFS(a);
                    break;
                case 8:
                    cout << "Vertice inicial: ";
                    cin >> a;
                    graph.DFS(a);
                    break;
                case 9:
                    cout << "Vertice inicial: ";
                    cin >> a;
                    graph.dijkstra(a);
                    break;
                case 0:
                    break;
                default:
                    cout << "Opcion invalida" << endl;
            }
        } catch (exception& e) {
            cout << "Error: " << e.what() << endl;
        }
    }
}

int main() {
    Graph<string> graph;
    GraphM<string> graphM;
    int option = -1;

    while (option != 0) {
        cout << endl << "=== REPRESENTACION DEL GRAFO ===" << endl;
        cout << "1. Lista de adyacencias (Graph)" << endl;
        cout << "2. Matriz de adyacencias (GraphM)" << endl;
        cout << "0. Salir" << endl;
        cout << "Opcion: ";
        if (!(cin >> option)) {
            cin.clear();
            cin.ignore(10000, '\n');
            option = -1;
            continue;
        }
        if (option == 1) {
            runMenu(graph);
        } else if (option == 2) {
            runMenu(graphM);
        } else if (option != 0) {
            cout << "Opcion invalida" << endl;
        }
    }

    return 0;
}
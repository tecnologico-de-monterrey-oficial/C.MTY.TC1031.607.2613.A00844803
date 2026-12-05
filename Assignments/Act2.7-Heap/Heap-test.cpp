// Cesar Cardenas - A00844803
#include <iostream>
#include <limits>
#include <vector>

#include "Heap.h"

using namespace std;

// Ordena una lista ascendente con MinHeap y descendente con Heap (MaxHeap).
void heapSort(vector<int> list, bool ascendente) {
    cout << "Lista ordenada: ";

    if (ascendente) {
        MinHeap<int> heap(list);
        while (!heap.empty()) {
            cout << heap.pop() << " ";
        }
    } else {
        Heap<int> heap(list);
        while (!heap.empty()) {
            cout << heap.pop() << " ";
        }
    }

    cout << endl;
}

// Lee un entero y limpia la entrada si el usuario escribe un valor invalido.
bool leerEntero(int& valor) {
    if (cin >> valor) {
        return true;
    }

    cout << "Entrada invalida." << endl;
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return false;
}

int main() {
    Heap<int> maxHeap;
    MinHeap<int> minHeap;
    int opcion;
    int valor;
    int tipoHeap = 1;

    while (true) {
        cout << "\nSelecciona el heap que deseas usar:" << endl;
        cout << "1. MaxHeap" << endl;
        cout << "2. MinHeap" << endl;
        cout << "3. Heap Sort" << endl;
        cout << "0. Salir" << endl;
        cout << "Opcion: ";

        if (!leerEntero(opcion)) {
            continue;
        }

        if (opcion == 0) {
            cout << "Programa terminado" << endl;
            break;
        }

        if (opcion == 3) {
            int cantidad;
            vector<int> list;

            cout << "Cantidad de valores: ";
            if (!leerEntero(cantidad) || cantidad < 0) {
                cout << "La cantidad debe ser un entero mayor o igual a cero." << endl;
                continue;
            }

            for (int i = 0; i < cantidad; i++) {
                cout << "Valor " << i + 1 << ": ";
                if (!leerEntero(valor)) {
                    i--;
                    continue;
                }
                list.push_back(valor);
            }

            int orden;
            cout << "1. Ascendente" << endl;
            cout << "2. Descendente" << endl;
            cout << "Orden: ";
            if (!leerEntero(orden)) {
                continue;
            }

            if (orden == 1) {
                heapSort(list, true);
            } else if (orden == 2) {
                heapSort(list, false);
            } else {
                cout << "Opcion invalida." << endl;
            }
            continue;
        }

        if (opcion != 1 && opcion != 2) {
            cout << "Opcion invalida." << endl;
            continue;
        }
        tipoHeap = opcion;

        while (true) {
            cout << "\nHeap seleccionado: "
                 << (tipoHeap == 1 ? "MaxHeap" : "MinHeap") << endl;
            cout << "1. Insertar valor" << endl;
            cout << "2. Eliminar el tope" << endl;
            cout << "3. Consultar el tope" << endl;
            cout << "4. Verificar si esta vacio" << endl;
            cout << "5. Mostrar tamano" << endl;
            cout << "6. Cambiar de heap" << endl;
            cout << "0. Salir" << endl;
            cout << "Opcion: ";

            if (!leerEntero(opcion)) {
                continue;
            }

            if (opcion == 0) {
                cout << "Programa terminado" << endl;
                return 0;
            }

            if (opcion == 6) {
                break;
            }

            try {
                switch (opcion) {
                    case 1:
                        cout << "Valor a insertar: ";
                        if (!leerEntero(valor)) {
                            break;
                        }
                        if (tipoHeap == 1) {
                            maxHeap.push(valor);
                        } else {
                            minHeap.push(valor);
                        }
                        cout << "Valor insertado." << endl;
                        break;

                    case 2:
                        if (tipoHeap == 1) {
                            cout << "Dato eliminado: " << maxHeap.pop() << endl;
                        } else {
                            cout << "Dato eliminado: " << minHeap.pop() << endl;
                        }
                        break;

                    case 3:
                        if (tipoHeap == 1) {
                            cout << "Dato en el tope: " << maxHeap.top() << endl;
                        } else {
                            cout << "Dato en el tope: " << minHeap.top() << endl;
                        }
                        break;

                    case 4:
                        cout << (tipoHeap == 1 ? maxHeap.empty() : minHeap.empty())
                             << endl;
                        break;

                    case 5:
                        cout << "Cantidad de datos: "
                             << (tipoHeap == 1 ? maxHeap.size() : minHeap.size())
                             << endl;
                        break;

                    default:
                        cout << "Opcion invalida." << endl;
                }
            } catch (const out_of_range& error) {
                cout << "Error: " << error.what() << endl;
            }
        }
    }

    return 0;
}

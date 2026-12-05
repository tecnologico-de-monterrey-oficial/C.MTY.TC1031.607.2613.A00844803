// Cesar Cardenas - A00844803
#ifndef Heap_h
#define Heap_h

#include <iostream>
#include <stdexcept>
#include <vector>

template <typename T, bool Minimo = false>
class Heap {
private:
    std::vector<T> heap;

    // Compara dos datos de acuerdo con la prioridad del heap.
    bool tienePrioridad(const T& primero, const T& segundo) const;
    void swap(int a, int b);
    void shiftDown(int index);

public:
    Heap() {}
    Heap(std::vector<T> list);

    void push(T data);
    T pop();
    T top() const;
    bool empty() const;
    int size() const;
    void print() const;
};

// MaxHeap da prioridad al dato mayor y MinHeap al dato menor.
template <typename T, bool Minimo>
bool Heap<T, Minimo>::tienePrioridad(const T& primero, const T& segundo) const {
    if (Minimo) {
        return primero < segundo;
    }

    return primero > segundo;
}

// Cambia de lugar dos datos del heap.
template <typename T, bool Minimo>
void Heap<T, Minimo>::swap(int a, int b) {
    T temp = heap[a];
    heap[a] = heap[b];
    heap[b] = temp;
}

// Baja un dato hasta recuperar la propiedad del heap.
template <typename T, bool Minimo>
void Heap<T, Minimo>::shiftDown(int index) {
    int lastParent = static_cast<int>(heap.size() / 2) - 1;

    while (index <= lastParent) {
        int first = index * 2 + 1;
        int priorityChild = first;
        int second = index * 2 + 2;

        // Si existe un segundo hijo, elegimos el de mayor prioridad.
        if (second < static_cast<int>(heap.size()) &&
            tienePrioridad(heap[second], heap[first])) {
            priorityChild = second;
        }

        if (tienePrioridad(heap[priorityChild], heap[index])) {
            swap(index, priorityChild);
            index = priorityChild;
        } else {
            break;
        }
    }
}

// Construye un heap a partir de una lista usando heapify.
template <typename T, bool Minimo>
Heap<T, Minimo>::Heap(std::vector<T> list) {
    heap = list;

    int lastParent = static_cast<int>(heap.size() / 2) - 1;
    for (int parent = lastParent; parent >= 0; parent--) {
        shiftDown(parent);
    }
}

// Agrega un dato y lo sube hasta recuperar la propiedad del heap.
template <typename T, bool Minimo>
void Heap<T, Minimo>::push(T data) {
    heap.push_back(data);
    int index = static_cast<int>(heap.size()) - 1;

    while (index > 0) {
        int parent = (index - 1) / 2;

        if (tienePrioridad(heap[index], heap[parent])) {
            swap(index, parent);
            index = parent;
        } else {
            break;
        }
    }
}

// Elimina y regresa el dato con mayor prioridad.
template <typename T, bool Minimo>
T Heap<T, Minimo>::pop() {
    if (empty()) {
        throw std::out_of_range("El heap esta vacio");
    }

    T data = heap[0];
    heap[0] = heap.back();
    heap.pop_back();

    if (!empty()) {
        shiftDown(0);
    }

    return data;
}

// Regresa el dato con mayor prioridad sin eliminarlo.
template <typename T, bool Minimo>
T Heap<T, Minimo>::top() const {
    if (empty()) {
        throw std::out_of_range("El heap esta vacio");
    }

    return heap[0];
}

// Indica si el heap no contiene datos.
template <typename T, bool Minimo>
bool Heap<T, Minimo>::empty() const {
    return heap.empty();
}

// Regresa la cantidad de datos del heap.
template <typename T, bool Minimo>
int Heap<T, Minimo>::size() const {
    return static_cast<int>(heap.size());
}

// Imprime los datos en el orden interno del heap.
template <typename T, bool Minimo>
void Heap<T, Minimo>::print() const {
    for (int i = 0; i < static_cast<int>(heap.size()); i++) {
        std::cout << heap[i] << " ";
    }
    std::cout << std::endl;
}

// MinHeap conserva las mismas operaciones que Heap, con prioridad invertida.
template <typename T>
class MinHeap : public Heap<T, true> {
public:
    MinHeap() : Heap<T, true>() {}
    MinHeap(std::vector<T> list) : Heap<T, true>(list) {}
};

#endif /* Heap_h */

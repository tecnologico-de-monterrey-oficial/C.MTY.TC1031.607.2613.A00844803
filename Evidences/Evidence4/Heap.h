// Cesar Cardenas - A00844803
#ifndef HEAP_H
#define HEAP_H

#include <stdexcept>
#include <vector>

using namespace std;

template <typename T, typename Compare>
class Heap {
private:
    vector<T> data;
    Compare higherPriority;
    long long comparisons;

    // cada vez que se comparan dos elementos se suma al contador
    bool hasHigherPriority(const T& a, const T& b) {
        comparisons++;
        return higherPriority(a, b);
    }

    // sube el elemento mientras le gane a su papa
    void siftUp(int index) {
        while (index > 0) {
            int parent = (index - 1) / 2;

            if (hasHigherPriority(data[index], data[parent])) {
                T temp = data[index];
                data[index] = data[parent];
                data[parent] = temp;
                index = parent;
            } else {
                break;
            }
        }
    }

    void siftDown(int index) {
        int count = static_cast<int>(data.size());

        while (true) {
            int left = index * 2 + 1;
            int right = index * 2 + 2;
            int best = index;

            if (left < count &&
                hasHigherPriority(data[left], data[best])) {
                best = left;
            }

            if (right < count &&
                hasHigherPriority(data[right], data[best])) {
                best = right;
            }

            if (best == index) break;

            T temp = data[index];
            data[index] = data[best];
            data[best] = temp;
            index = best;
        }
    }

public:
    Heap(Compare compare = Compare()) {
        higherPriority = compare;
        comparisons = 0;
    }

    void push(const T& value) {
        data.push_back(value);
        siftUp(static_cast<int>(data.size()) - 1);
    }

    // saca la raiz, mueve el ultimo arriba y lo baja a su lugar
    T pop() {
        if (data.empty()) {
            throw out_of_range("Heap vacio");
        }

        T result = data[0];
        data[0] = data.back();
        data.pop_back();

        if (!data.empty()) siftDown(0);
        return result;
    }

    const T& top() const {
        if (data.empty()) {
            throw out_of_range("Heap vacio");
        }

        return data[0];
    }

    int size() const {
        return static_cast<int>(data.size());
    }

    bool empty() const {
        return data.empty();
    }

    int height() const {
        if (data.empty()) return -1;

        int levels = 0;
        int nodes = static_cast<int>(data.size());

        while (nodes > 1) {
            nodes /= 2;
            levels++;
        }

        return levels;
    }

    long long getComparisons() const {
        return comparisons;
    }

    void resetComparisons() {
        comparisons = 0;
    }
};

#endif
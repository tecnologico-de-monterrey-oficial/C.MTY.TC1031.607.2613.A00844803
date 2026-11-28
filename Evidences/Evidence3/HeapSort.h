// Cesar Cardenas - A00844803
#ifndef HEAP_SORT_H
#define HEAP_SORT_H

#include <ctime>
#include <vector>

#include "Heap.h"

using namespace std;

template <typename T>
struct HeapSortResult {
    vector<T> sorted;
    long long comparisons;
    int heapHeight;
    double milliseconds;
};

template <typename T, typename Compare>
HeapSortResult<T> heapSort(const vector<T>& values, Compare compare) {
    Heap<T, Compare> heap(compare);

    clock_t start = clock();

    for (size_t i = 0; i < values.size(); i++) {
        heap.push(values[i]);
    }

    HeapSortResult<T> result;
    result.heapHeight = heap.height();

    while (!heap.empty()) {
        result.sorted.push_back(heap.pop());
    }

    result.comparisons = heap.getComparisons();
    result.milliseconds =
        1000.0 * (clock() - start) / CLOCKS_PER_SEC;

    return result;
}

#endif
// Cesar Cardenas - A00844803
#ifndef SORTING_H
#define SORTING_H

#include <vector>

using namespace std;

template <typename Less>
void mergeRange(vector<int>& values, vector<int>& temp, int left, int right,
                Less less, long long& comparisons) {
    if (right - left <= 1) return;

    int middle = (left + right) / 2;

    mergeRange(values, temp, left, middle, less, comparisons);
    mergeRange(values, temp, middle, right, less, comparisons);

    int i = left;
    int j = middle;
    int k = left;

    // si empatan se queda primero el de la izquierda
    while (i < middle && j < right) {
        comparisons++;

        if (less(values[j], values[i])) {
            temp[k++] = values[j++];
        } else {
            temp[k++] = values[i++];
        }
    }

    while (i < middle) temp[k++] = values[i++];
    while (j < right) temp[k++] = values[j++];

    for (k = left; k < right; k++) {
        values[k] = temp[k];
    }
}

// Merge Sort propio, cuenta cuantas veces se comparan dos elementos
template <typename Less>
void mergeSort(vector<int>& values, Less less, long long& comparisons) {
    vector<int> temp(values.size());

    mergeRange(values, temp, 0, static_cast<int>(values.size()),
               less, comparisons);
}

#endif
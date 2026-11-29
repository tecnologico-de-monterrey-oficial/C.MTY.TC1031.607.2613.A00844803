// Cesar Cardenas - A00844803
#include <cassert>
#include <iostream>
#include <vector>

#include "BST.h"
#include "Heap.h"
#include "JsonReader.h"
#include "Registro.h"

using namespace std;

struct MaxInt {
    bool operator()(int a, int b) const {
        return a > b;
    }
};

struct MinInt {
    bool operator()(int a, int b) const {
        return a < b;
    }
};

int main() {
    Heap<int, MaxInt> maxHeap;
    assert(maxHeap.empty());

    maxHeap.push(4);
    assert(maxHeap.size() == 1);
    assert(maxHeap.top() == 4);

    maxHeap.push(9);
    maxHeap.push(2);
    assert(maxHeap.pop() == 9);
    assert(maxHeap.pop() == 4);
    assert(maxHeap.pop() == 2);
    assert(maxHeap.empty());

    Heap<int, MinInt> minHeap;
    minHeap.push(4);
    minHeap.push(9);
    minHeap.push(2);
    assert(minHeap.pop() == 2);
    assert(minHeap.pop() == 4);
    assert(minHeap.pop() == 9);

    uint32_t firstIp;
    uint32_t secondIp;
    assert(parseIPv4("10.14.9.200", firstIp));
    assert(parseIPv4("10.14.100.3", secondIp));
    assert(firstIp < secondIp);
    assert(!parseIPv4("10.14.256.7", firstIp));

    BST ipTree;
    ipTree.insert(firstIp, "10.14.9.200");
    ipTree.insert(firstIp, "10.14.9.200");
    ipTree.insert(secondIp, "10.14.100.3");

    long long comparisons = 0;
    assert(ipTree.search(firstIp, comparisons) == 2);
    assert(comparisons > 0);
    assert(ipTree.search(1, comparisons) == 0);
    assert(ipTree.size() == 2);

    vector<Registro> records;
    vector<InvalidRecord> invalid;
    int total = 0;

    assert(loadJson("log607-3.json", records, invalid, total));
    assert(total == 7309);
    assert(records.size() == 7301);
    assert(invalid.size() == 8);

    cout << "Pruebas completadas.\n";
    return 0;
}
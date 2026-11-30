// Cesar Cardenas - A00844803
#include <cassert>
#include <iostream>
#include <sstream>
#include <string>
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

template <typename T>
string valuesToString(const vector<T>& values) {
    ostringstream output;

    for (size_t i = 0; i < values.size(); i++) {
        if (i > 0) output << " ";
        output << values[i];
    }

    return output.str();
}

void report(const string& label,
            const string& expected,
            const string& actual,
            bool passed) {
    cout << label << "\n"
         << "Esperado: " << expected << "\n"
         << "Obtenido: " << actual << endl;
    assert(passed);
}

template <typename T>
void report(const string& label, const T& expected, const T& actual) {
    ostringstream expectedText;
    ostringstream actualText;
    expectedText << expected;
    actualText << actual;
    report(label, expectedText.str(), actualText.str(), expected == actual);
}

template <typename T, typename Compare>
vector<T> drainHeap(Heap<T, Compare>& heap) {
    vector<T> values;

    while (!heap.empty()) {
        values.push_back(heap.pop());
    }

    return values;
}

int main() {
    cout << "===== PRUEBAS DE ESTRUCTURAS Y DATOS =====\n\n";

    Heap<int, MinInt> minHeap;
    minHeap.push(4);
    minHeap.push(9);
    minHeap.push(2);
    vector<int> minResult = drainHeap(minHeap);
    report("1. MinHeap extrae los valores de menor a mayor",
           string("2 4 9"),
           valuesToString(minResult),
           valuesToString(minResult) == "2 4 9");

    Heap<int, MaxInt> maxHeap;
    maxHeap.push(4);
    maxHeap.push(9);
    maxHeap.push(2);
    vector<int> maxResult = drainHeap(maxHeap);
    report("2. MaxHeap extrae los valores de mayor a menor",
           string("9 4 2"),
           valuesToString(maxResult),
           valuesToString(maxResult) == "9 4 2");

    Heap<int, MaxInt> emptyHeap;
    ostringstream emptyExpected;
    emptyExpected << "size: 0, empty: 1, height: -1";
    ostringstream emptyActual;
    emptyActual << "size: " << emptyHeap.size()
                << ", empty: " << emptyHeap.empty()
                << ", height: " << emptyHeap.height();
    report("3. Heap vacio",
           emptyExpected.str(),
           emptyActual.str(),
           emptyHeap.size() == 0 && emptyHeap.empty() &&
               emptyHeap.height() == -1);

    Heap<int, MaxInt> singleHeap;
    singleHeap.push(15);
    ostringstream singleExpected;
    singleExpected << "top: 15, size: 1, height: 0";
    ostringstream singleActual;
    singleActual << "top: " << singleHeap.top()
                 << ", size: " << singleHeap.size()
                 << ", height: " << singleHeap.height();
    report("4. Heap con un elemento",
           singleExpected.str(),
           singleActual.str(),
           singleHeap.top() == 15 && singleHeap.size() == 1 &&
               singleHeap.height() == 0);

    uint32_t firstIp = 0;
    uint32_t secondIp = 0;
    uint32_t invalidIp = 0;
    bool firstParsed = parseIPv4("10.14.9.200", firstIp);
    bool secondParsed = parseIPv4("10.14.100.3", secondIp);
    bool invalidRejected = !parseIPv4("10.14.256.7", invalidIp);
    report("5. Conversion y validacion de direcciones IPv4",
           string("validas: 1, orden numerico: 1, invalida rechazada: 1"),
           string("validas: ") + (firstParsed && secondParsed ? "1" : "0") +
               ", orden numerico: " + (firstIp < secondIp ? "1" : "0") +
               ", invalida rechazada: " + (invalidRejected ? "1" : "0"),
           firstParsed && secondParsed && firstIp < secondIp && invalidRejected);

    BST ipTree;
    ipTree.insert(firstIp, "10.14.9.200");
    ipTree.insert(firstIp, "10.14.9.200");
    ipTree.insert(secondIp, "10.14.100.3");
    long long comparisons = 0;
    int foundCount = ipTree.search(firstIp, comparisons);
    int missingCount = ipTree.search(1, comparisons);
    ostringstream bstExpected;
    bstExpected << "registros IP encontrada: 2, IP ausente: 0, IP distintas: 2";
    ostringstream bstActual;
    bstActual << "registros IP encontrada: " << foundCount
              << ", IP ausente: " << missingCount
              << ", IP distintas: " << ipTree.size();
    report("6. Busqueda y conteo en el BST",
           bstExpected.str(),
           bstActual.str(),
           foundCount == 2 && missingCount == 0 && ipTree.size() == 2);

    vector<Registro> records;
    vector<InvalidRecord> invalid;
    int total = 0;
    bool loaded = loadJson("log607-3.json", records, invalid, total);
    ostringstream jsonExpected;
    jsonExpected << "carga correcta: 1, objetos: 7309, validos: 7301, invalidos: 8";
    ostringstream jsonActual;
    jsonActual << "carga correcta: " << loaded
               << ", objetos: " << total
               << ", validos: " << records.size()
               << ", invalidos: " << invalid.size();
    report("7. Lectura y validacion del archivo JSON",
           jsonExpected.str(),
           jsonActual.str(),
           loaded && total == 7309 && records.size() == 7301 &&
               invalid.size() == 8);

               return 0;
}

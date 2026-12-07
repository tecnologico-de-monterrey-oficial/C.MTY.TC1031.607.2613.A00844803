// Cesar Cardenas - A00844803
#ifndef HASH_TABLE_H
#define HASH_TABLE_H

#include <iomanip>
#include <iostream>
#include <list>
#include <string>
#include <vector>

using namespace std;

enum HashFunction {
    POLYNOMIAL_HASH,
    FIRST_CHAR_HASH
};

struct HashEntry {
    string key;
    int value;
};

struct HashStats {
    int m;
    int n;
    double alpha;
    int emptySlots;
    int longestList;
    int rehashes;
};

inline bool isPrime(int number) {
    if (number < 2) return false;

    for (int i = 2; i * i <= number; i++) {
        if (number % i == 0) return false;
    }

    return true;
}

inline int nextPrime(int number) {
    while (!isPrime(number)) number++;
    return number;
}

class HashTable {
private:
    vector< list<HashEntry> > slots;
    int m;
    int n;
    int rehashes;
    HashFunction function;

    void rehash() {
        // reinserto todo en la tabla nueva porque cambia el mod m
        vector< list<HashEntry> > old = slots;

        m = nextPrime(2 * m);
        slots.assign(m, list<HashEntry>());
        rehashes++;

        for (size_t i = 0; i < old.size(); i++) {
            for (list<HashEntry>::iterator it = old[i].begin();
                 it != old[i].end(); ++it) {
                slots[slotOf(it->key)].push_back(*it);
            }
        }
    }

public:
    HashTable(HashFunction hashFunction = POLYNOMIAL_HASH) {
        m = 11;
        n = 0;
        rehashes = 0;
        function = hashFunction;
        slots.assign(m, list<HashEntry>());
    }

    // Horner con base 31 sacando mod m en cada paso
    int slotOf(const string& key) const {
        if (function == FIRST_CHAR_HASH) {
            if (key.empty()) return 0;
            return static_cast<unsigned char>(key[0]) % m;
        }

        unsigned long long h = 0;

        for (size_t i = 0; i < key.length(); i++) {
            h = (h * 31 + static_cast<unsigned char>(key[i])) % m;
        }

        return static_cast<int>(h);
    }

    bool insert(const string& key, int value) {
        int comparisons = 0;

        if (search(key, comparisons) != -1) return false;

        HashEntry entry;
        entry.key = key;
        entry.value = value;
        slots[slotOf(key)].push_back(entry);
        n++;

        if (static_cast<double>(n) / m > 0.75) rehash();

        return true;
    }

    // regresa el valor guardado o -1 si no esta, y cuenta las comparaciones
    int search(const string& key, int& comparisons) const {
        comparisons = 0;
        const list<HashEntry>& chain = slots[slotOf(key)];

        for (list<HashEntry>::const_iterator it = chain.begin();
             it != chain.end(); ++it) {
            comparisons++;

            if (it->key == key) return it->value;
        }

        return -1;
    }

    int size() const {
        return n;
    }

    HashStats stats() const {
        HashStats result;
        result.m = m;
        result.n = n;
        result.alpha = static_cast<double>(n) / m;
        result.emptySlots = 0;
        result.longestList = 0;
        result.rehashes = rehashes;

        for (size_t i = 0; i < slots.size(); i++) {
            int length = static_cast<int>(slots[i].size());

            if (length == 0) result.emptySlots++;
            if (length > result.longestList) result.longestList = length;
        }

        return result;
    }
};

inline void showHashStats(const HashStats& stats) {
    cout << "Estadisticas de la tabla hash:\n"
         << "  m (casillas): " << stats.m << "\n"
         << "  n (ciudades): " << stats.n << "\n"
         << "  alfa: " << fixed << setprecision(3) << stats.alpha << "\n"
         << "  casillas vacias: " << stats.emptySlots << "\n"
         << "  lista mas larga: " << stats.longestList << "\n"
         << "  rehashes: " << stats.rehashes << "\n";
}

#endif
// Cesar Cardenas - A00844803
# pragma once
#include <string>

using namespace std;

template <typename T>
struct Edge {
    T source;
    T target;
    int weight;
    Edge() : source(), target(), weight(0) {};
    Edge(T source, T target, int weight) : source(source), target(target), weight(weight) {};
};
// Cesar Cardenas - A00844803
#ifndef INPUT_H
#define INPUT_H

#include <iostream>
#include <string>

#include "Graph.h"
#include "Text.h"

using namespace std;

// getline para que los nombres con espacios y las entradas raras no truenen
inline bool readLine(const string& prompt, string& line) {
    cout << prompt;

    if (!getline(cin, line)) return false;

    if (!line.empty() && line[line.length() - 1] == '\r') {
        line.erase(line.length() - 1);
    }

    return true;
}

inline int parseNumber(const string& text) {
    string clean = trim(text);
    int value = 0;

    if (!parsePositiveInt(clean, value)) return -1;

    return value;
}

inline bool readNumber(const string& prompt, int& value) {
    string line;

    if (!readLine(prompt, line)) return false;

    value = parseNumber(line);
    return true;
}

// pide una ciudad hasta que exista; false solo si se acaba la entrada
inline bool readCity(const Graph& graph, const string& prompt, int& city) {
    string line;

    while (readLine(prompt, line)) {
        string name = trim(line);

        if (name.empty()) {
            cout << "No escribiste ninguna ciudad. Intenta de nuevo.\n";
            continue;
        }

        city = graph.findCity(name);

        if (city != -1) return true;

        cout << "La ciudad \"" << name << "\" no existe en el grafo. "
             << "Intenta de nuevo.\n";
    }

    return false;
}

inline bool readChoice(const string& prompt, char first, char second,
                       char& choice) {
    string line;

    while (readLine(prompt, line)) {
        string text = trim(line);

        if (text.length() == 1) {
            char letter = static_cast<char>(tolower(text[0]));

            if (letter == first || letter == second) {
                choice = letter;
                return true;
            }
        }

        cout << "Responde con " << first << " o " << second << ".\n";
    }

    return false;
}

#endif
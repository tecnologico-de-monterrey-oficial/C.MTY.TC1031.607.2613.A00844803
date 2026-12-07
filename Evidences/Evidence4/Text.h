// Cesar Cardenas - A00844803
#ifndef TEXT_H
#define TEXT_H

#include <cctype>
#include <string>
#include <vector>

using namespace std;

// letras sin acento para los caracteres U+00C0 hasta U+017F
const string ACCENT_TABLE =
    "aaaaaaaceeeeiiiidnooooo*ouuuuytsaaaaaaaceeeeiiiidnooooo*ouuuuyty"
    "aaaaaaccccccccddddeeeeeeeeeegggggggghhhhiiiiiiiiii**jjkkkllllll*"
    "*llnnnnnn*nnoooooooorrrrrrssssssssttttttuuuuuuuuuuuuwwyyyzzzzzz*";

inline bool isBlank(char c) {
    return c == ' ' || c == '\t' || c == '\r' || c == '\n';
}

inline string trim(const string& text) {
    size_t start = 0;
    size_t end = text.length();

    while (start < end && isBlank(text[start])) start++;
    while (end > start && isBlank(text[end - 1])) end--;

    return text.substr(start, end - start);
}

// pasa a minusculas, quita acentos y deja un solo espacio entre palabras
inline string normalizeName(const string& name) {
    string result;
    bool pendingSpace = false;

    for (size_t i = 0; i < name.length(); i++) {
        unsigned char c = static_cast<unsigned char>(name[i]);
        string piece;

        if (isBlank(name[i])) {
            pendingSpace = true;
            continue;
        }

        if (c < 128) {
            piece = string(1, static_cast<char>(tolower(c)));
        } else if ((c & 0xE0) == 0xC0 && i + 1 < name.length()) {
            int code = ((c & 0x1F) << 6) |
                       (static_cast<unsigned char>(name[i + 1]) & 0x3F);
            i++;

            if (code >= 0x300 && code <= 0x36F) continue;

            if (code >= 0xC0 && code <= 0x17F) {
                piece = string(1, ACCENT_TABLE[code - 0xC0]);
            } else {
                piece = name.substr(i - 1, 2);
            }
        } else {
            piece = string(1, name[i]);
        }

        if (pendingSpace && !result.empty()) result += ' ';
        pendingSpace = false;
        result += piece;
    }

    return result;
}

// h:mm con minutos de 00 a 59; las horas pueden pasar de 24
inline bool parseDuration(const string& text, int& minutes) {
    size_t colon = text.find(':');

    if (colon == string::npos || colon == 0 || colon > 4 ||
        text.length() != colon + 3) {
        return false;
    }

    for (size_t i = 0; i < text.length(); i++) {
        if (i != colon && (text[i] < '0' || text[i] > '9')) return false;
    }

    int hours = 0;

    for (size_t i = 0; i < colon; i++) {
        hours = hours * 10 + (text[i] - '0');
    }

    int mins = (text[colon + 1] - '0') * 10 + (text[colon + 2] - '0');

    if (mins > 59) return false;

    minutes = hours * 60 + mins;
    return true;
}

inline bool parsePositiveInt(const string& text, int& value) {
    if (text.empty() || text.length() > 9) return false;

    int result = 0;

    for (size_t i = 0; i < text.length(); i++) {
        if (text[i] < '0' || text[i] > '9') return false;
        result = result * 10 + (text[i] - '0');
    }

    if (result <= 0) return false;

    value = result;
    return true;
}

inline string formatDuration(int minutes) {
    int mins = minutes % 60;

    return to_string(minutes / 60) + ":" +
           (mins < 10 ? "0" : "") + to_string(mins);
}

inline vector<string> splitLine(const string& line) {
    vector<string> fields;
    string current;

    for (size_t i = 0; i < line.length(); i++) {
        if (line[i] == ',') {
            fields.push_back(trim(current));
            current.clear();
        } else {
            current += line[i];
        }
    }

    fields.push_back(trim(current));
    return fields;
}

#endif
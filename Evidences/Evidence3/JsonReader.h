// Cesar Cardenas - A00844803
#ifndef JSON_READER_H
#define JSON_READER_H

#include <cctype>
#include <fstream>
#include <string>
#include <vector>

#include "Registro.h"

using namespace std;

struct InvalidRecord {
    int position;
    string reason;
};

inline bool findField(const string& line, const string& key,
                      size_t& position, string& reason) {
    string name = "\"" + key + "\"";
    position = line.find(name);

    if (position == string::npos) {
        reason = "falta el campo " + key;
        return false;
    }

    position = line.find(':', position + name.length());

    if (position == string::npos) {
        reason = "falta ':' despues de " + key;
        return false;
    }

    position++;

    while (position < line.length() &&
           isspace(static_cast<unsigned char>(line[position]))) {
        position++;
    }

    return true;
}

inline bool readStringField(const string& line, const string& key,
                            string& value, string& reason) {
    size_t position;

    if (!findField(line, key, position, reason)) return false;

    if (position >= line.length() || line[position] != '"') {
        reason = key + " debe ser texto";
        return false;
    }

    position++;
    value.clear();

    while (position < line.length()) {
        char current = line[position++];

        if (current == '"') return true;

        if (current == '\\') {
            if (position >= line.length()) break;

            char escaped = line[position++];

            if (escaped == '"' || escaped == '\\' || escaped == '/') {
                value += escaped;
            } else if (escaped == 'n') {
                value += '\n';
            } else if (escaped == 't') {
                value += '\t';
            } else if (escaped == 'r') {
                value += '\r';
            } else {
                reason = "escape no soportado en " + key;
                return false;
            }
        } else {
            value += current;
        }
    }

    reason = "texto sin comillas de cierre en " + key;
    return false;
}

inline bool readIntegerField(const string& line, const string& key,
                             int& value, string& reason) {
    size_t position;

    if (!findField(line, key, position, reason)) return false;

    if (position >= line.length() ||
        !isdigit(static_cast<unsigned char>(line[position]))) {
        reason = key + " debe ser numero";
        return false;
    }

    value = 0;

    while (position < line.length() &&
           isdigit(static_cast<unsigned char>(line[position]))) {
        value = value * 10 + line[position] - '0';
        position++;
    }

    return true;
}

inline bool parseRecord(const string& line, Registro& record,
                        string& reason) {
    if (!readStringField(line, "month", record.month, reason)) return false;
    if (!readIntegerField(line, "day", record.day, reason)) return false;
    if (!readIntegerField(line, "year", record.year, reason)) return false;
    if (!readStringField(line, "time", record.time, reason)) return false;
    if (!readStringField(line, "ip", record.ip, reason)) return false;
    if (!readStringField(line, "message", record.message, reason)) return false;

    record.monthNumber = getMonthNumber(record.month);

    if (record.monthNumber == 0) {
        reason = "mes invalido";
        return false;
    }

    if (record.year < 1 ||
        record.day < 1 ||
        record.day > daysInMonth(record.monthNumber, record.year)) {
        reason = "fecha invalida";
        return false;
    }

    if (!parseTime(record.time, record.seconds)) {
        reason = "hora invalida";
        return false;
    }

    if (!parseIPv4(record.ip, record.ipNumber)) {
        reason = "IP invalida";
        return false;
    }

    bool hasMessage = false;

    for (size_t i = 0; i < record.message.length(); i++) {
        if (!isspace(static_cast<unsigned char>(record.message[i]))) {
            hasMessage = true;
            break;
        }
    }

    if (!hasMessage) {
        reason = "mensaje vacio";
        return false;
    }

    return true;
}

inline bool loadJson(const string& fileName,
                     vector<Registro>& records,
                     vector<InvalidRecord>& invalid,
                     int& total) {
    ifstream file(fileName.c_str());

    if (!file) return false;

    records.clear();
    invalid.clear();
    total = 0;

    string line;

    while (getline(file, line)) {
        if (line.find('{') == string::npos) continue;

        total++;
        Registro record;
        string reason;

        if (parseRecord(line, record, reason)) {
            records.push_back(record);
        } else {
            InvalidRecord bad;
            bad.position = total;
            bad.reason = reason;
            invalid.push_back(bad);
        }
    }

    return true;
}

#endif
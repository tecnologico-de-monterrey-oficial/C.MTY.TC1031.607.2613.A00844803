// Cesar Cardenas - A00844803
#ifndef RUTA_H
#define RUTA_H

#include <string>
#include <vector>

#include "Text.h"

using namespace std;

struct Ruta {
    string origin;
    string destination;
    bool hasTrain;
    int trainMinutes;
    int trainKm;
    bool hasCar;
    int carMinutes;
    int carKm;

    Ruta() {
        hasTrain = false;
        trainMinutes = -1;
        trainKm = -1;
        hasCar = false;
        carMinutes = -1;
        carKm = -1;
    }
};

// si los dos campos vienen vacios el medio no existe, si no, deben ser validos
inline bool parseMedium(const string& timeText, const string& kmText,
                        bool& exists, int& minutes, int& km) {
    exists = false;
    minutes = -1;
    km = -1;

    if (timeText.empty() && kmText.empty()) return true;

    if (!parseDuration(timeText, minutes) ||
        !parsePositiveInt(kmText, km)) {
        minutes = -1;
        km = -1;
        return false;
    }

    exists = true;
    return true;
}

// revisa un renglon completo y si lo descarta dice por que
inline bool parseRouteLine(const string& line, Ruta& route, string& reason) {
    vector<string> fields = splitLine(line);

    if (fields.size() != 6) {
        reason = "no tiene exactamente 6 campos";
        return false;
    }

    if (fields[0].empty() || fields[1].empty()) {
        reason = "la ciudad de origen o de destino viene vacia";
        return false;
    }

    if (normalizeName(fields[0]) == normalizeName(fields[1])) {
        reason = "el origen y el destino son la misma ciudad";
        return false;
    }

    route.origin = fields[0];
    route.destination = fields[1];

    if (!parseMedium(fields[2], fields[3], route.hasTrain,
                     route.trainMinutes, route.trainKm)) {
        reason = "el tiempo o la distancia del tren no son validos";
        return false;
    }

    if (!parseMedium(fields[4], fields[5], route.hasCar,
                     route.carMinutes, route.carKm)) {
        reason = "el tiempo o la distancia del carro no son validos";
        return false;
    }

    if (!route.hasTrain && !route.hasCar) {
        reason = "vienen vacios los datos de tren y de carro";
        return false;
    }

    return true;
}

#endif
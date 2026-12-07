// Cesar Cardenas - A00844803
#include <cassert>
#include <iostream>
#include <string>
#include <vector>

#include "Ruta.h"
#include "Text.h"

using namespace std;

// imprime lo esperado y lo obtenido, y truena si no coinciden
template <typename T>
void report(const string& label, const T& expected, const T& actual) {
    cout << label << "\n"
         << "Esperado: " << expected << "\n"
         << "Obtenido: " << actual << endl;
    assert(expected == actual);
}

void testText() {
    report("1. Normalizar Málaga", string("malaga"), normalizeName("Málaga"));
    report("2. Normalizar ÖSTERSUND", string("ostersund"),
           normalizeName("ÖSTERSUND"));
    report("3. Normalizar espacios extra",
           string("santiago de compostela"),
           normalizeName("  Santiago   de Compostela "));

    int minutes = 0;
    bool ok = parseDuration("5:36", minutes);
    report("4. Duracion 5:36 en minutos", 336, ok ? minutes : -1);

    ok = parseDuration("30:05", minutes);
    report("5. Las horas pueden pasar de 24", 1805, ok ? minutes : -1);

    report("6. Minutos 75 se rechazan", false, parseDuration("1:75", minutes));
    report("7. Formato sin dos digitos se rechaza", false,
           parseDuration("5:3", minutes));
    report("8. Duracion de vuelta a texto", string("5:36"),
           formatDuration(336));
}

void testRoutes() {
    Ruta route;
    string reason;

    bool ok = parseRouteLine("Ankara,Istanbul,5:36,576,4:30,433", route, reason);
    report("9. Renglon valido con tren y carro", true,
           ok && route.hasTrain && route.hasCar && route.trainMinutes == 336 &&
               route.carKm == 433);

    ok = parseRouteLine("Split,Dubrovnik,,,3:05,229", route, reason);
    report("10. Renglon valido solo con carro", true,
           ok && !route.hasTrain && route.hasCar);

    report("11. Misma ciudad se descarta", false,
           parseRouteLine("Bern,Bern,0:00,0,0:00,0", route, reason));
    report("12. Minutos invalidos se descartan", false,
           parseRouteLine("Lyon,Geneva,1:75,150,1:40,151", route, reason));
    report("13. Menos de 6 campos se descarta", false,
           parseRouteLine("Graz,Vienna,2:35,210", route, reason));
    report("14. Destino vacio se descarta", false,
           parseRouteLine("Turku,,2:10,180,2:00,170", route, reason));
    report("15. Distancia negativa se descarta", false,
           parseRouteLine("Porto,Vigo,2:20,-170,1:45,160", route, reason));
    report("16. Sin ningun medio se descarta", false,
           parseRouteLine("Akureyri,Höfn,,,,", route, reason));
}

int main() {
    cout << "===== PRUEBAS =====\n\n";

    testText();
    testRoutes();

    cout << "\nTodas las pruebas pasaron.\n";
    return 0;
}
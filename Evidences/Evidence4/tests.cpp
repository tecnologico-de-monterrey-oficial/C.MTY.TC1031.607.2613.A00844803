// Cesar Cardenas - A00844803
#include <cassert>
#include <iostream>
#include <string>
#include <vector>

#include "HashTable.h"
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

// la tabla empieza en 11 y sube al primo siguiente cuando alfa pasa de 0.75
void testHash() {
    HashTable table;

    report("17. Funcion polinomial de \"ab\" con m = 11", 3,
           table.slotOf("ab"));

    HashTable firstChar(FIRST_CHAR_HASH);
    report("18. Funcion del primer caracter de \"ab\" con m = 11", 9,
           firstChar.slotOf("ab"));

    int comparisons = 0;
    report("19. Insertar una ciudad nueva", true, table.insert("madrid", 0));
    report("20. Insertar una ciudad repetida", false,
           table.insert("madrid", 5));
    report("21. Buscar una ciudad guardada", 0,
           table.search("madrid", comparisons));
    report("22. Buscar una ciudad que no existe", -1,
           table.search("oslo", comparisons));

    for (int i = 1; i < 8; i++) {
        table.insert("ciudad" + to_string(i), i);
    }

    report("23. Con 8 claves todavia m = 11", 11, table.stats().m);

    table.insert("ciudad8", 8);

    HashStats stats = table.stats();
    report("24. Con 9 claves hay rehash a m = 23", 23, stats.m);
    report("25. Se cuenta un rehash", 1, stats.rehashes);
    report("26. Nada se pierde despues del rehash", 9, stats.n);
    report("27. Las claves se siguen encontrando", 8,
           table.search("ciudad8", comparisons));
}

int main() {
    cout << "===== PRUEBAS =====\n\n";

    testText();
    testRoutes();
    testHash();

    cout << "\nTodas las pruebas pasaron.\n";
    return 0;
}
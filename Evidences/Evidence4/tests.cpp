// Cesar Cardenas - A00844803
#include <cassert>
#include <iostream>
#include <string>
#include <vector>

#include "DataLoader.h"
#include "Dijkstra.h"
#include "Experiment.h"
#include "Graph.h"
#include "Heap.h"
#include "HashTable.h"
#include "Ruta.h"
#include "Text.h"
#include "Traversals.h"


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

string joinNames(const Graph& graph, const vector<int>& cities) {
    string result;

    for (size_t i = 0; i < cities.size(); i++) {
        if (i > 0) result += " ";
        result += graph.cityName(cities[i]);
    }

    return result;
}

// grafo chiquito hecho a mano para saber exactamente que debe salir
Graph buildSmallGraph() {
    const char* lines[] = {
        "Alfa,Beta,1:00,100,1:30,90",
        "Alfa,Gamma,3:20,300,,",
        "Beta,Gamma,0:30,50,0:20,40",
        "Beta,Delta,4:00,120,1:40,150",
        "Gamma,Delta,0:50,80,,",
        "Épsilon,Alfa,,,2:00,200"
    };

    Graph graph;

    for (int i = 0; i < 6; i++) {
        Ruta route;
        string reason;
        parseRouteLine(lines[i], route, reason);
        graph.addRoute(route);
    }

    graph.sortNeighbors();
    return graph;
}

void testGraph() {
    Graph graph = buildSmallGraph();
    long long comparisons = 0;
    int alfa = graph.findCity("alfa");

    report("28. El grafo tiene 5 ciudades", 5, graph.cityCount());
    report("29. Buscar Épsilon sin acento ni mayusculas", true,
           graph.findCity("EPSILON") == graph.findCity("Épsilon") &&
               graph.findCity("epsilon") != -1);
    report("30. Una ciudad inexistente regresa -1", -1,
           graph.findCity("Oslo"));
    report("31. Orden alfabetico ignora acentos",
           string("Alfa Beta Delta Épsilon Gamma"),
           joinNames(graph, graph.alphabeticalOrder(comparisons)));

    vector<int> neighbors;

    for (size_t i = 0; i < graph.neighbors(alfa).size(); i++) {
        neighbors.push_back(graph.neighbors(alfa)[i].to);
    }

    report("32. Vecinos de Alfa en orden alfabetico", string("Beta Gamma"),
           joinNames(graph, neighbors));

    vector<Visit> visits = bfs(graph, alfa);
    vector<int> bfsOrder;
    string levels;

    for (size_t i = 0; i < visits.size(); i++) {
        bfsOrder.push_back(visits[i].city);
        levels += to_string(visits[i].level) + " ";
    }

    report("33. BFS desde Alfa", string("Alfa Beta Gamma Delta"),
           joinNames(graph, bfsOrder));
    report("34. Niveles del BFS", string("0 1 1 2 "), levels);

    vector<int> dfsOrder = dfs(graph, alfa);
    report("35. DFS desde Alfa", string("Alfa Beta Delta Gamma"),
           joinNames(graph, dfsOrder));
    report("36. Ciudades que no se alcanzan desde Alfa", string("Épsilon"),
           joinNames(graph, unreachableCities(graph, dfsOrder)));
}

void testLoading() {
    Graph graph;
    vector<Ruta> routes;
    vector<InvalidLine> invalid;
    int total = 0;

    bool loaded = loadData("EuropeCities2026.csv", routes, invalid, total, graph);
    string lineNumbers;

    for (size_t i = 0; i < invalid.size(); i++) {
        lineNumbers += to_string(invalid[i].lineNumber) + " ";
    }

    report("37. El archivo se abre", true, loaded);
    report("38. Renglones leidos, validos y descartados", string("237 230 7"),
           to_string(total) + " " + to_string(routes.size()) + " " +
               to_string(invalid.size()));
    report("39. Numero de los renglones descartados",
           string("44 55 68 103 118 191 236 "), lineNumbers);
    report("40. Ciudades del grafo", 85, graph.cityCount());
    report("41. Ciudades con acento se encuentran sin acento", true,
           graph.findCity("malaga") != -1 && graph.findCity("OSTERSUND") != -1);
    report("42. Ciudades que solo estaban en renglones invalidos no existen",
           true,
           graph.findCity("Graz") == -1 && graph.findCity("Vigo") == -1 &&
               graph.findCity("Geneva") == -1);
}

void testHeap() {
    Heap<QueueItem, LowerCost> heap;
    int values[] = {40, 10, 30, 20};
    string order;

    for (int i = 0; i < 4; i++) {
        QueueItem item;
        item.city = i;
        item.cost = values[i];
        heap.push(item);
    }

    while (!heap.empty()) {
        order += to_string(heap.pop().cost) + " ";
    }

    report("43. El min-heap saca de menor a mayor", string("10 20 30 40 "),
           order);
}

string routeText(const Graph& graph, const PathResult& result) {
    if (!result.found) return "sin ruta";

    return joinNames(graph, result.path) + " | " +
           to_string(result.km) + " km | " +
           formatDuration(result.minutes) + " | " +
           to_string(result.segments) + " tramos";
}

void testDijkstra() {
    Graph graph = buildSmallGraph();
    int alfa = graph.findCity("Alfa");
    int delta = graph.findCity("Delta");
    int epsilon = graph.findCity("Épsilon");

    PathResult shortest = dijkstra(graph, alfa, delta, TRAIN, BY_KM);
    PathResult fastest = dijkstra(graph, alfa, delta, TRAIN, BY_TIME);

    report("44. Tren mas corto de Alfa a Delta",
           string("Alfa Beta Delta | 220 km | 5:00 | 2 tramos"),
           routeText(graph, shortest));
    report("45. Tren mas rapido de Alfa a Delta",
           string("Alfa Beta Gamma Delta | 230 km | 2:20 | 3 tramos"),
           routeText(graph, fastest));

    PathResult carKm = dijkstra(graph, alfa, delta, CAR, BY_KM);
    PathResult carTime = dijkstra(graph, alfa, delta, CAR, BY_TIME);

    report("46. Carro mas corto de Alfa a Delta",
           string("Alfa Beta Delta | 240 km | 3:10 | 2 tramos"),
           routeText(graph, carKm));
    report("47. En carro la mas corta y la mas rapida coinciden", true,
           carKm.path == carTime.path);

    PathResult none = dijkstra(graph, alfa, epsilon, TRAIN, BY_KM);
    report("48. Sin ruta de Alfa a Épsilon", string("sin ruta"),
           routeText(graph, none));

    PathResult noTrain = dijkstra(graph, epsilon, delta, TRAIN, BY_KM);
    report("49. Sin tren de Épsilon a Delta", string("sin ruta"),
           routeText(graph, noTrain));

    report("50. Cada relajacion hace un push mas el inicial", true,
           shortest.pushes == shortest.relaxations + 1);
    report("51. Los pop descartados nunca pasan de los pop", true,
           shortest.discardedPops <= shortest.pops &&
               shortest.pops <= shortest.pushes);
}

void testExperiment() {
    Graph graph;
    vector<Ruta> routes;
    vector<InvalidLine> invalid;
    int total = 0;
    vector<string> names;

    loadData("EuropeCities2026.csv", routes, invalid, total, graph);

    for (int i = 0; i < graph.cityCount(); i++) {
        names.push_back(graph.cityName(i));
    }

    ExperimentRow polynomial = measureHash(names, POLYNOMIAL_HASH);
    ExperimentRow firstChar = measureHash(names, FIRST_CHAR_HASH);

    report("52. Las dos tablas terminan con el mismo m y las mismas ciudades",
           string("197 85 197 85"),
           to_string(polynomial.stats.m) + " " +
               to_string(polynomial.stats.n) + " " +
               to_string(firstChar.stats.m) + " " +
               to_string(firstChar.stats.n));
    report("53. El primer caracter hace listas mas largas", true,
           firstChar.stats.longestList > polynomial.stats.longestList);
    report("54. El primer caracter cuesta mas comparaciones", true,
           firstChar.averageComparisons > polynomial.averageComparisons);

    runHashExperiment(names);
}

int main() {
    cout << "===== PRUEBAS =====\n\n";

    testText();
    testRoutes();
    testHash();
    testGraph();
    testLoading();
    testHeap();
    testDijkstra();
    testExperiment();

    cout << "\nTodas las pruebas pasaron.\n";
    return 0;
}
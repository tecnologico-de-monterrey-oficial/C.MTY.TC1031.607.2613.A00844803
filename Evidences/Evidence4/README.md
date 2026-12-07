# Evidencia 4: Estructuras de datos de red y de conjuntos

**Cesar Cardenas - A00844803**

## Video explicativo
https://drive.google.com/file/d/1rj-cfbrR0a0tQuRT0bH_xHUChA_R_Ebf/view?usp=sharing

## Compilar y ejecutar

Desde esta carpeta (`EuropeCities2026.csv` debe estar aquí):

```bash
g++ -std=c++11 main.cpp -o evidencia4
./evidencia4
```

## Pruebas de estructuras y experimento B.3

```bash
g++ -std=c++11 tests.cpp -o tests
./tests
```

## Archivos de salida

`output602-1.out` y `output602-2.out` son de las opciones 1 y 2. `output602-3.out` (BFS) y `output602-4.out` (DFS) son de la última ciudad que recorrí que fue Madrid

## Pruebas obligatorias (opción 4)

La salida de consola completa está en [pruebas_obligatorias.txt]. Casos incluidos, en este orden:

1. Lisboa → Helsinki
2. Barcelona → Sevilla y Sevilla → Barcelona
3. Madrid → Dubrovnik (un medio no conecta las ciudades)
4. Madrid → Reykjavik (no existe ninguna ruta)
5. Graz (ciudad que solo aparece en un renglón inválido, no existe en el grafo)
6. Barcelona → Madrid (la ruta más corta y la más rápida son diferentes)
# Actividad 3.2 - Hash Tables

## Compilacion

Desde la carpeta `Assignments/Act3.1-Graph`:

```bash
g++ -std=c++11 main.cpp -o HashTable
```

Ejecutar en Mac o Linux:

```bash
./HashTable
```

Ejecutar el programa en windows:

```powershell
.\HashTable.exe
```

El programa busca Students.csv desde la carpeta actual. Si aparece el mensaje "No se encuentra Students.csv", hay que verificar que PowerShell esté ubicado en la carpeta que contiene ese archivo.

## Predicciones

1. En sondeo lineal, el peor promedio de búsqueda fue de 2.8214 sondeos. En encadenamiento fue de 1.5357 comparaciones. El sondeo lineal se desempeña peor porque, con alpha aproximadamente igual a 0.9032 y m igual a 31, se forma un bloque continuo de 26 casillas ocupadas.

2. De las seis matrículas consultadas, cinco fallan sin lápidas: A01724225, A00846007, A00844457, A00845422 y A00843645. Además, A01287161 devuelve NO porque fue dada de baja.

3. En la función polinomial con base 31 y m igual a 31, la base coincide con el tamaño de la tabla. Por ello, los términos multiplicados por potencias de 31 se vuelven 0 modulo 31. Esto concentra las matrículas en menos casillas y produce una lista de 7 elementos.

## Función hash propia

La función hash propia mezcla cada carácter de la matrícula, incluida la letra A y su posición, mediante XOR y multiplicación por el número primo 131. Después combina el valor obtenido con la base 37 y calcula el residuo modulo m para distribuir mejor las claves cercanas.

## Funciones hash (sin bajas)

1. Número modulo m
   - m = 31: 14 casillas vacías, lista máxima de 4 elementos y bloque máximo de 26 casillas en sondeo lineal.
   - m = 67: 42 casillas vacías, lista máxima de 2 elementos y bloque máximo de 3 casillas en sondeo lineal.

2. Polinomial con base 31 e incluyendo la A
   - m = 31: 21 casillas vacías, lista máxima de 7 elementos y bloque máximo de 14 casillas en sondeo lineal.
   - m = 67: 42 casillas vacías, lista máxima de 2 elementos y bloque máximo de 6 casillas en sondeo lineal.

3. Función propia
   - m = 31: 11 casillas vacías, lista máxima de 3 elementos y bloque máximo de 22 casillas en sondeo lineal.
   - m = 67: 43 casillas vacías, lista máxima de 2 elementos y bloque máximo de 5 casillas en sondeo lineal.

## Preguntas

1. ¿Por qué sin lápidas fallan búsquedas de alumnos que sí están inscritos? ¿Por qué en encadenamiento no pasa?
Sin lápidas cuando se borra una matrícula se deja la casilla como VACIA. Esto corta el recorrido lineal de elementos insertados posteriormente en esa zona de colisiones. La búsqueda se detiene en esa casilla VACIA y puede indicar que otros elementos no existen. En encadenamiento, cada casilla contiene su propia lista y borrar un nodo no afecta las demás cadenas.

2. En el paso 3, buscar A01287161 (que se dio de baja) cuesta muchos sondeos. ¿Por qué? ¿Qué pasaría si hubiera cientos de bajas? 
Para buscar A01287161 después de la baja se realizan 21 sondeos. El recorrido pasa por casillas ocupadas o BORRADAS desde la posición inicial hasta encontrar una casilla VACIA. Si existen muchas bajas, se acumulan lápidas y los recorridos se vuelven más largos. Cuando el deterioro sea importante, puede ser necesario hacer rehash.

3. ¿Qué habría pasado en el paso 4 con A00846007 si insertar usara la primera lápida sin seguir buscando?
Si la inserción de A00846007 se detiene en la primera casilla BORRADA sin buscar hasta la casilla VACIA, podría no revisar si la matrícula ya existe después. Así se podría insertar una matrícula duplicada.

4. Con α = 0.90, ¿cuál método se degrada más y por qué? ¿Qué cambia con m = 67? 
Con alpha aproximadamente igual a 0.90, el sondeo lineal se degrada por la saturación del arreglo y el clustering primario. El bloque más largo es de 26 casillas. Al hacer rehash a m igual a 67, el factor de carga baja a aproximadamente 0.4179 y el promedio de búsqueda exitosa queda en 1.1071 comparaciones con encadenamiento y 1.1786 sondeos con sondeo lineal.

5. ¿Qué hace buena o mala a una función hash para matrículas? Usa los datos de tu tabla. 
Una buena función hash reparte las matrículas de manera pareja y evita concentraciones. Por ejemplo, al pasar de m igual a 31 a m igual a 67, la lista más larga baja a 2 y el bloque más largo queda entre 3 y 6 casillas. Una mala función agrupa varias claves en pocas casillas, como ocurre con la función polinomial base 31 y m igual a 31, donde la lista más larga contiene 7 elementos.
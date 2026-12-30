# Día 3: Foggy Forest

El programa lee el mapa desde la entrada estándar. El carácter `#` representa un árbol.

## Parte 1: cuadrados alineados

El mapa se almacena en un `vector<string>`. También se guarda, para cada fila, un `set<int>` con las columnas en las que hay árboles. Se recorren parejas de árboles de una misma fila como posibles vértices superiores. La distancia horizontal entre ellos determina el lado del cuadrado; después se comprueba si existen los dos árboles correspondientes en la fila inferior. De este modo se cuentan los cuadrados alineados con la cuadrícula.

## Parte 2: cuadrados en cualquier orientación

Se guardan las coordenadas de todos los árboles en un `vector<pair<int, int>>` y sus posiciones en un `unordered_set`. Se prueban parejas de árboles como posibles extremos de un lado. A partir del vector que une ambos puntos, se calculan los otros dos vértices girándolo 90 grados en los dos sentidos. Si ambos vértices están dentro del mapa y contienen árboles, se ha encontrado un cuadrado.

Cada cuadrado se detecta cuatro veces, una por cada lado que puede tomarse como pareja inicial. Por eso se divide el contador entre cuatro al final.

## Estructuras y técnicas utilizadas

- `vector<string>`: almacenar el mapa.
- `vector<set<int>>`: consultar las columnas con árboles en cada fila.
- `vector<pair<int, int>>`: almacenar las coordenadas de los árboles.
- `unordered_set`: comprobar si una coordenada contiene un árbol.
- Recorrido exhaustivo de parejas de árboles y comprobación geométrica de los vértices calculados.

## Coste aproximado

Si el mapa tiene `H × W` posiciones y contiene `T` árboles, la lectura y construcción de las estructuras recorre el mapa, con coste `O(H·W)` de media. La búsqueda de cuadrados de la segunda parte prueba parejas de árboles, por lo que su coste es `O(T²)` de media al consultar los otros vértices en la tabla hash. El espacio utilizado es `O(H·W + T)`.

## Compilación y ejecución

Desde la carpeta raíz:

```bash
g++ -std=c++11 -O2 Dia_3/main.cpp -o dia3
./dia3 < Dia_3/input.txt
```

El fichero `Dia_3/input.txt` debe contener el input personal descargado de Advent of Code. No se incluye en el repositorio.

## Resultados comprobados

- Parte 1: `384`.
- Parte 2: `1785`.

Como comprobación adicional de la segunda parte, se probó una cuadrícula de 7 × 7 completamente llena de árboles, para la que el programa obtiene `196` cuadrados.

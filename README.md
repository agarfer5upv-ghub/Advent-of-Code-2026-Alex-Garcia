# Día 6: Obscured Airfield

El programa interpreta las conexiones entre luces como un grafo no dirigido. La red se almacena mediante listas de adyacencia y se utiliza búsqueda en anchura (BFS) para calcular distancias mínimas.

## Parte 1: identificar la luz central

En la cuadrícula descrita por el reto, las cuatro esquinas son los vértices que tienen dos conexiones. El programa identifica esas esquinas y calcula las distancias entre ellas mediante BFS. La pareja de esquinas adyacentes se reconoce por ser la que tiene menor distancia.

Con las distancias desde esas dos esquinas se identifica el vértice central de la cuadrícula. Se imprime su identificador como respuesta de la primera parte.

## Parte 2: coordenadas de la luz 2026

Las distancias desde las dos esquinas adyacentes permiten asignar una posición a cada vértice en una cuadrícula de coordenadas internas. Como esa representación puede estar girada o reflejada respecto a las coordenadas del enunciado, se prueban las ocho transformaciones posibles: intercambio de ejes y elección del signo de cada eje.

Se comparan las posiciones transformadas de los identificadores 1, 2 y 3 con las coordenadas conocidas que proporciona el reto. Cuando una transformación coincide, se obtiene el desplazamiento del origen y se aplica a la posición del identificador 2026 para calcular sus coordenadas.

## Estructuras y técnicas utilizadas

- `vector<vector<int>>`: representar el grafo mediante listas de adyacencia.
- `unordered_map`: relacionar cada identificador de luz con su índice interno.
- `queue`: gestionar los vértices pendientes durante BFS.
- `vector`: almacenar distancias y posiciones.
- **Búsqueda en anchura (BFS):** calcular distancias mínimas en el grafo no ponderado.

## Coste aproximado

Con `V` luces y `E` conexiones, construir el grafo requiere `O(V + E)` espacio. Cada BFS recorre el grafo en `O(V + E)`; como se ejecuta un número fijo de veces, el coste total de esta parte mantiene ese mismo orden. La ordenación de las listas de adyacencia añade el coste de ordenar los vecinos de cada vértice.

## Compilación y ejecución

Desde la carpeta raíz:

```bash
g++ -std=c++11 -O2 Dia_6/main.cpp -o dia6
./dia6 < Dia_6/input.txt
```

El fichero `Dia_6/input.txt` debe contener el input personal descargado de Advent of Code. No se incluye en el repositorio.

## Resultados comprobados

- Parte 1: `1330`.
- Parte 2: `35,54`.

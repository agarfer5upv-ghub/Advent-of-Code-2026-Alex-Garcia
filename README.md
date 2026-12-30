# Advent of Code 2026 — PRA

Este repositorio reúne las soluciones en C++ de los días **1, 3 y 6**. Se incluyen las dos partes de cada reto.

## Días incluidos

| Día | Reto | Técnica y estructuras utilizadas |
|---|---|---|
| 1 | Dusty Shed | `unordered_map` para contar frecuencias, `vector` para guardar los resultados y `sort` para ordenarlos. |
| 3 | Foggy Forest | `vector` y `set` para representar el mapa, `unordered_set` para consultar posiciones y operaciones geométricas para localizar cuadrados. |
| 6 | Obscured Airfield | Grafo con listas de adyacencia, `unordered_map` para relacionar identificadores e índices, y BFS para calcular distancias. |

## Motivo de la elección

He elegido estos tres retos porque permiten trabajar con estructuras diferentes y aplicar varias de las técnicas vistas en la asignatura. El día 1 permite practicar el uso de tablas hash y la ordenación de datos. El día 3 me pareció interesante porque parte de un mapa sencillo, pero obliga a comprobar también figuras que no están alineadas con la cuadrícula. Por último, el día 6 permite representar el problema mediante un grafo y utilizar BFS para obtener distancias y reconstruir las coordenadas.

La idea era escoger problemas que no se resolvieran todos de la misma manera y que permitieran justificar la estructura utilizada en cada caso.

## Organización del repositorio

Cada día tiene su propia carpeta, con el fichero `main.cpp` y un README que explica el planteamiento y cómo ejecutar la solución.

Los programas leen los datos desde la entrada estándar. Por eso, no es necesario modificar el código para indicar la ubicación del fichero de entrada.

## Requisitos

- Un compilador de C++ compatible con **C++11** o superior, como `g++`.
- Una terminal o consola.
- El fichero de entrada personal del día que se quiera ejecutar. Los inputs no se incluyen en el repositorio.

## Compilación

Desde la carpeta raíz del repositorio:

```bash
g++ -std=c++11 -O2 Dia_1/main.cpp -o dia1
g++ -std=c++11 -O2 Dia_3/main.cpp -o dia3
g++ -std=c++11 -O2 Dia_6/main.cpp -o dia6
```

## Ejecución

Guarda el input descargado de Advent of Code como `input.txt` dentro de la carpeta del día correspondiente y ejecuta:

```bash
./dia1 < Dia_1/input.txt
./dia3 < Dia_3/input.txt
./dia6 < Dia_6/input.txt
```

En Windows, usando MinGW, los ejecutables tendrán la extensión `.exe` (por ejemplo, `dia1.exe`).

## Resultados obtenidos

Durante las pruebas con los inputs personales se obtuvieron los siguientes resultados:

| Día | Parte 1 | Parte 2 |
|---|---:|---:|
| 1 | `30132480` | `13971330` |
| 3 | `384` | `1785` |
| 6 | `1330` | `35,54` |

Los ficheros de entrada no se publican. El `.gitignore` está configurado para excluirlos, junto con los ejecutables y otros archivos generados.

## Uso de IA

Se ha utilizado ChatGPT durante el desarrollo. En `README.txt` se explica para qué se utilizó y se recogen ejemplos de las principales consultas realizadas.

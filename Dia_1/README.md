# Día 1: Dusty Shed

## Descripción de la solución

El programa lee los identificadores desde la entrada estándar y cuenta cuántas veces aparece cada uno mediante un `unordered_map`, que almacena cada identificador junto con su frecuencia.

A continuación, copia los pares (identificador, frecuencia) a un `vector` y los ordena:

- **Parte 1:** ordena de mayor a menor frecuencia y multiplica los tres identificadores que más aparecen.
- **Parte 2:** ordena de menor a mayor frecuencia y multiplica los tres identificadores que menos aparecen.

En caso de empate, se utiliza el identificador de menor valor como criterio secundario para que la ordenación sea determinista. El programa comprueba que existan al menos tres identificadores distintos.

## Estructuras y técnicas utilizadas

- `unordered_map`: contar las apariciones de cada identificador.
- `vector`: almacenar los pares de identificador y frecuencia.
- `sort`: ordenar los identificadores según su frecuencia.

## Coste aproximado

Si hay `N` identificadores en la entrada y `K` identificadores distintos, el recuento con `unordered_map` cuesta `O(N)` de media. La ordenación cuesta `O(K log K)` y el almacenamiento adicional es `O(K)`.

## Compilación y ejecución

Desde la carpeta raíz:

```bash
g++ -std=c++11 -O2 Dia_1/main.cpp -o dia1
./dia1 < Dia_1/input.txt
```

El fichero `Dia_1/input.txt` debe contener el input personal descargado de Advent of Code. No se incluye en el repositorio.

## Resultados comprobados

- Parte 1: `30132480`.
- Parte 2: `13971330`.

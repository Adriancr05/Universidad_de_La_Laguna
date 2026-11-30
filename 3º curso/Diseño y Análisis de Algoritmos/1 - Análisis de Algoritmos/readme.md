# Práctica 1 - Análisis de Algoritmos

* **Universidad:** Universidad de La Laguna
* **Facultad:** Escuela Superior de Ingeniería y Tecnología
* **Grado:** Ingeniería Informática
* **Asignatura:** Diseño y Análisis de Algoritmos
* **Autor:** Adrián Castro Rodríguez
* **Fecha:** 11 de febrero de 2026

Introducción al análisis empírico de algoritmos y a los principios de diseño que se usan en el resto de prácticas de la asignatura (**SOLID** y **patrón estrategia**). Se crea una pequeña librería en la que todo algoritmo es una "caja negra" que recibe una `Instance` y devuelve una `Solution`, y con ella se comparan dos versiones del **producto de matrices**.

📄 [Enunciado](docs/statement/An%C3%A1lisis%20de%20Complejidad.pdf) · 📄 [Informe](docs/report/An%C3%A1lisis%20de%20Complejidad.pdf)

## Diseño

```
Instance ──▶ Algorithm::solve() ──▶ Solution
   │              │                     │
MatrixInstance    ├─ MatrixProductRows      MatrixSolution
                  └─ MatrixProductColumns
```

| Clase | Papel |
|-------|-------|
| `Instance`, `Algorithm`, `Solution` | Interfaces abstractas del patrón estrategia (sin plantillas). |
| `MatrixInstance` | Genera dos matrices aleatorias compatibles (dimensiones entre 1 y 50, valores entre 0 y 10 000). |
| `MatrixProductRows` | Producto recorriendo las matrices por filas. |
| `MatrixProductColumns` | Producto recorriendo las matrices por columnas. |
| `MatrixSolution` | Matriz resultado. |
| `Chronometer` | Mide el tiempo de cada ejecución. |

## Compilación y ejecución

```bash
make
./matrix-product
```

El programa genera 50 instancias aleatorias, multiplica cada una con los dos algoritmos y muestra una tabla con el tiempo de cada uno, ordenada por tamaño:

```
 Dimensions     |  Rows  |  Columns
------------------------------------
 10 × 1 = 10    |     11 |       11
 1 × 26 = 26    |     18 |       16
 4 × 13 = 52    |     72 |       69
```

## Resultados

Los datos del informe están en [`data/data.csv`](data/data.csv) (100 instancias) y su gráfica en [`data/data.pdf`](data/data.pdf).

- Los dos algoritmos son **O(n·m·p)**: tres bucles anidados, por lo que el tiempo crece de forma polinómica con el tamaño de las matrices.
- Su comportamiento es casi idéntico, pero el recorrido **por columnas** fue más rápido en 84 de las 100 instancias (un 2,5 % de media). Dos algoritmos con la misma complejidad pueden comportarse distinto por cómo acceden a la memoria.

## Estructura

```
.
├── data/
│   ├── data.csv          # Tiempos de las 100 instancias del informe
│   └── data.pdf          # Gráfica de los tiempos
├── docs/
│   ├── report/           # Informe
│   └── statement/        # Enunciado
├── include/
│   ├── algorithm.h       # Algorithm, MatrixProductRows, MatrixProductColumns
│   ├── chronometer.h
│   ├── instance.h        # Instance, MatrixInstance
│   ├── matrix.h
│   └── solution.h        # Solution, MatrixSolution
├── src/
│   ├── algorithm.cc
│   ├── chronometer.cc
│   ├── main.cc           # Genera las instancias y muestra la tabla de tiempos
│   └── matrix.cc
├── makefile
└── readme.md
```

**Tecnologías:** C++20 · Make

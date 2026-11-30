# Práctica 6 - Ramificación y Poda: Maximum Diversity Problem

* **Universidad:** Universidad de La Laguna
* **Facultad:** Escuela Superior de Ingeniería y Tecnología
* **Grado:** Ingeniería Informática
* **Asignatura:** Diseño y Análisis de Algoritmos
* **Autor:** Adrián Castro Rodríguez
* **Fecha:** 12 de mayo de 2026

Un algoritmo **voraz** y un algoritmo exacto de **ramificación y poda** (*Branch & Bound*) para el **Maximum Diversity Problem** (MDP): de un conjunto de `n` puntos en un espacio de `K` dimensiones, elegir los `m` que estén lo más separados posible entre sí.

📄 [Enunciado](docs/statement/B_B_2025_2026.pdf) · 📄 [Artículo de referencia (Martí, Gallego y Duarte, 2010)](docs/statement/Paper_Mart%C3%AD_Gallego_Duarte_Maximum_Diversity_Problem_2010.pdf) · 📄 [Informe](docs/report/Branch_%26_Bound.pdf) ([fuente LaTeX](docs/report/Branch_%26_Bound%20%28LaTeX%29))

## El problema

```
max  z = Σ_{i<j} d(i, j) · x_i · x_j      sujeto a  Σ x_i = m,  x_i ∈ {0, 1}
```

donde `d(i, j)` es la distancia euclídea entre los puntos `i` y `j`. Es un problema NP-hard.

## Algoritmos

**Voraz.** Empieza por el punto más alejado del centro de gravedad de todos los puntos. Después añade, uno a uno, el punto más alejado del centro de gravedad de los ya elegidos, hasta tener `m`. Coste: O(m·n·K).

**Ramificación y poda.** Cada nodo es una solución parcial y sus hijos añaden un punto más.
- **Cota inferior:** la solución del voraz, que se actualiza cada vez que se encuentra una solución completa mejor.
- **Cota superior:** optimista. Con `k` puntos elegidos y `D_max` la mayor distancia entre dos puntos de la instancia:

  ```
  UB = z_actual + (m − k)·k·D_max + C(m − k, 2)·D_max
  ```

- **Estrategia de ramificación:** se expande primero el nodo con **mayor cota superior** (cola de prioridad).
- **Poda:** se descarta todo nodo cuya cota superior no supere la mejor solución conocida.
- **Optimizaciones:** las distancias se calculan una sola vez y la diversidad de cada hijo se obtiene a partir de la de su padre.

## Compilación y ejecución

```bash
make
./BranchAndBound tests/max_div_<n>_<K>.txt <m> [-g | --greedy]   # una instancia
./run_all.sh                                                      # todas las instancias con m = 2…5
```

Sin `-g` se ejecuta la ramificación y poda. Por ejemplo:

```bash
./BranchAndBound tests/max_div_15_2.txt 3
```

```
Filename         : max_div_15_2.txt
Number of points : 15
Dimensions       : 2
Solution size    : 3
Total distance   : 27.3727
Solution set     : {0, 6, 8}
Nodes generated  : 259
Time (ms)        : 0.917
```

**Formato de las instancias:** la primera línea es `n`, la segunda `K`, y después va una línea por punto con sus coordenadas, usando la coma como separador decimal.

## Resultados

`z` es la diversidad obtenida. "Pérdida" es cuánto se aleja el voraz del óptimo que encuentra la ramificación y poda.

| Instancia | m | z voraz | Tiempo voraz (µs) | z óptima (B&B) | Pérdida del voraz | Nodos generados | Tiempo B&B (ms) |
|-----------|--:|--------:|------:|---------:|------:|--------:|--------:|
| max_div_15_2 | 2 | 11,8592 | 22 | 11,8592 | — | 0 | 0,024 |
| max_div_15_2 | 3 | 25,7262 | 30 | 27,3727 | 6,0 % | 259 | 0,968 |
| max_div_15_2 | 4 | 48,4139 | 32 | 49,8268 | 2,8 % | 2 817 | 14,908 |
| max_div_15_2 | 5 | 73,5619 | 56 | 79,1295 | 7,0 % | 47 019 | 290,623 |
| max_div_20_2 | 2 | 8,51033 | 25 | 8,51033 | — | 0 | 0,028 |
| max_div_20_2 | 3 | 21,9961 | 33 | 21,9961 | — | 162 | 1,161 |
| max_div_20_2 | 4 | 39,5682 | 37 | 40,0023 | 1,1 % | 3 550 | 24,952 |
| max_div_20_2 | 5 | 61,2393 | 45 | 63,6517 | 3,8 % | 64 448 | 454,36 |
| max_div_30_2 | 2 | 11,6571 | 29 | 11,6571 | — | 0 | 0,037 |
| max_div_30_2 | 3 | 28,9443 | 40 | 28,9443 | — | 412 | 2,584 |
| max_div_30_2 | 4 | 52,7712 | 49 | 52,7712 | — | 8 154 | 64,859 |
| max_div_30_2 | 5 | 80,9102 | 58 | 80,9102 | — | 225 036 | 2 373,44 |
| max_div_15_3 | 2 | 13,2732 | 21 | 13,2732 | — | 0 | 0,025 |
| max_div_15_3 | 3 | 30,3241 | 28 | 31,8685 | 4,8 % | 239 | 0,935 |
| max_div_15_3 | 4 | 59,7638 | 31 | 59,7638 | — | 2 043 | 13,248 |
| max_div_15_3 | 5 | 94,7487 | 37 | 96,0858 | 1,4 % | 23 831 | 161,461 |
| max_div_20_3 | 2 | 11,8003 | 24 | 11,8003 | — | 0 | 0,029 |
| max_div_20_3 | 3 | 30,8727 | 31 | 30,8727 | — | 146 | 0,721 |
| max_div_20_3 | 4 | 56,5347 | 38 | 56,6903 | 0,3 % | 2 706 | 18,527 |
| max_div_20_3 | 5 | 92,8297 | 44 | 92,8297 | — | 21 604 | 160,425 |
| max_div_30_3 | 2 | 13,0737 | 30 | 13,0737 | — | 0 | 0,039 |
| max_div_30_3 | 3 | 33,8423 | 41 | 34,2905 | 1,3 % | 358 | 2,02 |
| max_div_30_3 | 4 | 63,5184 | 50 | 63,7020 | 0,3 % | 5 436 | 48,417 |
| max_div_30_3 | 5 | 99,5088 | 60 | 99,5920 | 0,1 % | 128 964 | 1 305,8 |

- El **voraz** tarda menos de 60 µs en todos los casos y encuentra el óptimo en 13 de las 24 combinaciones. Cuando falla, se queda como mucho un 7 % por debajo.
- La **ramificación y poda** encuentra siempre el óptimo, pero su coste crece de forma **exponencial** con `m`. En `max_div_30_2`, pasar de `m = 4` a `m = 5` multiplica los nodos por 28 y el tiempo por 37, hasta los 2,4 s.
- Con `m = 2` no se genera ningún nodo: la cota inferior del voraz ya coincide con el óptimo y todas las ramas se podan desde la raíz.
- En el caso más grande se generan más nodos (225 036) que combinaciones posibles de 5 puntos entre 30 (142 506). Hay dos motivos: se cuentan también los nodos intermedios, y cada hijo puede añadir cualquier punto no elegido, así que un mismo conjunto puede aparecer en distinto orden. Añadir solo puntos de índice mayor que el último elegido evitaría esas repeticiones. Una cota superior más ajustada que la basada en `D_max` también podaría antes.

## Estructura

```
.
├── docs/
│   ├── report/                # Informe (PDF y fuente LaTeX)
│   └── statement/             # Enunciado y artículo de referencia
├── include/
│   ├── algorithm/
│   │   ├── algorithm.h
│   │   ├── branch_and_bound.h # Ramificación y poda (nodos y cola de prioridad)
│   │   └── greedy_b_and_b.h   # Voraz por centro de gravedad
│   ├── instance/              # Lectura de los puntos y matriz de distancias
│   ├── solution/              # Conjunto elegido y diversidad
│   └── utils/                 # Cronómetro y argumentos
├── src/                       # Misma organización que include/ y main.cc
├── tests/                     # Instancias max_div_{15,20,30}_{2,3}.txt
├── makefile
├── readme.md
└── run_all.sh                 # Ejecuta todas las instancias con m = 2…5
```

**Tecnologías:** C++20 · Make · LaTeX

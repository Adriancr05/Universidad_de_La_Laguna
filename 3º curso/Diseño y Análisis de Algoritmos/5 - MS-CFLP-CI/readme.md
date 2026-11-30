# Práctica 5 - MS-CFLP-CI

* **Universidad:** Universidad de La Laguna
* **Facultad:** Escuela Superior de Ingeniería y Tecnología
* **Grado:** Ingeniería Informática
* **Asignatura:** Diseño y Análisis de Algoritmos
* **Autor:** Adrián Castro Rodríguez
* **Fecha:** 28 de abril de 2026

Algoritmos constructivos y de búsqueda por entornos para el **Multi-Source Capacitated Facility Location Problem with Customer Incompatibilities** (MS-CFLP-CI), siguiendo el trabajo de [Gjergji et al. (GECCO 2025)](https://doi.org/10.1145/3712256.3726355). Se implementan un **voraz**, un **GRASP** con búsqueda local y un **GVNS con Reinforcement Learning**.

📄 [Enunciado](docs/statement/MS_CFLP_CI_2025_2026.pdf) · 📄 [Artículo de referencia](docs/statement/2025_GECCO%202025%20Large%20Neighborhood%20Search%20for%20Capacitated%20Facility%20Location%20with%20customer%20incompatiblities.pdf) · 📄 [Informe](docs/report/MS_CFLP_CI.pdf) ([fuente LaTeX](docs/report/MS_CFLP_CI%20%28LaTeX%29))

## El problema

Hay que decidir qué **instalaciones** abrir, por ejemplo almacenes o centros de residuos, y cómo repartir la demanda de los **clientes** entre ellas, minimizando:

```
coste total = Σ coste fijo de las instalaciones abiertas + Σ coste de transporte
```

- **Multi-source:** un cliente puede repartir su demanda entre varias instalaciones.
- **Capacidad:** ninguna instalación puede servir más de su capacidad.
- **Incompatibilidades:** algunos pares de clientes no pueden compartir instalación. Por eso, incluso con las instalaciones ya abiertas, asignar los clientes es un problema NP-hard, parecido al coloreado de grafos.

## Algoritmos

| Algoritmo | Idea |
|-----------|------|
| **Voraz** | Abre las instalaciones más baratas hasta cubrir la demanda total, más 5 de holgura para las incompatibilidades. Después asigna cada cliente a las instalaciones compatibles con menor coste de transporte. |
| **GRASP** | Fase constructiva aleatorizada: elige al azar entre las mejores instalaciones según coste fijo por unidad de capacidad, una lista restringida de candidatos (RCL). Después mejora la solución con un **RVND** que aplica en orden aleatorio las cuatro búsquedas locales. |
| **GVNS-RL** | Perturba la mejor solución con `k` movimientos *shift* aleatorios, con `k` creciente hasta `kmax`. La mejora es un **VND con Reinforcement Learning**: cada operador tiene un valor Q (`Q ← Q + 0,2·(recompensa − Q)`) y se elige el operador con mayor Q, o uno al azar con probabilidad ε. |

Estas son las búsquedas locales (entornos):
- **Shift:** mueve demanda de un cliente de una instalación a otra.
- **Swap de clientes:** intercambia las asignaciones de dos clientes.
- **Swap de instalaciones:** cierra una abierta y abre una cerrada.
- **Eliminación de incompatibilidades:** saca de una instalación cara al cliente que más bloquea.

## Compilación y ejecución

```bash
make
./MS-CFLP-CI tests/wlpXX.dzn [--greedy | --grasp | --gvns]
```

Sin opción se ejecuta el GVNS. Por defecto, el GRASP usa una RCL de 10 y 1 000 iteraciones, y el GVNS usa `kmax = 3` y 1 000 iteraciones. Por ejemplo:

```bash
./MS-CFLP-CI tests/wlp01.dzn --greedy
```

```
Open facilities   : 34
Fixed Cost        : 16980
Transport Cost    : 19887
Total Cost        : 36867
Incompatibilities : 462
Time (s)          : 0.000519
```

Las instancias `wlp01` a `wlp18` están en [`tests/`](tests) en formato MiniZinc (`.dzn`). `wlp19` y `wlp20` están comprimidas en `.zip` por su tamaño y hay que descomprimirlas antes de usarlas.

## Resultados

Mejor coste obtenido en cada instancia frente a la mejor solución conocida (CPLEX/Gurobi). Entre paréntesis, cuánto se aleja de ella:

| Instancia | Mejor conocida | Voraz | GRASP | GVNS-RL |
|-----------|---------------:|------:|------:|--------:|
| wlp01 | 28.716 | 36.867 (+28,4 %) | 32.944 (+14,7 %) | **29.546 (+2,9 %)** |
| wlp02 | 52.952 | 70.627 (+33,4 %) | 65.601 (+23,9 %) | **55.604 (+5,0 %)** |
| wlp03 | 64.296 | 87.145 (+35,5 %) | 80.129 (+24,6 %) | **68.192 (+6,1 %)** |
| wlp04 | 84.633 | 104.479 (+23,4 %) | 102.416 (+21,0 %) | **91.727 (+8,4 %)** |
| wlp05 | 103.857 | 129.612 (+24,8 %) | 123.646 (+19,1 %) | **113.067 (+8,9 %)** |

| | Voraz | GRASP | GVNS-RL |
|---|---|---|---|
| Tiempo (wlp01-wlp05) | 0,5-11 ms | 1,5-30 s | 6-284 s |
| Parámetros probados | — | RCL de 5 y 10, 3 ejecuciones | `kmax` de 2 y 3, 3 ejecuciones |

- El **voraz** es casi instantáneo, pero sus soluciones están entre un 23 % y un 36 % por encima de la mejor conocida.
- **GRASP** mejora al voraz en todas las instancias gracias a la búsqueda local, a cambio de segundos de cálculo.
- **GVNS-RL** es el mejor: se queda entre un 3 % y un 9 % de la mejor solución conocida. La perturbación le permite escapar de los óptimos locales en los que se queda GRASP, aunque es el más lento.

Las tablas completas, con todas las ejecuciones y las 20 instancias del voraz, están en el informe. [`tests/greedy_results.txt`](tests/greedy_results.txt) recoge la salida del voraz.

## Estructura

```
.
├── docs/
│   ├── report/                # Informe (PDF y fuente LaTeX)
│   └── statement/             # Enunciado y artículo de referencia
├── include/
│   ├── algorithm/
│   │   ├── algorithm.h
│   │   ├── greedy_cflp.h      # Voraz
│   │   ├── grasp_clfp.h       # GRASP
│   │   ├── gvns_cflp.h        # GVNS con Reinforcement Learning
│   │   └── local_search.h     # Shift, swaps y eliminación de incompatibilidades
│   ├── instance/              # Lectura de las instancias .dzn
│   ├── solution/              # Representación, coste y comprobación de la solución
│   └── utils/                 # Cronómetro y argumentos
├── src/                       # Misma organización que include/ y main.cc
├── tests/                     # Instancias wlp01-wlp20 y resultados del voraz
├── makefile
└── readme.md
```

**Tecnologías:** C++20 · Make · LaTeX

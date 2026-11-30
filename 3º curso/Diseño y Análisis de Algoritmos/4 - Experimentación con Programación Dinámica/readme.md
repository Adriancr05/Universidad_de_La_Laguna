# Práctica 4 - Experimentación con Programación Dinámica

* **Universidad:** Universidad de La Laguna
* **Facultad:** Escuela Superior de Ingeniería y Tecnología
* **Grado:** Ingeniería Informática
* **Asignatura:** Diseño y Análisis de Algoritmos
* **Autores:** Adrián Castro Rodríguez y Román Gómez Delgado
* **Fecha:** 17 de abril de 2026

Amplía el problema de **planificación de empleados** de la [práctica 3](../3%20-%20Experimentaci%C3%B3n%20con%20Divide%20y%20Vencer%C3%A1s/part%202) con dos novedades:
- Un algoritmo de **Programación Dinámica** que resuelve de forma óptima la planificación de un solo día.
- Una **Factory** que construye el algoritmo a partir de un fichero JSON, de modo que el caso base de Divide y Vencerás se puede cambiar sin tocar el código.

📄 [Enunciado](docs/statement/Programaci%C3%B3n%20Din%C3%A1mica.pdf) · 📄 [Informe](docs/report/Experimentaci%C3%B3n%20con%20Programaci%C3%B3n%20Din%C3%A1mica.pdf)

## Programación Dinámica para un día

Cada turno necesita `B[t]` empleados, así que se definen `K` *slots*, uno por puesto a cubrir. Por ejemplo, con `{T1 = 2, T2 = 3, T3 = 1}` hay 6 slots. La tabla `s[e][k]` guarda la mejor satisfacción usando los `e` primeros empleados y los `k` primeros slots:

```
s[0][k] = s[e][0] = 0
s[e][k] = max( s[e-1][k],  s[e-1][k-1] + satisfacción(e, turno del slot k) )
```

La solución es `s[E][K]` y la asignación se recupera recorriendo la tabla hacia atrás. Coste: O(E·K).

## Factory

`AlgorithmFactory` lee el JSON y construye el algoritmo de forma recursiva, así que admite cualquier nivel de anidamiento:

| Configuración | Algoritmo |
|---------------|-----------|
| [`divide_and_greedy.json`](configs/divide_and_greedy.json) | Divide y Vencerás con caso base **voraz** |
| [`divide_and_dynamic.json`](configs/divide_and_dynamic.json) | Divide y Vencerás con caso base de **Programación Dinámica** |
| [`divide_divide_and_greedy.json`](configs/divide_divide_and_greedy.json) | Divide y Vencerás cuyo caso base es otro Divide y Vencerás con caso base voraz |

```json
{
  "class": "BinaryDivideAndConquer",
  "smallSolver": { "class": "DynamicProgramming" }
}
```

`SchedulingDC` recibe su caso base como un `Algorithm*`, por lo que cualquier algoritmo puede hacer de caso base sin modificar la clase.

## Compilación y ejecución

```bash
make
./scheduling <instancia.json> <configuración.json> [--debug]
```

Por ejemplo:

```bash
./scheduling tests/instance_horizon7_employees5_shifts3_000.json configs/divide_and_dynamic.json
```

```
Función objetivo: 2303
Tiempo: 232 µs
Restricción descansos: Ok
Restricción turnos: Ok
```

`--debug` muestra también la instancia y la planificación completa.

## Resultados

Valor de la función objetivo (se maximiza) en las 12 instancias de [`tests/`](tests). Los tiempos son de una ejecución en un Intel Core i7-10700K. Los resultados del informe están en [`results/`](results).

| Empleados | Días | Turnos | Prog. Dinámica | Tiempo (µs) | Voraz | Tiempo (µs) | DyV anidado | Tiempo (µs) |
|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| 5  | 7  | 3  | 2 303 | 155 | **2 308** | 154 | **2 308** | 138 |
| 5  | 7  | 3  | 2 259 | 182 | **2 296** | 141 | **2 296** | 141 |
| 10 | 7  | 6  | 4 638 | 271 | **4 664** | 236 | **4 664** | 236 |
| 10 | 7  | 6  | 4 616 | 268 | **4 648** | 238 | **4 648** | 235 |
| 10 | 14 | 6  | 9 297 | 626 | **9 364** | 544 | **9 364** | 831 |
| 10 | 14 | 6  | 9 184 | 648 | **9 339** | 556 | **9 339** | 553 |
| 20 | 14 | 10 | **13 846** | 1 252 | 12 901 | 1 089 | 12 901 | 1 364 |
| 20 | 14 | 10 | **14 076** | 1 276 | 11 994 | 1 111 | 11 994 | 1 233 |
| 20 | 30 | 10 | **28 339** | 3 138 | 26 698 | 2 796 | 26 698 | 3 307 |
| 20 | 30 | 10 | **29 960** | 3 108 | 27 592 | 2 749 | 27 592 | 2 869 |
| 30 | 30 | 20 | 65 695 | 5 354 | **66 715** | 4 908 | **66 715** | 5 339 |
| 30 | 30 | 20 | 65 578 | 5 439 | **66 685** | 4 966 | **66 685** | 4 860 |

- **Calidad:** la Programación Dinámica es óptima para cada día, pero eso no la hace mejor en la planificación completa. Gana con claridad en las cuatro instancias de 20 empleados (entre un 6 % y un 17 % más) y pierde por poco en las demás (hasta un 1,7 % menos). El reajuste de descansos de `combine` modifica después las asignaciones de cada día, y la satisfacción óptima de un día no tiene en cuenta los descansos de toda la planificación.
- **Tiempo:** el voraz es algo más rápido, normalmente entre un 10 % y un 15 %. La diferencia es pequeña porque el coste de `divide` y `combine` pesa más que el del caso base.
- **DyV anidado:** da exactamente los mismos valores que el voraz, porque al final el caso base de un día también se resuelve con el voraz. Sirve para comprobar que la Factory construye bien configuraciones anidadas.

### Parte opcional

Se mejoró el reajuste de descansos de `combine`. Antes, para dar un descanso, se quitaba al empleado del día con menos satisfacción, aunque ese turno quedara por debajo del mínimo. Ahora solo se elige entre los turnos que tienen más empleados de los necesarios, así que añadir un descanso nunca rompe la cobertura de un turno.

## Estructura

```
.
├── configs/                      # Configuraciones JSON para la Factory
├── docs/
│   ├── report/                   # Informe
│   └── statement/                # Enunciado
├── include/
│   ├── algorithm/
│   │   ├── algorithm.h
│   │   ├── divide_and_conquer.h  # Plantilla de Divide y Vencerás
│   │   ├── scheduling_dc.h       # Divide y Vencerás con caso base configurable
│   │   ├── scheduling_dp.h       # Programación Dinámica para un día
│   │   └── scheduling_greedy.h   # Voraz para un día
│   ├── factory/
│   │   └── algorithm_factory.h   # Construye el algoritmo desde el JSON
│   ├── instance/                 # Instance, SchedulingInstance
│   ├── solution/                 # Solution, SchedulingSolution
│   └── utils/                    # Cronómetro y argumentos
├── lib/
│   └── json.hpp                  # nlohmann/json
├── results/                      # Resultados del informe (CSV y texto)
├── src/                          # Misma organización que include/ y main.cc
├── tests/                        # 12 instancias JSON
├── makefile
└── readme.md
```

**Tecnologías:** C++17 · Make · nlohmann/json

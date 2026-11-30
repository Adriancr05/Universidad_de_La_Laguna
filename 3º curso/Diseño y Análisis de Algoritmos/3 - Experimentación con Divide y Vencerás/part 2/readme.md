# Parte 2 - Planificación de empleados con Divide y Vencerás

Se modela un problema realista y se resuelve con la plantilla de Divide y Vencerás de la [parte 1](../part%201). Hay que asignar a cada empleado un turno o un día de descanso para cada día del horizonte de planificación.

## Modelado

| Dato | Significado |
|------|-------------|
| `E` | Empleados. |
| `D` | Días a planificar. |
| `T` | Turnos de cada día. |
| `A[e][d][t]` | Satisfacción del empleado `e` si trabaja el turno `t` el día `d`. |
| `B[d][t]` | Mínimo de empleados para cubrir el turno `t` el día `d`. |
| `C[e]` | Días de descanso que debe tener el empleado `e`. |

**Solución:** una matriz `X[e][d]`, donde `-1` es descanso y `t` es el turno asignado.

**Función objetivo** (se maximiza):

```
f(X) = SUMA(satisfacción) + SUMA(turnos cubiertos) × 100
```

**Restricciones:**
- Los descansos `C[e]` se cumplen **siempre**.
- Los mínimos `B[d][t]` se intentan cubrir; si no se cubren, se penaliza en la función objetivo.

## Algoritmo

| Paso | Implementación |
|------|----------------|
| `small` | La subinstancia tiene un solo día. |
| `solve_small` | **Voraz**: para cada turno, asigna al empleado libre con mayor satisfacción. Los que no reciben turno descansan. |
| `divide` | Parte los días en `[0, D/2)` y `[D/2, D)`. |
| `combine` | Une las dos mitades y **reajusta los descansos** de cada empleado. Si le sobran, convierte en trabajo el descanso con más satisfacción; si le faltan, convierte en descanso el día de trabajo con menos satisfacción. |

Las instancias se leen en formato JSON con [nlohmann/json](https://github.com/nlohmann/json) (`lib/json.hpp`).

## Compilación y ejecución

```bash
make
./scheduling <instancia.json> [--debug]
```

`--debug` muestra también la instancia leída. Por ejemplo:

```bash
./scheduling tests/instance_horizon7_employees5_shifts3_000.json
```

```
=== Solución de Planificación ===
┌─────────────┬───────┬───────┬───────┬───────┬───────┬───────┬───────┐
│             │ Día 1 │ Día 2 │ Día 3 │ Día 4 │ Día 5 │ Día 6 │ Día 7 │
├─────────────┼───────┼───────┼───────┼───────┼───────┼───────┼───────┤
│ Empleado 0  │   T2  │   T2  │   T1  │   T1  │   T2  │   T2  │   T2  │
│ Empleado 1  │   T1  │   T0  │   T1  │   T2  │  REST │  REST │   T1  │
│ ...                                                                   │
└─────────────┴───────┴───────┴───────┴───────┴───────┴───────┴───────┘
Función objetivo: 2308
Restricción descansos: Ok
Restricción turnos: Ok
```

## Resultados

Ejecución sobre las 12 instancias de [`tests/`](tests). El tiempo es el del programa completo, incluida la lectura del JSON:

| Empleados | Días | Turnos | Instancia | Función objetivo | Descansos | Turnos cubiertos | Tiempo (s) |
|----:|----:|----:|:---:|------:|:--:|:--:|-----:|
| 5  | 7  | 3  | 000 | 2 308  | ✓ | ✓ | 0,01 |
| 5  | 7  | 3  | 001 | 2 296  | ✓ | ✓ | 0,01 |
| 10 | 7  | 6  | 000 | 4 664  | ✓ | ✓ | 0,01 |
| 10 | 7  | 6  | 001 | 4 648  | ✓ | ✓ | 0,01 |
| 10 | 14 | 6  | 000 | 9 364  | ✓ | ✓ | 0,02 |
| 10 | 14 | 6  | 001 | 9 339  | ✓ | ✓ | 0,02 |
| 20 | 14 | 10 | 000 | 12 901 | ✓ | ✗ | 0,05 |
| 20 | 14 | 10 | 001 | 11 994 | ✓ | ✗ | 0,05 |
| 20 | 30 | 10 | 000 | 26 698 | ✓ | ✗ | 0,09 |
| 20 | 30 | 10 | 001 | 27 592 | ✓ | ✗ | 0,09 |
| 30 | 30 | 20 | 000 | 66 715 | ✓ | ✓ | 0,26 |
| 30 | 30 | 20 | 001 | 66 685 | ✓ | ✓ | 0,26 |

- Todas las soluciones son **factibles**: los descansos de todos los empleados se cumplen siempre.
- Los mínimos de cada turno se cubren en 8 de las 12 instancias. En las cuatro de 20 empleados y 10 turnos queda algún turno sin cubrir. Al añadir descansos, `combine` solo quita a un empleado de un turno que tiene más gente de la necesaria, pero el voraz de cada día no garantiza llegar a todos los mínimos.
- El algoritmo no garantiza el óptimo (el enunciado lo asume), pero es rápido: la instancia más grande se resuelve en 0,26 s.

## Estructura

```
.
├── include/
│   ├── algorithm.h
│   ├── divide_and_conquer.h    # Plantilla de la parte 1
│   ├── instance.h
│   ├── scheduling.h            # Algoritmo Divide y Vencerás
│   ├── scheduling_instance.h   # A, B, C; subinstancias por rango de días
│   ├── scheduling_solution.h   # Matriz X, función objetivo y restricciones
│   ├── solution.h
│   └── tools.h
├── lib/
│   └── json.hpp                # nlohmann/json
├── src/
├── tests/                      # 12 instancias JSON y una salida de ejemplo
├── makefile
└── readme.md
```

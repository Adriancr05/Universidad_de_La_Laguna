# Práctica 3 - Experimentación con Divide y Vencerás

* **Universidad:** Universidad de La Laguna
* **Facultad:** Escuela Superior de Ingeniería y Tecnología
* **Grado:** Ingeniería Informática
* **Asignatura:** Diseño y Análisis de Algoritmos
* **Autores:** Adrián Castro Rodríguez y Román Gómez Delgado
* **Fecha:** 10 de marzo de 2026

Práctica sobre el esquema **Divide y Vencerás** implementado con el **patrón plantilla** (*Template Method*): una clase abstracta `DivideAndConquer` define el esqueleto del algoritmo y cada algoritmo concreto solo implementa sus cuatro pasos.

```
Solve(p):
  if Small(p):  return SolveSmall(p)
  m  = Divide(p)
  S1 = Solve(m[0]);  S2 = Solve(m[1])
  return Combine(S1, S2)
```

📄 [Enunciado](docs/statement/Divide%20y%20Vencer%C3%A1s.pdf) · 📄 [Informe](docs/report/Experimentaci%C3%B3n%20con%20Divide%20y%20Vencer%C3%A1s.pdf)

## Partes

| Parte | Contenido |
|-------|-----------|
| [`part 1/`](part%201) | **MergeSort** y **QuickSort** sobre la plantilla, con un modo normal que compara sus tiempos y un modo debug que muestra la instancia y la solución. |
| [`part 2/`](part%202) | Modelado de un problema real, la **planificación de turnos de empleados**, y su resolución con Divide y Vencerás usando un voraz para el caso base. |

## Resultados

**Parte 1.** Tiempo medio (mediana de 5 ejecuciones) para ordenar vectores aleatorios:

| n | MergeSort (µs) | QuickSort (µs) |
|--:|---------------:|---------------:|
| 100 | 253 | 370 |
| 1 000 | 2 761 | 4 005 |
| 5 000 | 15 219 | 21 013 |

**Parte 2.** Las 12 instancias de prueba se resuelven en menos de 0,3 s y todas respetan los descansos de los empleados. Los detalles están en el readme de cada parte.

## Estructura

```
.
├── docs/
│   ├── report/           # Informe
│   └── statement/        # Enunciado
├── part 1/               # MergeSort y QuickSort
└── part 2/               # Planificación de empleados
```

**Tecnologías:** C++17 · Make · nlohmann/json

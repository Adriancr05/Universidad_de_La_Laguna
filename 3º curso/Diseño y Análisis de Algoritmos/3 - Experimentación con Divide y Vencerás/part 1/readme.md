# Parte 1 - MergeSort y QuickSort con el patrón plantilla

`DivideAndConquer` hereda de `Algorithm` (la librería de la [práctica 1](../../1%20-%20An%C3%A1lisis%20de%20Algoritmos)) e implementa el esquema general de Divide y Vencerás. `MergeSort` y `QuickSort` solo definen sus cuatro pasos y no pueden ejecutarse sin la plantilla.

| Paso | MergeSort | QuickSort |
|------|-----------|-----------|
| `small` | Tamaño ≤ 1 | Tamaño ≤ 1 |
| `solve_small` | Devuelve la secuencia | Devuelve la secuencia |
| `divide` | Parte la secuencia por la mitad | Toma el último elemento como pivote: a la izquierda los menores y a la derecha el resto |
| `combine` | Mezcla las dos mitades ordenadas | Concatena las dos partes |

La recursión se limita a 20 000 niveles (`StackOverflowException`). Si se supera, el modo normal lo muestra como `OVERFLOW`.

## Compilación y ejecución

```bash
make
./sorting_algorithms [-mode <n|d>] [-sa <ms|qs>] [-size <size>] [-out <fichero>]
```

| Opción | Significado |
|--------|-------------|
| `-mode n` | **Modo normal** (por defecto): ordena instancias aleatorias de tamaño 10, 20, 30… hasta `-size` (mínimo 100) y muestra una tabla de tiempos. Sin `-sa` compara los dos algoritmos. |
| `-mode d` | **Modo debug**: ordena una instancia de tamaño `-size` con el algoritmo `-sa` y muestra la instancia y la solución. |
| `-sa ms` / `-sa qs` | MergeSort o QuickSort. |
| `-out fichero` | Escribe la salida en un fichero en lugar de en la consola. |

Ejemplos:

```bash
./sorting_algorithms -mode n -size 1000            # tabla comparativa hasta n = 1000
./sorting_algorithms -mode d -sa qs -size 12       # instancia y solución
```

```
Algoritmo: Quick Sort
Instancia: [9646, 1704, 2297, 3644, 5470, 6631, 3848, 5844, 5737, 233, 2134, 615]
Solución: [233, 615, 1704, 2134, 2297, 3644, 3848, 5470, 5737, 5844, 6631, 9646]
Tiempo: 42 µs
```

## Resultados

Mediana de 5 ejecuciones con `-mode n -size 5000`. Los vectores son aleatorios, con valores entre 0 y 10 000. Se midió en un Intel Core i7-10700K con macOS y Apple clang 21:

| n | MergeSort (µs) | QuickSort (µs) | QuickSort / MergeSort |
|--:|---------------:|---------------:|----:|
| 10 | 24 | 31 | 1,29 |
| 50 | 123 | 176 | 1,43 |
| 100 | 253 | 370 | 1,46 |
| 250 | 657 | 949 | 1,44 |
| 500 | 1 345 | 1 945 | 1,45 |
| 1 000 | 2 761 | 4 005 | 1,45 |
| 2 000 | 5 735 | 8 387 | 1,46 |
| 3 000 | 8 725 | 12 523 | 1,44 |
| 4 000 | 11 621 | 16 953 | 1,46 |
| 5 000 | 15 219 | 21 013 | 1,38 |

- El tiempo crece algo más rápido que el tamaño, como corresponde a **O(n log n)**: al pasar de 1 000 a 5 000 elementos (×5), se multiplica por 5,5 en MergeSort y por 5,2 en QuickSort.
- **QuickSort es alrededor de un 45 % más lento en esta implementación.** Ninguno de los dos ordena en el sitio: cada llamada copia los datos en vectores nuevos. Además, QuickSort inserta el pivote al principio de la parte derecha, lo que desplaza todo el vector, y sus particiones no siempre son equilibradas. Con el último elemento como pivote, su peor caso es O(n²), por ejemplo con un vector ya ordenado.
- En las 2 500 ejecuciones de la medición no hubo ningún `OVERFLOW`.

### Corrección del QuickSort

La versión anterior devolvía el pivote a la parte derecha. Cuando el pivote era el menor elemento, la parte izquierda quedaba vacía y la derecha tenía el mismo tamaño que la original. Si había valores repetidos, la recursión no terminaba nunca y el programa lo mostraba como `OVERFLOW`.

Ahora, si el pivote es el mínimo, va solo a la parte izquierda, así que las dos partes son siempre más pequeñas que la original. Se ha comprobado contra `std::sort` con vectores vacíos, ordenados, inversos, con todos los valores iguales y con 2 000 vectores aleatorios con muchos repetidos.

## Estructura

```
.
├── include/
│   ├── algorithm.h           # Interfaz Algorithm (práctica 1)
│   ├── chronometer.h
│   ├── divide_and_conquer.h  # Plantilla de Divide y Vencerás
│   ├── instance.h
│   ├── merge_sort.h
│   ├── quick_sort.h
│   ├── sequence_instance.h   # Secuencia aleatoria o dada
│   ├── sequence_solution.h
│   ├── solution.h
│   ├── stack_overflow.h      # Límite de profundidad de la recursión
│   └── tools.h               # Argumentos, modos normal y debug, tablas
├── src/                      # Implementación de cada clase y main.cc
├── makefile
└── readme.md
```

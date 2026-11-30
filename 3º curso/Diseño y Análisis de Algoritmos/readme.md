# Diseño y Análisis de Algoritmos

| **Curso**        | 3º · 2º cuatrimestre · 2025/2026                     |
| ---------------- | ---------------------------------------------------- |
| **Créditos**     | 6 ECTS · Obligatoria · Itinerario de Computación     |
| **Departamento** | Ingeniería Informática y de Sistemas                 |

Técnicas para **diseñar algoritmos** y para **medir su coste**, tanto en teoría como con experimentos. La asignatura repasa los grandes paradigmas: divide y vencerás, programación dinámica, algoritmos aproximados y metaheurísticas, y ramificación y poda. Cada uno se aplica a un problema concreto y se compara experimentalmente con otras alternativas.

Todas las prácticas están en **C++** y comparten una misma arquitectura orientada a objetos. Un algoritmo recibe una `Instance` y devuelve una `Solution`, siguiendo el **patrón estrategia**. Además se usan el **patrón plantilla** para Divide y Vencerás, la **Factory** para configurar algoritmos desde JSON y los principios **SOLID**.

## Temario

| Tema | Contenido |
|------|-----------|
| 1. Introducción a los sistemas de cómputo | Análisis de algoritmos, complejidad computacional y el modelo de la **máquina RAM**. |
| 2. Divide y Vencerás | Esquema general, recurrencias y algoritmos clásicos (MergeSort, QuickSort). |
| 3. Programación Dinámica | Principio de optimalidad, ecuaciones recurrentes y tablas. |
| 4. Algoritmos aproximados | Algoritmos **voraces**, búsquedas locales y **metaheurísticas** (GRASP, VNS). |
| 5. Ramificación y Poda | Árbol de búsqueda, **cotas** superior e inferior y estrategias de ramificación. |

## Prácticas

| Nº | Práctica | Qué se hace |
|----|----------|-------------|
| 1 | [Análisis de algoritmos](1%20-%20An%C3%A1lisis%20de%20Algoritmos) | Librería con el patrón estrategia y comparación del **producto de matrices** recorriendo por filas y por columnas. |
| 2 | [Complejidad computacional](2%20-%20Experimentaci%C3%B3n%20y%20Complejidad%20Computacional) | **Simulador de la máquina RAM** y, en la extensión, registros con vectores para contar las instrucciones de la ordenación por inserción y por burbuja. |
| 3 | [Divide y Vencerás](3%20-%20Experimentaci%C3%B3n%20con%20Divide%20y%20Vencer%C3%A1s) | **MergeSort y QuickSort** con el patrón plantilla, y **planificación de turnos de empleados** resuelta con divide y vencerás y un voraz. |
| 4 | [Programación Dinámica](4%20-%20Experimentaci%C3%B3n%20con%20Programaci%C3%B3n%20Din%C3%A1mica) | Caso base óptimo para un día con **programación dinámica** y una **Factory** que construye el algoritmo desde un JSON. |
| 5 | [MS-CFLP-CI](5%20-%20MS-CFLP-CI) | Localización de instalaciones con incompatibilidades entre clientes: **voraz**, **GRASP** y **GVNS con Reinforcement Learning**. |
| 6 | [Ramificación y Poda](6%20-%20Ramificaci%C3%B3n%20y%20Poda) | **Maximum Diversity Problem**: voraz por centro de gravedad y **ramificación y poda** exacta. |

Cada práctica tiene su propio readme con el problema, el diseño, los comandos y los resultados, y su carpeta `docs/` con el enunciado y el informe.

## Proyectos destacados

### 🏭 Metaheurísticas para el MS-CFLP-CI (Práctica 5)

Hay que decidir qué instalaciones abrir y cómo repartir la demanda de los clientes entre ellas, sabiendo que algunos pares de clientes no pueden compartir instalación. Distancia a la mejor solución conocida (CPLEX/Gurobi) en las instancias wlp01 a wlp05:

| Algoritmo | Distancia al óptimo conocido | Tiempo |
|-----------|-----------------------------:|-------:|
| Voraz | 23 % - 36 % | milisegundos |
| GRASP con RVND | 15 % - 25 % | segundos |
| **GVNS con Reinforcement Learning** | **3 % - 9 %** | minutos |

El GVNS aprende durante la búsqueda qué entorno (shift, intercambio de clientes, intercambio de instalaciones o eliminación de incompatibilidades) mejora más a menudo, y lo usa con más frecuencia.

### 🌳 Ramificación y poda para el Maximum Diversity Problem (Práctica 6)

Elegir los `m` puntos más alejados entre sí. El voraz tarda microsegundos y acierta el óptimo en 13 de los 24 casos. La ramificación y poda siempre encuentra el óptimo, pero el número de nodos crece de forma exponencial con `m`: 225 036 nodos y 2,4 s para elegir 5 puntos entre 30.

## Compilación y ejecución

Todas las prácticas se compilan con `make` desde su carpeta. Por ejemplo:

```bash
cd "3 - Experimentación con Divide y Vencerás/part 1"
make
./sorting_algorithms -mode n -size 1000

cd "../../6 - Ramificación y Poda"
make
./BranchAndBound tests/max_div_30_2.txt 5
```

Los comandos y las opciones de cada programa están en el readme de cada práctica.

**Tecnologías:** C++17/20 · Make · nlohmann/json · LaTeX

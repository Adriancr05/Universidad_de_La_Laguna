# Algoritmos y Estructuras de Datos

| **Curso**        | 1º · 2º cuatrimestre · 2023/2024     |
| ---------------- | ------------------------------------ |
| **Créditos**     | 6 ECTS · Obligatoria                 |
| **Departamento** | Ingeniería Informática y de Sistemas |

Asignatura centrada en diseñar e implementar en **C++** los algoritmos y tipos abstractos de datos clásicos: vectores, matrices densas y dispersas, listas enlazadas simples y dobles, pilas, colas y algoritmos recursivos con *backtracking*. Todas las estructuras son **plantillas genéricas** (`template<class T>`) escritas desde cero, sin los contenedores de la STL. Cada práctica de laboratorio sigue un guion y reutiliza las estructuras de las anteriores para resolver un problema concreto. Al final de cada práctica se pide una **modificación en directo**, que aparece marcada en el código con el comentario `// modificación`.

## Temario

| Módulo | Contenido |
|--------|-----------|
| I | Introducción a los algoritmos. Repaso de C++: memoria dinámica, punteros, clases y sobrecarga. |
| II | Algoritmos sobre **matrices densas y dispersas**: recorridos, búsquedas, producto escalar, suma y producto de matrices, representación dispersa. |
| III | TAD **lista simple**, **lista doblemente enlazada**, **pila** y **cola**. Evaluación de expresiones aritméticas con pilas. |
| IV | **Recursividad y backtracking**: diseño de algoritmos recursivos, divide y vencerás y búsqueda exhaustiva sistemática. |
| V | Algoritmos sobre conjuntos. |

## Prácticas

| Nº | Práctica | Módulo | Qué se hace |
|----|----------|--------|-------------|
| 1 | [Rational](1%20-%20Rational) | I | Clase `rational_t` para números racionales con operaciones aritméticas y comparaciones. |
| 2 | [Matrix](2%20-%20Matrix) | II | Plantillas `vector_t<T>` y `matrix_t<T>` con producto escalar y producto matricial, que funcionan tanto con `double` como con `rational_t`. |
| 3 | [Polynomial](3%20-%20Polynomial) | II | Polinomios sobre vectores densos y sobre **vectores dispersos** (`sparse_vector_t`, que solo guarda los coeficientes no nulos): evaluación y comparación. |
| 4 | [Single Linked List](4%20-%20Single%20Linked%20List) | III | Lista simplemente enlazada genérica (`sll_t<T>`) y polinomios sobre ella: evaluación, comparación y **suma de polinomios**. |
| 5 | [Double Linked List](5%20-%20Double%20Linked%20List) | III | Lista doblemente enlazada (`dll_t<T>`) con la que se implementan una pila y una cola, y sobre ellas una **calculadora en notación polaca inversa (RPN)**. |
| 6 | [Maze](6%20-%20Maze) | IV | **Resolución de laberintos** con *backtracking* recursivo. El camino se guarda en una lista doblemente enlazada. |

## Proyectos destacados

### 🧩 Resolución de laberintos (Práctica 6)

Lee un laberinto como una matriz (`0` pasillo, `1` pared, `8` inicio, `9` salida) y busca un camino explorando recursivamente las cuatro direcciones. Cuando llega a un callejón sin salida, deshace el recorrido. Reúne en un solo programa las estructuras `matrix_t`, `pair_t` y `dll_t` de las prácticas anteriores.

```
12x12
█·██████████
█·····██   █
██   ··█ █ █
███ █ ··██ █
█ █   █··█ █
████ ███·█ █
█ █   ██· ██
█████ ██·█ █
██      ·███
█     ██···█
███ ██  ██·B
████████████

Solución (1, 2) -> (2, 2) -> (2, 3) -> ... -> (10, 11) -> (11, 11)
```

### 🧮 Calculadora RPN (Práctica 5)

Evalúa expresiones en notación polaca inversa. Usa una cola para la entrada y una pila para los operandos, ambas construidas sobre la lista doblemente enlazada propia. Admite `+ - * / ^` y tres operadores unarios: raíz cuadrada (`r`), logaritmo en base 2 (`l`) y cuadrado (`c`). Muestra paso a paso lo que entra y sale de la pila.

### 📈 Polinomios dispersos (Prácticas 3 y 4)

Compara dos formas de representar un polinomio: un vector con todos los coeficientes frente a estructuras que solo guardan los términos no nulos, como un vector disperso de pares valor-índice o una lista enlazada. Es la misma idea que se usa en las matrices dispersas para ahorrar memoria.

## Compilación y ejecución

Basta con un compilador de C++17, sin dependencias:

```bash
# Práctica 6: laberinto
cd "6 - Maze"
g++ -std=c++17 main_maze_t.cpp maze_t.cpp -o maze
./maze < data_maze_1.txt

# Práctica 5: calculadora RPN
cd "5 - Double Linked List"
g++ -std=c++17 main_rpn_t.cc -o rpn
./rpn < data_rpn_t_1.txt
```

Las demás prácticas se compilan igual (`g++ -std=c++17 <ficheros .cpp/.cc> -o <nombre>`) y leen la entrada de los ficheros `data*.txt` de su carpeta.

**Tecnologías:** C++17
